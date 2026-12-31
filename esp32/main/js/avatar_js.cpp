/* made by tools/js2cpp.mjs from shared/, js/circle-face.js, js/his-hand.js, js/clock-faces.js, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-stage.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "of", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "beside_px", "beside", "gap", "style_y", "style_px", "arc_r", "arc_y", "shade", "words_y", "words_h", "words_px", "side_x", "side", "dot", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "whole_s", "row_s", "brow", "lash", "eye", "mouth", "nose", "y", "y_lash", "in_x", "out_x", "arch", "out_y", "w", "lift", "tilt_in", "tilt_out", "shut_y", "at", "open", "r", "turn", "line", "y_nose", "bend", "open_up", "bl", "br", "mw", "mc", "mo", "look", "line_min", "pr", "wave", "px", "py", "mx", "tilt", "hear", "work", "good", "care", "calm", "huh", "faces", "every_ms", "for_ms", "ease", "h", "low_h", "eye_px", "room", "face_w", "pad", "word_px", "ring", "ring_rest", "speed", "edge_gap", "eye_y", "top_gap", "edge", "pupil", "tops", "bottoms", "rest", "asleep", "on_light", "moods", "self", "follow", "title_gap", "bar", "open_y", "side_y", "middle_y", "reach", "line_end", "clear_from", "blink_down_ms", "blink_up_ms", "sleep_ms", "wake_ms", "tie", "headphones", "hat", "hair", "ears", "step", "high", "grip", "both", "fill", "pair", "page", "ink", "part", "kind", "form", "tone", "pts", "whole", "one", "beside_hat", "under_hat", "half", "parts", "contact", "band", "tie_high", "tie_free", "neck", "out", "layers", "shut", "point", "folds", "track", "ms", "eyes_y", "eyes_px", "eyes_room", "face", "eyelids", "clothes", "hand", "meter", "SHARED_STYLES", "t", "e", "wide_px", "forEach", "beginPath", "moveTo", "arc", "save", "round", "lineJoin", "lineCap", "lineWidth", "fillStyle", "strokeStyle", "closePath", "stroke", "restore", "tm", "push", "unshift", "lineTo", "eyes", "lid", "lidR", "clip", "globalAlpha", "fillRect", "butt", "lk", "quadraticCurveTo", "nk", "font", "measureText", "width", "wide", "roundRect", "left", "textAlign", "middle", "textBaseline", "fillText", "0px", "letterSpacing", "center", "includes", "map", "concat", "reverse", "off", "on", "filter", "slice", "draw", "smile", "seat", "place", "between", "wears", "dress", "dressed", "up", "down", "CL", "barFits", "meterHigh", "mood", "top", "bottom", "MOODS", "BAR", "has", "smallWide", "REST", "sleepy", "CIRCLE_FACE", "x", "U", "bezierCurveTo", "pointing", "HIS_HAND", "translate", "rotate", "scale", "#1C2841", "#7A859D", "seconds", "him", "M", "H", "T", "fly", "Y", "n", "v", "was", "X", "sx", "air", "lean", "nod", "hour", "minute", "second", "paint", "CLOCK_FACE", "s", "c", "body", "find", "id", "styles", "indexOf", "pal", "Man", "Round", "Windblown", "Rings", "brows", "Soft", "Button", "Smile", "beard", "None", "glasses", "phones", "Big round", "wear", "#D9483B", "shirt", "T-shirt", "#F4F6FB", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "hands", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "Holding", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "sliders", "palette", "auto", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "b", "L", "R", "l", "k", "o", "lin", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "idle", "Stand", "Easy", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "front", "Front flip", "wheel", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "prance", "Prance", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "thick", "limb", "q", "P", "over", "av", "D", "held", "fade", "strings", "hem", "ghost", "next", "wild", "limpFor", "hide", "bones", "hang", "set", "play", "hangs", "u", "some", "f", "way", "drag", "stiff", "old", "waist", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "sizes", "total", "add", "sub", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "ellipse", "a", "K", "put", "see", "pt", "away", "locks", "bob", "lock", "curl", "mullet", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "none", "thin", "sides", "plain", "rows", "crop", "tufts", "quiff", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "#E9C25A", "rgba(200,211,234,.28)", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "F", "C", "pop", "bare", "heel", "shaft", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "low", "gi", "buttons", "collar", "sign", "heart", "#B98A22", "#D9A15E", "S", "B", "by", "parted", "bowl", "full", "camera", "tint", "lum", "DARK", "LIGHT", "PALE", "start", "alive", "AVATAR_LIFE", "AVATAR_HAS", "HOUR_NEAR", "clock", "FACE", "ride", "end", "since", "go", "glass", "AVATAR_STAGE", "findIndex", "600 ", "px ", "now", "row", "axis", "trail", "v0", "c0", "shift", "to", "ArrowLeft", "ArrowRight", "ArrowDown", " ", "vibrate", "ready", "rgba(10,16,30,", ")", "rgba(0,0,0,", "rgba(200,211,234,.72)", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "Extras", "Inter, -apple-system, system-ui, sans-serif", " \302\267 ", "stop", "attr", "MOVES", "anyone", "press", "aim", "key", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "BOUNCE", "bounce_go", "bounce_on", "bounce_step", "bounce_end", "bounce_u", "bounce_v", "bounce_since", "bounce_x", "bounce_y", "bounce_a", "bounce_k", "bounce_mid", "outline", "fresh", "done", "toward", "bumped", "getTransform", "room_y", "room_k", "stage", "made", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[1025];
JS_OUT static const Str *KT_[1961]; JS_OUT static const Str **KT[356];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 23, 24, 25, 26, 27, 28, 29, 30, 31, 6, 24, 25, 26, 27, 28, 29, 8, 40, 41, 42, 43, 44, 13, 45, 46, 3, 47, 48, 49, 1, 50, 1, 51, 24, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 44, 71, 72, 73, 74, 75, 3, 76, 77, 78, 3, 79, 80, 78, 11, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 6, 92, 27, 93, 94, 95, 96, 2, 81, 94, 5, 81, 97, 98, 87, 99, 5, 100, 101, 102, 103, 104, 2, 94, 105, 2, 96, 106, 6, 100, 101, 107, 102, 103, 108, 7, 109, 110, 100, 101, 102, 103, 111, 7, 110, 107, 100, 101, 102, 103, 104, 7, 100, 101, 112, 107, 110, 102, 103, 4, 100, 101, 102, 103, 8, 100, 101, 109, 107, 102, 103, 104, 111, 6, 113, 114, 115, 116, 117, 118, 2, 102, 103, 4, 119, 120, 121, 122, 15, 81, 123, 124, 125, 126, 127, 128, 57, 129, 96, 130, 131, 132, 69, 133, 23, 125, 134, 135, 126, 28, 136, 137, 105, 138, 139, 76, 77, 80, 79, 140, 141, 32, 142, 143, 144, 145, 146, 147, 11, 148, 149, 150, 151, 96, 152, 153, 154, 155, 156, 157, 7, 5, 163, 76, 77, 161, 159, 160, 7, 161, 76, 77, 78, 164, 165, 88, 4, 79, 166, 80, 78, 4, 159, 162, 160, 161, 6, 171, 172, 173, 174, 136, 175, 5, 171, 172, 173, 174, 175, 6, 171, 172, 173, 174, 87, 175, 14, 181, 182, 109, 136, 126, 180, 183, 161, 184, 185, 160, 186, 187, 188, 6, 93, 189, 190, 191, 96, 24, 10, 87, 123, 192, 57, 129, 193, 81, 194, 195, 196, 6, 50, 197, 198, 199, 200, 201, 2, 204, 81, 4, 109, 87, 204, 237, 3, 170, 180, 169, 3, 92, 203, 193, 4, 76, 77, 80, 79, 32, 251, 255, 79, 256, 257, 258, 259, 260, 261, 262, 263, 264, 187, 265, 147, 266, 201, 267, 144, 122, 268, 269, 270, 271, 272, 273, 32, 274, 275, 276, 145, 146, 3, 255, 281, 24, 8, 278, 81, 94, 67, 279, 189, 190, 96, 4, 109, 110, 103, 102, 7, 278, 81, 94, 299, 296, 300, 269, 7, 278, 81, 94, 67, 279, 189, 190, 9, 109, 110, 301, 302, 100, 101, 102, 103, 104, 6, 292, 293, 298, 294, 263, 92, 3, 295, 297, 296, 2, 290, 291, 2, 163, 306, 1, 309, 1, 203, 19, 310, 197, 161, 224, 320, 80, 79, 324, 162, 326, 327, 160, 331, 186, 335, 338, 340, 342, 343, 1, 308, 3, 308, 309, 24, 5, 449, 161, 224, 450, 329, 5, 451, 452, 453, 454, 455, 7, 312, 459, 460, 315, 461, 45, 313, 5, 312, 459, 460, 45, 313, 6, 312, 459, 460, 315, 45, 313, 7, 312, 459, 350, 460, 315, 45, 313, 21, 627, 628, 629, 630, 171, 13, 631, 632, 633, 200, 31, 634, 635, 636, 637, 44, 638, 639, 640, 30, 23, 12, 123, 278, 308, 642, 87, 295, 643, 644, 645, 94, 646, 104, 4, 263, 643, 644, 123, 5, 312, 459, 652, 653, 654, 21, 123, 278, 655, 643, 644, 645, 94, 642, 308, 87, 295, 81, 656, 647, 298, 646, 204, 104, 263, 300, 648, 2, 643, 644, 4, 123, 643, 644, 295, 3, 278, 308, 295, 6, 123, 278, 308, 643, 644, 295, 3, 123, 278, 308, 1, 654, 4, 644, 308, 295, 104, 3, 644, 308, 295, 7, 642, 123, 655, 643, 644, 295, 204, 3, 643, 644, 104, 4, 643, 644, 123, 104, 6, 123, 642, 655, 643, 644, 81, 8, 123, 642, 655, 645, 94, 643, 644, 81, 9, 123, 642, 655, 645, 94, 643, 644, 81, 295, 1, 667, 6, 123, 642, 655, 643, 644, 646, 6, 123, 645, 94, 646, 643, 644, 8, 123, 642, 645, 94, 646, 643, 644, 204, 7, 123, 645, 94, 646, 643, 644, 204, 6, 123, 81, 656, 643, 644, 295, 5, 123, 642, 81, 643, 644, 2, 645, 123, 4, 643, 644, 645, 94, 5, 643, 644, 645, 94, 295, 3, 204, 104, 643, 6, 123, 642, 81, 204, 643, 644, 8, 123, 655, 645, 94, 81, 204, 643, 644, 3, 204, 643, 644, 5, 204, 643, 644, 104, 642, 5, 643, 644, 204, 642, 308, 6, 643, 644, 204, 642, 308, 123, 1, 676, 6, 123, 642, 655, 643, 644, 295, 3, 123, 300, 104, 5, 123, 645, 94, 300, 104, 3, 123, 643, 644, 2, 123, 642, 4, 123, 643, 644, 300, 7, 123, 643, 644, 645, 94, 300, 104, 5, 123, 643, 644, 645, 94, 6, 123, 643, 644, 645, 94, 300, 9, 123, 642, 643, 644, 645, 94, 295, 300, 648, 1, 81, 6, 123, 81, 656, 300, 648, 642, 2, 81, 656, 5, 81, 656, 123, 643, 644, 1, 656, 5, 123, 81, 656, 300, 648, 7, 263, 123, 643, 644, 645, 94, 648, 1, 298, 3, 298, 94, 308, 2, 298, 647, 3, 298, 647, 645, 1, 647, 5, 263, 123, 643, 644, 647, 2, 308, 645, 2, 645, 94, 3, 645, 94, 647, 2, 647, 645, 4, 123, 642, 643, 644, 2, 123, 300, 3, 123, 300, 648, 4, 123, 656, 643, 644, 5, 123, 642, 656, 643, 644, 7, 263, 123, 656, 81, 643, 644, 295, 8, 263, 123, 656, 81, 643, 644, 295, 204, 5, 123, 87, 643, 644, 642, 4, 643, 644, 81, 648, 4, 643, 644, 81, 123, 7, 123, 94, 643, 644, 646, 645, 648, 6, 123, 645, 94, 643, 644, 646, 6, 123, 81, 643, 644, 94, 646, 4, 123, 645, 94, 646, 5, 643, 644, 87, 81, 104, 4, 643, 644, 87, 81, 5, 644, 643, 87, 81, 104, 4, 644, 643, 87, 81, 7, 123, 645, 94, 643, 644, 646, 308, 7, 123, 81, 300, 645, 94, 643, 644, 9, 123, 81, 300, 645, 94, 643, 644, 642, 104, 5, 643, 644, 642, 295, 204, 4, 123, 645, 94, 81, 3, 642, 295, 204, 4, 643, 644, 87, 104, 3, 643, 644, 87, 8, 123, 645, 94, 643, 644, 308, 295, 104, 7, 123, 645, 94, 643, 644, 308, 295, 2, 644, 643, 5, 123, 642, 644, 643, 104, 4, 123, 642, 644, 643, 4, 123, 81, 645, 94, 6, 123, 81, 645, 94, 643, 87, 7, 123, 81, 645, 94, 644, 87, 104, 6, 123, 81, 278, 308, 645, 94, 8, 278, 644, 643, 308, 123, 645, 94, 104, 6, 278, 644, 643, 123, 645, 94, 7, 278, 644, 643, 308, 123, 645, 94, 4, 123, 94, 643, 644, 9, 123, 300, 645, 94, 643, 644, 308, 295, 104, 9, 123, 87, 81, 278, 643, 644, 645, 94, 646, 6, 123, 643, 644, 645, 94, 646, 2, 87, 295, 4, 643, 644, 308, 295, 6, 81, 642, 643, 644, 295, 123, 3, 298, 645, 94, 5, 298, 645, 94, 643, 644, 5, 298, 81, 643, 644, 648, 4, 298, 81, 643, 644, 5, 298, 81, 644, 643, 645, 6, 123, 94, 642, 643, 644, 104, 7, 278, 308, 123, 643, 644, 645, 94, 6, 278, 123, 643, 644, 645, 94, 7, 81, 642, 123, 645, 94, 643, 644, 7, 263, 123, 656, 655, 643, 644, 648, 6, 263, 647, 123, 643, 644, 648, 6, 123, 645, 94, 643, 644, 87, 6, 123, 94, 645, 644, 643, 87, 5, 123, 642, 643, 644, 646, 3, 645, 94, 81, 8, 123, 647, 81, 642, 643, 644, 645, 94, 3, 81, 645, 94, 4, 81, 645, 94, 646, 5, 81, 647, 645, 94, 648, 7, 123, 642, 647, 81, 643, 644, 646, 7, 81, 643, 644, 642, 645, 94, 295, 2, 123, 81, 5, 123, 81, 87, 645, 94, 7, 123, 81, 645, 94, 643, 644, 648, 9, 123, 81, 645, 94, 308, 643, 644, 104, 648, 7, 123, 81, 645, 94, 308, 643, 644, 2, 298, 81, 7, 298, 81, 642, 645, 94, 643, 644, 8, 298, 81, 642, 123, 645, 94, 643, 644, 9, 298, 81, 123, 300, 645, 94, 643, 644, 648, 10, 298, 81, 123, 300, 642, 645, 94, 643, 644, 104, 1, 642, 5, 123, 300, 648, 647, 298, 9, 123, 647, 298, 300, 648, 643, 644, 645, 94, 5, 123, 647, 298, 643, 644, 2, 647, 298, 7, 123, 645, 94, 643, 644, 300, 104, 5, 123, 645, 94, 643, 644, 6, 123, 642, 645, 94, 643, 644, 8, 123, 645, 94, 646, 643, 644, 204, 308, 7, 123, 645, 94, 81, 642, 643, 644, 8, 123, 645, 94, 81, 644, 643, 104, 295, 7, 123, 645, 94, 81, 644, 643, 295, 5, 123, 643, 644, 300, 104, 4, 123, 643, 644, 104, 5, 642, 643, 644, 104, 204, 6, 642, 123, 643, 644, 104, 204, 6, 642, 643, 644, 104, 204, 295, 7, 298, 81, 642, 94, 645, 644, 643, 8, 298, 81, 656, 94, 645, 643, 644, 104, 10, 298, 81, 656, 123, 94, 645, 643, 644, 104, 300, 9, 298, 81, 656, 123, 94, 645, 643, 644, 104, 5, 123, 642, 295, 643, 644, 6, 123, 642, 295, 643, 644, 204, 5, 123, 642, 644, 87, 104, 4, 123, 642, 644, 87, 7, 123, 642, 644, 87, 104, 204, 295, 3, 643, 644, 278, 4, 643, 644, 308, 123, 3, 643, 644, 123, 8, 278, 308, 87, 123, 643, 644, 645, 94, 3, 81, 123, 263, 6, 656, 642, 643, 644, 295, 298, 7, 656, 642, 123, 643, 644, 295, 298, 8, 656, 642, 123, 643, 644, 645, 94, 298, 7, 656, 642, 643, 644, 645, 94, 298, 6, 656, 642, 123, 643, 644, 298, 5, 656, 642, 643, 644, 298, 6, 123, 642, 81, 298, 643, 644, 5, 656, 123, 263, 648, 295, 8, 123, 642, 81, 656, 643, 644, 645, 94, 5, 81, 645, 94, 643, 644, 9, 123, 642, 81, 656, 643, 644, 645, 94, 646, 5, 751, 752, 753, 754, 755, 13, 757, 37, 758, 759, 463, 760, 186, 761, 762, 763, 180, 764, 765, 3, 766, 767, 768, 2, 204, 104, 21, 769, 770, 766, 296, 43, 203, 132, 676, 771, 297, 772, 197, 773, 774, 239, 775, 776, 777, 778, 681, 779, 2, 773, 774, 3, 94, 785, 787, 4, 94, 785, 787, 309, 4, 463, 559, 200, 762, 2, 793, 656, 16, 804, 805, 806, 807, 808, 809, 810, 811, 812, 813, 814, 815, 816, 817, 818, 819, 20, 820, 821, 822, 258, 92, 823, 824, 803, 187, 825, 826, 68, 827, 27, 828, 829, 830, 831, 668, 832, 12, 835, 94, 785, 787, 309, 836, 837, 838, 839, 237, 770, 840, 4, 278, 81, 835, 642, 3, 790, 788, 105, 1, 105, 3, 105, 788, 683, 2, 105, 683, 2, 105, 788, 9, 252, 92, 295, 163, 789, 87, 171, 105, 683, 10, 252, 92, 295, 163, 789, 87, 171, 105, 790, 788, 9, 252, 92, 295, 163, 789, 263, 87, 171, 105, 5, 792, 237, 164, 38, 171, 8, 321, 377, 349, 479, 480, 481, 482, 483, 9, 888, 770, 889, 180, 449, 130, 787, 683, 67, 3, 930, 278, 81, 7, 317, 346, 352, 464, 465, 378, 466, 8, 869, 922, 164, 933, 67, 934, 269, 935, 3, 96, 860, 872, 3, 96, 860, 871, 3, 96, 860, 867, 2, 96, 860, 3, 96, 860, 873, 3, 96, 860, 864, 3, 96, 860, 863, 3, 96, 860, 861, 2, 96, 865, 3, 96, 860, 841, 3, 96, 860, 862, 4, 96, 860, 867, 862, 4, 96, 860, 871, 841, 4, 96, 860, 862, 841, 4, 96, 860, 873, 868, 3, 96, 860, 870, 28, 318, 367, 368, 360, 369, 370, 358, 359, 371, 372, 351, 352, 353, 347, 354, 355, 356, 361, 357, 373, 362, 374, 363, 364, 375, 376, 365, 366, 24, 325, 535, 536, 537, 538, 539, 540, 541, 542, 543, 544, 545, 546, 547, 548, 549, 550, 551, 552, 553, 554, 555, 556, 557, 2, 29, 922, 4, 29, 922, 924, 925, 4, 29, 922, 917, 860, 4, 29, 922, 921, 860, 3, 29, 922, 920, 3, 29, 922, 915, 3, 29, 922, 261, 5, 29, 922, 923, 860, 911, 4, 29, 922, 916, 860, 4, 29, 922, 918, 860, 3, 29, 922, 909, 3, 29, 922, 914, 3, 29, 922, 926, 4, 29, 922, 917, 910, 5, 29, 922, 913, 925, 924, 3, 29, 922, 912, 18, 332, 560, 561, 388, 562, 563, 564, 387, 565, 566, 567, 568, 470, 569, 570, 571, 572, 573, 2, 895, 898, 3, 895, 898, 893, 3, 895, 896, 893, 3, 36, 895, 896, 2, 36, 892, 4, 891, 897, 895, 896, 4, 893, 894, 898, 895, 2, 860, 900, 1, 891, 4, 36, 893, 895, 896, 2, 36, 38, 2, 36, 897, 2, 860, 899, 14, 339, 603, 391, 604, 605, 390, 606, 607, 608, 609, 610, 611, 612, 613, 14, 336, 591, 465, 592, 389, 593, 594, 595, 596, 597, 598, 599, 600, 572, 6, 392, 583, 585, 586, 556, 321, 10, 255, 784, 936, 937, 938, 264, 626, 939, 940, 941, 1, 163, 2, 769, 779, 2, 105, 884, 3, 163, 241, 289, 2, 43, 799, 2, 942, 943, 2, 161, 338, 7, 197, 288, 180, 303, 304, 305, 40, 3, 163, 306, 896, 1, 43, 9, 656, 958, 203, 959, 960, 961, 962, 963, 771, 2, 87, 931, 2, 788, 965, 4, 171, 931, 932, 237, 2, 835, 203, 4, 835, 278, 81, 87, 4, 312, 459, 460, 45, 2, 40, 310, 5, 50, 92, 270, 49, 105, 2, 43, 263, 8, 248, 47, 996, 997, 306, 794, 998, 999, 8, 952, 252, 163, 950, 785, 296, 951, 306, 2, 252, 251, 13, 50, 40, 181, 463, 947, 288, 180, 303, 304, 305, 948, 953, 949, 4, 998, 306, 999, 896, 2, 50, 1021, 6, 51, 1021, 1022, 639, 273, 1023 };
JS_OUT static uint8_t C[2298];
JS_OUT static V G[250];
#define PT_409 G[0]
#define cl_410 G[1]
#define smooth_411 G[2]
#define draw_412 G[3]
#define HOUSE_458 G[4]
#define DARK_459 G[5]
#define LIGHT_460 G[6]
#define HALF_461 G[7]
#define PT_462 G[8]
#define cl_464 G[9]
#define mix_465 G[10]
#define ease_466 G[11]
#define px_467 G[12]
#define py_468 G[13]
#define DIGITS_469 G[14]
#define digit_470 G[15]
#define number_471 G[16]
#define disc_472 G[17]
#define bar_473 G[18]
#define ring_474 G[19]
#define part_475 G[20]
#define ball_478 G[21]
#define seconds_479 G[22]
#define COLORS_737 G[23]
#define GLOVES_738 G[24]
#define STYLE_739 G[25]
#define COLOR_740 G[26]
#define TRIM_741 G[27]
#define PARTS_742 G[28]
#define ATTR_743 G[29]
#define ENDS_744 G[30]
#define part_745 G[31]
#define of_746 G[32]
#define sliders_747 G[33]
#define palette_748 G[34]
#define col_749 G[35]
#define set_750 G[36]
#define MAN_751 G[37]
#define WOMAN_752 G[38]
#define copy_753 G[39]
#define change_754 G[40]
#define dice_755 G[41]
#define random_756 G[42]
#define ABC_757 G[43]
#define list_758 G[44]
#define fields_759 G[45]
#define isSlider_760 G[46]
#define code_761 G[47]
#define read_762 G[48]
#define hand_763 G[49]
#define STAND_868 G[50]
#define q_869 G[51]
#define M_870 G[52]
#define flip_871 G[53]
#define move_872 G[54]
#define both_873 G[55]
#define GUARD_874 G[56]
#define UP_875 G[57]
#define FISTS_876 G[58]
#define LIE_877 G[59]
#define DOWN_878 G[60]
#define LAND_879 G[61]
#define TUCK_880 G[62]
#define WHEEL_881 G[63]
#define HAND_882 G[64]
#define TOE_883 G[65]
#define HORSE_884 G[66]
#define FRONT_885 G[67]
#define RB_886 G[68]
#define G1_887 G[69]
#define CRAB_888 G[70]
#define HEADS_889 G[71]
#define W2_890 G[72]
#define GTR_891 G[73]
#define FLAT_892 G[74]
#define BACK_893 G[75]
#define made_894 G[76]
#define dance_895 G[77]
#define UPS_896 G[78]
#define cl_1011 G[79]
#define mix_1012 G[80]
#define soft_1013 G[81]
#define add_1014 G[82]
#define sub_1015 G[83]
#define dot_1016 G[84]
#define len_1017 G[85]
#define unit_1018 G[86]
#define cross_1019 G[87]
#define mid_1020 G[88]
#define HIP_1021 G[89]
#define CHEST_1022 G[90]
#define HEAD_1023 G[91]
#define SL_1024 G[92]
#define SR_1025 G[93]
#define EL_1026 G[94]
#define ER_1027 G[95]
#define HL_1028 G[96]
#define HR_1029 G[97]
#define PL_1030 G[98]
#define PR_1031 G[99]
#define KL_1032 G[100]
#define KR_1033 G[101]
#define FL_1034 G[102]
#define FR_1035 G[103]
#define NOSE_1036 G[104]
#define sizes_1037 G[105]
#define total_1038 G[106]
#define bend_1039 G[107]
#define place_1040 G[108]
#define rest_1041 G[109]
#define heart_1042 G[110]
#define between_1043 G[111]
#define at_1044 G[112]
#define BONES_1045 G[113]
#define APART_1046 G[114]
#define FIRM_1047 G[115]
#define make_1048 G[116]
#define pull_1049 G[117]
#define tick_1050 G[118]
#define frames_1051 G[119]
#define out_1052 G[120]
#define settle_1053 G[121]
#define put_1054 G[122]
#define copy_1055 G[123]
#define ROOT_1056 G[124]
#define WAY_1057 G[125]
#define IDEAL_1058 G[126]
#define WAS_1059 G[127]
#define SPOT_1060 G[128]
#define speeds_1061 G[129]
#define balloon_1062 G[130]
#define string_1063 G[131]
#define skirt_1064 G[132]
#define hangs_1065 G[133]
#define twin_1066 G[134]
#define still_1067 G[135]
#define P_1595 G[136]
#define Y_1596 G[137]
#define I_1597 G[138]
#define add_1598 G[139]
#define sub_1599 G[140]
#define dot_1600 G[141]
#define unit_1601 G[142]
#define len_1602 G[143]
#define mid_1603 G[144]
#define mix_1604 G[145]
#define cl_1605 G[146]
#define HOUSE_1608 G[147]
#define DARK_1609 G[148]
#define LIGHT_1610 G[149]
#define PALE_1611 G[150]
#define rgb_1612 G[151]
#define tint_1613 G[152]
#define lum_1614 G[153]
#define down_1615 G[154]
#define other_1616 G[155]
#define trim_1617 G[156]
#define TALL_1618 G[157]
#define g_1619 G[158]
#define S_1620 G[159]
#define ox_1621 G[160]
#define oy_1622 G[161]
#define at_1623 G[162]
#define line_1624 G[163]
#define area_1625 G[164]
#define ball_1626 G[165]
#define oval_1627 G[166]
#define bez_1628 G[167]
#define curve_1629 G[168]
#define some_1630 G[169]
#define headOf_1631 G[170]
#define on_1632 G[171]
#define cap_1633 G[172]
#define rings_1634 G[173]
#define smooth_1635 G[174]
#define mid2_1636 G[175]
#define step_1637 G[176]
#define SIDE_1638 G[177]
#define edge_1639 G[178]
#define LINE_1640 G[179]
#define HAIR_1641 G[180]
#define HATS_1642 G[181]
#define long_1643 G[182]
#define big_1644 G[183]
#define hangs_1645 G[184]
#define strand_1646 G[185]
#define tufts_1647 G[186]
#define BASE_1648 G[187]
#define TIPS_1649 G[188]
#define FRONT_1650 G[189]
#define DROP_1651 G[190]
#define hairTop_1652 G[191]
#define locks_1653 G[192]
#define seg_1654 G[193]
#define star_1655 G[194]
#define heart_1656 G[195]
#define eye_1657 G[196]
#define brow_1658 G[197]
#define nose_1659 G[198]
#define mouth_1660 G[199]
#define beard_1661 G[200]
#define ear_1662 G[201]
#define glasses_1663 G[202]
#define marks_1664 G[203]
#define face_1665 G[204]
#define phones_1666 G[205]
#define HOME_1667 G[206]
#define hat_1668 G[207]
#define torsoOf_1669 G[208]
#define under_1670 G[209]
#define hull_1671 G[210]
#define trunk_1672 G[211]
#define RAINBOW_1673 G[212]
#define SHIRT_1674 G[213]
#define SHOE_1675 G[214]
#define PANTS_1676 G[215]
#define leg_1677 G[216]
#define shoe_1678 G[217]
#define GRIP_1679 G[218]
#define hands_1680 G[219]
#define arm_1681 G[220]
#define body_1682 G[221]
#define hem_1683 G[222]
#define q0_1684 G[223]
#define cape_1685 G[224]
#define tie_1686 G[225]
#define hold_1687 G[226]
#define draw_1688 G[227]
#define camera_1689 G[228]
#define P_3317 G[229]
#define Y_3318 G[230]
#define V_3319 G[231]
#define M_3320 G[232]
#define mix_3322 G[233]
#define any_3323 G[234]
#define idle_3324 G[235]
#define rest_3325 G[236]
#define again_3326 G[237]
#define start_3327 G[238]
#define alive_3328 G[239]
#define BOXES_3329 G[240]
#define NOTHING_3330 G[241]
#define less_3331 G[242]
#define LINES_3333 G[243]
#define PAGE_3334 G[244]
#define jonemo_3335 G[245]
#define other_3336 G[246]
#define HOUR_NEAR_3341 G[247]
#define VIEW_3343 G[248]
#define soft_3345 G[249]
static float TAU_463;
static float EDGE_476;
static float BALL_477;
static float PI_1007;
static float TAU_1008;
static int G_1009;
static float DT_1010;
static float PI_1606;
static float TAU_1607;
static int R_3321;
static int E_3332;
static int MOVES_S_3337;
static int CLOCK_S_3338;
static int ALONE_S_3339;
static float OPENS_S_3340;
static float HEAD_3342;
static float TRIP_S_3344;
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
static V b36(V *E, V ex_168, float u_169, float v_170);
static V w36(V *E, int n, const V *A);
static V b37(V *E, float w_171, V path_172);
static V w37(V *E, int n, const V *A);
static V b38(V *E, float q_180);
static V w38(V *E, int n, const V *A);
static V b39(V *E, float w_183);
static V w39(V *E, int n, const V *A);
static V b40(V *E, V a_190, V b_191);
static V w40(V *E, int n, const V *A);
static V b41(V *E);
static V w41(V *E, int n, const V *A);
static V b35(V *E, V x_152, V cx_153, V cy_154, V e_155, V p_156, V h_157, V ink_158, V dark_159, V back_160);
static V w35(V *E, int n, const V *A);
static V b44(V *E, V x_201, V text_202, float room_203, V font_204, V k_205, V q_206, float h_207);
static V w44(V *E, int n, const V *A);
static V b46(V *E);
static V w46(V *E, int n, const V *A);
static bool b45(V *E, V x_212, float cx_213, V y_214, V h_215, V k_216, V open_217, V from_218, V p_219, V q_220, V text_221, V room_222, V font_223, V ink_224, V dark_225, V back_226);
static V w45(V *E, int n, const V *A);
static V b48(V *E, V l_257);
static V w48(V *E, int n, const V *A);
static V b47(V *E, V x_237, V cx_238, float y_239, float k_240, float a_241, V part_242, V p_243, V q_244, V text_245, V font_246, V ink_247, V dark_248, V back_249);
static V w47(V *E, int n, const V *A);
static V b51(V *E, V p_382, V hair_280);
static V w51(V *E, int n, const V *A);
static V b52(V p_387);
static V w52(V *E, int n, const V *A);
static V b53(V *E, V q_287);
static V w53(V *E, int n, const V *A);
static V b54(V *E, V r_288, V i_289);
static V w54(V *E, int n, const V *A);
static V b50(V *E, V x_259, V cx_260, V y_261, float c_262, V on_263, V ink_264, V dark_265, V back_266, V ey_267, float e_268, V h_269, V raise_270, float grow_271);
static V w50(V *E, int n, const V *A);
static float b57(V *E, V x_302, V cx_303, V cy_304, float h_305, V ink_306, V dark_307);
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
static V b42(V *E, V q_198);
static V w42(V *E, int n, const V *A);
static float b43(V *E, float e_199, float k_200);
static V w43(V *E, int n, const V *A);
static float b49(V *E, float k_258);
static V w49(V *E, int n, const V *A);
static V b55(V *E, V h_290, V p_291);
static V w55(V *E, int n, const V *A);
static V b56(V *E, V x_292, V cx_293, V ey_294, V e_295, V on_296, V ink_297, V dark_298, V back_299, V h_300, V p_301);
static V w56(V *E, int n, const V *A);
static float b58(V *E, float h_309);
static V w58(V *E, int n, const V *A);
static V b4(V api_1);
static V w4(V *E, int n, const V *A);
static void s59(void);
static float b62(V v_413);
static V w62(V *E, int n, const V *A);
static V b66(V *E, V p_445);
static V w66(V *E, int n, const V *A);
static V b64(V *E, V i_417);
static V w64(V *E, int n, const V *A);
static V b63(V x_414, V P_415);
static V w63(V *E, int n, const V *A);
static V b68(V *E, V k_437);
static V w68(V *E, int n, const V *A);
static V b67(V *E, V o_435, V i_436);
static V w67(V *E, int n, const V *A);
static V b69(V *E, V k_440);
static V w69(V *E, int n, const V *A);
static V b65(V x_423, V H_424, V ink_425, V back_426);
static V w65(V *E, int n, const V *A);
static V b70(V x_441, V H_442, V ink_443, V back_444);
static V w70(V *E, int n, const V *A);
static void s71(void);
static V b80(V *E, V q_501, V i_502);
static V w80(V *E, int n, const V *A);
static V b79(V g_490, V n_491, V x_492, V y_493, float h_494, float pen_495, V ink_496, V r_497, V sx_498, V rim_499);
static V w79(V *E, int n, const V *A);
static V b81(V g_503, float v_504, V two_505, float x_506, V y_507, float h_508, V pen_509, V gap_510, V ink_511);
static V w81(V *E, int n, const V *A);
static V b82(V g_514, V x_515, V y_516, V r_517, V c_518);
static V w82(V *E, int n, const V *A);
static float b77(V a_486, float r_487);
static V w77(V *E, int n, const V *A);
static float b78(V a_488, float r_489);
static V w78(V *E, int n, const V *A);
static V b86(V g_535, V a_536, V r_537);
static V w86(V *E, int n, const V *A);
static float b74(V v_480);
static V w74(V *E, int n, const V *A);
static float b76(V v_484);
static V w76(V *E, int n, const V *A);
static float b75(float a_481, float b_482, float k_483);
static V w75(V *E, int n, const V *A);
static V b85(V g_531, float a_532, V f_533);
static V w85(V *E, int n, const V *A);
static V b84(V g_525, V x_526, V y_527, V r_528, V w_529, V c_530);
static V w84(V *E, int n, const V *A);
static V b88(V *E);
static V w88(V *E, int n, const V *A);
static V b83(V g_519, V a_520, V r0_521, V r1_522, V pen_523, V c_524);
static V w83(V *E, int n, const V *A);
static V b87(V g_538, V how_539, float s_540, V from_541);
static V w87(V *E, int n, const V *A);
static V b96(V *E, V w_589);
static V w96(V *E, int n, const V *A);
static V b95(V *E, V g_578, V a_579, float tip_580, V U_581, V full_582);
static V w95(V *E, int n, const V *A);
static V b97(V *E, V g_592, V s_593);
static V w97(V *E, int n, const V *A);
static V b98(V *E, V g_597, V s_598);
static V w98(V *E, int n, const V *A);
static V b100(V *E);
static V w100(V *E, int n, const V *A);
static V b99(V *E, V g_601, V s_602);
static V w99(V *E, int n, const V *A);
static V b102(V *E, V v_615, V i_616);
static V w102(V *E, int n, const V *A);
static V b101(V *E, V g_609, V s_610);
static V w101(V *E, int n, const V *A);
static V b103(V *E, float i_617, V target_618);
static V w103(V *E, int n, const V *A);
static V b105(V *E, V v_646, V i_647);
static V w105(V *E, int n, const V *A);
static V b107(V *E, V i_660);
static V w107(V *E, int n, const V *A);
static V b108(V *E, V i_661, V j_662, V k_663);
static V w108(V *E, int n, const V *A);
static V b106(V *E, V e_650);
static V w106(V *E, int n, const V *A);
static V b104(V *E, V g_633, V s_634);
static V w104(V *E, int n, const V *A);
static V b90(V g_570, V H_571, V ink_572, V back_573);
static V w90(V *E, int n, const V *A);
static float b91(V *E, float q_574);
static V w91(V *E, int n, const V *A);
static V b92(V *E);
static V w92(V *E, int n, const V *A);
static V b93(V v_576);
static V w93(V *E, int n, const V *A);
static V b94(V *E);
static V w94(V *E, int n, const V *A);
static V b109(V *E, V dt_667);
static V w109(V *E, int n, const V *A);
static V b110(V *E, V g_671);
static V w110(V *E, int n, const V *A);
static V b89(V opt_547);
static V w89(V *E, int n, const V *A);
static V part51(void);
static V part52(void);
static V part53(void);
static V part54(void);
static V part55(void);
static V part56(void);
static void s111(void);
static V b125(V a_779);
static V w125(V *E, int n, const V *A);
static bool b115(V *E, V p_765);
static V w115(V *E, int n, const V *A);
static V b114(V id_764);
static V w114(V *E, int n, const V *A);
static V b116(V id_766, V name_767);
static V w116(V *E, int n, const V *A);
static bool b118(V a_769);
static V w118(V *E, int n, const V *A);
static V b117(V p_768);
static V w117(V *E, int n, const V *A);
static V b122(V a_778);
static V w122(V *E, int n, const V *A);
static V b121(V id_774, V style_775, V c_776, V more_777);
static V w121(V *E, int n, const V *A);
static V b120(V pal_772, V hex_773);
static V w120(V *E, int n, const V *A);
static V b123();
static V w123(V *E, int n, const V *A);
static V b124();
static V w124(V *E, int n, const V *A);
static V b126(V av_780, V id_781, V attr_782, V v_783);
static V w126(V *E, int n, const V *A);
static float b128(V *E);
static V w128(V *E, int n, const V *A);
V js_dice(V);
static V b127(float seed_789);
static V w127(V *E, int n, const V *A);
static float b130(V *E, float n_801);
static V w130(V *E, int n, const V *A);
static float b131(V *E, float w_802);
static V w131(V *E, int n, const V *A);
static V b132(V *E, V l_803);
static V w132(V *E, int n, const V *A);
static V b133(V *E, V id_806, V p_857);
static V w133(V *E, int n, const V *A);
static V b134(V *E, V id_808, float chance_809);
static V w134(V *E, int n, const V *A);
static V b129(V seed_792);
static V w129(V *E, int n, const V *A);
static V b137(V *E, V a_812);
static V w137(V *E, int n, const V *A);
static V b136(V p_811);
static V w136(V *E, int n, const V *A);
static V b135(V l_810);
static V w135(V *E, int n, const V *A);
static bool b147(V p_826);
static V w147(V *E, int n, const V *A);
static bool b143(V k_818);
static V w143(V *E, int n, const V *A);
static V b146(V text_822);
static V w146(V *E, int n, const V *A);
static V b119(V p_770, V attr_771);
static V w119(V *E, int n, const V *A);
static bool b138(V p_813);
static V w138(V *E, int n, const V *A);
static bool b139(V p_814);
static V w139(V *E, int n, const V *A);
static V b140(V p_815);
static V w140(V *E, int n, const V *A);
static V b141(V p_816);
static V w141(V *E, int n, const V *A);
static bool b142(V p_817);
static V w142(V *E, int n, const V *A);
static V b145(V *E, V p_865);
static V w145(V *E, int n, const V *A);
static V b144(V av_819);
static V w144(V *E, int n, const V *A);
static V b148(V av_832);
static V w148(V *E, int n, const V *A);
static V b149(V av_833, V id_834, V attr_835);
static V w149(V *E, int n, const V *A);
static V b150(V av_836, V id_837);
static V w150(V *E, int n, const V *A);
static V b151(V av_838, V id_839);
static V w151(V *E, int n, const V *A);
static V b152(V av_840, V id_841);
static V w152(V *E, int n, const V *A);
static V part57(void);
static void s153(void);
static float b164(V *E, float a_926, float b_927);
static V w164(V *E, int n, const V *A);
static V b165(V *E);
static V w165(V *E, int n, const V *A);
static V b167(V *E, V m_937);
static V w167(V *E, int n, const V *A);
static V b156(V p_949);
static V w156(V *E, int n, const V *A);
static V b166(V *E);
static V w166(V *E, int n, const V *A);
static V b168(V *E, V P_938, V dt_939);
static V w168(V *E, int n, const V *A);
static V b157(V P_898);
static V w157(V *E, int n, const V *A);
static V b169();
static V w169(V *E, int n, const V *A);
static V b163(V seed_915);
static V w163(V *E, int n, const V *A);
static V b159(V p_976);
static V w159(V *E, int n, const V *A);
static V b158(V id_899, V name_900, V group_901, V keys_902, V more_903);
static V w158(V *E, int n, const V *A);
static V b161(V *E, V p_981);
static V w161(V *E, int n, const V *A);
static V b160(V len_906, V keys_907, V on_908);
static V w160(V *E, int n, const V *A);
static V b162(V p_994);
static V w162(V *E, int n, const V *A);
static bool b171(V *E, V m_948);
static V w171(V *E, int n, const V *A);
static V b170(V id_947);
static V w170(V *E, int n, const V *A);
static V part59(void);
static V part60(void);
static V part61(void);
static V part62(void);
static V part63(void);
static V part67(void);
static V part73(void);
static V part74(void);
static V part79(void);
static V part80(void);
static V part81(void);
static V part84(void);
static V part85(void);
static V part86(void);
static V part92(void);
static V part94(void);
static V part95(void);
static V part97(void);
static V part98(void);
static V part101(void);
static V part102(void);
static void s172(void);
static float b176(float a_1071, float b_1072, float k_1073);
static V w176(V *E, int n, const V *A);
static V b185(V av_1090);
static V w185(V *E, int n, const V *A);
static V b179(V a_1078, V b_1079);
static V w179(V *E, int n, const V *A);
static float b181(V a_1082);
static V w181(V *E, int n, const V *A);
static V b182(V a_1083, V or_1084);
static V w182(V *E, int n, const V *A);
static V b178(V a_1075, V b_1076, float k_1077);
static V w178(V *E, int n, const V *A);
static float b180(V a_1080, V b_1081);
static V w180(V *E, int n, const V *A);
static V b183(V a_1086, V b_1087);
static V w183(V *E, int n, const V *A);
static V b187(V a_1099, V t_1100, float l_1101, V pole_1102);
static V w187(V *E, int n, const V *A);
static float b175(float v_1068, float a_1069, float b_1070);
static V w175(V *E, int n, const V *A);
static V b189(V i_1152, V D_1153);
static V w189(V *E, int n, const V *A);
static V b188(V P_1106, V D_1107);
static V w188(V *E, int n, const V *A);
static float b192(V *E, V v_1160, V i_1161);
static V w192(V *E, int n, const V *A);
static V b191(V a_1155, V b_1156, V k_1157);
static V w191(V *E, int n, const V *A);
static float b177(float k_1074);
static V w177(V *E, int n, const V *A);
static float b190(V q_1154);
static V w190(V *E, int n, const V *A);
static V b193(V M_1162, float t_1163, V D_1164, V carry_1165);
static V w193(V *E, int n, const V *A);
static V b194(V D_1183);
static V w194(V *E, int n, const V *A);
static V b195(V D_1184);
static V w195(V *E, int n, const V *A);
static V b197(V *E, V a_1187);
static V w197(V *E, int n, const V *A);
static V b199(V v_1191);
static V w199(V *E, int n, const V *A);
static V b198(V *E, V M_1189, V then_1190);
static V w198(V *E, int n, const V *A);
static V b201(V *E, V s_1195, V i_1196);
static V w201(V *E, int n, const V *A);
static bool b202(V s_1199);
static V w202(V *E, int n, const V *A);
static V b215(V r_1262, V u_1263, V or_1264);
static V w215(V *E, int n, const V *A);
static V b214(V q_1257, V D_1258);
static V w214(V *E, int n, const V *A);
static V b218(V a_1271, V F_1272, float x_1273, float y_1274, float z_1275, float k_1276);
static V w218(V *E, int n, const V *A);
static V b216(V F_1265, V v_1266, float k_1267);
static V w216(V *E, int n, const V *A);
static V b219(V a_1282, V b_1283);
static V w219(V *E, int n, const V *A);
static V b220(V u_1285, V a_1286, V was_1287, V most_1288);
static V w220(V *E, int n, const V *A);
static V b221(V s_1290);
static V w221(V *E, int n, const V *A);
static V b223();
static V w223(V *E, int n, const V *A);
static V b222(V s_1302, V f_1303, V F_1304, V D_1305);
static V w222(V *E, int n, const V *A);
static V b224(V H_1363, V f_1364, V q_1365);
static V w224(V *E, int n, const V *A);
static V b225(V B_1390, V G0_1391);
static V w225(V *E, int n, const V *A);
static V b217(V B_1268);
static V w217(V *E, int n, const V *A);
static V b200(V *E);
static V w200(V *E, int n, const V *A);
static V b203(V *E, V p_1200);
static V w203(V *E, int n, const V *A);
static V b204(V *E, V p_1206);
static V w204(V *E, int n, const V *A);
static V b205(V *E);
static V w205(V *E, int n, const V *A);
static V b210(V *E, V v_1232, V i_1233);
static V w210(V *E, int n, const V *A);
static V b211(V v_1234);
static V w211(V *E, int n, const V *A);
static V b212();
static V w212(V *E, int n, const V *A);
static V b213(V a_1235);
static V w213(V *E, int n, const V *A);
static V b208(V a_1208, V b_1209, float l_1210, V both_1211);
static V w208(V *E, int n, const V *A);
static V b209(V B_1217);
static V w209(V *E, int n, const V *A);
static V b206(V *E, V dt_1207);
static V w206(V *E, int n, const V *A);
static V b207(V *E);
static V w207(V *E, int n, const V *A);
static V b196(V av_1185);
static V w196(V *E, int n, const V *A);
static V b227(V *E);
static V w227(V *E, int n, const V *A);
static V b228(V *E);
static V w228(V *E, int n, const V *A);
static V b226(V B_1400, V av_1401);
static V w226(V *E, int n, const V *A);
static V b230();
static V w230(V *E, int n, const V *A);
static V b229(V av_1407, V move_1408, float t_1409, V show_1410);
static V w229(V *E, int n, const V *A);
static V b184(V a_1088, V b_1089);
static V w184(V *E, int n, const V *A);
static V b186(V D_1098);
static V w186(V *E, int n, const V *A);
static void s231(void);
static V b243(V p_1710, V w_1711, V c_1712, V close_1713);
static V w243(V *E, int n, const V *A);
static V b244(V p_1715, V c_1716, V round_1717);
static V w244(V *E, int n, const V *A);
static V b245(V x_1719, V y_1720, V r_1721, V c_1722);
static V w245(V *E, int n, const V *A);
static V b246(V x_1723, V y_1724, V a_1725, V b_1726, V turn_1727, V c_1728);
static V w246(V *E, int n, const V *A);
static V b254(V *E, V v_1789);
static V w254(V *E, int n, const V *A);
static V b242(V p_1709);
static V w242(V *E, int n, const V *A);
static V b255(V *E, float x_1790, float y_1791);
static V w255(V *E, int n, const V *A);
static V b256(V *E, float x_1792, float y_1793, float z_1794);
static V w256(V *E, int n, const V *A);
static V b257(V *E, V x_1795, V y_1796, V z_1797);
static V w257(V *E, int n, const V *A);
static V b253(V B_1768);
static V w253(V *E, int n, const V *A);
static V b258(V H_1800, V x_1801, V y_1802, float size_1803, V fn_1804, V z_1805);
static V w258(V *E, int n, const V *A);
static V b260(V *E, V q_1835);
static V w260(V *E, int n, const V *A);
static V b261(V q_1837);
static V w261(V *E, int n, const V *A);
static float b262(V *E, float a_1839);
static V w262(V *E, int n, const V *A);
static V b263(V *E, V q_1840);
static V w263(V *E, int n, const V *A);
static V b259(V H_1811, V height_1812, float fat_1813, V c_1814, V under_1815);
static V w259(V *E, int n, const V *A);
static V b265(V *E, V p_2883);
static V w265(V *E, int n, const V *A);
static V b266(V __1853, V i_1854);
static V w266(V *E, int n, const V *A);
static V b267(V *E, V e_1855);
static V w267(V *E, int n, const V *A);
static V b264(V H_1845, V list_1846, V c_1847);
static V w264(V *E, int n, const V *A);
static V b277(float v_1891);
static V w277(V *E, int n, const V *A);
static V b278(float v_1892);
static V w278(V *E, int n, const V *A);
static V b280(V *E, V at_1906, V n_1907, float step_1908, float w_1909, V more_1910);
static V w280(V *E, int n, const V *A);
static V b281(V a_1911, V y_1912, float r_1913);
static V w281(V *E, int n, const V *A);
static V b279(V av_1893, V D_1894);
static V w279(V *E, int n, const V *A);
static float b283(V *E, V j_1952);
static V w283(V *E, int n, const V *A);
static V b235(V *E, V i_1691);
static V w235(V *E, int n, const V *A);
static V b234(V h_1690);
static V w234(V *E, int n, const V *A);
static V b237(V *E, V v_1697, V i_1698);
static V w237(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b236(V a_1692, V b_1693, V k_1694);
static V w236(V *E, int n, const V *A);
V js_lum(V);
static float b238(V h_1699);
static V w238(V *E, int n, const V *A);
static V b239(V h_1703, V k_1704);
static V w239(V *E, int n, const V *A);
static V b282(V s_1937, V c_1938);
static V w282(V *E, int n, const V *A);
static float b285(V *E, V j_1972);
static V w285(V *E, int n, const V *A);
static float b286(V *E, V j_1976);
static V w286(V *E, int n, const V *A);
static V b284(V tips_1959, V base_1960, float bend_1961);
static V w284(V *E, int n, const V *A);
static V b288(V *E, V v_1989);
static V w288(V *E, int n, const V *A);
static V b289(V *E, V t_2044);
static V w289(V *E, int n, const V *A);
static V b290(V *E, V t_2045);
static V w290(V *E, int n, const V *A);
static V b291(V *E, V t_2048, V i_2049);
static V w291(V *E, int n, const V *A);
static V b292(V *E, V t_2051);
static V w292(V *E, int n, const V *A);
static V b293(V *E, V t_2052, V i_2053);
static V w293(V *E, int n, const V *A);
static V b294(V *E, V t_2054);
static V w294(V *E, int n, const V *A);
static V b295(V *E, V t_2058);
static V w295(V *E, int n, const V *A);
static V b269(V a_1875, V b_1876);
static V w269(V *E, int n, const V *A);
static V b268(V p_1862, float n_1863);
static V w268(V *E, int n, const V *A);
static V b287(V B_1977, V H_1978, V back_1979);
static V w287(V *E, int n, const V *A);
static V b298(V c_2065, V w_2066, V p_2923);
static V w298(V *E, int n, const V *A);
static V b300(float r_2074);
static V w300(V *E, int n, const V *A);
static V b240(V h_1705);
static V w240(V *E, int n, const V *A);
static V b299(float r_2069, float k_2070);
static V w299(V *E, int n, const V *A);
static V b301(V kind_2075, V m_2076, V c_2077, V skin_2078, float shut_2079, V look_2080);
static V w301(V *E, int n, const V *A);
static V b302(V kind_2095, V m_2096, V c_2097);
static V w302(V *E, int n, const V *A);
static V b303(V kind_2099, V c_2100, V dark_2101);
static V w303(V *E, int n, const V *A);
static V b305(V *E, V w_2109, float h_2110, V y_2111, V teeth_2112);
static V w305(V *E, int n, const V *A);
static V b304(V kind_2102, V c_2103, V ink_2104, float open_2105);
static V w304(V *E, int n, const V *A);
static V b270(float a_1877, V l_1878);
static V w270(V *E, int n, const V *A);
static V b308(V *E, V a_2124);
static V w308(V *E, int n, const V *A);
static V b307(V top_2122, V side_2123);
static V w307(V *E, int n, const V *A);
static V b309(V *E);
static V w309(V *E, int n, const V *A);
static V b310(V *E, V t_2128);
static V w310(V *E, int n, const V *A);
static V b311(V *E);
static V w311(V *E, int n, const V *A);
static V b312(V *E);
static V w312(V *E, int n, const V *A);
static V b313(V *E);
static V w313(V *E, int n, const V *A);
static V b314(V *E, V p_2959);
static V w314(V *E, int n, const V *A);
static V b315(V *E, V q_2137);
static V w315(V *E, int n, const V *A);
static V b306(V B_2115, V H_2116, V L_2117);
static V w306(V *E, int n, const V *A);
static V b316(V B_2138, V H_2139, float m_2140, V near_2141);
static V w316(V *E, int n, const V *A);
static V b318(V *E);
static V w318(V *E, int n, const V *A);
static V b319(V *E, V p_2960);
static V w319(V *E, int n, const V *A);
static bool b320(V q_2167);
static V w320(V *E, int n, const V *A);
static V b321(V *E, V q_2168);
static V w321(V *E, int n, const V *A);
static V b322(V *E);
static V w322(V *E, int n, const V *A);
static V b317(V B_2149, V H_2150);
static V w317(V *E, int n, const V *A);
static V b324(V *E);
static V w324(V *E, int n, const V *A);
static V b323(V B_2177, V H_2178, V skin_2179);
static V w323(V *E, int n, const V *A);
static V b326(V *E, V b_2194);
static V w326(V *E, int n, const V *A);
static V b327(V *E, V b_2195);
static V w327(V *E, int n, const V *A);
static V b329(V *E);
static V w329(V *E, int n, const V *A);
static V b328(V *E, V b_2196);
static V w328(V *E, int n, const V *A);
static V b331(V *E);
static V w331(V *E, int n, const V *A);
static V b330(V *E, V b_2198);
static V w330(V *E, int n, const V *A);
static V b333(V *E);
static V w333(V *E, int n, const V *A);
static V b332(V *E, V b_2202);
static V w332(V *E, int n, const V *A);
static V b335(V *E);
static V w335(V *E, int n, const V *A);
static V b334(V *E, V b_2208);
static V w334(V *E, int n, const V *A);
static V b325(V B_2188, V L_2189);
static V w325(V *E, int n, const V *A);
static V b337(V *E, float m_2221, float x_2222, float w_2223, float h_2224, float d_2225, V col_2226, float round_2227);
static V w337(V *E, int n, const V *A);
static V b338(V *E, V p_3000);
static V w338(V *E, int n, const V *A);
static V b339(V *E, V p_3001);
static V w339(V *E, int n, const V *A);
static V b340(V *E, V t_2258);
static V w340(V *E, int n, const V *A);
static V b341(V *E, V t_2260);
static V w341(V *E, int n, const V *A);
static V b336(V B_2210, V H_2211, V back_2212);
static V w336(V *E, int n, const V *A);
static V b241(V av_1706, V id_1707, V c_1708);
static V w241(V *E, int n, const V *A);
static V b343(V *E, float k_2278, V y_2279);
static V w343(V *E, int n, const V *A);
static V b345(V *E);
static V w345(V *E, int n, const V *A);
static V b344(V *E, V y_2280, V r_2281, V z0_2282, V col_2283, V hole_2284);
static V w344(V *E, int n, const V *A);
static V b347(V *E, V p_3010);
static V w347(V *E, int n, const V *A);
static V b346(V *E, float m_2285, V col_2286);
static V w346(V *E, int n, const V *A);
static V b348(V *E, V r_2299, V y_2300, V col_2301, float w_2302);
static V w348(V *E, int n, const V *A);
static V b349(V *E, float h_2307, float r_2308);
static V w349(V *E, int n, const V *A);
static V b350(V *E, V x_2316, V i_2317);
static V w350(V *E, int n, const V *A);
static float b351(V *E);
static V w351(V *E, int n, const V *A);
static float b352(V *E, float a_2321);
static V w352(V *E, int n, const V *A);
static float b353(V *E, float a_2322);
static V w353(V *E, int n, const V *A);
static float b354(V *E, V a_2323);
static V w354(V *E, int n, const V *A);
static V b355(V *E, V t_2327);
static V w355(V *E, int n, const V *A);
static V b356(V *E, V t_2341);
static V w356(V *E, int n, const V *A);
static V b357(V q_2342, V t_2343);
static V w357(V *E, int n, const V *A);
static float b358(V a_2344, V b_2345);
static V w358(V *E, int n, const V *A);
static V b360(V *E, V q_2348);
static V w360(V *E, int n, const V *A);
static V b359(V *E, V p_3017);
static V w359(V *E, int n, const V *A);
static V b361(V *E);
static V w361(V *E, int n, const V *A);
static V b362(V *E, V t_2363);
static V w362(V *E, int n, const V *A);
static V b363(V *E, V t_2383);
static V w363(V *E, int n, const V *A);
static V b364(V *E, V t_2387);
static V w364(V *E, int n, const V *A);
static V b249(V *E, V j_1749);
static V w249(V *E, int n, const V *A);
static V b248(V a_1742, V e_1743, V b_1744, float n_1745, float k_1746);
static V w248(V *E, int n, const V *A);
static V b365(V a_2389);
static V w365(V *E, int n, const V *A);
static V b366(V *E, V p_3057);
static V w366(V *E, int n, const V *A);
static V b342(V B_2261, V H_2262, V back_2263);
static V w342(V *E, int n, const V *A);
static float b368(V *E, float v_2416);
static V w368(V *E, int n, const V *A);
static V b369(V *E, V v_2417);
static V w369(V *E, int n, const V *A);
static V b370(V *E, V v_2418);
static V w370(V *E, int n, const V *A);
static V b371(V *E, float v_2423);
static V w371(V *E, int n, const V *A);
static V b372(V *E, V v_2424, V a_2425, V more_2426);
static V w372(V *E, int n, const V *A);
static V b373(V *E, V v_2432, float n_2433, V more_2434);
static V w373(V *E, int n, const V *A);
static V b367(V B_2401);
static V w367(V *E, int n, const V *A);
static float b376(V a_2450, V b_2451);
static V w376(V *E, int n, const V *A);
static float b377(V o_2452, V a_2453, V b_2454);
static V w377(V *E, int n, const V *A);
static V b375(V p_2447);
static V w375(V *E, int n, const V *A);
static V b379(V *E, V v_2469);
static V w379(V *E, int n, const V *A);
static V b378(V T_2458, V v0_2459, V v1_2460, float more_2461, V c_2462, float round_2463);
static V w378(V *E, int n, const V *A);
static V b381(V *E, V c_2494);
static V w381(V *E, int n, const V *A);
static V b386(V *E, V c_2541);
static V w386(V *E, int n, const V *A);
static V b252(V *E, V v_1765, V j_1766);
static V w252(V *E, int n, const V *A);
static V b251(V *E, float t_1762);
static V w251(V *E, int n, const V *A);
static V b250(V p_1756, V a_1757, V b_1758);
static V w250(V *E, int n, const V *A);
static V b387(V p_2546);
static V w387(V *E, int n, const V *A);
static V b385(V *E, V b_2529);
static V w385(V *E, int n, const V *A);
static V b384(V B_2514, V m_2515, V L_2516, V far_2517, V over_2518);
static V w384(V *E, int n, const V *A);
static V b383(V *E, V v_2510);
static V w383(V *E, int n, const V *A);
static V b382(V *E, V b_2495);
static V w382(V *E, int n, const V *A);
static V b380(V B_2484, V m_2485, V L_2486, V far_2487);
static V w380(V *E, int n, const V *A);
static V b389(V *E, V x0_2581, V y0_2582, V x1_2583, V y1_2584, V w_2585, V col_2586);
static V w389(V *E, int n, const V *A);
static V b390(V *E, V x_2587, V w_2588, V col_2589);
static V w390(V *E, int n, const V *A);
static V b388(V B_2556, V m_2557, V far_2558);
static V w388(V *E, int n, const V *A);
static V b392(V *E, V c_2617);
static V w392(V *E, int n, const V *A);
static V b393(V *E, V b_2618);
static V w393(V *E, int n, const V *A);
static V b394(V *E, V b_2619);
static V w394(V *E, int n, const V *A);
static V b374(V c_2446);
static V w374(V *E, int n, const V *A);
static V b395(V *E, V b_2620);
static V w395(V *E, int n, const V *A);
static V b396(V *E, V b_2636);
static V w396(V *E, int n, const V *A);
static V b391(V B_2606, V m_2607, V L_2608, V far_2609);
static V w391(V *E, int n, const V *A);
static V b398(V *E, V b_2643);
static V w398(V *E, int n, const V *A);
static V b400(V *E, V v_2657, V a_2658, V k_2659);
static V w400(V *E, int n, const V *A);
static V b401(V *E, V v_2661, float w_2662, V col_2663);
static V w401(V *E, int n, const V *A);
static V b402(V *E, V v_2668, V a_2669);
static V w402(V *E, int n, const V *A);
static V b403(V *E, V v_2677);
static V w403(V *E, int n, const V *A);
static V b404(V *E, float d_2687, V w_2688, V col_2689);
static V w404(V *E, int n, const V *A);
static V b399(V *E, V b_2645);
static V w399(V *E, int n, const V *A);
static V b397(V B_2637, V L_2638, V T_2639);
static V w397(V *E, int n, const V *A);
static V b406(V s_2721, V p_2722);
static V w406(V *E, int n, const V *A);
static V b407(V s_2723, V p_2724);
static V w407(V *E, int n, const V *A);
static V b405(V B_2713);
static V w405(V *E, int n, const V *A);
static bool b410(V s_2733);
static V w410(V *E, int n, const V *A);
static V b409(V B_2729);
static V w409(V *E, int n, const V *A);
static V b408(V b_2727, V i_2728);
static V w408(V *E, int n, const V *A);
static V b413(V *E, V v_2752);
static V w413(V *E, int n, const V *A);
static V b414(V *E, V v_2753, V fn_2754);
static V w414(V *E, int n, const V *A);
static V b415(V *E);
static V w415(V *E, int n, const V *A);
static V b416(V *E);
static V w416(V *E, int n, const V *A);
static V b417(V *E, V v0_2757, V v1_2758, float n_2759, float w_2760, V col_2761);
static V w417(V *E, int n, const V *A);
static V b418(V *E);
static V w418(V *E, int n, const V *A);
static V b419(V *E, V q_2774, float i_2775);
static V w419(V *E, int n, const V *A);
static V b420(V *E);
static V w420(V *E, int n, const V *A);
static V b412(V *E, V b_2741);
static V w412(V *E, int n, const V *A);
static V b411(V B_2738, V L_2739, V T_2740);
static V w411(V *E, int n, const V *A);
static V b422(V *E, float k_2792);
static V w422(V *E, int n, const V *A);
static V b423(V *E, V k_2793, V fn_2794);
static V w423(V *E, int n, const V *A);
static bool b424(V v_2800);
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
static V b421(V B_2778);
static V w421(V *E, int n, const V *A);
static V b431(V *E, V part_2830, V fn_2831);
static V w431(V *E, int n, const V *A);
static bool b432(V *E, V m_2832);
static V w432(V *E, int n, const V *A);
static bool b433(V *E, V m_2833);
static V w433(V *E, int n, const V *A);
static bool b434(V *E, V m_2834);
static V w434(V *E, int n, const V *A);
static V b297(V *E, V s_2063, float i_2064);
static V w297(V *E, int n, const V *A);
static V b296(V B_2060, V front_2061);
static V w296(V *E, int n, const V *A);
static V b436(V b_2837);
static V w436(V *E, int n, const V *A);
static V b435(V *E);
static V w435(V *E, int n, const V *A);
static V b439(V *E, V s_2839);
static V w439(V *E, int n, const V *A);
static V b438(V b_2838);
static V w438(V *E, int n, const V *A);
static V b437(V *E);
static V w437(V *E, int n, const V *A);
static V b441(V *E, V b_2841);
static V w441(V *E, int n, const V *A);
static V b442(V *E, V b_2842);
static V w442(V *E, int n, const V *A);
static V b443(V *E, V b_2843);
static V w443(V *E, int n, const V *A);
static V b444(V *E, V b_2845);
static V w444(V *E, int n, const V *A);
static V b445(V *E, V b_2848);
static V w445(V *E, int n, const V *A);
static V b446(V *E, V b_2850);
static V w446(V *E, int n, const V *A);
static V b447(V *E, V b_2851);
static V w447(V *E, int n, const V *A);
static V b448(V b_2852);
static V w448(V *E, int n, const V *A);
static V b449(V b_2853);
static V w449(V *E, int n, const V *A);
static V b450(V *E, V b_2854);
static V w450(V *E, int n, const V *A);
static V b451(V *E, V b_2855);
static V w451(V *E, int n, const V *A);
static V b440(V *E);
static V w440(V *E, int n, const V *A);
static V b452(V b_2858);
static V w452(V *E, int n, const V *A);
static V b453(V b_2859);
static V w453(V *E, int n, const V *A);
static V b430(V ctx_2807, V B_2808, V cam_2809, V slide_2810);
static V w430(V *E, int n, const V *A);
static V b454(V B_2863, V view_2864, float R_2865, float cx_2866, V cy_2867, float follow_2868);
static V w454(V *E, int n, const V *A);
static V b247(V a_1729, V b_1730, V c_1731, V d_1732, float n_1733);
static V w247(V *E, int n, const V *A);
static V b272(V *E, V a_1886);
static V w272(V *E, int n, const V *A);
static V b271(V p_3315);
static V w271(V *E, int n, const V *A);
static V b273(V a_1887);
static V w273(V *E, int n, const V *A);
static V b274(V a_1888);
static V w274(V *E, int n, const V *A);
static V b275(V a_1889);
static V w275(V *E, int n, const V *A);
static V b276(V a_1890);
static V w276(V *E, int n, const V *A);
static V part105(void);
static V part106(void);
static V part107(void);
static V part108(void);
static V part109(void);
static void s455(void);
static V b464(V *E, V B_3352, V dt_3353, V at_3354);
static V w464(V *E, int n, const V *A);
static V b463();
static V w463(V *E, int n, const V *A);
static V b465(V av_3357, V on_3358);
static V w465(V *E, int n, const V *A);
static V b468(V *E, V g_3373, V x_3374, V y_3375, V r_3376, V lx_3377, V ly_3378);
static V w468(V *E, int n, const V *A);
static V b469(V *E, V dt_3379);
static V w469(V *E, int n, const V *A);
static V b470(V *E, V g_3380, V r_3381, V eye_3382, V lx_3383, V ly_3384);
static V w470(V *E, int n, const V *A);
static V b471(V *E, V g_3385, V x_3386, V y_3387, float k_3388, V p_3389);
static V w471(V *E, int n, const V *A);
static V b467(V FACE_3369);
static V w467(V *E, int n, const V *A);
static V b473(V *E, V g_3398, V x_3399, V y_3400, V r_3401);
static V w473(V *E, int n, const V *A);
static V b474(V *E, V dt_3402);
static V w474(V *E, int n, const V *A);
static V b475(V *E, V g_3403, V r_3404, V eye_3405, V lx_3406, V ly_3407);
static V w475(V *E, int n, const V *A);
static V b476(V *E, V g_3408, V x_3409, V y_3410, float k_3411, V p_3412);
static V w476(V *E, int n, const V *A);
static V b472(V B_3394);
static V w472(V *E, int n, const V *A);
static float b458(float n_3346);
static V w458(V *E, int n, const V *A);
static V b461(V *E);
static V w461(V *E, int n, const V *A);
static V b460(V *E);
static V w460(V *E, int n, const V *A);
static V b459(V m_3347);
static V w459(V *E, int n, const V *A);
static V b462(V B_3348, V m_3349);
static V w462(V *E, int n, const V *A);
static int b466(V av_3365);
static V w466(V *E, int n, const V *A);
static bool b477(V minute_3413, float second_3414);
static V w477(V *E, int n, const V *A);
static float b478(float t_3415);
static V w478(V *E, int n, const V *A);
static V b482(V *E, V av_3443);
static V w482(V *E, int n, const V *A);
static V b484(V *E);
static V w484(V *E, int n, const V *A);
static V b485(V *E);
static V w485(V *E, int n, const V *A);
static V b486(V *E);
static V w486(V *E, int n, const V *A);
static bool b480(V m_3441);
static V w480(V *E, int n, const V *A);
static bool b481(V m_3442);
static V w481(V *E, int n, const V *A);
static V b483(V *E, V g_3445);
static V w483(V *E, int n, const V *A);
static V b487(V *E, V dt_3451);
static V w487(V *E, int n, const V *A);
static V b489(V *E, V c_3463);
static V w489(V *E, int n, const V *A);
static V b488(V *E, V g_3458, V y_3459, V k_3460);
static V w488(V *E, int n, const V *A);
static bool b490(V *E);
static V w490(V *E, int n, const V *A);
static V b479(V opt_3416);
static V w479(V *E, int n, const V *A);
static void s491(void);
static V b503(V *E, V way_3578);
static V w503(V *E, int n, const V *A);
static V b504(V *E, V av_3580);
static V w504(V *E, int n, const V *A);
static V b505(V *E, V way_3581);
static V w505(V *E, int n, const V *A);
static V b506(V *E, V i_3583);
static V w506(V *E, int n, const V *A);
static V b508(V *E, V i_3586, V a_3587);
static V w508(V *E, int n, const V *A);
static bool b510(V p_3590);
static V w510(V *E, int n, const V *A);
static V b511(V *E);
static V w511(V *E, int n, const V *A);
static V b509(V *E);
static V w509(V *E, int n, const V *A);
static V b512(V *E, V i_3591);
static V w512(V *E, int n, const V *A);
static V b513(V *E, V p_3592);
static V w513(V *E, int n, const V *A);
static float b515(V *E, V s_3595);
static V w515(V *E, int n, const V *A);
static V b514(V *E);
static V w514(V *E, int n, const V *A);
static V b523(V *E);
static V w523(V *E, int n, const V *A);
static V b524(V *E, V p_3599);
static V w524(V *E, int n, const V *A);
static V b525(V *E, V p_3600);
static V w525(V *E, int n, const V *A);
static V b526(V *E);
static V w526(V *E, int n, const V *A);
static V b529(V *E);
static V w529(V *E, int n, const V *A);
static V b528(V *E, V p_3626);
static V w528(V *E, int n, const V *A);
static V b530(V *E, V k_3632);
static V w530(V *E, int n, const V *A);
static V b531(V *E, V t_3635, V x_3636, V y_3637, V px_3638, V weight_3639, V c_3640, V a_3641);
static V w531(V *E, int n, const V *A);
static V b534(V *E);
static V w534(V *E, int n, const V *A);
static V b535(V *E, V dt_3651);
static V w535(V *E, int n, const V *A);
static V b537(V *E, V r_3678, V w_3679, V c_3680);
static V w537(V *E, int n, const V *A);
static float b538(float v_3681);
static V w538(V *E, int n, const V *A);
static float b539(V *E, V i_3684, V big_3685);
static V w539(V *E, int n, const V *A);
static V b540(V *E, float i_3686);
static V w540(V *E, int n, const V *A);
static V b541(V *E, V i_3687, V x_3688);
static V w541(V *E, int n, const V *A);
static V b542(V *E, V n_3711);
static V w542(V *E, int n, const V *A);
static V b543(V *E, V l_3712);
static V w543(V *E, int n, const V *A);
static V b544(V s_3713, V v_3714);
static V w544(V *E, int n, const V *A);
static V b545(V *E, float v_3715, V i_3716);
static V w545(V *E, int n, const V *A);
static V b546(V *E, V l_3717, V i_3718);
static V w546(V *E, int n, const V *A);
static V b536(V *E, V ctx_3657);
static V w536(V *E, int n, const V *A);
static bool b495(V *E, V m_3574);
static V w495(V *E, int n, const V *A);
static V b494(V *E, V n_3573);
static V w494(V *E, int n, const V *A);
static V b496(V *E);
static V w496(V *E, int n, const V *A);
static V b497(V *E);
static V w497(V *E, int n, const V *A);
static bool b498(V *E);
static V w498(V *E, int n, const V *A);
static V b499(V *E);
static V w499(V *E, int n, const V *A);
static V b500(V *E, float i_3575);
static V w500(V *E, int n, const V *A);
static float b501(V *E, float i_3576);
static V w501(V *E, int n, const V *A);
static V b502(V *E, float i_3577);
static V w502(V *E, int n, const V *A);
static V b507(V *E, V m_3585);
static V w507(V *E, int n, const V *A);
static float b516(V *E, V i_3596);
static V w516(V *E, int n, const V *A);
static V b517(V *E, V p_3597);
static V w517(V *E, int n, const V *A);
static V b518(V *E);
static V w518(V *E, int n, const V *A);
static float b519(V *E);
static V w519(V *E, int n, const V *A);
static V b520(V *E);
static V w520(V *E, int n, const V *A);
static bool b521(V *E);
static V w521(V *E, int n, const V *A);
static V b522(V *E);
static V w522(V *E, int n, const V *A);
static V b527(V *E, V p_3624);
static V w527(V *E, int n, const V *A);
static V b532(V *E, V t_3642, V i_3643, V n_3644);
static V w532(V *E, int n, const V *A);
static V b533(V *E);
static V w533(V *E, int n, const V *A);
static V b547(V *E);
static V w547(V *E, int n, const V *A);
static V b548(V *E);
static V w548(V *E, int n, const V *A);
static V b549(V *E);
static V w549(V *E, int n, const V *A);
static V b550(V *E);
static V w550(V *E, int n, const V *A);
static V b551(V *E, V av_3732);
static V w551(V *E, int n, const V *A);
static bool b553(V *E, V s_3735);
static V w553(V *E, int n, const V *A);
static V b552(V *E, V id_3733, V a_3734);
static V w552(V *E, int n, const V *A);
static bool b555(V *E, V m_3737);
static V w555(V *E, int n, const V *A);
static V b554(V *E, V id_3736);
static V w554(V *E, int n, const V *A);
static V b556(V *E, V v_3738);
static V w556(V *E, int n, const V *A);
static V b557(V *E);
static V w557(V *E, int n, const V *A);
static V b493(V p_3739);
static V w493(V *E, int n, const V *A);
static void s558(void);
static V b561(V *E);
static V w561(V *E, int n, const V *A);
static V b562(V *E);
static V w562(V *E, int n, const V *A);
static V b563(V *E);
static V w563(V *E, int n, const V *A);
static V b564(V *E, float x_3804, float y_3805);
static V w564(V *E, int n, const V *A);
static V b566(V *E, V x_3809, float cx_3810, float cy_3811, float R_3812);
static V w566(V *E, int n, const V *A);
static V b568(V *E, V p_3815, V q_3816);
static V w568(V *E, int n, const V *A);
static V b569(V *E);
static V w569(V *E, int n, const V *A);
static V b567(V *E, V x_3813, V y_3814);
static V w567(V *E, int n, const V *A);
static bool b570(V *E, V dt_3817);
static V w570(V *E, int n, const V *A);
static V b571(V *E);
static V w571(V *E, int n, const V *A);
static V b565(V *E);
static V w565(V *E, int n, const V *A);
static V b573(V *E);
static V w573(V *E, int n, const V *A);
static bool b574(V *E);
static V w574(V *E, int n, const V *A);
static V b575(V *E, V dt_3819);
static V w575(V *E, int n, const V *A);
static V b576(V *E);
static V w576(V *E, int n, const V *A);
static V b577(V *E);
static V w577(V *E, int n, const V *A);
static V b578(V *E);
static V w578(V *E, int n, const V *A);
static V b579(V *E);
static V w579(V *E, int n, const V *A);
static V b580(V *E, V g_3820, V him_3821);
static V w580(V *E, int n, const V *A);
static V b581(V *E, V him_3822);
static V w581(V *E, int n, const V *A);
static bool b582(V *E);
static V w582(V *E, int n, const V *A);
static V b583(V *E, V dt_3824);
static V w583(V *E, int n, const V *A);
static V b584(V *E);
static V w584(V *E, int n, const V *A);
static V b585(V *E);
static V w585(V *E, int n, const V *A);
static V b586(V *E);
static V w586(V *E, int n, const V *A);
static V b587(V *E);
static V w587(V *E, int n, const V *A);
static V b588(V *E, V g_3825, V him_3826);
static V w588(V *E, int n, const V *A);
static V b572(V *E);
static V w572(V *E, int n, const V *A);
static V b590(V *E, V q_3831);
static V w590(V *E, int n, const V *A);
static bool b591();
static V w591(V *E, int n, const V *A);
static V b592(V *E);
static V w592(V *E, int n, const V *A);
static V b593(V *E);
static V w593(V *E, int n, const V *A);
static V b594(V *E);
static V w594(V *E, int n, const V *A);
static bool b595(V *E, V dt_3832);
static V w595(V *E, int n, const V *A);
static V b596(V *E, V x_3833, float cx_3834, float cy_3835, float R_3836);
static V w596(V *E, int n, const V *A);
static V b597();
static V w597(V *E, int n, const V *A);
static V b598(V *E);
static V w598(V *E, int n, const V *A);
static V b589(V *E);
static V w589(V *E, int n, const V *A);
static bool b599(V *E);
static V w599(V *E, int n, const V *A);
static V b600(V *E);
static V w600(V *E, int n, const V *A);
static V b601(V *E);
static V w601(V *E, int n, const V *A);
static V b602(V *E);
static V w602(V *E, int n, const V *A);
static V b560(V api_3792);
static V w560(V *E, int n, const V *A);
static void s603(void);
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
/* the script avatar-shared.js */
static void s2(void) {
set(js_global("window"), W[6], js_objlit(KT[0], Vs({ S(W[0]), S(W[1]), S(W[2]) }), 3), &C[0]);
set(js_global("window"), W[52], js_objlit(KT[6], Vs({ js_objlit(KT[5], Vs({ js_objlit(KT[4], Vs({ S(W[7]), js_arr(nullptr, 0), js_objlit(KT[3], Vs({ S(W[8]), S(W[9]), S(W[10]), S(W[11]), S(W[12]), S(W[13]), js_objlit(KT[1], Vs({ S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]) }), 9), js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[32]), S(W[33]) }), 2), js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2), js_arr(Vs({ S(W[39]), S(W[28]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2) }), 6) }), 8) }), 3) }), 1) }), 1), &C[1]);
set(js_global("window"), W[202], js_objlit(KT[39], Vs({ js_objlit(KT[7], Vs({ N((-0.86f)), N(0.122f), N(0.072f), N(0.52f), N(0.115f), N((-0.725f)), N(0.076f), N(1.82f), N((-2.455f)), js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4), N(0.595f), N(0.146f), N(0.074f), N((-0.76f)), js_arr(Vs({ N((-0.27f)), N(0.33f) }), 2), N(0.2f), N((float)(360)), N(0.5f), js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2), N(0.07f), N(0.068f), N(0.2f), N(1.8f), N((float)(4)) }), 24), part2(), js_objlit(KT[28], Vs({ N((-1.25f)), N(0.12f), N(0.8f), N(1.02f), js_arr(Vs({ N(0.08f), N(0.19f) }), 2), N(0.87f), N(0.8f), N((float)(160)), N((float)(200)), N((float)(1500)), N((float)(280)) }), 11), js_objlit(KT[36], Vs({ js_arr(Vs({ S(W[158]), S(W[159]), S(W[160]), S(W[161]), S(W[162]) }), 5), js_objlit(KT[29], Vs({ N((-2.4f)), N(0.1f), js_arr(Vs({ NUL_(), NUL_(), N(0.17f), N(1.52f), N(1.55f), N(1.6f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.6f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.63f), N(1.57f), N(1.55f), N(1.5f), NUL_(), NUL_(), NUL_() }), 49), js_arr(Vs({ NUL_(), NUL_(), N(0.8f), N(0.72f), N(0.68f), N(0.72f), N(1.07f), N((float)(1)), N(0.93f), N(0.95f), N(1.18f), N(1.13f), N((float)(1)), N((float)(1)), N(0.97f), N(0.95f), N(0.93f), N(0.85f), N(0.8f), N(0.7f), N(0.57f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(0.63f), N(0.72f), N(0.82f), N(0.88f), N(0.93f), N(0.95f), N(0.97f), N((float)(1)), N((float)(1)), N(1.18f), N(0.97f), N(0.95f), N(0.93f), N(1.02f), N(1.1f), N(0.7f), N(0.7f), N(0.75f), N(0.78f), NUL_(), NUL_() }), 49), js_arr(Vs({ N(4.4f), N(4.35f), N(4.25f), N(4.13f), N(5.3f), N(5.25f), N(5.2f), N(5.15f), N(5.08f), N(4.97f), N(4.85f), N(4.7f), N(4.4f), N(4.45f), N(4.63f), N(4.8f), N(5.08f), N(5.78f), N(5.67f), N(5.58f), N(5.42f), N(5.2f), N(4.55f), N(4.63f), N(4.7f), N(4.78f), N(4.88f), N(4.97f), N(5.1f), N(5.22f), N(5.38f), N(5.58f), N(5.85f), N(5.7f), N(4.53f), N(4.58f), N(4.63f), N(4.67f), N(4.72f), N(4.8f), N(4.85f), N(4.92f), N(5.03f), N(5.1f), N(5.2f), N(5.33f), N(5.45f), N(4.15f), N(4.17f) }), 49), js_arr(Vs({ N(3.67f), N(3.75f), N(3.83f), N(3.9f), N(3.95f), N(4.03f), N(4.08f), N(4.13f), N(4.17f), N(4.2f), N(4.25f), N(4.28f), N(4.33f), N(4.35f), N(4.38f), N(4.4f), N(4.42f), N(4.45f), N(4.45f), N(4.47f), N(4.47f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.47f), N(4.47f), N(4.45f), N(4.42f), N(4.4f), N(4.4f), N(4.38f), N(4.35f), N(4.3f), N(4.28f), N(4.25f), N(4.2f), N(4.15f), N(4.1f), N(4.05f), N((float)(4)), N(3.95f), N(3.88f), N(3.83f), N(3.73f), N(3.65f) }), 49), js_arr(Vs({ N(1.55f), N(1.65f), N(1.75f), N(1.85f), N(1.93f), N((float)(2)), N(2.05f), N(2.1f), N(2.15f), N(2.2f), N(2.25f), N(2.28f), N(2.33f), N(2.35f), N(2.38f), N(2.4f), N(2.42f), N(2.45f), N(2.45f), N(2.48f), N(2.48f), N(2.5f), N(2.55f), N(2.65f), N(2.67f), N(2.63f), N(2.5f), N(2.5f), N(2.48f), N(2.48f), N(2.45f), N(2.45f), N(2.42f), N(2.4f), N(2.38f), N(2.35f), N(2.3f), N(2.28f), N(2.22f), N(2.2f), N(2.15f), N(2.1f), N(2.05f), N(1.97f), N(1.9f), N(1.82f), N(1.72f), N(1.62f), N(1.5f) }), 49) }), 7), N((float)(21)), N(0.17f), N((float)(126)), N(0.5f), N(4.52f), N(5.95f), N(0.95f), N(0.24f), js_objlit(KT[30], Vs({ N(3.5f), N(2.8f), N(1.95f), N(1.55f), N(2.7f), N(2.95f), N(0.5f) }), 7), js_objlit(KT[31], Vs({ N(3.05f), N(0.22f), N(2.55f), N(2.4f) }), 4), js_objlit(KT[32], Vs({ N(4.56f), N(3.9f), N(3.1f), N(3.62f) }), 4), part44() }), 14), part49(), js_objlit(KT[38], Vs({ N((float)(150)), N((float)(8)), N(0.18f), N((float)(5)), N((float)(13)), N((float)(200)), N((float)((-130))), N((float)((-153))), N((float)(11)), N((float)(22)) }), 10) }), 6), &C[2]);

}
/* self, circle-face.js:13 */
static V b9(V *E, float dt_56, V can_57) {
if ((!tru(can_57) || !tru(get(js_call(E[0].o->v[0], 0, nullptr), W[79], &C[3])))) { set(E[1].o->v[0], W[92], val((-1)), &C[4]);
set(E[1].o->v[0], W[193], val(0), &C[5]);
return UNDEF; }
({ V t_310 = E[1].o->v[0];  auto t_312 = js_add(get(t_310, W[203], &C[6]), (dt_56 * (float)(1000))); set(t_310, W[203], t_312, &C[6]); (void)0; });
if ((tru(get(E[1].o->v[0], W[193], &C[7])) && ((num(get(E[1].o->v[0], W[203], &C[8])) < num(get(E[1].o->v[0], W[193], &C[9])))))) { return UNDEF; }
if ((tru(get(E[1].o->v[0], W[193], &C[10])) && ((num(get(E[1].o->v[0], W[92], &C[11])) < (float)(0))))) { float r_58 = js_random(); (void)r_58;
set(E[1].o->v[0], W[92], val(0), &C[12]);
while ((((num(get(E[1].o->v[0], W[92], &C[13])) < (js_len(get(E[2].o->v[0], W[119], &C[14])) - (float)(1)))) && ((r_58 >= num(idx(idx(get(E[2].o->v[0], W[119], &C[15]), get(E[1].o->v[0], W[92], &C[16])), 0)))))) { r_58 -= num(idx(idx(get(E[2].o->v[0], W[119], &C[17]), ({ V t_313 = E[1].o->v[0];  float t_315 = num(get(t_313, W[92], &C[18])); set(t_313, W[92], N(t_315 + 1), &C[18]); t_315; })), 0)); } } else { set(E[1].o->v[0], W[92], val((-1)), &C[19]); }
set(E[1].o->v[0], W[203], val(0), &C[20]);
set(E[1].o->v[0], W[193], js_call(E[3].o->v[0], 1, Vs({ (((num(get(E[1].o->v[0], W[92], &C[21])) < (float)(0))) ? get(E[2].o->v[0], W[120], &C[22]) : get(E[2].o->v[0], W[121], &C[23])) })), &C[24]);
return UNDEF;
}
static V w9(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b9(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* place, circle-face.js:28 */
static V b22(V *E, V h_72, float k_73, V worn_74) {
V on_75 = (tru(worn_74) ? js_call(E[0].o->v[0], 0, nullptr) : js_arr(nullptr, 0)); (void)on_75;
V a_76 = js_call(E[1].o->v[0], 2, Vs({ h_72, on_75 })); (void)a_76;
V b_77 = js_call(E[2].o->v[0], 2, Vs({ h_72, on_75 })); (void)b_77;
float e_78 = mn(num(get(E[3].o->v[0], W[125], &C[25])), (num((tru(js_len(on_75)) ? get(E[4].o->v[0], W[126], &C[26]) : get(E[3].o->v[0], W[126], &C[27]))) / num(js_add(a_76, b_77)))); (void)e_78;
return js_objlit(KT[40], Vs({ N((e_78 * k_73)), N((mx(num(get(E[3].o->v[0], W[134], &C[28])), num(js_add(get(E[3].o->v[0], W[135], &C[29]), (num(a_76) * e_78)))) * k_73)) }), 2);
return UNDEF;
}
static V w22(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b22(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* between, circle-face.js:30 */
static V b23(V *E, V h_79, float k_80, V C_81) {
V on_82 = js_call(E[0].o->v[0], 0, nullptr); (void)on_82;
V a_83 = js_call(E[1].o->v[0], 2, Vs({ h_79, on_82 })); (void)a_83;
V b_84 = js_call(E[2].o->v[0], 2, Vs({ h_79, on_82 })); (void)b_84;
float e_85 = mn(mn(num(get(C_81, W[125], &C[30])), (((num(idx(get(C_81, W[81], &C[31]), 1)) - num(idx(get(C_81, W[81], &C[32]), 0))) * (float)(180)) / num(js_add(a_83, b_84)))), (num(get(C_81, W[205], &C[33])) / num(js_call(E[3].o->v[0], 1, Vs({ on_82 }))))); (void)e_85;
return js_objlit(KT[40], Vs({ N((e_85 * k_80)), N(((((float)(180) * ((float)(1) + (num(js_add(idx(get(C_81, W[81], &C[34]), 0), idx(get(C_81, W[81], &C[35]), 1))) / (float)(2)))) + (((num(a_83) - num(b_84)) / (float)(2)) * e_85)) * k_80)) }), 2);
return UNDEF;
}
static V w23(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b23(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* a function, circle-face.js:42 */
static V b29(V *E, V p_114, float j_115) {
V t_316 = js_call(E[0], 2, Vs({ N((num(E[1]) * num(idx(p_114, 0)))), idx(p_114, 1) })); V X_116 = idx(t_316, 0); (void)X_116; V Y_117 = idx(t_316, 1); (void)Y_117;
float r_118 = (num(js_call(E[2].o->v[0], 3, Vs({ idx(get(E[3], W[94], &C[44]), 0), idx(get(E[3], W[94], &C[45]), 1), N((j_115 / (float)(36))) }))) * num(E[4])); (void)r_118;
(void)js_mcall(E[5], W[208], M_moveTo, 2, Vs({ js_add(X_116, r_118), Y_117 }));
(void)js_mcall(E[5], W[209], M_arc, 5, Vs({ X_116, Y_117, N(r_118), N((float)(0)), E[6].o->v[0] }));
return UNDEF;
}
static V w29(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b29(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-face.js:39 */
static V b28(V *E, float q_106, V i_107) {
V X_108 = js_call(E[0].o->v[0], 3, Vs({ N(sinf(q_106)), N((q_106 * 0.95f)), E[1] })); (void)X_108;
V m_109 = js_arr(Vs({ X_108, N(mx((-sqrtf(mx((float)(0), ((float)(1) - (num(X_108) * num(X_108)))))), num(js_call(E[2], 1, Vs({ X_108 }))))) }), 2); (void)m_109;
float l_110 = (num(((tru(E[3])) ? js_add(idx(get(E[4], W[27], &C[41]), i_107), get(E[4], W[96], &C[42])) : idx(get(E[4], W[93], &C[43]), i_107))) * num(E[5])); (void)l_110;
V d_111 = ((tru(E[3])) ? js_arr(Vs({ N(((0.05f + (0.35f * q_106)) * l_110)), N((0.95f * l_110)) }), 2) : js_arr(Vs({ N((sinf(q_106) * l_110)), N(((-cosf(q_106)) * l_110)) }), 2)); (void)d_111;
V a_112 = js_arr(Vs({ js_add(idx(m_109, 0), (num(idx(d_111, 0)) * 0.75f)), js_add(idx(m_109, 1), (num(idx(d_111, 1)) * 0.75f)) }), 2); (void)a_112;
V line_113 = js_call(E[6].o->v[0], 2, Vs({ js_arr(Vs({ m_109, a_112, js_arr(Vs({ js_add(js_add(idx(a_112, 0), (num(idx(d_111, 0)) * 0.05f)), (((tru(E[3])) ? 0.15f : 0.3f) * l_110)), N((num(js_add(idx(a_112, 1), (num(idx(d_111, 1)) * 0.05f))) - (((tru(E[3])) ? (float)(0) : 0.25f) * l_110))) }), 2) }), 3), N((float)(36)) })); (void)line_113;
(void)js_mcall(E[7], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(line_113, W[206], M_forEach, 1, Vs({ js_fn(w29, Vs({ E[8], val(num(E[9])), O(E[0].o), E[4], val(num(E[10])), E[7], O(E[11].o) }), 7) }));
(void)js_mcall(E[7], W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w28(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b28(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lashes, circle-face.js:36 */
static V b27(V *E, V x_95, V at_96, float e_97, float u_98, V shut_99, V lidY_100, V grow_101) {
V LASH_102 = get(E[0].o->v[0], W[77], &C[36]); (void)LASH_102;
float s_103 = mx((float)(0), mn((float)(1), ((num(shut_99) - num(idx(get(LASH_102, W[95], &C[37]), 0))) / (num(idx(get(LASH_102, W[95], &C[38]), 1)) - num(idx(get(LASH_102, W[95], &C[39]), 0)))))); (void)s_103;
bool down_104 = (s_103 > 0.5f); (void)down_104;
float k_105 = (fabsf((((float)(2) * s_103) - (float)(1))) * mx((float)(0), num(grow_101))); (void)k_105;
if (((k_105 < 0.08f))) { return UNDEF; }
(void)js_mcall(get(LASH_102, W[92], &C[40]), W[206], M_forEach, 1, Vs({ js_fn(w28, Vs({ O(E[1].o), shut_99, lidY_100, val(down_104), LASH_102, val(k_105), O(E[2].o), x_95, at_96, val(u_98), val(e_97), O(E[3].o) }), 12) }));
return UNDEF;
}
static V w27(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b27(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* arc, circle-face.js:48 */
static V b31(V *E, float d_128, V back_129) {
float r_130 = (((num(E[0]) * num(E[0])) + (d_128 * d_128)) / ((float)(2) * d_128)); (void)r_130;
float a_131 = atan2f(num(E[0]), (r_130 - d_128)); (void)a_131;
(void)js_mcall(E[1], W[209], M_arc, 6, Vs({ E[2], N((((num(E[3]) - num(E[4])) + d_128) - r_130)), N(r_130), N(((3.14159265f / (float)(2)) + (tru(back_129) ? (-a_131) : a_131))), N(((3.14159265f / (float)(2)) + (tru(back_129) ? a_131 : (-a_131)))), B((!tru(back_129))) }));
return UNDEF;
}
static V w31(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b31(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* smile, circle-face.js:47 */
static V b30(V g_119, V x_120, float y_121, float w_122, V s_123, V o_124, V line_125, V ink_126) {
V arc_127 = js_fn(w31, Vs({ val(w_122), g_119, x_120, val(y_121), s_123 }), 5); (void)arc_127;
(void)js_mcall(g_119, W[210], M_save, 0, nullptr);
set(g_119, W[213], ({ auto t_317 = S(W[211]); set(g_119, W[212], t_317, &C[46]); t_317; }), &C[47]);
set(g_119, W[214], line_125, &C[48]);
set(g_119, W[216], ({ auto t_318 = ink_126; set(g_119, W[215], t_318, &C[49]); t_318; }), &C[50]);
(void)js_mcall(g_119, W[207], M_beginPath, 0, nullptr);
(void)js_call(arc_127, 1, Vs({ s_123 }));
if (((num(o_124) > (0.02f * w_122)))) { (void)js_call(arc_127, 2, Vs({ js_add(s_123, o_124), B(true) }));
(void)js_mcall(g_119, W[217], M_closePath, 0, nullptr);
(void)js_mcall(g_119, W[167], M_fill, 0, nullptr); }
(void)js_mcall(g_119, W[218], M_stroke, 0, nullptr);
(void)js_mcall(g_119, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w30(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b30((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* a function, circle-face.js:54 */
static V b33(V *E, V q_149, V i_150) {
if (tru(i_150)) { (void)({ V t_322 = E[0]; V t_323 = ({ V t_324 = js_arr(nullptr, 0); js_push_all(t_324, q_149); t_324; }); js_mcall(t_322, W[223], M_lineTo, t_323.o->n, t_323.o->v); }); } else { (void)({ V t_325 = E[0]; V t_326 = ({ V t_327 = js_arr(nullptr, 0); js_push_all(t_327, q_149); t_327; }); js_mcall(t_325, W[208], M_moveTo, t_326.o->n, t_326.o->v); }); }
return UNDEF;
}
static V w33(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b33(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:54 */
static V b34(V *E, V q_151) {
return ({ V t_328 = E[0]; V t_329 = ({ V t_330 = js_arr(nullptr, 0); js_push_all(t_330, q_151); t_330; }); js_mcall(t_328, W[223], M_lineTo, t_329.o->n, t_329.o->v); });
}
static V w34(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b34(E, (n > 0 ? A[0] : UNDEF))); }
/* mouth, circle-face.js:51 */
static V b32(V *E, V x_132, V cx_133, V cy_134, float e_135, V p_136, V ink_137, V back_138, V w_139) {
if (w_139.t == T_UNDEF) w_139 = get(get(E[0].o->v[0], W[79], &C[51]), W[87], &C[52]); V T_140 = js_arr(nullptr, 0); (void)T_140;
V B_141 = js_arr(nullptr, 0); (void)B_141;
V wave_142 = ({ auto t_319 = get(p_136, W[108], &C[53]); tru(t_319) ? t_319 : N((float)(0)); }); (void)wave_142;
V tm_143 = ({ auto t_320 = get(p_136, W[220], &C[54]); tru(t_320) ? t_320 : N((float)(0)); }); (void)tm_143;
{ int i_144 = 0; (void)i_144; for (; ((i_144 <= 28)); i_144++) { float t_145 = (((float)(i_144) / (float)(14)) - (float)(1)); (void)t_145;
float b_146 = (((num(get(p_136, W[103], &C[55])) * num(get(get(E[0].o->v[0], W[79], &C[56]), W[98], &C[57]))) * (0.5f - (t_145 * t_145))) + (((num(wave_142) * sinf(((t_145 * (float)(8)) + (num(tm_143) * (float)(9))))) * ((float)(1) - (t_145 * t_145))) * (0.6f + (0.4f * sinf((num(tm_143) * 5.3f)))))); (void)b_146;
float o_147 = (num(get(p_136, W[104], &C[58])) * sqrtf(((float)(1) - (t_145 * t_145)))); (void)o_147;
V X_148 = js_add(cx_133, (num(js_add((t_145 * num(get(p_136, W[102], &C[59]))), get(p_136, W[111], &C[60]))) * e_135)); (void)X_148;
(void)js_mcall(T_140, W[221], M_push, 1, Vs({ js_arr(Vs({ X_148, js_add(cy_134, ((b_146 - (o_147 * num(get(get(E[0].o->v[0], W[79], &C[61]), W[99], &C[62])))) * e_135)) }), 2) }));
(void)js_mcall(B_141, W[222], M_unshift, 1, Vs({ js_arr(Vs({ X_148, js_add(cy_134, ((b_146 + o_147) * e_135)) }), 2) })); } }
(void)js_mcall(x_132, W[210], M_save, 0, nullptr);
set(x_132, W[213], ({ auto t_321 = S(W[211]); set(x_132, W[212], t_321, &C[63]); t_321; }), &C[64]);
(void)js_mcall(x_132, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(T_140, W[206], M_forEach, 1, Vs({ js_fn(w33, Vs({ x_132 }), 1) }));
if (((num(get(p_136, W[104], &C[65])) > 0.02f))) { (void)js_mcall(B_141, W[206], M_forEach, 1, Vs({ js_fn(w34, Vs({ x_132 }), 1) }));
(void)js_mcall(x_132, W[217], M_closePath, 0, nullptr);
set(x_132, W[215], back_138, &C[66]);
(void)js_mcall(x_132, W[167], M_fill, 0, nullptr); }
set(x_132, W[214], val((num(w_139) * e_135)), &C[67]);
set(x_132, W[216], ink_137, &C[68]);
(void)js_mcall(x_132, W[218], M_stroke, 0, nullptr);
(void)js_mcall(x_132, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w32(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b32(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* at, circle-face.js:61 */
static V b36(V *E, V ex_168, float u_169, float v_170) {
return js_arr(Vs({ js_add(ex_168, (u_169 * num(E[0]))), js_add(E[1], (v_170 * num(E[0]))) }), 2);
}
static V w36(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b36(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* line, circle-face.js:61 */
static V b37(V *E, float w_171, V path_172) {
(void)js_mcall(E[0], W[207], M_beginPath, 0, nullptr);
(void)js_call(path_172, 0, nullptr);
set(E[0], W[214], val((w_171 * num(E[1]))), &C[71]);
set(E[0], W[216], E[2], &C[72]);
(void)js_mcall(E[0], W[218], M_stroke, 0, nullptr);
return UNDEF;
}
static V w37(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b37(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lidY, circle-face.js:65 */
static V b38(V *E, float q_180) {
return js_add(E[0], ((num(E[1]) - num(E[0])) * powr((q_180 / num(get(E[2].o->v[0], W[151], &C[85]))), (float)(2))));
}
static V w38(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b38(E, (n > 0 ? num(A[0]) : NAN))); }
/* edge, circle-face.js:71 */
static V b39(V *E, float w_183) {
{ int i_184 = (-20); (void)i_184; for (; ((i_184 <= 20)); i_184++) { float q_185 = (((float)(i_184) / (float)(20)) * w_183); (void)q_185;
V a_186 = js_call(E[0], 3, Vs({ E[1], N(q_185), js_call(E[2], 1, Vs({ N(q_185) })) })); (void)a_186;
if ((((float)(i_184) == (float)((-20))))) { (void)({ V t_344 = E[3]; V t_345 = ({ V t_346 = js_arr(nullptr, 0); js_push_all(t_346, a_186); t_346; }); js_mcall(t_344, W[208], M_moveTo, t_345.o->n, t_345.o->v); }); } else { (void)({ V t_347 = E[3]; V t_348 = ({ V t_349 = js_arr(nullptr, 0); js_push_all(t_349, a_186); t_349; }); js_mcall(t_347, W[223], M_lineTo, t_348.o->n, t_348.o->v); }); } } }
return UNDEF;
}
static V w39(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b39(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:78 */
static V b40(V *E, V a_190, V b_191) {
return js_call(E[0], 3, Vs({ E[1], a_190, b_191 }));
}
static V w40(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b40(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:80 */
static V b41(V *E) {
(void)({ V t_368 = E[0]; V t_369 = ({ V t_370 = js_arr(nullptr, 0); js_push_all(t_370, js_call(E[1], 3, Vs({ E[2], N(((-num(E[3])) * num(get(E[4], W[83], &C[139])))), N((num(E[5]) + num(E[6]))) }))); t_370; }); js_mcall(t_368, W[208], M_moveTo, t_369.o->n, t_369.o->v); });
(void)({ V t_371 = E[0]; V t_372 = ({ V t_373 = js_arr(nullptr, 0); js_push_all(t_373, js_call(E[1], 3, Vs({ E[2], N((float)(0)), N(((num(E[5]) - num(get(E[4], W[85], &C[140]))) + ((num(E[6]) + num(E[7])) / (float)(3)))) }))); js_push_all(t_373, js_call(E[1], 3, Vs({ E[2], N((num(E[3]) * num(get(E[4], W[84], &C[141])))), js_add(js_add(num(E[5]), get(E[4], W[86], &C[142])), num(E[7])) }))); t_373; }); js_mcall(t_371, W[232], M_quadraticCurveTo, t_372.o->n, t_372.o->v); });
return UNDEF;
}
static V w41(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b41(E)); }
/* draw, circle-face.js:58 */
static V b35(V *E, V x_152, V cx_153, V cy_154, V e_155, V p_156, V h_157, V ink_158, V dark_159, V back_160) {
if (tru(js_call(E[0].o->v[0], 0, nullptr))) { return UNDEF; }
(void)js_mcall(x_152, W[210], M_save, 0, nullptr);
set(x_152, W[213], ({ auto t_331 = S(W[211]); set(x_152, W[212], t_331, &C[69]); t_331; }), &C[70]);
bool day_161 = (num(js_call(E[1].o->v[0], 1, Vs({ dark_159 }))) > num(js_call(E[1].o->v[0], 1, Vs({ ink_158 })))); (void)day_161;
V eye_162 = ((day_161) ? dark_159 : ink_158); (void)eye_162;
V pupil_163 = ((day_161) ? ink_158 : dark_159); (void)pupil_163;
V at_164 = js_fn(w36, Vs({ e_155, cy_154 }), 2); (void)at_164;
V line_165 = js_fn(w37, Vs({ x_152, e_155, ink_158 }), 3); (void)line_165;
V its_166 = (tru(get(E[2], W[224], &C[73])) ? js_mcall(E[2], W[224], M_none, 0, nullptr) : NUL_()); (void)its_166;
V alone_167 = ({ auto t_332 = ({ auto t_333 = ({ auto t_334 = ({ auto t_335 = ({ auto t_336 = ({ auto t_337 = back_160; tru(t_337) ? B(!eq(get(E[2], W[136], &C[74]), B(false))) : t_337; }); tru(t_336) ? B((!tru(get(h_157, W[76], &C[75])))) : t_336; }); tru(t_335) ? B((!tru(get(h_157, W[77], &C[76])))) : t_335; }); tru(t_334) ? B((!tru(get(h_157, W[80], &C[77])))) : t_334; }); tru(t_333) ? B((!tru(get(h_157, W[79], &C[78])))) : t_333; }); tru(t_332) ? B((!tru(js_len(js_call(E[3].o->v[0], 0, nullptr))))) : t_332; }); (void)alone_167;
{ V l_338 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_338.t != T_OBJ || l_338.o->kind != K_ARR) js_bad("for of"); else for (int i_339 = 0; i_339 < l_338.o->n; i_339++) { V u_173 = l_338.o->v[i_339]; (void)u_173; { V t_174 = (((num(u_173) < (float)(0))) ? get(p_156, W[225], &C[79]) : get(p_156, W[226], &C[80])); (void)t_174;
float shut_175 = ((num(t_174) * num(t_174)) * ((float)(3) - ((float)(2) * num(t_174)))); (void)shut_175;
V side_176 = js_call(E[4].o->v[0], 3, Vs({ get(E[5].o->v[0], W[148], &C[81]), get(E[5].o->v[0], W[149], &C[82]), N(shut_175) })); (void)side_176;
V mid_177 = js_call(E[4].o->v[0], 3, Vs({ get(E[5].o->v[0], W[148], &C[83]), get(E[5].o->v[0], W[150], &C[84]), N(shut_175) })); (void)mid_177;
V lidY_178 = js_fn(w38, Vs({ mid_177, side_176, O(E[5].o) }), 3); (void)lidY_178;
V ex_179 = js_add(cx_153, ((num(u_173) * num(get(E[6].o->v[0], W[28], &C[86]))) * num(e_155))); (void)ex_179;
if (tru(alone_167)) { (void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[209], M_arc, 5, Vs({ ex_179, cy_154, e_155, N((float)(0)), E[7].o->v[0] }));
set(x_152, W[214], val((((float)(2) * num(get(E[6].o->v[0], W[136], &C[87]))) * num(e_155))), &C[88]);
set(x_152, W[216], back_160, &C[89]);
(void)js_mcall(x_152, W[218], M_stroke, 0, nullptr); }
if (tru(its_166)) { (void)js_mcall(E[2], W[78], M_none, 12, Vs({ x_152, its_166, u_173, ex_179, cy_154, e_155, N(shut_175), N(((num(get(p_156, W[109], &C[90])) * num(get(E[6].o->v[0], W[105], &C[91]))) / 0.28f)), N(((num(get(p_156, W[110], &C[92])) * num(get(E[6].o->v[0], W[105], &C[93]))) / 0.28f)), ink_158, dark_159, back_160 }));
continue; }
(void)js_mcall(x_152, W[210], M_save, 0, nullptr);
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[209], M_arc, 5, Vs({ ex_179, cy_154, e_155, N((float)(0)), E[7].o->v[0] }));
set(x_152, W[215], eye_162, &C[94]);
if (((shut_175 < 0.97f))) { (void)js_mcall(x_152, W[167], M_fill, 0, nullptr); }
(void)js_mcall(x_152, W[227], M_clip, 0, nullptr);
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)({ V t_341 = x_152; V t_342 = ({ V t_343 = js_arr(nullptr, 0); js_push_all(t_343, js_call(at_164, 3, Vs({ ex_179, N((num(get(p_156, W[109], &C[95])) * num(get(E[6].o->v[0], W[105], &C[96])))), N((num(get(p_156, W[110], &C[97])) * num(get(E[6].o->v[0], W[105], &C[98])))) }))); js_push(t_343, N((num(get(p_156, W[107], &C[99])) * num(e_155)))); js_push(t_343, N((float)(0))); js_push(t_343, E[7].o->v[0]); t_343; }); js_mcall(t_341, W[209], M_arc, t_342.o->n, t_342.o->v); });
set(x_152, W[215], pupil_163, &C[100]);
(void)js_mcall(x_152, W[167], M_fill, 0, nullptr);
if (((num(t_174) > (float)(0)))) { V edge_181 = js_fn(w39, Vs({ at_164, ex_179, lidY_178, x_152 }), 4); (void)edge_181;
float all_182 = ((shut_175 - num(get(E[5].o->v[0], W[153], &C[101]))) / ((float)(1) - num(get(E[5].o->v[0], W[153], &C[102])))); (void)all_182;
set(x_152, W[215], ({ auto t_350 = back_160; tru(t_350) ? t_350 : dark_159; }), &C[103]);
if (((all_182 > (float)(0)))) { (void)js_mcall(x_152, W[210], M_save, 0, nullptr);
({ V t_351 = x_152;  auto t_353 = (num(get(t_351, W[228], &C[104])) * all_182); set(t_351, W[228], val(t_353), &C[104]); (void)0; });
(void)js_mcall(x_152, W[229], M_fillRect, 4, Vs({ N((num(ex_179) - num(e_155))), N((num(cy_154) - num(e_155))), N(((float)(2) * num(e_155))), N(((float)(2) * num(e_155))) }));
(void)js_mcall(x_152, W[219], M_restore, 0, nullptr); }
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)js_call(edge_181, 1, Vs({ get(E[5].o->v[0], W[151], &C[105]) }));
(void)({ V t_354 = x_152; V t_355 = ({ V t_356 = js_arr(nullptr, 0); js_push_all(t_356, js_call(at_164, 3, Vs({ ex_179, N(1.1f), N((-1.1f)) }))); t_356; }); js_mcall(t_354, W[223], M_lineTo, t_355.o->n, t_355.o->v); });
(void)({ V t_357 = x_152; V t_358 = ({ V t_359 = js_arr(nullptr, 0); js_push_all(t_359, js_call(at_164, 3, Vs({ ex_179, N((-1.1f)), N((-1.1f)) }))); t_359; }); js_mcall(t_357, W[223], M_lineTo, t_358.o->n, t_358.o->v); });
(void)js_mcall(x_152, W[217], M_closePath, 0, nullptr);
(void)js_mcall(x_152, W[167], M_fill, 0, nullptr);
(void)js_mcall(x_152, W[210], M_save, 0, nullptr);
({ V t_360 = x_152;  auto t_362 = (num(get(t_360, W[228], &C[106])) * mn((float)(1), (shut_175 * (float)(4)))); set(t_360, W[228], val(t_362), &C[106]); (void)0; });
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)js_call(edge_181, 1, Vs({ get(E[5].o->v[0], W[152], &C[107]) }));
set(x_152, W[214], val((num(js_call(E[4].o->v[0], 3, Vs({ idx(get(E[5].o->v[0], W[96], &C[108]), 0), idx(get(E[5].o->v[0], W[96], &C[109]), 1), N(shut_175) }))) * num(e_155))), &C[110]);
set(x_152, W[216], ink_158, &C[111]);
(void)js_mcall(x_152, W[218], M_stroke, 0, nullptr);
(void)js_mcall(x_152, W[219], M_restore, 0, nullptr); }
(void)js_mcall(x_152, W[219], M_restore, 0, nullptr);
if ((((num(t_174) > 0.02f)) && ((num(side_176) > (float)((-1)))))) { float a_187 = asinf(num(js_call(E[8].o->v[0], 3, Vs({ side_176, N((float)((-1))), N((float)(1)) })))); (void)a_187;
(void)js_mcall(x_152, W[210], M_save, 0, nullptr);
set(x_152, W[216], ({ auto t_363 = back_160; tru(t_363) ? t_363 : dark_159; }), &C[112]);
set(x_152, W[214], val((0.047f * num(e_155))), &C[113]);
set(x_152, W[213], S(W[230]), &C[114]);
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[209], M_arc, 5, Vs({ ex_179, cy_154, js_add(e_155, (0.013f * num(e_155))), N((3.14159265f - a_187)), js_add(a_187, E[7].o->v[0]) }));
(void)js_mcall(x_152, W[218], M_stroke, 0, nullptr);
(void)js_mcall(x_152, W[219], M_restore, 0, nullptr); }
if (((day_161) && ((shut_175 < 0.97f)))) { float a_188 = asinf(num(js_call(E[8].o->v[0], 3, Vs({ side_176, N((float)((-1))), N((float)(1)) })))); (void)a_188;
float w_189 = mx(num(get(get(E[6].o->v[0], W[142], &C[115]), W[106], &C[116])), (num(get(get(E[6].o->v[0], W[142], &C[117]), W[96], &C[118])) * num(e_155))); (void)w_189;
(void)js_mcall(x_152, W[210], M_save, 0, nullptr);
set(x_152, W[213], S(W[230]), &C[119]);
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)({ V t_364 = x_152; V t_365 = ({ V t_366 = js_arr(nullptr, 0); js_push(t_366, ex_179); js_push(t_366, cy_154); js_push(t_366, N((num(e_155) - (w_189 / (float)(2))))); js_push_all(t_366, (((num(side_176) > (float)((-1)))) ? js_arr(Vs({ N(a_188), N((3.14159265f - a_188)) }), 2) : js_arr(Vs({ N((float)(0)), E[7].o->v[0] }), 2))); t_366; }); js_mcall(t_364, W[209], M_arc, t_365.o->n, t_365.o->v); });
set(x_152, W[214], val(w_189), &C[120]);
set(x_152, W[216], ink_158, &C[121]);
(void)js_mcall(x_152, W[218], M_stroke, 0, nullptr);
(void)js_mcall(x_152, W[219], M_restore, 0, nullptr); }
if (tru(get(h_157, W[77], &C[122]))) { set(x_152, W[215], ink_158, &C[123]);
(void)js_call(E[9].o->v[0], 7, Vs({ x_152, js_fn(w40, Vs({ at_164, ex_179 }), 2), e_155, u_173, N(shut_175), lidY_178, ({ auto t_367 = get(p_156, W[231], &C[124]); t_367.t > T_NULL ? t_367 : N((float)(1)); }) })); }
if (tru(get(h_157, W[76], &C[125]))) { V B_192 = get(E[6].o->v[0], W[76], &C[126]); (void)B_192;
float y_193 = ((num((tru(get(h_157, W[77], &C[127])) ? get(B_192, W[82], &C[128]) : get(B_192, W[81], &C[129]))) - (num((((num(u_173) < (float)(0))) ? get(p_156, W[100], &C[130]) : get(p_156, W[101], &C[131]))) * num(get(B_192, W[88], &C[132])))) + (((num(t_174) > 0.5f)) ? (num(get(B_192, W[91], &C[133])) * mn((float)(1), ((num(t_174) - 0.5f) * (float)(4)))) : (float)(0))); (void)y_193;
float i_194 = ((-num(get(p_156, W[112], &C[134]))) * num(get(B_192, W[89], &C[135]))); (void)i_194;
float o_195 = (num(get(p_156, W[112], &C[136])) * num(get(B_192, W[90], &C[137]))); (void)o_195;
(void)js_call(line_165, 2, Vs({ get(B_192, W[87], &C[138]), js_fn(w41, Vs({ x_152, at_164, ex_179, u_173, B_192, val(y_193), val(i_194), val(o_195) }), 8) })); } } } }
if (tru(get(h_157, W[80], &C[143]))) { V t_374 = js_call(at_164, 3, Vs({ cx_153, N((float)(0)), get(get(E[6].o->v[0], W[80], &C[144]), W[81], &C[145]) })); V X_196 = idx(t_374, 0); (void)X_196; V Y_197 = idx(t_374, 1); (void)Y_197;
set(x_152, W[215], ink_158, &C[146]);
(void)js_mcall(x_152, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[209], M_arc, 5, Vs({ X_196, Y_197, N(mx((float)(0), ((num(get(get(E[6].o->v[0], W[80], &C[147]), W[94], &C[148])) * num(e_155)) * num(({ auto t_375 = get(p_156, W[233], &C[149]); t_375.t > T_NULL ? t_375 : N((float)(1)); }))))), N((float)(0)), E[7].o->v[0] }));
(void)js_mcall(x_152, W[167], M_fill, 0, nullptr); }
if (tru(get(h_157, W[79], &C[150]))) { (void)js_call(E[10].o->v[0], 7, Vs({ x_152, cx_153, js_add(cy_154, (num((tru(get(h_157, W[80], &C[151])) ? get(get(E[6].o->v[0], W[79], &C[152]), W[97], &C[153]) : get(get(E[6].o->v[0], W[79], &C[154]), W[81], &C[155]))) * num(e_155))), e_155, p_156, ink_158, ({ auto t_376 = back_160; tru(t_376) ? t_376 : dark_159; }) })); }
(void)js_mcall(x_152, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w35(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b35(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* barFits, circle-face.js:90 */
static V b44(V *E, V x_201, V text_202, float room_203, V font_204, V k_205, V q_206, float h_207) {
float e_208 = (mn(num(get(E[0].o->v[0], W[125], &C[156])), (((num(get(E[0].o->v[0], W[126], &C[157])) * h_207) / (num(get(E[0].o->v[0], W[123], &C[158])) * num(k_205))) / num(js_call(E[1].o->v[0], 1, Vs({ q_206 }))))) * num(k_205)); (void)e_208;
{ V l_377 = js_arr(Vs({ get(E[0].o->v[0], W[129], &C[159]), N((num(get(E[0].o->v[0], W[129], &C[160])) - (float)(1))), N((num(get(E[0].o->v[0], W[129], &C[161])) - (float)(2))) }), 3); if (l_377.t != T_OBJ || l_377.o->kind != K_ARR) js_bad("for of"); else for (int i_378 = 0; i_378 < l_377.o->n; i_378++) { V px_209 = l_377.o->v[i_378]; (void)px_209; { set(x_201, W[234], js_call(font_204, 1, Vs({ px_209 })), &C[162]);
V w_210 = get(js_mcall(x_201, W[235], M_measureText, 1, Vs({ text_202 })), W[236], &C[163]); (void)w_210;
V fw_211 = js_call(E[2].o->v[0], 2, Vs({ N(e_208), k_205 })); (void)fw_211;
if (((num(js_add(js_add(fw_211, w_210), (num(get(E[0].o->v[0], W[128], &C[164])) * num(k_205)))) <= room_203))) { return js_objlit(KT[41], Vs({ px_209, w_210, N(e_208), js_add(js_add(fw_211, w_210), (num(get(E[0].o->v[0], W[128], &C[165])) * num(k_205))) }), 4); } } } }
return NUL_();
return UNDEF;
}
static V w44(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b44(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* pill, circle-face.js:94 */
static V b46(V *E) {
(void)js_mcall(E[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[238], M_roundRect, 5, Vs({ N(num(E[1])), N((num(E[2]) - (num(E[3]) / (float)(2)))), E[4], E[3], N((num(E[3]) / (float)(2))) }));
return UNDEF;
}
static V w46(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b46(E)); }
/* bar, circle-face.js:91 */
static bool b45(V *E, V x_212, float cx_213, V y_214, V h_215, V k_216, V open_217, V from_218, V p_219, V q_220, V text_221, V room_222, V font_223, V ink_224, V dark_225, V back_226) {
V f_227 = js_call(E[0].o->v[0], 7, Vs({ x_212, text_221, room_222, font_223, k_216, q_220, h_215 })); (void)f_227;
if (!tru(f_227)) { return (false); }
V e_228 = (tru(from_218) ? js_call(E[1].o->v[0], 3, Vs({ get(from_218, W[204], &C[166]), get(f_227, W[204], &C[167]), open_217 })) : get(f_227, W[204], &C[168])); (void)e_228;
V fw_229 = js_call(E[2].o->v[0], 2, Vs({ e_228, k_216 })); (void)fw_229;
V w_230 = (tru(from_218) ? js_call(E[1].o->v[0], 3, Vs({ js_add(fw_229, ((float)(6) * num(k_216))), get(f_227, W[237], &C[169]), open_217 })) : N((num(get(f_227, W[237], &C[170])) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_217 })))))); (void)w_230;
V hh_231 = (tru(from_218) ? js_call(E[1].o->v[0], 3, Vs({ N(mn(num(h_215), ((num(js_call(E[3].o->v[0], 1, Vs({ q_220 }))) * num(e_228)) + ((float)(6) * num(k_216))))), h_215, open_217 })) : N((num(h_215) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_217 })))))); (void)hh_231;
V my_232 = (tru(from_218) ? js_call(E[1].o->v[0], 3, Vs({ get(from_218, W[81], &C[171]), y_214, open_217 })) : y_214); (void)my_232;
float L_233 = (cx_213 - (num(w_230) / (float)(2))); (void)L_233;
V a0_234 = get(x_212, W[228], &C[172]); (void)a0_234;
V pill_235 = js_fn(w46, Vs({ x_212, val(L_233), my_232, hh_231, w_230 }), 5); (void)pill_235;
float a_236 = (num(a0_234) * num(js_call(E[4].o->v[0], 1, Vs({ N((num(open_217) * 1.5f)) })))); (void)a_236;
(void)js_mcall(x_212, W[210], M_save, 0, nullptr);
set(x_212, W[228], val(a_236), &C[173]);
(void)js_call(pill_235, 0, nullptr);
set(x_212, W[215], back_226, &C[174]);
(void)js_mcall(x_212, W[167], M_fill, 0, nullptr);
set(x_212, W[216], ink_224, &C[175]);
set(x_212, W[214], val((num(get(E[5].o->v[0], W[96], &C[176])) * num(k_216))), &C[177]);
(void)js_call(pill_235, 0, nullptr);
(void)js_mcall(x_212, W[218], M_stroke, 0, nullptr);
(void)js_call(pill_235, 0, nullptr);
(void)js_mcall(x_212, W[227], M_clip, 0, nullptr);
set(x_212, W[228], val((num(a0_234) * num(js_call(E[4].o->v[0], 1, Vs({ N(((num(open_217) * (float)(2)) - (float)(1))) }))))), &C[178]);
set(x_212, W[215], ink_224, &C[179]);
set(x_212, W[234], js_call(font_223, 1, Vs({ get(f_227, W[109], &C[180]) })), &C[181]);
set(x_212, W[240], S(W[239]), &C[182]);
set(x_212, W[242], S(W[241]), &C[183]);
(void)js_mcall(x_212, W[243], M_fillText, 3, Vs({ text_221, js_add(js_add(L_233, fw_229), (num(get(E[5].o->v[0], W[57], &C[184])) * num(k_216))), js_add(my_232, 0.5f) }));
(void)js_mcall(x_212, W[219], M_restore, 0, nullptr);
if (!tru(from_218)) { (void)js_mcall(x_212, W[210], M_save, 0, nullptr);
set(x_212, W[228], val(a_236), &C[185]); }
(void)js_call(E[6].o->v[0], 9, Vs({ x_212, N(((L_233 + (num(fw_229) / (float)(2))) + (num(js_call(E[1].o->v[0], 3, Vs({ N((float)(3)), N((float)(4)), open_217 }))) * num(k_216)))), N((num(my_232) - (((num(js_call(E[7].o->v[0], 1, Vs({ q_220 }))) - num(js_call(E[8].o->v[0], 1, Vs({ q_220 })))) / (float)(2)) * num(e_228)))), e_228, p_219, q_220, ink_224, dark_225, back_226 }));
if (!tru(from_218)) { (void)js_mcall(x_212, W[219], M_restore, 0, nullptr); }
return (true);
return 0;
}
static V w45(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b45(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF), (n > 13 ? A[13] : UNDEF), (n > 14 ? A[14] : UNDEF))); }
/* pill, circle-face.js:104 */
static V b48(V *E, V l_257) {
(void)js_mcall(E[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[238], M_roundRect, 5, Vs({ N((num(E[1]) - (num(E[2]) / (float)(2)))), N((num(E[3]) - (num(E[4]) / (float)(2)))), l_257, N(num(E[4])), N((num(E[4]) / (float)(2))) }));
(void)js_mcall(E[0], W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w48(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b48(E, (n > 0 ? A[0] : UNDEF))); }
/* meter, circle-face.js:103 */
static V b47(V *E, V x_237, V cx_238, float y_239, float k_240, float a_241, V part_242, V p_243, V q_244, V text_245, V font_246, V ink_247, V dark_248, V back_249) {
float u_250 = ((k_240 * (float)(390)) / (float)(360)); (void)u_250;
float w_251 = (num(get(E[0].o->v[0], W[87], &C[186])) * u_250); (void)w_251;
float h_252 = (num(get(E[0].o->v[0], W[123], &C[187])) * u_250); (void)h_252;
float e_253 = (mn(num(get(E[0].o->v[0], W[195], &C[188])), (num(get(E[0].o->v[0], W[196], &C[189])) / num(js_call(E[1].o->v[0], 1, Vs({ q_244 }))))) * u_250); (void)e_253;
float by_254 = (y_239 - ((num(js_add(js_add((((num(get(E[0].o->v[0], W[194], &C[190])) - num(get(E[0].o->v[0], W[81], &C[191]))) - num(get(E[0].o->v[0], W[195], &C[192]))) + (num(get(E[0].o->v[0], W[123], &C[193])) / (float)(2))), get(E[0].o->v[0], W[57], &C[194])), get(E[0].o->v[0], W[129], &C[195]))) / (float)(2)) * u_250)); (void)by_254;
V a0_255 = get(x_237, W[228], &C[196]); (void)a0_255;
V pill_256 = js_fn(w48, Vs({ x_237, cx_238, val(w_251), val(by_254), val(h_252) }), 5); (void)pill_256;
(void)js_mcall(x_237, W[210], M_save, 0, nullptr);
set(x_237, W[215], ink_247, &C[197]);
set(x_237, W[228], val(((num(a0_255) * a_241) * num(get(E[0].o->v[0], W[192], &C[198])))), &C[199]);
(void)js_call(pill_256, 1, Vs({ N(w_251) }));
set(x_237, W[228], val((num(a0_255) * a_241)), &C[200]);
if (((num(part_242) > (float)(0)))) { (void)js_call(pill_256, 1, Vs({ N(mx(h_252, (w_251 * num(js_call(E[2].o->v[0], 1, Vs({ part_242 })))))) })); }
set(x_237, W[245], S(W[244]), &C[201]);
set(x_237, W[234], js_call(font_246, 1, Vs({ N(((num(get(E[0].o->v[0], W[129], &C[202])) * (float)(390)) / (float)(360))) })), &C[203]);
set(x_237, W[240], S(W[246]), &C[204]);
set(x_237, W[242], S(W[241]), &C[205]);
(void)js_mcall(x_237, W[243], M_fillText, 3, Vs({ text_245, cx_238, N((by_254 + (num(js_add(js_add((num(get(E[0].o->v[0], W[123], &C[206])) / (float)(2)), get(E[0].o->v[0], W[57], &C[207])), (num(get(E[0].o->v[0], W[129], &C[208])) * 0.6f))) * u_250))) }));
(void)js_call(E[3].o->v[0], 9, Vs({ x_237, cx_238, N(((by_254 + ((num(get(E[0].o->v[0], W[194], &C[209])) - num(get(E[0].o->v[0], W[81], &C[210]))) * u_250)) - (((num(js_call(E[4].o->v[0], 1, Vs({ q_244 }))) - num(js_call(E[5].o->v[0], 1, Vs({ q_244 })))) / (float)(2)) * e_253))), N(e_253), p_243, q_244, ink_247, dark_248, back_249 }));
(void)js_mcall(x_237, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w47(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b47(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF))); }
/* at, circle-face.js:116 */
static V b51(V *E, V p_382, V hair_280) {
V u_277 = idx(p_382, 0); (void)u_277; V v_278 = idx(p_382, 1); (void)v_278; V w_279 = idx(p_382, 2); (void)w_279; return (tru(hair_280) ? js_arr(Vs({ js_add(E[0], ((num(u_277) * (0.5f + (0.5f * num(E[1])))) * num(E[2]))), js_add(E[3], (((num(E[4].o->v[0]) - num(E[5])) + ((num(v_278) - num(E[4].o->v[0])) * num(E[1]))) * num(E[2]))) }), 2) : ((eq(w_279, N((float)(0)))) ? js_arr(Vs({ js_add(E[0], (num(u_277) * num(E[2]))), js_add(E[3], (num(v_278) * num(E[2]))) }), 2) : ((eq(w_279, N((float)(2)))) ? js_arr(Vs({ js_add(E[0], (num(u_277) * num(E[2]))), js_add(E[3], ((num(v_278) - num(E[6])) * num(E[2]))) }), 2) : js_arr(Vs({ js_add(E[0], (num(u_277) * num(E[7]))), js_add(E[8], (num(v_278) * num(E[7]))) }), 2))));
}
static V w51(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b51(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:118 */
static V b52(V p_387) {
V u_283 = idx(p_387, 0); (void)u_283; V v_284 = idx(p_387, 1); (void)v_284; V w_285 = idx(p_387, 2); (void)w_285; return js_arr(Vs({ N((-num(u_283))), v_284, w_285 }), 3);
}
static V w52(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b52((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:120 */
static V b53(V *E, V q_287) {
return js_call(E[0], 2, Vs({ q_287, B(eq(get(E[1], W[171], &C[229]), S(W[161]))) }));
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:120 */
static V b54(V *E, V r_288, V i_289) {
if (tru(i_289)) { (void)({ V t_392 = E[0]; V t_393 = ({ V t_394 = js_arr(nullptr, 0); js_push_all(t_394, r_288); t_394; }); js_mcall(t_392, W[223], M_lineTo, t_393.o->n, t_393.o->v); }); } else { (void)({ V t_395 = E[0]; V t_396 = ({ V t_397 = js_arr(nullptr, 0); js_push_all(t_397, r_288); t_397; }); js_mcall(t_395, W[208], M_moveTo, t_396.o->n, t_396.o->v); }); }
return UNDEF;
}
static V w54(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b54(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dress, circle-face.js:114 */
static V b50(V *E, V x_259, V cx_260, V y_261, float c_262, V on_263, V ink_264, V dark_265, V back_266, V ey_267, float e_268, V h_269, V raise_270, float grow_271) {
if (raise_270.t == T_UNDEF) raise_270 = N((float)(0)); V shown_272 = get(x_259, W[228], &C[211]); (void)shown_272;
V tone_273 = js_objlit(KT[42], Vs({ ink_264, ink_264, ({ auto t_380 = back_266; tru(t_380) ? t_380 : dark_265; }) }), 3); (void)tone_273;
V rest_274 = (tru(js_mcall(on_263, W[247], M_includes, 1, Vs({ S(W[160]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_269, on_263 })), raise_270) : N((float)(0))); (void)rest_274;
V all_275 = ((tru(js_mcall(on_263, W[247], M_includes, 1, Vs({ S(W[160]) }))) && (tru(js_mcall(on_263, W[247], M_includes, 1, Vs({ S(W[161]) }))) || tru(js_mcall(on_263, W[247], M_includes, 1, Vs({ S(W[159]) }))))) ? ({ V t_381 = js_arr(nullptr, 0); js_push_all(t_381, on_263); js_push(t_381, S(W[179])); js_push_all(t_381, (tru(js_mcall(on_263, W[247], M_includes, 1, Vs({ S(W[161]) }))) ? js_arr(Vs({ S(W[178]) }), 1) : js_arr(nullptr, 0))); t_381; }) : on_263); (void)all_275;
V at_276 = js_fn(w51, Vs({ cx_260, val(grow_271), val(e_268), ey_267, O(E[1].o), raise_270, rest_274, val(c_262), y_261 }), 9); (void)at_276;
(void)js_mcall(x_259, W[210], M_save, 0, nullptr);
set(x_259, W[213], ({ auto t_383 = S(W[211]); set(x_259, W[212], t_383, &C[212]); t_383; }), &C[213]);
{ V l_384 = get(E[2].o->v[0], W[188], &C[214]); if (l_384.t != T_OBJ || l_384.o->kind != K_ARR) js_bad("for of"); else for (int i_385 = 0; i_385 < l_384.o->n; i_385++) { V l_281 = l_384.o->v[i_385]; (void)l_281; { if ((!tru(js_mcall(all_275, W[247], M_includes, 1, Vs({ get(l_281, W[171], &C[215]) }))) || ((eq(get(l_281, W[171], &C[216]), S(W[161]))) && ((grow_271 < 0.03f))))) { continue; }
V flip_282 = js_mcall(get(l_281, W[175], &C[217]), W[248], M_map, 1, Vs({ js_fn(w52, nullptr, 0) })); (void)flip_282;
{ V l_388 = ((eq(get(l_281, W[173], &C[218]), S(W[176]))) ? js_arr(Vs({ js_mcall(get(l_281, W[175], &C[219]), W[249], M_concat, 1, Vs({ js_mcall(flip_282, W[250], M_reverse, 0, nullptr) })) }), 1) : ((eq(get(l_281, W[173], &C[220]), S(W[168]))) ? js_arr(Vs({ get(l_281, W[175], &C[221]), flip_282 }), 2) : js_arr(Vs({ get(l_281, W[175], &C[222]) }), 1))); if (l_388.t != T_OBJ || l_388.o->kind != K_ARR) js_bad("for of"); else for (int i_389 = 0; i_389 < l_388.o->n; i_389++) { V pts_286 = l_388.o->v[i_389]; (void)pts_286; { set(x_259, W[228], ((eq(get(l_281, W[174], &C[223]), S(W[180]))) ? N((num(shown_272) * num(get(E[2].o->v[0], W[180], &C[224])))) : shown_272), &C[225]);
set(x_259, W[215], ({ auto t_391 = idx(tone_273, get(l_281, W[174], &C[226])); set(x_259, W[216], t_391, &C[227]); t_391; }), &C[228]);
(void)js_mcall(x_259, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(js_mcall(pts_286, W[248], M_map, 1, Vs({ js_fn(w53, Vs({ at_276, l_281 }), 2) })), W[206], M_forEach, 1, Vs({ js_fn(w54, Vs({ x_259 }), 1) }));
if ((eq(get(l_281, W[172], &C[230]), S(W[96])))) { set(x_259, W[214], val((num(get(l_281, W[87], &C[231])) * e_268)), &C[232]);
(void)js_mcall(x_259, W[218], M_stroke, 0, nullptr);
continue; }
(void)js_mcall(x_259, W[217], M_closePath, 0, nullptr);
(void)js_mcall(x_259, W[167], M_fill, 0, nullptr);
if (tru(get(l_281, W[136], &C[233]))) { set(x_259, W[216], idx(tone_273, get(l_281, W[136], &C[234])), &C[235]);
set(x_259, W[214], val((num(get(E[2].o->v[0], W[136], &C[236])) * e_268)), &C[237]);
(void)js_mcall(x_259, W[218], M_stroke, 0, nullptr); } } } } } } }
(void)js_mcall(x_259, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w50(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b50(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? num(A[9]) : NAN), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 && A[12].t != T_UNDEF ? num(A[12]) : (float)(1)))); }
/* small, circle-face.js:129 */
static float b57(V *E, V x_302, V cx_303, V cy_304, float h_305, V ink_306, V dark_307) {
float r_308 = (h_305 * num(get(get(E[0].o->v[0], W[32], &C[238]), W[94], &C[239]))); (void)r_308;
(void)js_call(E[1].o->v[0], 9, Vs({ x_302, cx_303, cy_304, N(r_308), ({ V t_398 = js_objlit(nullptr, nullptr, 0); js_assign(t_398, E[2].o->v[0]); js_put(t_398, W[109], N((num(idx(get(get(E[0].o->v[0], W[32], &C[240]), W[105], &C[241]), 0)) / num(get(E[0].o->v[0], W[105], &C[242]))))); js_put(t_398, W[110], N((num(idx(get(get(E[0].o->v[0], W[32], &C[243]), W[105], &C[244]), 1)) / num(get(E[0].o->v[0], W[105], &C[245]))))); t_398; }), E[3].o->v[0], ink_306, dark_307, NUL_() }));
return (((float)(2) * num(js_add(get(E[0].o->v[0], W[28], &C[246]), (float)(1)))) * r_308);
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
return ({ V t_400 = js_objlit(nullptr, nullptr, 0); js_assign(t_400, E[0].o->v[0]); js_assign(t_400, ((!tru(idx(E[1], n_54)) && ((num(get(E[2].o->v[0], W[92], &C[258])) >= (float)(0)))) ? idx(idx(get(E[3].o->v[0], W[119], &C[259]), get(E[2].o->v[0], W[92], &C[260])), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_400, ({ auto t_401 = idx(E[1], n_54); tru(t_401) ? t_401 : js_objlit(nullptr, nullptr, 0); })); t_400; });
}
static V w7(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b7(E, (n > 0 ? A[0] : UNDEF))); }
/* some, circle-face.js:12 */
static V b8(V q_55) {
return js_add(idx(q_55, 0), (js_random() * (num(idx(q_55, 1)) - num(idx(q_55, 0)))));
}
static V w8(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b8((n > 0 ? A[0] : UNDEF))); }
/* off, circle-face.js:18 */
static bool b10(V *E) {
return !!(tru(get(E[0], W[251], &C[261])) && tru(js_mcall(E[0], W[251], M_none, 0, nullptr)));
}
static V w10(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b10(E)); }
/* has, circle-face.js:19 */
static V b11(V *E) {
bool on_59 = (!tru(js_call(E[0].o->v[0], 0, nullptr))); (void)on_59;
return js_objlit(KT[44], Vs({ ({ auto t_402 = B(on_59); tru(t_402) ? js_mcall(E[1], W[252], M_none, 1, Vs({ S(W[76]) })) : t_402; }), ({ auto t_403 = B(on_59); tru(t_403) ? js_mcall(E[1], W[252], M_none, 1, Vs({ S(W[77]) })) : t_403; }), ({ auto t_404 = B(on_59); tru(t_404) ? js_mcall(E[1], W[252], M_none, 1, Vs({ S(W[80]) })) : t_404; }), ({ auto t_405 = B(on_59); tru(t_405) ? js_mcall(E[1], W[252], M_none, 1, Vs({ S(W[79]) })) : t_405; }) }), 4);
return UNDEF;
}
static V w11(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b11(E)); }
/* a function, circle-face.js:20 */
static V b13(V *E, V q_60) {
return js_mcall(E[0], W[252], M_none, 1, Vs({ q_60 }));
}
static V w13(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b13(E, (n > 0 ? A[0] : UNDEF))); }
/* wears, circle-face.js:20 */
static V b12(V *E) {
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? js_arr(nullptr, 0) : js_mcall(get(E[1].o->v[0], W[181], &C[262]), W[253], M_filter, 1, Vs({ js_fn(w13, Vs({ E[2] }), 1) })));
}
static V w12(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b12(E)); }
/* seat, circle-face.js:22 */
static V b14(V *E, V h_61, V on_62) {
return idx(get(E[0].o->v[0], W[160], &C[263]), (tru(js_mcall(on_62, W[247], M_includes, 1, Vs({ S(W[161]) }))) ? S(W[161]) : (tru(get(h_61, W[76], &C[264])) ? S(W[76]) : (tru(get(h_61, W[77], &C[265])) ? S(W[77]) : S(W[78])))));
}
static V w14(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b14(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* up, circle-face.js:23 */
static V b15(V *E, V h_63, V on_64) {
return (tru(js_mcall(on_64, W[247], M_includes, 1, Vs({ S(W[160]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_63, on_64 })), get(get(E[1].o->v[0], W[160], &C[266]), W[164], &C[267])) : N(mx(mx(num(js_call(E[2].o->v[0], 1, Vs({ h_63 }))), num((tru(js_mcall(on_64, W[247], M_includes, 1, Vs({ S(W[159]) }))) ? get(E[1].o->v[0], W[183], &C[268]) : N((float)(0))))), num((tru(js_mcall(on_64, W[247], M_includes, 1, Vs({ S(W[161]) }))) ? get(E[1].o->v[0], W[161], &C[269]) : N((float)(0)))))));
}
static V w15(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b15(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* neck, circle-face.js:24 */
static V b16(V *E, V h_65) {
return (tru(get(h_65, W[79], &C[270])) ? js_add(get(get(E[0].o->v[0], W[186], &C[271]), W[79], &C[272]), (tru(get(h_65, W[80], &C[273])) ? get(get(E[0].o->v[0], W[186], &C[274]), W[166], &C[275]) : N((float)(0)))) : (tru(get(h_65, W[80], &C[276])) ? get(get(E[0].o->v[0], W[186], &C[277]), W[80], &C[278]) : get(get(E[0].o->v[0], W[186], &C[279]), W[78], &C[280])));
}
static V w16(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b16(E, (n > 0 ? A[0] : UNDEF))); }
/* down, circle-face.js:25 */
static V b17(V *E, V h_66, V on_67) {
return (tru(js_mcall(on_67, W[247], M_includes, 1, Vs({ S(W[158]) }))) ? js_add(js_call(E[0], 1, Vs({ h_66 })), ((num(get(E[1].o->v[0], W[184], &C[281])) * num(get(E[1].o->v[0], W[109], &C[282]))) / (float)(15))) : js_call(E[2].o->v[0], 1, Vs({ h_66 })));
}
static V w17(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b17(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:25 */
static V b19(V *E, V q_69) {
return ({ auto t_408 = idx(get(E[0].o->v[0], W[187], &C[284]), q_69); tru(t_408) ? t_408 : N((float)(0)); });
}
static V w19(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b19(E, (n > 0 ? A[0] : UNDEF))); }
/* out, circle-face.js:25 */
static float b18(V *E, V on_68) {
return ({ V t_406 = ({ V t_407 = js_arr(nullptr, 0); js_push(t_407, js_add(get(E[0].o->v[0], W[28], &C[283]), (float)(1))); js_push_all(t_407, js_mcall(on_68, W[248], M_map, 1, Vs({ js_fn(w19, Vs({ O(E[1].o) }), 1) }))); t_407; }); js_minmax(true, t_406.o->n, t_406.o->v); });
}
static V w18(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b18(E, (n > 0 ? A[0] : UNDEF))); }
/* top, circle-face.js:26 */
static V b20(V *E, V h_70) {
return (tru(get(h_70, W[76], &C[285])) ? get(get(E[0].o->v[0], W[138], &C[286]), W[76], &C[287]) : (tru(get(h_70, W[77], &C[288])) ? get(get(E[0].o->v[0], W[138], &C[289]), W[77], &C[290]) : get(get(E[0].o->v[0], W[138], &C[291]), W[78], &C[292])));
}
static V w20(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b20(E, (n > 0 ? A[0] : UNDEF))); }
/* bottom, circle-face.js:26 */
static V b21(V *E, V h_71) {
return (tru(get(h_71, W[79], &C[293])) ? get(get(E[0].o->v[0], W[139], &C[294]), W[79], &C[295]) : (tru(get(h_71, W[80], &C[296])) ? get(get(E[0].o->v[0], W[139], &C[297]), W[80], &C[298]) : get(get(E[0].o->v[0], W[139], &C[299]), W[78], &C[300])));
}
static V w21(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b21(E, (n > 0 ? A[0] : UNDEF))); }
/* light, circle-face.js:32 */
static float b24(V c_86) {
V v_87 = N(js_parseint(js_mcall(c_86, W[254], M_slice, 1, Vs({ N((float)(1)) })), (float)(16))); (void)v_87;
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
(void)js_mcall(l_90, W[221], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w26, Vs({ p_88, val(v_93), val(t_92) }), 3) })) })); } }
return l_90;
return UNDEF;
}
static V w25(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b25((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* span, circle-face.js:88 */
static V b42(V *E, V q_198) {
return js_add(js_call(E[0].o->v[0], 1, Vs({ q_198 })), js_call(E[1].o->v[0], 1, Vs({ q_198 })));
}
static V w42(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b42(E, (n > 0 ? A[0] : UNDEF))); }
/* faceWide, circle-face.js:89 */
static float b43(V *E, float e_199, float k_200) {
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? (((num(get(E[1].o->v[0], W[128], &C[301])) - ((float)(2) * num(get(E[1].o->v[0], W[57], &C[302])))) / (float)(2)) * k_200) : (num(get(E[1].o->v[0], W[127], &C[303])) * e_199));
}
static V w43(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b43(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* meterHigh, circle-face.js:109 */
static float b49(V *E, float k_258) {
return (((num(js_add((num(js_add(js_add(js_add((num(get(E[0].o->v[0], W[123], &C[306])) / (float)(2)), get(E[0].o->v[0], W[57], &C[307])), get(E[0].o->v[0], W[129], &C[308])), get(E[0].o->v[0], W[81], &C[309]))) - num(get(E[0].o->v[0], W[194], &C[310]))), get(E[0].o->v[0], W[195], &C[311]))) * k_258) * (float)(390)) / (float)(360));
}
static V w49(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b49(E, (n > 0 ? num(A[0]) : NAN))); }
/* lips, circle-face.js:126 */
static V b55(V *E, V h_290, V p_291) {
return ((tru(get(h_290, W[79], &C[312])) && tru(p_291)) ? js_add(js_add(js_add((tru(get(h_290, W[80], &C[313])) ? get(get(E[0].o->v[0], W[79], &C[314]), W[97], &C[315]) : get(get(E[0].o->v[0], W[79], &C[316]), W[81], &C[317])), ((fabsf(num(get(p_291, W[103], &C[318]))) * num(get(get(E[0].o->v[0], W[79], &C[319]), W[98], &C[320]))) / (float)(2))), mx((float)(0), num(get(p_291, W[104], &C[321])))), (num(get(get(E[0].o->v[0], W[79], &C[322]), W[87], &C[323])) / (float)(2))) : N((float)(0)));
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dressed, circle-face.js:127 */
static V b56(V *E, V x_292, V cx_293, V ey_294, V e_295, V on_296, V ink_297, V dark_298, V back_299, V h_300, V p_301) {
return js_call(E[0].o->v[0], 12, Vs({ x_292, cx_293, js_add(ey_294, (mx(num(js_call(E[1], 1, Vs({ h_300 }))), num(js_add(js_call(E[2], 2, Vs({ h_300, p_301 })), get(E[3].o->v[0], W[185], &C[324])))) * num(e_295))), N(((num(get(E[3].o->v[0], W[109], &C[325])) * num(e_295)) / (float)(15))), on_296, ink_297, dark_298, back_299, ey_294, e_295, h_300, N(((tru(get(h_300, W[76], &C[326])) && tru(p_301)) ? ((num(js_add(get(p_301, W[100], &C[327]), get(p_301, W[101], &C[328]))) / (float)(2)) * num(get(get(E[4].o->v[0], W[76], &C[329]), W[88], &C[330]))) : (float)(0))) }));
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* smallWide, circle-face.js:130 */
static float b58(V *E, float h_309) {
return ((((float)(2) * num(js_add(get(E[0].o->v[0], W[28], &C[331]), (float)(1)))) * h_309) * num(get(get(E[0].o->v[0], W[32], &C[332]), W[94], &C[333])));
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:5 */
static V b4(V api_1) {
Obj *F_2 = box(UNDEF); Obj *LID_3 = box(UNDEF); Obj *TAU_4 = box(UNDEF); Obj *mx_5 = box(UNDEF); Obj *cl_6 = box(UNDEF); Obj *REST_7 = box(UNDEF); Obj *BAR_9 = box(UNDEF); Obj *CL_10 = box(UNDEF); Obj *SELF_11 = box(UNDEF); Obj *by_12 = box(UNDEF); Obj *some_14 = box(UNDEF); Obj *off_16 = box(UNDEF); Obj *has_17 = box(UNDEF); Obj *wears_18 = box(UNDEF); Obj *seat_19 = box(UNDEF); Obj *up_20 = box(UNDEF); Obj *down_22 = box(UNDEF); Obj *out_23 = box(UNDEF); Obj *top_24 = box(UNDEF); Obj *bottom_25 = box(UNDEF); Obj *light_28 = box(UNDEF); Obj *curve_29 = box(UNDEF); Obj *lashes_30 = box(UNDEF); Obj *mouth_32 = box(UNDEF); Obj *draw_33 = box(UNDEF); Obj *span_34 = box(UNDEF); Obj *faceWide_35 = box(UNDEF); Obj *barFits_36 = box(UNDEF); Obj *MT_38 = box(UNDEF); Obj *ROOT_41 = box(UNDEF); Obj *dress_42 = box(UNDEF); Obj *NONE_45 = box(UNDEF); V self_15 = js_fn(w9, Vs({ O(has_17), O(by_12), O(SELF_11), O(some_14) }), 4); (void)self_15; V place_26 = js_fn(w22, Vs({ O(wears_18), O(up_20), O(down_22), O(F_2), O(CL_10) }), 5); (void)place_26; V between_27 = js_fn(w23, Vs({ O(wears_18), O(up_20), O(down_22), O(out_23) }), 4); (void)between_27; bset(lashes_30, js_fn(w27, Vs({ O(F_2), O(mx_5), O(curve_29), O(TAU_4) }), 4)); V smile_31 = js_fn(w30, nullptr, 0); (void)smile_31; bset(mouth_32, js_fn(w32, Vs({ O(F_2) }), 1)); bset(draw_33, js_fn(w35, Vs({ O(off_16), O(light_28), api_1, O(wears_18), O(mx_5), O(LID_3), O(F_2), O(TAU_4), O(cl_6), O(lashes_30), O(mouth_32) }), 11)); bset(barFits_36, js_fn(w44, Vs({ O(BAR_9), O(span_34), O(faceWide_35) }), 3)); V bar_37 = js_fn(w45, Vs({ O(barFits_36), O(mx_5), O(faceWide_35), O(span_34), O(cl_6), O(BAR_9), O(draw_33), O(bottom_25), O(top_24) }), 9); (void)bar_37; V meter_39 = js_fn(w47, Vs({ O(MT_38), O(span_34), O(cl_6), O(draw_33), O(bottom_25), O(top_24) }), 6); (void)meter_39; bset(dress_42, js_fn(w50, Vs({ O(seat_19), O(ROOT_41), O(CL_10) }), 3)); V small_46 = js_fn(w57, Vs({ O(F_2), O(draw_33), O(REST_7), O(NONE_45) }), 4); (void)small_46; 
bset(F_2, get(get(js_global("window"), W[202], &C[247]), W[197], &C[248]));
bset(LID_3, get(get(js_global("window"), W[202], &C[249]), W[198], &C[250]));
bset(TAU_4, val((3.14159265f * (float)(2))));
bset(mx_5, js_fn(w5, nullptr, 0));
bset(cl_6, js_fn(w6, nullptr, 0));
bset(REST_7, ({ V t_399 = js_objlit(nullptr, nullptr, 0); js_put(t_399, W[225], N((float)(0))); js_put(t_399, W[226], N((float)(0))); js_put(t_399, W[109], N((float)(0))); js_put(t_399, W[110], N((float)(0))); js_put(t_399, W[107], get(F_2->v[0], W[137], &C[251])); js_put(t_399, W[112], N((float)(0))); js_put(t_399, W[111], N((float)(0))); js_put(t_399, W[108], N((float)(0))); js_put(t_399, W[220], N((float)(0))); js_assign(t_399, get(F_2->v[0], W[140], &C[252])); t_399; }));
V MOODS_8 = get(F_2->v[0], W[143], &C[253]); (void)MOODS_8;
bset(BAR_9, get(F_2->v[0], W[147], &C[254]));
bset(CL_10, get(get(js_global("window"), W[202], &C[255]), W[199], &C[256]));
bset(SELF_11, get(F_2->v[0], W[144], &C[257]));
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


bset(MT_38, get(get(js_global("window"), W[202], &C[304]), W[201], &C[305]));

V meterHigh_40 = js_fn(w49, Vs({ O(MT_38) }), 1); (void)meterHigh_40;
bset(ROOT_41, val((-2.2f)));

V lips_43 = js_fn(w55, Vs({ O(F_2) }), 1); (void)lips_43;
V dressed_44 = js_fn(w56, Vs({ O(dress_42), neck_21, lips_43, O(CL_10), O(F_2) }), 5); (void)dressed_44;
bset(NONE_45, js_objlit(nullptr, nullptr, 0));

V smallWide_47 = js_fn(w58, Vs({ O(F_2) }), 1); (void)smallWide_47;
return js_objlit(KT[45], Vs({ off_16->v[0], draw_33->v[0], mouth_32->v[0], smile_31, seat_19->v[0], place_26, between_27, wears_18->v[0], dress_42->v[0], dressed_44, up_20->v[0], down_22->v[0], out_23->v[0], CL_10->v[0], bar_37, barFits_36->v[0], meter_39, meterHigh_40, self_15, get(SELF_11->v[0], W[122], &C[334]), mood_13, top_24->v[0], bottom_25->v[0], MOODS_8, BAR_9->v[0], has_17->v[0], small_46, smallWide_47, REST_7->v[0], get(F_2->v[0], W[141], &C[335]), get(F_2->v[0], W[145], &C[336]), get(F_2->v[0], W[146], &C[337]) }), 32);
return UNDEF;
}
static V w4(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b4((n > 0 ? A[0] : UNDEF))); }
/* the script circle-face.js */
static void s59(void) {
set(js_global("window"), W[277], js_fn(w4, nullptr, 0), &C[338]);

}
/* cl, his-hand.js:4 */
static float b62(V v_413) {
return mx((float)(0), mn((float)(1), num(v_413)));
}
static V w62(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b62((n > 0 ? A[0] : UNDEF))); }
/* at, his-hand.js:8 */
static V b66(V *E, V p_445) {
V u_433 = idx(p_445, 0); (void)u_433; V v_434 = idx(p_445, 1); (void)v_434; return js_arr(Vs({ js_add(get(E[0], W[278], &C[343]), ((((num(u_433) * num(get(E[0], W[67], &C[344]))) * num(E[1])) - (num(v_434) * num(E[2]))) * num(get(E[0], W[279], &C[345])))), js_add(get(E[0], W[81], &C[346]), ((((num(u_433) * num(get(E[0], W[67], &C[347]))) * num(E[2])) + (num(v_434) * num(E[1]))) * num(get(E[0], W[279], &C[348])))) }), 2);
}
static V w66(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b66(E, (n > 0 ? A[0] : UNDEF))); }
/* p, his-hand.js:5 */
static V b64(V *E, V i_417) {
return idx(E[0], mx((float)(0), mn((js_len(E[0]) - (float)(1)), num(i_417))));
}
static V w64(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b64(E, (n > 0 ? A[0] : UNDEF))); }
/* smooth, his-hand.js:5 */
static V b63(V x_414, V P_415) {
V p_416 = js_fn(w64, Vs({ P_415 }), 1); (void)p_416;
(void)js_mcall(x_414, W[207], M_beginPath, 0, nullptr);
(void)({ V t_448 = x_414; V t_449 = ({ V t_450 = js_arr(nullptr, 0); js_push_all(t_450, idx(P_415, 0)); t_450; }); js_mcall(t_448, W[208], M_moveTo, t_449.o->n, t_449.o->v); });
{ int i_418 = 0; (void)i_418; for (; (((float)((i_418 + 1)) < js_len(P_415))); i_418++) { V a_419 = js_call(p_416, 1, Vs({ N((float)((i_418 - 1))) })); (void)a_419; V b_420 = js_call(p_416, 1, Vs({ N((float)(i_418)) })); (void)b_420; V c_421 = js_call(p_416, 1, Vs({ N((float)((i_418 + 1))) })); (void)c_421; V d_422 = js_call(p_416, 1, Vs({ N((float)((i_418 + 2))) })); (void)d_422;
(void)({ V t_451 = x_414; V t_452 = ({ V t_453 = js_arr(nullptr, 0); js_push(t_453, js_add(idx(b_420, 0), ((num(idx(c_421, 0)) - num(idx(a_419, 0))) / (float)(6)))); js_push(t_453, js_add(idx(b_420, 1), ((num(idx(c_421, 1)) - num(idx(a_419, 1))) / (float)(6)))); js_push(t_453, N((num(idx(c_421, 0)) - ((num(idx(d_422, 0)) - num(idx(b_420, 0))) / (float)(6))))); js_push(t_453, N((num(idx(c_421, 1)) - ((num(idx(d_422, 1)) - num(idx(b_420, 1))) / (float)(6))))); js_push_all(t_453, c_421); t_453; }); js_mcall(t_451, W[280], M_bezierCurveTo, t_452.o->n, t_452.o->v); }); } }
return UNDEF;
}
static V w63(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b63((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b68(V *E, V k_437) {
return js_add(idx(E[0], k_437), ((num(js_add(idx(idx(get(PT_409, W[189], &C[358]), E[1]), k_437), ((num(idx(idx(get(PT_409, W[190], &C[359]), E[1]), k_437)) - num(idx(idx(get(PT_409, W[189], &C[360]), E[1]), k_437))) * num(E[2])))) - num(idx(E[0], k_437))) * num(E[3])));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b67(V *E, V o_435, V i_436) {
return js_call(E[0], 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w68, Vs({ o_435, i_436, val(num(E[1])), val(num(E[2])) }), 4) })) }));
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:11 */
static V b69(V *E, V k_440) {
return js_add(idx(E[0], k_440), ((num(idx(E[1], k_440)) - num(idx(E[0], k_440))) * num(E[2])));
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69(E, (n > 0 ? A[0] : UNDEF))); }
/* draw, his-hand.js:7 */
static V b65(V x_423, V H_424, V ink_425, V back_426) {
float co_427 = cosf(num(get(H_424, W[94], &C[339]))); (void)co_427;
float si_428 = sinf(num(get(H_424, W[94], &C[340]))); (void)si_428;
float c_429 = b62(get(H_424, W[189], &C[341])); (void)c_429;
float f_430 = b62(get(H_424, W[190], &C[342])); (void)f_430;
V at_431 = js_fn(w66, Vs({ H_424, val(co_427), val(si_428) }), 3); (void)at_431;
(void)js_mcall(x_423, W[210], M_save, 0, nullptr);
set(x_423, W[213], ({ auto t_446 = S(W[211]); set(x_423, W[212], t_446, &C[349]); t_446; }), &C[350]);
set(x_423, W[216], ink_425, &C[351]);
set(x_423, W[215], back_426, &C[352]);
set(x_423, W[214], val(((num(get(PT_409, W[96], &C[353])) * num(get(H_424, W[279], &C[354]))) * num(({ auto t_447 = get(H_424, W[96], &C[355]); tru(t_447) ? t_447 : N((float)(1)); })))), &C[356]);
(void)b63(x_423, js_mcall(get(PT_409, W[93], &C[357]), W[248], M_map, 1, Vs({ js_fn(w67, Vs({ at_431, val(f_430), val(c_429) }), 3) })));
(void)js_mcall(x_423, W[167], M_fill, 0, nullptr);
(void)js_mcall(x_423, W[218], M_stroke, 0, nullptr);
float fold_432 = b62(N((((float)(2) * c_429) - (float)(1)))); (void)fold_432;
if (((fold_432 > (float)(0)))) { { V l_454 = get(PT_409, W[191], &C[361]); if (l_454.t != T_OBJ || l_454.o->kind != K_ARR) js_bad("for of"); else for (int i_455 = 0; i_455 < l_454.o->n; i_455++) { V t_456 = l_454.o->v[i_455]; V a_438 = idx(t_456, 0); (void)a_438; V b_439 = idx(t_456, 1); (void)b_439; { (void)b63(x_423, js_arr(Vs({ js_call(at_431, 1, Vs({ a_438 })), js_call(at_431, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w69, Vs({ a_438, b_439, val(fold_432) }), 3) })) })) }), 2));
(void)js_mcall(x_423, W[218], M_stroke, 0, nullptr); } } } }
(void)js_mcall(x_423, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w65(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b65((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, his-hand.js:13 */
static V b70(V x_441, V H_442, V ink_443, V back_444) {
return b65(x_441, ({ V t_457 = js_objlit(nullptr, nullptr, 0); js_put(t_457, W[189], N((float)(1))); js_put(t_457, W[190], N((float)(1))); js_assign(t_457, H_442); t_457; }), ink_443, back_444);
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* the script his-hand.js */
static void s71(void) {
draw_412 = js_fn(w65, nullptr, 0); 
PT_409 = get(get(js_global("window"), W[202], &C[362]), W[200], &C[363]);
cl_410 = js_fn(w62, nullptr, 0);
smooth_411 = js_fn(w63, nullptr, 0);

set(js_global("window"), W[282], js_objlit(KT[46], Vs({ draw_412, js_fn(w70, nullptr, 0), get(PT_409, W[24], &C[364]) }), 3), &C[365]);

}
/* a function, clock-faces.js:26 */
static V b80(V *E, V q_501, V i_502) {
if (!tru(i_502)) { (void)js_mcall(E[0], W[208], M_moveTo, 2, Vs({ idx(q_501, 0), idx(q_501, 1) })); } else { if (((js_len(q_501) == (float)(2)))) { (void)js_mcall(E[0], W[223], M_lineTo, 2, Vs({ idx(q_501, 0), idx(q_501, 1) })); } else { if (((js_len(q_501) == (float)(6)))) { (void)js_mcall(E[0], W[280], M_bezierCurveTo, 6, Vs({ idx(q_501, 0), idx(q_501, 1), idx(q_501, 2), idx(q_501, 3), idx(q_501, 4), idx(q_501, 5) })); } else { (void)js_mcall(E[0], W[217], M_closePath, 0, nullptr); } } }
return UNDEF;
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* digit, clock-faces.js:24 */
static V b79(V g_490, V n_491, V x_492, V y_493, float h_494, float pen_495, V ink_496, V r_497, V sx_498, V rim_499) {
float k_500 = (h_494 / (float)(100)); (void)k_500;
(void)js_mcall(g_490, W[210], M_save, 0, nullptr);
(void)js_mcall(g_490, W[283], M_translate, 2, Vs({ x_492, y_493 }));
if (tru(r_497)) { (void)js_mcall(g_490, W[284], M_rotate, 1, Vs({ r_497 })); }
(void)js_mcall(g_490, W[285], M_scale, 2, Vs({ N((k_500 * mx(0.04f, num(sx_498)))), N(k_500) }));
(void)js_mcall(g_490, W[283], M_translate, 2, Vs({ N((float)((-30))), N((float)((-50))) }));
set(g_490, W[213], ({ auto t_674 = S(W[211]); set(g_490, W[212], t_674, &C[366]); t_674; }), &C[367]);
(void)js_mcall(g_490, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(idx(DIGITS_469, n_491), W[206], M_forEach, 1, Vs({ js_fn(w80, Vs({ g_490 }), 1) }));
if (tru(rim_499)) { set(g_490, W[216], DARK_459, &C[368]);
set(g_490, W[214], val(((pen_495 + (float)(9)) / k_500)), &C[369]);
(void)js_mcall(g_490, W[218], M_stroke, 0, nullptr); }
set(g_490, W[216], ink_496, &C[370]);
set(g_490, W[214], val((pen_495 / k_500)), &C[371]);
(void)js_mcall(g_490, W[218], M_stroke, 0, nullptr);
(void)js_mcall(g_490, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* number, clock-faces.js:29 */
static V b81(V g_503, float v_504, V two_505, float x_506, V y_507, float h_508, V pen_509, V gap_510, V ink_511) {
V wide_512 = js_add((h_508 * 0.6f), gap_510); (void)wide_512;
V both_513 = ({ auto t_675 = two_505; tru(t_675) ? t_675 : B((v_504 > (float)(9))); }); (void)both_513;
if (tru(both_513)) { (void)b79(g_503, N(floorf((v_504 / (float)(10)))), N((x_506 - (num(wide_512) / (float)(2)))), y_507, h_508, num(pen_509), ink_511, N((float)(0)), N((float)(1)), B(false)); }
(void)b79(g_503, N(fmodf(v_504, (float)(10))), N((tru(both_513) ? (x_506 + (num(wide_512) / (float)(2))) : x_506)), y_507, h_508, num(pen_509), ink_511, N((float)(0)), N((float)(1)), B(false));
return UNDEF;
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* disc, clock-faces.js:30 */
static V b82(V g_514, V x_515, V y_516, V r_517, V c_518) {
if (((num(r_517) <= (float)(0)))) { return UNDEF; }
set(g_514, W[215], c_518, &C[372]);
(void)js_mcall(g_514, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_514, W[209], M_arc, 5, Vs({ x_515, y_516, r_517, N((float)(0)), N(TAU_463) }));
(void)js_mcall(g_514, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* px, clock-faces.js:8 */
static float b77(V a_486, float r_487) {
return (sinf(num(a_486)) * r_487);
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* py, clock-faces.js:8 */
static float b78(V a_488, float r_489) {
return ((-cosf(num(a_488))) * r_489);
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* ball, clock-faces.js:36 */
static V b86(V g_535, V a_536, V r_537) {
if (((num(r_537) > (float)(0)))) { (void)({ auto a_676 = g_535; auto a_677 = N(b77(a_536, EDGE_476)); auto a_678 = N(b78(a_536, EDGE_476)); auto a_679 = js_add(r_537, 3.5f); auto a_680 = DARK_459; b82(a_676, a_677, a_678, a_679, a_680); });
(void)({ auto a_681 = g_535; auto a_682 = N(b77(a_536, EDGE_476)); auto a_683 = N(b78(a_536, EDGE_476)); auto a_684 = r_537; auto a_685 = LIGHT_460; b82(a_681, a_682, a_683, a_684, a_685); }); }
return UNDEF;
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* cl, clock-faces.js:8 */
static float b74(V v_480) {
return mx((float)(0), mn((float)(1), num(v_480)));
}
static V w74(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b74((n > 0 ? A[0] : UNDEF))); }
/* ease, clock-faces.js:8 */
static float b76(V v_484) {
float k_485 = b74(v_484); (void)k_485;
return ((k_485 * k_485) * ((float)(3) - ((float)(2) * k_485)));
return 0;
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? A[0] : UNDEF))); }
/* mix, clock-faces.js:8 */
static float b75(float a_481, float b_482, float k_483) {
return (a_481 + ((b_482 - a_481) * k_483));
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* part, clock-faces.js:33 */
static V b85(V g_531, float a_532, V f_533) {
V was_534 = get(g_531, W[228], &C[373]); (void)was_534;
set(g_531, W[228], val((num(was_534) * a_532)), &C[374]);
(void)js_call(f_533, 0, nullptr);
set(g_531, W[228], was_534, &C[375]);
return UNDEF;
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* ring, clock-faces.js:32 */
static V b84(V g_525, V x_526, V y_527, V r_528, V w_529, V c_530) {
set(g_525, W[216], c_530, &C[376]);
set(g_525, W[214], w_529, &C[377]);
(void)js_mcall(g_525, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_525, W[209], M_arc, 5, Vs({ x_526, y_527, r_528, N((float)(0)), N(TAU_463) }));
(void)js_mcall(g_525, W[218], M_stroke, 0, nullptr);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, clock-faces.js:41 */
static V b88(V *E) {
return b84(E[0], N((float)(0)), N((float)(0)), N((float)(174)), N((float)(6)), LIGHT_460);
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88(E)); }
/* bar, clock-faces.js:31 */
static V b83(V g_519, V a_520, V r0_521, V r1_522, V pen_523, V c_524) {
set(g_519, W[216], c_524, &C[381]);
set(g_519, W[214], pen_523, &C[382]);
set(g_519, W[213], S(W[211]), &C[383]);
(void)js_mcall(g_519, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_519, W[208], M_moveTo, 2, Vs({ N(b77(a_520, num(r0_521))), N(b78(a_520, num(r0_521))) }));
(void)js_mcall(g_519, W[223], M_lineTo, 2, Vs({ N(b77(a_520, num(r1_522))), N(b78(a_520, num(r1_522))) }));
(void)js_mcall(g_519, W[218], M_stroke, 0, nullptr);
return UNDEF;
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* seconds, clock-faces.js:37 */
static V b87(V g_538, V how_539, float s_540, V from_541) {
float n_542 = floorf(s_540); (void)n_542;
float f_543 = (s_540 - n_542); (void)f_543;
float a_544 = ((n_542 / (float)(60)) * TAU_463); (void)a_544;
if ((eq(how_539, N((float)(1))))) { if (((f_543 < 0.22f))) { (void)b86(g_538, N((a_544 - (TAU_463 / (float)(60)))), N((BALL_477 * ((float)(1) - b76(N((f_543 / 0.22f))))))); }
(void)b86(g_538, N(a_544), N((BALL_477 * (((f_543 < 0.22f)) ? (b76(N((f_543 / 0.22f))) * 1.15f) : b75(1.15f, (float)(1), b76(N(((f_543 - 0.22f) / 0.15f)))))))); }
if ((eq(how_539, N((float)(2))))) { (void)b86(g_538, N(((s_540 / (float)(60)) * TAU_463)), N(BALL_477)); }
if ((eq(how_539, N((float)(3))))) { (void)b85(g_538, 0.16f, js_fn(w88, Vs({ g_538 }), 1));
set(g_538, W[214], val(6), &C[378]);
set(g_538, W[213], S(W[211]), &C[379]);
set(g_538, W[216], LIGHT_460, &C[380]);
float top_545 = ((-TAU_463) / (float)(4)); (void)top_545;
if (((s_540 < 0.8f))) { (void)js_mcall(g_538, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_538, W[209], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(((b76(N((s_540 / 0.8f))) * TAU_463) + top_545)), N((TAU_463 + top_545)) }));
(void)js_mcall(g_538, W[218], M_stroke, 0, nullptr); }
(void)js_mcall(g_538, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_538, W[209], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(top_545), N((mx(0.001f, ((s_540 / (float)(60)) * TAU_463)) + top_545)) }));
(void)js_mcall(g_538, W[218], M_stroke, 0, nullptr); }
if ((eq(how_539, N((float)(4))))) { float k_546 = (((f_543 < 0.14f)) ? (b76(N((f_543 / 0.14f))) * 1.12f) : ((float)(1) + ((0.12f * expf(((-(f_543 - 0.14f)) * (float)(22)))) * cosf(((f_543 - 0.14f) * (float)(40)))))); (void)k_546;
(void)b83(g_538, N(((((n_542 - (float)(1)) + k_546) / (float)(60)) * TAU_463)), from_541, N((float)(168)), N(2.6f), LIGHT_460); }
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* H, clock-faces.js:53 */
static V b96(V *E, V w_589) {
return js_objlit(KT[47], Vs({ N(num(E[0])), N(num(E[1])), E[2], N((float)(num(E[3]))), E[4], N((float)(1)), N((float)(1)), w_589 }), 8);
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, clock-faces.js:52 */
static V b95(V *E, V g_578, V a_579, float tip_580, V U_581, V full_582) {
int side_583 = (((sinf(num(a_579)) >= (-0.000001f))) ? 1 : (-1)); (void)side_583;
float off_584 = ((0.17f * num(U_581)) * (float)(side_583)); (void)off_584;
float line_585 = (tru(full_582) ? 1.9f : 1.1f); (void)line_585;
float x_586 = (b77(a_579, (tip_580 - (1.2f * num(U_581)))) + (off_584 * cosf(num(a_579)))); (void)x_586;
float y_587 = (b78(a_579, (tip_580 - (1.2f * num(U_581)))) + (off_584 * sinf(num(a_579)))); (void)y_587;
V H_588 = js_fn(w96, Vs({ val(x_586), val(y_587), a_579, val(side_583), U_581 }), 5); (void)H_588;
(void)js_call(E[0].o->v[0], 4, Vs({ g_578, js_call(H_588, 1, Vs({ N((line_585 + (69.6f / num(U_581)))) })), DARK_459, DARK_459 }));
(void)js_call(E[0].o->v[0], 4, Vs({ g_578, js_call(H_588, 1, Vs({ N(line_585) })), LIGHT_460, (tru(full_582) ? LIGHT_460 : DARK_459) }));
if (!tru(full_582)) { return UNDEF; }
(void)js_mcall(g_578, W[210], M_save, 0, nullptr);
(void)js_mcall(g_578, W[283], M_translate, 2, Vs({ N(x_586), N(y_587) }));
(void)js_mcall(g_578, W[284], M_rotate, 1, Vs({ a_579 }));
(void)js_mcall(g_578, W[285], M_scale, 2, Vs({ N(((float)(side_583) * num(U_581))), U_581 }));
set(g_578, W[216], DARK_459, &C[388]);
set(g_578, W[214], val(0.1f), &C[389]);
set(g_578, W[213], S(W[211]), &C[390]);
{ V l_686 = get(PT_462, W[191], &C[391]); if (l_686.t != T_OBJ || l_686.o->kind != K_ARR) js_bad("for of"); else for (int i_687 = 0; i_687 < l_686.o->n; i_687++) { V t_688 = l_686.o->v[i_687]; V p_590 = idx(t_688, 0); (void)p_590; V q_591 = idx(t_688, 1); (void)q_591; { (void)js_mcall(g_578, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_578, W[208], M_moveTo, 2, Vs({ idx(p_590, 0), idx(p_590, 1) }));
(void)js_mcall(g_578, W[223], M_lineTo, 2, Vs({ idx(q_591, 0), idx(q_591, 1) }));
(void)js_mcall(g_578, W[218], M_stroke, 0, nullptr); } } }
(void)js_mcall(g_578, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_578, W[208], M_moveTo, 2, Vs({ N((-0.29f)), N(0.06f) }));
(void)js_mcall(g_578, W[223], M_lineTo, 2, Vs({ N((-0.155f)), N(0.19f) }));
(void)js_mcall(g_578, W[218], M_stroke, 0, nullptr);
(void)js_mcall(g_578, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* hands, clock-faces.js:57 */
static V b97(V *E, V g_592, V s_593) {
V T_594 = js_call(E[0].o->v[0], 0, nullptr); (void)T_594;
V quiet_595 = get(E[1], W[288], &C[392]); (void)quiet_595;
if (((num(quiet_595) > (float)(2)))) { (void)b87(g_592, quiet_595, num(s_593), N((float)((tru(E[2].o->v[0]) ? 74 : 12)))); }
{ int i_596 = 0; (void)i_596; for (; ((i_596 < 12)); i_596++) { (void)({ auto a_689 = g_592; auto a_690 = N(b77(N((((float)(i_596) * TAU_463) / (float)(12))), 174.5f)); auto a_691 = N(b78(N((((float)(i_596) * TAU_463) / (float)(12))), 174.5f)); auto a_692 = N((tru((i_596 % 3)) ? 2.6f : (tru(quiet_595) ? ((eq(quiet_595, N((float)(3)))) ? 2.9f : (float)(4)) : (float)(5)))); auto a_693 = ((tru((i_596 % 3)) || tru(quiet_595)) ? HALF_461 : LIGHT_460); b82(a_689, a_690, a_691, a_692, a_693); }); } }
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[289], M_none, 5, Vs({ g_592, N((float)(0)), N((float)(5)), N(0.44f), js_objlit(KT[48], Vs({ N(b77(get(T_594, W[290], &C[393]), 0.8f)), N(b78(get(T_594, W[290], &C[394]), 0.8f)), N(0.8f), N(0.9f) }), 4) })); } else { (void)b82(g_592, N((float)(0)), N((float)(0)), N((float)(7)), LIGHT_460); }
(void)js_call(E[3].o->v[0], 5, Vs({ g_592, get(T_594, W[290], &C[395]), N((float)(165)), N(23.5f), B(false) }));
(void)js_call(E[3].o->v[0], 5, Vs({ g_592, get(T_594, W[291], &C[396]), N((float)(125)), N(29.5f), B(true) }));
if (((eq(quiet_595, N((float)(1)))) || (eq(quiet_595, N((float)(2)))))) { (void)b87(g_592, quiet_595, num(s_593), N((float)(0))); }
return UNDEF;
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bars, clock-faces.js:63 */
static V b98(V *E, V g_597, V s_598) {
V T_599 = js_call(E[0].o->v[0], 0, nullptr); (void)T_599;
{ int i_600 = 0; (void)i_600; for (; ((i_600 < 60)); i_600++) { if (tru((i_600 % 5))) { (void)({ auto a_694 = g_597; auto a_695 = N(b77(N((((float)(i_600) * TAU_463) / (float)(60))), (float)(171))); auto a_696 = N(b78(N((((float)(i_600) * TAU_463) / (float)(60))), (float)(171))); auto a_697 = N(1.4f); auto a_698 = HALF_461; b82(a_694, a_695, a_696, a_697, a_698); }); } else { if (tru((i_600 % 15))) { (void)b83(g_597, N((((float)(i_600) * TAU_463) / (float)(60))), N((float)(147)), N((float)(160)), N((float)(6)), LIGHT_460); } else { (void)({ auto a_700 = g_597; auto a_701 = ({ auto t_699 = ((float)(i_600) / (float)(5)); tru(t_699) ? t_699 : (float)(12); }); auto a_702 = B(false); auto a_703 = b77(N((((float)(i_600) * TAU_463) / (float)(60))), (float)(149)); auto a_704 = N(b78(N((((float)(i_600) * TAU_463) / (float)(60))), (float)(149))); auto a_705 = (float)(27); auto a_706 = N(5.4f); auto a_707 = N((float)(5)); auto a_708 = LIGHT_460; b81(a_700, a_701, a_702, a_703, a_704, a_705, a_706, a_707, a_708); }); } } } }
(void)b87(g_597, get(E[1], W[288], &C[397]), num(s_598), N((float)(43)));
(void)b83(g_597, get(T_599, W[290], &C[398]), N((float)(43)), N((float)(121)), N((float)(17)), DARK_459);
(void)b83(g_597, get(T_599, W[290], &C[399]), N((float)(43)), N((float)(121)), N((float)(9)), LIGHT_460);
(void)b83(g_597, get(T_599, W[291], &C[400]), N((float)(43)), N((float)(82)), N((float)(27)), DARK_459);
(void)b83(g_597, get(T_599, W[291], &C[401]), N((float)(43)), N((float)(82)), N((float)(19)), LIGHT_460);
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[241], M_none, 5, Vs({ g_597, N((float)(40)), N((float)(15)), N(b77(get(T_599, W[290], &C[402]), (float)(1))), N(b78(get(T_599, W[290], &C[403]), (float)(1))) })); } else { (void)b82(g_597, N((float)(0)), N((float)(0)), N((float)(9)), LIGHT_460); }
return UNDEF;
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:69 */
static V b100(V *E) {
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(72)), N((float)(3)), LIGHT_460);
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(138)), N((float)(3)), LIGHT_460);
return UNDEF;
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100(E)); }
/* rolling, clock-faces.js:68 */
static V b99(V *E, V g_601, V s_602) {
V T_603 = js_call(E[0].o->v[0], 0, nullptr); (void)T_603;
(void)b85(g_601, 0.2f, js_fn(w100, Vs({ g_601 }), 1));
{ int i_608 = 0; (void)i_608; for (; ((i_608 < 12)); i_608++) { (void)({ auto a_709 = g_601; auto a_710 = N(b77(N((((float)(i_608) * TAU_463) / (float)(12))), (float)(138))); auto a_711 = N(b78(N((((float)(i_608) * TAU_463) / (float)(12))), (float)(138))); auto a_712 = N((tru((i_608 % 3)) ? (float)(3) : 5.5f)); auto a_713 = HALF_461; b82(a_709, a_710, a_711, a_712, a_713); }); } }
(void)b87(g_601, get(E[1], W[288], &C[404]), num(s_602), N((float)(43)));
float X_604 = b77(get(T_603, W[291], &C[405]), (float)(72)); (void)X_604;
float Y_605 = b78(get(T_603, W[291], &C[406]), (float)(72)); (void)Y_605;
float x_606 = b77(get(T_603, W[290], &C[407]), (float)(138)); (void)x_606;
float y_607 = b78(get(T_603, W[290], &C[408]), (float)(138)); (void)y_607;
(void)b82(g_601, N(X_604), N(Y_605), N((float)(40)), DARK_459);
(void)b82(g_601, N(X_604), N(Y_605), N((float)(36)), LIGHT_460);
(void)b81(g_601, num(js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] }))), B(false), X_604, N(Y_605), (float)(34), N((float)(7)), N((float)(8)), DARK_459);
(void)b82(g_601, N(x_606), N(y_607), N((float)(34)), DARK_459);
(void)b84(g_601, N(x_606), N(y_607), N(28.3f), N(3.5f), LIGHT_460);
(void)b81(g_601, num(E[4].o->v[0]), B(true), x_606, N(y_607), (float)(25), N((float)(5)), N((float)(6)), LIGHT_460);
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[241], M_none, 5, Vs({ g_601, N((float)(32)), N(11.5f), N(b77(get(T_603, W[290], &C[409]), (float)(1))), N(b78(get(T_603, W[290], &C[410]), (float)(1))) })); }
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:76 */
static V b102(V *E, V v_615, V i_616) {
if ((tru(E[0]) && !tru(i_616))) { return UNDEF; }
(void)b79(E[1], ((tru(E[2])) ? idx(E[3].o->v[0], i_616) : v_615), N((float)(((tru(E[0]) && (eq(i_616, N((float)(1))))) ? 0 : (tru(fmodf(num(i_616), (float)(2))) ? 46 : (-46))))), N((float)((((num(i_616) < (float)(2))) ? (-90) : 90))), (float)(88), (float)((((num(i_616) < (float)(2))) ? 19 : 10)), LIGHT_460, N((float)(0)), N(((eq(idx(E[3].o->v[0], i_616), v_615)) ? (float)(1) : num(E[4]))), B(false));
return UNDEF;
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, clock-faces.js:74 */
static V b101(V *E, V g_609, V s_610) {
V now_611 = js_call(E[0].o->v[0], 0, nullptr); (void)now_611;
bool half_612 = (num(E[1].o->v[0]) < 0.5f); (void)half_612;
(void)b87(g_609, get(E[2], W[288], &C[411]), num(s_610), N((float)(148)));
float wide_613 = (((num(E[1].o->v[0]) < (float)(1))) ? fabsf(cosf((b76(E[1].o->v[0]) * 3.14159265f))) : (float)(1)); (void)wide_613;
V one_614 = ({ auto t_714 = ({ auto t_715 = get(E[2], W[180], &C[412]); tru(t_715) ? B(eq(idx(now_611, 0), N((float)(0)))) : t_715; }); tru(t_714) ? B((!(half_612) || (eq(idx(E[3].o->v[0], 0), N((float)(0)))))) : t_714; }); (void)one_614;
(void)js_mcall(now_611, W[206], M_forEach, 1, Vs({ js_fn(w102, Vs({ one_614, g_609, val(half_612), O(E[3].o), val(wide_613) }), 5) }));
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[241], M_none, 5, Vs({ g_609, N((float)(40)), N(23.5f), N(0.3f), N((-0.2f)) })); } else { (void)b82(g_609, N((float)((-16))), N((float)(0)), N((float)(8)), LIGHT_460);
(void)b82(g_609, N((float)(16)), N((float)(0)), N((float)(8)), LIGHT_460); }
return UNDEF;
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* column, clock-faces.js:79 */
static V b103(V *E, float i_617, V target_618) {
V t_716 = E[0].o->v[0]; V T_619 = get(t_716, W[292], &C[413]); (void)T_619; V fly_620 = get(t_716, W[293], &C[414]); (void)fly_620;
V q_621 = idx(E[1].o->v[0], i_617); (void)q_621;
V n_622 = val(floorf(((num(E[2].o->v[0]) / num(T_619)) - num(idx(get(E[0].o->v[0], W[92], &C[415]), i_617))))); (void)n_622;
float u_623 = (((num(E[2].o->v[0]) / num(T_619)) - num(idx(get(E[0].o->v[0], W[92], &C[416]), i_617))) - num(n_622)); (void)u_623;
V y_624 = idx(get(E[0].o->v[0], W[294], &C[417]), i_617); (void)y_624;
float r_625 = (float)(0); (void)r_625;
float sx_626 = (float)(1); (void)sx_626;
if (((eq(n_622, js_add(E[3].o->v[0], (float)(1)))) && (((u_623 + (float)(1)) < num(js_add((float)(1), fly_620)))))) { n_622 = E[3].o->v[0];
u_623 += (float)(1); }
bool up_627 = eq(n_622, E[3].o->v[0]); (void)up_627;
float k_628 = (u_623 / num(((up_627) ? js_add((float)(1), fly_620) : fly_620))); (void)k_628;
bool air_629 = (((k_628 < (float)(1))) && ((num(n_622) >= (float)(0)))); (void)air_629;
if (((num(n_622) > num(get(q_621, W[295], &C[418]))))) { set(q_621, W[295], n_622, &C[419]);
set(q_621, W[297], get(q_621, W[296], &C[420]), &C[421]);
if (!((num(n_622) < num(E[3].o->v[0])))) { set(q_621, W[296], target_618, &C[422]); } }
V v_630 = get(q_621, W[296], &C[423]); (void)v_630;
if ((air_629)) { float p_631 = ((up_627) ? (((k_628 < 0.21f)) ? (k_628 / 0.42f) : (((k_628 > 0.79f)) ? (0.5f + ((k_628 - 0.79f) / 0.42f)) : 0.5f)) : k_628); (void)p_631;
float over_632 = ((up_627) ? b74(N(((((num(E[2].o->v[0]) / num(T_619)) - num(E[3].o->v[0])) - 1.12f) / 0.24f))) : b74(N(((k_628 - 0.36f) / 0.28f)))); (void)over_632;
y_624 = val((num(y_624) - (((num(get(E[0].o->v[0], W[263], &C[424])) * (float)(4)) * p_631) * ((float)(1) - p_631))));
r_625 = ((((float)((tru(fmodf(i_617, (float)(2))) ? 1 : (-1))) * 0.16f) * sinf((k_628 * TAU_463))) * ((up_627) ? 0.5f : (float)(1)));
if (((up_627) && ((p_631 == 0.5f)))) { y_624 = js_add(y_624, ((float)(3) * sinf(((num(E[2].o->v[0]) * (float)(9)) + i_617)))); }
if ((!eq(get(q_621, W[296], &C[425]), get(q_621, W[297], &C[426])))) { sx_626 = fabsf(cosf((over_632 * 3.14159265f)));
if (((over_632 < 0.5f))) { v_630 = get(q_621, W[297], &C[427]); } } } else { if (((num(n_622) >= (float)(0)))) { y_624 = js_add(y_624, ((float)(9) * sinf(((3.14159265f * (u_623 - num(fly_620))) / ((float)(1) - num(fly_620)))))); } }
return js_objlit(KT[49], Vs({ idx(get(E[0].o->v[0], W[298], &C[428]), i_617), y_624, N(r_625), N(sx_626), v_630, B(air_629), N(((air_629) ? ((float)(1) - (fabsf((num(y_624) - (num(idx(get(E[0].o->v[0], W[294], &C[429]), i_617)) - num(get(E[0].o->v[0], W[263], &C[430]))))) / num(get(E[0].o->v[0], W[263], &C[431])))) : (float)(0))) }), 7);
return UNDEF;
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:89 */
static V b105(V *E, V v_646, V i_647) {
return js_call(E[0].o->v[0], 2, Vs({ i_647, v_646 }));
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* Y, clock-faces.js:91 */
static V b107(V *E, V i_660) {
return (tru(get(idx(E[0], i_660), W[300], &C[439])) ? idx(get(E[1].o->v[0], W[294], &C[440]), i_660) : get(idx(E[0], i_660), W[81], &C[441]));
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107(E, (n > 0 ? A[0] : UNDEF))); }
/* way, clock-faces.js:91 */
static V b108(V *E, V i_661, V j_662, V k_663) {
return js_arr(Vs({ N(b75(num(get(idx(E[0], i_661), W[278], &C[442])), num(get(idx(E[0], j_662), W[278], &C[443])), b76(k_663))), N((({ auto a_725 = num(js_call(E[1], 1, Vs({ i_661 }))); auto a_726 = num(js_call(E[1], 1, Vs({ j_662 }))); auto a_727 = b76(k_663); b75(a_725, a_726, a_727); }) + ((float)(10) * sinf((3.14159265f * num(k_663)))))) }), 2);
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, clock-faces.js:90 */
static V b106(V *E, V e_650) {
int a_651 = (((num(e_650) < (float)(0))) ? 0 : 3); (void)a_651;
int b_652 = (((num(e_650) < (float)(0))) ? 1 : 2); (void)b_652;
float n_653 = floorf(((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[92], &C[437]), a_651)))); (void)n_653;
float u_654 = (((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[92], &C[438]), a_651))) - n_653); (void)u_654;
V Y_655 = js_fn(w107, Vs({ E[3], O(E[2].o) }), 2); (void)Y_655;
V way_656 = js_fn(w108, Vs({ E[3], Y_655 }), 2); (void)way_656;
V p_657 = (((u_654 < (0.5f - num(E[4])))) ? js_call(way_656, 3, Vs({ N((float)(a_651)), N((float)(b_652)), N((u_654 / (0.5f - num(E[4])))) })) : (((u_654 < 0.5f)) ? js_arr(Vs({ get(idx(E[3], b_652), W[278], &C[444]), js_call(Y_655, 1, Vs({ N((float)(b_652)) })) }), 2) : (((u_654 < num(E[5]))) ? js_call(way_656, 3, Vs({ N((float)(b_652)), N((float)(a_651)), N(((u_654 - 0.5f) / (num(E[5]) - 0.5f))) })) : js_arr(Vs({ get(idx(E[3], a_651), W[278], &C[445]), js_call(Y_655, 1, Vs({ N((float)(a_651)) })) }), 2)))); (void)p_657;
float free_658 = ((num(E[0].o->v[0]) / num(E[1])) - num(js_add(js_add(E[6].o->v[0], idx(get(E[2].o->v[0], W[92], &C[446]), a_651)), 0.5f))); (void)free_658;
float k_659 = (((num(E[6].o->v[0]) >= (float)(0))) ? b76(N(mn(b74(N((free_658 / 0.22f))), b74(N(((num(js_add(E[5], 0.5f)) - free_658) / 0.2f)))))) : (float)(0)); (void)k_659;
if (((num(e_650) < (float)(0)))) { bset(E[7].o, val(k_659)); }
return js_objlit(KT[50], Vs({ N(b75(num(idx(p_657, 0)), (num(e_650) * (float)(132)), k_659)), N(b75(num(js_add(idx(p_657, 1), (float)(51))), (float)(62), k_659)), N(((k_659 * num(e_650)) * (0.3f + (0.16f * sinf((num(E[0].o->v[0]) * (float)(14))))))), e_650, N((float)(27)), N((float)(0)), N((float)(0)) }), 7);
return UNDEF;
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106(E, (n > 0 ? A[0] : UNDEF))); }
/* juggles, clock-faces.js:88 */
static V b104(V *E, V g_633, V s_634) {
V t_719 = E[0].o->v[0]; V T_635 = get(t_719, W[292], &C[432]); (void)T_635; V fly_636 = get(t_719, W[293], &C[433]); (void)fly_636;
V now_637 = js_call(E[1].o->v[0], 0, nullptr); (void)now_637;
V D_638 = js_mcall(now_637, W[248], M_map, 1, Vs({ js_fn(w105, Vs({ O(E[2].o) }), 1) })); (void)D_638;
float hold_639 = ((float)(1) - num(fly_636)); (void)hold_639;
(void)b87(g_633, get(E[3], W[288], &C[434]), num(s_634), N((float)(148)));
float lx_640 = (float)(0); (void)lx_640;
float ly_641 = (float)(0); (void)ly_641;
float sum_642 = (float)(0); (void)sum_642;
Obj *wide_643 = box(val(0));
{ V l_722 = D_638; if (l_722.t != T_OBJ || l_722.o->kind != K_ARR) js_bad("for of"); else for (int i_723 = 0; i_723 < l_722.o->n; i_723++) { V d_648 = l_722.o->v[i_723]; (void)d_648; { float w_649 = powr(mx(0.05f, num(get(d_648, W[269], &C[435]))), (float)(3)); (void)w_649;
lx_640 += (num(get(d_648, W[278], &C[436])) * w_649);
ly_641 += w_649;
sum_642 += w_649; } } }
V H_644 = js_mcall(js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w106, Vs({ O(E[4].o), T_635, O(E[0].o), D_638, val(hold_639), fly_636, O(E[5].o), O(wide_643) }), 8) })); (void)H_644;
float tap_645 = fmodf(((num(E[4].o->v[0]) / num(T_635)) * (float)(4)), (float)(1)); (void)tap_645;
(void)js_mcall(E[6].o->v[0], W[289], M_none, 5, Vs({ g_633, N((float)(0)), N((float)(92)), N(0.47f), js_objlit(KT[51], Vs({ N((mx((float)((-1)), mn((float)(1), ((lx_640 / sum_642) / (float)(85)))) * 0.75f)), N(((-0.85f) + (0.1f * num(wide_643->v[0])))), N(((0.045f * sinf((((num(E[4].o->v[0]) / num(T_635)) * TAU_463) * (float)(2)))) * ((float)(1) - num(wide_643->v[0])))), N((((float)(5) * expf(((-tap_645) * (float)(5)))) * ((float)(1) - num(wide_643->v[0])))), N(b75(0.35f, 0.95f, num(wide_643->v[0]))), N(b75(0.35f, 0.95f, num(wide_643->v[0]))), N(b75(0.85f, 0.75f, num(wide_643->v[0]))), N(b75(0.75f, 0.6f, num(wide_643->v[0]))), N((0.5f * num(wide_643->v[0]))) }), 9) }));
{ int i_664 = 0; (void)i_664; for (; ((i_664 < 2)); i_664++) { (void)b82(g_633, N((float)(0)), N(((float)(((-92) + (i_664 * 30))) - ((float)(5) * fabsf(sinf((((num(E[4].o->v[0]) / num(T_635)) + ((float)(i_664) * 0.25f)) * TAU_463)))))), N(6.5f), LIGHT_460); } }
{ V l_728 = H_644; if (l_728.t != T_OBJ || l_728.o->kind != K_ARR) js_bad("for of"); else for (int i_729 = 0; i_729 < l_728.o->n; i_729++) { V q_665 = l_728.o->v[i_729]; (void)q_665; { (void)js_call(E[7].o->v[0], 4, Vs({ g_633, q_665, LIGHT_460, DARK_459 })); } } }
{ V l_731 = D_638; if (l_731.t != T_OBJ || l_731.o->kind != K_ARR) js_bad("for of"); else for (int i_732 = 0; i_732 < l_731.o->n; i_732++) { V d_666 = l_731.o->v[i_732]; (void)d_666; { (void)b79(g_633, get(d_666, W[296], &C[447]), get(d_666, W[278], &C[448]), get(d_666, W[81], &C[449]), (float)(66), (float)(13), LIGHT_460, get(d_666, W[94], &C[450]), get(d_666, W[299], &C[451]), B(true)); } } }
return UNDEF;
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hand, clock-faces.js:47 */
static V b90(V g_570, V H_571, V ink_572, V back_573) {
return js_mcall(get(js_global("window"), W[282], &C[453]), W[255], M_none, 4, Vs({ g_570, H_571, ink_572, back_573 }));
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* shown, clock-faces.js:48 */
static float b91(V *E, float q_574) {
return (tru(get(E[0], W[180], &C[454])) ? ({ auto t_736 = fmodf(q_574, (float)(12)); tru(t_736) ? t_736 : (float)(12); }) : q_574);
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91(E, (n > 0 ? num(A[0]) : NAN))); }
/* four, clock-faces.js:48 */
static V b92(V *E) {
V H_575 = js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })); (void)H_575;
return js_arr(Vs({ N(floorf((num(H_575) / (float)(10)))), N(fmodf(num(H_575), (float)(10))), N(floorf((num(E[2].o->v[0]) / (float)(10)))), N(fmodf(num(E[2].o->v[0]), (float)(10))) }), 4);
return UNDEF;
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92(E)); }
/* a function, clock-faces.js:48 */
static V b93(V v_576) {
return js_objlit(KT[53], Vs({ N((float)((-1))), v_576, v_576 }), 3);
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93((n > 0 ? A[0] : UNDEF))); }
/* dial, clock-faces.js:49 */
static V b94(V *E) {
float M_577 = ((num(E[0].o->v[0]) - (float)(1)) + b76(E[1].o->v[0])); (void)M_577;
return js_objlit(KT[54], Vs({ N(((M_577 / (float)(60)) * TAU_463)), N((((fmodf(num(E[2].o->v[0]), (float)(12)) + (M_577 / (float)(60))) / (float)(12)) * TAU_463)) }), 2);
return UNDEF;
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94(E)); }
/* a function, clock-faces.js:99 */
static V b109(V *E, V dt_667) {
bset(E[0].o, js_add(E[0].o->v[0], dt_667));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_667) * (float)(2)))))));
V s_668 = js_mcall(E[2], W[305], M_none, 0, nullptr); (void)s_668;
if ((!eq(s_668, E[3].o->v[0]))) { bset(E[3].o, s_668);
bset(E[4].o, val(0)); } else { bset(E[4].o, val(mn(0.999f, num(js_add(E[4].o->v[0], dt_667))))); }
V H_669 = js_mcall(E[2], W[303], M_none, 0, nullptr); (void)H_669;
V M_670 = js_mcall(E[2], W[304], M_none, 0, nullptr); (void)M_670;
if (((!eq(H_669, E[5].o->v[0])) || (!eq(M_670, E[6].o->v[0])))) { bset(E[7].o, js_call(E[8].o->v[0], 0, nullptr));
bset(E[5].o, H_669);
bset(E[6].o, M_670);
bset(E[1].o, val(0));
if ((!tru(M_670) && (eq(get(E[2], W[197], &C[455]), N((float)(4)))))) { bset(E[9].o, val((floorf((num(E[0].o->v[0]) / num(get(E[10].o->v[0], W[292], &C[456])))) + (float)(1)))); } }
return UNDEF;
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:103 */
static V b110(V *E, V g_671) {
V s_672 = js_add(E[0].o->v[0], E[1].o->v[0]); (void)s_672;
V f_673 = get(E[2], W[197], &C[457]); (void)f_673;
if ((eq(f_673, N((float)(0))))) { (void)js_call(E[3].o->v[0], 2, Vs({ g_671, s_672 })); } else { if ((eq(f_673, N((float)(1))))) { (void)js_call(E[4].o->v[0], 2, Vs({ g_671, s_672 })); } else { if ((eq(f_673, N((float)(2))))) { (void)js_call(E[5].o->v[0], 2, Vs({ g_671, s_672 })); } else { if (((eq(f_673, N((float)(3)))) || !tru(E[6].o->v[0]))) { (void)js_call(E[7].o->v[0], 2, Vs({ g_671, s_672 })); } else { (void)js_call(E[8].o->v[0], 2, Vs({ g_671, s_672 })); } } } }
return UNDEF;
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:46 */
static V b89(V opt_547) {
Obj *who_548 = box(UNDEF); Obj *hand_549 = box(UNDEF); Obj *h_550 = box(UNDEF); Obj *m_551 = box(UNDEF); Obj *turn_554 = box(UNDEF); Obj *old_555 = box(UNDEF); Obj *t_556 = box(UNDEF); Obj *hour_557 = box(UNDEF); Obj *J_558 = box(UNDEF); Obj *shown_559 = box(UNDEF); Obj *four_560 = box(UNDEF); Obj *col_561 = box(UNDEF); Obj *dial_562 = box(UNDEF); Obj *arm_563 = box(UNDEF); Obj *hands_564 = box(UNDEF); Obj *bars_565 = box(UNDEF); Obj *rolling_566 = box(UNDEF); Obj *big_567 = box(UNDEF); Obj *column_568 = box(UNDEF); Obj *juggles_569 = box(UNDEF); bset(arm_563, js_fn(w95, Vs({ O(hand_549) }), 1)); bset(hands_564, js_fn(w97, Vs({ O(dial_562), opt_547, O(who_548), O(arm_563) }), 4)); bset(bars_565, js_fn(w98, Vs({ O(dial_562), opt_547, O(who_548) }), 3)); bset(rolling_566, js_fn(w99, Vs({ O(dial_562), opt_547, O(shown_559), O(h_550), O(m_551), O(who_548) }), 6)); bset(big_567, js_fn(w101, Vs({ O(four_560), O(turn_554), opt_547, O(old_555), O(who_548) }), 5)); bset(column_568, js_fn(w103, Vs({ O(J_558), O(col_561), O(t_556), O(hour_557) }), 4)); bset(juggles_569, js_fn(w104, Vs({ O(J_558), O(four_560), O(column_568), opt_547, O(t_556), O(hour_557), O(who_548), O(hand_549) }), 8)); V t_734 = opt_547; bset(who_548, get(t_734, W[40], &C[452]));
bset(hand_549, js_fn(w90, nullptr, 0));
bset(h_550, js_mcall(opt_547, W[303], M_none, 0, nullptr));
bset(m_551, js_mcall(opt_547, W[304], M_none, 0, nullptr));
Obj *whole_552 = box(js_mcall(opt_547, W[305], M_none, 0, nullptr));
Obj *frac_553 = box(val(0));
bset(turn_554, val(1));
bset(old_555, js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 4));
bset(t_556, val(0));
bset(hour_557, val((-9)));
bset(J_558, js_objlit(KT[52], Vs({ N(1.25f), N(0.74f), js_arr(Vs({ N((float)((-113))), N((float)((-41))), N((float)(41)), N((float)(113)) }), 4), js_arr(Vs({ N((float)(0)), N((float)((-45))), N((float)((-45))), N((float)(0)) }), 4), N((float)(74)), js_arr(Vs({ N((float)(0)), N(0.5f), N(0.75f), N(0.25f) }), 4) }), 6));
bset(shown_559, js_fn(w91, Vs({ opt_547 }), 1));
bset(four_560, js_fn(w92, Vs({ O(shown_559), O(h_550), O(m_551) }), 3));
bset(col_561, js_mcall(js_call(four_560->v[0], 0, nullptr), W[248], M_map, 1, Vs({ js_fn(w93, nullptr, 0) })));
bset(dial_562, js_fn(w94, Vs({ O(m_551), O(turn_554), O(h_550) }), 3));







return js_objlit(KT[55], Vs({ js_fn(w109, Vs({ O(t_556), O(turn_554), opt_547, O(whole_552), O(frac_553), O(h_550), O(m_551), O(old_555), O(four_560), O(hour_557), O(J_558) }), 11), js_fn(w110, Vs({ O(whole_552), O(frac_553), opt_547, O(hands_564), O(bars_565), O(rolling_566), O(who_548), O(big_567), O(juggles_569) }), 9) }), 2);
return UNDEF;
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part51(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(4)), N((float)(16)) }), 2), js_arr(Vs({ N((float)(9)), N((float)(5)), N((float)(18)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(38)), N((float)(45)), N((float)(47)), N((float)(26)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(47)), N((float)(59)), N((float)(57)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(89)), N((float)(46)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(81)) }), 6) }), 7); }
static __attribute__((noinline)) V part52(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(54)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(11)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(7)), N((float)(45)) }), 2), js_arr(Vs({ N((float)(14)), N((float)(38)), N((float)(22)), N((float)(35)), N((float)(31)), N((float)(35)) }), 6), js_arr(Vs({ N((float)(48)), N((float)(35)), N((float)(60)), N((float)(48)), N((float)(60)), N((float)(67)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(87)), N((float)(47)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(82)) }), 6) }), 7); }
static __attribute__((noinline)) V part53(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(46)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(17)), N((float)(1)), N((float)(41)), N((float)(1)), N((float)(68)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(87)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(87)), N((float)(59)), N((float)(69)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(51)), N((float)(47)), N((float)(39)), N((float)(31)), N((float)(39)) }), 6), js_arr(Vs({ N((float)(18)), N((float)(39)), N((float)(6)), N((float)(47)), N((float)(2)), N((float)(61)) }), 6) }), 6); }
static __attribute__((noinline)) V part54(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(47)) }), 2), js_arr(Vs({ N((float)(15)), N((float)(47)), N((float)(5)), N((float)(37)), N((float)(5)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(5)), N((float)(10)), N((float)(15)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(37)), N((float)(45)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(47)), N((float)(1)), N((float)(57)), N((float)(1)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(89)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(89)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(57)), N((float)(47)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(nullptr, 0) }), 10); }
static __attribute__((noinline)) V part55(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(14)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(38)), N((float)(83)), N((float)(59)), N((float)(59)), N((float)(59)), N((float)(32)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(13)), N((float)(47)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(0)), N((float)(1)), N((float)(13)), N((float)(1)), N((float)(31)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(49)), N((float)(13)), N((float)(61)), N((float)(29)), N((float)(61)) }), 6), js_arr(Vs({ N((float)(42)), N((float)(61)), N((float)(54)), N((float)(53)), N((float)(58)), N((float)(39)) }), 6) }), 6); }
static __attribute__((noinline)) V part56(void) { return js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(52)), N((float)(0)), N((float)(60)), N((float)(22)), N((float)(60)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(78)), N((float)(52)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(8)), N((float)(100)), N((float)(0)), N((float)(78)), N((float)(0)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(0)), N((float)(22)), N((float)(8)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(nullptr, 0) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(13)), N((float)(19)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(100)) }), 2) }), 3), js_arr(Vs({ js_arr(Vs({ N((float)(3)), N((float)(26)) }), 2), js_arr(Vs({ N((float)(5)), N((float)(9)), N((float)(16)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(46)), N((float)(0)), N((float)(57)), N((float)(11)), N((float)(57)), N((float)(27)) }), 6), js_arr(Vs({ N((float)(57)), N((float)(41)), N((float)(48)), N((float)(52)), N((float)(34)), N((float)(66)) }), 6), js_arr(Vs({ N((float)(2)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(60)), N((float)(100)) }), 2) }), 6), part51(), js_arr(Vs({ js_arr(Vs({ N((float)(44)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(44)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(70)) }), 2), js_arr(Vs({ N((float)(62)), N((float)(70)) }), 2) }), 4), part52(), part53(), js_arr(Vs({ js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(59)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(100)) }), 2) }), 3), part54(), part55() }), 10); }
/* the script clock-faces.js */
static void s111(void) {
digit_470 = js_fn(w79, nullptr, 0); number_471 = js_fn(w81, nullptr, 0); seconds_479 = js_fn(w87, nullptr, 0); 
HOUSE_458 = get(js_global("window"), W[6], &C[384]);
DARK_459 = S(W[286]);
LIGHT_460 = get(HOUSE_458, W[4], &C[385]);
HALF_461 = S(W[287]);
PT_462 = get(get(js_global("window"), W[202], &C[386]), W[200], &C[387]);
TAU_463 = ((float)(2) * 3.14159265f);
cl_464 = js_fn(w74, nullptr, 0);
mix_465 = js_fn(w75, nullptr, 0);
ease_466 = js_fn(w76, nullptr, 0);
px_467 = js_fn(w77, nullptr, 0);
py_468 = js_fn(w78, nullptr, 0);
DIGITS_469 = part56();


disc_472 = js_fn(w82, nullptr, 0);
bar_473 = js_fn(w83, nullptr, 0);
ring_474 = js_fn(w84, nullptr, 0);
part_475 = js_fn(w85, nullptr, 0);
EDGE_476 = 172.5f;
BALL_477 = 5.5f;
ball_478 = js_fn(w86, nullptr, 0);

set(js_global("window"), W[307], js_fn(w89, nullptr, 0), &C[458]);

}
/* copy, avatar-parts.js:52 */
static V b125(V a_779) {
return js_copy(a_779);
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:42 */
static bool b115(V *E, V p_765) {
return (eq(get(p_765, W[312], &C[463]), E[0]));
}
static V w115(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b115(E, (n > 0 ? A[0] : UNDEF))); }
/* part, avatar-parts.js:42 */
static V b114(V id_764) {
return js_mcall(PARTS_742, W[311], M_find, 1, Vs({ js_fn(w115, Vs({ id_764 }), 1) }));
}
static V w114(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b114((n > 0 ? A[0] : UNDEF))); }
/* of, avatar-parts.js:42 */
static V b116(V id_766, V name_767) {
return js_mcall(get(b114(id_766), W[313], &C[464]), W[314], M_indexOf, 1, Vs({ name_767 }));
}
static V w116(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b116((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:43 */
static bool b118(V a_769) {
return (((!eq(a_769, STYLE_739)) && (!eq(a_769, COLOR_740))) && (!eq(a_769, TRIM_741)));
}
static V w118(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b118((n > 0 ? A[0] : UNDEF))); }
/* sliders, avatar-parts.js:43 */
static V b117(V p_768) {
return js_mcall(get(p_768, W[45], &C[467]), W[253], M_filter, 1, Vs({ js_fn(w118, nullptr, 0) }));
}
static V w117(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b117((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:46 */
static V b122(V a_778) {
return js_arr(Vs({ a_778, N(0.5f) }), 2);
}
static V w122(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b122((n > 0 ? A[0] : UNDEF))); }
/* set, avatar-parts.js:46 */
static V b121(V id_774, V style_775, V c_776, V more_777) {
return ({ V t_843 = js_objlit(nullptr, nullptr, 0); js_put(t_843, W[308], N(mx((float)(0), num(b116(id_774, style_775))))); js_assign(t_843, (tru(get(b114(id_774), W[315], &C[465])) ? js_objlit(KT[56], Vs({ N(mx((float)(0), num(c_776))) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_843, (tru(js_mcall(get(b114(id_774), W[45], &C[466]), W[247], M_includes, 1, Vs({ TRIM_741 }))) ? js_objlit(KT[57], Vs({ N((float)(0)) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_843, js_fromEntries(js_mcall(b117(b114(id_774)), W[248], M_map, 1, Vs({ js_fn(w122, nullptr, 0) })))); js_assign(t_843, more_777); t_843; });
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* col, avatar-parts.js:46 */
static V b120(V pal_772, V hex_773) {
return js_mcall(idx(COLORS_737, pal_772), W[314], M_indexOf, 1, Vs({ hex_773 }));
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* MAN, avatar-parts.js:47 */
static V b123() {
return js_objlit(KT[58], Vs({ b121(S(W[310]), S(W[316]), N((float)(2)), UNDEF), b121(S(W[197]), S(W[317]), UNDEF, UNDEF), b121(S(W[161]), S(W[318]), N((float)(0)), UNDEF), b121(S(W[224]), S(W[319]), N((float)(0)), UNDEF), b121(S(W[320]), S(W[321]), N((float)(0)), UNDEF), b121(S(W[80]), S(W[322]), UNDEF, UNDEF), b121(S(W[79]), S(W[323]), N((float)(0)), UNDEF), b121(S(W[324]), S(W[325]), N((float)(0)), UNDEF), b121(S(W[162]), S(W[317]), UNDEF, UNDEF), b121(S(W[326]), S(W[325]), N((float)(0)), UNDEF), b121(S(W[327]), S(W[328]), b120(S(W[329]), S(W[330])), UNDEF), b121(S(W[160]), S(W[325]), b120(S(W[329]), S(W[330])), UNDEF), b121(S(W[331]), S(W[332]), b120(S(W[329]), S(W[333])), UNDEF), b121(S(W[186]), S(W[334]), N((float)(0)), UNDEF), b121(S(W[335]), S(W[336]), b120(S(W[329]), S(W[337])), UNDEF), b121(S(W[338]), S(W[339]), b120(S(W[329]), S(W[330])), UNDEF), b121(S(W[340]), S(W[325]), b120(S(W[329]), S(W[341])), UNDEF), b121(S(W[342]), S(W[325]), b120(S(W[329]), S(W[330])), UNDEF), b121(S(W[343]), S(W[344]), N((float)(0)), UNDEF) }), 19);
}
static V w123(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b123()); }
/* WOMAN, avatar-parts.js:51 */
static V b124() {
return ({ V t_842 = js_objlit(nullptr, nullptr, 0); js_assign(t_842, b123()); js_put(t_842, W[310], b121(S(W[310]), S(W[345]), N((float)(2)), UNDEF)); js_put(t_842, W[197], b121(S(W[197]), S(W[346]), UNDEF, UNDEF)); js_put(t_842, W[161], b121(S(W[161]), S(W[347]), N((float)(0)), UNDEF)); js_put(t_842, W[224], b121(S(W[224]), S(W[348]), N((float)(0)), UNDEF)); js_put(t_842, W[320], b121(S(W[320]), S(W[349]), N((float)(0)), UNDEF)); js_put(t_842, W[79], b121(S(W[79]), S(W[323]), N((float)(1)), UNDEF)); t_842; });
}
static V w124(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b124()); }
/* change, avatar-parts.js:53 */
static V b126(V av_780, V id_781, V attr_782, V v_783) {
V a_784 = b125(av_780); (void)a_784;
if ((eq(attr_782, STYLE_739))) { attr_782 = S(W[308]); }
if ((eq(attr_782, COLOR_740))) { attr_782 = S(W[309]); }
if ((eq(attr_782, TRIM_741))) { attr_782 = S(W[203]); }
if ((((eq(id_781, S(W[310]))) && (eq(attr_782, S(W[308])))) && (!eq(v_783, get(get(a_784, W[310], &C[459]), W[308], &C[460]))))) { V was_785 = (tru(get(get(a_784, W[310], &C[461]), W[308], &C[462])) ? b124() : b123()); (void)was_785;
V now_786 = (tru(v_783) ? b124() : b123()); (void)now_786;
{ V l_844 = PARTS_742; if (l_844.t != T_OBJ || l_844.o->kind != K_ARR) js_bad("for of"); else for (int i_845 = 0; i_845 < l_844.o->n; i_845++) { V p_787 = l_844.o->v[i_845]; (void)p_787; { if (((!eq(get(p_787, W[312], &C[468]), S(W[310]))) && (eq(js_json(idx(a_784, get(p_787, W[312], &C[469]))), js_json(idx(was_785, get(p_787, W[312], &C[470]))))))) { setidx(a_784, get(p_787, W[312], &C[472]), idx(now_786, get(p_787, W[312], &C[471]))); } } } } }
if (((eq(id_781, S(W[161]))) && (eq(attr_782, S(W[309]))))) { { V l_847 = js_arr(Vs({ S(W[320]), S(W[324]) }), 2); if (l_847.t != T_OBJ || l_847.o->kind != K_ARR) js_bad("for of"); else for (int i_848 = 0; i_848 < l_847.o->n; i_848++) { V k_788 = l_847.o->v[i_848]; (void)k_788; { if ((eq(get(idx(a_784, k_788), W[309], &C[473]), get(get(a_784, W[161], &C[474]), W[309], &C[475])))) { set(idx(a_784, k_788), W[309], v_783, &C[476]); } } } } }
setidx(idx(a_784, id_781), attr_782, v_783);
return a_784;
return UNDEF;
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-parts.js:61 */
static float b128(V *E) {
bset(E[0].o, val((float)((int32_t)num(js_add(E[0].o->v[0], 1831565813.f)) | (int32_t)(float)(0))));
float q_791 = (float)((int32_t)(float)((int32_t)num(E[0].o->v[0]) ^ (int32_t)(float)((uint32_t)(int32_t)num(E[0].o->v[0]) >> (int32_t)(float)(15))) * (int32_t)(float)((int32_t)(float)(1) | (int32_t)num(E[0].o->v[0]))); (void)q_791;
q_791 = (float)((int32_t)(q_791 + (float)((int32_t)(float)((int32_t)q_791 ^ (int32_t)(float)((uint32_t)(int32_t)q_791 >> (int32_t)(float)(7))) * (int32_t)(float)((int32_t)(float)(61) | (int32_t)q_791))) ^ (int32_t)q_791);
return ((float)((uint32_t)(int32_t)(float)((int32_t)q_791 ^ (int32_t)(float)((uint32_t)(int32_t)q_791 >> (int32_t)(float)(14))) >> (int32_t)(float)(0)) / 4294967296.f);
return 0;
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128(E)); }
/* dice, avatar-parts.js:61 */
static V b127(float seed_789) {
return js_dice(val(seed_789));
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? num(A[0]) : NAN))); }
/* any, avatar-parts.js:63 */
static float b130(V *E, float n_801) {
return floorf((num(js_call(E[0], 0, nullptr)) * n_801));
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130(E, (n > 0 ? num(A[0]) : NAN))); }
/* near, avatar-parts.js:63 */
static float b131(V *E, float w_802) {
return mx((float)(0), mn((float)(1), (0.5f + ((num(js_add(js_call(E[0], 0, nullptr), js_call(E[0], 0, nullptr))) - (float)(1)) * w_802))));
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131(E, (n > 0 && A[0].t != T_UNDEF ? num(A[0]) : 0.3f))); }
/* one, avatar-parts.js:63 */
static V b132(V *E, V l_803) {
return idx(l_803, js_call(E[0], 1, Vs({ N(js_len(l_803)) })));
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132(E, (n > 0 ? A[0] : UNDEF))); }
/* pick, avatar-parts.js:65 */
static V b133(V *E, V id_806, V p_857) {
V names_807 = p_857; (void)names_807; set(idx(E[0], id_806), W[308], b116(id_806, js_call(E[1], 1, Vs({ names_807 }))), &C[489]);
return UNDEF;
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133(E, (n > 0 ? A[0] : UNDEF), js_arr(n > 1 ? A + 1 : nullptr, n > 1 ? n - 1 : 0))); }
/* none, avatar-parts.js:65 */
static V b134(V *E, V id_808, float chance_809) {
if (((num(js_call(E[0], 0, nullptr)) < chance_809))) { set(idx(E[1], id_808), W[308], b116(id_808, S(W[325])), &C[490]); }
return UNDEF;
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* random, avatar-parts.js:62 */
static V b129(V seed_792) {
V d_793 = b127(num(seed_792)); (void)d_793;
V av_794 = js_objlit(nullptr, nullptr, 0); (void)av_794;
V any_795 = js_fn(w130, Vs({ d_793 }), 1); (void)any_795;
V near_796 = js_fn(w131, Vs({ d_793 }), 1); (void)near_796;
V one_797 = js_fn(w132, Vs({ any_795 }), 1); (void)one_797;
bool woman_798 = (num(js_call(d_793, 0, nullptr)) < 0.5f); (void)woman_798;
{ V l_851 = PARTS_742; if (l_851.t != T_OBJ || l_851.o->kind != K_ARR) js_bad("for of"); else for (int i_852 = 0; i_852 < l_851.o->n; i_852++) { V p_804 = l_851.o->v[i_852]; (void)p_804; { if ((eq(get(p_804, W[350], &C[477]), N((float)(2))))) { continue; }
setidx(av_794, get(p_804, W[312], &C[479]), js_objlit(KT[59], Vs({ js_call(any_795, 1, Vs({ N(js_len(get(p_804, W[313], &C[478]))) })) }), 1));
if (tru(get(p_804, W[315], &C[480]))) { set(idx(av_794, get(p_804, W[312], &C[482])), W[309], js_call(any_795, 1, Vs({ N(js_len(idx(COLORS_737, get(p_804, W[315], &C[481])))) })), &C[483]); }
{ V l_854 = b117(p_804); if (l_854.t != T_OBJ || l_854.o->kind != K_ARR) js_bad("for of"); else for (int i_855 = 0; i_855 < l_854.o->n; i_855++) { V a_805 = l_854.o->v[i_855]; (void)a_805; { setidx(idx(av_794, get(p_804, W[312], &C[484])), a_805, js_call(near_796, 1, Vs({ N(0.45f) }))); } } }
if (tru(js_mcall(get(p_804, W[45], &C[485]), W[247], M_includes, 1, Vs({ TRIM_741 })))) { set(idx(av_794, get(p_804, W[312], &C[487])), W[203], (((num(js_call(d_793, 0, nullptr)) < 0.55f)) ? N((float)(0)) : js_add((float)(1), js_call(any_795, 1, Vs({ N(js_len(get(COLORS_737, W[329], &C[486]))) })))), &C[488]); } } } }
V pick_799 = js_fn(w133, Vs({ av_794, one_797 }), 2); (void)pick_799;
V none_800 = js_fn(w134, Vs({ d_793, av_794 }), 2); (void)none_800;
set(get(av_794, W[310], &C[491]), W[308], val(((woman_798) ? 1 : 0)), &C[492]);
set(get(av_794, W[310], &C[493]), W[25], js_call(near_796, 1, Vs({ N(0.5f) })), &C[494]);
set(get(av_794, W[310], &C[495]), W[309], (((num(js_call(d_793, 0, nullptr)) < 0.93f)) ? js_call(any_795, 1, Vs({ N((float)(9)) })) : js_add((float)(9), js_call(any_795, 1, Vs({ N((float)(6)) })))), &C[496]);
if (((num(js_call(d_793, 0, nullptr)) < 0.8f))) { if ((woman_798)) { (void)js_call(pick_799, 18, Vs({ S(W[161]), S(W[351]), S(W[352]), S(W[353]), S(W[347]), S(W[354]), S(W[355]), S(W[356]), S(W[357]), S(W[358]), S(W[359]), S(W[360]), S(W[361]), S(W[362]), S(W[363]), S(W[364]), S(W[365]), S(W[366]) })); } else { (void)js_call(pick_799, 18, Vs({ S(W[161]), S(W[318]), S(W[367]), S(W[368]), S(W[360]), S(W[369]), S(W[370]), S(W[358]), S(W[359]), S(W[371]), S(W[372]), S(W[361]), S(W[373]), S(W[374]), S(W[375]), S(W[376]), S(W[362]), S(W[366]) })); } }
set(get(av_794, W[161], &C[497]), W[309], (((num(js_call(d_793, 0, nullptr)) < 0.8f)) ? js_call(any_795, 1, Vs({ N((float)(12)) })) : js_add((float)(12), js_call(any_795, 1, Vs({ N((float)(5)) })))), &C[498]);
set(get(av_794, W[320], &C[503]), W[309], ({ auto t_858 = get(get(av_794, W[161], &C[499]), W[309], &C[500]); set(get(av_794, W[324], &C[501]), W[309], t_858, &C[502]); t_858; }), &C[504]);
(void)js_call(none_800, 2, Vs({ S(W[320]), N(0.02f) }));
if (((eq(get(get(av_794, W[320], &C[505]), W[308], &C[506]), b116(S(W[320]), S(W[325])))) && ((num(js_call(d_793, 0, nullptr)) < 0.8f)))) { (void)js_call(pick_799, 3, Vs({ S(W[320]), S(W[321]), S(W[377]) })); }
(void)js_call(none_800, 2, Vs({ S(W[324]), N(((woman_798) ? (float)(1) : 0.55f)) }));
if (!(woman_798)) { (void)js_call(pick_799, 4, Vs({ S(W[162]), S(W[317]), S(W[317]), S(W[378]) })); }
if (((eq(get(get(av_794, W[162], &C[507]), W[308], &C[508]), N((float)(1)))) && ((num(js_call(d_793, 0, nullptr)) < 0.7f)))) { set(get(av_794, W[162], &C[509]), W[308], val(0), &C[510]); }
if (((woman_798) && ((num(js_call(d_793, 0, nullptr)) < 0.6f)))) { (void)js_call(pick_799, 5, Vs({ S(W[224]), S(W[348]), S(W[379]), S(W[380]), S(W[381]) })); }
set(get(av_794, W[79], &C[511]), W[309], ((woman_798) ? js_call(any_795, 1, Vs({ N((float)(6)) })) : (((num(js_call(d_793, 0, nullptr)) < 0.85f)) ? N((float)(0)) : js_call(any_795, 1, Vs({ N((float)(4)) })))), &C[512]);
if (((num(js_call(d_793, 0, nullptr)) < 0.6f))) { (void)js_call(pick_799, 5, Vs({ S(W[79]), S(W[323]), S(W[382]), S(W[383]), S(W[384]) })); }
(void)js_call(none_800, 2, Vs({ S(W[80]), N(0.5f) }));
if ((eq(get(get(av_794, W[80], &C[513]), W[308], &C[514]), b116(S(W[80]), S(W[325]))))) { (void)js_call(pick_799, 4, Vs({ S(W[80]), S(W[322]), S(W[385]), S(W[386]) })); }
(void)js_call(none_800, 2, Vs({ S(W[326]), N(0.7f) }));
(void)js_call(none_800, 2, Vs({ S(W[340]), N(0.68f) }));
(void)js_call(none_800, 2, Vs({ S(W[342]), N(0.78f) }));
(void)js_call(none_800, 2, Vs({ S(W[327]), N(0.5f) }));
(void)js_call(none_800, 2, Vs({ S(W[160]), N(0.55f) }));
(void)js_call(none_800, 2, Vs({ S(W[186]), N(0.55f) }));
if (!(woman_798)) { if ((eq(get(get(av_794, W[331], &C[515]), W[308], &C[516]), b116(S(W[331]), S(W[387]))))) { (void)js_call(pick_799, 3, Vs({ S(W[331]), S(W[332]), S(W[388]) })); }
if ((js_retest("kirt|Tutu", idx(get(b114(S(W[335])), W[313], &C[517]), get(get(av_794, W[335], &C[518]), W[308], &C[519]))))) { (void)js_call(pick_799, 3, Vs({ S(W[335]), S(W[336]), S(W[389]) })); }
if ((eq(get(get(av_794, W[338], &C[520]), W[308], &C[521]), b116(S(W[338]), S(W[390]))))) { (void)js_call(pick_799, 3, Vs({ S(W[338]), S(W[339]), S(W[391]) })); } }
set(av_794, W[343], js_objlit(KT[60], Vs({ (((num(js_call(d_793, 0, nullptr)) < 0.5f)) ? b116(S(W[343]), js_call(one_797, 1, Vs({ js_arr(Vs({ S(W[344]), S(W[392]) }), 2) }))) : js_call(any_795, 1, Vs({ N(js_len(get(b114(S(W[343])), W[313], &C[522]))) }))), (((num(js_call(d_793, 0, nullptr)) < 0.8f)) ? N((float)(0)) : js_add((float)(1), js_call(any_795, 1, Vs({ N(js_len(get(COLORS_737, W[329], &C[523]))) })))), js_call(near_796, 1, Vs({ N(0.45f) })) }), 3), &C[524]);
if ((eq(get(get(av_794, W[335], &C[525]), W[309], &C[526]), get(get(av_794, W[331], &C[527]), W[309], &C[528])))) { set(get(av_794, W[335], &C[532]), W[309], val(fmodf(num(js_add(get(get(av_794, W[331], &C[529]), W[309], &C[530]), (float)(3))), js_len(get(COLORS_737, W[329], &C[531])))), &C[533]); }
return av_794;
return UNDEF;
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b137(V *E, V a_812) {
return js_arr(Vs({ get(E[0], W[312], &C[537]), a_812 }), 2);
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b136(V p_811) {
return ({ V t_860 = js_arr(nullptr, 0); js_push(t_860, js_arr(Vs({ get(p_811, W[312], &C[534]), S(W[308]) }), 2)); js_push_all(t_860, (tru(get(p_811, W[315], &C[535])) ? js_arr(Vs({ js_arr(Vs({ get(p_811, W[312], &C[536]), S(W[309]) }), 2) }), 1) : js_arr(nullptr, 0))); js_push_all(t_860, js_mcall(b117(p_811), W[248], M_map, 1, Vs({ js_fn(w137, Vs({ p_811 }), 1) }))); t_860; });
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136((n > 0 ? A[0] : UNDEF))); }
/* list, avatar-parts.js:81 */
static V b135(V l_810) {
return js_mcall(l_810, W[394], M_flatMap, 1, Vs({ js_fn(w136, nullptr, 0) }));
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:85 */
static bool b147(V p_826) {
return !tru(get(p_826, W[350], &C[538]));
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147((n > 0 ? A[0] : UNDEF))); }
/* isSlider, avatar-parts.js:82 */
static bool b143(V k_818) {
return ((js_len(k_818) > (float)(1)));
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143((n > 0 ? A[0] : UNDEF))); }
/* read, avatar-parts.js:84 */
static V b146(V text_822) {
V t_823 = js_mcall(S(js_tostr(({ auto t_859 = text_822; tru(t_859) ? t_859 : S(W[393]); }))), W[31], M_trim, 0, nullptr); (void)t_823;
float least_824 = ((float)(1) + js_len(b135(js_mcall(PARTS_742, W[253], M_filter, 1, Vs({ js_fn(w147, nullptr, 0) }))))); (void)least_824;
if ((((!eq(idx(t_823, 0), S(W[395]))) || ((js_len(t_823) < least_824))) || ((js_len(t_823) > (js_len(fields_759) + (float)(1)))))) { return NUL_(); }
V av_825 = b123(); (void)av_825;
{ int i_827 = 0; (void)i_827; for (; (((float)(i_827) < (js_len(t_823) - (float)(1)))); i_827++) { V t_861 = idx(fields_759, i_827); V id_828 = idx(t_861, 0); (void)id_828; V k_829 = idx(t_861, 1); (void)k_829;
V n_830 = js_mcall(ABC_757, W[314], M_indexOf, 1, Vs({ idx(t_823, (i_827 + 1)) })); (void)n_830;
V p_831 = b114(id_828); (void)p_831;
if (((((((num(n_830) < (float)(0))) || ((eq(k_829, S(W[308]))) && ((num(n_830) >= js_len(get(p_831, W[313], &C[539])))))) || ((eq(k_829, S(W[309]))) && ((num(n_830) >= js_len(idx(COLORS_737, get(p_831, W[315], &C[540]))))))) || ((eq(k_829, S(W[203]))) && ((num(n_830) > js_len(get(COLORS_737, W[329], &C[541])))))) || ((b143(k_829)) && ((num(n_830) > (float)(50)))))) { return NUL_(); }
setidx(idx(av_825, id_828), k_829, ((b143(k_829)) ? N((num(n_830) / (float)(50))) : n_830)); } }
return av_825;
return UNDEF;
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146((n > 0 ? A[0] : UNDEF))); }
/* palette, avatar-parts.js:43 */
static V b119(V p_770, V attr_771) {
return ((eq(attr_771, TRIM_741)) ? ({ V t_863 = js_arr(nullptr, 0); js_push(t_863, S(W[393])); js_push_all(t_863, get(COLORS_737, W[329], &C[544])); t_863; }) : idx(COLORS_737, get(p_770, W[315], &C[545])));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b138(V p_813) {
return !tru(get(p_813, W[350], &C[546]));
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b139(V p_814) {
return (eq(get(p_814, W[350], &C[547]), N((float)(1))));
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b140(V p_815) {
return js_mcall(get(p_815, W[45], &C[548]), W[247], M_includes, 1, Vs({ TRIM_741 }));
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b141(V p_816) {
return js_arr(Vs({ get(p_816, W[312], &C[549]), S(W[203]) }), 2);
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b142(V p_817) {
return (eq(get(p_817, W[350], &C[550]), N((float)(2))));
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:83 */
static V b145(V *E, V p_865) {
V id_820 = idx(p_865, 0); (void)id_820; V k_821 = idx(p_865, 1); (void)k_821; return idx(ABC_757, mx((float)(0), mn((js_len(ABC_757) - (float)(1)), num(((b143(k_821)) ? N(rnd((num(idx(idx(E[0], id_820), k_821)) * (float)(50)))) : idx(idx(E[0], id_820), k_821))))));
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145(E, (n > 0 ? A[0] : UNDEF))); }
/* code, avatar-parts.js:83 */
static V b144(V av_819) {
return js_add(S(W[395]), js_mcall(js_mcall(fields_759, W[248], M_map, 1, Vs({ js_fn(w145, Vs({ av_819 }), 1) })), W[624], M_join, 1, Vs({ S(W[393]) })));
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144((n > 0 ? A[0] : UNDEF))); }
/* hand, avatar-parts.js:89 */
static V b148(V av_832) {
return ({ auto t_866 = ({ auto t_867 = idx(get(COLORS_737, W[343], &C[551]), get(get(av_832, W[343], &C[552]), W[309], &C[553])); tru(t_867) ? t_867 : idx(GLOVES_738, idx(get(b114(S(W[343])), W[313], &C[554]), get(get(av_832, W[343], &C[555]), W[308], &C[556]))); }); tru(t_866) ? t_866 : idx(get(COLORS_737, W[449], &C[557]), get(get(av_832, W[310], &C[558]), W[309], &C[559])); });
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b149(V av_833, V id_834, V attr_835) {
return ((eq(attr_835, TRIM_741)) ? js_mcall(get(js_global("window"), W[625], &C[560]), W[626], M_none, 1, Vs({ idx(idx(COLORS_737, get(b114(id_834), W[315], &C[561])), get(idx(av_833, id_834), W[309], &C[562])) })) : ((eq(id_834, S(W[343]))) ? b148(av_833) : idx(get(COLORS_737, W[449], &C[563]), get(get(av_833, W[310], &C[564]), W[309], &C[565]))));
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b150(V av_836, V id_837) {
return (tru(get(idx(av_836, id_837), W[203], &C[566])) ? idx(get(COLORS_737, W[329], &C[567]), (num(get(idx(av_836, id_837), W[203], &C[568])) - (float)(1))) : NUL_());
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b151(V av_838, V id_839) {
return idx(idx(COLORS_737, get(b114(id_839), W[315], &C[569])), get(idx(av_838, id_839), W[309], &C[570]));
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b152(V av_840, V id_841) {
return idx(get(b114(id_841), W[313], &C[571]), get(idx(av_840, id_841), W[308], &C[572]));
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
static __attribute__((noinline)) V part57(void) { return js_objlit(KT[61], Vs({ js_arr(Vs({ S(W[396]), S(W[397]), S(W[398]), S(W[399]), S(W[400]), S(W[401]), S(W[402]), S(W[403]), S(W[404]), S(W[405]), S(W[406]), S(W[407]), S(W[408]), S(W[409]), S(W[0]) }), 15), js_arr(Vs({ S(W[0]), S(W[410]), S(W[411]), S(W[412]), S(W[413]), S(W[414]), S(W[415]), S(W[416]), S(W[417]), S(W[418]), S(W[419]), S(W[420]), S(W[341]), S(W[421]), S(W[422]), S(W[423]), S(W[405]) }), 17), js_arr(Vs({ S(W[0]), S(W[424]), S(W[425]), S(W[426]), S(W[427]), S(W[428]), S(W[429]), S(W[430]), S(W[431]), S(W[432]), S(W[433]), S(W[434]) }), 12), js_arr(Vs({ S(W[393]), S(W[433]), S(W[435]), S(W[436]), S(W[437]), S(W[438]), S(W[421]), S(W[0]) }), 8), js_arr(Vs({ S(W[0]), S(W[405]), S(W[333]), S(W[439]), S(W[440]), S(W[337]), S(W[441]), S(W[423]), S(W[442]), S(W[443]), S(W[444]), S(W[445]), S(W[330]), S(W[437]), S(W[341]), S(W[446]), S(W[421]), S(W[447]), S(W[413]), S(W[448]) }), 20) }), 5); }
/* the script avatar-parts.js */
static void s153(void) {
change_754 = js_fn(w126, nullptr, 0); dice_755 = js_fn(w127, nullptr, 0); random_756 = js_fn(w129, nullptr, 0); read_762 = js_fn(w146, nullptr, 0); 
COLORS_737 = part57();
set(COLORS_737, W[343], ({ V t_862 = js_arr(nullptr, 0); js_push(t_862, S(W[393])); js_push_all(t_862, get(COLORS_737, W[329], &C[542])); t_862; }), &C[543]);
GLOVES_738 = js_objlit(KT[62], Vs({ S(W[330]), S(W[333]), S(W[330]), S(W[440]), S(W[440]) }), 5);
STYLE_739 = S(W[23]);
COLOR_740 = S(W[30]);
TRIM_741 = S(W[31]);
PARTS_742 = js_arr(Vs({ js_objlit(KT[63], Vs({ S(W[310]), S(W[456]), js_arr(Vs({ S(W[457]) }), 1), S(W[449]), S(W[458]), js_arr(Vs({ STYLE_739, S(W[25]), S(W[26]), COLOR_740 }), 4), js_arr(Vs({ S(W[316]), S(W[345]) }), 2) }), 7), js_objlit(KT[64], Vs({ S(W[197]), S(W[462]), js_arr(Vs({ S(W[463]), N(1.75f) }), 2), js_arr(Vs({ STYLE_739, S(W[24]) }), 2), js_arr(Vs({ S(W[317]), S(W[346]), S(W[352]), S(W[464]), S(W[465]), S(W[378]), S(W[466]) }), 7) }), 5), js_objlit(KT[65], Vs({ S(W[161]), S(W[467]), js_arr(Vs({ S(W[161]), N(2.35f) }), 2), S(W[161]), js_arr(Vs({ STYLE_739, S(W[27]), S(W[24]), COLOR_740 }), 4), js_arr(Vs({ S(W[318]), S(W[367]), S(W[368]), S(W[360]), S(W[369]), S(W[370]), S(W[358]), S(W[359]), S(W[371]), S(W[372]), S(W[351]), S(W[352]), S(W[353]), S(W[347]), S(W[354]), S(W[355]), S(W[356]), S(W[361]), S(W[357]), S(W[373]), S(W[362]), S(W[374]), S(W[363]), S(W[364]), S(W[375]), S(W[376]), S(W[365]), S(W[366]) }), 28) }), 6), js_objlit(KT[65], Vs({ S(W[224]), S(W[468]), js_arr(Vs({ S(W[463]), N(1.45f) }), 2), S(W[224]), js_arr(Vs({ STYLE_739, S(W[24]), S(W[28]), COLOR_740 }), 4), js_arr(Vs({ S(W[319]), S(W[317]), S(W[380]), S(W[379]), S(W[348]), S(W[469]), S(W[470]), S(W[471]), S(W[381]), S(W[472]), S(W[473]), S(W[474]), S(W[475]), S(W[476]), S(W[477]) }), 15) }), 6), js_objlit(KT[65], Vs({ S(W[320]), S(W[478]), js_arr(Vs({ S(W[463]), N(1.45f) }), 2), S(W[161]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[321]), S(W[377]), S(W[349]), S(W[479]), S(W[480]), S(W[481]), S(W[482]), S(W[483]), S(W[325]) }), 9) }), 6), js_objlit(KT[64], Vs({ S(W[80]), S(W[484]), js_arr(Vs({ S(W[463]), N(1.45f) }), 2), js_arr(Vs({ STYLE_739, S(W[24]) }), 2), js_arr(Vs({ S(W[322]), S(W[385]), S(W[386]), S(W[352]), S(W[465]), S(W[485]), S(W[486]), S(W[487]), S(W[470]), S(W[325]), S(W[488]), S(W[381]) }), 12) }), 5), js_objlit(KT[65], Vs({ S(W[79]), S(W[489]), js_arr(Vs({ S(W[463]), N(1.45f) }), 2), S(W[450]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[323]), S(W[382]), S(W[383]), S(W[384]), S(W[377]), S(W[490]), S(W[491]), S(W[492]), S(W[493]), S(W[494]), S(W[495]), S(W[496]), S(W[497]), S(W[498]), S(W[499]) }), 15) }), 6), js_objlit(KT[65], Vs({ S(W[324]), S(W[500]), js_arr(Vs({ S(W[463]), N(1.6f) }), 2), S(W[161]), js_arr(Vs({ STYLE_739, S(W[27]), COLOR_740 }), 3), js_arr(Vs({ S(W[325]), S(W[501]), S(W[502]), S(W[503]), S(W[504]), S(W[505]), S(W[506]), S(W[507]), S(W[508]), S(W[509]) }), 10) }), 6), js_objlit(KT[66], Vs({ S(W[340]), S(W[510]), N((float)(1)), js_arr(Vs({ S(W[463]), N(1.45f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[325]), S(W[511]), S(W[512]), S(W[513]), S(W[514]), S(W[515]), S(W[472]), S(W[516]), S(W[517]) }), 9) }), 7), js_objlit(KT[64], Vs({ S(W[162]), S(W[518]), js_arr(Vs({ S(W[463]), N(1.6f) }), 2), js_arr(Vs({ STYLE_739, S(W[24]) }), 2), js_arr(Vs({ S(W[317]), S(W[378]), S(W[519]), S(W[520]) }), 4) }), 5), js_objlit(KT[65], Vs({ S(W[326]), S(W[521]), js_arr(Vs({ S(W[463]), N(1.5f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[325]), S(W[317]), S(W[464]), S(W[522]), S(W[523]), S(W[524]), S(W[525]), S(W[472]), S(W[526]), S(W[474]), S(W[527]), S(W[528]) }), 12) }), 6), js_objlit(KT[65], Vs({ S(W[327]), S(W[529]), js_arr(Vs({ S(W[463]), N(1.9f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[325]), S(W[328]), S(W[464]), S(W[491]), S(W[530]), S(W[531]), S(W[532]), S(W[533]) }), 8) }), 6), js_objlit(KT[65], Vs({ S(W[160]), S(W[534]), js_arr(Vs({ S(W[160]), N(2.45f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740, TRIM_741 }), 4), js_arr(Vs({ S(W[325]), S(W[535]), S(W[536]), S(W[537]), S(W[538]), S(W[539]), S(W[540]), S(W[541]), S(W[542]), S(W[543]), S(W[544]), S(W[545]), S(W[546]), S(W[547]), S(W[548]), S(W[549]), S(W[550]), S(W[551]), S(W[552]), S(W[553]), S(W[554]), S(W[555]), S(W[556]), S(W[557]) }), 24) }), 6), js_objlit(KT[65], Vs({ S(W[331]), S(W[558]), js_arr(Vs({ S(W[559]), N(2.2f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), S(W[29]), COLOR_740, TRIM_741 }), 5), js_arr(Vs({ S(W[332]), S(W[560]), S(W[561]), S(W[388]), S(W[562]), S(W[563]), S(W[564]), S(W[387]), S(W[565]), S(W[566]), S(W[567]), S(W[568]), S(W[470]), S(W[569]), S(W[570]), S(W[571]), S(W[572]), S(W[573]) }), 18) }), 6), js_objlit(KT[65], Vs({ S(W[186]), S(W[574]), js_arr(Vs({ S(W[559]), N(1.6f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[325]), S(W[334]), S(W[575]), S(W[576]), S(W[577]), S(W[578]), S(W[579]), S(W[580]), S(W[552]), S(W[581]) }), 10) }), 6), js_objlit(KT[66], Vs({ S(W[343]), S(W[582]), N((float)(2)), js_arr(Vs({ S(W[343]), N(2.05f) }), 2), S(W[343]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[344]), S(W[392]), S(W[583]), S(W[584]), S(W[585]), S(W[586]), S(W[556]), S(W[321]), S(W[451]), S(W[452]), S(W[453]), S(W[587]), S(W[588]), S(W[454]), S(W[455]) }), 15) }), 7), js_objlit(KT[65], Vs({ S(W[335]), S(W[589]), js_arr(Vs({ S(W[590]), N((float)(2)) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), S(W[27]), COLOR_740, TRIM_741 }), 5), js_arr(Vs({ S(W[336]), S(W[591]), S(W[465]), S(W[592]), S(W[389]), S(W[593]), S(W[594]), S(W[595]), S(W[596]), S(W[597]), S(W[598]), S(W[599]), S(W[600]), S(W[572]) }), 14) }), 6), js_objlit(KT[65], Vs({ S(W[338]), S(W[601]), js_arr(Vs({ S(W[602]), N(1.3f) }), 2), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740, TRIM_741 }), 4), js_arr(Vs({ S(W[339]), S(W[603]), S(W[391]), S(W[604]), S(W[605]), S(W[390]), S(W[606]), S(W[607]), S(W[608]), S(W[609]), S(W[610]), S(W[611]), S(W[612]), S(W[613]) }), 14) }), 6), js_objlit(KT[66], Vs({ S(W[342]), S(W[614]), N((float)(1)), js_arr(Vs({ S(W[457]) }), 1), S(W[329]), js_arr(Vs({ STYLE_739, S(W[24]), COLOR_740 }), 3), js_arr(Vs({ S(W[325]), S(W[615]), S(W[616]), S(W[617]), S(W[618]), S(W[619]), S(W[620]), S(W[621]), S(W[622]) }), 9) }), 7) }), 19);
ATTR_743 = js_objlit(KT[1], Vs({ S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]) }), 9);
ENDS_744 = js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[32]), S(W[33]) }), 2), js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2), js_arr(Vs({ S(W[39]), S(W[28]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2) }), 6);
part_745 = js_fn(w114, nullptr, 0);
of_746 = js_fn(w116, nullptr, 0);
sliders_747 = js_fn(w117, nullptr, 0);
palette_748 = js_fn(w119, nullptr, 0);
col_749 = js_fn(w120, nullptr, 0);
set_750 = js_fn(w121, nullptr, 0);
MAN_751 = js_fn(w123, nullptr, 0);
WOMAN_752 = js_fn(w124, nullptr, 0);
copy_753 = js_fn(w125, nullptr, 0);



ABC_757 = S(W[623]);
list_758 = js_fn(w135, nullptr, 0);
fields_759 = ({ V t_864 = js_arr(nullptr, 0); js_push_all(t_864, b135(js_mcall(PARTS_742, W[253], M_filter, 1, Vs({ js_fn(w138, nullptr, 0) })))); js_push_all(t_864, b135(js_mcall(PARTS_742, W[253], M_filter, 1, Vs({ js_fn(w139, nullptr, 0) })))); js_push_all(t_864, js_mcall(js_mcall(PARTS_742, W[253], M_filter, 1, Vs({ js_fn(w140, nullptr, 0) })), W[248], M_map, 1, Vs({ js_fn(w141, nullptr, 0) }))); js_push_all(t_864, b135(js_mcall(PARTS_742, W[253], M_filter, 1, Vs({ js_fn(w142, nullptr, 0) })))); t_864; });
isSlider_760 = js_fn(w143, nullptr, 0);
code_761 = js_fn(w144, nullptr, 0);

hand_763 = js_fn(w148, nullptr, 0);
set(js_global("window"), W[641], js_objlit(KT[67], Vs({ PARTS_742, COLORS_737, ATTR_743, ENDS_744, part_745, of_746, sliders_747, palette_748, js_fn(w149, nullptr, 0), hand_763, js_fn(w150, nullptr, 0), MAN_751, WOMAN_752, copy_753, change_754, random_756, dice_755, code_761, read_762, js_fn(w151, nullptr, 0), js_fn(w152, nullptr, 0) }), 21), &C[573]);

}
/* from, avatar-moves.js:102 */
static float b164(V *E, float a_926, float b_927) {
return (a_926 + ((b_927 - a_926) * num(js_call(E[0], 0, nullptr))));
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:103 */
static V b165(V *E) {
V a_928 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_928;
V l_929 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_929;
V f_930 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_930;
return js_arr(Vs({ N(((cosf(num(a_928)) * num(l_929)) * ((float)(1) - (fabsf(num(f_930)) * 0.3f)))), N((sinf(num(a_928)) * num(l_929))), f_930 }), 3);
return UNDEF;
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165(E)); }
/* foot, avatar-moves.js:104 */
static V b167(V *E, V m_937) {
return ((eq(N((float)(num(E[0]))), m_937)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b156(V p_949) {
V o_897 = p_949; (void)o_897; return ({ V t_951 = ({ V t_952 = js_arr(nullptr, 0); js_push(t_952, js_objlit(nullptr, nullptr, 0)); js_push(t_952, STAND_868); js_push_all(t_952, o_897); t_952; }); V t_950 = idx(t_951, 0); for (int i_ = 1; i_ < t_951.o->n; i_++) js_assign(t_950, t_951.o->v[i_]); t_950; });
}
static V w156(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b156(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:104 */
static V b166(V *E) {
bool low_931 = (num(js_call(E[0], 0, nullptr)) < 0.3f); (void)low_931;
int up_932 = (((num(js_call(E[0], 0, nullptr)) < 0.45f)) ? 0 : (((num(js_call(E[0], 0, nullptr)) < 0.5f)) ? 1 : 2)); (void)up_932;
V w_933 = js_call(E[1], 2, Vs({ N(0.12f), N(0.34f) })); (void)w_933;
V foot_934 = js_fn(w167, Vs({ val(up_932), E[1], w_933 }), 3); (void)foot_934;
V R_935 = js_call(E[2], 0, nullptr); (void)R_935;
V L_936 = (((num(js_call(E[0], 0, nullptr)) < 0.35f)) ? R_935 : js_call(E[2], 0, nullptr)); (void)L_936;
return b156(js_arr(Vs({ js_objlit(KT[68], Vs({ ((low_931) ? js_call(E[1], 2, Vs({ N(0.62f), N(0.78f) })) : js_call(E[1], 2, Vs({ N(0.86f), N(0.97f) }))), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.1f) })), js_call(E[1], 2, Vs({ N((-0.24f)), N(0.24f) })), js_call(E[1], 2, Vs({ N((-0.12f)), N(0.25f) })), js_call(E[1], 2, Vs({ N((-0.5f)), N(0.5f) })), js_arr(Vs({ js_call(E[1], 2, Vs({ N((-0.15f)), N(0.15f) })), js_call(E[1], 2, Vs({ N((-0.3f)), N(0.3f) })), js_call(E[1], 2, Vs({ N((-0.4f)), N(0.4f) })) }), 3), L_936, R_935, js_call(foot_934, 1, Vs({ N((float)(1)) })), js_call(foot_934, 1, Vs({ N((float)(2)) })), js_call(E[1], 2, Vs({ N((float)(0)), N(1.2f) })), N((((num(js_call(E[0], 0, nullptr)) < 0.3f)) ? 0.4f : (float)(0))) }), 12) }), 1));
return UNDEF;
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166(E)); }
/* put, avatar-moves.js:105 */
static V b168(V *E, V P_938, V dt_939) {
P_938 = ({ V t_953 = js_objlit(nullptr, nullptr, 0); js_assign(t_953, P_938); js_put(t_953, W[81], js_add(get(P_938, W[81], &C[575]), E[0].o->v[0])); t_953; });
(void)js_mcall(E[1], W[221], M_push, 1, Vs({ ({ V t_954 = js_objlit(nullptr, nullptr, 0); js_put(t_954, W[203], E[2].o->v[0]); js_assign(t_954, P_938); t_954; }) }));
bset(E[2].o, js_add(E[2].o->v[0], dt_939));
return UNDEF;
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* flip, avatar-moves.js:11 */
static V b157(V P_898) {
return ({ V t_955 = js_objlit(nullptr, nullptr, 0); js_assign(t_955, P_898); js_put(t_955, W[643], get(P_898, W[644], &C[576])); js_put(t_955, W[644], get(P_898, W[643], &C[577])); js_put(t_955, W[645], get(P_898, W[94], &C[578])); js_put(t_955, W[94], get(P_898, W[645], &C[579])); js_put(t_955, W[278], N((-num(get(P_898, W[278], &C[580]))))); js_put(t_955, W[308], N((-num(get(P_898, W[308], &C[581]))))); js_put(t_955, W[87], N((-num(get(P_898, W[87], &C[582]))))); js_put(t_955, W[295], js_arr(Vs({ idx(get(P_898, W[295], &C[583]), 0), N((-num(idx(get(P_898, W[295], &C[584]), 1)))), N((-num(idx(get(P_898, W[295], &C[585]), 2)))) }), 3)); js_put(t_955, W[81], N((-num(get(P_898, W[81], &C[586]))))); js_put(t_955, W[647], N((-num(get(P_898, W[647], &C[587]))))); js_put(t_955, W[298], N((-num(get(P_898, W[298], &C[588]))))); t_955; });
}
static V w157(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b157((n > 0 ? A[0] : UNDEF))); }
/* UPS, avatar-moves.js:118 */
static V b169() {
return b156(js_arr(Vs({ UP_875, js_objlit(KT[69], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169()); }
/* dance, avatar-moves.js:100 */
static V b163(V seed_915) {
if (tru(idx(made_894, seed_915))) { return idx(made_894, seed_915); }
V d_916 = js_mcall(get(js_global("window"), W[641], &C[574]), W[638], M_none, 1, Vs({ js_add(seed_915, (float)(7)) })); (void)d_916;
V from_917 = js_fn(w164, Vs({ d_916 }), 1); (void)from_917;
V keys_918 = js_arr(nullptr, 0); (void)keys_918;
float B_919 = 0.46f; (void)B_919;
Obj *t_920 = box(val(0));
Obj *turn_921 = box(val(0));
V hand_922 = js_fn(w165, Vs({ from_917 }), 1); (void)hand_922;
V pose_923 = js_fn(w166, Vs({ d_916, from_917, hand_922 }), 3); (void)pose_923;
V put_924 = js_fn(w168, Vs({ O(turn_921), keys_918, O(t_920) }), 3); (void)put_924;
{ int bar_940 = 0; (void)bar_940; for (; ((bar_940 < 8)); bar_940++) { V A_941 = js_call(pose_923, 0, nullptr); (void)A_941;
V C_942 = (((num(js_call(d_916, 0, nullptr)) < 0.6f)) ? b157(A_941) : js_call(pose_923, 0, nullptr)); (void)C_942;
V kind_943 = js_call(d_916, 0, nullptr); (void)kind_943;
if (((num(kind_943) < 0.16f))) { (void)js_call(put_924, 2, Vs({ ({ V t_956 = js_objlit(nullptr, nullptr, 0); js_assign(t_956, A_941); js_put(t_956, W[123], N(0.7f)); js_put(t_956, W[645], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_956, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_956; }), N((B_919 * 0.5f)) }));
(void)js_call(put_924, 2, Vs({ ({ V t_957 = js_objlit(nullptr, nullptr, 0); js_assign(t_957, A_941); js_put(t_957, W[123], N((float)(1))); js_put(t_957, W[300], N((float)(1))); t_957; }), N((B_919 * 0.55f)) }));
(void)js_call(put_924, 2, Vs({ ({ V t_958 = js_objlit(nullptr, nullptr, 0); js_assign(t_958, C_942); js_put(t_958, W[300], N((float)(1))); js_put(t_958, W[123], N(0.85f)); js_put(t_958, W[645], js_arr(Vs({ js_call(from_917, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_917, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_958, W[94], js_arr(Vs({ js_call(from_917, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_917, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); t_958; }), N((B_919 * 0.55f)) }));
(void)js_call(put_924, 2, Vs({ ({ V t_959 = js_objlit(nullptr, nullptr, 0); js_assign(t_959, C_942); js_put(t_959, W[123], N(0.9f)); js_put(t_959, W[645], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_959, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_959; }), N((B_919 * 0.4f)) }));
(void)js_call(put_924, 2, Vs({ ({ V t_960 = js_objlit(nullptr, nullptr, 0); js_assign(t_960, C_942); js_put(t_960, W[123], N(0.7f)); js_put(t_960, W[645], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_960, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_960; }), N(B_919) })); } else { if (((num(kind_943) < 0.32f))) { int m_944 = (((num(js_call(d_916, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_944;
(void)js_call(put_924, 2, Vs({ A_941, N(B_919) }));
(void)js_call(put_924, 2, Vs({ ({ V t_961 = js_objlit(nullptr, nullptr, 0); js_assign(t_961, C_942); js_put(t_961, W[645], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_961, W[94], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); js_put(t_961, W[648], N((float)(1))); t_961; }), N((B_919 * 1.5f)) }));
bset(turn_921, js_add(turn_921->v[0], (float)((m_944 * (((num(js_call(d_916, 0, nullptr)) < 0.4f)) ? 2 : 1)))));
(void)js_call(put_924, 2, Vs({ ({ V t_962 = js_objlit(nullptr, nullptr, 0); js_assign(t_962, C_942); js_put(t_962, W[645], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_962, W[94], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); t_962; }), N((B_919 * 0.5f)) })); } else { if (((num(kind_943) < 0.42f))) { int m_945 = (((num(js_call(d_916, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_945;
(void)js_call(put_924, 2, Vs({ ({ V t_963 = js_objlit(nullptr, nullptr, 0); js_assign(t_963, b169()); js_put(t_963, W[123], N(0.9f)); js_put(t_963, W[648], N((float)(1))); js_put(t_963, W[647], N((0.06f * (float)(m_945)))); t_963; }), N(B_919) }));
(void)js_call(put_924, 2, Vs({ ({ V t_964 = js_objlit(nullptr, nullptr, 0); js_assign(t_964, b169()); js_put(t_964, W[645], js_arr(Vs({ js_call(from_917, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_917, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_917, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_964, W[94], js_arr(Vs({ js_call(from_917, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_917, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_917, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_964, W[647], N((0.5f * (float)(m_945)))); t_964; }), N(B_919) }));
(void)js_call(put_924, 2, Vs({ ({ V t_965 = js_objlit(nullptr, nullptr, 0); js_assign(t_965, b169()); js_put(t_965, W[645], js_arr(Vs({ js_call(from_917, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_917, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_965, W[94], js_arr(Vs({ js_call(from_917, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_917, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_965, W[647], N((0.5f * (float)(m_945)))); t_965; }), N(B_919) }));
(void)js_call(put_924, 2, Vs({ ({ V t_966 = js_objlit(nullptr, nullptr, 0); js_assign(t_966, b169()); js_put(t_966, W[647], N((float)((1 * m_945)))); js_put(t_966, W[645], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_966, W[94], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); t_966; }), N(B_919) }));
set(idx(keys_918, (js_len(keys_918) - (float)(1))), W[251], val(m_945), &C[589]); } else { (void)js_call(put_924, 2, Vs({ A_941, N(B_919) }));
(void)js_call(put_924, 2, Vs({ C_942, N(B_919) }));
if (((num(js_call(d_916, 0, nullptr)) < 0.5f))) { (void)js_call(put_924, 2, Vs({ A_941, N(B_919) }));
(void)js_call(put_924, 2, Vs({ C_942, N(B_919) })); } } } } } }
V over_925 = val(0); (void)over_925;
{ V l_967 = keys_918; if (l_967.t != T_OBJ || l_967.o->kind != K_ARR) js_bad("for of"); else for (int i_968 = 0; i_968 < l_967.o->n; i_968++) { V K_946 = l_967.o->v[i_968]; (void)K_946; { ({ V t_970 = K_946;  auto t_972 = js_add(get(t_970, W[647], &C[590]), over_925); set(t_970, W[647], t_972, &C[590]); (void)0; });
if (tru(get(K_946, W[251], &C[591]))) { over_925 = js_add(over_925, get(K_946, W[251], &C[592])); } } } }
(void)js_mcall(keys_918, W[221], M_push, 1, Vs({ ({ V t_973 = js_objlit(nullptr, nullptr, 0); js_assign(t_973, idx(keys_918, 0)); js_put(t_973, W[203], t_920->v[0]); js_put(t_973, W[81], js_add(get(idx(keys_918, 0), W[81], &C[593]), turn_921->v[0])); js_put(t_973, W[647], js_add(get(idx(keys_918, 0), W[647], &C[594]), over_925)); t_973; }) }));
return ({ auto t_974 = js_objlit(KT[70], Vs({ js_add(S(W[649]), seed_915), js_add(S(W[650]), seed_915), S(W[651]), keys_918, N((float)(1)) }), 5); setidx(made_894, seed_915, t_974); t_974; });
return UNDEF;
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:12 */
static V b159(V p_976) {
V t_904 = idx(p_976, 0); (void)t_904; V o_905 = js_slice(p_976, 1); (void)o_905; return ({ V t_977 = js_objlit(nullptr, nullptr, 0); js_put(t_977, W[203], t_904); js_assign(t_977, ({ V t_978 = ({ V t_979 = js_arr(nullptr, 0); js_push_all(t_979, o_905); t_979; }); w156(nullptr, t_978.o->n, t_978.o->v); })); t_977; });
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159((n > 0 ? A[0] : UNDEF))); }
/* move, avatar-moves.js:12 */
static V b158(V id_899, V name_900, V group_901, V keys_902, V more_903) {
return js_mcall(M_870, W[221], M_push, 1, Vs({ ({ V t_975 = js_objlit(nullptr, nullptr, 0); js_put(t_975, W[312], id_899); js_put(t_975, W[459], name_900); js_put(t_975, W[652], group_901); js_put(t_975, W[653], js_mcall(keys_902, W[248], M_map, 1, Vs({ js_fn(w159, nullptr, 0) }))); js_put(t_975, W[654], N((float)(0))); js_assign(t_975, more_903); t_975; }) }));
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-moves.js:14 */
static V b161(V *E, V p_981) {
V t_909 = idx(p_981, 0); (void)t_909; V o_910 = js_slice(p_981, 1); (void)o_910; V P_911 = b157(({ V t_982 = ({ V t_983 = js_arr(nullptr, 0); js_push_all(t_983, o_910); t_983; }); w156(nullptr, t_982.o->n, t_982.o->v); })); (void)P_911;
{ V l_984 = js_keys(E[0]); for (int i_985 = 0; i_985 < l_984.o->n; i_985++) { V n_912 = l_984.o->v[i_985]; (void)n_912; { ({ V t_986 = P_911; auto t_987 = n_912; auto t_988 = js_add(idx(t_986, t_987), idx(E[0], n_912)); setidx(t_986, t_987, t_988); (void)0; }); } } }
return js_arr(Vs({ js_add(t_909, E[1]), P_911 }), 2);
return UNDEF;
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161(E, (n > 0 ? A[0] : UNDEF))); }
/* both, avatar-moves.js:14 */
static V b160(V len_906, V keys_907, V on_908) {
if (on_908.t == T_UNDEF) on_908 = js_objlit(nullptr, nullptr, 0); return ({ V t_980 = js_arr(nullptr, 0); js_push_all(t_980, keys_907); js_push_all(t_980, js_mcall(keys_907, W[248], M_map, 1, Vs({ js_fn(w161, Vs({ on_908, len_906 }), 2) }))); t_980; });
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-moves.js:69 */
static V b162(V p_994) {
V t_913 = idx(p_994, 0); (void)t_913; V o_914 = js_slice(p_994, 1); (void)o_914; return ({ V t_995 = js_arr(nullptr, 0); js_push(t_995, t_913); js_push_all(t_995, o_914); js_push(t_995, js_objlit(KT[114], Vs({ N(0.2f) }), 1)); t_995; });
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static bool b171(V *E, V m_948) {
return (eq(get(m_948, W[312], &C[595]), E[0]));
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static V b170(V id_947) {
return ({ auto t_1006 = js_mcall(M_870, W[311], M_find, 1, Vs({ js_fn(w171, Vs({ id_947 }), 1) })); tru(t_1006) ? t_1006 : idx(M_870, 0); });
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part59(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(1.1f), js_objlit(KT[73], Vs({ N(0.955f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.03f), N((float)(0)), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[74], Vs({ N(0.05f), N(0.03f), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 3) }), 2), js_arr(Vs({ N(3.3f), js_objlit(KT[75], Vs({ N(0.955f), N(0.05f), N(0.03f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 6) }), 2), js_arr(Vs({ N(4.4f), js_objlit(KT[74], Vs({ N((-0.05f)), N((-0.03f)), js_arr(Vs({ N((float)(0)), N((-0.06f)), N((-0.15f)) }), 3) }), 3) }), 2), js_arr(Vs({ N(5.5f), js_objlit(KT[76], Vs({ N(0.955f), N((-0.05f)), N((-0.03f)) }), 3) }), 2), js_arr(Vs({ N(6.6f) }), 1) }), 7); }
static __attribute__((noinline)) V part60(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), js_objlit(KT[78], Vs({ js_arr(Vs({ N(0.42f), N(0.72f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.12f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.55f), js_objlit(KT[78], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[78], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[79], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[79], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[79], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.8f) }), 1) }), 8); }
static __attribute__((noinline)) V part61(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.55f), js_objlit(KT[80], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[80], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.75f) }), 1) }), 4); }
static __attribute__((noinline)) V part62(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[83], Vs({ N(0.5f), N(0.5f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), N(0.05f) }), 6) }), 2), js_arr(Vs({ N(1.05f), js_objlit(KT[84], Vs({ N(0.05f), N(0.12f), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[84], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[85], Vs({ N(0.05f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f), js_arr(Vs({ N((float)(0)), N(0.14f), N((-0.3f)) }), 3) }), 9) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[84], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2) }), 6); }
static __attribute__((noinline)) V part63(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[87], Vs({ N(0.5f), N(0.4f), N((-0.05f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[88], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[89], Vs({ N(0.06f), N((-0.04f)), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(4.2f), js_objlit(KT[90], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 7) }), 2) }), 5); }
static __attribute__((noinline)) V part67(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.18f), js_objlit(KT[108], Vs({ N(0.82f), N(0.15f) }), 2) }), 2), js_arr(Vs({ N(0.26f), js_objlit(KT[109], Vs({ N(0.98f), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.42f), js_objlit(KT[110], Vs({ N(0.93f), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), N((float)(1)), N(0.5f) }), 7) }), 2), js_arr(Vs({ N(0.56f), js_objlit(KT[111], Vs({ N(0.9f), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[111], Vs({ N(0.8f), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[112], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(1.02f) }), 1) }), 8); }
static __attribute__((noinline)) V part73(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[136], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.45f), js_objlit(KT[137], Vs({ N((float)(1)), N(0.97f), N(0.235f), N(0.22f), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 8) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[136], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 3); }
static __attribute__((noinline)) V part74(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), js_objlit(KT[138], Vs({ N(0.88f), N((-0.6f)), js_arr(Vs({ N(0.8f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N(0.7f) }), 3), N(0.1f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), N(0.25f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(1.7f), js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), N(2.75f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[140], Vs({ js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), N((float)(3)), N(0.92f) }), 4) }), 2), js_arr(Vs({ N(2.5f), js_objlit(KT[114], Vs({ N((float)(3)) }), 1) }), 2) }), 6); }
static __attribute__((noinline)) V part79(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[166], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[167], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[168], Vs({ N((-0.06f)), js_arr(Vs({ N((-0.45f)), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N((-0.12f)), N(0.94f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[167], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part80(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[169], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), js_objlit(KT[170], Vs({ N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.14f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.17f), N(0.5f), N(0.36f) }), 3), js_arr(Vs({ N(0.3f), N((-0.15f)), N(0.52f) }), 3), js_arr(Vs({ N(0.36f), N((-0.7f)), N((-0.38f)) }), 3), N(0.05f), js_arr(Vs({ N((-0.06f)), N(0.08f), N((float)(0)) }), 3), N(0.35f) }), 9) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[169], Vs({ N(0.95f), js_arr(Vs({ N(0.16f), N(0.28f), N(0.3f) }), 3), js_arr(Vs({ N(0.28f), N((-0.4f)), N(0.42f) }), 3), js_arr(Vs({ N(0.32f), N((-0.78f)), N((-0.26f)) }), 3) }), 4) }), 2) }), 3); }
static __attribute__((noinline)) V part81(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[171], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[172], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part84(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[169], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[107], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[181], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part85(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[182], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[183], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part86(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[184], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[184], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2); }
static __attribute__((noinline)) V part92(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[109], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[112], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[107], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[107], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5); }
static __attribute__((noinline)) V part94(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[88], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[90], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[215], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[215], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5); }
static __attribute__((noinline)) V part95(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[216], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[217], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[218], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4); }
static __attribute__((noinline)) V part97(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[221], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[222], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[221], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[222], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[223], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[221], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6); }
static __attribute__((noinline)) V part98(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[203], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[224], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[225], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[226], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[227], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5); }
static __attribute__((noinline)) V part101(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[233], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[235], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[233], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[235], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[233], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9); }
static __attribute__((noinline)) V part102(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[236], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[236], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[236], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3); }
/* the script avatar-moves.js */
static void s172(void) {
dance_895 = js_fn(w163, nullptr, 0); UPS_896 = js_fn(w169, nullptr, 0); 
STAND_868 = js_objlit(KT[71], Vs({ N(0.975f), N((float)(0)), N((float)(0)), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 21);
q_869 = js_fn(w156, nullptr, 0);
M_870 = js_arr(nullptr, 0);
flip_871 = js_fn(w157, nullptr, 0);
move_872 = js_fn(w158, nullptr, 0);
both_873 = js_fn(w160, nullptr, 0);
GUARD_874 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.42f) }), 3) }), 2);
UP_875 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3), js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3) }), 2);
FISTS_876 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3) }), 2);
(void)b158(S(W[657]), S(W[658]), S(W[659]), part59(), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[108]), S(W[660]), S(W[659]), part60(), UNDEF);
(void)b158(S(W[661]), S(W[662]), S(W[659]), part61(), UNDEF);
(void)b158(S(W[663]), S(W[664]), S(W[659]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[81], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2), js_arr(Vs({ N(0.16f), js_objlit(KT[82], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), N(0.95f), N(0.4f) }), 4) }), 2), js_arr(Vs({ N(0.32f), js_objlit(KT[81], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2) }), 3), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[665]), S(W[666]), S(W[659]), part62(), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.6f), N((float)(4)) }), 2) }), 1));
(void)b158(S(W[668]), S(W[669]), S(W[659]), part63(), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.6f), N(4.2f) }), 2) }), 1));
LIE_877 = js_objlit(KT[91], Vs({ N(0.98f), N(0.23f), N((-0.25f)), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.55f)) }), 3) }), 6);
(void)b158(S(W[670]), S(W[671]), S(W[659]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[92], Vs({ N(0.45f), N(0.4f), N(0.12f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 5) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[84], Vs({ N(0.06f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), N(0.2f) }), 8) }), 2), js_arr(Vs({ N(1.6f), LIE_877, js_objlit(KT[93], Vs({ js_arr(Vs({ N(0.16f), N((float)(0)), N(0.1f) }), 3), N(0.8f) }), 2) }), 3), js_arr(Vs({ N(2.4f), LIE_877, js_objlit(KT[94], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3), js_arr(Vs({ N(3.8f), LIE_877, js_objlit(KT[95], Vs({ js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.7f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(5.2f), LIE_877, js_objlit(KT[94], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3) }), 7), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.4f), N(5.2f) }), 2) }), 1));
(void)b158(S(W[672]), S(W[673]), S(W[659]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[96], Vs({ N(0.5f), N(0.8f), js_arr(Vs({ N(0.5f), N(0.8f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[97], Vs({ N(0.45f), N(0.5f), N(0.12f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.4f), js_objlit(KT[98], Vs({ N(0.06f), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(2.1f), LIE_877, js_objlit(KT[99], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.7f), LIE_877, js_objlit(KT[100], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), N(0.35f), N((-0.05f)) }), 5) }), 3), js_arr(Vs({ N(5.3f), LIE_877, js_objlit(KT[99], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3) }), 6), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.1f), N(5.3f) }), 2) }), 1));
(void)b158(S(W[674]), S(W[675]), S(W[659]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[101], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.12f)), N(0.15f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[102], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.25f)), N(0.3f), N(0.9f) }), 6) }), 2) }), 2), js_objlit(KT[103], Vs({ N((float)(1)) }), 1));
DOWN_878 = js_objlit(KT[104], Vs({ N(0.6f), N(0.55f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N((-0.3f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
LAND_879 = js_objlit(KT[104], Vs({ N(0.64f), N(0.45f), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N((-0.25f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
(void)b158(S(W[677]), S(W[678]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_878 }), 2), js_arr(Vs({ N(0.44f), UP_875, js_objlit(KT[105], Vs({ N((float)(1)), N((float)(1)), N(0.6f) }), 3) }), 3), js_arr(Vs({ N(0.78f), UP_875, js_objlit(KT[106], Vs({ N(0.85f), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), N((float)(1)), N(0.6f) }), 5) }), 3), js_arr(Vs({ N(1.12f), js_objlit(KT[107], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.26f), LAND_879 }), 2), js_arr(Vs({ N(1.6f) }), 1) }), 7), UNDEF);
(void)b158(S(W[679]), S(W[680]), S(W[678]), part67(), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
TUCK_880 = js_objlit(KT[113], Vs({ N(0.52f), N(0.75f), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)), N((float)(1)) }), 9);
(void)b158(S(W[681]), S(W[682]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[114], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_878, js_objlit(KT[114], Vs({ N(0.19f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_875, js_objlit(KT[115], Vs({ N((float)(1)), N(0.2f), N((-0.05f)), N((float)(1)), N((float)(1)), N((-0.15f)) }), 6) }), 3), js_arr(Vs({ N(0.7f), TUCK_880, js_objlit(KT[116], Vs({ N(0.2f), N((-0.36f)) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_880, js_objlit(KT[116], Vs({ N(0.2f), N((-0.76f)) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[117], Vs({ N(0.2f), N((-0.97f)), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_879, js_objlit(KT[116], Vs({ N(0.2f), N((float)((-1))) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_989 = js_objlit(nullptr, nullptr, 0); js_put(t_989, W[81], N(0.1f)); js_put(t_989, W[656], N((float)((-1)))); js_assign(t_989, UP_875); js_put(t_989, W[104], N(0.5f)); t_989; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[118], Vs({ N((float)((-1))) }), 1) }), 2) }), 9), UNDEF);
(void)b158(S(W[683]), S(W[684]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[114], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_878, js_objlit(KT[114], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_875, js_objlit(KT[119], Vs({ N((float)(1)), N(0.2f), N(0.06f), N((float)(1)), N((float)(1)) }), 5) }), 3), js_arr(Vs({ N(0.7f), TUCK_880, js_objlit(KT[116], Vs({ N(0.2f), N(0.36f) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_880, js_objlit(KT[116], Vs({ N(0.2f), N(0.76f) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[117], Vs({ N(0.2f), N(0.98f), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_879, js_objlit(KT[116], Vs({ N(0.2f), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_990 = js_objlit(nullptr, nullptr, 0); js_put(t_990, W[81], N(0.1f)); js_put(t_990, W[656], N((float)(1))); js_assign(t_990, UP_875); js_put(t_990, W[104], N(0.5f)); t_990; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[118], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
WHEEL_881 = js_objlit(KT[120], Vs({ N((float)(1)), N(0.9f), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b158(S(W[685]), S(W[686]), S(W[678]), b160(N(2.1f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[121], Vs({ N((-0.55f)) }), 1) }), 2), js_arr(Vs({ N(0.35f), UP_875, js_objlit(KT[122], Vs({ N((-0.6f)), js_arr(Vs({ N(0.3f), N(0.12f), N((float)(0)) }), 3), N((-0.08f)) }), 3) }), 3), js_arr(Vs({ N(0.55f), WHEEL_881, js_objlit(KT[123], Vs({ N((-0.42f)), N(0.1f) }), 2) }), 3), js_arr(Vs({ N(1.35f), WHEEL_881, js_objlit(KT[123], Vs({ N(0.42f), N(0.9f) }), 2) }), 3), js_arr(Vs({ N(1.6f), UP_875, js_objlit(KT[124], Vs({ N(0.55f), N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.05f), js_objlit(KT[123], Vs({ N(0.55f), N((float)(1)) }), 2) }), 2) }), 6), js_objlit(KT[125], Vs({ N((float)(1)) }), 1)), UNDEF);
HAND_882 = js_objlit(KT[126], Vs({ N((float)(1)), N(0.98f), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), N(0.5f) }), 5);
(void)b158(S(W[200]), S(W[687]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), UP_875, js_objlit(KT[127], Vs({ N(0.1f), js_arr(Vs({ N(0.3f), N(0.1f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.95f), HAND_882, js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.1f), N(0.2f) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.4f), HAND_882, js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.9f), HAND_882, js_objlit(KT[129], Vs({ js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), N(0.51f) }), 3) }), 3), js_arr(Vs({ N(2.4f), HAND_882, js_objlit(KT[129], Vs({ js_arr(Vs({ N(0.05f), N(0.02f), N(0.35f) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N((-0.35f)) }), 3), N(0.49f) }), 3) }), 3), js_arr(Vs({ N(2.9f), HAND_882, js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.5f), UP_875, js_objlit(KT[130], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N((float)(4)), js_objlit(KT[125], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
(void)b158(S(W[688]), S(W[689]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[131], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), UP_875, js_objlit(KT[132], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.55f), js_objlit(KT[110], Vs({ N(0.8f), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), N((float)(1)), N(0.7f) }), 7) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[107], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[131], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(1.24f), UP_875, js_objlit(KT[133], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(1.48f), TUCK_880, js_objlit(KT[118], Vs({ N((-0.35f)) }), 1) }), 3), js_arr(Vs({ N(1.86f), TUCK_880, js_objlit(KT[118], Vs({ N((-0.75f)) }), 1) }), 3), js_arr(Vs({ N(2.1f), js_objlit(KT[134], Vs({ N(0.95f), N((float)((-1))), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.24f), js_objlit(KT[135], Vs({ N(0.7f), N(0.2f), N((float)((-1))), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 5) }), 2) }), 10), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[221]), S(W[690]), S(W[678]), part73(), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[691]), S(W[692]), S(W[693]), part74(), UNDEF);
TOE_883 = js_objlit(KT[141], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), N((float)(2)), js_arr(Vs({ N(0.02f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b158(S(W[694]), S(W[695]), S(W[693]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[142], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.25f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.7f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), TOE_883, js_objlit(KT[114], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(2.3f), TOE_883, js_objlit(KT[114], Vs({ N((float)(4)) }), 1) }), 3), js_arr(Vs({ N(2.7f), js_objlit(KT[143], Vs({ N(0.9f), N((float)(4)), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(3.2f), js_objlit(KT[114], Vs({ N((float)(4)) }), 1) }), 2) }), 6), UNDEF);
HORSE_884 = js_objlit(KT[144], Vs({ N(0.66f), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), N(1.6f) }), 4);
(void)b158(S(W[696]), S(W[697]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FISTS_876 }), 2), js_arr(Vs({ N(0.4f), HORSE_884, FISTS_876 }), 3), js_arr(Vs({ N(0.6f), HORSE_884, js_objlit(KT[145], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.8f), HORSE_884, js_objlit(KT[146], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f) }), 4) }), 3), js_arr(Vs({ N(0.95f), HORSE_884, js_objlit(KT[147], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(1.2f), HORSE_884, js_objlit(KT[148], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)) }), 4) }), 3), js_arr(Vs({ N(1.55f), js_objlit(KT[142], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), N(0.6f) }), 6) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[149], Vs({ N(0.97f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.52f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.36f), N(0.05f) }), 3), N(0.6f), N(0.05f) }), 7) }), 2), js_arr(Vs({ N(2.25f), js_objlit(KT[92], Vs({ N(0.7f), N(0.25f), N(0.18f), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3) }), 5) }), 2), js_arr(Vs({ N(2.37f), js_objlit(KT[150], Vs({ N((float)(1)), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.5f) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.56f), js_objlit(KT[151], Vs({ N(0.85f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.12f), N(0.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.08f), N(0.86f), N(0.8f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N((-0.4f)) }), 3), N((-0.2f)), N(0.8f) }), 9) }), 2), js_arr(Vs({ N(2.9f), ({ V t_991 = js_objlit(nullptr, nullptr, 0); js_put(t_991, W[123], N(0.85f)); js_put(t_991, W[81], N(0.15f)); js_put(t_991, W[645], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_put(t_991, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.25f) }), 3)); js_assign(t_991, GUARD_874); t_991; }) }), 2), js_arr(Vs({ N(3.1f), HORSE_884, GUARD_874, js_objlit(KT[114], Vs({ N(0.1f) }), 1) }), 4), js_arr(Vs({ N(3.7f), js_objlit(KT[72], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.2f)), N(0.55f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.2f)), N(0.55f) }), 3) }), 2) }), 2), js_arr(Vs({ N(4.1f), js_objlit(KT[152], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.25f)), N(0.5f) }), 3), N(0.4f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(4.6f) }), 1) }), 16), UNDEF);
FRONT_885 = js_objlit(KT[153], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.36f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((-0.3f)) }), 3), N(0.17f) }), 4);
(void)b158(S(W[699]), S(W[700]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[154], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N(0.85f) }), 1), js_arr(Vs({ N(1.1f), FRONT_885, js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.12f), N((float)(0)), N(0.6f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.35f), FRONT_885, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)), N(0.6f) }), 4) }), 3), js_arr(Vs({ N(1.6f), FRONT_885, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)) }), 3) }), 3), js_arr(Vs({ N(1.75f), FRONT_885, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f), N(0.6f) }), 4) }), 3), js_arr(Vs({ N((float)(2)), FRONT_885, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f) }), 3) }), 3), js_arr(Vs({ N(2.25f), ({ V t_992 = js_objlit(nullptr, nullptr, 0); js_put(t_992, W[123], N(0.97f)); js_put(t_992, W[645], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_992, W[94], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_992, GUARD_874); js_put(t_992, W[81], N((float)(0))); t_992; }) }), 2), js_arr(Vs({ N(2.42f), js_objlit(KT[157], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.95f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3), N(0.8f) }), 8) }), 2), js_arr(Vs({ N(2.72f), js_objlit(KT[158], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.97f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.95f), ({ V t_993 = js_objlit(nullptr, nullptr, 0); js_put(t_993, W[123], N(0.97f)); js_put(t_993, W[645], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_993, W[94], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_993, GUARD_874); t_993; }) }), 2), js_arr(Vs({ N(3.2f), HORSE_884, js_objlit(KT[159], Vs({ js_arr(Vs({ N(0.2f), N(0.85f), N(0.3f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.4f), HORSE_884, js_objlit(KT[160], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.8f) }), 5) }), 3), js_arr(Vs({ N(3.8f), HORSE_884, js_objlit(KT[161], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(4.2f) }), 1), js_arr(Vs({ N(4.6f), js_objlit(KT[154], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N((float)(5)) }), 1) }), 18), UNDEF);
(void)b158(S(W[701]), S(W[702]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_874, js_objlit(KT[162], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.14f), GUARD_874, js_objlit(KT[163], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N(0.35f) }), 6) }), 3), js_arr(Vs({ N(0.32f), GUARD_874, js_objlit(KT[162], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.46f), GUARD_874, js_objlit(KT[164], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N((-0.5f)), N(0.4f) }), 7) }), 3), js_arr(Vs({ N(0.66f), GUARD_874, js_objlit(KT[165], Vs({ N(0.74f), N(0.1f), N((-0.12f)), N((-0.25f)), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(0.86f), GUARD_874, js_objlit(KT[165], Vs({ N(0.74f), N(0.1f), N(0.12f), N(0.25f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(1.02f), GUARD_874, js_objlit(KT[164], Vs({ N(0.95f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.1f), N(0.8f), N(0.45f) }), 3), N((-0.5f)), N(0.5f) }), 7) }), 3), js_arr(Vs({ N(1.3f), GUARD_874, js_objlit(KT[162], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3) }), 8), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[703]), S(W[704]), S(W[651]), js_mcall(b160(N((float)(1)), part79(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[166], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[705]), S(W[706]), S(W[651]), js_mcall(b160(N(0.42f), part80(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.84f), js_objlit(KT[169], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[707]), S(W[708]), S(W[651]), js_mcall(b160(N(0.4f), part81(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[171], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
RB_886 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b158(S(W[709]), S(W[454]), S(W[651]), js_mcall(b160(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_886, js_objlit(KT[173], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_886, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_886, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_886, js_objlit(KT[174], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_886, js_objlit(KT[174], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_886, js_objlit(KT[173], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
G1_887 = js_objlit(KT[175], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b158(S(W[710]), S(W[711]), S(W[651]), b160(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_887, js_objlit(KT[176], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_887, js_objlit(KT[177], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_887, js_objlit(KT[177], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_887, js_objlit(KT[176], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_887, js_objlit(KT[176], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_887, js_objlit(KT[177], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_887, js_objlit(KT[177], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_887, js_objlit(KT[176], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[178], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[179], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[180], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[114], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[712]), S(W[713]), S(W[651]), js_mcall(b160(N((float)(1)), part84(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[107], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[714]), S(W[715]), S(W[651]), js_mcall(b160(N(0.5f), part85(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[182], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[716]), S(W[717]), S(W[651]), js_mcall(js_mcall(b160(N(0.27f), part86(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[184], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[248], M_map, 1, Vs({ js_fn(w162, nullptr, 0) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
CRAB_888 = js_objlit(KT[185], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_889 = js_objlit(KT[186], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b158(S(W[718]), S(W[719]), S(W[651]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[187], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[107], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[188], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[189], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_888, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_888, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_888, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_888, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[191], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_889, js_objlit(KT[192], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_889, js_objlit(KT[193], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_889, js_objlit(KT[192], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_889, js_objlit(KT[194], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_889, js_objlit(KT[194], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[195], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[196], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[196], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[114], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_890 = js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b158(S(W[720]), S(W[721]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_874, js_objlit(KT[197], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_874, js_objlit(KT[198], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[199], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[200], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[201], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_874, js_objlit(KT[162], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_874, js_objlit(KT[197], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b158(S(W[293]), S(W[722]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[202], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[203], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[204], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[205], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[206], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_996 = js_objlit(nullptr, nullptr, 0); js_put(t_996, W[298], N(0.42f)); js_put(t_996, W[81], N(0.2f)); js_put(t_996, W[123], N(0.82f)); js_put(t_996, W[645], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_996, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_996, GUARD_874); t_996; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_997 = js_objlit(nullptr, nullptr, 0); js_put(t_997, W[298], N(0.45f)); js_put(t_997, W[81], N(0.2f)); js_put(t_997, W[123], N(0.7f)); js_put(t_997, W[645], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_997, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_997, GUARD_874); t_997; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[202], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[202], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b158(S(W[723]), S(W[724]), S(W[698]), js_mcall(b160(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_884, FISTS_876 }), 3), js_arr(Vs({ N(0.2f), HORSE_884, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_884, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_884, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_884, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_884, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_884, FISTS_876 }), 3) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[725]), S(W[726]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_878, js_objlit(KT[207], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_875, js_objlit(KT[208], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[209], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[209], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[210], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_879, js_objlit(KT[211], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_998 = js_objlit(nullptr, nullptr, 0); js_put(t_998, W[647], N((float)(1))); js_put(t_998, W[298], N(0.45f)); js_assign(t_998, UP_875); js_put(t_998, W[104], N(0.5f)); t_998; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[211], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[211], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b158(S(W[727]), S(W[728]), S(W[678]), part92(), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[729]), S(W[730]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_878 }), 2), js_arr(Vs({ N(0.42f), UP_875, js_objlit(KT[132], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_875, js_objlit(KT[212], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[213], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_999 = js_objlit(nullptr, nullptr, 0); js_put(t_999, W[123], N(0.04f)); js_put(t_999, W[645], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_999, W[94], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_999, UP_875); js_put(t_999, W[104], N(0.5f)); t_999; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_1000 = js_objlit(nullptr, nullptr, 0); js_put(t_1000, W[123], N(0.04f)); js_put(t_1000, W[645], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1000, W[94], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1000, UP_875); js_put(t_1000, W[104], N(0.5f)); t_1000; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[214], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b158(S(W[731]), S(W[732]), S(W[659]), part94(), js_objlit(KT[86], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b158(S(W[733]), S(W[734]), S(W[659]), part95(), js_objlit(KT[86], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b158(S(W[735]), S(W[736]), S(W[659]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_1001 = js_objlit(nullptr, nullptr, 0); js_put(t_1001, W[123], N(0.84f)); js_assign(t_1001, W2_890); js_put(t_1001, W[643], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1001, W[644], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_1001; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[219], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[220], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_1002 = js_objlit(nullptr, nullptr, 0); js_put(t_1002, W[123], N(0.84f)); js_assign(t_1002, W2_890); js_put(t_1002, W[643], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1002, W[644], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1002, W[104], N(0.5f)); t_1002; }) }), 2) }), 4), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[737]), S(W[383]), S(W[659]), part97(), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[738]), S(W[739]), S(W[659]), part98(), js_objlit(KT[103], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[463]), S(W[740]), S(W[651]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_890, js_objlit(KT[228], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_890, js_objlit(KT[229], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_890, js_objlit(KT[228], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
GTR_891 = ({ V t_1003 = js_objlit(nullptr, nullptr, 0); js_put(t_1003, W[643], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_1003, W2_890); js_put(t_1003, W[94], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_1003; });
(void)b158(S(W[741]), S(W[742]), S(W[651]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_891, js_objlit(KT[230], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_891, js_objlit(KT[230], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_891, js_objlit(KT[231], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_891, js_objlit(KT[231], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_891, js_objlit(KT[232], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_891, js_objlit(KT[231], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_891, js_objlit(KT[230], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[743]), S(W[744]), S(W[651]), part101(), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[745]), S(W[746]), S(W[651]), js_mcall(b160(N(0.9f), part102(), UNDEF), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[236], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
FLAT_892 = js_objlit(KT[237], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b158(S(W[747]), S(W[748]), S(W[651]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_892, js_objlit(KT[238], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_892, js_objlit(KT[239], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_892, js_objlit(KT[240], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_892, js_objlit(KT[241], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_892, js_objlit(KT[238], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_892, js_objlit(KT[242], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_892, js_objlit(KT[240], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_892, js_objlit(KT[243], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_892, js_objlit(KT[238], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[244], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[121], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[121], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_893 = js_objlit(KT[245], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b158(S(W[749]), S(W[750]), S(W[651]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[131], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[246], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_893, js_objlit(KT[247], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_893, js_objlit(KT[247], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[248], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[92], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_1004 = js_objlit(nullptr, nullptr, 0); js_put(t_1004, W[81], N((float)(3))); js_put(t_1004, W[643], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1004, W[644], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1004, W[642], N((-0.14f))); js_assign(t_1004, W2_890); t_1004; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_1005 = js_objlit(nullptr, nullptr, 0); js_put(t_1005, W[81], N((float)(3))); js_put(t_1005, W[643], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1005, W[644], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1005, W[642], N((-0.14f))); js_assign(t_1005, W2_890); t_1005; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[114], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_894 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[756], js_objlit(KT[249], Vs({ STAND_868, M_870, js_fn(w170, nullptr, 0), dance_895, flip_871 }), 5), &C[596]);

}
/* mix, avatar-body.js:6 */
static float b176(float a_1071, float b_1072, float k_1073) {
return (a_1071 + ((b_1072 - a_1071) * k_1073));
}
static V w176(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b176((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b185(V av_1090) {
V b_1091 = get(av_1090, W[310], &C[597]); (void)b_1091;
V tall_1092 = get(b_1091, W[25], &C[598]); (void)tall_1092;
bool woman_1093 = eq(get(b_1091, W[308], &C[599]), N((float)(1))); (void)woman_1093;
float broad_1094 = b176(0.72f, 1.34f, num(get(b_1091, W[26], &C[600]))); (void)broad_1094;
float leg_1095 = ((float)(3) * b176(0.5f, 1.42f, num(tall_1092))); (void)leg_1095;
float torso_1096 = ((float)(2) * b176(0.74f, 1.24f, num(tall_1092))); (void)torso_1096;
float head_1097 = b176(1.08f, 1.5f, num(get(get(av_1090, W[197], &C[601]), W[24], &C[602]))); (void)head_1097;
return js_objlit(KT[250], Vs({ B(woman_1093), N(broad_1094), N(leg_1095), N(torso_1096), N(head_1097), N(mx((2.62f * b176(0.72f, 1.26f, num(tall_1092))), ((head_1097 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_1093) ? 0.68f : 0.84f) * broad_1094)), N((((woman_1093) ? 0.4f : 0.34f) * broad_1094)), N(0.24f), ((woman_1093) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_1094), N(b176(0.86f, 1.16f, num(get(b_1091, W[26], &C[603])))) }), 13);
return UNDEF;
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b179(V a_1078, V b_1079) {
return js_arr(Vs({ N((num(idx(a_1078, 0)) - num(idx(b_1079, 0)))), N((num(idx(a_1078, 1)) - num(idx(b_1079, 1)))), N((num(idx(a_1078, 2)) - num(idx(b_1079, 2)))) }), 3);
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b181(V a_1082) {
return hyp(num(idx(a_1082, 0)), num(idx(a_1082, 1)), num(idx(a_1082, 2)));
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b182(V a_1083, V or_1084) {
if (or_1084.t == T_UNDEF) or_1084 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_1085 = b181(a_1083); (void)l_1085;
return (((l_1085 < 0.00001f)) ? or_1084 : js_arr(Vs({ N((num(idx(a_1083, 0)) / l_1085)), N((num(idx(a_1083, 1)) / l_1085)), N((num(idx(a_1083, 2)) / l_1085)) }), 3));
return UNDEF;
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b178(V a_1075, V b_1076, float k_1077) {
return js_arr(Vs({ js_add(idx(a_1075, 0), (num(idx(b_1076, 0)) * k_1077)), js_add(idx(a_1075, 1), (num(idx(b_1076, 1)) * k_1077)), js_add(idx(a_1075, 2), (num(idx(b_1076, 2)) * k_1077)) }), 3);
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b180(V a_1080, V b_1081) {
return (((num(idx(a_1080, 0)) * num(idx(b_1081, 0))) + (num(idx(a_1080, 1)) * num(idx(b_1081, 1)))) + (num(idx(a_1080, 2)) * num(idx(b_1081, 2))));
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b183(V a_1086, V b_1087) {
return js_arr(Vs({ N(((num(idx(a_1086, 1)) * num(idx(b_1087, 2))) - (num(idx(a_1086, 2)) * num(idx(b_1087, 1))))), N(((num(idx(a_1086, 2)) * num(idx(b_1087, 0))) - (num(idx(a_1086, 0)) * num(idx(b_1087, 2))))), N(((num(idx(a_1086, 0)) * num(idx(b_1087, 1))) - (num(idx(a_1086, 1)) * num(idx(b_1087, 0))))) }), 3);
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b187(V a_1099, V t_1100, float l_1101, V pole_1102) {
V v_1103 = b179(t_1100, a_1099); (void)v_1103;
float d_1104 = b181(v_1103); (void)d_1104;
if (((d_1104 > (1.995f * l_1101)))) { v_1103 = b182(v_1103, UNDEF);
t_1100 = b178(a_1099, v_1103, (1.995f * l_1101));
d_1104 = (1.995f * l_1101); }
v_1103 = b182(v_1103, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_1105 = b178(pole_1102, v_1103, (-b180(pole_1102, v_1103))); (void)p_1105;
p_1105 = b182(p_1105, b182(b183(v_1103, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b178(b178(a_1099, v_1103, (d_1104 / (float)(2))), p_1105, sqrtf(mx((float)(0), ((l_1101 * l_1101) - ((d_1104 * d_1104) / (float)(4)))))), t_1100 }), 2);
return UNDEF;
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b175(float v_1068, float a_1069, float b_1070) {
return (((v_1068 < a_1069)) ? a_1069 : (((v_1068 > b_1070)) ? b_1070 : v_1068));
}
static V w175(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b175((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b189(V i_1152, V D_1153) {
return ((eq(i_1152, HEAD_1023)) ? N((num(get(D_1153, W[463], &C[647])) * 1.02f)) : ((eq(i_1152, HIP_1021)) ? N(0.42f) : ((eq(i_1152, CHEST_1022)) ? N(0.5f) : (((eq(i_1152, HL_1028)) || (eq(i_1152, HR_1029))) ? N(0.24f) : (((eq(i_1152, FL_1034)) || (eq(i_1152, FR_1035))) ? get(D_1153, W[763], &C[648]) : N((((eq(i_1152, SL_1024)) || (eq(i_1152, SR_1025))) ? 0.32f : 0.2f)))))));
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b188(V P_1106, V D_1107) {
V hip_1108 = js_arr(Vs({ N((num(get(P_1106, W[278], &C[604])) * num(get(D_1107, W[758], &C[605])))), js_add((num(get(P_1106, W[123], &C[606])) * num(get(D_1107, W[758], &C[607]))), get(D_1107, W[763], &C[608])), N((num(get(P_1106, W[655], &C[609])) * num(get(D_1107, W[758], &C[610])))) }), 3); (void)hip_1108;
float cb_1109 = cosf(num(get(P_1106, W[642], &C[611]))); (void)cb_1109;
float sb_1110 = sinf(num(get(P_1106, W[642], &C[612]))); (void)sb_1110;
float cs_1111 = cosf(num(get(P_1106, W[308], &C[613]))); (void)cs_1111;
float ss_1112 = sinf(num(get(P_1106, W[308], &C[614]))); (void)ss_1112;
V up_1113 = js_arr(Vs({ N(ss_1112), N((cs_1111 * cb_1109)), N((cs_1111 * sb_1110)) }), 3); (void)up_1113;
V r_1114 = js_arr(Vs({ N(cosf(num(get(P_1106, W[87], &C[615])))), N((float)(0)), N((-sinf(num(get(P_1106, W[87], &C[616]))))) }), 3); (void)r_1114;
r_1114 = b182(b178(r_1114, up_1113, (-b180(r_1114, up_1113))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_1115 = b183(r_1114, up_1113); (void)f_1115;
V chest_1116 = b178(hip_1108, up_1113, num(get(D_1107, W[759], &C[617]))); (void)chest_1116;
V q_1117 = js_newarr(N((float)(16))); (void)q_1117;
V t_1414 = get(P_1106, W[295], &C[618]); V nod_1118 = idx(t_1414, 0); (void)nod_1118; V tilt_1119 = idx(t_1414, 1); (void)tilt_1119; V turn_1120 = idx(t_1414, 2); (void)turn_1120;
V hu_1121 = ({ auto a_1415 = b178(up_1113, f_1115, tanf(b175(num(nod_1118), (-1.2f), 1.2f))); auto a_1416 = r_1114; auto a_1417 = tanf(b175(num(tilt_1119), (-1.2f), 1.2f)); b178(a_1415, a_1416, a_1417); }); (void)hu_1121;
hu_1121 = b182(hu_1121, UNDEF);
V hf_1122 = b178(f_1115, r_1114, tanf(b175(num(turn_1120), (-1.3f), 1.3f))); (void)hf_1122;
hf_1122 = b182(b178(hf_1122, hu_1121, (-b180(hf_1122, hu_1121))), f_1115);
setidx(q_1117, HIP_1021, hip_1108);
setidx(q_1117, CHEST_1022, chest_1116);
setidx(q_1117, HEAD_1023, b178(chest_1116, hu_1121, num(js_add(get(D_1107, W[186], &C[619]), get(D_1107, W[463], &C[620])))));
setidx(q_1117, NOSE_1036, b178(idx(q_1117, HEAD_1023), hf_1122, num(get(D_1107, W[463], &C[621]))));
{ V l_1418 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_1418.t != T_OBJ || l_1418.o->kind != K_ARR) js_bad("for of"); else for (int i_1419 = 0; i_1419 < l_1418.o->n; i_1419++) { V m_1135 = l_1418.o->v[i_1419]; (void)m_1135; { int s_1136 = (tru(m_1135) ? 1 : (-1)); (void)s_1136;
V a_1137 = (tru(m_1135) ? get(P_1106, W[644], &C[622]) : get(P_1106, W[643], &C[623])); (void)a_1137;
V g_1138 = (tru(m_1135) ? get(P_1106, W[94], &C[624]) : get(P_1106, W[645], &C[625])); (void)g_1138;
V sh_1139 = b178(b178(chest_1116, up_1113, (-0.24f)), r_1114, ((float)(s_1136) * num(get(D_1107, W[761], &C[626])))); (void)sh_1139;
V hj_1140 = b178(hip_1108, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_1136) * num(get(D_1107, W[762], &C[627])))); (void)hj_1140;
V pole_1141 = b178(b178(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1115, (-0.7f)), r_1114, ((float)(s_1136) * 0.7f)); (void)pole_1141;
({ V t_1421 = pole_1141; auto t_1422 = 1; auto t_1423 = (num(idx(t_1421, t_1422)) - 0.25f); setidx(t_1421, t_1422, val(t_1423)); (void)0; });
V t_1424 = b187(sh_1139, b178(b178(b178(sh_1139, r_1114, (((float)(s_1136) * num(idx(a_1137, 0))) * num(get(D_1107, W[760], &C[628])))), up_1113, (num(idx(a_1137, 1)) * num(get(D_1107, W[760], &C[629])))), f_1115, (num(idx(a_1137, 2)) * num(get(D_1107, W[760], &C[630])))), (num(get(D_1107, W[760], &C[631])) / (float)(2)), pole_1141); V e_1142 = idx(t_1424, 0); (void)e_1142; V h_1143 = idx(t_1424, 1); (void)h_1143;
V t_1425 = b187(hj_1140, js_arr(Vs({ N(((float)(s_1136) * ((num(idx(g_1138, 0)) * num(get(D_1107, W[758], &C[632]))) + (float)((((num(idx(g_1138, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_1138, 1)) * num(get(D_1107, W[758], &C[633]))), get(D_1107, W[763], &C[634])), N((num(idx(g_1138, 2)) * num(get(D_1107, W[758], &C[635])))) }), 3), (num(get(D_1107, W[758], &C[636])) / (float)(2)), js_arr(Vs({ N(((float)(s_1136) * num(js_add(0.22f, get(P_1106, W[646], &C[637]))))), N((float)(0)), N((float)(1)) }), 3)); V k_1144 = idx(t_1425, 0); (void)k_1144; V a2_1145 = idx(t_1425, 1); (void)a2_1145;
setidx(q_1117, js_add(SL_1024, m_1135), sh_1139);
setidx(q_1117, js_add(EL_1026, m_1135), e_1142);
setidx(q_1117, js_add(HL_1028, m_1135), h_1143);
setidx(q_1117, js_add(PL_1030, m_1135), hj_1140);
setidx(q_1117, js_add(KL_1032, m_1135), k_1144);
setidx(q_1117, js_add(FL_1034, m_1135), a2_1145); } } }
V c_1123 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_1107, W[763], &C[638]), (num(get(D_1107, W[758], &C[639])) * num(get(P_1106, W[123], &C[640])))), (0.3f * num(get(D_1107, W[759], &C[641])))), N((float)(0)) }), 3); (void)c_1123;
float ap_1124 = (num(get(P_1106, W[656], &C[642])) * TAU_1008); (void)ap_1124;
float ao_1125 = (num(get(P_1106, W[647], &C[643])) * TAU_1008); (void)ao_1125;
float ay_1126 = (num(get(P_1106, W[81], &C[644])) * TAU_1008); (void)ay_1126;
float cp_1127 = cosf(ap_1124); (void)cp_1127;
float sp_1128 = sinf(ap_1124); (void)sp_1128;
float co_1129 = cosf(ao_1125); (void)co_1129;
float so_1130 = sinf(ao_1125); (void)so_1130;
float cy_1131 = cosf(ay_1126); (void)cy_1131;
float sy_1132 = sinf(ay_1126); (void)sy_1132;
float low_1133 = 1000000000.f; (void)low_1133;
float reach_1134 = 1000000000.f; (void)reach_1134;
{ int i_1146 = 0; (void)i_1146; for (; ((i_1146 < 16)); i_1146++) { V t_1426 = idx(q_1117, i_1146); V x_1147 = idx(t_1426, 0); (void)x_1147; V y_1148 = idx(t_1426, 1); (void)y_1148; V z_1149 = idx(t_1426, 2); (void)z_1149;
y_1148 = val((num(y_1148) - num(idx(c_1123, 1))));
{ auto t_1427 = ((num(y_1148) * cp_1127) - (num(z_1149) * sp_1128)); auto t_1428 = ((num(y_1148) * sp_1128) + (num(z_1149) * cp_1127)); y_1148 = val(t_1427); z_1149 = val(t_1428); }
{ auto t_1429 = ((num(x_1147) * co_1129) + (num(y_1148) * so_1130)); auto t_1430 = (((-num(x_1147)) * so_1130) + (num(y_1148) * co_1129)); x_1147 = val(t_1429); y_1148 = val(t_1430); }
{ auto t_1431 = ((num(x_1147) * cy_1131) + (num(z_1149) * sy_1132)); auto t_1432 = (((-num(x_1147)) * sy_1132) + (num(z_1149) * cy_1131)); x_1147 = val(t_1431); z_1149 = val(t_1432); }
setidx(q_1117, i_1146, js_arr(Vs({ js_add(x_1147, ((num(get(P_1106, W[298], &C[645])) * num(get(D_1107, W[758], &C[646]))) * 1.2f)), js_add(y_1148, idx(c_1123, 1)), z_1149 }), 3));
if (((((eq(N((float)(i_1146)), HL_1028)) || (eq(N((float)(i_1146)), HR_1029))) || (eq(N((float)(i_1146)), EL_1026))) || (eq(N((float)(i_1146)), ER_1027)))) { reach_1134 = mn(reach_1134, (num(idx(idx(q_1117, i_1146), 1)) - num(b189(N((float)(i_1146)), D_1107)))); } else { if ((!eq(N((float)(i_1146)), NOSE_1036))) { low_1133 = mn(low_1133, (num(idx(idx(q_1117, i_1146), 1)) - num(b189(N((float)(i_1146)), D_1107)))); } } } }
low_1133 = mn(low_1133, b176(low_1133, reach_1134, num(get(P_1106, W[263], &C[649]))));
{ V l_1433 = js_arr(Vs({ EL_1026, ER_1027, HL_1028, HR_1029 }), 4); if (l_1433.t != T_OBJ || l_1433.o->kind != K_ARR) js_bad("for of"); else for (int i_1434 = 0; i_1434 < l_1433.o->n; i_1434++) { V i_1150 = l_1433.o->v[i_1434]; (void)i_1150; { setidx(idx(q_1117, i_1150), 1, val(mx(num(idx(idx(q_1117, i_1150), 1)), num(js_add(low_1133, b189(i_1150, D_1107)))))); } } }
{ V l_1436 = q_1117; if (l_1436.t != T_OBJ || l_1436.o->kind != K_ARR) js_bad("for of"); else for (int i_1437 = 0; i_1437 < l_1436.o->n; i_1437++) { V v_1151 = l_1436.o->v[i_1437]; (void)v_1151; { ({ V t_1439 = v_1151; auto t_1440 = 1; auto t_1441 = (num(idx(t_1439, t_1440)) - low_1133); setidx(t_1439, t_1440, val(t_1441)); (void)0; }); } } }
return q_1117;
return UNDEF;
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b192(V *E, V v_1160, V i_1161) {
return b176(num(idx(idx(E[0], E[1]), i_1161)), num(v_1160), num(E[2]));
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b191(V a_1155, V b_1156, V k_1157) {
V o_1158 = js_objlit(nullptr, nullptr, 0); (void)o_1158;
{ V l_1442 = js_keys(b_1156); for (int i_1443 = 0; i_1443 < l_1442.o->n; i_1443++) { V n_1159 = l_1442.o->v[i_1443]; (void)n_1159; { setidx(o_1158, n_1159, ((eq(S(js_typeof(idx(b_1156, n_1159))), S(W[649]))) ? N(b176(num(idx(a_1155, n_1159)), num(idx(b_1156, n_1159)), num(k_1157))) : ((({ V t_1444 = idx(b_1156, n_1159); t_1444.t == T_OBJ && t_1444.o->kind == K_ARR; })) ? js_mcall(idx(b_1156, n_1159), W[248], M_map, 1, Vs({ js_fn(w192, Vs({ a_1155, n_1159, k_1157 }), 3) })) : idx(b_1156, n_1159)))); } } }
return o_1158;
return UNDEF;
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b177(float k_1074) {
return ((k_1074 * k_1074) * ((float)(3) - ((float)(2) * k_1074)));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b190(V q_1154) {
return (num(js_add(idx(idx(q_1154, HIP_1021), 1), idx(idx(q_1154, CHEST_1022), 1))) / (float)(2));
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b193(V M_1162, float t_1163, V D_1164, V carry_1165) {
V K_1166 = get(M_1162, W[653], &C[650]); (void)K_1166;
V end_1167 = get(idx(K_1166, (js_len(K_1166) - (float)(1))), W[203], &C[651]); (void)end_1167;
int i_1168 = 0; (void)i_1168;
while (((((float)(i_1168) < (js_len(K_1166) - (float)(2)))) && ((num(get(idx(K_1166, (i_1168 + 1)), W[203], &C[652])) <= t_1163)))) { (void)i_1168++; }
V a_1169 = idx(K_1166, i_1168); (void)a_1169;
V b_1170 = ({ auto t_1445 = idx(K_1166, (i_1168 + 1)); tru(t_1445) ? t_1445 : a_1169; }); (void)b_1170;
float k_1171 = b175(((t_1163 - num(get(a_1169, W[203], &C[653]))) / mx(0.0001f, (num(get(b_1170, W[203], &C[654])) - num(get(a_1169, W[203], &C[655]))))), (float)(0), (float)(1)); (void)k_1171;
V P_1172 = b191(a_1169, b_1170, N((tru(get(a_1169, W[648], &C[656])) ? k_1171 : b177(k_1171)))); (void)P_1172;
if ((tru(carry_1165) && (eq(get(M_1162, W[312], &C[657]), S(W[657]))))) { set(P_1172, W[644], js_arr(Vs({ js_add(idx(get(P_1172, W[644], &C[658]), 0), 0.24f), js_add(idx(get(P_1172, W[644], &C[659]), 1), 0.6f), js_add(idx(get(P_1172, W[644], &C[660]), 2), 0.42f) }), 3), &C[661]);
if (((num(carry_1165) > (float)(1)))) { set(P_1172, W[644], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[662]);
set(P_1172, W[643], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[663]); } }
V q_1173 = b188(P_1172, D_1164); (void)q_1173;
if (tru(get(a_1169, W[300], &C[664]))) { int i0_1174 = i_1168; (void)i0_1174;
int i1_1175 = (i_1168 + 1); (void)i1_1175;
while ((((i0_1174 > 0)) && tru(get(idx(K_1166, (i0_1174 - 1)), W[300], &C[665])))) { (void)i0_1174--; }
while (((((float)(i1_1175) < (js_len(K_1166) - (float)(1)))) && tru(get(idx(K_1166, i1_1175), W[300], &C[666])))) { (void)i1_1175++; }
V t0_1176 = get(idx(K_1166, i0_1174), W[203], &C[667]); (void)t0_1176;
V t1_1177 = get(idx(K_1166, i1_1175), W[203], &C[668]); (void)t1_1177;
float u_1178 = ((t_1163 - num(t0_1176)) / (num(t1_1177) - num(t0_1176))); (void)u_1178;
float y0_1179 = b190(b188(idx(K_1166, i0_1174), D_1164)); (void)y0_1179;
float y1_1180 = b190(b188(idx(K_1166, i1_1175), D_1164)); (void)y1_1180;
float y_1181 = ((b176(y0_1179, y1_1180, u_1178) + ((((float)(G_1009) / (float)(2)) * (t_1163 - num(t0_1176))) * (num(t1_1177) - t_1163))) - b190(q_1173)); (void)y_1181;
{ V l_1446 = q_1173; if (l_1446.t != T_OBJ || l_1446.o->kind != K_ARR) js_bad("for of"); else for (int i_1447 = 0; i_1447 < l_1446.o->n; i_1447++) { V v_1182 = l_1446.o->v[i_1447]; (void)v_1182; { ({ V t_1449 = v_1182; auto t_1450 = 1; auto t_1451 = js_add(idx(t_1449, t_1450), y_1181); setidx(t_1449, t_1450, t_1451); (void)0; }); } } } }
return js_objlit(KT[251], Vs({ q_1173, P_1172, B((t_1163 >= num(end_1167))) }), 3);
return UNDEF;
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b194(V D_1183) {
return js_arr(Vs({ js_arr(Vs({ HIP_1021, CHEST_1022, get(D_1183, W[759], &C[674]) }), 3), js_arr(Vs({ CHEST_1022, HEAD_1023, js_add(get(D_1183, W[186], &C[675]), get(D_1183, W[463], &C[676])) }), 3), js_arr(Vs({ HEAD_1023, NOSE_1036, get(D_1183, W[463], &C[677]) }), 3), js_arr(Vs({ SL_1024, SR_1025, N(((float)(2) * num(get(D_1183, W[761], &C[678])))) }), 3), js_arr(Vs({ CHEST_1022, SL_1024, N(hyp(0.24f, num(get(D_1183, W[761], &C[679])))) }), 3), js_arr(Vs({ CHEST_1022, SR_1025, N(hyp(0.24f, num(get(D_1183, W[761], &C[680])))) }), 3), js_arr(Vs({ PL_1030, PR_1031, N(((float)(2) * num(get(D_1183, W[762], &C[681])))) }), 3), js_arr(Vs({ HIP_1021, PL_1030, get(D_1183, W[762], &C[682]) }), 3), js_arr(Vs({ HIP_1021, PR_1031, get(D_1183, W[762], &C[683]) }), 3), js_arr(Vs({ CHEST_1022, PL_1030, N(hyp(num(get(D_1183, W[759], &C[684])), num(get(D_1183, W[762], &C[685])))) }), 3), js_arr(Vs({ CHEST_1022, PR_1031, N(hyp(num(get(D_1183, W[759], &C[686])), num(get(D_1183, W[762], &C[687])))) }), 3), js_arr(Vs({ HIP_1021, SL_1024, N(hyp((num(get(D_1183, W[759], &C[688])) - 0.24f), num(get(D_1183, W[761], &C[689])))) }), 3), js_arr(Vs({ HIP_1021, SR_1025, N(hyp((num(get(D_1183, W[759], &C[690])) - 0.24f), num(get(D_1183, W[761], &C[691])))) }), 3), js_arr(Vs({ SL_1024, EL_1026, N((num(get(D_1183, W[760], &C[692])) / (float)(2))) }), 3), js_arr(Vs({ SR_1025, ER_1027, N((num(get(D_1183, W[760], &C[693])) / (float)(2))) }), 3), js_arr(Vs({ EL_1026, HL_1028, N((num(get(D_1183, W[760], &C[694])) / (float)(2))) }), 3), js_arr(Vs({ ER_1027, HR_1029, N((num(get(D_1183, W[760], &C[695])) / (float)(2))) }), 3), js_arr(Vs({ PL_1030, KL_1032, N((num(get(D_1183, W[758], &C[696])) / (float)(2))) }), 3), js_arr(Vs({ PR_1031, KR_1033, N((num(get(D_1183, W[758], &C[697])) / (float)(2))) }), 3), js_arr(Vs({ KL_1032, FL_1034, N((num(get(D_1183, W[758], &C[698])) / (float)(2))) }), 3), js_arr(Vs({ KR_1033, FR_1035, N((num(get(D_1183, W[758], &C[699])) / (float)(2))) }), 3), js_arr(Vs({ SL_1024, HEAD_1023, N(hyp(num(js_add(js_add(get(D_1183, W[186], &C[700]), get(D_1183, W[463], &C[701])), 0.24f)), num(get(D_1183, W[761], &C[702])))) }), 3), js_arr(Vs({ SR_1025, HEAD_1023, N(hyp(num(js_add(js_add(get(D_1183, W[186], &C[703]), get(D_1183, W[463], &C[704])), 0.24f)), num(get(D_1183, W[761], &C[705])))) }), 3), js_arr(Vs({ CHEST_1022, NOSE_1036, N(hyp(num(js_add(get(D_1183, W[186], &C[706]), get(D_1183, W[463], &C[707]))), num(get(D_1183, W[463], &C[708])))) }), 3) }), 24);
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b195(V D_1184) {
return js_arr(Vs({ js_arr(Vs({ HL_1028, SL_1024, N(0.5f) }), 3), js_arr(Vs({ HR_1029, SR_1025, N(0.5f) }), 3), js_arr(Vs({ FL_1034, PL_1030, N((num(get(D_1184, W[758], &C[711])) * 0.8f)) }), 3), js_arr(Vs({ FR_1035, PR_1031, N((num(get(D_1184, W[758], &C[712])) * 0.8f)) }), 3), js_arr(Vs({ KL_1032, KR_1033, N(0.3f) }), 3), js_arr(Vs({ HEAD_1023, HIP_1021, N(((num(get(D_1184, W[759], &C[713])) * 0.9f) + (num(get(D_1184, W[463], &C[714])) * 0.5f))) }), 3), js_arr(Vs({ KL_1032, CHEST_1022, N((num(get(D_1184, W[759], &C[715])) * 1.1f)) }), 3), js_arr(Vs({ KR_1033, CHEST_1022, N((num(get(D_1184, W[759], &C[716])) * 1.1f)) }), 3), js_arr(Vs({ HL_1028, HEAD_1023, js_add(get(D_1184, W[463], &C[717]), 0.2f) }), 3), js_arr(Vs({ HR_1029, HEAD_1023, js_add(get(D_1184, W[463], &C[718]), 0.2f) }), 3), js_arr(Vs({ NOSE_1036, HIP_1021, N((num(get(D_1184, W[759], &C[719])) * 0.7f)) }), 3) }), 11);
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b197(V *E, V a_1187) {
V D_1188 = get(E[0], W[770], &C[669]); (void)D_1188;
set(E[0], W[769], a_1187, &C[670]);
set(E[0], W[770], b185(a_1187), &C[671]);
if ((tru(get(E[0], W[766], &C[672])) && (!eq(js_json(D_1188), js_json(get(E[0], W[770], &C[673])))))) { set(E[0], W[780], b194(get(E[0], W[770], &C[709])), &C[710]);
set(E[0], W[28], b195(get(E[0], W[770], &C[720])), &C[721]); }
(void)js_mcall(E[0], W[781], M_none, 0, nullptr);
return UNDEF;
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b199(V v_1191) {
return ({ V t_1452 = js_arr(nullptr, 0); js_push_all(t_1452, v_1191); t_1452; });
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b198(V *E, V M_1189, V then_1190) {
set(E[0], W[297], (tru(get(E[0], W[766], &C[723])) ? js_mcall(get(E[0], W[766], &C[724]), W[248], M_map, 1, Vs({ js_fn(w199, nullptr, 0) })) : NUL_()), &C[725]);
set(E[0], W[772], val((tru(get(E[0], W[297], &C[726])) ? 0 : 1)), &C[727]);
set(E[0], W[43], M_1189, &C[728]);
set(E[0], W[203], val(0), &C[729]);
set(E[0], W[776], ({ auto t_1453 = then_1190; tru(t_1453) ? t_1453 : NUL_(); }), &C[730]);
if ((tru(get(E[0], W[676], &C[731])) && !tru(get(E[0], W[771], &C[732])))) { set(E[0], W[681], ({ auto t_1454 = get(E[0], W[681], &C[733]); tru(t_1454) ? t_1454 : N(0.001f); }), &C[734]); }
return UNDEF;
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b201(V *E, V s_1195, V i_1196) {
V o_1197 = idx(E[0], i_1196); (void)o_1197;
V keep_1198 = ({ auto t_1455 = ({ auto t_1456 = o_1197; tru(t_1456) ? B(eq(get(o_1197, W[295], &C[742]), get(s_1195, W[295], &C[743]))) : t_1456; }); tru(t_1455) ? B(eq(get(o_1197, W[172], &C[744]), get(s_1195, W[172], &C[745]))) : t_1455; }); (void)keep_1198;
return ({ V t_1457 = js_objlit(nullptr, nullptr, 0); js_assign(t_1457, s_1195); js_put(t_1457, W[656], (tru(keep_1198) ? get(o_1197, W[656], &C[746]) : NUL_())); js_put(t_1457, W[785], (tru(keep_1198) ? get(o_1197, W[785], &C[747]) : NUL_())); t_1457; });
return UNDEF;
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b202(V s_1199) {
return !tru(get(s_1199, W[656], &C[757]));
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:107 */
static V b215(V r_1262, V u_1263, V or_1264) {
u_1263 = b182(u_1263, UNDEF);
r_1262 = b182(b178(r_1262, u_1263, (-b180(r_1262, u_1263))), or_1264);
return js_objlit(KT[255], Vs({ r_1262, u_1263, b183(r_1262, u_1263) }), 3);
return UNDEF;
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:106 */
static V b214(V q_1257, V D_1258) {
V fr_1259 = js_fn(w215, nullptr, 0); (void)fr_1259;
V hu_1260 = b182(b179(idx(q_1257, HEAD_1023), idx(q_1257, CHEST_1022)), UNDEF); (void)hu_1260;
V hf_1261 = b182(({ auto a_1461 = b179(idx(q_1257, NOSE_1036), idx(q_1257, HEAD_1023)); auto a_1462 = hu_1260; auto a_1463 = (-b180(b179(idx(q_1257, NOSE_1036), idx(q_1257, HEAD_1023)), hu_1260)); b178(a_1461, a_1462, a_1463); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_1261;
return js_objlit(KT[257], Vs({ js_objlit(KT[256], Vs({ b183(hu_1260, hf_1261), hu_1260, hf_1261, idx(q_1257, HEAD_1023) }), 4), ({ V t_1464 = js_objlit(nullptr, nullptr, 0); js_assign(t_1464, js_call(fr_1259, 3, Vs({ b179(idx(q_1257, SR_1025), idx(q_1257, SL_1024)), b179(idx(q_1257, CHEST_1022), idx(q_1257, HIP_1021)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1464, W[309], idx(q_1257, CHEST_1022)); t_1464; }), ({ V t_1465 = js_objlit(nullptr, nullptr, 0); js_assign(t_1465, js_call(fr_1259, 3, Vs({ b179(idx(q_1257, SR_1025), idx(q_1257, SL_1024)), b179(idx(q_1257, CHEST_1022), idx(q_1257, HIP_1021)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1465, W[309], idx(q_1257, HR_1029)); t_1465; }), ({ V t_1466 = js_objlit(nullptr, nullptr, 0); js_assign(t_1466, js_call(fr_1259, 3, Vs({ b179(idx(q_1257, PR_1031), idx(q_1257, PL_1030)), b179(idx(q_1257, CHEST_1022), idx(q_1257, HIP_1021)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1466, W[309], idx(q_1257, HIP_1021)); t_1466; }) }), 4);
return UNDEF;
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-body.js:115 */
static V b218(V a_1271, V F_1272, float x_1273, float y_1274, float z_1275, float k_1276) {
V c_1277 = get(F_1272, W[309], &C[771]); (void)c_1277;
V r_1278 = get(F_1272, W[94], &C[772]); (void)r_1278;
V u_1279 = get(F_1272, W[785], &C[773]); (void)u_1279;
V f_1280 = get(F_1272, W[787], &C[774]); (void)f_1280;
{ int j_1281 = 0; (void)j_1281; for (; ((j_1281 < 3)); j_1281++) { setidx(a_1271, j_1281, js_add(idx(c_1277, j_1281), ((((num(idx(r_1278, j_1281)) * x_1273) + (num(idx(u_1279, j_1281)) * y_1274)) + (num(idx(f_1280, j_1281)) * z_1275)) * k_1276))); } }
return a_1271;
return UNDEF;
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN))); }
/* out, avatar-body.js:110 */
static V b216(V F_1265, V v_1266, float k_1267) {
return js_arr(Vs({ js_add(idx(get(F_1265, W[309], &C[780]), 0), ((((num(idx(get(F_1265, W[94], &C[781]), 0)) * num(idx(v_1266, 0))) + (num(idx(get(F_1265, W[785], &C[782]), 0)) * num(idx(v_1266, 1)))) + (num(idx(get(F_1265, W[787], &C[783]), 0)) * num(idx(v_1266, 2)))) * k_1267)), js_add(idx(get(F_1265, W[309], &C[784]), 1), ((((num(idx(get(F_1265, W[94], &C[785]), 1)) * num(idx(v_1266, 0))) + (num(idx(get(F_1265, W[785], &C[786]), 1)) * num(idx(v_1266, 1)))) + (num(idx(get(F_1265, W[787], &C[787]), 1)) * num(idx(v_1266, 2)))) * k_1267)), js_add(idx(get(F_1265, W[309], &C[788]), 2), ((((num(idx(get(F_1265, W[94], &C[789]), 2)) * num(idx(v_1266, 0))) + (num(idx(get(F_1265, W[785], &C[790]), 2)) * num(idx(v_1266, 1)))) + (num(idx(get(F_1265, W[787], &C[791]), 2)) * num(idx(v_1266, 2)))) * k_1267)) }), 3);
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* copy, avatar-body.js:115 */
static V b219(V a_1282, V b_1283) {
{ int j_1284 = 0; (void)j_1284; for (; ((j_1284 < 3)); j_1284++) { setidx(a_1282, j_1284, idx(b_1283, j_1284)); } }
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* speeds, avatar-body.js:116 */
static V b220(V u_1285, V a_1286, V was_1287, V most_1288) {
{ int j_1289 = 0; (void)j_1289; for (; ((j_1289 < 3)); j_1289++) { setidx(u_1285, j_1289, val(b175(((num(idx(a_1286, j_1289)) - num(idx(was_1287, j_1289))) / DT_1010), (-num(most_1288)), num(most_1288)))); } }
return UNDEF;
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* balloon, avatar-body.js:117 */
static V b221(V s_1290) {
V e_1291 = idx(get(s_1290, W[656], &C[800]), get(s_1290, W[295], &C[801])); (void)e_1291;
V u_1292 = idx(get(s_1290, W[785], &C[802]), get(s_1290, W[295], &C[803])); (void)u_1292;
float most_1293 = (num(get(s_1290, W[295], &C[804])) * num(get(s_1290, W[163], &C[805]))); (void)most_1293;
(void)b219(WAS_1059, e_1291);
({ V t_1472 = u_1292; auto t_1473 = 1; auto t_1474 = js_add(idx(t_1472, t_1473), (((float)(G_1009) * num(get(s_1290, W[263], &C[806]))) * DT_1010)); setidx(t_1472, t_1473, t_1474); (void)0; });
{ int j_1296 = 0; (void)j_1296; for (; ((j_1296 < 3)); j_1296++) { ({ V t_1475 = u_1292; auto t_1476 = j_1296; auto t_1477 = (num(idx(t_1475, t_1476)) * ((float)(1) - (num(get(s_1290, W[789], &C[807])) * DT_1010))); setidx(t_1475, t_1476, val(t_1477)); (void)0; });
({ V t_1478 = e_1291; auto t_1479 = j_1296; auto t_1480 = js_add(idx(t_1478, t_1479), (num(idx(u_1292, j_1296)) * DT_1010)); setidx(t_1478, t_1479, t_1480); (void)0; }); } }
float l_1294 = ({ auto t_1481 = hyp((num(idx(e_1291, 0)) - num(idx(ROOT_1056, 0))), (num(idx(e_1291, 1)) - num(idx(ROOT_1056, 1))), (num(idx(e_1291, 2)) - num(idx(ROOT_1056, 2)))); tru(t_1481) ? t_1481 : 0.00001f; }); (void)l_1294;
if (((l_1294 > most_1293))) { { int j_1297 = 0; (void)j_1297; for (; ((j_1297 < 3)); j_1297++) { setidx(e_1291, j_1297, js_add(idx(ROOT_1056, j_1297), (((num(idx(e_1291, j_1297)) - num(idx(ROOT_1056, j_1297))) / l_1294) * most_1293))); } } }
if (((num(idx(e_1291, 1)) < (float)(1)))) { setidx(e_1291, 1, val(1)); }
(void)b220(u_1292, e_1291, WAS_1059, N((float)(14)));
float slack_1295 = (mx((float)(0), (most_1293 - l_1294)) * 0.5f); (void)slack_1295;
(void)b219(idx(get(s_1290, W[656], &C[808]), 0), ROOT_1056);
{ int i_1298 = 1; (void)i_1298; for (; (((float)(i_1298) < num(get(s_1290, W[295], &C[809])))); i_1298++) { float k_1299 = ((float)(i_1298) / num(get(s_1290, W[295], &C[810]))); (void)k_1299;
V a_1300 = idx(get(s_1290, W[656], &C[811]), i_1298); (void)a_1300;
{ int j_1301 = 0; (void)j_1301; for (; ((j_1301 < 3)); j_1301++) { setidx(a_1300, j_1301, val(b176(num(idx(ROOT_1056, j_1301)), num(idx(e_1291, j_1301)), k_1299))); } }
({ V t_1482 = a_1300; auto t_1483 = 1; auto t_1484 = (num(idx(t_1482, t_1483)) - ((((slack_1295 * (float)(4)) * k_1299) * ((float)(1) - k_1299)) * 0.6f)); setidx(t_1482, t_1483, val(t_1484)); (void)0; }); } }
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:123 */
static V b223() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223()); }
/* string, avatar-body.js:122 */
static V b222(V s_1302, V f_1303, V F_1304, V D_1305) {
V p_1306 = get(s_1302, W[656], &C[812]); (void)p_1306;
V n_1307 = get(s_1302, W[295], &C[813]); (void)n_1307;
V step_1308 = get(s_1302, W[163], &C[814]); (void)step_1308;
float slow_1309 = ((float)(1) - (num(get(s_1302, W[789], &C[815])) * DT_1010)); (void)slow_1309;
V stiff_1310 = ({ auto t_1485 = get(s_1302, W[790], &C[816]); tru(t_1485) ? t_1485 : N((float)(0)); }); (void)stiff_1310;
int front_1311 = (tru(get(s_1302, W[683], &C[817])) ? 1 : 0); (void)front_1311;
if (!tru(get(s_1302, W[791], &C[818]))) { set(s_1302, W[791], js_mcall(p_1306, W[248], M_map, 1, Vs({ js_fn(w223, nullptr, 0) })), &C[819]); }
V old_1312 = get(s_1302, W[791], &C[820]); (void)old_1312;
{ int i_1325 = 0; (void)i_1325; for (; (((float)(i_1325) <= num(n_1307))); i_1325++) { (void)b219(idx(old_1312, i_1325), idx(p_1306, i_1325)); } }
(void)b219(idx(p_1306, 0), ROOT_1056);
if (tru(stiff_1310)) { V w_1326 = get(s_1302, W[788], &C[821]); (void)w_1326;
V c_1327 = get(f_1303, W[309], &C[822]); (void)c_1327;
(void)b218(WAY_1057, f_1303, num(idx(w_1326, 0)), num(idx(w_1326, 1)), num(idx(w_1326, 2)), (float)(1));
{ int j_1328 = 0; (void)j_1328; for (; ((j_1328 < 3)); j_1328++) { ({ V t_1486 = WAY_1057; auto t_1487 = j_1328; auto t_1488 = (num(idx(t_1486, t_1487)) - num(idx(c_1327, j_1328))); setidx(t_1486, t_1487, val(t_1488)); (void)0; }); } } }
{ int i_1329 = 1; (void)i_1329; for (; (((float)(i_1329) <= num(n_1307))); i_1329++) { V a_1330 = idx(p_1306, i_1329); (void)a_1330;
V b_1331 = idx(p_1306, (i_1329 - 1)); (void)b_1331;
V u_1332 = idx(get(s_1302, W[785], &C[823]), i_1329); (void)u_1332;
({ V t_1489 = u_1332; auto t_1490 = 1; auto t_1491 = (num(idx(t_1489, t_1490)) - (((float)(G_1009) * 0.8f) * DT_1010)); setidx(t_1489, t_1490, val(t_1491)); (void)0; });
{ int j_1333 = 0; (void)j_1333; for (; ((j_1333 < 3)); j_1333++) { ({ V t_1492 = u_1332; auto t_1493 = j_1333; auto t_1494 = (num(idx(t_1492, t_1493)) * slow_1309); setidx(t_1492, t_1493, val(t_1494)); (void)0; });
({ V t_1495 = a_1330; auto t_1496 = j_1333; auto t_1497 = js_add(idx(t_1495, t_1496), (num(idx(u_1332, j_1333)) * DT_1010)); setidx(t_1495, t_1496, t_1497); (void)0; }); } }
if (tru(stiff_1310)) { V x_1334 = idx(WAY_1057, 0); (void)x_1334;
V y_1335 = idx(WAY_1057, 1); (void)y_1335;
V z_1336 = idx(WAY_1057, 2); (void)z_1336;
if (((i_1329 > 1))) { V c_1338 = idx(p_1306, (i_1329 - 2)); (void)c_1338;
x_1334 = val(((num(idx(b_1331, 0)) - num(idx(c_1338, 0))) + (num(x_1334) * 0.3f)));
y_1335 = val(((num(idx(b_1331, 1)) - num(idx(c_1338, 1))) + (num(y_1335) * 0.3f)));
z_1336 = val(((num(idx(b_1331, 2)) - num(idx(c_1338, 2))) + (num(z_1336) * 0.3f))); }
float l_1337 = hyp(num(x_1334), num(y_1335), num(z_1336)); (void)l_1337;
if (((l_1337 < 0.00001f))) { x_1334 = val(0);
y_1335 = val(1);
z_1336 = val(0); } else { x_1334 = val((num(x_1334) / l_1337));
y_1335 = val((num(y_1335) / l_1337));
z_1336 = val((num(z_1336) / l_1337)); }
({ V t_1498 = a_1330; auto t_1499 = 0; auto t_1500 = js_add(idx(t_1498, t_1499), ((num(js_add(idx(b_1331, 0), (num(x_1334) * num(step_1308)))) - num(idx(a_1330, 0))) * num(stiff_1310))); setidx(t_1498, t_1499, t_1500); (void)0; });
({ V t_1501 = a_1330; auto t_1502 = 1; auto t_1503 = js_add(idx(t_1501, t_1502), ((num(js_add(idx(b_1331, 1), (num(y_1335) * num(step_1308)))) - num(idx(a_1330, 1))) * num(stiff_1310))); setidx(t_1501, t_1502, t_1503); (void)0; });
({ V t_1504 = a_1330; auto t_1505 = 2; auto t_1506 = js_add(idx(t_1504, t_1505), ((num(js_add(idx(b_1331, 2), (num(z_1336) * num(step_1308)))) - num(idx(a_1330, 2))) * num(stiff_1310))); setidx(t_1504, t_1505, t_1506); (void)0; }); } } }
V hc_1313 = get(get(F_1304, W[463], &C[824]), W[309], &C[825]); (void)hc_1313;
V cc_1314 = get(get(F_1304, W[559], &C[826]), W[309], &C[827]); (void)cc_1314;
V cu_1315 = get(get(F_1304, W[559], &C[828]), W[785], &C[829]); (void)cu_1315;
V cf_1316 = get(get(F_1304, W[559], &C[830]), W[787], &C[831]); (void)cf_1316;
V cr_1317 = get(get(F_1304, W[559], &C[832]), W[94], &C[833]); (void)cr_1317;
float hx_1318 = (num(idx(hc_1313, 0)) * (float)(1)); (void)hx_1318;
float hy_1319 = (num(idx(hc_1313, 1)) * (float)(1)); (void)hy_1319;
float hz_1320 = (num(idx(hc_1313, 2)) * (float)(1)); (void)hz_1320;
float r_1321 = (num(get(D_1305, W[463], &C[834])) * (tru(front_1311) ? 0.98f : 1.04f)); (void)r_1321;
V wide_1322 = js_add(get(D_1305, W[761], &C[835]), 0.15f); (void)wide_1322;
float deep0_1323 = (0.55f * num(get(D_1305, W[764], &C[836]))); (void)deep0_1323;
float foot_1324 = ((-num(get(D_1305, W[759], &C[837]))) - 0.4f); (void)foot_1324;
{ int m_1339 = 2; (void)m_1339; for (; tru(m_1339--); ) { { int i_1340 = 1; (void)i_1340; for (; (((float)(i_1340) <= num(n_1307))); i_1340++) { V a_1341 = idx(p_1306, i_1340); (void)a_1341;
V b_1342 = idx(p_1306, (i_1340 - 1)); (void)b_1342;
float bx_1343 = (num(idx(b_1342, 0)) * (float)(1)); (void)bx_1343;
float by_1344 = (num(idx(b_1342, 1)) * (float)(1)); (void)by_1344;
float bz_1345 = (num(idx(b_1342, 2)) * (float)(1)); (void)bz_1345;
float x_1346 = (num(idx(a_1341, 0)) - bx_1343); (void)x_1346;
float y_1347 = (num(idx(a_1341, 1)) - by_1344); (void)y_1347;
float z_1348 = (num(idx(a_1341, 2)) - bz_1345); (void)z_1348;
float k_1349 = (num(step_1308) / ({ auto t_1507 = hyp(x_1346, y_1347, z_1348); tru(t_1507) ? t_1507 : 0.00001f; })); (void)k_1349;
x_1346 = (bx_1343 + (x_1346 * k_1349));
y_1347 = (by_1344 + (y_1347 * k_1349));
z_1348 = (bz_1345 + (z_1348 * k_1349));
float dx_1350 = (x_1346 - hx_1318); (void)dx_1350;
float dy_1351 = (y_1347 - hy_1319); (void)dy_1351;
float dz_1352 = (z_1348 - hz_1320); (void)dz_1352;
float l_1353 = hyp(dx_1350, dy_1351, dz_1352); (void)l_1353;
if (((l_1353 < r_1321))) { k_1349 = (r_1321 / ({ auto t_1508 = l_1353; tru(t_1508) ? t_1508 : 0.00001f; }));
x_1346 = (hx_1318 + (dx_1350 * k_1349));
y_1347 = (hy_1319 + (dy_1351 * k_1349));
z_1348 = (hz_1320 + (dz_1352 * k_1349)); }
float ex_1354 = (x_1346 - num(idx(cc_1314, 0))); (void)ex_1354;
float ey_1355 = (y_1347 - num(idx(cc_1314, 1))); (void)ey_1355;
float ez_1356 = (z_1348 - num(idx(cc_1314, 2))); (void)ez_1356;
float up_1357 = (((ex_1354 * num(idx(cu_1315, 0))) + (ey_1355 * num(idx(cu_1315, 1)))) + (ez_1356 * num(idx(cu_1315, 2)))); (void)up_1357;
if ((((up_1357 < 0.1f)) && ((up_1357 > foot_1324)))) { float o_1358 = (((ex_1354 * num(idx(cf_1316, 0))) + (ey_1355 * num(idx(cf_1316, 1)))) + (ez_1356 * num(idx(cf_1316, 2)))); (void)o_1358;
float t_1359 = ((((ex_1354 * num(idx(cr_1317, 0))) + (ey_1355 * num(idx(cr_1317, 1)))) + (ez_1356 * num(idx(cr_1317, 2)))) / num(wide_1322)); (void)t_1359;
float d_1360 = (deep0_1323 * sqrtf(mx((float)(0), ((float)(1) - (t_1359 * t_1359))))); (void)d_1360;
float g_1361 = (tru(front_1311) ? mx((float)(0), (d_1360 - o_1358)) : mn((float)(0), ((-d_1360) - o_1358))); (void)g_1361;
x_1346 += (num(idx(cf_1316, 0)) * g_1361);
y_1347 += (num(idx(cf_1316, 1)) * g_1361);
z_1348 += (num(idx(cf_1316, 2)) * g_1361); }
setidx(a_1341, 0, val(x_1346));
setidx(a_1341, 1, val((((y_1347 < 0.08f)) ? 0.08f : y_1347)));
setidx(a_1341, 2, val(z_1348)); } } } }
{ int i_1362 = 1; (void)i_1362; for (; (((float)(i_1362) <= num(n_1307))); i_1362++) { (void)b220(idx(get(s_1302, W[785], &C[838]), i_1362), idx(p_1306, i_1362), idx(old_1312, i_1362), N((float)(40))); } }
return UNDEF;
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* skirt, avatar-body.js:143 */
static V b224(V H_1363, V f_1364, V q_1365) {
int N_1366 = 8; (void)N_1366;
V c_1367 = get(f_1364, W[309], &C[840]); (void)c_1367;
float l_1368 = hyp((num(get(H_1363, W[237], &C[841])) - num(get(H_1363, W[792], &C[842]))), num(js_add(get(H_1363, W[38], &C[843]), get(H_1363, W[164], &C[844])))); (void)l_1368;
if (!tru(get(H_1363, W[656], &C[845]))) { set(H_1363, W[656], js_arr(nullptr, 0), &C[846]);
set(H_1363, W[785], js_arr(nullptr, 0), &C[847]);
{ int i_1369 = 0; (void)i_1369; for (; ((i_1369 < N_1366)); i_1369++) { float a_1370 = (((float)(i_1369) / (float)(N_1366)) * TAU_1008); (void)a_1370;
(void)js_mcall(get(H_1363, W[656], &C[848]), W[221], M_push, 1, Vs({ b218(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1364, (cosf(a_1370) * num(get(H_1363, W[237], &C[849]))), (-num(get(H_1363, W[38], &C[850]))), (sinf(a_1370) * num(get(H_1363, W[237], &C[851]))), (float)(1)) }));
(void)js_mcall(get(H_1363, W[785], &C[852]), W[221], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (!tru(get(H_1363, W[269], &C[853]))) { set(H_1363, W[269], js_arr(nullptr, 0), &C[854]);
{ int i_1371 = 0; (void)i_1371; for (; ((i_1371 < N_1366)); i_1371++) { (void)js_mcall(get(H_1363, W[269], &C[855]), W[221], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
{ int i_1372 = 0; (void)i_1372; for (; ((i_1372 < N_1366)); i_1372++) { float ca_1373 = cosf((((float)(i_1372) / (float)(N_1366)) * TAU_1008)); (void)ca_1373;
float sa_1374 = sinf((((float)(i_1372) / (float)(N_1366)) * TAU_1008)); (void)sa_1374;
V w_1375 = b218(idx(get(H_1363, W[269], &C[856]), i_1372), f_1364, (ca_1373 * num(get(H_1363, W[792], &C[857]))), num(get(H_1363, W[164], &C[858])), ((sa_1374 * num(get(H_1363, W[792], &C[859]))) * 0.8f), (float)(1)); (void)w_1375;
V p_1376 = idx(get(H_1363, W[656], &C[860]), i_1372); (void)p_1376;
V u_1377 = idx(get(H_1363, W[785], &C[861]), i_1372); (void)u_1377;
(void)b218(IDEAL_1058, f_1364, (ca_1373 * num(get(H_1363, W[237], &C[862]))), (-num(get(H_1363, W[38], &C[863]))), ((sa_1374 * num(get(H_1363, W[237], &C[864]))) * 0.85f), (float)(1));
(void)b219(WAS_1059, p_1376);
({ V t_1509 = u_1377; auto t_1510 = 1; auto t_1511 = (num(idx(t_1509, t_1510)) - (((float)(G_1009) * 0.5f) * DT_1010)); setidx(t_1509, t_1510, val(t_1511)); (void)0; });
{ int j_1380 = 0; (void)j_1380; for (; ((j_1380 < 3)); j_1380++) { ({ V t_1512 = u_1377; auto t_1513 = j_1380; auto t_1514 = js_add(idx(t_1512, t_1513), (((num(idx(IDEAL_1058, j_1380)) - num(idx(p_1376, j_1380))) * (float)(110)) * DT_1010)); setidx(t_1512, t_1513, t_1514); (void)0; });
({ V t_1515 = u_1377; auto t_1516 = j_1380; auto t_1517 = (num(idx(t_1515, t_1516)) * ((float)(1) - ((float)(7) * DT_1010))); setidx(t_1515, t_1516, val(t_1517)); (void)0; });
({ V t_1518 = p_1376; auto t_1519 = j_1380; auto t_1520 = js_add(idx(t_1518, t_1519), (num(idx(u_1377, j_1380)) * DT_1010)); setidx(t_1518, t_1519, t_1520); (void)0; }); } }
{ int m_1381 = 0; (void)m_1381; for (; ((m_1381 < 4)); m_1381++) { V a_1382 = idx(q_1365, (((m_1381 < 2)) ? KL_1032 : KR_1033)); (void)a_1382;
V b_1383 = idx(q_1365, (((m_1381 < 2)) ? FL_1034 : FR_1035)); (void)b_1383;
{ int j_1388 = 0; (void)j_1388; for (; ((j_1388 < 3)); j_1388++) { setidx(SPOT_1060, j_1388, val((tru((m_1381 % 2)) ? (num(js_add(idx(a_1382, j_1388), idx(b_1383, j_1388))) / (float)(2)) : (num(idx(a_1382, j_1388)) * (float)(1))))); } }
float x_1384 = (num(idx(p_1376, 0)) - num(idx(SPOT_1060, 0))); (void)x_1384;
float y_1385 = (num(idx(p_1376, 1)) - num(idx(SPOT_1060, 1))); (void)y_1385;
float z_1386 = (num(idx(p_1376, 2)) - num(idx(SPOT_1060, 2))); (void)z_1386;
float d_1387 = hyp(x_1384, y_1385, z_1386); (void)d_1387;
if (((d_1387 < 0.5f))) { if (((d_1387 < 0.00001f))) { setidx(p_1376, 1, js_add(idx(SPOT_1060, 1), 0.5f)); } else { setidx(p_1376, 0, js_add(idx(SPOT_1060, 0), ((x_1384 / d_1387) * 0.5f)));
setidx(p_1376, 1, js_add(idx(SPOT_1060, 1), ((y_1385 / d_1387) * 0.5f)));
setidx(p_1376, 2, js_add(idx(SPOT_1060, 2), ((z_1386 / d_1387) * 0.5f))); } } } }
float e_1378 = ({ auto t_1521 = hyp((num(idx(p_1376, 0)) - num(idx(w_1375, 0))), (num(idx(p_1376, 1)) - num(idx(w_1375, 1))), (num(idx(p_1376, 2)) - num(idx(w_1375, 2)))); tru(t_1521) ? t_1521 : 0.00001f; }); (void)e_1378;
float k_1379 = (b175(e_1378, (l_1368 * 0.8f), (l_1368 * 1.02f)) / e_1378); (void)k_1379;
{ int j_1389 = 0; (void)j_1389; for (; ((j_1389 < 3)); j_1389++) { setidx(p_1376, j_1389, js_add(idx(w_1375, j_1389), ((num(idx(p_1376, j_1389)) - num(idx(w_1375, j_1389))) * k_1379))); } }
if (((num(idx(p_1376, 1)) < 0.1f))) { setidx(p_1376, 1, val(0.1f)); }
(void)b220(u_1377, p_1376, WAS_1059, N((float)(40))); } }
return UNDEF;
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hangs, avatar-body.js:156 */
static V b225(V B_1390, V G0_1391) {
if ((!tru(js_len(get(B_1390, W[773], &C[763]))) && !tru(get(B_1390, W[774], &C[764])))) { return UNDEF; }
V F_1392 = ({ auto t_1467 = G0_1391; tru(t_1467) ? t_1467 : b214(get(B_1390, W[766], &C[765]), get(B_1390, W[770], &C[766])); }); (void)F_1392;
V D_1393 = get(B_1390, W[770], &C[767]); (void)D_1393;
{ V l_1468 = get(B_1390, W[773], &C[768]); if (l_1468.t != T_OBJ || l_1468.o->kind != K_ARR) js_bad("for of"); else for (int i_1469 = 0; i_1469 < l_1468.o->n; i_1469++) { V s_1394 = l_1468.o->v[i_1469]; (void)s_1394; { V f_1395 = idx(F_1392, get(s_1394, W[252], &C[769])); (void)f_1395;
V v_1396 = get(s_1394, W[92], &C[770]); (void)v_1396;
(void)b218(ROOT_1056, f_1395, num(idx(v_1396, 0)), num(idx(v_1396, 1)), num(idx(v_1396, 2)), num(((eq(get(s_1394, W[252], &C[775]), S(W[463]))) ? get(D_1393, W[463], &C[776]) : N((float)(1)))));
if (!tru(get(s_1394, W[656], &C[777]))) { V way_1397 = ({ auto t_1471 = get(s_1394, W[788], &C[778]); tru(t_1471) ? t_1471 : (tru(get(s_1394, W[263], &C[779])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_1397;
V to_1398 = (tru(way_1397) ? b182(b179(b216(f_1395, way_1397, (float)(1)), get(f_1395, W[309], &C[792])), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)); (void)to_1398;
set(s_1394, W[656], js_arr(nullptr, 0), &C[793]);
set(s_1394, W[785], js_arr(nullptr, 0), &C[794]);
{ int i_1399 = 0; (void)i_1399; for (; (((float)(i_1399) <= num(get(s_1394, W[295], &C[795])))); i_1399++) { (void)js_mcall(get(s_1394, W[656], &C[796]), W[221], M_push, 1, Vs({ b178(ROOT_1056, to_1398, ((float)(i_1399) * num(get(s_1394, W[163], &C[797])))) }));
(void)js_mcall(get(s_1394, W[785], &C[798]), W[221], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_1394, W[263], &C[799]))) { (void)b221(s_1394); } else { (void)b222(s_1394, f_1395, F_1392, D_1393); } } } }
if (tru(get(B_1390, W[774], &C[839]))) { (void)b224(get(B_1390, W[774], &C[865]), get(F_1392, W[762], &C[866]), get(B_1390, W[766], &C[867])); }
return UNDEF;
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* settle, avatar-body.js:112 */
static V b217(V B_1268) {
V F_1269 = b214(get(B_1268, W[766], &C[761]), get(B_1268, W[770], &C[762])); (void)F_1269;
{ int i_1270 = 0; (void)i_1270; for (; ((i_1270 < 60)); i_1270++) { (void)b225(B_1268, F_1269); } }
return UNDEF;
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b200(V *E) {
V H_1192 = (tru(get(js_global("window"), W[625], &C[736])) ? js_mcall(get(js_global("window"), W[625], &C[737]), W[784], M_none, 2, Vs({ get(E[0], W[769], &C[738]), get(E[0], W[770], &C[739]) })) : js_objlit(KT[254], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_1192;
V old_1193 = get(E[0], W[773], &C[740]); (void)old_1193;
set(E[0], W[773], js_mcall(get(H_1192, W[773], &C[741]), W[248], M_map, 1, Vs({ js_fn(w201, Vs({ old_1193 }), 1) })), &C[748]);
V h_1194 = get(E[0], W[774], &C[749]); (void)h_1194;
set(E[0], W[774], (tru(get(H_1192, W[774], &C[750])) ? ({ V t_1458 = js_objlit(nullptr, nullptr, 0); js_assign(t_1458, get(H_1192, W[774], &C[751])); js_put(t_1458, W[656], ({ auto t_1459 = h_1194; tru(t_1459) ? get(h_1194, W[656], &C[752]) : t_1459; })); js_put(t_1458, W[785], ({ auto t_1460 = h_1194; tru(t_1460) ? get(h_1194, W[785], &C[753]) : t_1460; })); t_1458; }) : NUL_()), &C[754]);
if ((tru(get(E[0], W[766], &C[755])) && (tru(js_mcall(get(E[0], W[773], &C[756]), W[786], M_some, 1, Vs({ js_fn(w202, nullptr, 0) }))) || (tru(get(E[0], W[774], &C[758])) && !tru(get(get(E[0], W[774], &C[759]), W[656], &C[760])))))) { (void)b217(E[0]); }
return UNDEF;
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200(E)); }
/* a function, avatar-body.js:70 */
static V b203(V *E, V p_1200) {
V best_1201 = val(0); (void)best_1201;
float d_1202 = 1000000000.f; (void)d_1202;
{ V l_1522 = js_arr(Vs({ HIP_1021, CHEST_1022, HEAD_1023, HL_1028, HR_1029, FL_1034, FR_1035 }), 7); if (l_1522.t != T_OBJ || l_1522.o->kind != K_ARR) js_bad("for of"); else for (int i_1523 = 0; i_1523 < l_1522.o->n; i_1523++) { V i_1203 = l_1522.o->v[i_1523]; (void)i_1203; { V v_1204 = idx(get(E[0], W[766], &C[873]), i_1203); (void)v_1204;
float l_1205 = hyp((num(idx(v_1204, 0)) - num(idx(p_1200, 0))), (num(idx(v_1204, 1)) - num(idx(p_1200, 1)))); (void)l_1205;
if (((l_1205 < d_1202))) { d_1202 = l_1205;
best_1201 = i_1203; } } } }
set(E[0], W[771], js_objlit(KT[258], Vs({ best_1201, js_arr(Vs({ idx(p_1200, 0), N(mx(0.2f, num(idx(p_1200, 1)))), idx(idx(get(E[0], W[766], &C[874]), best_1201), 2) }), 3) }), 2), &C[875]);
set(E[0], W[676], val(1), &C[876]);
set(E[0], W[681], val(0), &C[877]);
return UNDEF;
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b204(V *E, V p_1206) {
if (tru(get(E[0], W[771], &C[879]))) { setidx(get(get(E[0], W[771], &C[880]), W[656], &C[881]), 0, idx(p_1206, 0));
setidx(get(get(E[0], W[771], &C[882]), W[656], &C[883]), 1, val(mx(0.2f, num(idx(p_1206, 1))))); }
return UNDEF;
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b205(V *E) {
if (tru(get(E[0], W[771], &C[885]))) { set(E[0], W[771], NUL_(), &C[886]);
set(E[0], W[778], val(0), &C[887]); }
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E)); }
/* a function, avatar-body.js:85 */
static V b210(V *E, V v_1232, V i_1233) {
return js_arr(Vs({ N(b176(num(idx(idx(get(E[0], W[297], &C[952]), i_1233), 0)), num(idx(v_1232, 0)), num(E[1]))), N(b176(num(idx(idx(get(E[0], W[297], &C[953]), i_1233), 1)), num(idx(v_1232, 1)), num(E[1]))), N(b176(num(idx(idx(get(E[0], W[297], &C[954]), i_1233), 2)), num(idx(v_1232, 2)), num(E[1]))) }), 3);
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b211(V v_1234) {
return ({ V t_1540 = js_arr(nullptr, 0); js_push_all(t_1540, v_1234); t_1540; });
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b212() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212()); }
/* a function, avatar-body.js:87 */
static V b213(V a_1235) {
return ({ V t_1542 = js_arr(nullptr, 0); js_push_all(t_1542, a_1235); t_1542; });
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213((n > 0 ? A[0] : UNDEF))); }
/* pull, avatar-body.js:77 */
static V b208(V a_1208, V b_1209, float l_1210, V both_1211) {
float x_1212 = (num(idx(b_1209, 0)) - num(idx(a_1208, 0))); (void)x_1212;
float y_1213 = (num(idx(b_1209, 1)) - num(idx(a_1208, 1))); (void)y_1213;
float z_1214 = (num(idx(b_1209, 2)) - num(idx(a_1208, 2))); (void)z_1214;
float e_1215 = ({ auto t_1570 = hyp(x_1212, y_1213, z_1214); tru(t_1570) ? t_1570 : 0.00001f; }); (void)e_1215;
if ((!tru(both_1211) && ((e_1215 >= l_1210)))) { return UNDEF; }
float f_1216 = (((e_1215 - l_1210) / e_1215) / (float)(2)); (void)f_1216;
({ V t_1571 = a_1208; auto t_1572 = 0; auto t_1573 = js_add(idx(t_1571, t_1572), (x_1212 * f_1216)); setidx(t_1571, t_1572, t_1573); (void)0; });
({ V t_1574 = a_1208; auto t_1575 = 1; auto t_1576 = js_add(idx(t_1574, t_1575), (y_1213 * f_1216)); setidx(t_1574, t_1575, t_1576); (void)0; });
({ V t_1577 = a_1208; auto t_1578 = 2; auto t_1579 = js_add(idx(t_1577, t_1578), (z_1214 * f_1216)); setidx(t_1577, t_1578, t_1579); (void)0; });
({ V t_1580 = b_1209; auto t_1581 = 0; auto t_1582 = (num(idx(t_1580, t_1581)) - (x_1212 * f_1216)); setidx(t_1580, t_1581, val(t_1582)); (void)0; });
({ V t_1583 = b_1209; auto t_1584 = 1; auto t_1585 = (num(idx(t_1583, t_1584)) - (y_1213 * f_1216)); setidx(t_1583, t_1584, val(t_1585)); (void)0; });
({ V t_1586 = b_1209; auto t_1587 = 2; auto t_1588 = (num(idx(t_1586, t_1587)) - (z_1214 * f_1216)); setidx(t_1586, t_1587, val(t_1588)); (void)0; });
return UNDEF;
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* tick, avatar-body.js:80 */
static V b209(V B_1217) {
V D_1218 = get(B_1217, W[770], &C[893]); (void)D_1218;
V M_1219 = get(B_1217, W[43], &C[894]); (void)M_1219;
({ V t_1528 = B_1217;  auto t_1530 = js_add(get(t_1528, W[203], &C[895]), (DT_1010 * num(get(B_1217, W[132], &C[896])))); set(t_1528, W[203], t_1530, &C[895]); (void)0; });
V t_1220 = get(B_1217, W[203], &C[897]); (void)t_1220;
V end_1221 = get(idx(get(M_1219, W[653], &C[898]), (js_len(get(M_1219, W[653], &C[899])) - (float)(1))), W[203], &C[900]); (void)end_1221;
if ((tru(get(M_1219, W[667], &C[901])) && ((num(t_1220) > num(end_1221))))) { t_1220 = js_add(idx(get(M_1219, W[667], &C[902]), 0), fmodf((num(t_1220) - num(idx(get(M_1219, W[667], &C[903]), 0))), (num(idx(get(M_1219, W[667], &C[904]), 1)) - num(idx(get(M_1219, W[667], &C[905]), 0))))); } else { if (tru(get(M_1219, W[654], &C[906]))) { if (((num(t_1220) > num(end_1221)))) { set(B_1217, W[203], val(({ auto t_1531 = fmodf(num(t_1220), num(end_1221)); t_1220 = val(t_1531); t_1531; })), &C[907]);
set(B_1217, W[797], val(1), &C[908]); } } else { if (((num(t_1220) > num(end_1221)))) { if ((tru(get(M_1219, W[676], &C[909])) && !tru(get(B_1217, W[676], &C[910])))) { set(B_1217, W[676], val(1), &C[911]);
set(B_1217, W[778], val(0), &C[912]);
set(B_1217, W[681], val(0), &C[913]); } else { if (!tru(get(B_1217, W[676], &C[914]))) { V N_1229 = get(B_1217, W[776], &C[915]); (void)N_1229;
if (tru(N_1229)) { V n_1230 = ((eq(S(js_typeof(N_1229)), S(W[798]))) ? js_call(N_1229, 0, nullptr) : N_1229); (void)n_1230;
set(B_1217, W[297], NUL_(), &C[916]);
set(B_1217, W[43], ({ auto t_1532 = get(n_1230, W[43], &C[917]); tru(t_1532) ? t_1532 : n_1230; }), &C[918]);
set(B_1217, W[776], (tru(get(n_1230, W[43], &C[919])) ? get(n_1230, W[799], &C[920]) : NUL_()), &C[921]);
set(B_1217, W[203], val(({ auto t_1533 = 0; t_1220 = val(t_1533); t_1533; })), &C[922]);
set(B_1217, W[772], val(1), &C[923]);
set(B_1217, W[801], get(B_1217, W[800], &C[924]), &C[925]);
set(B_1217, W[772], val(0), &C[926]);
set(B_1217, W[297], get(B_1217, W[800], &C[927]), &C[928]); } else { t_1220 = end_1221; } } } } } }
V A_1222 = b193(get(B_1217, W[43], &C[929]), num(t_1220), D_1218, N((float)((tru(get(B_1217, W[802], &C[930])) ? 2 : (tru(get(get(get(B_1217, W[769], &C[931]), W[342], &C[932]), W[308], &C[933])) ? 1 : 0))))); (void)A_1222;
V q_1223 = get(A_1222, W[766], &C[934]); (void)q_1223;
({ V t_1534 = get(B_1217, W[197], &C[940]);  auto t_1536 = js_add(get(t_1534, W[204], &C[935]), ((num(get(get(A_1222, W[767], &C[936]), W[204], &C[937])) - num(get(get(B_1217, W[197], &C[938]), W[204], &C[939]))) * 0.12f)); set(t_1534, W[204], t_1536, &C[935]); (void)0; });
({ V t_1537 = get(B_1217, W[197], &C[946]);  auto t_1539 = js_add(get(t_1537, W[104], &C[941]), ((num(get(get(A_1222, W[767], &C[942]), W[104], &C[943])) - num(get(get(B_1217, W[197], &C[944]), W[104], &C[945]))) * 0.16f)); set(t_1537, W[104], t_1539, &C[941]); (void)0; });
if ((((num(get(B_1217, W[772], &C[947])) < (float)(1))) && tru(get(B_1217, W[297], &C[948])))) { set(B_1217, W[772], val(mn((float)(1), num(js_add(get(B_1217, W[772], &C[949]), (DT_1010 / 0.28f))))), &C[950]);
float k_1231 = b177(num(get(B_1217, W[772], &C[951]))); (void)k_1231;
q_1223 = js_mcall(q_1223, W[248], M_map, 1, Vs({ js_fn(w210, Vs({ B_1217, val(k_1231) }), 2) })); }
if (!tru(get(B_1217, W[766], &C[955]))) { set(B_1217, W[766], js_mcall(q_1223, W[248], M_map, 1, Vs({ js_fn(w211, nullptr, 0) })), &C[956]);
set(B_1217, W[296], js_mcall(q_1223, W[248], M_map, 1, Vs({ js_fn(w212, nullptr, 0) })), &C[957]);
(void)b217(B_1217); }
V goal_1224 = ({ auto t_1541 = get(B_1217, W[800], &C[958]); tru(t_1541) ? t_1541 : q_1223; }); (void)goal_1224;
V p_1225 = get(B_1217, W[766], &C[959]); (void)p_1225;
V v_1226 = get(B_1217, W[296], &C[960]); (void)v_1226;
V old_1227 = js_mcall(p_1225, W[248], M_map, 1, Vs({ js_fn(w213, nullptr, 0) })); (void)old_1227;
float m_1228 = (float)(1); (void)m_1228;
if (tru(get(B_1217, W[676], &C[961]))) { m_1228 = (float)(0);
if (!tru(get(B_1217, W[771], &C[962]))) { ({ V t_1543 = B_1217;  auto t_1545 = js_add(get(t_1543, W[778], &C[963]), DT_1010); set(t_1543, W[778], t_1545, &C[963]); (void)0; });
if ((((num(get(B_1217, W[778], &C[964])) > 1.7f)) && !tru(get(B_1217, W[681], &C[965])))) { set(B_1217, W[681], val(0.001f), &C[966]); } }
if (tru(get(B_1217, W[681], &C[967]))) { if (tru(get(get(B_1217, W[43], &C[968]), W[676], &C[969]))) { set(B_1217, W[43], js_mcall(get(js_global("window"), W[756], &C[970]), W[753], M_none, 1, Vs({ S(W[657]) })), &C[971]);
set(B_1217, W[203], val(0), &C[972]); }
({ V t_1546 = B_1217;  auto t_1548 = js_add(get(t_1546, W[681], &C[973]), (DT_1010 / 1.1f)); set(t_1546, W[681], t_1548, &C[973]); (void)0; });
m_1228 = b177(b175(num(get(B_1217, W[681], &C[974])), (float)(0), (float)(1)));
m_1228 *= m_1228;
if (((num(get(B_1217, W[681], &C[975])) >= (float)(1)))) { set(B_1217, W[676], val(0), &C[976]);
set(B_1217, W[681], val(0), &C[977]);
m_1228 = (float)(1); }
({ V t_1549 = get(B_1217, W[197], &C[979]);  auto t_1551 = (num(get(t_1549, W[204], &C[978])) * 0.97f); set(t_1549, W[204], val(t_1551), &C[978]); (void)0; }); } else { ({ V t_1552 = get(B_1217, W[197], &C[984]);  auto t_1554 = js_add(get(t_1552, W[204], &C[980]), (((float)((tru(get(B_1217, W[771], &C[981])) ? 0 : 1)) - num(get(get(B_1217, W[197], &C[982]), W[204], &C[983]))) * 0.05f)); set(t_1552, W[204], t_1554, &C[980]); (void)0; }); }
if (tru(get(B_1217, W[771], &C[985]))) { ({ V t_1555 = get(B_1217, W[197], &C[989]);  auto t_1557 = js_add(get(t_1555, W[104], &C[986]), ((0.7f - num(get(get(B_1217, W[197], &C[987]), W[104], &C[988]))) * 0.1f)); set(t_1555, W[104], t_1557, &C[986]); (void)0; }); } }
{ int i_1236 = 0; (void)i_1236; for (; ((i_1236 < 16)); i_1236++) { float k_1237 = (num(idx(FIRM_1047, i_1236)) * m_1228); (void)k_1237;
float c_1238 = ((((float)(2) * 0.62f) * sqrtf(k_1237)) + (((float)(1) - m_1228) * 0.6f)); (void)c_1238;
{ int j_1239 = 0; (void)j_1239; for (; ((j_1239 < 3)); j_1239++) { float gv_1240 = (tru(get(B_1217, W[800], &C[990])) ? b175(((num(idx(idx(q_1223, i_1236), j_1239)) - num(idx(idx(goal_1224, i_1236), j_1239))) / DT_1010), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_1240;
({ V t_1558 = idx(v_1226, i_1236); auto t_1559 = j_1239; auto t_1560 = js_add(idx(t_1558, t_1559), (((((num(idx(idx(q_1223, i_1236), j_1239)) - num(idx(idx(p_1225, i_1236), j_1239))) * k_1237) + ((((gv_1240 * 0.85f) * m_1228) - num(idx(idx(v_1226, i_1236), j_1239))) * c_1238)) - ((((float)(j_1239) == (float)(1))) ? ((float)(G_1009) * ((float)(1) - m_1228)) : (float)(0))) * DT_1010)); setidx(t_1558, t_1559, t_1560); (void)0; });
({ V t_1561 = idx(p_1225, i_1236); auto t_1562 = j_1239; auto t_1563 = js_add(idx(t_1561, t_1562), (num(idx(idx(v_1226, i_1236), j_1239)) * DT_1010)); setidx(t_1561, t_1562, t_1563); (void)0; }); } } } }
if (tru(get(B_1217, W[771], &C[991]))) { V h_1241 = get(B_1217, W[771], &C[992]); (void)h_1241;
V a_1242 = idx(p_1225, get(h_1241, W[793], &C[993])); (void)a_1242;
{ int j_1243 = 0; (void)j_1243; for (; ((j_1243 < 3)); j_1243++) { ({ V t_1564 = a_1242; auto t_1565 = j_1243; auto t_1566 = js_add(idx(t_1564, t_1565), ((num(idx(get(h_1241, W[656], &C[994]), j_1243)) - num(idx(a_1242, j_1243))) * 0.35f)); setidx(t_1564, t_1565, t_1566); (void)0; }); } } }
{ int n_1244 = (tru(get(B_1217, W[676], &C[995])) ? 8 : 3); (void)n_1244; for (; tru(n_1244--); ) { { V l_1567 = get(B_1217, W[780], &C[996]); if (l_1567.t != T_OBJ || l_1567.o->kind != K_ARR) js_bad("for of"); else for (int i_1568 = 0; i_1568 < l_1567.o->n; i_1568++) { V t_1569 = l_1567.o->v[i_1568]; V a_1245 = idx(t_1569, 0); (void)a_1245; V b_1246 = idx(t_1569, 1); (void)b_1246; V l_1247 = idx(t_1569, 2); (void)l_1247; { (void)b208(idx(p_1225, a_1245), idx(p_1225, b_1246), num(l_1247), N((float)(1))); } } }
if (tru(get(B_1217, W[676], &C[997]))) { { V l_1589 = get(B_1217, W[28], &C[998]); if (l_1589.t != T_OBJ || l_1589.o->kind != K_ARR) js_bad("for of"); else for (int i_1590 = 0; i_1590 < l_1589.o->n; i_1590++) { V t_1591 = l_1589.o->v[i_1590]; V a_1248 = idx(t_1591, 0); (void)a_1248; V b_1249 = idx(t_1591, 1); (void)b_1249; V l_1250 = idx(t_1591, 2); (void)l_1250; { (void)b208(idx(p_1225, a_1248), idx(p_1225, b_1249), num(l_1250), N((float)(0))); } } } }
{ int i_1251 = 0; (void)i_1251; for (; ((i_1251 < 15)); i_1251++) { float r_1252 = (num(b189(N((float)(i_1251)), D_1218)) * (tru(get(B_1217, W[676], &C[999])) ? (float)(1) : 0.96f)); (void)r_1252;
if (((num(idx(idx(p_1225, i_1251), 1)) < r_1252))) { setidx(idx(p_1225, i_1251), 1, val(r_1252)); } } }
if (tru(get(B_1217, W[676], &C[1000]))) { { int i_1253 = 0; (void)i_1253; for (; ((i_1253 < 16)); i_1253++) { setidx(idx(p_1225, i_1253), 0, val(b175(num(idx(idx(p_1225, i_1253), 0)), (-3.4f), 3.4f)));
setidx(idx(p_1225, i_1253), 2, val(b175(num(idx(idx(p_1225, i_1253), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_1254 = 0; (void)i_1254; for (; ((i_1254 < 16)); i_1254++) { bool down_1255 = (num(idx(idx(p_1225, i_1254), 1)) <= (num(b189(N((float)(i_1254)), D_1218)) * 1.01f)); (void)down_1255;
{ int j_1256 = 0; (void)j_1256; for (; ((j_1256 < 3)); j_1256++) { setidx(idx(v_1226, i_1254), j_1256, val((((num(idx(idx(p_1225, i_1254), j_1256)) - num(idx(idx(old_1227, i_1254), j_1256))) / DT_1010) * (((tru(get(B_1217, W[676], &C[1001])) && (down_1255)) && (((float)(j_1256) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_1217, W[800], q_1223, &C[1002]);
(void)b225(B_1217, UNDEF);
return UNDEF;
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b206(V *E, V dt_1207) {
set(E[0], W[239], val(mn(0.05f, num(js_add(get(E[0], W[239], &C[889]), dt_1207)))), &C[890]);
while (((num(get(E[0], W[239], &C[891])) >= DT_1010))) { ({ V t_1525 = E[0];  auto t_1527 = (num(get(t_1525, W[239], &C[892])) - DT_1010); set(t_1525, W[239], val(t_1527), &C[892]); (void)0; });
(void)b209(E[0]); }
return UNDEF;
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b207(V *E) {
return b214(get(E[0], W[766], &C[1004]), get(E[0], W[770], &C[1005]));
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207(E)); }
/* make, avatar-body.js:64 */
static V b196(V av_1185) {
V B_1186 = js_objlit(KT[253], Vs({ av_1185, b185(av_1185), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[252], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)), NUL_() }), 21); (void)B_1186;
set(B_1186, W[782], js_fn(w197, Vs({ B_1186 }), 1), &C[722]);
set(B_1186, W[783], js_fn(w198, Vs({ B_1186 }), 1), &C[735]);
set(B_1186, W[781], js_fn(w200, Vs({ B_1186 }), 1), &C[868]);
set(B_1186, W[780], b194(get(B_1186, W[770], &C[869])), &C[870]);
set(B_1186, W[28], b195(get(B_1186, W[770], &C[871])), &C[872]);
set(B_1186, W[794], js_fn(w203, Vs({ B_1186 }), 1), &C[878]);
set(B_1186, W[795], js_fn(w204, Vs({ B_1186 }), 1), &C[884]);
set(B_1186, W[796], js_fn(w205, Vs({ B_1186 }), 1), &C[888]);
set(B_1186, W[163], js_fn(w206, Vs({ B_1186 }), 1), &C[1003]);
set(B_1186, W[803], js_fn(w207, Vs({ B_1186 }), 1), &C[1006]);
(void)js_mcall(B_1186, W[781], M_none, 0, nullptr);
return B_1186;
return UNDEF;
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:166 */
static V b227(V *E) {
V F_1406 = b214(get(E[0], W[766], &C[1015]), get(E[0], W[770], &C[1016])); (void)F_1406;
(void)b225(E[1], F_1406);
(void)b225(E[1], F_1406);
return UNDEF;
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227(E)); }
/* a function, avatar-body.js:166 */
static V b228(V *E) {
return b214(get(E[0], W[766], &C[1018]), get(E[0], W[770], &C[1019]));
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228(E)); }
/* twin, avatar-body.js:166 */
static V b226(V B_1400, V av_1401) {
V T_1402 = ({ V t_1592 = js_objlit(nullptr, nullptr, 0); js_assign(t_1592, B_1400); js_put(t_1592, W[769], av_1401); js_put(t_1592, W[770], ({ V t_1593 = js_objlit(nullptr, nullptr, 0); js_assign(t_1593, get(B_1400, W[770], &C[1007])); t_1593; })); js_put(t_1592, W[773], js_arr(nullptr, 0)); js_put(t_1592, W[774], NUL_()); t_1592; }); (void)T_1402;
V H_1403 = js_mcall(get(js_global("window"), W[625], &C[1008]), W[784], M_none, 2, Vs({ av_1401, b185(av_1401) })); (void)H_1403;
set(T_1402, W[773], get(H_1403, W[773], &C[1009]), &C[1010]);
set(T_1402, W[774], get(H_1403, W[774], &C[1011]), &C[1012]);
V F0_1404 = b214(get(B_1400, W[766], &C[1013]), get(B_1400, W[770], &C[1014])); (void)F0_1404;
{ int i_1405 = 0; (void)i_1405; for (; ((i_1405 < 50)); i_1405++) { (void)b225(T_1402, F0_1404); } }
set(T_1402, W[163], js_fn(w227, Vs({ B_1400, T_1402 }), 2), &C[1017]);
set(T_1402, W[803], js_fn(w228, Vs({ B_1400 }), 1), &C[1020]);
return T_1402;
return UNDEF;
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:167 */
static V b230() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230()); }
/* still, avatar-body.js:167 */
static V b229(V av_1407, V move_1408, float t_1409, V show_1410) {
if (move_1408.t == T_UNDEF) move_1408 = S(W[657]); if (show_1410.t == T_UNDEF) show_1410 = B(false); V B_1411 = b196(av_1407); (void)B_1411;
set(B_1411, W[43], js_mcall(get(js_global("window"), W[756], &C[1021]), W[753], M_none, 1, Vs({ move_1408 })), &C[1022]);
set(B_1411, W[766], get(b193(get(B_1411, W[43], &C[1023]), t_1409, get(B_1411, W[770], &C[1024]), N((float)((tru(show_1410) ? 2 : (tru(get(get(av_1407, W[342], &C[1025]), W[308], &C[1026])) ? 1 : 0))))), W[766], &C[1027]), &C[1028]);
set(B_1411, W[296], js_mcall(get(B_1411, W[766], &C[1029]), W[248], M_map, 1, Vs({ js_fn(w230, nullptr, 0) })), &C[1030]);
V F_1412 = b214(get(B_1411, W[766], &C[1031]), get(B_1411, W[770], &C[1032])); (void)F_1412;
{ int i_1413 = 0; (void)i_1413; for (; ((i_1413 < 90)); i_1413++) { (void)b225(B_1411, F_1412); } }
return B_1411;
return UNDEF;
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b184(V a_1088, V b_1089) {
return js_arr(Vs({ N((num(js_add(idx(a_1088, 0), idx(b_1089, 0))) / (float)(2))), N((num(js_add(idx(a_1088, 1), idx(b_1089, 1))) / (float)(2))), N((num(js_add(idx(a_1088, 2), idx(b_1089, 2))) / (float)(2))) }), 3);
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b186(V D_1098) {
return js_add(js_add(js_add(js_add(get(D_1098, W[763], &C[1033]), get(D_1098, W[758], &C[1034])), get(D_1098, W[759], &C[1035])), get(D_1098, W[186], &C[1036])), ((float)(2) * num(get(D_1098, W[463], &C[1037]))));
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s231(void) {
sizes_1037 = js_fn(w185, nullptr, 0); bend_1039 = js_fn(w187, nullptr, 0); place_1040 = js_fn(w188, nullptr, 0); between_1043 = js_fn(w191, nullptr, 0); at_1044 = js_fn(w193, nullptr, 0); make_1048 = js_fn(w196, nullptr, 0); pull_1049 = js_fn(w208, nullptr, 0); tick_1050 = js_fn(w209, nullptr, 0); frames_1051 = js_fn(w214, nullptr, 0); speeds_1061 = js_fn(w220, nullptr, 0); balloon_1062 = js_fn(w221, nullptr, 0); string_1063 = js_fn(w222, nullptr, 0); skirt_1064 = js_fn(w224, nullptr, 0); hangs_1065 = js_fn(w225, nullptr, 0); twin_1066 = js_fn(w226, nullptr, 0); still_1067 = js_fn(w229, nullptr, 0); 
PI_1007 = 3.14159265f;
TAU_1008 = ((float)(2) * PI_1007);
G_1009 = 36;
DT_1010 = ((float)(1) / (float)(120));
cl_1011 = js_fn(w175, nullptr, 0);
mix_1012 = js_fn(w176, nullptr, 0);
soft_1013 = js_fn(w177, nullptr, 0);
add_1014 = js_fn(w178, nullptr, 0);
sub_1015 = js_fn(w179, nullptr, 0);
dot_1016 = js_fn(w180, nullptr, 0);
len_1017 = js_fn(w181, nullptr, 0);
unit_1018 = js_fn(w182, nullptr, 0);
cross_1019 = js_fn(w183, nullptr, 0);
mid_1020 = js_fn(w184, nullptr, 0);
V t_1594 = js_mcall(js_newarr(N((float)(16))), W[653], M_keys, 0, nullptr); HIP_1021 = idx(t_1594, 0); CHEST_1022 = idx(t_1594, 1); HEAD_1023 = idx(t_1594, 2); SL_1024 = idx(t_1594, 3); SR_1025 = idx(t_1594, 4); EL_1026 = idx(t_1594, 5); ER_1027 = idx(t_1594, 6); HL_1028 = idx(t_1594, 7); HR_1029 = idx(t_1594, 8); PL_1030 = idx(t_1594, 9); PR_1031 = idx(t_1594, 10); KL_1032 = idx(t_1594, 11); KR_1033 = idx(t_1594, 12); FL_1034 = idx(t_1594, 13); FR_1035 = idx(t_1594, 14); NOSE_1036 = idx(t_1594, 15);

total_1038 = js_fn(w186, nullptr, 0);


rest_1041 = js_fn(w189, nullptr, 0);
heart_1042 = js_fn(w190, nullptr, 0);


BONES_1045 = js_fn(w194, nullptr, 0);
APART_1046 = js_fn(w195, nullptr, 0);
FIRM_1047 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);




out_1052 = js_fn(w216, nullptr, 0);
settle_1053 = js_fn(w217, nullptr, 0);
put_1054 = js_fn(w218, nullptr, 0);
copy_1055 = js_fn(w219, nullptr, 0);
ROOT_1056 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAY_1057 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
IDEAL_1058 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAS_1059 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
SPOT_1060 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);







set(js_global("window"), W[833], js_objlit(KT[260], Vs({ make_1048, twin_1066, still_1067, place_1040, at_1044, sizes_1037, total_1038, frames_1051, out_1052, add_1014, sub_1015, dot_1016, unit_1018, len_1017, mid_1020, mix_1012, cl_1011, soft_1013, cross_1019, js_objlit(KT[259], Vs({ HIP_1021, CHEST_1022, HEAD_1023, SL_1024, SR_1025, EL_1026, ER_1027, HL_1028, HR_1029, PL_1030, PR_1031, KL_1032, KR_1033, FL_1034, FR_1035, NOSE_1036 }), 16) }), 20), &C[1038]);

}
/* line, avatar-draw.js:12 */
static V b243(V p_1710, V w_1711, V c_1712, V close_1713) {
if (((js_len(p_1710) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ idx(idx(p_1710, 0), 0), idx(idx(p_1710, 0), 1) }));
if (((js_len(p_1710) == (float)(1)))) { (void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ js_add(idx(idx(p_1710, 0), 0), 0.01f), idx(idx(p_1710, 0), 1) })); }
{ int i_1714 = 1; (void)i_1714; for (; (((float)(i_1714) < js_len(p_1710))); i_1714++) { (void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ idx(idx(p_1710, i_1714), 0), idx(idx(p_1710, i_1714), 1) })); } }
if (tru(close_1713)) { (void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr); }
set(g_1619, W[214], w_1711, &C[1039]);
set(g_1619, W[216], c_1712, &C[1040]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr);
return UNDEF;
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b244(V p_1715, V c_1716, V round_1717) {
if (round_1717.t == T_UNDEF) round_1717 = N((float)(0)); if (((js_len(p_1715) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ idx(idx(p_1715, 0), 0), idx(idx(p_1715, 0), 1) }));
{ int i_1718 = 1; (void)i_1718; for (; (((float)(i_1718) < js_len(p_1715))); i_1718++) { (void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ idx(idx(p_1715, i_1718), 0), idx(idx(p_1715, i_1718), 1) })); } }
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], c_1716, &C[1041]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
if (tru(round_1717)) { set(g_1619, W[214], round_1717, &C[1042]);
set(g_1619, W[216], c_1716, &C[1043]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b245(V x_1719, V y_1720, V r_1721, V c_1722) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ x_1719, y_1720, N(mx((float)(0), num(r_1721))), N((float)(0)), N(TAU_1607) }));
set(g_1619, W[215], c_1722, &C[1044]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b246(V x_1723, V y_1724, V a_1725, V b_1726, V turn_1727, V c_1728) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[834], M_ellipse, 7, Vs({ x_1723, y_1724, N(mx((float)(0), num(a_1725))), N(mx((float)(0), num(b_1726))), turn_1727, N((float)(0)), N(TAU_1607) }));
set(g_1619, W[215], c_1728, &C[1045]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b254(V *E, V v_1789) {
return js_arr(Vs({ N(((num(idx(v_1789, 0)) * num(E[0])) - (num(idx(v_1789, 1)) * num(E[1])))), N(((num(idx(v_1789, 0)) * num(E[1])) + (num(idx(v_1789, 1)) * num(E[0])))), idx(v_1789, 2) }), 3);
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b242(V p_1709) {
return js_arr(Vs({ js_add(ox_1621, (num(idx(p_1709, 0)) * num(S_1620))), N((num(oy_1622) - ((num(idx(p_1709, 1)) - (num(idx(p_1709, 2)) * 0.16f)) * num(S_1620)))) }), 2);
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b255(V *E, float x_1790, float y_1791) {
x_1790 *= (num(E[0]) * (((y_1791 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_1791) * y_1791) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_1791)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_1791 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_1790 * num(E[4])) + (y_1791 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_1790) * num(E[5])) + (y_1791 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b256(V *E, float x_1792, float y_1793, float z_1794) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_1792) + (num(idx(E[1], 0)) * y_1793)) + (num(idx(E[2], 0)) * z_1794))), N((((num(idx(E[0], 1)) * x_1792) + (num(idx(E[1], 1)) * y_1793)) + (num(idx(E[2], 1)) * z_1794))), N((((num(idx(E[0], 2)) * x_1792) + (num(idx(E[1], 2)) * y_1793)) + (num(idx(E[2], 2)) * z_1794))) }), 3);
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b257(V *E, V x_1795, V y_1796, V z_1797) {
V q_1798 = js_call(E[0], 3, Vs({ x_1795, y_1796, z_1797 })); (void)q_1798;
V o_1799 = js_call(E[1], 2, Vs({ idx(q_1798, 0), idx(q_1798, 1) })); (void)o_1799;
(void)js_mcall(o_1799, W[221], M_push, 1, Vs({ idx(q_1798, 2) }));
return o_1799;
return UNDEF;
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b253(V B_1768) {
V F_1769 = get(js_mcall(B_1768, W[803], M_none, 0, nullptr), W[463], &C[1046]); (void)F_1769;
float up_1770 = hyp(num(idx(get(F_1769, W[785], &C[1047]), 0)), num(idx(get(F_1769, W[785], &C[1048]), 1))); (void)up_1770;
int s_1771 = ((((num(idx(get(F_1769, W[787], &C[1049]), 2)) < (float)(0))) && ((up_1770 < 0.35f))) ? (-1) : 1); (void)s_1771;
float a_1772 = (((up_1770 > 0.35f)) ? atan2f(num(idx(get(F_1769, W[785], &C[1050]), 0)), num(idx(get(F_1769, W[785], &C[1051]), 1))) : atan2f(((-num(idx(get(F_1769, W[94], &C[1052]), 1))) * (float)(s_1771)), (num(idx(get(F_1769, W[94], &C[1053]), 0)) * (float)(s_1771)))); (void)a_1772;
float ca_1773 = cosf(a_1772); (void)ca_1773;
float sa_1774 = sinf(a_1772); (void)sa_1774;
V turn_1775 = js_fn(w254, Vs({ val(ca_1773), val(sa_1774) }), 2); (void)turn_1775;
V r_1776 = js_call(turn_1775, 1, Vs({ get(F_1769, W[94], &C[1054]) })); (void)r_1776;
V u_1777 = js_call(turn_1775, 1, Vs({ get(F_1769, W[785], &C[1055]) })); (void)u_1777;
V f_1778 = js_call(turn_1775, 1, Vs({ get(F_1769, W[787], &C[1056]) })); (void)f_1778;
V c_1779 = b242(get(F_1769, W[309], &C[1057])); (void)c_1779;
float K_1780 = (num(S_1620) * num(get(get(B_1768, W[770], &C[1058]), W[463], &C[1059]))); (void)K_1780;
V t_2881 = idx(TALL_1618, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_1768, W[769], &C[1060]), S(W[197]) }))); V W_1781 = idx(t_2881, 0); (void)W_1781; V T_1782 = idx(t_2881, 1); (void)T_1782; V J_1783 = idx(t_2881, 2); (void)J_1783;
V wide_1784 = js_call(mix_1604, 3, Vs({ N((float)(1)), W_1781, N(fabsf(num(idx(r_1776, 0)))) })); (void)wide_1784;
V tall_1785 = js_call(mix_1604, 3, Vs({ N((float)(1)), T_1782, N(mx((float)(0), num(idx(u_1777, 1)))) })); (void)tall_1785;
V put_1786 = js_fn(w255, Vs({ wide_1784, J_1783, tall_1785, c_1779, val(ca_1773), val(sa_1774), val(K_1780) }), 7); (void)put_1786;
V see_1787 = js_fn(w256, Vs({ r_1776, u_1777, f_1778 }), 3); (void)see_1787;
V pt_1788 = js_fn(w257, Vs({ see_1787, put_1786 }), 2); (void)pt_1788;
return js_objlit(KT[261], Vs({ N(a_1772), r_1776, u_1777, f_1778, c_1779, N(K_1780), put_1786, see_1787, pt_1788, wide_1784, get(B_1768, W[770], &C[1061]), B((num(idx(f_1778, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b258(V H_1800, V x_1801, V y_1802, float size_1803, V fn_1804, V z_1805) {
V w_1806 = ((eq(z_1805, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_1801)) * num(x_1801))) - ((0.36f * num(y_1802)) * num(y_1802))))) : z_1805); (void)w_1806;
V n_1807 = idx(js_mcall(H_1800, W[838], M_none, 3, Vs({ N((num(x_1801) * 0.85f)), N((num(y_1802) * 0.5f)), N(0.75f) })), 2); (void)n_1807;
if (((num(n_1807) < 0.1f))) { return UNDEF; }
V c_1808 = js_mcall(H_1800, W[839], M_none, 3, Vs({ x_1801, y_1802, w_1806 })); (void)c_1808;
V sx_1809 = js_call(cl_1605, 3, Vs({ N((num(idx(get(H_1800, W[94], &C[1062]), 0)) - ((0.45f * num(x_1801)) * num(idx(get(H_1800, W[787], &C[1063]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1809;
V sy_1810 = js_call(cl_1605, 3, Vs({ idx(get(H_1800, W[785], &C[1064]), 1), N(0.25f), N((float)(1)) })); (void)sy_1810;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(c_1808, 0), idx(c_1808, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ get(H_1800, W[835], &C[1065]) }));
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N(((num(sx_1809) * size_1803) * num(get(H_1800, W[836], &C[1066])))), N(((num(sy_1810) * size_1803) * num(get(H_1800, W[836], &C[1067])))) }));
(void)js_call(fn_1804, 0, nullptr);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b260(V *E, V q_1835) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ N((num(idx(q_1835, 0)) * 1.01f)), N((num(idx(q_1835, 1)) * 1.01f)) }));
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b261(V q_1837) {
float l_1838 = ({ auto t_2882 = hyp(num(idx(q_1837, 0)), num(idx(q_1837, 1))); tru(t_2882) ? t_2882 : (float)(1); }); (void)l_1838;
return js_arr(Vs({ N((num(idx(q_1837, 0)) / l_1838)), N((num(idx(q_1837, 1)) / l_1838)) }), 2);
return UNDEF;
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b262(V *E, float a_1839) {
a_1839 -= num(E[0]);
while (((a_1839 > PI_1606))) { a_1839 -= TAU_1607; }
while (((a_1839 <= (-PI_1606)))) { a_1839 += TAU_1607; }
return a_1839;
return 0;
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b263(V *E, V q_1840) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ N((num(idx(q_1840, 0)) * 1.01f)), N((num(idx(q_1840, 1)) * 1.01f)) }));
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b259(V H_1811, V height_1812, float fat_1813, V c_1814, V under_1815) {
int N_1816 = 48; (void)N_1816;
V p_1817 = js_arr(nullptr, 0); (void)p_1817;
int hid_1818 = 0; (void)hid_1818;
{ int i_1830 = 0; (void)i_1830; for (; ((i_1830 < N_1816)); i_1830++) { float a_1831 = (((float)(i_1830) / (float)(N_1816)) * TAU_1607); (void)a_1831;
V y_1832 = js_call(height_1812, 1, Vs({ N((((a_1831 > PI_1606)) ? (a_1831 - TAU_1607) : a_1831)) })); (void)y_1832;
float k_1833 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1832) * num(y_1832))))); (void)k_1833;
V q_1834 = js_mcall(H_1811, W[838], M_none, 3, Vs({ N((sinf(a_1831) * k_1833)), y_1832, N((cosf(a_1831) * k_1833)) })); (void)q_1834;
if (((fabsf(num(y_1832)) > 0.985f))) { setidx(q_1834, 2, val((-1))); }
(void)js_mcall(p_1817, W[221], M_push, 1, Vs({ q_1834 }));
if (((fabsf(num(idx(q_1834, 2))) < 1e-9f))) { setidx(q_1834, 2, val(0)); }
if (((num(idx(q_1834, 2)) < (float)(0)))) { (void)hid_1818++; } } }
if ((((float)(hid_1818) == (float)(N_1816)))) { return UNDEF; }
if (!tru(hid_1818)) { return b244(js_mcall(p_1817, W[248], M_map, 1, Vs({ js_fn(w260, Vs({ H_1811 }), 1) })), c_1814, UNDEF); }
int i0_1819 = 0; (void)i0_1819;
while (!(((num(idx(idx(p_1817, (((i0_1819 + N_1816) - 1) % N_1816)), 2)) < (float)(0))) && ((num(idx(idx(p_1817, i0_1819), 2)) >= (float)(0))))) { (void)i0_1819++; }
V seen_1820 = js_arr(nullptr, 0); (void)seen_1820;
{ int i_1836 = 0; (void)i_1836; for (; (((i_1836 < N_1816)) && ((num(idx(idx(p_1817, ((i0_1819 + i_1836) % N_1816)), 2)) >= (float)(0)))); i_1836++) { (void)js_mcall(seen_1820, W[221], M_push, 1, Vs({ idx(p_1817, ((i0_1819 + i_1836) % N_1816)) })); } }
V rim_1821 = js_fn(w261, nullptr, 0); (void)rim_1821;
V A_1822 = js_call(rim_1821, 1, Vs({ idx(seen_1820, 0) })); (void)A_1822;
V Z_1823 = js_call(rim_1821, 1, Vs({ idx(seen_1820, (js_len(seen_1820) - (float)(1))) })); (void)Z_1823;
float way_1824 = (tru(under_1815) ? ((-PI_1606) / (float)(2)) : (PI_1606 / (float)(2))); (void)way_1824;
V a0_1825 = val(atan2f(num(idx(Z_1823, 1)), num(idx(Z_1823, 0)))); (void)a0_1825;
V a1_1826 = val(atan2f(num(idx(A_1822, 1)), num(idx(A_1822, 0)))); (void)a1_1826;
V norm_1827 = js_fn(w262, Vs({ val(way_1824) }), 1); (void)norm_1827;
a0_1825 = js_call(norm_1827, 1, Vs({ a0_1825 }));
a1_1826 = js_call(norm_1827, 1, Vs({ a1_1826 }));
V o_1828 = js_mcall(seen_1820, W[248], M_map, 1, Vs({ js_fn(w263, Vs({ H_1811 }), 1) })); (void)o_1828;
int n_1829 = 26; (void)n_1829;
{ int i_1841 = 0; (void)i_1841; for (; ((i_1841 <= n_1829)); i_1841++) { float t_1842 = ((float)(i_1841) / (float)(n_1829)); (void)t_1842;
V a_1843 = js_add(js_call(mix_1604, 3, Vs({ a0_1825, a1_1826, N(t_1842) })), way_1824); (void)a_1843;
float k_1844 = (1.01f + ((fat_1813 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1842)), ((float)(5) * ((float)(1) - t_1842))))); (void)k_1844;
(void)js_mcall(o_1828, W[221], M_push, 1, Vs({ js_mcall(H_1811, W[837], M_none, 2, Vs({ N((cosf(num(a_1843)) * k_1844)), N((sinf(num(a_1843)) * k_1844)) })) })); } }
(void)b244(o_1828, c_1814, UNDEF);
return UNDEF;
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b265(V *E, V p_2883) {
V y_1851 = idx(p_2883, 0); (void)y_1851; V r_1852 = idx(p_2883, 1); (void)r_1852; return js_objlit(KT[262], Vs({ N((float)(0)), N((num(idx(get(E[0], W[785], &C[1068]), 1)) * num(y_1851))), r_1852, N((num(r_1852) * fabsf(num(idx(get(E[0], W[785], &C[1069]), 2))))) }), 4);
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b266(V __1853, V i_1854) {
return i_1854;
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b267(V *E, V e_1855) {
V o_1856 = js_arr(nullptr, 0); (void)o_1856;
{ int i_1857 = 0; (void)i_1857; for (; ((i_1857 < 24)); i_1857++) { float a_1858 = (((float)(i_1857) / (float)(24)) * TAU_1607); (void)a_1858;
(void)js_mcall(o_1856, W[221], M_push, 1, Vs({ js_mcall(E[0], W[837], M_none, 2, Vs({ js_add(get(e_1855, W[278], &C[1071]), (cosf(a_1858) * num(get(e_1855, W[835], &C[1072])))), N((mx((-0.4f), num(get(e_1855, W[81], &C[1073]))) + (sinf(a_1858) * num(get(e_1855, W[642], &C[1074]))))) })) })); } }
return o_1856;
return UNDEF;
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b264(V H_1845, V list_1846, V c_1847) {
V E_1848 = js_mcall(list_1846, W[248], M_map, 1, Vs({ js_fn(w265, Vs({ H_1845 }), 1) })); (void)E_1848;
V order_1849 = js_mcall(E_1848, W[248], M_map, 1, Vs({ js_fn(w266, nullptr, 0) })); (void)order_1849;
if (((num(idx(get(H_1845, W[785], &C[1070]), 2)) < (float)(0)))) { (void)js_mcall(order_1849, W[250], M_reverse, 0, nullptr); }
V el_1850 = js_fn(w267, Vs({ H_1845 }), 1); (void)el_1850;
{ int j_1859 = 0; (void)j_1859; for (; (((float)(j_1859) < js_len(order_1849))); j_1859++) { V e_1860 = idx(E_1848, idx(order_1849, j_1859)); (void)e_1860;
(void)b244(js_call(el_1850, 1, Vs({ e_1860 })), c_1847, N((float)(1)));
if (tru(j_1859)) { V d_1861 = idx(E_1848, idx(order_1849, (j_1859 - 1))); (void)d_1861;
(void)b244(js_arr(Vs({ js_mcall(H_1845, W[837], M_none, 2, Vs({ N((-num(get(d_1861, W[835], &C[1075])))), get(d_1861, W[81], &C[1076]) })), js_mcall(H_1845, W[837], M_none, 2, Vs({ get(d_1861, W[835], &C[1077]), get(d_1861, W[81], &C[1078]) })), js_mcall(H_1845, W[837], M_none, 2, Vs({ get(e_1860, W[835], &C[1079]), get(e_1860, W[81], &C[1080]) })), js_mcall(H_1845, W[837], M_none, 2, Vs({ N((-num(get(e_1860, W[835], &C[1081])))), get(e_1860, W[81], &C[1082]) })) }), 4), c_1847, N((float)(1))); } } }
return UNDEF;
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b277(float v_1891) {
return (((v_1891 < 0.5f)) ? js_call(mix_1604, 3, Vs({ N(0.45f), N((float)(1)), N((v_1891 * (float)(2))) })) : js_call(mix_1604, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1891 * (float)(2)) - (float)(1))) })));
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b278(float v_1892) {
return (((v_1892 < 0.5f)) ? js_call(mix_1604, 3, Vs({ N(0.6f), N((float)(1)), N((v_1892 * (float)(2))) })) : js_call(mix_1604, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1892 * (float)(2)) - (float)(1))) })));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b280(V *E, V at_1906, V n_1907, float step_1908, float w_1909, V more_1910) {
return js_mcall(E[0], W[221], M_push, 1, Vs({ ({ V t_2884 = js_objlit(nullptr, nullptr, 0); js_put(t_2884, W[252], S(W[463])); js_put(t_2884, W[92], at_1906); js_put(t_2884, W[295], n_1907); js_put(t_2884, W[163], N((step_1908 * num(E[1])))); js_put(t_2884, W[789], N(2.4f)); js_put(t_2884, W[87], N((w_1909 * num(E[1])))); js_put(t_2884, W[171], S(W[161])); js_assign(t_2884, more_1910); t_2884; }) }));
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b281(V a_1911, V y_1912, float r_1913) {
if (y_1912.t == T_UNDEF) y_1912 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1911)) * r_1913)), y_1912, N((cosf(num(a_1911)) * r_1913)) }), 3);
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b279(V av_1893, V D_1894) {
V strings_1895 = js_arr(nullptr, 0); (void)strings_1895;
V h_1896 = idx(HAIR_1641, js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[161]) }))); (void)h_1896;
V L_1897 = b277(num(get(get(av_1893, W[161], &C[1083]), W[27], &C[1084]))); (void)L_1897;
V W_1898 = b278(num(get(get(av_1893, W[161], &C[1085]), W[24], &C[1086]))); (void)W_1898;
V T_1899 = get(D_1894, W[463], &C[1087]); (void)T_1899;
V lock_1900 = js_fn(w280, Vs({ strings_1895, T_1899 }), 2); (void)lock_1900;
V around_1901 = js_fn(w281, nullptr, 0); (void)around_1901;
if ((eq(get(h_1896, W[841], &C[1088]), S(W[842])))) { { int i_1914 = 0; (void)i_1914; for (; ((i_1914 < 9)); i_1914++) { V a_1915 = js_call(mix_1604, 3, Vs({ N(1.25f), N((TAU_1607 - 1.25f)), N(((float)(i_1914) / (float)(8))) })); (void)a_1915;
(void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 2, Vs({ a_1915, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1897))), N((0.52f * num(W_1898))), js_objlit(KT[263], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1915)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1915)) * 0.25f)) }), 3), S(W[843]) }), 3) })); } } }
if ((eq(get(h_1896, W[841], &C[1089]), S(W[844])))) { { int i_1916 = 0; (void)i_1916; for (; ((i_1916 < 9)); i_1916++) { V a_1917 = js_call(mix_1604, 3, Vs({ N(1.3f), N((TAU_1607 - 1.3f)), N(((float)(i_1916) / (float)(8))) })); (void)a_1917;
(void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 2, Vs({ a_1917, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1897))), N((0.46f * num(W_1898))), js_objlit(KT[264], Vs({ S(W[108]) }), 1) })); } } }
if ((eq(get(h_1896, W[841], &C[1090]), S(W[845])))) { { int i_1918 = 0; (void)i_1918; for (; ((i_1918 < 6)); i_1918++) { V a_1919 = js_call(mix_1604, 3, Vs({ N(2.1f), N((TAU_1607 - 2.1f)), N(((float)(i_1918) / (float)(5))) })); (void)a_1919;
(void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 2, Vs({ a_1919, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1897))), N((0.46f * num(W_1898))), js_objlit(KT[264], Vs({ S(W[843]) }), 1) })); } } }
if ((eq(get(h_1896, W[841], &C[1091]), S(W[67])))) { (void)js_call(lock_1900, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1897))), N((0.46f * num(W_1898))), js_objlit(KT[265], Vs({ S(W[846]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1896, W[841], &C[1092]), S(W[38]))) || (eq(get(h_1896, W[841], &C[1093]), S(W[847]))))) { bool wave_1920 = eq(get(h_1896, W[841], &C[1094]), S(W[847])); (void)wave_1920;
{ int i_1921 = 0; (void)i_1921; for (; ((i_1921 < 7)); i_1921++) { V a_1922 = js_call(mix_1604, 3, Vs({ N(1.75f), N((TAU_1607 - 1.75f)), N(((float)(i_1921) / (float)(6))) })); (void)a_1922;
(void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 2, Vs({ a_1922, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1897))), N((0.56f * num(W_1898))), js_objlit(KT[264], Vs({ ((wave_1920) ? S(W[108]) : S(W[843])) }), 1) })); } }
{ V l_2885 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2885.t != T_OBJ || l_2885.o->kind != K_ARR) js_bad("for of"); else for (int i_2886 = 0; i_2886 < l_2885.o->n; i_2886++) { V m_1923 = l_2885.o->v[i_2886]; (void)m_1923; { (void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 3, Vs({ N((num(m_1923) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1897))), N((0.36f * num(W_1898))), js_objlit(KT[266], Vs({ ((wave_1920) ? S(W[108]) : S(W[843])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1896, W[841], &C[1095]), S(W[846])))) { (void)js_call(lock_1900, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1897))), N((0.52f * num(W_1898))), js_objlit(KT[267], Vs({ S(W[846]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1896, W[841], &C[1096]), S(W[848])))) { { V l_2888 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2888.t != T_OBJ || l_2888.o->kind != K_ARR) js_bad("for of"); else for (int i_2889 = 0; i_2889 < l_2888.o->n; i_2889++) { V m_1924 = l_2888.o->v[i_2889]; (void)m_1924; { (void)js_call(lock_1900, 5, Vs({ js_arr(Vs({ N((num(m_1924) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1897))), N((0.46f * num(W_1898))), js_objlit(KT[267], Vs({ S(W[846]), js_arr(Vs({ m_1924, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1896, W[841], &C[1097]), S(W[849])))) { { V l_2891 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2891.t != T_OBJ || l_2891.o->kind != K_ARR) js_bad("for of"); else for (int i_2892 = 0; i_2892 < l_2891.o->n; i_2892++) { V m_1925 = l_2891.o->v[i_2892]; (void)m_1925; { (void)js_call(lock_1900, 5, Vs({ js_arr(Vs({ N((num(m_1925) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1897))), N((0.34f * num(W_1898))), js_objlit(KT[266], Vs({ S(W[849]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1896, W[841], &C[1098]), S(W[850])))) { { int i_1926 = 0; (void)i_1926; for (; ((i_1926 < 13)); i_1926++) { V a_1927 = js_call(mix_1604, 3, Vs({ N(1.62f), N((TAU_1607 - 1.62f)), N(((float)(i_1926) / (float)(12))) })); (void)a_1927;
(void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 2, Vs({ a_1927, N((0.02f - (0.25f * (float)((i_1926 % 2))))) })), N((float)(4)), N((0.42f * num(L_1897))), N((0.2f * num(W_1898))), js_objlit(KT[264], Vs({ S(W[850]) }), 1) })); } }
{ V l_2894 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2894.t != T_OBJ || l_2894.o->kind != K_ARR) js_bad("for of"); else for (int i_2895 = 0; i_2895 < l_2894.o->n; i_2895++) { V m_1928 = l_2894.o->v[i_2895]; (void)m_1928; { { V l_2897 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2897.t != T_OBJ || l_2897.o->kind != K_ARR) js_bad("for of"); else for (int i_2898 = 0; i_2898 < l_2897.o->n; i_2898++) { V t_2899 = l_2897.o->v[i_2898]; V a_1929 = idx(t_2899, 0); (void)a_1929; V l_1930 = idx(t_2899, 1); (void)l_1930; { (void)js_call(lock_1900, 5, Vs({ js_call(around_1901, 3, Vs({ N((num(m_1928) * num(a_1929))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1930) * num(L_1897))), N((0.19f * num(W_1898))), js_objlit(KT[266], Vs({ S(W[850]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[186]) })), S(W[576])))) { { V l_2900 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2900.t != T_OBJ || l_2900.o->kind != K_ARR) js_bad("for of"); else for (int i_2901 = 0; i_2901 < l_2900.o->n; i_2901++) { V m_1931 = l_2900.o->v[i_2901]; (void)m_1931; { (void)js_mcall(strings_1895, W[221], M_push, 1, Vs({ js_objlit(KT[268], Vs({ S(W[559]), js_arr(Vs({ N((0.3f + (num(m_1931) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1894, W[764], &C[1099])))) }), 3), N((float)(4)), N((0.36f * num(b278(num(get(get(av_1893, W[186], &C[1100]), W[24], &C[1101])))))), N(2.2f), N((0.36f * num(b278(num(get(get(av_1893, W[186], &C[1102]), W[24], &C[1103])))))), S(W[186]), S(W[851]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[186]) })), S(W[580])))) { { int i_1932 = 0; (void)i_1932; for (; ((i_1932 < 6)); i_1932++) { V x_1933 = js_call(mix_1604, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1932) / (float)(5))) })); (void)x_1933;
(void)js_mcall(strings_1895, W[221], M_push, 1, Vs({ js_objlit(KT[269], Vs({ S(W[559]), js_arr(Vs({ N(((num(x_1933) * num(get(D_1894, W[761], &C[1104]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1894, W[764], &C[1105])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1894, W[759], &C[1106]), get(D_1894, W[758], &C[1107])))) * num(js_call(mix_1604, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1893, W[186], &C[1108]), W[24], &C[1109]) }))))), N(3.2f), N(0.2f), S(W[186]), S(W[852]), N(0.05f), js_arr(Vs({ N((num(x_1933) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[342]) })), S(W[615])))) { (void)js_mcall(strings_1895, W[221], M_push, 1, Vs({ js_objlit(KT[270], Vs({ S(W[200]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[342]), S(W[853]) }), 9) })); }
if ((eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[327]) })), S(W[531])))) { { V l_2903 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2903.t != T_OBJ || l_2903.o->kind != K_ARR) js_bad("for of"); else for (int i_2904 = 0; i_2904 < l_2903.o->n; i_2904++) { V m_1934 = l_2903.o->v[i_2904]; (void)m_1934; { (void)js_mcall(strings_1895, W[221], M_push, 1, Vs({ js_objlit(KT[268], Vs({ S(W[463]), js_arr(Vs({ N((num(m_1934) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[327]), S(W[853]), N((float)(1)) }), 9) })); } } } }
V pants_1902 = js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[335]) })); (void)pants_1902;
bool dress_1903 = eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ av_1893, S(W[331]) })), S(W[387])); (void)dress_1903;
bool skirt_1904 = js_retest("kirt|Kilt|Tutu", pants_1902); (void)skirt_1904;
V hem_1905 = NUL_(); (void)hem_1905;
if (((dress_1903) || (skirt_1904))) { V s_1935 = ((dress_1903) ? get(av_1893, W[331], &C[1110]) : get(av_1893, W[335], &C[1111])); (void)s_1935;
V l_1936 = ((dress_1903) ? js_call(mix_1604, 3, Vs({ N(0.3f), N(0.62f), get(s_1935, W[24], &C[1112]) })) : ((eq(pants_1902, S(W[595]))) ? js_call(mix_1604, 3, Vs({ N(0.6f), N(0.95f), get(s_1935, W[27], &C[1113]) })) : ((eq(pants_1902, S(W[600]))) ? js_call(mix_1604, 3, Vs({ N(0.12f), N(0.3f), get(s_1935, W[27], &C[1114]) })) : ((eq(pants_1902, S(W[599]))) ? js_call(mix_1604, 3, Vs({ N(0.3f), N(0.6f), get(s_1935, W[27], &C[1115]) })) : js_call(mix_1604, 3, Vs({ N(0.22f), N(0.55f), get(s_1935, W[27], &C[1116]) })))))); (void)l_1936;
hem_1905 = js_objlit(KT[271], Vs({ N(((num(idx(get(D_1894, W[180], &C[1117]), 0)) * num(get(D_1894, W[764], &C[1118]))) * 0.9f)), N((((num(idx(get(D_1894, W[180], &C[1119]), 0)) * num(get(D_1894, W[764], &C[1120]))) * ((dress_1903) ? 1.5f : (((eq(pants_1902, S(W[600]))) ? 1.9f : ((eq(pants_1902, S(W[599]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1935, W[24], &C[1121])))))) + 0.15f)), N(((dress_1903) ? 0.55f : 0.4f)), N((num(l_1936) * num(get(D_1894, W[758], &C[1122])))), ((dress_1903) ? S(W[331]) : S(W[335])) }), 5); }
return js_objlit(KT[254], Vs({ strings_1895, hem_1905 }), 2);
return UNDEF;
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b283(V *E, V j_1952) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1952))) + ((num(idx(E[1], j_1952)) - num(idx(E[2], j_1952))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1952))) - ((float)(5) * num(idx(E[0], j_1952)))) + ((float)(4) * num(idx(E[1], j_1952)))) - num(idx(E[4], j_1952))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1952))) - num(idx(E[2], j_1952))) - ((float)(3) * num(idx(E[1], j_1952)))), idx(E[4], j_1952))) * num(E[6]))));
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b235(V *E, V i_1691) {
return N(js_parseint(js_mcall(E[0], W[254], M_slice, 2, Vs({ i_1691, js_add(i_1691, (float)(2)) })), (float)(16)));
}
static V w235(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b235(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b234(V h_1690) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[248], M_map, 1, Vs({ js_fn(w235, Vs({ h_1690 }), 1) }));
}
static V w234(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b234((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b237(V *E, V v_1697, V i_1698) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_1604, 3, Vs({ v_1697, idx(E[0], i_1698), E[1] }))))), W[855], M_toString, 1, Vs({ N((float)(16)) })), W[856], M_padStart, 2, Vs({ N((float)(2)), S(W[857]) }));
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b236(V a_1692, V b_1693, V k_1694) {
return js_tint(val(a_1692), val(b_1693), val(k_1694));
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b238(V h_1699) {
return num(js_lum(val(h_1699)));
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b239(V h_1703, V k_1704) {
if (k_1704.t == T_UNDEF) k_1704 = N(0.14f); return b236(h_1703, (((b238(h_1703) < 0.16f)) ? S(W[858]) : S(W[859])), k_1704);
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b282(V s_1937, V c_1938) {
V p_1939 = js_mcall(get(s_1937, W[656], &C[1123]), W[248], M_map, 1, Vs({ at_1623 })); (void)p_1939;
float n_1940 = js_len(p_1939); (void)n_1940;
float w_1941 = (num(get(s_1937, W[87], &C[1124])) * num(S_1620)); (void)w_1941;
if (((n_1940 < (float)(2)))) { return UNDEF; }
V q_1942 = js_arr(nullptr, 0); (void)q_1942;
{ int i_1943 = 0; (void)i_1943; for (; (((float)(i_1943) < (n_1940 - (float)(1)))); i_1943++) { V a_1944 = idx(p_1939, mx((float)(0), (float)((i_1943 - 1)))); (void)a_1944;
V b_1945 = idx(p_1939, i_1943); (void)b_1945;
V d_1946 = idx(p_1939, (i_1943 + 1)); (void)d_1946;
V e_1947 = idx(p_1939, mn((n_1940 - (float)(1)), (float)((i_1943 + 2)))); (void)e_1947;
{ int k_1948 = 0; (void)k_1948; for (; ((k_1948 < 4)); k_1948++) { float t_1949 = ((float)(k_1948) / (float)(4)); (void)t_1949;
float u_1950 = (t_1949 * t_1949); (void)u_1950;
float v_1951 = (u_1950 * t_1949); (void)v_1951;
(void)js_mcall(q_1942, W[221], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w283, Vs({ b_1945, d_1946, a_1944, val(t_1949), e_1947, val(u_1950), val(v_1951) }), 7) })) })); } } } }
(void)js_mcall(q_1942, W[221], M_push, 1, Vs({ idx(p_1939, (n_1940 - (float)(1))) }));
if ((eq(get(s_1937, W[105], &C[1125]), S(W[108])))) { { int i_1953 = 1; (void)i_1953; for (; (((float)(i_1953) < js_len(q_1942))); i_1953++) { V d_1954 = js_arr(Vs({ N((num(idx(idx(q_1942, i_1953), 0)) - num(idx(idx(q_1942, (i_1953 - 1)), 0)))), N((num(idx(idx(q_1942, i_1953), 1)) - num(idx(idx(q_1942, (i_1953 - 1)), 1)))) }), 2); (void)d_1954;
float l_1955 = ({ auto t_2906 = ({ V t_2907 = ({ V t_2908 = js_arr(nullptr, 0); js_push_all(t_2908, d_1954); t_2908; }); js_hypot(t_2907.o->n, t_2907.o->v); }); tru(t_2906) ? t_2906 : (float)(1); }); (void)l_1955;
float k_1956 = ((sinf(((float)(i_1953) * 1.05f)) * w_1941) * 0.3f); (void)k_1956;
setidx(q_1942, i_1953, js_arr(Vs({ N((num(idx(idx(q_1942, i_1953), 0)) - ((num(idx(d_1954, 1)) / l_1955) * k_1956))), js_add(idx(idx(q_1942, i_1953), 1), ((num(idx(d_1954, 0)) / l_1955) * k_1956)) }), 2)); } } }
if ((eq(get(s_1937, W[105], &C[1126]), S(W[846])))) { { int i_1957 = 1; (void)i_1957; for (; (((float)(i_1957) < js_len(q_1942))); i_1957++) { (void)b243(js_arr(Vs({ idx(q_1942, (i_1957 - 1)), idx(q_1942, i_1957) }), 2), N(((w_1941 * (0.55f + (0.9f * sinf((PI_1606 * mn((float)(1), ((((float)(i_1957) / js_len(q_1942)) * 0.78f) + 0.12f))))))) * ((((float)(i_1957) > (js_len(q_1942) - (float)(5)))) ? 0.72f : (float)(1)))), c_1938, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1937, W[105], &C[1127]), S(W[849])))) { { int i_1958 = 0; (void)i_1958; for (; (((float)(i_1958) < js_len(q_1942))); ({ auto t_2909 = (i_1958 + 2); i_1958 = t_2909; t_2909; })) { (void)b245(idx(idx(q_1942, i_1958), 0), idx(idx(q_1942, i_1958), 1), N((w_1941 * 0.56f)), (tru((i_1958 % 4)) ? c_1938 : b239(c_1938, N(0.12f)))); } }
(void)b245(idx(idx(p_1939, (n_1940 - (float)(1))), 0), idx(idx(p_1939, (n_1940 - (float)(1))), 1), N((w_1941 * 0.36f)), b239(c_1938, N(0.3f)));
return UNDEF; }
(void)b243(q_1942, N(w_1941), c_1938, UNDEF);
return UNDEF;
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b285(V *E, V j_1972) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1972))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1972)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1972))));
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b286(V *E, V j_1976) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1976))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1976)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1976))));
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b284(V tips_1959, V base_1960, float bend_1961) {
V o_1962 = js_arr(nullptr, 0); (void)o_1962;
{ int i_1963 = 0; (void)i_1963; for (; (((float)(i_1963) < js_len(tips_1959))); i_1963++) { V t_1964 = idx(tips_1959, i_1963); (void)t_1964;
V a_1965 = idx(base_1960, i_1963); (void)a_1965;
V b_1966 = idx(base_1960, (i_1963 + 1)); (void)b_1966;
V m_1967 = js_arr(Vs({ N(((num(js_add(idx(a_1965, 0), idx(t_1964, 0))) / (float)(2)) + ((bend_1961 * (num(idx(t_1964, 1)) - num(idx(a_1965, 1)))) * 0.25f))), N(((num(js_add(idx(a_1965, 1), idx(t_1964, 1))) / (float)(2)) - ((bend_1961 * (num(idx(t_1964, 0)) - num(idx(a_1965, 0)))) * 0.25f))) }), 2); (void)m_1967;
V n_1968 = js_arr(Vs({ N(((num(js_add(idx(b_1966, 0), idx(t_1964, 0))) / (float)(2)) + ((bend_1961 * (num(idx(t_1964, 1)) - num(idx(b_1966, 1)))) * 0.3f))), N(((num(js_add(idx(b_1966, 1), idx(t_1964, 1))) / (float)(2)) - ((bend_1961 * (num(idx(t_1964, 0)) - num(idx(b_1966, 0)))) * 0.3f))) }), 2); (void)n_1968;
{ int k_1969 = 0; (void)k_1969; for (; ((k_1969 <= 6)); k_1969++) { float s_1970 = ((float)(k_1969) / (float)(6)); (void)s_1970;
float u_1971 = ((float)(1) - s_1970); (void)u_1971;
(void)js_mcall(o_1962, W[221], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w285, Vs({ val(u_1971), a_1965, val(s_1970), m_1967, t_1964 }), 5) })) })); } }
{ int k_1973 = 1; (void)k_1973; for (; ((k_1973 <= 6)); k_1973++) { float s_1974 = ((float)(k_1973) / (float)(6)); (void)s_1974;
float u_1975 = ((float)(1) - s_1974); (void)u_1975;
(void)js_mcall(o_1962, W[221], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[248], M_map, 1, Vs({ js_fn(w286, Vs({ val(u_1975), t_1964, val(s_1974), n_1968, b_1966 }), 5) })) })); } } } }
return o_1962;
return UNDEF;
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b288(V *E, V v_1989) {
return ((tru(E[0])) ? N(mn(num(v_1989), 0.5f)) : v_1989);
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b289(V *E, V t_2044) {
return js_arr(Vs({ N((num(idx(t_2044, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_2044, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b290(V *E, V t_2045) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ N(((num(idx(t_2045, 0)) * num(E[1])) / 1.1f)), idx(t_2045, 1) }));
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b291(V *E, V t_2048, V i_2049) {
V b_2050 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_1648, i_2049), 0), idx(idx(BASE_1648, js_add(i_2049, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_1648, i_2049), 1), idx(idx(BASE_1648, js_add(i_2049, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_2050;
return js_arr(Vs({ js_add(idx(b_2050, 0), ((num(idx(t_2048, 0)) - num(idx(b_2050, 0))) * num(E[0]))), js_add(idx(b_2050, 1), ((num(idx(t_2048, 1)) - num(idx(b_2050, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b292(V *E, V t_2051) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ N((((num(idx(t_2051, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_2051, 1)) * num(E[2])) / 1.02f)) }));
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b293(V *E, V t_2052, V i_2053) {
return js_arr(Vs({ idx(t_2052, 0), js_call(mix_1604, 3, Vs({ idx(idx(FRONT_1650, i_2053), 1), idx(t_2052, 1), js_call(cl_1605, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b294(V *E, V t_2054) {
V q_2055 = js_mcall(E[0], W[838], M_none, 3, Vs({ idx(t_2054, 0), idx(t_2054, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_2054, 0)) * num(idx(t_2054, 0)))) - (num(idx(t_2054, 1)) * num(idx(t_2054, 1))))))) })); (void)q_2055;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2055, 0), idx(q_2055, 1) }));
return UNDEF;
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b295(V *E, V t_2058) {
V q_2059 = js_mcall(E[0], W[838], M_none, 3, Vs({ idx(t_2058, 0), idx(t_2058, 1), idx(t_2058, 2) })); (void)q_2059;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2059, 0), idx(q_2059, 1) }));
return UNDEF;
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b269(V a_1875, V b_1876) {
return js_arr(Vs({ N((num(js_add(idx(a_1875, 0), idx(b_1876, 0))) / (float)(2))), N((num(js_add(idx(a_1875, 1), idx(b_1876, 1))) / (float)(2))) }), 2);
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b268(V p_1862, float n_1863) {
V o_1864 = js_arr(nullptr, 0); (void)o_1864;
float N_1865 = js_len(p_1862); (void)N_1865;
{ int i_1866 = 0; (void)i_1866; for (; (((float)(i_1866) < N_1865)); i_1866++) { V a_1867 = idx(p_1862, fmodf((((float)(i_1866) + N_1865) - (float)(1)), N_1865)); (void)a_1867;
V b_1868 = idx(p_1862, i_1866); (void)b_1868;
V c_1869 = idx(p_1862, fmodf((float)((i_1866 + 1)), N_1865)); (void)c_1869;
V m_1870 = b269(a_1867, b_1868); (void)m_1870;
V e_1871 = b269(b_1868, c_1869); (void)e_1871;
{ int k_1872 = 0; (void)k_1872; for (; (((float)(k_1872) < n_1863)); k_1872++) { float t_1873 = ((float)(k_1872) / n_1863); (void)t_1873;
float u_1874 = ((float)(1) - t_1873); (void)u_1874;
(void)js_mcall(o_1864, W[221], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1874 * u_1874) * num(idx(m_1870, 0))) + ((((float)(2) * u_1874) * t_1873) * num(idx(b_1868, 0)))) + ((t_1873 * t_1873) * num(idx(e_1871, 0))))), N(((((u_1874 * u_1874) * num(idx(m_1870, 1))) + ((((float)(2) * u_1874) * t_1873) * num(idx(b_1868, 1)))) + ((t_1873 * t_1873) * num(idx(e_1871, 1))))) }), 2) })); } } } }
return o_1864;
return UNDEF;
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b287(V B_1977, V H_1978, V back_1979) {
V h_1980 = idx(HAIR_1641, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_1977, W[769], &C[1128]), S(W[161]) }))); (void)h_1980;
V c_1981 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_1977, W[769], &C[1129]), S(W[161]) })); (void)c_1981;
V hat_1982 = idx(HATS_1642, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_1977, W[769], &C[1130]), S(W[160]) }))); (void)hat_1982;
V L_1983 = b277(num(get(get(get(B_1977, W[769], &C[1131]), W[161], &C[1132]), W[27], &C[1133]))); (void)L_1983;
V W_1984 = b278(num(get(get(get(B_1977, W[769], &C[1134]), W[161], &C[1135]), W[24], &C[1136]))); (void)W_1984;
bool low_1985 = eq(hat_1982, N((float)(1))); (void)low_1985;
float fat_1986 = ((float)(1) + ((num(({ auto t_2911 = get(h_1980, W[860], &C[1137]); tru(t_2911) ? t_2911 : N((float)(1)); })) - (float)(1)) * num(W_1984))); (void)fat_1986;
V F_1987 = js_fn(w288, Vs({ val(low_1985) }), 1); (void)F_1987;
bool front_1988 = (num(idx(get(H_1978, W[787], &C[1138]), 2)) >= (float)(0)); (void)front_1988;
if (tru(get(h_1980, W[861], &C[1139]))) { float R_1990 = ((1.18f + (0.42f * num(L_1983))) * ((low_1985) ? 0.92f : (float)(1))); (void)R_1990;
V q_1991 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((float)(0)), N(((low_1985) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_1991;
V o_1992 = js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(q_1991, 0), idx(q_1991, 1) })); (void)o_1992;
if ((eq(back_1979, B(front_1988)))) { (void)b245(idx(o_1992, 0), idx(o_1992, 1), N(((R_1990 * (0.8f + (0.2f * num(W_1984)))) * num(get(H_1978, W[836], &C[1140])))), c_1981); } }
{ V l_2912 = ({ auto t_2915 = get(h_1980, W[862], &C[1141]); tru(t_2915) ? t_2915 : js_arr(nullptr, 0); }); if (l_2912.t != T_OBJ || l_2912.o->kind != K_ARR) js_bad("for of"); else for (int i_2913 = 0; i_2913 < l_2912.o->n; i_2913++) { V t_2914 = l_2912.o->v[i_2913]; V x_1993 = idx(t_2914, 0); (void)x_1993; V y_1994 = idx(t_2914, 1); (void)y_1994; V z_1995 = idx(t_2914, 2); (void)z_1995; V r_1996 = idx(t_2914, 3); (void)r_1996; { if (((low_1985) && ((num(y_1994) > 0.5f)))) { continue; }
float k_1997 = (num(r_1996) * num(W_1984)); (void)k_1997;
V q_1998 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((num(x_1993) * ((float)(1) + (0.25f * (num(W_1984) - (float)(1)))))), js_add(y_1994, ((num(W_1984) - (float)(1)) * 0.3f)), z_1995 })); (void)q_1998;
V o_1999 = js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(q_1998, 0), idx(q_1998, 1) })); (void)o_1999;
if ((eq(B((num(idx(q_1998, 2)) < (float)(0))), back_1979))) { (void)b245(idx(o_1999, 0), idx(o_1999, 1), N((k_1997 * num(get(H_1978, W[836], &C[1142])))), b239(c_1981, N(0.06f))); } } } }
if (tru(get(h_1980, W[863], &C[1143]))) { float R_2000 = (0.27f * num(W_1984)); (void)R_2000;
float far_2001 = ((float)(1) + (0.1f * num(L_1983))); (void)far_2001;
{ int k_2002 = 0; (void)k_2002; for (; ((k_2002 < 3)); k_2002++) { V y_2003 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_2002); (void)y_2003;
V n_2004 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_2002); (void)n_2004;
if (((low_1985) && tru(k_2002))) { break; }
{ int i_2005 = 0; (void)i_2005; for (; (((float)(i_2005) < num(n_2004))); i_2005++) { float a_2006 = ((((float)(i_2005) / num(n_2004)) * TAU_1607) + ((float)(k_2002) * 0.3f)); (void)a_2006;
float r_2007 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_2003) * num(y_2003))))) * far_2001) + ((((float)(k_2002) == (float)(1))) ? 0.1f : (float)(0))); (void)r_2007;
float lower_2008 = ((((fabsf((((a_2006 > PI_1606)) ? (a_2006 - TAU_1607) : a_2006)) > 1.2f)) && (((float)(k_2002) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_2008;
V q_2009 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((sinf(a_2006) * (r_2007 + (lower_2008 * 0.4f)))), N(((num(y_2003) - lower_2008) + ((((float)(k_2002) == (float)(2))) ? (0.12f * num(L_1983)) : (float)(0)))), N((cosf(a_2006) * (r_2007 + (lower_2008 * 0.4f)))) })); (void)q_2009;
if ((eq(B((num(idx(q_2009, 2)) < (float)(0))), back_1979))) { V o_2010 = js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(q_2009, 0), idx(q_2009, 1) })); (void)o_2010;
(void)b245(idx(o_2010, 0), idx(o_2010, 1), N((((R_2000 * ((((float)(k_2002) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_1604, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_1977, W[769], &C[1144]), W[161], &C[1145]), W[27], &C[1146]) })))) * num(get(H_1978, W[836], &C[1147])))), c_1981); } } } } } }
if ((tru(get(h_1980, W[864], &C[1148])) && !(low_1985))) { float d_2011 = ((num(L_1983) * 0.5f) * (0.7f + (0.3f * num(W_1984)))); (void)d_2011;
{ V l_2916 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2916.t != T_OBJ || l_2916.o->kind != K_ARR) js_bad("for of"); else for (int i_2917 = 0; i_2917 < l_2916.o->n; i_2917++) { V t_2918 = l_2916.o->v[i_2917]; V y_2012 = idx(t_2918, 0); (void)y_2012; V n_2013 = idx(t_2918, 1); (void)n_2013; { { int i_2014 = 0; (void)i_2014; for (; (((float)(i_2014) < num(n_2013))); i_2014++) { V a_2015 = js_add((((float)(i_2014) / num(n_2013)) * TAU_1607), y_2012); (void)a_2015;
float k_2016 = sqrtf(((float)(1) - (num(y_2012) * num(y_2012)))); (void)k_2016;
float ff_2017 = (cosf(num(a_2015)) * k_2016); (void)ff_2017;
V q_2018 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((sinf(num(a_2015)) * k_2016)), y_2012, N(ff_2017) })); (void)q_2018;
if (((!eq(B((num(idx(q_2018, 2)) < (float)(0))), back_1979)) || (((num(y_2012) < 0.5f)) && ((ff_2017 > 0.3f))))) { continue; }
float t_2019 = ((float)(1) + d_2011); (void)t_2019;
V tip_2020 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N(((sinf(num(a_2015)) * k_2016) * t_2019)), N(((num(y_2012) * t_2019) + (0.1f * d_2011))), N((ff_2017 * t_2019)) })); (void)tip_2020;
V p_2021 = js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(tip_2020, 0), idx(tip_2020, 1) })); (void)p_2021;
V m_2022 = js_mcall(H_1978, W[837], M_none, 2, Vs({ N((num(idx(q_2018, 0)) * 0.96f)), N((num(idx(q_2018, 1)) * 0.96f)) })); (void)m_2022;
V v_2023 = js_arr(Vs({ N((num(idx(p_2021, 0)) - num(idx(m_2022, 0)))), N((num(idx(p_2021, 1)) - num(idx(m_2022, 1)))) }), 2); (void)v_2023;
float l_2024 = ({ auto t_2919 = ({ V t_2920 = ({ V t_2921 = js_arr(nullptr, 0); js_push_all(t_2921, v_2023); t_2921; }); js_hypot(t_2920.o->n, t_2920.o->v); }); tru(t_2919) ? t_2919 : (float)(1); }); (void)l_2024;
float w_2025 = ((0.24f * num(W_1984)) * num(get(H_1978, W[836], &C[1149]))); (void)w_2025;
V e_2026 = js_arr(Vs({ N((((-num(idx(v_2023, 1))) / l_2024) * w_2025)), N(((num(idx(v_2023, 0)) / l_2024) * w_2025)) }), 2); (void)e_2026;
(void)b244(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_2022, 0), idx(e_2026, 0)), js_add(idx(m_2022, 1), idx(e_2026, 1)) }), 2), p_2021, js_arr(Vs({ N((num(idx(m_2022, 0)) - num(idx(e_2026, 0)))), N((num(idx(m_2022, 1)) - num(idx(e_2026, 1)))) }), 2) }), 3), c_1981, N((0.06f * num(get(H_1978, W[836], &C[1150]))))); } } } } } }
if ((tru(get(h_1980, W[865], &C[1151])) && !(low_1985))) { V o_2027 = js_arr(nullptr, 0); (void)o_2027;
{ int i_2028 = 0; (void)i_2028; for (; ((i_2028 <= 10)); i_2028++) { V a_2029 = js_call(mix_1604, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_2028) / (float)(10))) })); (void)a_2029;
float y_2030 = cosf(num(a_2029)); (void)y_2030;
float z_2031 = (-sinf(num(a_2029))); (void)z_2031;
float t_2032 = ((float)(1) + ((0.55f * num(L_1983)) * (0.75f + (0.25f * (float)((i_2028 % 2)))))); (void)t_2032;
V q_2033 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((float)(0)), N((y_2030 * 0.97f)), N((z_2031 * 0.97f)) })); (void)q_2033;
V s_2034 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((float)(0)), N((y_2030 * t_2032)), N((z_2031 * t_2032)) })); (void)s_2034;
(void)js_mcall(o_2027, W[221], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(q_2033, 0), idx(q_2033, 1) })), js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(s_2034, 0), idx(s_2034, 1) })), idx(q_2033, 2) }), 3) })); } }
{ int i_2035 = 0; (void)i_2035; for (; (((float)(i_2035) < js_len(o_2027))); i_2035++) { if ((eq(B((num(idx(idx(o_2027, i_2035), 2)) < (float)(0))), back_1979))) { (void)b243(js_arr(Vs({ idx(idx(o_2027, i_2035), 0), idx(idx(o_2027, i_2035), 1) }), 2), N(((0.27f * num(W_1984)) * num(get(H_1978, W[836], &C[1152])))), c_1981, UNDEF); } } }
if (!tru(back_1979)) { { int i_2036 = 1; (void)i_2036; for (; (((float)(i_2036) < js_len(o_2027))); i_2036++) { if ((((num(idx(idx(o_2027, i_2036), 2)) >= (-0.1f))) && ((num(idx(idx(o_2027, (i_2036 - 1)), 2)) >= (-0.1f))))) { (void)b243(js_arr(Vs({ idx(idx(o_2027, (i_2036 - 1)), 0), idx(idx(o_2027, i_2036), 0) }), 2), N(((0.3f * num(W_1984)) * num(get(H_1978, W[836], &C[1153])))), c_1981, UNDEF); } } } } }
if (tru(back_1979)) { return UNDEF; }
if ((tru(get(h_1980, W[96], &C[1154])) && (!eq(get(h_1980, W[96], &C[1155]), S(W[866]))))) { (void)b259(H_1978, idx(LINE_1640, get(h_1980, W[96], &C[1156])), fat_1986, (tru(get(h_1980, W[867], &C[1157])) ? b236(({ auto t_2922 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_1977, W[769], &C[1158]), S(W[310]) })); tru(t_2922) ? c_1981 : t_2922; }), idx(get(get(P_1595, W[628], &C[1159]), W[449], &C[1160]), get(get(get(B_1977, W[769], &C[1161]), W[310], &C[1162]), W[309], &C[1163])), N(0.35f)) : c_1981), UNDEF); }
if (tru(get(h_1980, W[868], &C[1164]))) { (void)b259(H_1978, get(LINE_1640, W[869], &C[1165]), 1.015f, b236(c_1981, idx(get(get(P_1595, W[628], &C[1166]), W[449], &C[1167]), get(get(get(B_1977, W[769], &C[1168]), W[310], &C[1169]), W[309], &C[1170])), N(0.55f)), UNDEF);
(void)b259(H_1978, get(LINE_1640, W[269], &C[1171]), fat_1986, c_1981, UNDEF); }
if (tru(get(h_1980, W[870], &C[1172]))) { { int k_2037 = (-4); (void)k_2037; for (; ((k_2037 <= 4)); k_2037++) { V o_2038 = js_arr(nullptr, 0); (void)o_2038;
{ int i_2039 = 0; (void)i_2039; for (; ((i_2039 <= 10)); i_2039++) { V a_2040 = js_call(mix_1604, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_2039) / (float)(10))) })); (void)a_2040;
float x_2041 = ((float)(k_2037) * 0.2f); (void)x_2041;
float e_2042 = sqrtf(mx((float)(0), ((float)(1) - (x_2041 * x_2041)))); (void)e_2042;
V q_2043 = js_mcall(H_1978, W[838], M_none, 3, Vs({ N((x_2041 * 1.02f)), N(((cosf(num(a_2040)) * e_2042) * 1.03f)), N(((sinf(num(a_2040)) * e_2042) * 1.03f)) })); (void)q_2043;
if (((num(idx(q_2043, 2)) > (float)(0)))) { (void)js_mcall(o_2038, W[221], M_push, 1, Vs({ js_mcall(H_1978, W[837], M_none, 2, Vs({ idx(q_2043, 0), idx(q_2043, 1) })) })); } } }
(void)b243(o_2038, N(((0.05f * num(W_1984)) * num(get(H_1978, W[836], &C[1173])))), b236(c_1981, idx(get(get(P_1595, W[628], &C[1174]), W[449], &C[1175]), get(get(get(B_1977, W[769], &C[1176]), W[310], &C[1177]), W[309], &C[1178])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_1980, W[871], &C[1179])) && !(low_1985))) { (void)b244(js_mcall(b284(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[248], M_map, 1, Vs({ js_fn(w289, Vs({ L_1983 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[248], M_map, 1, Vs({ js_fn(w290, Vs({ H_1978, val(fat_1986) }), 2) })), c_1981, UNDEF); }
if (tru(get(h_1980, W[872], &C[1180]))) { int m_2046 = (tru(get(H_1978, W[840], &C[1181])) ? (-1) : 1); (void)m_2046;
if (!(low_1985)) { V T_2047 = js_mcall(TIPS_1649, W[248], M_map, 1, Vs({ js_fn(w291, Vs({ L_1983 }), 1) })); (void)T_2047;
(void)b244(js_mcall(js_mcall(b284(T_2047, BASE_1648, (float)((-1))), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[248], M_map, 1, Vs({ js_fn(w292, Vs({ H_1978, val(m_2046), val(fat_1986) }), 3) })), c_1981, UNDEF); }
if (((num(idx(get(H_1978, W[787], &C[1182]), 2)) > 0.1f))) { (void)b244(js_mcall(js_mcall(b284(js_mcall(DROP_1651, W[248], M_map, 1, Vs({ js_fn(w293, Vs({ L_1983 }), 1) })), FRONT_1650, (-0.6f)), W[249], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[248], M_map, 1, Vs({ js_fn(w294, Vs({ H_1978 }), 1) })), c_1981, UNDEF); } }
if (((tru(get(h_1980, W[873], &C[1183])) && !(low_1985)) && ((num(idx(get(H_1978, W[787], &C[1184]), 2)) > (-0.4f))))) { float k_2056 = (num(L_1983) * 0.9f); (void)k_2056;
V o_2057 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_2056))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_2056))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_2056))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[248], M_map, 1, Vs({ js_fn(w295, Vs({ H_1978 }), 1) })); (void)o_2057;
(void)b244(b268(o_2057, (float)(4)), c_1981, UNDEF); }
return UNDEF;
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b298(V c_2065, V w_2066, V p_2923) {
V p_2067 = p_2923; (void)p_2067; (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ idx(p_2067, 0), idx(p_2067, 1) }));
if (((js_len(p_2067) == (float)(6)))) { (void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ idx(p_2067, 2), idx(p_2067, 3), idx(p_2067, 4), idx(p_2067, 5) })); } else { if (((js_len(p_2067) == (float)(8)))) { (void)({ V t_2924 = g_1619; V t_2925 = ({ V t_2926 = js_arr(nullptr, 0); js_push_all(t_2926, js_mcall(p_2067, W[254], M_slice, 1, Vs({ N((float)(2)) }))); t_2926; }); js_mcall(t_2924, W[280], M_bezierCurveTo, t_2925.o->n, t_2925.o->v); }); } else { { int i_2068 = 2; (void)i_2068; for (; (((float)(i_2068) < js_len(p_2067))); ({ auto t_2927 = (i_2068 + 2); i_2068 = t_2927; t_2927; })) { (void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ idx(p_2067, i_2068), idx(p_2067, (i_2068 + 1)) })); } } } }
set(g_1619, W[214], w_2066, &C[1185]);
set(g_1619, W[216], c_2065, &C[1186]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr);
return UNDEF;
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b300(float r_2074) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)(0)), N((r_2074 * 0.9f)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N(((-r_2074) * 1.5f)), N(((-r_2074) * 0.1f)), N(((-r_2074) * 0.8f)), N(((-r_2074) * 1.15f)), N((float)(0)), N(((-r_2074) * 0.42f)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N((r_2074 * 0.8f)), N(((-r_2074) * 1.15f)), N((r_2074 * 1.5f)), N(((-r_2074) * 0.1f)), N((float)(0)), N((r_2074 * 0.9f)) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b240(V h_1705) {
return (((b238(h_1705) < 0.45f)) ? PALE_1611 : DARK_1609);
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b299(float r_2069, float k_2070) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
{ int i_2071 = 0; (void)i_2071; for (; ((i_2071 < 10)); i_2071++) { float a_2072 = ((((float)(i_2071) / (float)(10)) * TAU_1607) - (PI_1606 / (float)(2))); (void)a_2072;
float q_2073 = (tru((i_2071 % 2)) ? (r_2069 * k_2070) : r_2069); (void)q_2073;
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((cosf(a_2072) * q_2073)), N((sinf(a_2072) * q_2073)) })); } }
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
return UNDEF;
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b301(V kind_2075, V m_2076, V c_2077, V skin_2078, float shut_2079, V look_2080) {
V lid_2081 = b239(skin_2078, N(0.5f)); (void)lid_2081;
V ink_2082 = (((b238(skin_2078) < 0.3f)) ? PALE_1611 : DARK_1609); (void)ink_2082;
if ((eq(kind_2075, S(W[473])))) { if (((num(m_2076) > (float)(0)))) { shut_2079 = (float)(1); }
kind_2075 = S(W[317]); }
if ((eq(kind_2075, S(W[471])))) { (void)b298(ink_2082, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_2079 > 0.75f))) { (void)b298(ink_2082, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_2079 * 0.9f))) }));
V x_2083 = val((num(idx(look_2080, 0)) * 0.28f)); (void)x_2083; V y_2084 = val((num(idx(look_2080, 1)) * 0.28f)); (void)y_2084;
if ((eq(kind_2075, S(W[319])))) { if (((fabsf((b238(c_2077) - b238(skin_2078))) < 0.22f))) { (void)b245(N((float)(0)), N((float)(0)), N(1.16f), (((b238(c_2077) < 0.5f)) ? PALE_1611 : DARK_1609)); }
(void)b245(N((float)(0)), N((float)(0)), N((float)(1)), c_2077);
(void)b245(x_2083, y_2084, N(0.44f), (((b238(c_2077) < 0.6f)) ? PALE_1611 : DARK_1609)); } else { if ((eq(kind_2075, S(W[470])))) { if (((fabsf((b238(c_2077) - b238(skin_2078))) < 0.15f))) { (void)b245(N((float)(0)), N((float)(0)), N(0.72f), PALE_1611); }
(void)b245(x_2083, y_2084, N(0.55f), c_2077); } else { if ((eq(kind_2075, S(W[474])))) { (void)b300(1.25f);
set(g_1619, W[215], c_2077, &C[1187]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } else { if ((eq(kind_2075, S(W[475])))) { (void)b245(N((float)(0)), N((float)(0)), N((float)(1)), PALE_1611);
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
{ int i_2085 = 0; (void)i_2085; for (; ((i_2085 <= 40)); i_2085++) { float a_2086 = ((((float)(i_2085) / (float)(40)) * 4.6f) * PI_1606); (void)a_2086;
float q_2087 = ((0.85f * (float)(i_2085)) / (float)(40)); (void)q_2087;
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((cosf(a_2086) * q_2087)), N((sinf(a_2086) * q_2087)) })); } }
set(g_1619, W[214], val(0.17f), &C[1188]);
set(g_1619, W[216], c_2077, &C[1189]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); } else { if ((eq(kind_2075, S(W[476])))) { (void)b245(N((float)(0)), N((float)(0)), N((float)(1)), c_2077);
{ V l_2928 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2928.t != T_OBJ || l_2928.o->kind != K_ARR) js_bad("for of"); else for (int i_2929 = 0; i_2929 < l_2928.o->n; i_2929++) { V t_2930 = l_2928.o->v[i_2929]; V a_2088 = idx(t_2930, 0); (void)a_2088; V b_2089 = idx(t_2930, 1); (void)b_2089; { (void)b245(a_2088, b_2089, N(0.16f), b240(c_2077)); } } } } else { if ((eq(kind_2075, S(W[472])))) { (void)b299(1.3f, 0.45f);
set(g_1619, W[214], val(0.2f), &C[1190]);
set(g_1619, W[215], ({ auto t_2931 = c_2077; set(g_1619, W[216], t_2931, &C[1191]); t_2931; }), &C[1192]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); } else { bool almond_2090 = ((eq(kind_2075, S(W[379]))) || (eq(kind_2075, S(W[381])))); (void)almond_2090;
float R_2091 = ((eq(kind_2075, S(W[380]))) ? 1.28f : (float)(1)); (void)R_2091;
if ((almond_2090)) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_2076) * 0.22f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_2076)) * 0.22f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_2076) * 0.22f)) }));
set(g_1619, W[215], PALE_1611, &C[1193]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[227], M_clip, 0, nullptr); } else { (void)b245(N((float)(0)), N((float)(0)), N(R_2091), PALE_1611); }
if ((eq(kind_2075, S(W[381])))) { (void)b245(x_2083, y_2084, N(0.8f), c_2077);
(void)b246(x_2083, y_2084, N(0.2f), N(0.66f), N((float)(0)), DARK_1609); } else { (void)b245(x_2083, y_2084, N(((eq(kind_2075, S(W[380]))) ? 0.92f : 0.62f)), c_2077);
(void)b245(x_2083, y_2084, N(((eq(kind_2075, S(W[380]))) ? 0.5f : 0.32f)), (((b238(c_2077) < 0.2f)) ? S(W[874]) : DARK_1609));
(void)b245(N((num(x_2083) - (0.22f * R_2091))), N((num(y_2084) - (0.26f * R_2091))), N((0.17f * R_2091)), PALE_1611); } } } } } } }
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
if ((eq(kind_2075, S(W[348])))) { { V l_2932 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2932.t != T_OBJ || l_2932.o->kind != K_ARR) js_bad("for of"); else for (int i_2933 = 0; i_2933 < l_2932.o->n; i_2933++) { V t_2934 = l_2932.o->v[i_2933]; V a_2092 = idx(t_2934, 0); (void)a_2092; V l_2093 = idx(t_2934, 1); (void)l_2093; { V q_2094 = (((num(m_2076) > (float)(0))) ? a_2092 : N((PI_1606 - num(a_2092)))); (void)q_2094;
(void)b298(ink_2082, N(0.17f), js_arr(Vs({ N((cosf(num(q_2094)) * 1.02f)), N((sinf(num(q_2094)) * 1.02f)), N((cosf(num(q_2094)) * num(js_add(1.02f, l_2093)))), N(((sinf(num(q_2094)) * num(js_add(1.02f, l_2093))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_2075, S(W[379]))) || (eq(kind_2075, S(W[348]))))) { (void)b298(ink_2082, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_2075, S(W[379]))) ? (num(m_2076) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_2075, S(W[379]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_2075, S(W[379]))) ? ((-num(m_2076)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_2075, S(W[477])))) { (void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ m_2076, N((float)(1)) }));
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], skin_2078, &C[1194]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)b298(ink_2082, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr); }
if ((eq(kind_2075, S(W[469])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_1606), N(TAU_1607) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], b239(skin_2078, N(0.16f)), &C[1195]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)b298(lid_2081, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b302(V kind_2095, V m_2096, V c_2097) {
V b_2098 = idx(js_objlit(KT[272], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_2095); (void)b_2098;
if (!tru(b_2098)) { return UNDEF; }
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ m_2096, N((float)(1)) }));
if ((eq(kind_2095, S(W[321])))) { (void)b298(c_2097, idx(b_2098, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b298(c_2097, idx(b_2098, 0), js_arr(Vs({ N(((eq(kind_2095, S(W[483]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_2098, 2), ((eq(kind_2095, S(W[483]))) ? 0.06f : (float)(0))), idx(b_2098, 3), idx(b_2098, 4), idx(b_2098, 5), idx(b_2098, 6) }), 6)); }
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b303(V kind_2099, V c_2100, V dark_2101) {
if ((eq(kind_2099, S(W[322])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.09f), c_2100); }
if ((eq(kind_2099, S(W[385])))) { (void)b298(c_2100, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_2099, S(W[386])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], ({ auto t_2935 = c_2100; set(g_1619, W[216], t_2935, &C[1196]); t_2935; }), &C[1197]);
set(g_1619, W[214], val(0.06f), &C[1198]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
if ((eq(kind_2099, S(W[352])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_1619, W[215], c_2100, &C[1199]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); }
if ((eq(kind_2099, S(W[465])))) { (void)b246(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_2100);
(void)b245(N((-0.1f)), N(0.06f), N(0.035f), dark_2101);
(void)b245(N(0.1f), N(0.06f), N(0.035f), dark_2101); }
if ((eq(kind_2099, S(W[488])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.2f), S(W[330]));
(void)b245(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[436])); }
if ((eq(kind_2099, S(W[381])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], ({ auto t_2936 = S(W[875]); set(g_1619, W[216], t_2936, &C[1200]); t_2936; }), &C[1201]);
set(g_1619, W[214], val(0.05f), &C[1202]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr);
(void)b298(dark_2101, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_2099, S(W[485])))) { (void)b245(N((float)(0)), N(0.02f), N(0.21f), c_2100); }
if ((eq(kind_2099, S(W[486])))) { (void)b298(c_2100, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_2099, S(W[487])))) { (void)b298(c_2100, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b245(N((-0.06f)), N(0.06f), N(0.03f), dark_2101);
(void)b245(N(0.06f), N(0.06f), N(0.03f), dark_2101); }
if ((eq(kind_2099, S(W[470])))) { (void)b245(N((-0.07f)), N(0.04f), N(0.038f), c_2100);
(void)b245(N(0.07f), N(0.04f), N(0.038f), c_2100); }
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b305(V *E, V w_2109, float h_2110, V y_2111, V teeth_2112) {
if (y_2111.t == T_UNDEF) y_2111 = N((float)(0)); (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-num(w_2109))), y_2111 }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_2111) - (h_2110 * 0.25f))), w_2109, y_2111 }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ w_2109, js_add(y_2111, (h_2110 * 1.25f)), N((-num(w_2109))), js_add(y_2111, (h_2110 * 1.25f)), N((-num(w_2109))), y_2111 }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], E[0], &C[1203]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[227], M_clip, 0, nullptr);
(void)b246(N((float)(0)), js_add(y_2111, (h_2110 * 1.02f)), N((num(w_2109) * 0.6f)), N((h_2110 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_2112)) { set(g_1619, W[215], PALE_1611, &C[1204]);
(void)js_mcall(g_1619, W[229], M_fillRect, 4, Vs({ N((-num(w_2109))), N((num(y_2111) - (h_2110 * 0.3f))), N(((float)(2) * num(w_2109))), N((h_2110 * 0.46f)) })); }
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_1619, W[214], val(0.14f), &C[1205]);
set(g_1619, W[216], E[2], &C[1206]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b304(V kind_2102, V c_2103, V ink_2104, float open_2105) {
V IN_2106 = S(W[876]); (void)IN_2106;
V TONGUE_2107 = S(W[877]); (void)TONGUE_2107;
V hole_2108 = js_fn(w305, Vs({ IN_2106, TONGUE_2107, c_2103, ink_2104 }), 4); (void)hole_2108;
if ((((open_2105 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[383]), S(W[493]), S(W[382]), S(W[492]) }), 4), W[247], M_includes, 1, Vs({ kind_2102 }))))) { (void)js_call(hole_2108, 3, Vs({ N((0.55f + (0.25f * open_2105))), N((0.5f + open_2105)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_2102, S(W[323])))) { (void)b298(c_2103, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_2102, S(W[384])))) { (void)b298(c_2103, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_2102, S(W[377])))) { (void)b298(c_2103, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_2102, S(W[494])))) { (void)b298(c_2103, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_2102, S(W[491])))) { (void)b298(c_2103, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_2102, S(W[496])))) { (void)b245(N((float)(0)), N(0.05f), N(0.26f), c_2103);
(void)b245(N((float)(0)), N(0.05f), N(0.11f), IN_2106); }
if ((eq(kind_2102, S(W[497])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_1619, W[214], val(0.17f), &C[1207]);
set(g_1619, W[216], c_2103, &C[1208]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
if (((eq(kind_2102, S(W[498]))) || (eq(kind_2102, S(W[499]))))) { set(g_1619, W[215], PALE_1611, &C[1209]);
if ((eq(kind_2102, S(W[498])))) { (void)js_mcall(g_1619, W[229], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_1619, W[229], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2937 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2937.t != T_OBJ || l_2937.o->kind != K_ARR) js_bad("for of"); else for (int i_2938 = 0; i_2938 < l_2937.o->n; i_2938++) { V m_2113 = l_2937.o->v[i_2938]; (void)m_2113; { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((num(m_2113) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((num(m_2113) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((num(m_2113) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } } } }
(void)b298(c_2103, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_2102, S(W[499]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_2102, S(W[383])))) { (void)js_call(hole_2108, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_2105))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_2102, S(W[493])))) { (void)b246(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_2105))), N((float)(0)), IN_2106);
(void)b246(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_2107); }
if (((eq(kind_2102, S(W[382]))) || (eq(kind_2102, S(W[495]))))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], PALE_1611, &C[1210]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
if ((eq(kind_2102, S(W[495])))) { (void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[227], M_clip, 0, nullptr);
set(g_1619, W[215], IN_2106, &C[1211]);
(void)js_mcall(g_1619, W[229], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr); }
set(g_1619, W[214], val(0.13f), &C[1212]);
set(g_1619, W[216], c_2103, &C[1213]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
if ((eq(kind_2102, S(W[490])))) { V q_2114 = ((eq(c_2103, ink_2104)) ? b236(c_2103, S(W[435]), N(0.45f)) : c_2103); (void)q_2114;
set(g_1619, W[215], q_2114, &C[1214]);
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)b298(b239(q_2114, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_2102, S(W[492])))) { (void)b298(c_2103, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_1619, W[215], TONGUE_2107, &C[1215]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); }
return UNDEF;
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b270(float a_1877, V l_1878) {
a_1877 = fabsf(a_1877);
{ int i_1879 = 1; (void)i_1879; for (; (((float)(i_1879) < js_len(l_1878))); i_1879++) { if (((a_1877 <= num(idx(idx(l_1878, i_1879), 0))))) { V t_2940 = idx(l_1878, (i_1879 - 1)); V x0_1880 = idx(t_2940, 0); (void)x0_1880; V y0_1881 = idx(t_2940, 1); (void)y0_1881;
V t_2941 = idx(l_1878, i_1879); V x1_1882 = idx(t_2941, 0); (void)x1_1882; V y1_1883 = idx(t_2941, 1); (void)y1_1883;
float k_1884 = ((a_1877 - num(x0_1880)) / (num(x1_1882) - num(x0_1880))); (void)k_1884;
return js_call(mix_1604, 3, Vs({ y0_1881, y1_1883, N(((k_1884 * k_1884) * ((float)(3) - ((float)(2) * k_1884)))) })); } } }
return idx(idx(l_1878, (js_len(l_1878) - (float)(1))), 1);
return UNDEF;
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b308(V *E, V a_2124) {
return b270(num(a_2124), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b307(V top_2122, V side_2123) {
return js_fn(w308, Vs({ top_2122, side_2123 }), 2);
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b309(V *E) {
return b246(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309(E)); }
/* a function, avatar-draw.js:164 */
static V b310(V *E, V t_2128) {
V q_2129 = ({ V t_2947 = E[0]; V t_2948 = ({ V t_2949 = js_arr(nullptr, 0); js_push_all(t_2949, t_2128); t_2949; }); js_mcall(t_2947, W[838], M_none, t_2948.o->n, t_2948.o->v); }); (void)q_2129;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2129, 0), idx(q_2129, 1) }));
return UNDEF;
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b311(V *E) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_1619, W[215], E[1], &C[1227]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E)); }
/* a function, avatar-draw.js:166 */
static V b312(V *E) {
{ V l_2950 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2950.t != T_OBJ || l_2950.o->kind != K_ARR) js_bad("for of"); else for (int i_2951 = 0; i_2951 < l_2950.o->n; i_2951++) { V m_2130 = l_2950.o->v[i_2951]; (void)m_2130; { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((num(m_2130) * 0.24f)), N((-0.16f)), N(((num(m_2130) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((num(m_2130) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_1619, W[215], E[1], &C[1228]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312(E)); }
/* a function, avatar-draw.js:167 */
static V b313(V *E) {
{ V l_2953 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2953.t != T_OBJ || l_2953.o->kind != K_ARR) js_bad("for of"); else for (int i_2954 = 0; i_2954 < l_2953.o->n; i_2954++) { V m_2131 = l_2953.o->v[i_2954]; (void)m_2131; { (void)b298(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_2131) * 0.2f)), N(0.1f), N(((num(m_2131) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_2131) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E)); }
/* a function, avatar-draw.js:168 */
static V b314(V *E, V p_2959) {
V x_2134 = idx(p_2959, 0); (void)x_2134; V y_2135 = idx(p_2959, 1); (void)y_2135; V q_2136 = js_mcall(E[0], W[838], M_none, 3, Vs({ N(((num(E[1]) * num(x_2134)) * sqrtf(((float)(1) - ((num(y_2135) * num(y_2135)) * 0.8f))))), y_2135, N((((num(x_2134) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_2136;
return q_2136;
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b315(V *E, V q_2137) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2137, 0), idx(q_2137, 1) }));
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b306(V B_2115, V H_2116, V L_2117) {
V kind_2118 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2115, W[769], &C[1216]), S(W[324]) })); (void)kind_2118;
V c_2119 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2115, W[769], &C[1217]), S(W[324]) })); (void)c_2119;
V l_2120 = b277(num(get(get(get(B_2115, W[769], &C[1218]), W[324], &C[1219]), W[27], &C[1220]))); (void)l_2120;
if ((eq(kind_2118, S(W[325])))) { return UNDEF; }
V chin_2121 = js_fn(w307, nullptr, 0); (void)chin_2121;
if ((eq(kind_2118, S(W[501])))) { (void)({ auto a_2942 = H_2116; auto a_2943 = js_call(chin_2121, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2944 = 1.005f; auto a_2945 = b236(c_2119, idx(get(get(P_1595, W[628], &C[1221]), W[449], &C[1222]), get(get(get(B_2115, W[769], &C[1223]), W[310], &C[1224]), W[309], &C[1225])), N(0.68f)); auto a_2946 = N((float)(1)); b259(a_2942, a_2943, a_2944, a_2945, a_2946); }); }
if ((eq(kind_2118, S(W[508])))) { (void)b259(H_2116, js_call(chin_2121, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_2120))), c_2119, N((float)(1))); }
if ((eq(kind_2118, S(W[509])))) { (void)b258(H_2116, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w309, Vs({ l_2120, c_2119 }), 2), UNDEF); }
if (((eq(kind_2118, S(W[505]))) || (eq(kind_2118, S(W[506]))))) { (void)b259(H_2116, js_call(chin_2121, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_2120))), c_2119, N((float)(1)));
if (((eq(kind_2118, S(W[506]))) && ((num(idx(get(H_2116, W[787], &C[1226]), 2)) > (-0.2f))))) { float w_2125 = 0.62f; (void)w_2125;
float d_2126 = ((0.75f * num(l_2120)) + 0.1f); (void)d_2126;
V o_2127 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_2125)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_2125), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_2125 * 0.8f)), N(((float)((-1)) - (d_2126 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_2126)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_2125) * 0.8f)), N(((float)((-1)) - (d_2126 * 0.5f))), N(0.85f) }), 3) }), 5), W[248], M_map, 1, Vs({ js_fn(w310, Vs({ H_2116 }), 1) })); (void)o_2127;
(void)b244(b268(o_2127, (float)(4)), c_2119, UNDEF); } }
if ((eq(kind_2118, S(W[504])))) { (void)b258(H_2116, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w311, Vs({ l_2120, c_2119 }), 2), UNDEF); }
if ((((eq(kind_2118, S(W[502]))) || (eq(kind_2118, S(W[505])))) || (eq(kind_2118, S(W[506]))))) { (void)b258(H_2116, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w312, Vs({ l_2120, c_2119 }), 2), UNDEF); }
if ((eq(kind_2118, S(W[503])))) { (void)b258(H_2116, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w313, Vs({ c_2119, l_2120 }), 2), UNDEF); }
if ((eq(kind_2118, S(W[507])))) { { V l_2956 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2956.t != T_OBJ || l_2956.o->kind != K_ARR) js_bad("for of"); else for (int i_2957 = 0; i_2957 < l_2956.o->n; i_2957++) { V m_2132 = l_2956.o->v[i_2957]; (void)m_2132; { V o_2133 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_2120)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_2120)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[248], M_map, 1, Vs({ js_fn(w314, Vs({ H_2116, m_2132 }), 2) })); (void)o_2133;
if (((num(idx(idx(o_2133, 0), 2)) > (-0.25f)))) { (void)b244(js_mcall(o_2133, W[248], M_map, 1, Vs({ js_fn(w315, Vs({ H_2116 }), 1) })), c_2119, N((0.05f * num(get(H_2116, W[836], &C[1229]))))); } } } } }
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b316(V B_2138, V H_2139, float m_2140, V near_2141) {
V q_2142 = js_mcall(H_2139, W[838], M_none, 3, Vs({ N((m_2140 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_2142;
V kind_2143 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2138, W[769], &C[1230]), S(W[162]) })); (void)kind_2143;
if ((!eq(B((num(idx(q_2142, 2)) >= 0.15f)), near_2141))) { return UNDEF; }
float s_2144 = (num(b278(num(get(get(get(B_2138, W[769], &C[1231]), W[162], &C[1232]), W[24], &C[1233])))) * 0.22f); (void)s_2144;
V c_2145 = b239(idx(get(get(P_1595, W[628], &C[1234]), W[449], &C[1235]), get(get(get(B_2138, W[769], &C[1236]), W[310], &C[1237]), W[309], &C[1238])), N((tru(near_2141) ? 0.1f : 0.05f))); (void)c_2145;
V o_2146 = js_mcall(H_2139, W[837], M_none, 2, Vs({ idx(q_2142, 0), idx(q_2142, 1) })); (void)o_2146;
V w_2147 = js_call(mix_1604, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_2139, W[787], &C[1239]), 0)))) })); (void)w_2147;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(o_2146, 0), idx(o_2146, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ get(H_2139, W[835], &C[1240]) }));
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N((s_2144 * num(get(H_2139, W[836], &C[1241])))), N((s_2144 * num(get(H_2139, W[836], &C[1242])))) }));
if ((eq(kind_2143, S(W[378])))) { int d_2148 = (((num(idx(q_2142, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_2148;
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N(((float)((-d_2148)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2148) * 1.2f)), N(0.6f), N(((float)(d_2148) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2148) * 0.1f)), N((-1.1f)), N(((float)((-d_2148)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], c_2145, &C[1243]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } else { (void)b246(N((float)(0)), N((float)(0)), w_2147, N(1.12f), N((float)(0)), c_2145); }
if (tru(near_2141)) { (void)b246(N((float)(0)), N((float)(0)), N((num(w_2147) * 0.5f)), N(0.6f), N((float)(0)), b239(c_2145, N(0.18f))); }
if ((eq(kind_2143, S(W[519])))) { (void)b245(N((float)(0)), N(1.25f), N(0.34f), S(W[878])); }
if ((eq(kind_2143, S(W[520])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_1607) }));
set(g_1619, W[214], val(0.24f), &C[1244]);
set(g_1619, W[216], S(W[878]), &C[1245]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b318(V *E) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_1619, W[215], E[0], &C[1254]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318(E)); }
/* a function, avatar-draw.js:175 */
static V b319(V *E, V p_2960) {
V a_2165 = idx(p_2960, 0); (void)a_2165; V y_2166 = idx(p_2960, 1); (void)y_2166; return js_mcall(E[0], W[838], M_none, 3, Vs({ N((sinf(num(a_2165)) * 1.04f)), y_2166, N((cosf(num(a_2165)) * 1.04f)) }));
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b320(V q_2167) {
return ((num(idx(q_2167, 2)) > (-0.05f)));
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b321(V *E, V q_2168) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2168, 0), idx(q_2168, 1) }));
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b322(V *E) {
bool dark_2170 = (((eq(E[0], S(W[522]))) || (eq(E[0], S(W[472])))) || (eq(E[0], S(W[474])))); (void)dark_2170;
if ((eq(E[0], S(W[464])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[238], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[523])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[524])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_1606) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[522])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[472])))) { (void)b299(1.35f, 0.55f); } else { if ((eq(E[0], S(W[474])))) { (void)b300(1.25f); } else { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_1607) })); } } } } } }
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], ((dark_2170) ? E[2] : E[3]), &C[1259]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
set(g_1619, W[214], val(0.17f), &C[1260]);
set(g_1619, W[216], E[2], &C[1261]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr);
if ((dark_2170)) { (void)b298(S(W[880]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322(E)); }
/* glasses, avatar-draw.js:173 */
static V b317(V B_2149, V H_2150) {
V kind_2151 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2149, W[769], &C[1246]), S(W[326]) })); (void)kind_2151;
if ((eq(kind_2151, S(W[325])))) { return UNDEF; }
V c_2152 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2149, W[769], &C[1247]), S(W[326]) })); (void)c_2152;
V s_2153 = js_call(mix_1604, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_2149, W[769], &C[1248]), W[326], &C[1249]), W[24], &C[1250]) })); (void)s_2153;
float X_2154 = (0.4f * num(js_call(mix_1604, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_2149, W[769], &C[1251]), W[224], &C[1252]), W[28], &C[1253]) })))); (void)X_2154;
V glass_2155 = S(W[879]); (void)glass_2155;
if ((eq(kind_2151, S(W[528])))) { (void)b258(H_2150, N((-X_2154)), N(0.06f), (0.4f * num(s_2153)), js_fn(w318, Vs({ c_2152 }), 1), UNDEF);
V o_2156 = js_arr(nullptr, 0); (void)o_2156;
{ int i_2157 = 0; (void)i_2157; for (; ((i_2157 <= 14)); i_2157++) { V a_2158 = js_call(mix_1604, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2157) / (float)(14))) })); (void)a_2158;
V q_2159 = js_mcall(H_2150, W[838], M_none, 3, Vs({ N((sinf(num(a_2158)) * 1.02f)), N((0.22f + ((0.22f * num(a_2158)) / 1.5f))), N((cosf(num(a_2158)) * 1.f)) })); (void)q_2159;
if (((num(idx(q_2159, 2)) > (float)(0)))) { (void)js_mcall(o_2156, W[221], M_push, 1, Vs({ js_mcall(H_2150, W[837], M_none, 2, Vs({ idx(q_2159, 0), idx(q_2159, 1) })) })); } } }
(void)b243(o_2156, N((0.06f * num(get(H_2150, W[836], &C[1255])))), c_2152, UNDEF);
return UNDEF; }
if (((eq(kind_2151, S(W[526]))) || (eq(kind_2151, S(W[527]))))) { V o_2160 = js_arr(nullptr, 0); (void)o_2160;
{ int i_2162 = 0; (void)i_2162; for (; ((i_2162 <= 10)); i_2162++) { V a_2163 = js_call(mix_1604, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2162) / (float)(10))) })); (void)a_2163;
(void)js_mcall(o_2160, W[221], M_push, 1, Vs({ js_arr(Vs({ a_2163, N(((0.3f * num(s_2153)) + 0.06f)) }), 2) })); } }
{ int i_2164 = 10; (void)i_2164; for (; ((i_2164 >= 0)); i_2164--) { (void)js_mcall(o_2160, W[221], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_1604, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2164) / (float)(10))) })), N(((((-0.24f) * num(s_2153)) + 0.06f) + (0.1f * expf(((-powr((float)((i_2164 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_2161 = js_mcall(js_mcall(js_mcall(o_2160, W[248], M_map, 1, Vs({ js_fn(w319, Vs({ H_2150 }), 1) })), W[253], M_filter, 1, Vs({ js_fn(w320, nullptr, 0) })), W[248], M_map, 1, Vs({ js_fn(w321, Vs({ H_2150 }), 1) })); (void)p_2161;
if ((eq(kind_2151, S(W[527])))) { (void)b244(p_2161, c_2152, N((0.16f * num(get(H_2150, W[836], &C[1256])))));
(void)b244(p_2161, b236(c_2152, S(W[406]), N(0.75f)), N((0.01f * num(get(H_2150, W[836], &C[1257]))))); } else { (void)b244(p_2161, c_2152, N((0.04f * num(get(H_2150, W[836], &C[1258]))))); }
return UNDEF; }
{ V l_2961 = ((eq(kind_2151, S(W[525]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_2961.t != T_OBJ || l_2961.o->kind != K_ARR) js_bad("for of"); else for (int i_2962 = 0; i_2962 < l_2961.o->n; i_2962++) { V m_2169 = l_2961.o->v[i_2962]; (void)m_2169; { (void)b258(H_2150, N((num(m_2169) * X_2154)), N(0.06f), (0.4f * num(s_2153)), js_fn(w322, Vs({ kind_2151, m_2169, c_2152, glass_2155 }), 4), UNDEF); } } }
if ((eq(kind_2151, S(W[525])))) { V p_2171 = js_arr(Vs({ js_mcall(H_2150, W[839], M_none, 3, Vs({ N((X_2154 + (0.36f * num(s_2153)))), N((-0.05f)), N(0.85f) })), js_mcall(H_2150, W[839], M_none, 3, Vs({ N((X_2154 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_2150, W[839], M_none, 3, Vs({ N((X_2154 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_2171;
if (((num(idx(get(H_2150, W[787], &C[1262]), 2)) > 0.1f))) { (void)b243(p_2171, N((0.035f * num(get(H_2150, W[836], &C[1263])))), c_2152, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_2150, W[787], &C[1264]), 2)) > 0.1f))) { (void)b243(js_arr(Vs({ js_mcall(H_2150, W[839], M_none, 3, Vs({ N(((-X_2154) + (0.37f * num(s_2153)))), N(0.1f), N(0.96f) })), js_mcall(H_2150, W[839], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_2150, W[839], M_none, 3, Vs({ N((X_2154 - (0.37f * num(s_2153)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_2150, W[836], &C[1265])))), c_2152, UNDEF); }
{ V l_2964 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2964.t != T_OBJ || l_2964.o->kind != K_ARR) js_bad("for of"); else for (int i_2965 = 0; i_2965 < l_2964.o->n; i_2965++) { V m_2172 = l_2964.o->v[i_2965]; (void)m_2172; { V a_2173 = js_mcall(H_2150, W[838], M_none, 3, Vs({ N((num(m_2172) * (X_2154 + (0.37f * num(s_2153))))), N(0.12f), N(0.8f) })); (void)a_2173;
V b_2174 = js_mcall(H_2150, W[838], M_none, 3, Vs({ N((num(m_2172) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_2174;
if ((((num(idx(a_2173, 2)) > 0.1f)) || ((num(idx(b_2174, 2)) > 0.2f)))) { V p_2175 = js_mcall(H_2150, W[837], M_none, 2, Vs({ idx(a_2173, 0), idx(a_2173, 1) })); (void)p_2175;
V q_2176 = js_mcall(H_2150, W[837], M_none, 2, Vs({ idx(b_2174, 0), idx(b_2174, 1) })); (void)q_2176;
if (((num(idx(a_2173, 2)) > (-0.2f)))) { (void)b243(js_arr(Vs({ p_2175, q_2176 }), 2), N((0.07f * num(get(H_2150, W[836], &C[1266])))), c_2152, UNDEF); } } } } }
return UNDEF;
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b324(V *E) {
if ((eq(E[0], S(W[511])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b236(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[512])))) { { V l_2970 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_2970.t != T_OBJ || l_2970.o->kind != K_ARR) js_bad("for of"); else for (int i_2971 = 0; i_2971 < l_2970.o->n; i_2971++) { V t_2972 = l_2970.o->v[i_2971]; V x_2185 = idx(t_2972, 0); (void)x_2185; V y_2186 = idx(t_2972, 1); (void)y_2186; { (void)b245(N((num(E[3]) * num(x_2185))), y_2186, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[514])))) { (void)b298(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b298(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[472])))) { (void)b299((float)(1), 0.45f);
set(g_1619, W[215], E[2], &C[1272]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[516])))) { { V l_2973 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_2973.t != T_OBJ || l_2973.o->kind != K_ARR) js_bad("for of"); else for (int i_2974 = 0; i_2974 < l_2973.o->n; i_2974++) { V y_2187 = l_2973.o->v[i_2974]; (void)y_2187; { (void)b298(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_2187) * 0.3f))), N((num(E[3]) * 1.4f)), y_2187 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[513]))))) { (void)b245(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[515]))))) { (void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[238], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_1619, W[215], S(W[883]), &C[1273]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
set(g_1619, W[215], E[2], &C[1274]);
(void)js_mcall(g_1619, W[229], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[517]))))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_1619, W[215], S(W[441]), &C[1275]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); }
return UNDEF;
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324(E)); }
/* marks, avatar-draw.js:183 */
static V b323(V B_2177, V H_2178, V skin_2179) {
V kind_2180 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2177, W[769], &C[1267]), S(W[340]) })); (void)kind_2180;
if ((eq(kind_2180, S(W[325])))) { return UNDEF; }
V c_2181 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2177, W[769], &C[1268]), S(W[340]) })); (void)c_2181;
V s_2182 = b278(num(get(get(get(B_2177, W[769], &C[1269]), W[340], &C[1270]), W[24], &C[1271]))); (void)s_2182;
V ink_2183 = (((b238(skin_2179) < 0.3f)) ? b236(skin_2179, S(W[881]), N(0.6f)) : b236(skin_2179, S(W[882]), N(0.55f))); (void)ink_2183;
{ V l_2967 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2967.t != T_OBJ || l_2967.o->kind != K_ARR) js_bad("for of"); else for (int i_2968 = 0; i_2968 < l_2967.o->n; i_2968++) { V m_2184 = l_2967.o->v[i_2968]; (void)m_2184; { (void)b258(H_2178, N((num(m_2184) * 0.58f)), N((-0.24f)), (0.2f * num(s_2182)), js_fn(w324, Vs({ kind_2180, skin_2179, c_2181, m_2184, ink_2183 }), 5), UNDEF); } } }
return UNDEF;
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b326(V *E, V b_2194) {
return b323(b_2194, E[0], E[1]);
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b327(V *E, V b_2195) {
return b306(b_2195, E[0], UNDEF);
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b329(V *E) {
return b304(js_mcall(P_1595, W[23], M_none, 2, Vs({ get(E[0], W[769], &C[1287]), S(W[79]) })), E[1], E[2], num(get(get(E[3], W[197], &C[1288]), W[104], &C[1289])));
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329(E)); }
/* a function, avatar-draw.js:193 */
static V b328(V *E, V b_2196) {
V c_2197 = ({ auto t_2976 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2196, W[769], &C[1283]), S(W[79]) })); tru(t_2976) ? t_2976 : E[0]; }); (void)c_2197;
(void)b258(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_1604, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_2196, W[769], &C[1284]), W[79], &C[1285]), W[24], &C[1286]) })))), js_fn(w329, Vs({ b_2196, c_2197, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b331(V *E) {
return ({ auto a_2982 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(E[0], W[769], &C[1296]), S(W[224]) })); auto a_2983 = E[1]; auto a_2984 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(E[0], W[769], &C[1297]), S(W[224]) })); auto a_2985 = E[2]; auto a_2986 = mx(num(get(get(E[3], W[197], &C[1298]), W[204], &C[1299])), num(({ auto t_2980 = get(E[3], W[884], &C[1300]); tru(t_2980) ? t_2980 : N((float)(0)); }))); auto a_2987 = ({ auto t_2981 = get(E[3], W[105], &C[1301]); tru(t_2981) ? t_2981 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b301(a_2982, a_2983, a_2984, a_2985, a_2986, a_2987); });
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E)); }
/* a function, avatar-draw.js:194 */
static V b330(V *E, V b_2198) {
float X_2199 = (0.4f * num(js_call(mix_1604, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_2198, W[769], &C[1290]), W[224], &C[1291]), W[28], &C[1292]) })))); (void)X_2199;
float s_2200 = (0.285f * num(js_call(mix_1604, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_2198, W[769], &C[1293]), W[224], &C[1294]), W[24], &C[1295]) })))); (void)s_2200;
{ V l_2977 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2977.t != T_OBJ || l_2977.o->kind != K_ARR) js_bad("for of"); else for (int i_2978 = 0; i_2978 < l_2977.o->n; i_2978++) { V m_2201 = l_2977.o->v[i_2978]; (void)m_2201; { (void)b258(E[0], N((num(m_2201) * X_2199)), N(0.06f), s_2200, js_fn(w331, Vs({ b_2198, m_2201, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b333(V *E) {
return b302(E[0], E[1], E[2].o->v[0]);
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E)); }
/* a function, avatar-draw.js:195 */
static V b332(V *E, V b_2202) {
V kind_2203 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2202, W[769], &C[1302]), S(W[320]) })); (void)kind_2203;
Obj *c_2204 = box(js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2202, W[769], &C[1303]), S(W[320]) })));
if (((fabsf((b238(c_2204->v[0]) - b238(E[0]))) < 0.1f))) { bset(c_2204, b236(c_2204->v[0], ((tru(E[1])) ? PALE_1611 : DARK_1609), N(0.4f))); }
float up_2205 = ((0.44f + (0.1f * (num(get(get(get(b_2202, W[769], &C[1304]), W[224], &C[1305]), W[24], &C[1306])) - 0.5f))) + (0.1f * num(get(get(E[2], W[197], &C[1307]), W[104], &C[1308])))); (void)up_2205;
float X_2206 = (0.42f * num(js_call(mix_1604, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_2202, W[769], &C[1309]), W[224], &C[1310]), W[28], &C[1311]) })))); (void)X_2206;
{ V l_2988 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2988.t != T_OBJ || l_2988.o->kind != K_ARR) js_bad("for of"); else for (int i_2989 = 0; i_2989 < l_2988.o->n; i_2989++) { V m_2207 = l_2988.o->v[i_2989]; (void)m_2207; { (void)b258(E[3], N((num(m_2207) * X_2206)), N(up_2205), (0.27f * num(js_call(mix_1604, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_2202, W[769], &C[1312]), W[320], &C[1313]), W[24], &C[1314]) })))), js_fn(w333, Vs({ kind_2203, m_2207, O(c_2204) }), 3), UNDEF); } } }
return UNDEF;
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b335(V *E) {
return ({ auto a_2991 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(E[0], W[769], &C[1318]), S(W[80]) })); auto a_2992 = E[1]; auto a_2993 = b239(E[1], N(0.45f)); b303(a_2991, a_2992, a_2993); });
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335(E)); }
/* a function, avatar-draw.js:196 */
static V b334(V *E, V b_2208) {
V c_2209 = ((tru(E[0])) ? b236(E[1], S(W[881]), N(0.4f)) : b239(E[1], N(0.3f))); (void)c_2209;
(void)b258(E[2], N((float)(0)), N((-0.22f)), num(b278(num(get(get(get(b_2208, W[769], &C[1315]), W[80], &C[1316]), W[24], &C[1317])))), js_fn(w335, Vs({ b_2208, c_2209 }), 2), N(1.06f));
return UNDEF;
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b325(V B_2188, V L_2189) {
V H_2190 = get(B_2188, W[463], &C[1276]); (void)H_2190;
V skin_2191 = idx(get(get(P_1595, W[628], &C[1277]), W[449], &C[1278]), get(get(get(B_2188, W[769], &C[1279]), W[310], &C[1280]), W[309], &C[1281])); (void)skin_2191;
bool dark_2192 = (b238(skin_2191) < 0.3f); (void)dark_2192;
V ink_2193 = ((dark_2192) ? b236(skin_2191, S(W[881]), N(0.62f)) : b236(skin_2191, S(W[882]), N(0.62f))); (void)ink_2193;
if (((num(idx(get(H_2190, W[787], &C[1282]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_2189, 2, Vs({ S(W[340]), js_fn(w326, Vs({ H_2190, skin_2191 }), 2) }));
(void)js_call(L_2189, 2, Vs({ S(W[324]), js_fn(w327, Vs({ H_2190 }), 1) }));
(void)js_call(L_2189, 2, Vs({ S(W[79]), js_fn(w328, Vs({ ink_2193, H_2190, B_2188 }), 3) }));
(void)js_call(L_2189, 2, Vs({ S(W[224]), js_fn(w330, Vs({ H_2190, skin_2191, B_2188 }), 3) }));
(void)js_call(L_2189, 2, Vs({ S(W[320]), js_fn(w332, Vs({ skin_2191, val(dark_2192), B_2188, H_2190 }), 4) }));
(void)js_call(L_2189, 2, Vs({ S(W[80]), js_fn(w334, Vs({ val(dark_2192), skin_2191, H_2190 }), 3) }));
return UNDEF;
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b337(V *E, float m_2221, float x_2222, float w_2223, float h_2224, float d_2225, V col_2226, float round_2227) {
V q_2228 = js_mcall(E[0], W[838], M_none, 3, Vs({ N((m_2221 * x_2222)), N((-0.04f)), N((float)(0)) })); (void)q_2228;
V o_2229 = js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2228, 0), idx(q_2228, 1) })); (void)o_2229;
float W_2230 = (((w_2223 * fabsf(num(idx(get(E[0], W[94], &C[1327]), 0)))) + (d_2225 * fabsf(num(idx(get(E[0], W[787], &C[1328]), 0))))) * num(get(E[0], W[836], &C[1329]))); (void)W_2230;
float T_2231 = (h_2224 * num(get(E[0], W[836], &C[1330]))); (void)T_2231;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(o_2229, 0), idx(o_2229, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ get(E[0], W[835], &C[1331]) }));
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[238], M_roundRect, 5, Vs({ N(((-W_2230) / (float)(2))), N(((-T_2231) / (float)(2))), N(W_2230), N(T_2231), N(((mn(W_2230, T_2231) / (float)(2)) * round_2227)) }));
set(g_1619, W[215], col_2226, &C[1332]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b338(V *E, V p_3000) {
V x_2247 = idx(p_3000, 0); (void)x_2247; V y_2248 = idx(p_3000, 1); (void)y_2248; V q_2249 = js_mcall(E[0], W[838], M_none, 3, Vs({ N((num(E[1]) * num(x_2247))), y_2248, N((float)(0)) })); (void)q_2249;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2249, 0), idx(q_2249, 1) }));
return UNDEF;
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b339(V *E, V p_3001) {
V x_2250 = idx(p_3001, 0); (void)x_2250; V y_2251 = idx(p_3001, 1); (void)y_2251; V q_2252 = js_mcall(E[0], W[838], M_none, 3, Vs({ N((num(E[1]) * num(x_2250))), y_2251, N(0.05f) })); (void)q_2252;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2252, 0), idx(q_2252, 1) }));
return UNDEF;
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b340(V *E, V t_2258) {
return ({ V t_3005 = E[0]; V t_3006 = ({ V t_3007 = js_arr(nullptr, 0); js_push_all(t_3007, t_2258); t_3007; }); js_mcall(t_3005, W[838], M_none, t_3006.o->n, t_3006.o->v); });
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b341(V *E, V t_2260) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(t_2260, 0), idx(t_2260, 1) }));
}
static V w341(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b341(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b336(V B_2210, V H_2211, V back_2212) {
V kind_2213 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2210, W[769], &C[1319]), S(W[327]) })); (void)kind_2213;
if ((eq(kind_2213, S(W[325])))) { return UNDEF; }
V c_2214 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2210, W[769], &C[1320]), S(W[327]) })); (void)c_2214;
V s_2215 = b278(num(get(get(get(B_2210, W[769], &C[1321]), W[327], &C[1322]), W[24], &C[1323]))); (void)s_2215;
V hat_2216 = idx(HATS_1642, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2210, W[769], &C[1324]), S(W[160]) }))); (void)hat_2216;
V hair_2217 = idx(HAIR_1641, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2210, W[769], &C[1325]), S(W[161]) }))); (void)hair_2217;
float R_2218 = (tru(get(hair_2217, W[861], &C[1326])) ? 1.3f : 1.17f); (void)R_2218;
V soft_2219 = b239(c_2214, N(0.3f)); (void)soft_2219;
V cup_2220 = js_fn(w337, Vs({ H_2211 }), 1); (void)cup_2220;
if (((eq(kind_2213, S(W[530]))) || (eq(kind_2213, S(W[531]))))) { { V l_2994 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2994.t != T_OBJ || l_2994.o->kind != K_ARR) js_bad("for of"); else for (int i_2995 = 0; i_2995 < l_2994.o->n; i_2995++) { V m_2232 = l_2994.o->v[i_2995]; (void)m_2232; { V q_2233 = js_mcall(H_2211, W[838], M_none, 3, Vs({ N((num(m_2232) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_2233;
if ((!eq(B((num(idx(q_2233, 2)) < (-0.12f))), back_2212))) { continue; }
V o_2234 = js_mcall(H_2211, W[837], M_none, 2, Vs({ idx(q_2233, 0), idx(q_2233, 1) })); (void)o_2234;
V e_2235 = js_mcall(H_2211, W[837], M_none, 2, Vs({ idx(q_2233, 0), N((num(idx(q_2233, 1)) - (0.3f * num(s_2215)))) })); (void)e_2235;
if ((eq(kind_2213, S(W[530])))) { (void)b243(js_arr(Vs({ o_2234, e_2235 }), 2), N(((0.11f * num(s_2215)) * num(get(H_2211, W[836], &C[1333])))), c_2214, UNDEF); }
(void)b245(idx(o_2234, 0), idx(o_2234, 1), N(((0.12f * num(s_2215)) * num(get(H_2211, W[836], &C[1334])))), c_2214); } } }
return UNDEF; }
if ((!tru(back_2212) && (!eq(kind_2213, S(W[866]))))) { V o_2236 = js_arr(nullptr, 0); (void)o_2236;
float sq_2237 = ((eq(kind_2213, S(W[464]))) ? 0.55f : (float)(1)); (void)sq_2237;
float w_2238 = ((((eq(kind_2213, S(W[491]))) ? 0.07f : ((eq(kind_2213, S(W[464]))) ? 0.1f : 0.13f)) * sqrtf(num(s_2215))) * num(get(H_2211, W[836], &C[1335]))); (void)w_2238;
{ int i_2239 = 0; (void)i_2239; for (; ((i_2239 <= 28)); i_2239++) { float a_2240 = (((float)(i_2239) / (float)(28)) * PI_1606); (void)a_2240;
float ca_2241 = cosf(a_2240); (void)ca_2241;
float sa_2242 = sinf(a_2240); (void)sa_2242;
V q_2243 = js_mcall(H_2211, W[838], M_none, 3, Vs({ N(((sgn(ca_2241) * powr(fabsf(ca_2241), sq_2237)) * R_2218)), N((powr(sa_2242, sq_2237) * (R_2218 + 0.02f))), N((float)(0)) })); (void)q_2243;
if (((eq(hat_2216, N((float)(1)))) && ((sa_2242 > 0.5f)))) { if (tru(js_len(o_2236))) { (void)b243(o_2236, N(w_2238), c_2214, UNDEF); }
js_set(o_2236, W[885], val(0), &C[1336]);
continue; }
(void)js_mcall(o_2236, W[221], M_push, 1, Vs({ js_mcall(H_2211, W[837], M_none, 2, Vs({ idx(q_2243, 0), idx(q_2243, 1) })) })); } }
(void)b243(o_2236, N(w_2238), c_2214, UNDEF);
if (((eq(kind_2213, S(W[533]))) && (!eq(hat_2216, N((float)(1)))))) { { V l_2997 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2997.t != T_OBJ || l_2997.o->kind != K_ARR) js_bad("for of"); else for (int i_2998 = 0; i_2998 < l_2997.o->n; i_2998++) { V m_2244 = l_2997.o->v[i_2998]; (void)m_2244; { V a_2245 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[248], M_map, 1, Vs({ js_fn(w338, Vs({ H_2211, m_2244 }), 2) })); (void)a_2245;
(void)b244(a_2245, c_2214, N((0.1f * num(get(H_2211, W[836], &C[1337])))));
V z_2246 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[248], M_map, 1, Vs({ js_fn(w339, Vs({ H_2211, m_2244 }), 2) })); (void)z_2246;
if (((num(idx(get(H_2211, W[787], &C[1338]), 2)) > (float)(0)))) { (void)b244(z_2246, b236(c_2214, S(W[446]), N(0.7f)), N((0.03f * num(get(H_2211, W[836], &C[1339]))))); } } } } } }
{ V l_3002 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3002.t != T_OBJ || l_3002.o->kind != K_ARR) js_bad("for of"); else for (int i_3003 = 0; i_3003 < l_3002.o->n; i_3003++) { V m_2253 = l_3002.o->v[i_3003]; (void)m_2253; { V z_2254 = idx(js_mcall(H_2211, W[838], M_none, 3, Vs({ N((num(m_2253) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_2254;
if ((!eq(B((num(z_2254) < (-0.25f))), back_2212))) { continue; }
if ((eq(kind_2213, S(W[491])))) { (void)js_call(cup_2220, 7, Vs({ m_2253, N(1.12f), N((0.2f * num(s_2215))), N((0.56f * num(s_2215))), N((0.56f * num(s_2215))), c_2214, N((float)(1)) }));
continue; }
float h_2255 = (0.92f * num(s_2215)); (void)h_2255;
bool sq_2256 = eq(kind_2213, S(W[464])); (void)sq_2256;
(void)js_call(cup_2220, 7, Vs({ m_2253, N(1.03f), N((0.13f * num(s_2215))), N((h_2255 * 0.84f)), N((0.66f * num(s_2215))), soft_2219, N((float)(1)) }));
(void)js_call(cup_2220, 7, Vs({ m_2253, N((1.24f + (0.05f * (num(s_2215) - (float)(1))))), N((0.3f * num(s_2215))), N(h_2255), N((0.78f * num(s_2215))), c_2214, N(((sq_2256) ? 0.5f : 0.95f)) }));
if (((num(z_2254) > 0.3f))) { (void)js_call(cup_2220, 7, Vs({ m_2253, N(1.24f), N(0.1f), N((h_2255 * 0.46f)), N((0.4f * num(s_2215))), soft_2219, N((float)(1)) })); } } } }
if (((eq(kind_2213, S(W[532]))) && !tru(back_2212))) { V p_2257 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[248], M_map, 1, Vs({ js_fn(w340, Vs({ H_2211 }), 1) })); (void)p_2257;
if (((num(idx(idx(p_2257, 1), 2)) > (float)(0)))) { V q_2259 = js_mcall(p_2257, W[248], M_map, 1, Vs({ js_fn(w341, Vs({ H_2211 }), 1) })); (void)q_2259;
(void)b243(q_2259, N((0.07f * num(get(H_2211, W[836], &C[1340])))), c_2214, UNDEF);
(void)b245(idx(idx(q_2259, 2), 0), idx(idx(q_2259, 2), 1), N((0.12f * num(get(H_2211, W[836], &C[1341])))), c_2214); } }
return UNDEF;
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b241(V av_1706, V id_1707, V c_1708) {
return ({ auto t_3008 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ av_1706, id_1707 })); tru(t_3008) ? t_3008 : b240(c_1708); });
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b343(V *E, float k_2278, V y_2279) {
return js_arr(Vs({ y_2279, N((k_2278 * num(E[0]))) }), 2);
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b345(V *E) {
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N((float)(1)), js_call(cl_1605, 3, Vs({ N(((float)(1) - (1.1f * num(idx(get(E[0], W[787], &C[1352]), 1))))), N(0.4f), N((float)(1)) })) }));
(void)b245(N((float)(0)), N((float)(0)), N((float)(1)), E[1]);
if (tru(E[2])) { (void)b245(N((float)(0)), N((float)(0)), N(0.9f), E[2]);
(void)b245(N((float)(0)), N((float)(0)), N(0.79f), E[1]);
(void)b244(HOME_1667, E[2], UNDEF); }
return UNDEF;
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345(E)); }
/* badge, avatar-draw.js:214 */
static V b344(V *E, V y_2280, V r_2281, V z0_2282, V col_2283, V hole_2284) {
return b258(E[0], N((float)(0)), y_2280, num(r_2281), js_fn(w345, Vs({ E[0], col_2283, hole_2284 }), 3), z0_2282);
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b347(V *E, V p_3010) {
V a_2295 = idx(p_3010, 0); (void)a_2295; V r_2296 = idx(p_3010, 1); (void)r_2296; V y_2297 = idx(p_3010, 2); (void)y_2297; V q_2298 = js_mcall(E[0], W[838], M_none, 3, Vs({ N((sinf(num(a_2295)) * num(r_2296))), y_2297, N(((num(E[1]) * cosf(num(a_2295))) * num(r_2296))) })); (void)q_2298;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2298, 0), idx(q_2298, 1) }));
return UNDEF;
}
static V w347(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b347(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b346(V *E, float m_2285, V col_2286) {
V o_2287 = js_arr(nullptr, 0); (void)o_2287;
int N_2288 = 14; (void)N_2288;
float a0_2289 = 1.12f; (void)a0_2289;
{ int i_2291 = 0; (void)i_2291; for (; ((i_2291 <= N_2288)); i_2291++) { V a_2292 = js_call(mix_1604, 3, Vs({ N((-a0_2289)), N(a0_2289), N(((float)(i_2291) / (float)(N_2288))) })); (void)a_2292;
(void)js_mcall(o_2287, W[221], M_push, 1, Vs({ js_arr(Vs({ a_2292, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_2292) / a0_2289), (float)(2))))) }), 3) })); } }
{ int i_2293 = N_2288; (void)i_2293; for (; ((i_2293 >= 0)); i_2293--) { V a_2294 = js_call(mix_1604, 3, Vs({ N((-a0_2289)), N(a0_2289), N(((float)(i_2293) / (float)(N_2288))) })); (void)a_2294;
(void)js_mcall(o_2287, W[221], M_push, 1, Vs({ js_arr(Vs({ a_2294, N(((1.1f + (0.8f * powr(cosf((((num(a_2294) / a0_2289) * PI_1606) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_2294) / a0_2289), (float)(2)))) - (0.2f * cosf((((num(a_2294) / a0_2289) * PI_1606) / (float)(2)))))) }), 3) })); } }
V p_2290 = js_mcall(o_2287, W[248], M_map, 1, Vs({ js_fn(w347, Vs({ E[2], val(m_2285) }), 2) })); (void)p_2290;
(void)b244(p_2290, col_2286, N((0.07f * num(get(E[2], W[836], &C[1353])))));
return UNDEF;
}
static V w346(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b346(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b348(V *E, V r_2299, V y_2300, V col_2301, float w_2302) {
V o_2303 = js_arr(nullptr, 0); (void)o_2303;
{ int i_2304 = 0; (void)i_2304; for (; ((i_2304 < 40)); i_2304++) { float a_2305 = (((float)(i_2304) / (float)(40)) * TAU_1607); (void)a_2305;
V q_2306 = js_mcall(E[0], W[838], M_none, 3, Vs({ N((sinf(a_2305) * num(js_call(r_2299, 1, Vs({ N(a_2305) }))))), js_call(y_2300, 1, Vs({ N(a_2305) })), N((cosf(a_2305) * num(js_call(r_2299, 1, Vs({ N(a_2305) }))))) })); (void)q_2306;
(void)js_mcall(o_2303, W[221], M_push, 1, Vs({ js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2306, 0), idx(q_2306, 1) })) })); } }
(void)b244(o_2303, col_2301, N((w_2302 * num(get(E[0], W[836], &C[1354])))));
return UNDEF;
}
static V w348(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b348(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b349(V *E, float h_2307, float r_2308) {
V o_2309 = js_arr(nullptr, 0); (void)o_2309;
{ int i_2310 = 0; (void)i_2310; for (; ((i_2310 <= 8)); i_2310++) { float a_2311 = ((((float)(i_2310) / (float)(8)) * PI_1606) / (float)(2)); (void)a_2311;
(void)js_mcall(o_2309, W[221], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_2311) * h_2307))), N(((r_2308 * num(E[1])) * mx(0.04f, powr(cosf(a_2311), 0.75f)))) }), 2) })); } }
(void)b264(E[2], o_2309, E[3]);
return UNDEF;
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b350(V *E, V x_2316, V i_2317) {
V t_2318 = js_mcall(E[0], W[838], M_none, 3, Vs({ x_2316, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_2317)), N((1.05f * num(E[2]))) })); (void)t_2318;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(t_2318, 0), idx(t_2318, 1) }));
return UNDEF;
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b351(V *E) {
return (1.62f * num(E[0]));
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E)); }
/* a function, avatar-draw.js:221 */
static float b352(V *E, float a_2321) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_2321))));
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b353(V *E, float a_2322) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_2322)))) * num(E[0]));
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b354(V *E, V a_2323) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_2323)), (float)(2))));
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b355(V *E, V t_2327) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ N(((num(idx(t_2327, 0)) * num(E[1])) * (float)((tru(get(E[0], W[840], &C[1364])) ? (-1) : 1)))), N(((num(idx(t_2327, 1)) * num(E[1])) + 0.02f)) }));
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b356(V *E, V t_2341) {
return ({ V t_3014 = E[0]; V t_3015 = ({ V t_3016 = js_arr(nullptr, 0); js_push_all(t_3016, t_2341); t_3016; }); js_mcall(t_3014, W[838], M_none, t_3015.o->n, t_3015.o->v); });
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b357(V q_2342, V t_2343) {
return js_add(q_2342, idx(t_2343, 2));
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b358(V a_2344, V b_2345) {
return (num(idx(a_2344, 0)) - num(idx(b_2345, 0)));
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b360(V *E, V q_2348) {
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(q_2348, 0), idx(q_2348, 1) }));
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b359(V *E, V p_3017) {
V front_2346 = idx(p_3017, 0); (void)front_2346; V f_2347 = idx(p_3017, 1); (void)f_2347; return b244(js_mcall(f_2347, W[248], M_map, 1, Vs({ js_fn(w360, Vs({ E[0] }), 1) })), (tru(front_2346) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[836], &C[1366])))));
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b361(V *E) {
if ((tru(E[0]))) { (void)b299(1.3f, 0.45f);
set(g_1619, W[215], E[1], &C[1368]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } else { (void)b245(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E)); }
/* a function, avatar-draw.js:231 */
static V b362(V *E, V t_2363) {
V p_2364 = js_mcall(E[0], W[838], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_2363, 0)))), idx(t_2363, 1), idx(t_2363, 2) })); (void)p_2364;
return js_mcall(E[0], W[837], M_none, 2, Vs({ idx(p_2364, 0), idx(p_2364, 1) }));
return UNDEF;
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b363(V *E, V t_2383) {
return ({ V t_3040 = E[0]; V t_3041 = ({ V t_3042 = js_arr(nullptr, 0); js_push_all(t_3042, t_2383); t_3042; }); js_mcall(t_3040, W[837], M_none, t_3041.o->n, t_3041.o->v); });
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b364(V *E, V t_2387) {
return js_mcall(E[0], W[839], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_2387, 0))) * num(E[2]))), idx(t_2387, 1), idx(t_2387, 2) }));
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b249(V *E, V j_1749) {
return js_add(idx(E[0], j_1749), ((num(idx(E[0], j_1749)) - (num(js_add(idx(E[1], j_1749), idx(E[2], j_1749))) / (float)(2))) * num(E[3])));
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b248(V a_1742, V e_1743, V b_1744, float n_1745, float k_1746) {
V c_1747 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[248], M_map, 1, Vs({ js_fn(w249, Vs({ e_1743, a_1742, b_1744, val(k_1746) }), 4) })); (void)c_1747;
V o_1748 = js_arr(nullptr, 0); (void)o_1748;
{ int i_1750 = 0; (void)i_1750; for (; (((float)(i_1750) <= n_1745)); i_1750++) { float t_1751 = ((float)(i_1750) / n_1745); (void)t_1751;
float u_1752 = ((float)(1) - t_1751); (void)u_1752;
float k0_1753 = (u_1752 * u_1752); (void)k0_1753;
float k1_1754 = (((float)(2) * u_1752) * t_1751); (void)k1_1754;
float k2_1755 = (t_1751 * t_1751); (void)k2_1755;
(void)js_mcall(o_1748, W[221], M_push, 1, Vs({ js_arr(Vs({ N((((k0_1753 * num(idx(a_1742, 0))) + (k1_1754 * num(idx(c_1747, 0)))) + (k2_1755 * num(idx(b_1744, 0))))), N((((k0_1753 * num(idx(a_1742, 1))) + (k1_1754 * num(idx(c_1747, 1)))) + (k2_1755 * num(idx(b_1744, 1))))), N((((k0_1753 * num(idx(a_1742, 2))) + (k1_1754 * num(idx(c_1747, 2)))) + (k2_1755 * num(idx(b_1744, 2))))) }), 3) })); } }
return o_1748;
return UNDEF;
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b365(V a_2389) {
return b270(num(a_2389), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w365(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b365((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b366(V *E, V p_3057) {
V x_2396 = idx(p_3057, 0); (void)x_2396; V y_2397 = idx(p_3057, 1); (void)y_2397; V w_2398 = idx(p_3057, 2); (void)w_2398; return js_mcall(E[0], W[838], M_none, 3, Vs({ N((num(x_2396) * num(E[1]))), N(((num(y_2397) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_2398) * num(E[1]))) }));
}
static V w366(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b366(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b342(V B_2261, V H_2262, V back_2263) {
V kind_2264 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2261, W[769], &C[1342]), S(W[160]) })); (void)kind_2264;
if ((eq(kind_2264, S(W[325])))) { return UNDEF; }
V c_2265 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2261, W[769], &C[1343]), S(W[160]) })); (void)c_2265;
V z_2266 = b241(get(B_2261, W[769], &C[1344]), S(W[160]), c_2265); (void)z_2266;
V s_2267 = js_call(mix_1604, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_2261, W[769], &C[1345]), W[160], &C[1346]), W[24], &C[1347]) })); (void)s_2267;
V tall_2268 = js_call(mix_1604, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_2261, W[769], &C[1348]), W[160], &C[1349]), W[24], &C[1350]) })); (void)tall_2268;
V band_2269 = ({ auto t_3009 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(B_2261, W[769], &C[1351]), S(W[160]) })); tru(t_3009) ? t_3009 : b239(c_2265, N(0.3f)); }); (void)band_2269;
float y0_2270 = 0.44f; (void)y0_2270;
V Rr_2271 = js_fn(w343, Vs({ s_2267 }), 1); (void)Rr_2271;
V badge_2272 = js_fn(w344, Vs({ H_2262 }), 1); (void)badge_2272;
V peak_2273 = js_fn(w346, Vs({ s_2267, val(y0_2270), H_2262 }), 3); (void)peak_2273;
V brim_2274 = js_fn(w348, Vs({ H_2262 }), 1); (void)brim_2274;
V dome_2275 = js_fn(w349, Vs({ val(y0_2270), s_2267, H_2262, c_2265 }), 4); (void)dome_2275;
int m_2276 = ((eq(kind_2264, S(W[536]))) ? (-1) : 1); (void)m_2276;
bool peakBack_2277 = (((float)(m_2276) * num(idx(get(H_2262, W[787], &C[1355]), 2))) < (-0.05f)); (void)peakBack_2277;
if (((js_retest("ap", kind_2264)) && (js_retest("Baseball|backwards", kind_2264)))) { V p_2312 = b236(c_2265, z_2266, N(0.28f)); (void)p_2312;
if (tru(back_2263)) { if ((peakBack_2277)) { (void)js_call(peak_2273, 2, Vs({ N((float)(m_2276)), p_2312 })); }
return UNDEF; }
(void)js_call(dome_2275, 1, Vs({ N(0.82f) }));
V top_2313 = js_mcall(H_2262, W[838], M_none, 3, Vs({ N((float)(0)), N((y0_2270 + 0.84f)), N((float)(0)) })); (void)top_2313;
V o_2314 = js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(top_2313, 0), idx(top_2313, 1) })); (void)o_2314;
(void)b245(idx(o_2314, 0), idx(o_2314, 1), N((0.07f * num(get(H_2262, W[836], &C[1356])))), p_2312);
if (((m_2276 > 0))) { (void)js_call(badge_2272, 5, Vs({ N((y0_2270 + 0.445f)), N((0.23f * num(s_2267))), N(0.8f), z_2266, c_2265 })); } else { if (((num(idx(get(H_2262, W[787], &C[1357]), 2)) > (float)(0)))) { V q_2315 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[248], M_map, 1, Vs({ js_fn(w350, Vs({ H_2262, val(y0_2270), s_2267 }), 3) })); (void)q_2315;
(void)b244(q_2315, idx(get(get(P_1595, W[628], &C[1358]), W[449], &C[1359]), get(get(get(B_2261, W[769], &C[1360]), W[310], &C[1361]), W[309], &C[1362])), UNDEF); } }
if (!(peakBack_2277)) { (void)js_call(peak_2273, 2, Vs({ N((float)(m_2276)), p_2312 })); }
return UNDEF; }
if (tru(back_2263)) { if (((eq(kind_2264, S(W[546]))) || (eq(kind_2264, S(W[545]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_2264, S(W[537])))) { (void)js_call(dome_2275, 2, Vs({ N((0.88f * num(tall_2268))), N(1.13f) }));
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.1f)), N((1.16f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.22f)), N((1.17f * num(s_2267))) }), 2) }), 2), band_2269);
V q_2319 = js_mcall(H_2262, W[838], M_none, 3, Vs({ N((float)(0)), N((y0_2270 + (0.98f * num(tall_2268)))), N((float)(0)) })); (void)q_2319;
V o_2320 = js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(q_2319, 0), idx(q_2319, 1) })); (void)o_2320;
(void)b245(idx(o_2320, 0), idx(o_2320, 1), N(((0.22f * num(s_2267)) * num(get(H_2262, W[836], &C[1363])))), z_2266); }
if ((eq(kind_2264, S(W[538])))) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.02f)), N((1.62f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.05f)), N((1.62f * num(s_2267))) }), 2) }), 2), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.04f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (1.15f * num(tall_2268)))), N((1.12f * num(s_2267))) }), 2) }), 2), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 + 0.06f)), N((1.05f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.3f)), N((1.06f * num(s_2267))) }), 2) }), 2), z_2266); }
if ((eq(kind_2264, S(W[539])))) { (void)js_call(brim_2274, 3, Vs({ js_fn(w351, Vs({ s_2267 }), 1), js_fn(w352, Vs({ val(y0_2270) }), 1), c_2265 }));
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.08f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (0.6f * num(tall_2268)))), N((0.92f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (0.76f * num(tall_2268)))), N((0.7f * num(s_2267))) }), 2) }), 3), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 + 0.05f)), N((1.08f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.26f)), N((1.03f * num(s_2267))) }), 2) }), 2), band_2269); }
if ((eq(kind_2264, S(W[540])))) { (void)js_call(brim_2274, 3, Vs({ js_fn(w353, Vs({ s_2267 }), 1), js_fn(w354, Vs({ val(y0_2270) }), 1), c_2265 }));
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.06f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (0.62f * num(tall_2268)))), N((0.9f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (0.8f * num(tall_2268)))), N((0.6f * num(s_2267))) }), 2) }), 3), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 + 0.04f)), N((1.07f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.2f)), N((1.03f * num(s_2267))) }), 2) }), 2), band_2269); }
if ((eq(kind_2264, S(W[541])))) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.72f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.06f)), N((1.72f * num(s_2267))) }), 2) }), 2), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.04f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (0.55f * num(tall_2268)))), N((1.02f * num(s_2267))) }), 2) }), 2), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 + 0.07f)), N((1.05f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.28f)), N((1.05f * num(s_2267))) }), 2) }), 2), z_2266); }
if ((eq(kind_2264, S(W[542])))) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 + 0.1f)), N((1.1f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + (0.72f * num(tall_2268)))), N((0.94f * num(s_2267))) }), 2) }), 2), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.2f)), N((1.42f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.16f)), N((1.1f * num(s_2267))) }), 2) }), 2), b236(c_2265, z_2266, N(0.14f))); }
if ((eq(kind_2264, S(W[543])))) { V q_2324 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_2270) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_2270 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_2270 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_2270 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_2270 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_2270 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_2270 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_2270 + 0.02f)) }), 2) }), 8), W[248], M_map, 1, Vs({ js_fn(w355, Vs({ H_2262, s_2267 }), 2) })); (void)q_2324;
(void)b244(b268(q_2324, (float)(4)), c_2265, UNDEF);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.06f)), N((1.07f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.08f)), N((1.07f * num(s_2267))) }), 2) }), 2), band_2269);
V a_2325 = js_mcall(H_2262, W[837], M_none, 2, Vs({ N(0.08f), N((y0_2270 + (0.84f * num(s_2267)))) })); (void)a_2325;
V b_2326 = js_mcall(H_2262, W[837], M_none, 2, Vs({ N(0.14f), N((y0_2270 + (1.f * num(s_2267)))) })); (void)b_2326;
(void)b243(js_arr(Vs({ a_2325, b_2326 }), 2), N((0.09f * num(get(H_2262, W[836], &C[1365])))), c_2265, UNDEF); }
if ((eq(kind_2264, S(W[544])))) { float r_2328 = (0.86f * num(s_2267)); (void)r_2328;
int N_2329 = 10; (void)N_2329;
float lo_2330 = (y0_2270 + 0.22f); (void)lo_2330;
V o_2331 = js_arr(nullptr, 0); (void)o_2331;
{ V l_3011 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3011.t != T_OBJ || l_3011.o->kind != K_ARR) js_bad("for of"); else for (int i_3012 = 0; i_3012 < l_3011.o->n; i_3012++) { V w_2332 = l_3011.o->v[i_3012]; (void)w_2332; { V p_2333 = js_arr(nullptr, 0); (void)p_2333;
{ int i_2336 = 0; (void)i_2336; for (; ((i_2336 <= N_2329)); i_2336++) { float a_2337 = ((((float)(i_2336) / (float)(N_2329)) * PI_1606) + (tru(w_2332) ? (float)(0) : PI_1606)); (void)a_2337;
float aa_2338 = (a_2337 - (PI_1606 / (float)(2))); (void)aa_2338;
(void)js_mcall(p_2333, W[221], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2338) * r_2328)), N(((lo_2330 + (0.32f * num(tall_2268))) + (tru((i_2336 % 2)) ? (0.34f * num(tall_2268)) : (float)(0)))), N((cosf(aa_2338) * r_2328)) }), 3) })); } }
{ int i_2339 = N_2329; (void)i_2339; for (; ((i_2339 >= 0)); i_2339--) { float aa_2340 = (((((float)(i_2339) / (float)(N_2329)) * PI_1606) + (tru(w_2332) ? (float)(0) : PI_1606)) - (PI_1606 / (float)(2))); (void)aa_2340;
(void)js_mcall(p_2333, W[221], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2340) * r_2328)), N(lo_2330), N((cosf(aa_2340) * r_2328)) }), 3) })); } }
V f_2334 = js_mcall(p_2333, W[248], M_map, 1, Vs({ js_fn(w356, Vs({ H_2262 }), 1) })); (void)f_2334;
bool front_2335 = (num(js_mcall(f_2334, W[886], M_reduce, 2, Vs({ js_fn(w357, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_2335;
(void)js_mcall(o_2331, W[221], M_push, 1, Vs({ js_arr(Vs({ B(front_2335), f_2334 }), 2) })); } } }
(void)js_mcall(js_mcall(o_2331, W[887], M_sort, 1, Vs({ js_fn(w358, nullptr, 0) })), W[206], M_forEach, 1, Vs({ js_fn(w359, Vs({ H_2262, c_2265, band_2269 }), 3) }));
{ V l_3018 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_3018.t != T_OBJ || l_3018.o->kind != K_ARR) js_bad("for of"); else for (int i_3019 = 0; i_3019 < l_3018.o->n; i_3019++) { V a_2349 = l_3018.o->v[i_3019]; (void)a_2349; { V q_2350 = js_mcall(H_2262, W[838], M_none, 3, Vs({ N((sinf(num(a_2349)) * r_2328)), N((lo_2330 + 0.16f)), N(((cosf(num(a_2349)) * r_2328) * 1.02f)) })); (void)q_2350;
if (((num(idx(q_2350, 2)) > 0.1f))) { V p_2351 = js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(q_2350, 0), idx(q_2350, 1) })); (void)p_2351;
(void)b245(idx(p_2351, 0), idx(p_2351, 1), N((0.075f * num(get(H_2262, W[836], &C[1367])))), (tru(a_2349) ? S(W[330]) : S(W[441]))); } } } } }
if (((eq(kind_2264, S(W[545]))) || (eq(kind_2264, S(W[546]))))) { bool wz_2352 = eq(kind_2264, S(W[546])); (void)wz_2352;
float h_2353 = (((wz_2352) ? 1.75f : 1.15f) * num(tall_2268)); (void)h_2353;
float r_2354 = ((wz_2352) ? 1.06f : 0.66f); (void)r_2354;
float lo_2355 = ((wz_2352) ? y0_2270 : 0.78f); (void)lo_2355;
if ((wz_2352)) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.04f)), N((1.7f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.03f)), N((1.7f * num(s_2267))) }), 2) }), 2), c_2265); }
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(lo_2355), N((r_2354 * num(s_2267))) }), 2), js_arr(Vs({ N((lo_2355 + (h_2353 * 0.5f))), N(((r_2354 * num(s_2267)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_2355 + h_2353)), N(0.03f) }), 2) }), 3), c_2265);
if ((wz_2352)) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((lo_2355 + 0.04f)), N((1.06f * num(s_2267))) }), 2), js_arr(Vs({ N((lo_2355 + 0.24f)), N((0.95f * num(s_2267))) }), 2) }), 2), z_2266); }
{ V l_3021 = ((wz_2352) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_3021.t != T_OBJ || l_3021.o->kind != K_ARR) js_bad("for of"); else for (int i_3022 = 0; i_3022 < l_3021.o->n; i_3022++) { V t_3023 = l_3021.o->v[i_3022]; V x_2356 = idx(t_3023, 0); (void)x_2356; V y_2357 = idx(t_3023, 1); (void)y_2357; { (void)b258(H_2262, N((num(x_2356) * r_2354)), N((lo_2355 + ((num(y_2357) * h_2353) * 0.75f))), 0.1f, js_fn(w361, Vs({ val(wz_2352), z_2266 }), 2), N(0.55f)); } } }
if (!(wz_2352)) { V q_2358 = js_mcall(H_2262, W[838], M_none, 3, Vs({ N((float)(0)), N((lo_2355 + h_2353)), N((float)(0)) })); (void)q_2358;
V o_2359 = js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(q_2358, 0), idx(q_2358, 1) })); (void)o_2359;
(void)b245(idx(o_2359, 0), idx(o_2359, 1), N((0.16f * num(get(H_2262, W[836], &C[1369])))), z_2266); } }
if ((eq(kind_2264, S(W[547])))) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_2267), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_2267)))), N((0.97f * powr(num(s_2267), 0.3f))) }), 2) }), 2), c_2265); }
if ((eq(kind_2264, S(W[548])))) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.02f)), N((1.34f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.06f)), N((1.3f * num(s_2267))) }), 2) }), 2), c_2265);
(void)js_call(dome_2275, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_3024 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_3024.t != T_OBJ || l_3024.o->kind != K_ARR) js_bad("for of"); else for (int i_3025 = 0; i_3025 < l_3024.o->n; i_3025++) { V x_2360 = l_3024.o->v[i_3025]; (void)x_2360; { if (((num(idx(get(H_2262, W[787], &C[1370]), 2)) > 0.1f))) { (void)({ auto a_3027 = js_arr(Vs({ js_mcall(H_2262, W[839], M_none, 3, Vs({ x_2360, N((y0_2270 + 0.2f)), N(1.05f) })), js_mcall(H_2262, W[839], M_none, 3, Vs({ N((num(x_2360) * 0.9f)), N(((y0_2270 + 0.86f) - (fabsf(num(x_2360)) * 0.3f))), N(0.45f) })) }), 2); auto a_3028 = N((0.12f * num(get(H_2262, W[836], &C[1371])))); auto a_3029 = b236(c_2265, z_2266, N(0.25f)); auto a_3030 = UNDEF; b243(a_3027, a_3028, a_3029, a_3030); }); } } } } }
if ((eq(kind_2264, S(W[550])))) { (void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 + 0.28f)), N((1.06f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.52f)), N(((1.38f * num(s_2267)) * (0.8f + (0.2f * num(tall_2268))))) }), 2), js_arr(Vs({ N((y0_2270 + 0.7f)), N((1.2f * num(s_2267))) }), 2) }), 3), c_2265);
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.08f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.3f)), N((1.08f * num(s_2267))) }), 2) }), 2), band_2269);
(void)js_call(badge_2272, 4, Vs({ N((y0_2270 + 0.5f)), N((0.17f * num(s_2267))), N(1.1f), z_2266 }));
if (!(peakBack_2277)) { (void)js_call(peak_2273, 2, Vs({ N((float)(1)), DARK_1609 })); } }
if ((eq(kind_2264, S(W[551])))) { { V l_3031 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3031.t != T_OBJ || l_3031.o->kind != K_ARR) js_bad("for of"); else for (int i_3032 = 0; i_3032 < l_3031.o->n; i_3032++) { V m_2361 = l_3031.o->v[i_3032]; (void)m_2361; { V q_2362 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_2268)))), N((-0.1f)) }), 3) }), 3), W[248], M_map, 1, Vs({ js_fn(w362, Vs({ H_2262, m_2361 }), 2) })); (void)q_2362;
(void)b243(q_2362, N(((0.36f * num(s_2267)) * num(get(H_2262, W[836], &C[1372])))), c_2265, UNDEF);
if (((num(idx(get(H_2262, W[787], &C[1373]), 2)) > (float)(0)))) { (void)b243(js_arr(Vs({ idx(q_2362, 1), idx(q_2362, 2) }), 2), N(((0.15f * num(s_2267)) * num(get(H_2262, W[836], &C[1374])))), (((eq(z_2266, DARK_1609)) || (eq(z_2266, PALE_1611))) ? S(W[446]) : z_2266), UNDEF); } } } } }
if ((eq(kind_2264, S(W[552])))) { { int i_2365 = 0; (void)i_2365; for (; ((i_2365 < 12)); i_2365++) { float a_2366 = (((float)(i_2365) / (float)(12)) * TAU_1607); (void)a_2366;
V q_2367 = js_mcall(H_2262, W[838], M_none, 3, Vs({ N((sinf(a_2366) * 0.92f)), N(0.55f), N((cosf(a_2366) * 0.92f)) })); (void)q_2367;
if (((num(idx(q_2367, 2)) < (-0.1f)))) { continue; }
V o_2368 = js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(q_2367, 0), idx(q_2367, 1) })); (void)o_2368;
float k_2369 = (((tru((i_2365 % 2)) ? 0.2f : 0.15f) * num(s_2267)) * num(get(H_2262, W[836], &C[1375]))); (void)k_2369;
V col_2370 = (tru((i_2365 % 2)) ? c_2265 : b236(c_2265, PALE_1611, N(0.55f))); (void)col_2370;
{ int j_2371 = 0; (void)j_2371; for (; ((j_2371 < 5)); j_2371++) { (void)b245(js_add(idx(o_2368, 0), ((cosf(((float)(j_2371) * 1.257f)) * k_2369) * 0.7f)), js_add(idx(o_2368, 1), ((sinf(((float)(j_2371) * 1.257f)) * k_2369) * 0.7f)), N((k_2369 * 0.55f)), col_2370); } }
(void)b245(idx(o_2368, 0), idx(o_2368, 1), N((k_2369 * 0.45f)), ((eq(z_2266, DARK_1609)) ? S(W[444]) : z_2266)); } } }
if ((eq(kind_2264, S(W[553])))) { (void)js_call(dome_2275, 1, Vs({ N(0.8f) }));
(void)js_call(peak_2273, 2, Vs({ N((float)(1)), z_2266 }));
float a_2372 = ((num(({ auto t_3034 = get(B_2261, W[203], &C[1376]); tru(t_3034) ? t_3034 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_3035 = idx(idx(get(B_2261, W[766], &C[1377]), get(I_1597, W[806], &C[1378])), 1); tru(t_3035) ? t_3035 : N((float)(0)); })) * (float)(3))); (void)a_2372;
V t_2373 = js_arr(Vs({ N(((cosf(a_2372) * 0.62f) * num(s_2267))), N((y0_2270 + 1.02f)), N(((sinf(a_2372) * 0.62f) * num(s_2267))) }), 3); (void)t_2373;
V n_2374 = js_mcall(H_2262, W[839], M_none, 3, Vs({ N((float)(0)), N((y0_2270 + 0.8f)), N((float)(0)) })); (void)n_2374;
V k_2375 = js_mcall(H_2262, W[839], M_none, 3, Vs({ N((float)(0)), N((y0_2270 + 1.02f)), N((float)(0)) })); (void)k_2375;
(void)b243(js_arr(Vs({ n_2374, k_2375 }), 2), N((0.07f * num(get(H_2262, W[836], &C[1379])))), DARK_1609, UNDEF);
(void)b243(js_arr(Vs({ js_mcall(H_2262, W[839], M_none, 3, Vs({ N((-num(idx(t_2373, 0)))), idx(t_2373, 1), N((-num(idx(t_2373, 2)))) })), ({ V t_3036 = H_2262; V t_3037 = ({ V t_3038 = js_arr(nullptr, 0); js_push_all(t_3038, t_2373); t_3038; }); js_mcall(t_3036, W[839], M_none, t_3037.o->n, t_3037.o->v); }) }), 2), N((0.15f * num(get(H_2262, W[836], &C[1380])))), z_2266, UNDEF); }
if ((eq(kind_2264, S(W[554])))) { V o_2376 = js_arr(nullptr, 0); (void)o_2376;
{ int i_2377 = 0; (void)i_2377; for (; ((i_2377 < 28)); i_2377++) { float a_2378 = (((float)(i_2377) / (float)(28)) * TAU_1607); (void)a_2378;
(void)js_mcall(o_2376, W[221], M_push, 1, Vs({ js_mcall(H_2262, W[839], M_none, 3, Vs({ N(((sinf(a_2378) * 0.8f) * num(s_2267))), N(((1.45f + (0.06f * sinf((num(({ auto t_3039 = get(B_2261, W[203], &C[1381]); tru(t_3039) ? t_3039 : N((float)(0)); })) * (float)(3))))) + (cosf(a_2378) * 0.16f))), N(((cosf(a_2378) * 0.8f) * num(s_2267))) })) })); } }
(void)b243(o_2376, N((0.13f * num(get(H_2262, W[836], &C[1382])))), c_2265, N((float)(1))); }
if ((eq(kind_2264, S(W[555])))) { float h_2379 = (1.05f * num(tall_2268)); (void)h_2379;
float sw_2380 = (mx((-0.7f), mn(0.7f, (tru(get(B_2261, W[296], &C[1383])) ? ((-num(idx(idx(get(B_2261, W[296], &C[1384]), get(I_1597, W[806], &C[1385])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_2380;
V o_2381 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_2267))), N((y0_2270 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_2267))), N((y0_2270 + (0.62f * h_2379))) }), 2), js_arr(Vs({ N((sw_2380 * 0.5f)), N((y0_2270 + (h_2379 * 1.1f))) }), 2), js_arr(Vs({ N((sw_2380 * 1.6f)), N((y0_2270 + (h_2379 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_2267))), N((y0_2270 + (0.5f * h_2379))) }), 2), js_arr(Vs({ N((1.08f * num(s_2267))), N((y0_2270 + 0.1f)) }), 2) }), 6), W[248], M_map, 1, Vs({ js_fn(w363, Vs({ H_2262 }), 1) })); (void)o_2381;
(void)b244(b268(o_2381, (float)(4)), c_2265, N((0.06f * num(get(H_2262, W[836], &C[1386])))));
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.08f)), N((1.14f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.2f)), N((1.14f * num(s_2267))) }), 2) }), 2), ((eq(z_2266, DARK_1609)) ? PALE_1611 : z_2266));
V p_2382 = js_mcall(H_2262, W[837], M_none, 2, Vs({ N((sw_2380 * 1.7f)), N((y0_2270 + (h_2379 * 0.62f))) })); (void)p_2382;
(void)b245(idx(p_2382, 0), idx(p_2382, 1), N(((0.2f * num(s_2267)) * num(get(H_2262, W[836], &C[1387])))), ((eq(z_2266, DARK_1609)) ? PALE_1611 : z_2266)); }
if ((eq(kind_2264, S(W[556])))) { { V l_3043 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3043.t != T_OBJ || l_3043.o->kind != K_ARR) js_bad("for of"); else for (int i_3044 = 0; i_3044 < l_3043.o->n; i_3044++) { V m_2384 = l_3043.o->v[i_3044]; (void)m_2384; { V q_2385 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_2270 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_2270 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_2270 + 0.6f) + (0.45f * num(tall_2268)))), N((float)(0)) }), 3) }), 3), W[248], M_map, 1, Vs({ js_fn(w364, Vs({ H_2262, m_2384, s_2267 }), 3) })); (void)q_2385;
V e_2386 = ({ auto a_3049 = ({ V t_3046 = js_arr(nullptr, 0); js_push_all(t_3046, js_mcall(idx(q_2385, 0), W[254], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3046, N((float)(0))); t_3046; }); auto a_3050 = ({ V t_3047 = js_arr(nullptr, 0); js_push_all(t_3047, js_mcall(idx(q_2385, 1), W[254], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3047, N((float)(0))); t_3047; }); auto a_3051 = ({ V t_3048 = js_arr(nullptr, 0); js_push_all(t_3048, js_mcall(idx(q_2385, 2), W[254], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3048, N((float)(0))); t_3048; }); auto a_3052 = (float)(8); auto a_3053 = 0.6f; b248(a_3049, a_3050, a_3051, a_3052, a_3053); }); (void)e_2386;
{ int i_2388 = 1; (void)i_2388; for (; (((float)(i_2388) < js_len(e_2386))); i_2388++) { (void)b243(js_arr(Vs({ idx(e_2386, (i_2388 - 1)), idx(e_2386, i_2388) }), 2), N(((0.34f * num(get(H_2262, W[836], &C[1388]))) * ((float)(1) - (((float)(i_2388) / js_len(e_2386)) * 0.75f)))), ((eq(z_2266, DARK_1609)) ? PALE_1611 : z_2266), UNDEF); } } } } }
(void)js_call(dome_2275, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N((y0_2270 - 0.03f)), N((1.13f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.16f)), N((1.13f * num(s_2267))) }), 2) }), 2), b239(c_2265, N(0.3f))); }
if ((eq(kind_2264, S(W[557])))) { (void)js_call(dome_2275, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b259(H_2262, js_fn(w365, nullptr, 0), (1.17f * powr(num(s_2267), 0.5f)), c_2265, UNDEF);
{ V l_3054 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_3054.t != T_OBJ || l_3054.o->kind != K_ARR) js_bad("for of"); else for (int i_3055 = 0; i_3055 < l_3054.o->n; i_3055++) { V x_2390 = l_3054.o->v[i_3055]; (void)x_2390; { V o_2391 = js_arr(nullptr, 0); (void)o_2391;
{ int i_2392 = 0; (void)i_2392; for (; ((i_2392 <= 10)); i_2392++) { V a_2393 = js_call(mix_1604, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_2392) / (float)(10))) })); (void)a_2393;
V q_2394 = js_mcall(H_2262, W[838], M_none, 3, Vs({ x_2390, N((cosf(num(a_2393)) * 1.22f)), N((sinf(num(a_2393)) * 1.22f)) })); (void)q_2394;
if (((num(idx(q_2394, 2)) > (float)(0)))) { (void)js_mcall(o_2391, W[221], M_push, 1, Vs({ js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(q_2394, 0), idx(q_2394, 1) })) })); } } }
(void)b243(o_2391, N((0.1f * num(get(H_2262, W[836], &C[1389])))), z_2266, UNDEF); } } } }
if ((eq(kind_2264, S(W[549])))) { V q_2395 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[248], M_map, 1, Vs({ js_fn(w366, Vs({ H_2262, s_2267, tall_2268 }), 3) })); (void)q_2395;
{ V l_3058 = q_2395; if (l_3058.t != T_OBJ || l_3058.o->kind != K_ARR) js_bad("for of"); else for (int i_3059 = 0; i_3059 < l_3058.o->n; i_3059++) { V t_2399 = l_3058.o->v[i_3059]; (void)t_2399; { V o_2400 = js_mcall(H_2262, W[837], M_none, 2, Vs({ idx(t_2399, 0), idx(t_2399, 1) })); (void)o_2400;
(void)b245(idx(o_2400, 0), idx(o_2400, 1), N(((0.56f * num(s_2267)) * num(get(H_2262, W[836], &C[1390])))), c_2265); } } }
(void)b264(H_2262, js_arr(Vs({ js_arr(Vs({ N(y0_2270), N((1.02f * num(s_2267))) }), 2), js_arr(Vs({ N((y0_2270 + 0.55f)), N((1.05f * num(s_2267))) }), 2) }), 2), b236(c_2265, z_2266, N(0.1f))); }
return UNDEF;
}
static V w342(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b342((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b368(V *E, float v_2416) {
return (v_2416 * num(get(E[0], W[764], &C[1400])));
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b369(V *E, V v_2417) {
return js_call(add_1598, 3, Vs({ idx(E[0], get(I_1597, W[804], &C[1401])), js_call(sub_1599, 2, Vs({ idx(E[0], get(I_1597, W[805], &C[1402])), idx(E[0], get(I_1597, W[804], &C[1403])) })), v_2417 }));
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b370(V *E, V v_2418) {
V k_2419 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_2419;
V x_2420 = js_call(cl_1605, 3, Vs({ v_2418, N((float)(0)), N((float)(1)) })); (void)x_2420;
int i_2421 = 0; (void)i_2421;
while ((((i_2421 < 2)) && ((num(idx(k_2419, (i_2421 + 1))) < num(x_2420))))) { (void)i_2421++; }
float t_2422 = ((num(x_2420) - num(idx(k_2419, i_2421))) / (num(idx(k_2419, (i_2421 + 1))) - num(idx(k_2419, i_2421)))); (void)t_2422;
return js_call(mix_1604, 3, Vs({ idx(E[0], i_2421), idx(E[0], (i_2421 + 1)), N(((t_2422 * t_2422) * ((float)(3) - ((float)(2) * t_2422)))) }));
return UNDEF;
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b371(V *E, float v_2423) {
return js_call(unit_1601, 2, Vs({ js_call(add_1598, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_2423)), N((num(idx(E[0], 1)) * v_2423)), N((num(idx(E[0], 2)) * v_2423)) }), 3), E[1], N(((float)(1) - v_2423)) })), E[0] }));
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b372(V *E, V v_2424, V a_2425, V more_2426) {
if (more_2426.t == T_UNDEF) more_2426 = N((float)(0)); V R_2427 = js_call(E[0], 1, Vs({ js_call(cl_1605, 1, Vs({ v_2424 })) })); (void)R_2427;
V w_2428 = js_add(js_call(E[1], 1, Vs({ v_2424 })), more_2426); (void)w_2428;
float x_2429 = (sinf(num(a_2425)) * num(w_2428)); (void)x_2429;
float z_2430 = ((cosf(num(a_2425)) * num(w_2428)) * num(E[2])); (void)z_2430;
V c_2431 = js_call(E[3], 1, Vs({ v_2424 })); (void)c_2431;
return js_arr(Vs({ js_add(js_add(idx(c_2431, 0), (num(idx(R_2427, 0)) * x_2429)), (((num(idx(R_2427, 1)) * num(idx(E[4], 2))) - (num(idx(R_2427, 2)) * num(idx(E[4], 1)))) * z_2430)), js_add(js_add(idx(c_2431, 1), (num(idx(R_2427, 1)) * x_2429)), (((num(idx(R_2427, 2)) * num(idx(E[4], 0))) - (num(idx(R_2427, 0)) * num(idx(E[4], 2)))) * z_2430)), js_add(js_add(idx(c_2431, 2), (num(idx(R_2427, 2)) * x_2429)), (((num(idx(R_2427, 0)) * num(idx(E[4], 1))) - (num(idx(R_2427, 1)) * num(idx(E[4], 0)))) * z_2430)) }), 3);
return UNDEF;
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ring, avatar-draw.js:247 */
static V b373(V *E, V v_2432, float n_2433, V more_2434) {
V R_2435 = js_call(E[0], 1, Vs({ js_call(cl_1605, 1, Vs({ v_2432 })) })); (void)R_2435;
V w_2436 = js_add(js_call(E[1], 1, Vs({ v_2432 })), more_2434); (void)w_2436;
V c_2437 = js_call(E[2], 1, Vs({ v_2432 })); (void)c_2437;
float Zx_2438 = ((num(idx(R_2435, 1)) * num(idx(E[3], 2))) - (num(idx(R_2435, 2)) * num(idx(E[3], 1)))); (void)Zx_2438;
float Zy_2439 = ((num(idx(R_2435, 2)) * num(idx(E[3], 0))) - (num(idx(R_2435, 0)) * num(idx(E[3], 2)))); (void)Zy_2439;
float Zz_2440 = ((num(idx(R_2435, 0)) * num(idx(E[3], 1))) - (num(idx(R_2435, 1)) * num(idx(E[3], 0)))); (void)Zz_2440;
V l_2441 = js_arr(nullptr, 0); (void)l_2441;
{ int k_2442 = 0; (void)k_2442; for (; (((float)(k_2442) < n_2433)); k_2442++) { float a_2443 = (((float)(k_2442) / n_2433) * TAU_1607); (void)a_2443;
float x_2444 = (sinf(a_2443) * num(w_2436)); (void)x_2444;
float z_2445 = ((cosf(a_2443) * num(w_2436)) * num(E[4])); (void)z_2445;
(void)js_mcall(l_2441, W[221], M_push, 1, Vs({ js_arr(Vs({ js_add(ox_1621, (num(js_add(js_add(idx(c_2437, 0), (num(idx(R_2435, 0)) * x_2444)), (Zx_2438 * z_2445))) * num(S_1620))), N((num(oy_1622) - ((num(js_add(js_add(idx(c_2437, 1), (num(idx(R_2435, 1)) * x_2444)), (Zy_2439 * z_2445))) - (num(js_add(js_add(idx(c_2437, 2), (num(idx(R_2435, 2)) * x_2444)), (Zz_2440 * z_2445))) * 0.16f)) * num(S_1620)))) }), 2) })); } }
return l_2441;
return UNDEF;
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b367(V B_2401) {
V F_2402 = js_mcall(B_2401, W[803], M_none, 0, nullptr); (void)F_2402;
V D_2403 = get(B_2401, W[770], &C[1391]); (void)D_2403;
V q_2404 = get(B_2401, W[766], &C[1392]); (void)q_2404;
V r_2405 = get(get(F_2402, W[559], &C[1393]), W[94], &C[1394]); (void)r_2405;
V f_2406 = get(get(F_2402, W[559], &C[1395]), W[787], &C[1396]); (void)f_2406;
V u_2407 = get(get(F_2402, W[559], &C[1397]), W[785], &C[1398]); (void)u_2407;
V H_2408 = js_mcall(get(D_2403, W[180], &C[1399]), W[248], M_map, 1, Vs({ js_fn(w368, Vs({ D_2403 }), 1) })); (void)H_2408;
float deep_2409 = 0.62f; (void)deep_2409;
V C_2410 = js_fn(w369, Vs({ q_2404 }), 1); (void)C_2410;
V half_2411 = js_fn(w370, Vs({ H_2408 }), 1); (void)half_2411;
V hr_2412 = get(get(F_2402, W[762], &C[1404]), W[94], &C[1405]); (void)hr_2412;
V turn_2413 = js_fn(w371, Vs({ r_2405, hr_2412 }), 2); (void)turn_2413;
V skin_2414 = js_fn(w372, Vs({ turn_2413, half_2411, val(deep_2409), C_2410, u_2407 }), 5); (void)skin_2414;
V ring_2415 = js_fn(w373, Vs({ turn_2413, half_2411, C_2410, u_2407, val(deep_2409) }), 5); (void)ring_2415;
return js_objlit(KT[273], Vs({ F_2402, D_2403, C_2410, half_2411, skin_2414, ring_2415, f_2406, B((num(idx(f_2406, 2)) > 0.06f)), N(fabsf(num(idx(f_2406, 0)))) }), 9);
return UNDEF;
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:251 */
static float b376(V a_2450, V b_2451) {
return ({ auto t_3061 = (num(idx(a_2450, 0)) - num(idx(b_2451, 0))); tru(t_3061) ? t_3061 : (num(idx(a_2450, 1)) - num(idx(b_2451, 1))); });
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:251 */
static float b377(V o_2452, V a_2453, V b_2454) {
return (((num(idx(a_2453, 0)) - num(idx(o_2452, 0))) * (num(idx(b_2454, 1)) - num(idx(o_2452, 1)))) - ((num(idx(a_2453, 1)) - num(idx(o_2452, 1))) * (num(idx(b_2454, 0)) - num(idx(o_2452, 0)))));
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:251 */
static V b375(V p_2447) {
p_2447 = js_mcall(js_mcall(p_2447, W[254], M_slice, 0, nullptr), W[887], M_sort, 1, Vs({ js_fn(w376, nullptr, 0) }));
V c_2448 = js_fn(w377, nullptr, 0); (void)c_2448;
V h_2449 = js_arr(nullptr, 0); (void)h_2449;
{ V l_3062 = js_arr(Vs({ p_2447, js_mcall(js_mcall(p_2447, W[254], M_slice, 0, nullptr), W[250], M_reverse, 0, nullptr) }), 2); if (l_3062.t != T_OBJ || l_3062.o->kind != K_ARR) js_bad("for of"); else for (int i_3063 = 0; i_3063 < l_3062.o->n; i_3063++) { V l_2455 = l_3062.o->v[i_3063]; (void)l_2455; { float s_2456 = js_len(h_2449); (void)s_2456;
{ V l_3065 = l_2455; if (l_3065.t != T_OBJ || l_3065.o->kind != K_ARR) js_bad("for of"); else for (int i_3066 = 0; i_3066 < l_3065.o->n; i_3066++) { V q_2457 = l_3065.o->v[i_3066]; (void)q_2457; { while ((((js_len(h_2449) > (s_2456 + (float)(1)))) && ((num(js_call(c_2448, 3, Vs({ idx(h_2449, (js_len(h_2449) - (float)(2))), idx(h_2449, (js_len(h_2449) - (float)(1))), q_2457 }))) <= (float)(0))))) { (void)js_mcall(h_2449, W[890], M_pop, 0, nullptr); }
(void)js_mcall(h_2449, W[221], M_push, 1, Vs({ q_2457 })); } } }
(void)js_mcall(h_2449, W[890], M_pop, 0, nullptr); } } }
return h_2449;
return UNDEF;
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:253 */
static V b379(V *E, V v_2469) {
return js_mcall(E[0], W[130], M_none, 3, Vs({ v_2469, N((float)(12)), N((num(E[1]) - (num(E[2]) / (float)(2)))) }));
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:252 */
static V b378(V T_2458, V v0_2459, V v1_2460, float more_2461, V c_2462, float round_2463) {
V a_2464 = b242(js_mcall(T_2458, W[889], M_none, 1, Vs({ v0_2459 }))); (void)a_2464;
V b_2465 = b242(js_mcall(T_2458, W[889], M_none, 1, Vs({ v1_2460 }))); (void)b_2465;
float d_2466 = hyp((num(idx(b_2465, 0)) - num(idx(a_2464, 0))), (num(idx(b_2465, 1)) - num(idx(a_2464, 1)))); (void)d_2466;
V rim_2467 = js_fn(w379, Vs({ T_2458, val(more_2461), val(round_2463) }), 3); (void)rim_2467;
if (((d_2466 > (((0.55f * fabsf((num(v1_2460) - num(v0_2459)))) * num(get(get(T_2458, W[770], &C[1406]), W[759], &C[1407]))) * num(S_1620))))) { V n_2470 = js_arr(Vs({ N(((-(num(idx(b_2465, 1)) - num(idx(a_2464, 1)))) / d_2466)), N(((num(idx(b_2465, 0)) - num(idx(a_2464, 0))) / d_2466)) }), 2); (void)n_2470;
V l_2471 = js_arr(nullptr, 0); (void)l_2471;
V r_2472 = js_arr(nullptr, 0); (void)r_2472;
float M_2473 = mx((float)(2), rnd(((num(v1_2460) - num(v0_2459)) * (float)(12)))); (void)M_2473;
{ int i_2474 = 0; (void)i_2474; for (; (((float)(i_2474) <= M_2473)); i_2474++) { V p_2475 = js_call(rim_2467, 1, Vs({ js_call(mix_1604, 3, Vs({ v0_2459, v1_2460, N(((float)(i_2474) / M_2473)) })) })); (void)p_2475;
V lo_2476 = idx(p_2475, 0); (void)lo_2476;
V hi_2477 = idx(p_2475, 0); (void)hi_2477;
float least_2478 = 1000000000.f; (void)least_2478;
float most_2479 = (-1000000000.f); (void)most_2479;
{ V l_3068 = p_2475; if (l_3068.t != T_OBJ || l_3068.o->kind != K_ARR) js_bad("for of"); else for (int i_3069 = 0; i_3069 < l_3068.o->n; i_3069++) { V q_2480 = l_3068.o->v[i_3069]; (void)q_2480; { float k_2481 = ((num(idx(q_2480, 0)) * num(idx(n_2470, 0))) + (num(idx(q_2480, 1)) * num(idx(n_2470, 1)))); (void)k_2481;
if (((k_2481 < least_2478))) { least_2478 = k_2481;
lo_2476 = q_2480; }
if (((k_2481 > most_2479))) { most_2479 = k_2481;
hi_2477 = q_2480; } } } }
(void)js_mcall(l_2471, W[221], M_push, 1, Vs({ lo_2476 }));
(void)js_mcall(r_2472, W[221], M_push, 1, Vs({ hi_2477 })); } }
(void)b244(js_mcall(l_2471, W[249], M_concat, 1, Vs({ js_mcall(r_2472, W[250], M_reverse, 0, nullptr) })), c_2462, N((round_2463 * num(S_1620))));
(void)b244(b375(js_call(rim_2467, 1, Vs({ v0_2459 }))), c_2462, N((round_2463 * num(S_1620))));
(void)b244(b375(js_call(rim_2467, 1, Vs({ v1_2460 }))), c_2462, N((round_2463 * num(S_1620))));
return UNDEF; }
V p_2468 = js_arr(nullptr, 0); (void)p_2468;
{ int i_2482 = 0; (void)i_2482; for (; ((i_2482 <= 6)); i_2482++) { (void)js_mcall(p_2468, W[221], M_push, 1, Vs({ js_mcall(T_2458, W[130], M_none, 3, Vs({ js_call(mix_1604, 3, Vs({ v0_2459, v1_2460, N(((float)(i_2482) / (float)(6))) })), N((float)(8)), N((more_2461 - (round_2463 / (float)(2)))) })) })); } }
{ int i_2483 = 0; (void)i_2483; for (; ((i_2483 < 6)); i_2483++) { (void)b244(b375(js_mcall(idx(p_2468, i_2483), W[249], M_concat, 1, Vs({ idx(p_2468, (i_2483 + 1)) }))), c_2462, N((round_2463 * num(S_1620)))); } }
return UNDEF;
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:267 */
static V b381(V *E, V c_2494) {
return (tru(E[0]) ? b239(c_2494, N(0.12f)) : c_2494);
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:277 */
static V b386(V *E, V c_2541) {
return (tru(E[0]) ? b239(c_2541, N(0.12f)) : c_2541);
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b252(V *E, V v_1765, V j_1766) {
return js_call(mix_1604, 3, Vs({ v_1765, idx(idx(E[0], (num(E[1]) + (float)(1))), j_1766), N(num(E[2])) }));
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b251(V *E, float t_1762) {
float i_1763 = mn((num(E[0]) - (float)(1)), floorf((t_1762 * num(E[0])))); (void)i_1763;
float k_1764 = ((t_1762 * num(E[0])) - i_1763); (void)k_1764;
(void)js_mcall(E[1], W[221], M_push, 1, Vs({ js_mcall(idx(E[2], i_1763), W[248], M_map, 1, Vs({ js_fn(w252, Vs({ E[2], val(i_1763), val(k_1764) }), 3) })) }));
return UNDEF;
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b250(V p_1756, V a_1757, V b_1758) {
float n_1759 = (js_len(p_1756) - (float)(1)); (void)n_1759;
V o_1760 = js_arr(nullptr, 0); (void)o_1760;
V put_1761 = js_fn(w251, Vs({ val(n_1759), o_1760, p_1756 }), 3); (void)put_1761;
(void)js_call(put_1761, 1, Vs({ a_1757 }));
{ int i_1767 = 0; (void)i_1767; for (; (((float)(i_1767) <= n_1759)); i_1767++) { if ((((((float)(i_1767) / n_1759) > num(a_1757))) && ((((float)(i_1767) / n_1759) < num(b_1758))))) { (void)js_mcall(o_1760, W[221], M_push, 1, Vs({ idx(p_1756, i_1767) })); } } }
(void)js_call(put_1761, 1, Vs({ b_1758 }));
return o_1760;
return UNDEF;
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:280 */
static V b387(V p_2546) {
return b242(js_call(add_1598, 3, Vs({ p_2546, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:277 */
static V b385(V *E, V b_2529) {
V k_2530 = idx(SHOE_1675, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2529, W[769], &C[1434]), S(W[338]) }))); (void)k_2530;
V s_2531 = js_call(mix_1604, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_2529, W[769], &C[1435]), W[338], &C[1436]), W[24], &C[1437]) })); (void)s_2531;
V dim_2532 = js_fn(w386, Vs({ E[0] }), 1); (void)dim_2532;
V c_2533 = js_call(dim_2532, 1, Vs({ js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2529, W[769], &C[1438]), S(W[338]) })) })); (void)c_2533;
V low_2534 = js_call(add_1598, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_2534;
float len_2535 = (((tru(get(k_2530, W[38], &C[1439])) ? 1.35f : 0.62f) * num(s_2531)) * (tru(get(k_2530, W[36], &C[1440])) ? 1.08f : (float)(1))); (void)len_2535;
float w_2536 = (((tru(get(k_2530, W[891], &C[1441])) ? 0.4f : (tru(get(k_2530, W[36], &C[1442])) ? 0.38f : (tru(get(k_2530, W[860], &C[1443])) ? 0.58f : 0.5f))) * num(js_call(mix_1604, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_2529, W[769], &C[1444]), W[338], &C[1445]), W[24], &C[1446]) })))) * num(S_1620)); (void)w_2536;
float lift_2537 = (tru(get(k_2530, W[892], &C[1447])) ? 0.16f : (float)(0)); (void)lift_2537;
V heel_2538 = js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_2537)) })); (void)heel_2538;
V toe_2539 = js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N(len_2535) })); (void)toe_2539;
if (tru(E[4])) { if (((num(get(k_2530, W[893], &C[1448])) > 0.5f))) { V p_2542 = js_mcall(b250(b248(idx(E[5], js_add(get(I_1597, W[813], &C[1449]), E[6])), idx(E[5], js_add(get(I_1597, W[815], &C[1450]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2530, W[893], &C[1451])) * 0.5f))), N((float)(1))), W[248], M_map, 1, Vs({ at_1623 })); (void)p_2542;
set(g_1619, W[213], S(W[230]), &C[1452]);
(void)b243(p_2542, N(((0.6f * num(get(E[7], W[765], &C[1453]))) * num(S_1620))), c_2533, UNDEF);
set(g_1619, W[213], S(W[211]), &C[1454]);
(void)({ auto a_3075 = js_mcall(p_2542, W[254], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3076 = N((0.2f * num(S_1620))); auto a_3077 = js_call(dim_2532, 1, Vs({ b239(js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2529, W[769], &C[1455]), S(W[338]) })), N(0.22f)) })); auto a_3078 = UNDEF; b243(a_3075, a_3076, a_3077, a_3078); }); }
return UNDEF; }
if (tru(get(k_2530, W[894], &C[1456]))) { { V l_3079 = js_arr(Vs({ N((-0.12f)), N((len_2535 - 0.02f)) }), 2); if (l_3079.t != T_OBJ || l_3079.o->kind != K_ARR) js_bad("for of"); else for (int i_3080 = 0; i_3080 < l_3079.o->n; i_3080++) { V t_2543 = l_3079.o->v[i_3080]; (void)t_2543; { V p_2544 = b242(js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], t_2543 })), E[2], N(0.3f) }))); (void)p_2544;
(void)b245(idx(p_2544, 0), idx(p_2544, 1), N((0.13f * num(S_1620))), js_call(dim_2532, 1, Vs({ DARK_1609 }))); } } } }
if (tru(get(k_2530, W[892], &C[1457]))) { (void)b243(js_arr(Vs({ b242(js_call(add_1598, 3, Vs({ heel_2538, E[3].o->v[0], N((-0.02f)) }))), b242(js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ heel_2538, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_1620))), c_2533, UNDEF); }
if (tru(get(k_2530, W[895], &C[1458]))) { V sh_2545 = js_fn(w387, nullptr, 0); (void)sh_2545;
(void)({ auto a_3082 = js_arr(Vs({ js_call(sh_2545, 1, Vs({ heel_2538 })), js_call(sh_2545, 1, Vs({ toe_2539 })) }), 2); auto a_3083 = N(w_2536); auto a_3084 = js_call(dim_2532, 1, Vs({ (tru(get(k_2530, W[896], &C[1459])) ? S(W[439]) : PALE_1611) })); auto a_3085 = UNDEF; b243(a_3082, a_3083, a_3084, a_3085); }); }
if ((tru(get(k_2530, W[893], &C[1460])) && ((num(get(k_2530, W[893], &C[1461])) < 0.5f)))) { (void)b243(js_mcall(b250(b248(idx(E[5], js_add(get(I_1597, W[813], &C[1462]), E[6])), idx(E[5], js_add(get(I_1597, W[815], &C[1463]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2530, W[893], &C[1464])) * 0.5f))), N((float)(1))), W[248], M_map, 1, Vs({ at_1623 })), N(((0.56f * num(get(E[7], W[765], &C[1465]))) * num(S_1620))), c_2533, UNDEF); }
V body_2540 = (tru(get(k_2530, W[891], &C[1466])) ? js_call(dim_2532, 1, Vs({ E[8] })) : c_2533); (void)body_2540;
(void)b243(js_arr(Vs({ b242(heel_2538), b242(js_call(add_1598, 3, Vs({ heel_2538, E[3].o->v[0], N((len_2535 * 0.5f)) }))), b242(toe_2539) }), 3), N(w_2536), body_2540, UNDEF);
if ((tru(get(k_2530, W[36], &C[1467])) && !tru(get(k_2530, W[891], &C[1468])))) { (void)b243(js_arr(Vs({ b242(js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N((len_2535 * 0.7f)) }))), b242(js_call(add_1598, 3, Vs({ toe_2539, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_2536 * 0.62f)), body_2540, UNDEF); }
if (tru(get(k_2530, W[897], &C[1469]))) { V p_2547 = js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N((len_2535 * 0.55f)) })); (void)p_2547;
(void)b243(js_arr(Vs({ b242(js_call(add_1598, 3, Vs({ p_2547, E[2], N((-0.2f)) }))), b242(js_call(add_1598, 3, Vs({ p_2547, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_1620))), c_2533, UNDEF);
(void)b243(js_arr(Vs({ b242(js_call(add_1598, 3, Vs({ heel_2538, E[2], N((-0.2f)) }))), b242(js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_1620))), c_2533, UNDEF); }
if (tru(get(k_2530, W[898], &C[1470]))) { { V l_3086 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_3086.t != T_OBJ || l_3086.o->kind != K_ARR) js_bad("for of"); else for (int i_3087 = 0; i_3087 < l_3086.o->n; i_3087++) { V t_2548 = l_3086.o->v[i_3087]; (void)t_2548; { V p_2549 = js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N((len_2535 * num(t_2548))) })), E[2], N((((-w_2536) / num(S_1620)) * 0.3f)) })); (void)p_2549;
V e_2550 = js_call(add_1598, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[94], &C[1471]), N(0.1f) })); (void)e_2550;
(void)({ auto a_3089 = js_arr(Vs({ b242(js_call(sub_1599, 2, Vs({ p_2549, e_2550 }))), b242(js_call(add_1598, 2, Vs({ p_2549, e_2550 }))) }), 2); auto a_3090 = N((0.06f * num(S_1620))); auto a_3091 = js_call(dim_2532, 1, Vs({ b241(get(b_2529, W[769], &C[1472]), S(W[338]), js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2529, W[769], &C[1473]), S(W[338]) }))) })); auto a_3092 = UNDEF; b243(a_3089, a_3090, a_3091, a_3092); }); } } } }
if (tru(get(k_2530, W[38], &C[1474]))) { V p_2551 = b242(toe_2539); (void)p_2551;
(void)b245(idx(p_2551, 0), idx(p_2551, 1), N((w_2536 * 0.85f)), c_2533); }
if (tru(get(k_2530, W[899], &C[1475]))) { { V l_3093 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3093.t != T_OBJ || l_3093.o->kind != K_ARR) js_bad("for of"); else for (int i_3094 = 0; i_3094 < l_3093.o->n; i_3094++) { V t_2553 = l_3093.o->v[i_3094]; (void)t_2553; { V p_2554 = js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N((len_2535 * 0.55f)) })), get(E[9], W[94], &C[1476]), N((num(t_2553) * 0.1f)) })); (void)p_2554;
(void)b243(js_arr(Vs({ b242(p_2554), b242(js_call(add_1598, 3, Vs({ js_call(add_1598, 2, Vs({ p_2554, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[94], &C[1477]), N((num(t_2553) * 0.06f)) }))) }), 2), N((0.13f * num(S_1620))), c_2533, UNDEF); } } }
V n_2552 = b242(js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N((len_2535 * 1.25f)) }))); (void)n_2552;
(void)b245(idx(n_2552, 0), idx(n_2552, 1), N((0.06f * num(S_1620))), js_call(dim_2532, 1, Vs({ b241(get(b_2529, W[769], &C[1478]), S(W[338]), js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2529, W[769], &C[1479]), S(W[338]) }))) }))); }
if (tru(get(k_2530, W[900], &C[1480]))) { V p_2555 = b242(js_call(add_1598, 3, Vs({ low_2534, E[3].o->v[0], N(0.06f) }))); (void)p_2555;
(void)b245(idx(p_2555, 0), N((num(idx(p_2555, 1)) - (0.06f * num(S_1620)))), N((0.27f * num(S_1620))), js_call(dim_2532, 1, Vs({ PALE_1611 }))); }
return UNDEF;
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:275 */
static V b384(V B_2514, V m_2515, V L_2516, V far_2517, V over_2518) {
V q_2519 = get(B_2514, W[766], &C[1419]); (void)q_2519;
V D_2520 = get(B_2514, W[770], &C[1420]); (void)D_2520;
V F_2521 = get(js_mcall(B_2514, W[803], M_none, 0, nullptr), W[762], &C[1421]); (void)F_2521;
V a_2522 = idx(q_2519, js_add(get(I_1597, W[817], &C[1422]), m_2515)); (void)a_2522;
V sh_2523 = js_call(unit_1601, 1, Vs({ js_call(sub_1599, 2, Vs({ a_2522, idx(q_2519, js_add(get(I_1597, W[815], &C[1423]), m_2515)) })) })); (void)sh_2523;
int o_2524 = (tru(m_2515) ? 1 : (-1)); (void)o_2524;
Obj *v_2525 = box(js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2521, W[787], &C[1424]), N((float)(1)) })), get(F_2521, W[94], &C[1425]), N(((float)(o_2524) * 0.62f)) })));
bset(v_2525, js_call(add_1598, 3, Vs({ v_2525->v[0], get(F_2521, W[785], &C[1426]), N(0.38f) })));
bset(v_2525, js_call(add_1598, 3, Vs({ v_2525->v[0], sh_2523, N((-num(js_call(dot_1600, 2, Vs({ v_2525->v[0], sh_2523 }))))) })));
float flat_2526 = (num(js_call(cl_1605, 1, Vs({ N(((float)(1) - ((num(idx(a_2522, 1)) - num(get(D_2520, W[763], &C[1427]))) / 0.5f))) }))) * num(js_call(cl_1605, 1, Vs({ N(((num(idx(get(F_2521, W[785], &C[1428]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_2526;
bset(v_2525, js_call(unit_1601, 2, Vs({ v_2525->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_2525, js_call(unit_1601, 2, Vs({ js_arr(Vs({ idx(v_2525->v[0], 0), N((num(idx(v_2525->v[0], 1)) * ((float)(1) - flat_2526))), idx(v_2525->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_2527 = js_call(unit_1601, 2, Vs({ js_call(add_1598, 3, Vs({ sh_2523, v_2525->v[0], N((-num(js_call(dot_1600, 2, Vs({ sh_2523, v_2525->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_2527;
V skin_2528 = idx(get(get(P_1595, W[628], &C[1429]), W[449], &C[1430]), get(get(get(B_2514, W[769], &C[1431]), W[310], &C[1432]), W[309], &C[1433])); (void)skin_2528;
(void)js_call(L_2516, 2, Vs({ S(W[338]), js_fn(w385, Vs({ far_2517, a_2522, dn_2527, O(v_2525), over_2518, q_2519, m_2515, D_2520, skin_2528, F_2521 }), 10) }));
return UNDEF;
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:271 */
static V b383(V *E, V v_2510) {
return js_arr(Vs({ js_add(idx(v_2510, 0), num(E[0])), idx(v_2510, 1) }), 2);
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:269 */
static V b382(V *E, V b_2495) {
V kind_2496 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2495, W[769], &C[1481]), S(W[335]) })); (void)kind_2496;
V t_3096 = idx(PANTS_1676, kind_2496); V l_2497 = idx(t_3096, 0); (void)l_2497; V fat_2498 = idx(t_3096, 1); (void)fat_2498; V more_2499 = idx(t_3096, 2); (void)more_2499;
V c_2500 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2495, W[769], &C[1482]), S(W[335]) })); (void)c_2500;
V A_2501 = get(get(b_2495, W[769], &C[1483]), W[335], &C[1484]); (void)A_2501;
if (!tru(l_2497)) { return UNDEF; }
V e_2502 = js_call(cl_1605, 3, Vs({ N((num(l_2497) * num(((eq(kind_2496, S(W[389]))) ? js_call(mix_1604, 3, Vs({ N(0.5f), N(1.7f), get(A_2501, W[27], &C[1485]) })) : js_call(mix_1604, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_2501, W[27], &C[1486])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_2502;
float W_2503 = (num(E[0]) + (((num(fat_2498) * num(js_call(mix_1604, 3, Vs({ N(0.3f), N(1.9f), get(A_2501, W[24], &C[1487]) })))) + 0.05f) * num(S_1620))); (void)W_2503;
V t_2504 = js_mcall(b250(E[1], N((float)(0)), e_2502), W[248], M_map, 1, Vs({ at_1623 })); (void)t_2504;
set(g_1619, W[213], S(W[230]), &C[1488]);
(void)b243(t_2504, N(W_2503), js_call(E[2], 1, Vs({ c_2500 })), UNDEF);
set(g_1619, W[213], S(W[211]), &C[1489]);
(void)b245(idx(idx(t_2504, 0), 0), idx(idx(t_2504, 0), 1), N((W_2503 / (float)(2))), js_call(E[2], 1, Vs({ c_2500 })));
if ((eq(more_2499, S(W[901])))) { V k_2505 = js_mcall(b250(E[1], N((num(e_2502) * 0.55f)), e_2502), W[248], M_map, 1, Vs({ at_1623 })); (void)k_2505;
{ int i_2506 = 1; (void)i_2506; for (; (((float)(i_2506) < js_len(k_2505))); i_2506++) { set(g_1619, W[213], ((((float)(i_2506) == (js_len(k_2505) - (float)(1)))) ? S(W[230]) : S(W[211])), &C[1490]);
(void)b243(js_arr(Vs({ idx(k_2505, (i_2506 - 1)), idx(k_2505, i_2506) }), 2), N((W_2503 * ((float)(1) + (0.75f * powr(((float)(i_2506) / (js_len(k_2505) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_2500 })), UNDEF); } }
set(g_1619, W[213], S(W[211]), &C[1491]); }
if ((eq(more_2499, S(W[902])))) { set(g_1619, W[213], S(W[230]), &C[1492]);
(void)({ auto a_3097 = js_mcall(b250(E[1], N((num(e_2502) - 0.06f)), e_2502), W[248], M_map, 1, Vs({ at_1623 })); auto a_3098 = N((W_2503 * 0.9f)); auto a_3099 = js_call(E[2], 1, Vs({ b239(c_2500, N(0.28f)) })); auto a_3100 = UNDEF; b243(a_3097, a_3098, a_3099, a_3100); });
set(g_1619, W[213], S(W[211]), &C[1493]); }
if ((eq(more_2499, S(W[903])))) { V s_2507 = get(js_mcall(E[3], W[803], M_none, 0, nullptr), W[762], &C[1494]); (void)s_2507;
int o_2508 = (tru(E[4]) ? 1 : (-1)); (void)o_2508;
float k_2509 = (((fabsf(num(idx(get(s_2507, W[94], &C[1495]), 2))) < 0.75f)) ? (((float)((o_2508 * (((num(idx(get(s_2507, W[94], &C[1496]), 0)) > (float)(0))) ? 1 : (-1)))) * W_2503) * 0.33f) : (float)(0)); (void)k_2509;
(void)({ auto a_3101 = js_mcall(js_mcall(b250(E[1], N(0.06f), e_2502), W[248], M_map, 1, Vs({ at_1623 })), W[248], M_map, 1, Vs({ js_fn(w383, Vs({ val(k_2509) }), 1) })); auto a_3102 = N((0.09f * num(S_1620))); auto a_3103 = js_call(E[2], 1, Vs({ b241(get(b_2495, W[769], &C[1497]), S(W[335]), c_2500) })); auto a_3104 = UNDEF; b243(a_3101, a_3102, a_3103, a_3104); }); }
if ((eq(more_2499, S(W[904])))) { V k_2511 = js_mcall(b250(E[1], N(0.34f), N(0.5f)), W[248], M_map, 1, Vs({ at_1623 })); (void)k_2511;
set(g_1619, W[213], S(W[230]), &C[1498]);
(void)b243(k_2511, N((W_2503 * 1.16f)), js_call(E[2], 1, Vs({ b239(c_2500, N(0.16f)) })), UNDEF);
(void)({ auto a_3106 = js_mcall(k_2511, W[254], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3107 = N((W_2503 * 1.18f)); auto a_3108 = js_call(E[2], 1, Vs({ ({ auto t_3105 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(b_2495, W[769], &C[1499]), S(W[335]) })); tru(t_3105) ? t_3105 : b239(c_2500, N(0.32f)); }) })); auto a_3109 = UNDEF; b243(a_3106, a_3107, a_3108, a_3109); });
set(g_1619, W[213], S(W[211]), &C[1500]); }
if ((eq(more_2499, S(W[905])))) { set(g_1619, W[213], S(W[230]), &C[1501]);
{ V l_3110 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_3110.t != T_OBJ || l_3110.o->kind != K_ARR) js_bad("for of"); else for (int i_3111 = 0; i_3111 < l_3110.o->n; i_3111++) { V v_2512 = l_3110.o->v[i_3111]; (void)v_2512; { (void)({ auto a_3113 = js_mcall(b250(E[1], v_2512, js_add(v_2512, 0.03f)), W[248], M_map, 1, Vs({ at_1623 })); auto a_3114 = N((W_2503 * 0.72f)); auto a_3115 = js_call(E[2], 1, Vs({ E[5] })); auto a_3116 = UNDEF; b243(a_3113, a_3114, a_3115, a_3116); }); } } }
set(g_1619, W[213], S(W[211]), &C[1502]); }
if ((eq(more_2499, S(W[906])))) { set(g_1619, W[213], S(W[230]), &C[1503]);
{ float v_2513 = 0.1f; (void)v_2513; for (; ((v_2513 < num(e_2502))); ({ auto t_3117 = (v_2513 + 0.14f); v_2513 = t_3117; t_3117; })) { (void)({ auto a_3119 = js_mcall(b250(E[1], N(v_2513), N((v_2513 + 0.03f))), W[248], M_map, 1, Vs({ at_1623 })); auto a_3120 = N(W_2503); auto a_3121 = js_call(E[2], 1, Vs({ ({ auto t_3118 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(b_2495, W[769], &C[1504]), S(W[335]) })); tru(t_3118) ? t_3118 : b239(c_2500, N(0.3f)); }) })); auto a_3122 = UNDEF; b243(a_3119, a_3120, a_3121, a_3122); }); } }
set(g_1619, W[213], S(W[211]), &C[1505]);
(void)({ auto a_3124 = js_mcall(b250(E[1], N(0.03f), N((num(e_2502) - 0.01f))), W[248], M_map, 1, Vs({ at_1623 })); auto a_3125 = N((0.07f * num(S_1620))); auto a_3126 = js_call(E[2], 1, Vs({ ({ auto t_3123 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(b_2495, W[769], &C[1506]), S(W[335]) })); tru(t_3123) ? t_3123 : b239(c_2500, N(0.3f)); }) })); auto a_3127 = UNDEF; b243(a_3124, a_3125, a_3126, a_3127); }); }
return UNDEF;
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:266 */
static V b380(V B_2484, V m_2485, V L_2486, V far_2487) {
V q_2488 = get(B_2484, W[766], &C[1408]); (void)q_2488;
V D_2489 = get(B_2484, W[770], &C[1409]); (void)D_2489;
V skin_2490 = idx(get(get(P_1595, W[628], &C[1410]), W[449], &C[1411]), get(get(get(B_2484, W[769], &C[1412]), W[310], &C[1413]), W[309], &C[1414])); (void)skin_2490;
V p_2491 = b248(idx(q_2488, js_add(get(I_1597, W[813], &C[1415]), m_2485)), idx(q_2488, js_add(get(I_1597, W[815], &C[1416]), m_2485)), idx(q_2488, js_add(get(I_1597, W[817], &C[1417]), m_2485)), (float)(12), 0.55f); (void)p_2491;
float w_2492 = ((0.44f * num(get(D_2489, W[765], &C[1418]))) * num(S_1620)); (void)w_2492;
V dim_2493 = js_fn(w381, Vs({ far_2487 }), 1); (void)dim_2493;
(void)({ auto a_3071 = js_mcall(p_2491, W[248], M_map, 1, Vs({ at_1623 })); auto a_3072 = N(w_2492); auto a_3073 = js_call(dim_2493, 1, Vs({ skin_2490 })); auto a_3074 = UNDEF; b243(a_3071, a_3072, a_3073, a_3074); });
(void)b384(B_2484, m_2485, L_2486, far_2487, N((float)(0)));
(void)js_call(L_2486, 2, Vs({ S(W[335]), js_fn(w382, Vs({ val(w_2492), p_2491, dim_2493, B_2484, m_2485, skin_2490 }), 6) }));
(void)b384(B_2484, m_2485, L_2486, far_2487, N((float)(1)));
return UNDEF;
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:292 */
static V b389(V *E, V x0_2581, V y0_2582, V x1_2583, V y1_2584, V w_2585, V col_2586) {
if (w_2585.t == T_UNDEF) w_2585 = N(0.52f); if (col_2586.t == T_UNDEF) col_2586 = E[0]; return b298(col_2586, w_2585, js_arr(Vs({ x0_2581, y0_2582, x1_2583, y1_2584 }), 4));
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:292 */
static V b390(V *E, V x_2587, V w_2588, V col_2589) {
return js_call(E[0], 6, Vs({ x_2587, N((-num(w_2588))), x_2587, w_2588, N(0.5f), col_2589 }));
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:286 */
static V b388(V B_2556, V m_2557, V far_2558) {
V q_2559 = get(B_2556, W[766], &C[1507]); (void)q_2559;
V F_2560 = get(js_mcall(B_2556, W[803], M_none, 0, nullptr), W[559], &C[1508]); (void)F_2560;
V h_2561 = idx(q_2559, js_add(get(I_1597, W[811], &C[1509]), m_2557)); (void)h_2561;
V e_2562 = js_call(unit_1601, 1, Vs({ js_call(sub_1599, 2, Vs({ h_2561, idx(q_2559, js_add(get(I_1597, W[809], &C[1510]), m_2557)) })) })); (void)e_2562;
V a_2563 = b242(h_2561); (void)a_2563;
V b_2564 = b242(js_call(add_1598, 3, Vs({ h_2561, e_2562, N(0.5f) }))); (void)b_2564;
V th_2565 = js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2560, W[787], &C[1511]), N(0.5f) })), get(F_2560, W[94], &C[1512]), N((tru(m_2557) ? (-0.5f) : 0.5f)) })); (void)th_2565;
V t_2566 = js_call(unit_1601, 1, Vs({ js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ th_2565, e_2562, N((-num(js_call(dot_1600, 2, Vs({ th_2565, e_2562 }))))) })), get(F_2560, W[785], &C[1513]), N(1.1f) })) })); (void)t_2566;
V n_2567 = b242(js_call(add_1598, 3, Vs({ h_2561, t_2566, N(0.5f) }))); (void)n_2567;
V kind_2568 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2556, W[769], &C[1514]), S(W[343]) })); (void)kind_2568;
if (((tru(m_2557) && tru(get(get(get(B_2556, W[769], &C[1515]), W[342], &C[1516]), W[308], &C[1517]))) && tru(idx(GRIP_1679, kind_2568)))) { kind_2568 = S(W[584]); }
V own_2569 = js_mcall(P_1595, W[200], M_none, 1, Vs({ get(B_2556, W[769], &C[1518]) })); (void)own_2569;
V c_2570 = b239(own_2569, N((tru(far_2558) ? 0.16f : 0.06f))); (void)c_2570;
V ink_2571 = b239(c_2570, N(0.34f)); (void)ink_2571;
float k_2572 = ((((0.27f * num(get(get(B_2556, W[770], &C[1519]), W[765], &C[1520]))) * num(b278(num(get(get(get(B_2556, W[769], &C[1521]), W[343], &C[1522]), W[24], &C[1523]))))) * ((float)(1) + (num(idx(h_2561, 2)) * 0.05f))) * num(S_1620)); (void)k_2572;
if ((eq(kind_2568, S(W[344])))) { (void)b245(idx(a_2563, 0), idx(a_2563, 1), N(k_2572), c_2570);
V p_2580 = js_call(unit_1601, 1, Vs({ js_call(add_1598, 3, Vs({ t_2566, e_2562, N(0.55f) })) })); (void)p_2580;
(void)b243(js_arr(Vs({ a_2563, b242(js_call(add_1598, 3, Vs({ h_2561, p_2580, N(((0.3f * num(get(get(B_2556, W[770], &C[1524]), W[765], &C[1525]))) * num(b278(num(get(get(get(B_2556, W[769], &C[1526]), W[343], &C[1527]), W[24], &C[1528])))))) }))) }), 2), N(((0.15f / 0.27f) * k_2572)), c_2570, UNDEF);
return UNDEF; }
float X_2573 = (num(idx(b_2564, 0)) - num(idx(a_2563, 0))); (void)X_2573;
float Y1_2574 = (num(idx(b_2564, 1)) - num(idx(a_2563, 1))); (void)Y1_2574;
float long_2575 = (hyp(X_2573, Y1_2574) / (0.5f * num(S_1620))); (void)long_2575;
float side_2576 = (((X_2573 * (num(idx(n_2567, 1)) - num(idx(a_2563, 1)))) - (Y1_2574 * (num(idx(n_2567, 0)) - num(idx(a_2563, 0))))) / (num(S_1620) * num(S_1620))); (void)side_2576;
V keep_2577 = ({ auto t_3128 = ({ auto t_3129 = get(B_2556, W[907], &C[1529]); tru(t_3129) ? t_3129 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_2556, W[907], t_3128, &C[1530]); t_3128; }); (void)keep_2577;
if (((fabsf(side_2576) > 0.02f))) { setidx(keep_2577, m_2557, val((((side_2576 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(a_2563, 0), idx(a_2563, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N(atan2f(Y1_2574, X_2573)) }));
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N(((k_2572 * 1.32f) * num(js_call(mix_1604, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_1605, 1, Vs({ N(long_2575) })) }))))), N(((k_2572 * 1.32f) * num(idx(keep_2577, m_2557)))) }));
V f_2578 = js_fn(w389, Vs({ c_2570 }), 1); (void)f_2578;
V cuff_2579 = js_fn(w390, Vs({ f_2578 }), 1); (void)cuff_2579;
if ((eq(kind_2568, S(W[392])))) { (void)b245(N((float)(0)), N(0.12f), N(1.08f), c_2570);
(void)js_call(f_2578, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_2578, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b298(ink_2571, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b298(ink_2571, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b298(ink_2571, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_2568, S(W[584])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[238], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_1619, W[215], c_2570, &C[1531]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_call(f_2578, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_3130 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_3130.t != T_OBJ || l_3130.o->kind != K_ARR) js_bad("for of"); else for (int i_3131 = 0; i_3131 < l_3130.o->n; i_3131++) { V y_2590 = l_3130.o->v[i_3131]; (void)y_2590; { (void)b298(ink_2571, N(0.13f), js_arr(Vs({ N(0.62f), y_2590, N(1.02f), y_2590 }), 4)); } } }
(void)b298(ink_2571, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_2568, S(W[583])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.95f), c_2570);
{ V l_3133 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_3133.t != T_OBJ || l_3133.o->kind != K_ARR) js_bad("for of"); else for (int i_3134 = 0; i_3134 < l_3133.o->n; i_3134++) { V t_3135 = l_3133.o->v[i_3134]; V x_2591 = idx(t_3135, 0); (void)x_2591; V y_2592 = idx(t_3135, 1); (void)y_2592; { (void)js_call(f_2578, 5, Vs({ N(0.3f), N((num(y_2592) * 0.55f)), x_2591, y_2592, N(0.5f) })); } } }
(void)js_call(f_2578, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_2568, S(W[321])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.9f), c_2570);
{ V l_3136 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_3136.t != T_OBJ || l_3136.o->kind != K_ARR) js_bad("for of"); else for (int i_3137 = 0; i_3137 < l_3136.o->n; i_3137++) { V t_3138 = l_3136.o->v[i_3137]; V x_2593 = idx(t_3138, 0); (void)x_2593; V y_2594 = idx(t_3138, 1); (void)y_2594; { (void)js_call(f_2578, 5, Vs({ N(0.1f), N((num(y_2594) * 0.8f)), x_2593, y_2594, N(0.62f) })); } } }
(void)js_call(f_2578, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b298(ink_2571, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b298(ink_2571, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_2568, S(W[585])))) { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[238], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_1619, W[215], c_2570, &C[1532]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_call(f_2578, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_3139 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_3139.t != T_OBJ || l_3139.o->kind != K_ARR) js_bad("for of"); else for (int i_3140 = 0; i_3140 < l_3139.o->n; i_3140++) { V y_2595 = l_3139.o->v[i_3140]; (void)y_2595; { (void)b298(ink_2571, N(0.13f), js_arr(Vs({ N(0.45f), y_2595, N(0.95f), y_2595 }), 4)); } } } }
if (((eq(kind_2568, S(W[586]))) || (eq(kind_2568, S(W[556]))))) { (void)b245(N((float)(0)), N(0.05f), N((float)(1)), c_2570);
bool p_2596 = eq(kind_2568, S(W[586])); (void)p_2596;
(void)js_call(f_2578, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_2596) ? 2.1f : 2.f)), N(((p_2596) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_2578, 5, Vs({ N(0.2f), N(((p_2596) ? 0.05f : 0.55f)), N(((p_2596) ? 2.2f : 1.8f)), N(((p_2596) ? 0.15f : 0.75f)), N(((p_2596) ? 0.5f : 0.46f)) }));
(void)js_call(f_2578, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_2596) ? 0.85f : 0.55f)), N(((p_2596) ? 0.5f : (-0.02f))), N(0.48f), b239(c_2570, N(0.08f)) }));
if ((p_2596)) { (void)b298(ink_2571, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_3142 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_3142.t != T_OBJ || l_3142.o->kind != K_ARR) js_bad("for of"); else for (int i_3143 = 0; i_3143 < l_3142.o->n; i_3143++) { V y_2597 = l_3142.o->v[i_3143]; (void)y_2597; { (void)b298(ink_2571, N(0.13f), js_arr(Vs({ N(0.7f), y_2597, N((float)(1)), y_2597 }), 4)); } } } } }
if ((eq(kind_2568, S(W[451])))) { (void)b246(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_2570);
(void)js_call(f_2578, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_2579, 3, Vs({ N((-0.95f)), N(0.72f), b239(c_2570, N(0.28f)) })); }
if ((eq(kind_2568, S(W[452])))) { (void)b245(N(0.05f), N((float)(0)), N(1.f), c_2570);
{ V l_3145 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_3145.t != T_OBJ || l_3145.o->kind != K_ARR) js_bad("for of"); else for (int i_3146 = 0; i_3146 < l_3145.o->n; i_3146++) { V y_2598 = l_3145.o->v[i_3146]; (void)y_2598; { (void)js_call(f_2578, 5, Vs({ N(0.3f), y_2598, N((1.6f - (fabsf(num(y_2598)) * 0.4f))), N((num(y_2598) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_2578, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_3148 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_3148.t != T_OBJ || l_3148.o->kind != K_ARR) js_bad("for of"); else for (int i_3149 = 0; i_3149 < l_3148.o->n; i_3149++) { V y_2599 = l_3148.o->v[i_3149]; (void)y_2599; { (void)b298(ink_2571, N(0.11f), js_arr(Vs({ N((-0.35f)), y_2599, N(0.25f), y_2599 }), 4)); } } }
(void)js_call(cuff_2579, 3, Vs({ N((-1.f)), N(0.7f), b239(c_2570, N(0.14f)) })); }
if ((eq(kind_2568, S(W[453])))) { (void)b246(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_2570);
(void)js_call(f_2578, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b239(c_2570, N(0.1f)) }));
(void)b246(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b236(c_2570, PALE_1611, N(0.35f)));
(void)js_call(f_2578, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_1611 })); }
if ((eq(kind_2568, S(W[587])))) { (void)b246(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_2570);
{ V l_3151 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_3151.t != T_OBJ || l_3151.o->kind != K_ARR) js_bad("for of"); else for (int i_3152 = 0; i_3152 < l_3151.o->n; i_3152++) { V y_2601 = l_3151.o->v[i_3152]; (void)y_2601; { (void)b245(N((1.2f - (fabsf(num(y_2601)) * 0.25f))), y_2601, N(0.44f), c_2570); } } }
V pad_2600 = (((b238(own_2569) < 0.3f)) ? S(W[436]) : S(W[908])); (void)pad_2600;
(void)b246(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_2600);
{ V l_3154 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_3154.t != T_OBJ || l_3154.o->kind != K_ARR) js_bad("for of"); else for (int i_3155 = 0; i_3155 < l_3154.o->n; i_3155++) { V y_2602 = l_3154.o->v[i_3155]; (void)y_2602; { (void)b245(N((1.05f - (fabsf(num(y_2602)) * 0.22f))), y_2602, N(0.19f), pad_2600); } } } }
if ((eq(kind_2568, S(W[588])))) { (void)b245(N((float)(0)), N((float)(0)), N((float)(1)), c_2570);
{ V l_3157 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_3157.t != T_OBJ || l_3157.o->kind != K_ARR) js_bad("for of"); else for (int i_3158 = 0; i_3158 < l_3157.o->n; i_3158++) { V y_2603 = l_3157.o->v[i_3158]; (void)y_2603; { float x_2604 = (1.35f - (fabsf(num(y_2603)) * 0.4f)); (void)x_2604;
(void)js_call(f_2578, 5, Vs({ N(0.2f), N((num(y_2603) * 0.7f)), N(x_2604), y_2603, N(0.44f) }));
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N(x_2604), N((num(y_2603) - 0.24f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((x_2604 + 0.75f)), N((num(y_2603) - 0.12f)), N((x_2604 + 0.95f)), js_add(y_2603, 0.28f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((x_2604 + 0.4f)), js_add(y_2603, 0.22f), N(x_2604), js_add(y_2603, 0.24f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], PALE_1611, &C[1533]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } } } }
if ((eq(kind_2568, S(W[454])))) { (void)js_call(f_2578, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b245(N(0.25f), N((float)(0)), N(0.62f), b239(c_2570, N(0.2f)));
{ V l_3160 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3160.t != T_OBJ || l_3160.o->kind != K_ARR) js_bad("for of"); else for (int i_3161 = 0; i_3161 < l_3160.o->n; i_3161++) { V s_2605 = l_3160.o->v[i_3161]; (void)s_2605; { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N(0.3f), N((num(s_2605) * 0.3f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_2605) * 1.35f)), N(1.7f), N((num(s_2605) * 0.5f)) }));
set(g_1619, W[214], val(0.42f), &C[1534]);
set(g_1619, W[216], c_2570, &C[1535]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); } } }
(void)b245(N(0.25f), N((float)(0)), N(0.22f), b240(own_2569)); }
if ((eq(kind_2568, S(W[455])))) { (void)js_call(f_2578, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[439]) }));
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_1606) * 0.62f)), N((PI_1606 * 0.72f)) }));
set(g_1619, W[214], val(0.32f), &C[1536]);
set(g_1619, W[216], c_2570, &C[1537]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); }
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:309 */
static V b392(V *E, V c_2617) {
return b239(c_2617, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:310 */
static V b393(V *E, V b_2618) {
return ({ auto t_3167 = B(eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2618, W[769], &C[1549]), S(W[343]) })), S(W[344]))); tru(t_3167) ? t_3167 : ({ auto t_3168 = E[0]; tru(t_3168) ? get(get(get(b_2618, W[769], &C[1550]), W[342], &C[1551]), W[308], &C[1552]) : t_3168; }); });
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b394(V *E, V b_2619) {
if (tru(js_call(E[0], 1, Vs({ b_2619 })))) { (void)b388(b_2619, E[1], E[2]); }
return UNDEF;
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:250 */
static V b374(V c_2446) {
return (((b238(c_2446) > 0.8f)) ? S(W[406]) : PALE_1611);
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:311 */
static V b395(V *E, V b_2620) {
V s_2621 = idx(SHIRT_1674, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2620, W[769], &C[1553]), S(W[331]) }))); (void)s_2621;
V A_2622 = get(get(b_2620, W[769], &C[1554]), W[331], &C[1555]); (void)A_2622;
if (!tru(get(s_2621, W[29], &C[1556]))) { return UNDEF; }
V l_2623 = js_call(cl_1605, 3, Vs({ N((num(get(s_2621, W[29], &C[1557])) * num((((num(get(s_2621, W[29], &C[1558])) > 0.7f)) ? js_call(mix_1604, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_2622, W[29], &C[1559])) * (float)(2)))) })) : js_call(mix_1604, 3, Vs({ N(0.4f), N(1.9f), get(A_2622, W[29], &C[1560]) })))))), N(0.1f), N(0.97f) })); (void)l_2623;
V c0_2624 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2620, W[769], &C[1561]), S(W[331]) })); (void)c0_2624;
V z1_2625 = b241(get(b_2620, W[769], &C[1562]), S(W[331]), c0_2624); (void)z1_2625;
V c_2626 = (tru(get(s_2621, W[909], &C[1563])) ? b374(c0_2624) : (tru(get(s_2621, W[910], &C[1564])) ? ((eq(z1_2625, DARK_1609)) ? PALE_1611 : z1_2625) : c0_2624)); (void)c_2626;
float W_2627 = (num(E[0]) + (num(js_add(js_add(({ auto t_3169 = get(s_2621, W[860], &C[1565]); tru(t_3169) ? t_3169 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_2622, W[24], &C[1566]))))) * num(S_1620))); (void)W_2627;
V o_2628 = js_mcall(b250(E[1], N((float)(0)), l_2623), W[248], M_map, 1, Vs({ at_1623 })); (void)o_2628;
(void)b243(o_2628, N(W_2627), js_call(E[2], 1, Vs({ c_2626 })), UNDEF);
if (tru(get(s_2621, W[911], &C[1567]))) { set(g_1619, W[213], S(W[230]), &C[1568]);
(void)({ auto a_3170 = js_mcall(b250(E[1], N((num(l_2623) * 0.55f)), l_2623), W[248], M_map, 1, Vs({ at_1623 })); auto a_3171 = N((W_2627 * 1.35f)); auto a_3172 = js_call(E[2], 1, Vs({ c_2626 })); auto a_3173 = UNDEF; b243(a_3170, a_3171, a_3172, a_3173); });
set(g_1619, W[213], S(W[211]), &C[1569]); }
if (tru(get(s_2621, W[912], &C[1570]))) { V q_2629 = RAINBOW_1673; (void)q_2629;
set(g_1619, W[213], S(W[230]), &C[1571]);
{ int i_2630 = 0; (void)i_2630; for (; ((i_2630 < 5)); i_2630++) { (void)({ auto a_3174 = js_mcall(b250(E[1], N(((num(l_2623) * (float)(i_2630)) / (float)(5))), N(((num(l_2623) * (float)((i_2630 + 1))) / (float)(5)))), W[248], M_map, 1, Vs({ at_1623 })); auto a_3175 = N(W_2627); auto a_3176 = js_call(E[2], 1, Vs({ idx(q_2629, i_2630) })); auto a_3177 = UNDEF; b243(a_3174, a_3175, a_3176, a_3177); }); } }
set(g_1619, W[213], S(W[211]), &C[1572]); }
if (tru(get(s_2621, W[913], &C[1573]))) { set(g_1619, W[213], S(W[230]), &C[1574]);
{ float v_2631 = 0.12f; (void)v_2631; for (; ((v_2631 < num(l_2623))); ({ auto t_3178 = (v_2631 + 0.16f); v_2631 = t_3178; t_3178; })) { (void)({ auto a_3180 = js_mcall(b250(E[1], N(v_2631), N((v_2631 + 0.035f))), W[248], M_map, 1, Vs({ at_1623 })); auto a_3181 = N(W_2627); auto a_3182 = js_call(E[2], 1, Vs({ ({ auto t_3179 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(b_2620, W[769], &C[1575]), S(W[331]) })); tru(t_3179) ? t_3179 : b239(c_2626, N(0.3f)); }) })); auto a_3183 = UNDEF; b243(a_3180, a_3181, a_3182, a_3183); }); } }
set(g_1619, W[213], S(W[211]), &C[1576]); }
if (tru(get(s_2621, W[914], &C[1577]))) { { V l_3184 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_3184.t != T_OBJ || l_3184.o->kind != K_ARR) js_bad("for of"); else for (int i_3185 = 0; i_3185 < l_3184.o->n; i_3185++) { V v_2632 = l_3184.o->v[i_3185]; (void)v_2632; { V k_2633 = b242(idx(b250(E[1], N((num(l_2623) * num(v_2632))), N(((num(l_2623) * num(v_2632)) + 0.01f))), 0)); (void)k_2633;
(void)b245(idx(k_2633, 0), idx(k_2633, 1), N((0.09f * num(S_1620))), js_call(E[2], 1, Vs({ z1_2625 }))); } } } }
if (tru(get(s_2621, W[915], &C[1578]))) { { int i_2634 = 1; (void)i_2634; for (; ((i_2634 < 4)); i_2634++) { V z_2635 = js_mcall(b250(E[1], N(((num(l_2623) * (float)(i_2634)) / (float)(4))), N((((num(l_2623) * (float)(i_2634)) / (float)(4)) + 0.05f))), W[248], M_map, 1, Vs({ at_1623 })); (void)z_2635;
set(g_1619, W[213], S(W[230]), &C[1579]);
(void)b243(z_2635, N(W_2627), js_call(E[2], 1, Vs({ z1_2625 })), UNDEF);
set(g_1619, W[213], S(W[211]), &C[1580]); } } }
if (tru(get(s_2621, W[916], &C[1581]))) { (void)({ auto a_3187 = js_mcall(b250(E[1], N((num(l_2623) - 0.05f)), l_2623), W[248], M_map, 1, Vs({ at_1623 })); auto a_3188 = N((W_2627 * 0.95f)); auto a_3189 = js_call(E[2], 1, Vs({ b239(c_2626, N(0.22f)) })); auto a_3190 = UNDEF; b243(a_3187, a_3188, a_3189, a_3190); }); }
if ((tru(get(s_2621, W[917], &C[1582])) && !tru(get(s_2621, W[910], &C[1583])))) { (void)({ auto a_3191 = js_mcall(b250(E[1], l_2623, N(mn((float)(1), num(js_add(l_2623, 0.03f))))), W[248], M_map, 1, Vs({ at_1623 })); auto a_3192 = N((W_2627 * 0.86f)); auto a_3193 = js_call(E[2], 1, Vs({ PALE_1611 })); auto a_3194 = UNDEF; b243(a_3191, a_3192, a_3193, a_3194); }); }
if (tru(get(s_2621, W[918], &C[1584]))) { (void)({ auto a_3195 = js_mcall(b250(E[1], N((num(l_2623) - 0.03f)), l_2623), W[248], M_map, 1, Vs({ at_1623 })); auto a_3196 = N((W_2627 * 0.98f)); auto a_3197 = js_call(E[2], 1, Vs({ z1_2625 })); auto a_3198 = UNDEF; b243(a_3195, a_3196, a_3197, a_3198); }); }
return UNDEF;
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:314 */
static V b396(V *E, V b_2636) {
if (!tru(js_call(E[0], 1, Vs({ b_2636 })))) { (void)b388(b_2636, E[1], E[2]); }
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:308 */
static V b391(V B_2606, V m_2607, V L_2608, V far_2609) {
V q_2610 = get(B_2606, W[766], &C[1538]); (void)q_2610;
V D_2611 = get(B_2606, W[770], &C[1539]); (void)D_2611;
V skin_2612 = idx(get(get(P_1595, W[628], &C[1540]), W[449], &C[1541]), get(get(get(B_2606, W[769], &C[1542]), W[310], &C[1543]), W[309], &C[1544])); (void)skin_2612;
V p_2613 = b248(idx(q_2610, js_add(get(I_1597, W[807], &C[1545]), m_2607)), idx(q_2610, js_add(get(I_1597, W[809], &C[1546]), m_2607)), idx(q_2610, js_add(get(I_1597, W[811], &C[1547]), m_2607)), (float)(12), 0.7f); (void)p_2613;
float w_2614 = ((0.36f * num(get(D_2611, W[765], &C[1548]))) * num(S_1620)); (void)w_2614;
V dim_2615 = js_fn(w392, Vs({ far_2609 }), 1); (void)dim_2615;
(void)({ auto a_3163 = js_mcall(p_2613, W[248], M_map, 1, Vs({ at_1623 })); auto a_3164 = N(w_2614); auto a_3165 = js_call(dim_2615, 1, Vs({ skin_2612 })); auto a_3166 = UNDEF; b243(a_3163, a_3164, a_3165, a_3166); });
V plain_2616 = js_fn(w393, Vs({ m_2607 }), 1); (void)plain_2616;
(void)js_call(L_2608, 2, Vs({ S(W[343]), js_fn(w394, Vs({ plain_2616, m_2607, far_2609 }), 3) }));
(void)js_call(L_2608, 2, Vs({ S(W[331]), js_fn(w395, Vs({ val(w_2614), p_2613, dim_2615 }), 3) }));
(void)js_call(L_2608, 2, Vs({ S(W[343]), js_fn(w396, Vs({ plain_2616, m_2607, far_2609 }), 3) }));
return UNDEF;
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:319 */
static V b398(V *E, V b_2643) {
if ((tru(get(b_2643, W[774], &C[1599])) && (eq(get(get(b_2643, W[774], &C[1600]), W[171], &C[1601]), S(W[331]))))) { return UNDEF; }
V c_2644 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2643, W[769], &C[1602]), S(W[335]) })); (void)c_2644;
(void)b378(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_2643, W[769], &C[1603]), W[335], &C[1604]), W[24], &C[1605])))), c_2644, 0.3f);
return UNDEF;
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:322 */
static V b400(V *E, V v_2657, V a_2658, V k_2659) {
if (k_2659.t == T_UNDEF) k_2659 = N((float)(0)); return b242(js_mcall(E[0], W[449], M_none, 3, Vs({ v_2657, a_2658, js_add(E[1], k_2659) })));
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:326 */
static V b401(V *E, V v_2661, float w_2662, V col_2663) {
V p_2664 = js_arr(nullptr, 0); (void)p_2664;
{ int k_2665 = (-5); (void)k_2665; for (; ((k_2665 <= 5)); k_2665++) { float a_2666 = ((((float)(k_2665) / (float)(5)) * PI_1606) / (float)(2)); (void)a_2666;
V F_2667 = get(get(E[0], W[888], &C[1629]), W[559], &C[1630]); (void)F_2667;
(void)js_mcall(p_2664, W[221], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_2661, N((a_2666 - atan2f(num(idx(get(F_2667, W[787], &C[1631]), 0)), num(idx(get(F_2667, W[787], &C[1632]), 2))))) })) })); } }
(void)b243(p_2664, N((w_2662 * num(S_1620))), col_2663, UNDEF);
return UNDEF;
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:326 */
static V b402(V *E, V v_2668, V a_2669) {
V p_2670 = js_mcall(E[0], W[449], M_none, 3, Vs({ v_2668, a_2669, E[1] })); (void)p_2670;
return (((num(idx(js_call(sub_1599, 2, Vs({ p_2670, js_mcall(E[0], W[889], M_none, 1, Vs({ v_2668 })) })), 2)) > 0.06f)) ? b242(p_2670) : NUL_());
return UNDEF;
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:327 */
static V b403(V *E, V v_2677) {
return js_call(E[0], 2, Vs({ v_2677, N(num(E[1])) }));
}
static V w403(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b403(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:331 */
static V b404(V *E, float d_2687, V w_2688, V col_2689) {
return b244(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_2688))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2687 * 0.7f))), N(((-num(w_2688)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_2687)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2687 * 0.7f))), N((num(w_2688) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_2688 })) }), 5), col_2689, N((0.05f * num(S_1620))));
}
static V w404(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b404(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:321 */
static V b399(V *E, V b_2645) {
V s_2646 = idx(SHIRT_1674, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2645, W[769], &C[1608]), S(W[331]) }))); (void)s_2646;
V A_2647 = get(get(b_2645, W[769], &C[1609]), W[331], &C[1610]); (void)A_2647;
V c_2648 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2645, W[769], &C[1611]), S(W[331]) })); (void)c_2648;
V z_2649 = b241(get(b_2645, W[769], &C[1612]), S(W[331]), c_2648); (void)z_2649;
V more_2650 = js_add(js_add(({ auto t_3203 = get(s_2646, W[860], &C[1613]); tru(t_3203) ? t_3203 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_2647, W[24], &C[1614])) - 0.3f))); (void)more_2650;
V base_2651 = (tru(get(s_2646, W[909], &C[1615])) ? b374(c_2648) : c_2648); (void)base_2651;
V front_2652 = get(E[0], W[683], &C[1616]); (void)front_2652;
V on1_2653 = js_fn(w400, Vs({ E[0], more_2650 }), 2); (void)on1_2653;
V sh_2654 = js_mcall(js_arr(Vs({ idx(E[1], get(I_1597, W[807], &C[1617])), idx(E[1], get(I_1597, W[808], &C[1618])) }), 2), W[248], M_map, 1, Vs({ at_1623 })); (void)sh_2654;
if (tru(get(s_2646, W[920], &C[1619]))) { (void)b378(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b378(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b243(sh_2654, N(((0.42f * num(get(E[3], W[765], &C[1620]))) * num(S_1620))), E[2], UNDEF); }
if (tru(get(s_2646, W[921], &C[1621]))) { V p_2660 = b242(js_call(add_1598, 3, Vs({ js_mcall(E[0], W[889], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[787], &C[1622]), N((-0.35f)) }))); (void)p_2660;
(void)b245(idx(p_2660, 0), idx(p_2660, 1), N((0.62f * num(S_1620))), b239(c_2648, N(0.14f))); }
(void)b378(E[0], N((num(get(s_2646, W[922], &C[1623])) - (0.1f * (num(get(A_2647, W[24], &C[1624])) - 0.5f)))), N((tru(get(s_2646, W[920], &C[1625])) ? 0.78f : 0.96f)), num(more_2650), base_2651, 0.22f);
if (!tru(get(s_2646, W[920], &C[1626]))) { (void)b243(js_arr(Vs({ idx(sh_2654, 0), b242(js_mcall(E[0], W[889], M_none, 1, Vs({ N(0.98f) }))), idx(sh_2654, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[765], &C[1627]))), more_2650)) * num(S_1620))), (tru(get(s_2646, W[912], &C[1628])) ? idx(RAINBOW_1673, 0) : base_2651), UNDEF); }
V around_2655 = js_fn(w401, Vs({ E[0], on1_2653 }), 2); (void)around_2655;
V seen_2656 = js_fn(w402, Vs({ E[0], more_2650 }), 2); (void)seen_2656;
if (tru(get(s_2646, W[912], &C[1633]))) { { int i_2671 = 4; (void)i_2671; for (; ((i_2671 >= 0)); i_2671--) { (void)b378(E[0], js_add(get(s_2646, W[922], &C[1634]), 0.02f), js_call(mix_1604, 3, Vs({ get(s_2646, W[922], &C[1635]), N(0.9f), N(((float)((5 - i_2671)) / (float)(5))) })), num(js_add(more_2650, (0.004f * (float)((4 - i_2671))))), idx(RAINBOW_1673, i_2671), 0.06f); } } }
if (tru(get(s_2646, W[913], &C[1636]))) { V col_2672 = ({ auto t_3204 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(b_2645, W[769], &C[1637]), S(W[331]) })); tru(t_3204) ? t_3204 : b239(c_2648, N(0.3f)); }); (void)col_2672;
{ int i_2673 = 0; (void)i_2673; for (; ((i_2673 < 5)); i_2673++) { (void)js_call(around_2655, 3, Vs({ N((0.02f + ((float)(i_2673) * 0.2f))), N(0.07f), col_2672 })); } }
{ int k_2674 = 0; (void)k_2674; for (; ((k_2674 < 10)); k_2674++) { float a_2675 = (((float)(k_2674) / (float)(10)) * TAU_1607); (void)a_2675;
V p_2676 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[248], M_map, 1, Vs({ js_fn(w403, Vs({ seen_2656, val(a_2675) }), 2) })), W[253], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_2676;
if (((js_len(p_2676) > (float)(1)))) { (void)b243(p_2676, N((0.07f * num(S_1620))), col_2672, UNDEF); } } } }
if (tru(get(s_2646, W[914], &C[1638]))) { { int i_2678 = 0; (void)i_2678; for (; ((i_2678 < 4)); i_2678++) { { int k_2679 = 0; (void)k_2679; for (; ((k_2679 < 9)); k_2679++) { V p_2680 = js_call(seen_2656, 2, Vs({ N((0.05f + ((float)(i_2678) * 0.25f))), N(((((float)(k_2679) + ((float)((i_2678 % 2)) / (float)(2))) / (float)(9)) * TAU_1607)) })); (void)p_2680;
if (tru(p_2680)) { (void)b245(idx(p_2680, 0), idx(p_2680, 1), N((0.085f * num(S_1620))), z_2649); } } } } } }
if (tru(get(s_2646, W[920], &C[1639]))) { { V l_3205 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3205.t != T_OBJ || l_3205.o->kind != K_ARR) js_bad("for of"); else for (int i_3206 = 0; i_3206 < l_3205.o->n; i_3206++) { V m_2681 = l_3205.o->v[i_3206]; (void)m_2681; { { V l_3208 = js_arr(Vs({ N((float)(0)), N(PI_1606) }), 2); if (l_3208.t != T_OBJ || l_3208.o->kind != K_ARR) js_bad("for of"); else for (int i_3209 = 0; i_3209 < l_3208.o->n; i_3209++) { V z0_2682 = l_3208.o->v[i_3209]; (void)z0_2682; { V a_2683 = js_add(z0_2682, (num(m_2681) * (tru(z0_2682) ? (-0.6f) : 0.6f))); (void)a_2683;
V F_2684 = js_mcall(E[0], W[449], M_none, 3, Vs({ N(0.74f), a_2683, more_2650 })); (void)F_2684;
V G2_2685 = js_mcall(E[0], W[449], M_none, 3, Vs({ N(1.02f), a_2683, N((-0.12f)) })); (void)G2_2685;
if (((num(idx(js_call(sub_1599, 2, Vs({ F_2684, js_mcall(E[0], W[889], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b243(js_arr(Vs({ b242(F_2684), b242(G2_2685) }), 2), N((0.24f * num(S_1620))), base_2651, UNDEF); } } } } } } } }
if (tru(front_2652)) { V neck_2686 = js_fn(w404, Vs({ on1_2653 }), 1); (void)neck_2686;
if (((((!tru(get(s_2646, W[923], &C[1640])) && !tru(get(s_2646, W[917], &C[1641]))) && !tru(get(s_2646, W[921], &C[1642]))) && !tru(get(s_2646, W[924], &C[1643]))) && !tru(get(s_2646, W[920], &C[1644])))) { (void)js_call(neck_2686, 3, Vs({ N(0.13f), N(0.5f), b239(E[2], N(0.06f)) })); }
if (tru(get(s_2646, W[920], &C[1645]))) { (void)js_call(neck_2686, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_2646, W[924], &C[1646]))) { (void)({ auto a_3211 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_2653, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_3212 = N((0.05f * num(S_1620))); auto a_3213 = b239(c_2648, N(0.2f)); auto a_3214 = UNDEF; b243(a_3211, a_3212, a_3213, a_3214); });
{ V l_3215 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_3215.t != T_OBJ || l_3215.o->kind != K_ARR) js_bad("for of"); else for (int i_3216 = 0; i_3216 < l_3215.o->n; i_3216++) { V v_2690 = l_3215.o->v[i_3216]; (void)v_2690; { V p_2691 = js_call(on1_2653, 2, Vs({ v_2690, N((float)(0)) })); (void)p_2691;
(void)b245(idx(p_2691, 0), idx(p_2691, 1), N((0.055f * num(S_1620))), z_2649); } } } }
if (tru(get(s_2646, W[925], &C[1647]))) { (void)js_call(neck_2686, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_3218 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3218.t != T_OBJ || l_3218.o->kind != K_ARR) js_bad("for of"); else for (int i_3219 = 0; i_3219 < l_3218.o->n; i_3219++) { V m_2692 = l_3218.o->v[i_3219]; (void)m_2692; { (void)({ auto a_3221 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(1.04f), N((num(m_2692) * 0.62f)) })), js_call(on1_2653, 2, Vs({ N(0.8f), N((num(m_2692) * 0.34f)) })), js_call(on1_2653, 2, Vs({ N(0.92f), N((num(m_2692) * 0.04f)) })) }), 3); auto a_3222 = b239(c_2648, N(0.1f)); auto a_3223 = N((0.05f * num(S_1620))); b244(a_3221, a_3222, a_3223); }); } } } }
if (tru(get(s_2646, W[917], &C[1648]))) { (void)b244(js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_2653, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_2653, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_2646, W[910], &C[1649])) && (!eq(z_2649, DARK_1609))) ? z_2649 : PALE_1611), N((0.05f * num(S_1620))));
{ V l_3224 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3224.t != T_OBJ || l_3224.o->kind != K_ARR) js_bad("for of"); else for (int i_3225 = 0; i_3225 < l_3224.o->n; i_3225++) { V m_2693 = l_3224.o->v[i_3225]; (void)m_2693; { (void)({ auto a_3227 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(1.03f), N((num(m_2693) * 0.5f)) })), js_call(on1_2653, 2, Vs({ N(0.42f), N((num(m_2693) * 0.02f)) })), js_call(on1_2653, 2, Vs({ N(0.7f), N((num(m_2693) * 0.75f)) })), js_call(on1_2653, 2, Vs({ N(0.95f), N((num(m_2693) * 0.85f)) })) }), 4); auto a_3228 = b239(c_2648, N(0.22f)); auto a_3229 = N((0.05f * num(S_1620))); b244(a_3227, a_3228, a_3229); }); } } }
{ V l_3230 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_3230.t != T_OBJ || l_3230.o->kind != K_ARR) js_bad("for of"); else for (int i_3231 = 0; i_3231 < l_3230.o->n; i_3231++) { V v_2694 = l_3230.o->v[i_3231]; (void)v_2694; { V p_2695 = js_call(on1_2653, 2, Vs({ v_2694, N(0.06f) })); (void)p_2695;
(void)b245(idx(p_2695, 0), idx(p_2695, 1), N((0.06f * num(S_1620))), z_2649); } } }
(void)({ auto a_3233 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_2653, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_3234 = N((0.045f * num(S_1620))); auto a_3235 = b239(c_2648, N(0.3f)); auto a_3236 = UNDEF; b243(a_3233, a_3234, a_3235, a_3236); }); }
if (tru(get(s_2646, W[923], &C[1650]))) { (void)js_call(neck_2686, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_3237 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_2653, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_2653, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_3238 = N((0.17f * num(S_1620))); auto a_3239 = b239(c_2648, N(0.16f)); auto a_3240 = UNDEF; b243(a_3237, a_3238, a_3239, a_3240); });
(void)({ auto a_3241 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_2653, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_3242 = N((0.17f * num(S_1620))); auto a_3243 = b239(c_2648, N(0.16f)); auto a_3244 = UNDEF; b243(a_3241, a_3242, a_3243, a_3244); }); }
if (tru(get(s_2646, W[921], &C[1651]))) { (void)js_call(neck_2686, 3, Vs({ N(0.12f), N(0.5f), b239(E[2], N(0.06f)) }));
{ V l_3245 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3245.t != T_OBJ || l_3245.o->kind != K_ARR) js_bad("for of"); else for (int i_3246 = 0; i_3246 < l_3245.o->n; i_3246++) { V m_2696 = l_3245.o->v[i_3246]; (void)m_2696; { (void)b243(js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(0.9f), N((num(m_2696) * 0.3f)) })), js_call(on1_2653, 2, Vs({ N(0.66f), N((num(m_2696) * 0.3f)) })) }), 2), N((0.06f * num(S_1620))), z_2649, UNDEF); } } }
(void)({ auto a_3248 = js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_2653, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_2653, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_2653, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_3249 = b239(c_2648, N(0.12f)); auto a_3250 = N((0.08f * num(S_1620))); b244(a_3248, a_3249, a_3250); }); }
if (tru(get(s_2646, W[926], &C[1652]))) { V p_2697 = js_call(on1_2653, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_2697;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(p_2697, 0), idx(p_2697, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[888], &C[1653]), W[559], &C[1654]), W[785], &C[1655]), 0)), num(idx(get(get(get(E[0], W[888], &C[1656]), W[559], &C[1657]), W[785], &C[1658]), 1)))) }));
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ js_call(cl_1605, 3, Vs({ idx(get(get(get(E[0], W[888], &C[1659]), W[559], &C[1660]), W[94], &C[1661]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_2646, W[926], &C[1662]), S(W[927])))) { (void)b300((0.3f * num(S_1620))); } else { (void)b299((0.36f * num(S_1620)), 0.45f); }
set(g_1619, W[215], z_2649, &C[1663]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr); }
if (tru(get(s_2646, W[918], &C[1664]))) { V p_2698 = js_call(on1_2653, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_2698;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
set(g_1619, W[214], val((0.1f * num(S_1620))), &C[1665]);
set(g_1619, W[216], z_2649, &C[1666]);
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[834], M_ellipse, 7, Vs({ idx(p_2698, 0), idx(p_2698, 1), N(((0.27f * num(S_1620)) * mx(0.1f, num(idx(get(get(get(E[0], W[888], &C[1667]), W[559], &C[1668]), W[94], &C[1669]), 0))))), N((0.27f * num(S_1620))), N((float)(0)), N((float)(0)), N(TAU_1607) }));
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr); } }
if (tru(get(s_2646, W[915], &C[1670]))) { { int i_2699 = 0; (void)i_2699; for (; ((i_2699 < 5)); i_2699++) { float v_2700 = (0.02f + ((float)(i_2699) * 0.19f)); (void)v_2700;
V p_2701 = js_arr(nullptr, 0); (void)p_2701;
{ int k_2702 = (-5); (void)k_2702; for (; ((k_2702 <= 5)); k_2702++) { float a_2703 = ((((float)(k_2702) / (float)(5)) * PI_1606) / (float)(2)); (void)a_2703;
V F_2704 = get(get(E[0], W[888], &C[1671]), W[559], &C[1672]); (void)F_2704;
float y_2705 = atan2f(num(idx(get(F_2704, W[787], &C[1673]), 0)), num(idx(get(F_2704, W[787], &C[1674]), 2))); (void)y_2705;
(void)js_mcall(p_2701, W[221], M_push, 1, Vs({ js_call(on1_2653, 2, Vs({ N(v_2700), N((a_2703 - y_2705)) })) })); } }
(void)b243(p_2701, N((0.13f * num(S_1620))), z_2649, UNDEF); } } }
if (tru(get(s_2646, W[916], &C[1675]))) { (void)b378(E[0], N((num(get(s_2646, W[922], &C[1676])) - 0.02f)), js_add(get(s_2646, W[922], &C[1677]), 0.06f), num(more_2650), b239(c_2648, N(0.22f)), 0.2f); }
if (tru(get(s_2646, W[923], &C[1678]))) { (void)b378(E[0], N(0.13f), N(0.2f), num(js_add(more_2650, 0.02f)), DARK_1609, 0.1f);
if (tru(front_2652)) { { V l_3251 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3251.t != T_OBJ || l_3251.o->kind != K_ARR) js_bad("for of"); else for (int i_3252 = 0; i_3252 < l_3251.o->n; i_3252++) { V m_2706 = l_3251.o->v[i_3252]; (void)m_2706; { (void)b243(js_arr(Vs({ js_call(on1_2653, 3, Vs({ N(0.16f), N((num(m_2706) * 0.06f)), N(0.04f) })), js_call(on1_2653, 3, Vs({ N((-0.12f)), N((num(m_2706) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_1620))), DARK_1609, UNDEF); } } } } }
if (tru(get(s_2646, W[261], &C[1679]))) { (void)b378(E[0], N(0.3f), N(0.35f), num(more_2650), b239(c_2648, N(0.22f)), 0.1f); }
if (tru(get(s_2646, W[909], &C[1680]))) { (void)b378(E[0], N((-0.06f)), N(0.3f), num(js_add(more_2650, 0.03f)), c_2648, 0.2f);
{ V l_3254 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3254.t != T_OBJ || l_3254.o->kind != K_ARR) js_bad("for of"); else for (int i_3255 = 0; i_3255 < l_3254.o->n; i_3255++) { V m_2707 = l_3254.o->v[i_3255]; (void)m_2707; { { V l_3257 = js_arr(Vs({ N((float)(0)), N(PI_1606) }), 2); if (l_3257.t != T_OBJ || l_3257.o->kind != K_ARR) js_bad("for of"); else for (int i_3258 = 0; i_3258 < l_3257.o->n; i_3258++) { V z0_2708 = l_3257.o->v[i_3258]; (void)z0_2708; { V a_2709 = js_add(z0_2708, (num((tru(z0_2708) ? N((-num(m_2707))) : m_2707)) * 0.55f)); (void)a_2709;
V p_2710 = js_mcall(E[0], W[449], M_none, 3, Vs({ N(0.72f), a_2709, js_add(more_2650, 0.02f) })); (void)p_2710;
if (((num(idx(js_call(sub_1599, 2, Vs({ p_2710, js_mcall(E[0], W[889], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b243(js_arr(Vs({ b242(p_2710), b242(js_mcall(E[0], W[449], M_none, 3, Vs({ N(1.02f), a_2709, N(0.04f) }))) }), 2), N((0.16f * num(S_1620))), c_2648, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[888], &C[1681]), W[559], &C[1682]), W[787], &C[1683]), 2)) > 0.06f))) { (void)b244(js_arr(Vs({ js_call(on1_2653, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_2653, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_2653, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_2653, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_2648, N((0.08f * num(S_1620))));
{ V l_3260 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3260.t != T_OBJ || l_3260.o->kind != K_ARR) js_bad("for of"); else for (int i_3261 = 0; i_3261 < l_3260.o->n; i_3261++) { V m_2711 = l_3260.o->v[i_3261]; (void)m_2711; { V p_2712 = js_call(on1_2653, 2, Vs({ N(0.72f), N((num(m_2711) * 0.55f)) })); (void)p_2712;
(void)b245(idx(p_2712, 0), idx(p_2712, 1), N((0.065f * num(S_1620))), z_2649); } } } } }
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:316 */
static V b397(V B_2637, V L_2638, V T_2639) {
V D_2640 = get(B_2637, W[770], &C[1585]); (void)D_2640;
V skin_2641 = idx(get(get(P_1595, W[628], &C[1586]), W[449], &C[1587]), get(get(get(B_2637, W[769], &C[1588]), W[310], &C[1589]), W[309], &C[1590])); (void)skin_2641;
V q_2642 = get(B_2637, W[766], &C[1591]); (void)q_2642;
if ((((eq(get(B_2637, W[919], &C[1592]), S(W[331]))) || (eq(get(B_2637, W[919], &C[1593]), S(W[335])))) || (tru(get(B_2637, W[779], &C[1594])) && (tru(get(get(B_2637, W[779], &C[1595]), W[331], &C[1596])) || tru(get(get(B_2637, W[779], &C[1597]), W[335], &C[1598])))))) { (void)b378(T_2639, N((float)(0)), N(0.95f), (-0.03f), S(W[858]), 0.16f); }
(void)js_call(L_2638, 2, Vs({ S(W[335]), js_fn(w398, Vs({ T_2639 }), 1) }));
(void)({ auto a_3199 = js_arr(Vs({ b242(js_mcall(T_2639, W[889], M_none, 1, Vs({ N(0.98f) }))), b242(idx(q_2642, get(I_1597, W[806], &C[1606]))) }), 2); auto a_3200 = N(((0.5f * num(get(D_2640, W[765], &C[1607]))) * num(S_1620))); auto a_3201 = b239(skin_2641, N(0.12f)); auto a_3202 = UNDEF; b243(a_3199, a_3200, a_3201, a_3202); });
(void)js_call(L_2638, 2, Vs({ S(W[331]), js_fn(w399, Vs({ T_2639, q_2642, skin_2641, D_2640 }), 4) }));
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b406(V s_2721, V p_2722) {
return js_add(s_2721, idx(p_2722, 1));
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b407(V s_2723, V p_2724) {
return js_add(s_2723, idx(p_2724, 1));
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:345 */
static V b405(V B_2713) {
V h_2714 = get(B_2713, W[774], &C[1684]); (void)h_2714;
if (((!tru(h_2714) || !tru(get(h_2714, W[656], &C[1685]))) || !tru(get(h_2714, W[269], &C[1686])))) { return UNDEF; }
V c_2715 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2713, W[769], &C[1687]), get(h_2714, W[171], &C[1688]) })); (void)c_2715;
V top_2716 = js_mcall(get(h_2714, W[269], &C[1689]), W[248], M_map, 1, Vs({ at_1623 })); (void)top_2716;
V bot_2717 = js_mcall(get(h_2714, W[656], &C[1690]), W[248], M_map, 1, Vs({ at_1623 })); (void)bot_2717;
(void)b244(b375(js_mcall(top_2716, W[249], M_concat, 1, Vs({ bot_2717 }))), c_2715, N((0.14f * num(S_1620))));
float inside_2718 = ((num(js_mcall(get(h_2714, W[656], &C[1691]), W[886], M_reduce, 2, Vs({ js_fn(w406, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_2714, W[269], &C[1692]), W[886], M_reduce, 2, Vs({ js_fn(w407, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_2718;
V low_2719 = b375(bot_2717); (void)low_2719;
(void)b244(low_2719, b239(c_2715, N((((inside_2718 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_1620))));
V kind_2720 = ((eq(get(h_2714, W[171], &C[1693]), S(W[335]))) ? js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2713, W[769], &C[1694]), S(W[335]) })) : S(W[393])); (void)kind_2720;
if (((eq(kind_2720, S(W[599]))) || (eq(kind_2720, S(W[600]))))) { V col_2725 = ({ auto t_3263 = js_mcall(P_1595, W[31], M_trim, 2, Vs({ get(B_2713, W[769], &C[1695]), S(W[335]) })); tru(t_3263) ? t_3263 : b239(c_2715, N(0.24f)); }); (void)col_2725;
{ int i_2726 = 0; (void)i_2726; for (; ((i_2726 < 8)); i_2726++) { if ((((num(idx(idx(get(h_2714, W[656], &C[1696]), i_2726), 2)) - num(idx(idx(get(B_2713, W[766], &C[1697]), get(I_1597, W[804], &C[1698])), 2))) > (-0.1f)))) { (void)b243(js_arr(Vs({ idx(top_2716, i_2726), idx(bot_2717, i_2726) }), 2), N((((eq(kind_2720, S(W[599]))) ? 0.08f : 0.05f) * num(S_1620))), col_2725, UNDEF); } } } }
return UNDEF;
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:347 */
static bool b410(V s_2733) {
return (eq(get(s_2733, W[105], &C[1700]), S(W[852])));
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:347 */
static V b409(V B_2729) {
V l_2730 = js_mcall(get(B_2729, W[773], &C[1699]), W[253], M_filter, 1, Vs({ js_fn(w410, nullptr, 0) })); (void)l_2730;
if (!tru(js_len(l_2730))) { return UNDEF; }
V c_2731 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2729, W[769], &C[1701]), S(W[186]) })); (void)c_2731;
V n_2732 = get(idx(l_2730, 0), W[295], &C[1702]); (void)n_2732;
{ int i_2734 = 0; (void)i_2734; for (; (((float)(i_2734) < (js_len(l_2730) - (float)(1)))); i_2734++) { V a_2735 = js_mcall(get(idx(l_2730, i_2734), W[656], &C[1703]), W[248], M_map, 1, Vs({ at_1623 })); (void)a_2735;
V b_2736 = js_mcall(get(idx(l_2730, (i_2734 + 1)), W[656], &C[1704]), W[248], M_map, 1, Vs({ at_1623 })); (void)b_2736;
{ int k_2737 = 0; (void)k_2737; for (; (((float)(k_2737) < num(n_2732))); k_2737++) { (void)b244(js_arr(Vs({ idx(a_2735, k_2737), idx(b_2736, k_2737), idx(b_2736, (k_2737 + 1)), idx(a_2735, (k_2737 + 1)) }), 4), (tru((i_2734 % 2)) ? b239(c_2731, N(0.07f)) : c_2731), N((0.06f * num(S_1620)))); } } } }
return UNDEF;
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:346 */
static V b408(V b_2727, V i_2728) {
return idx(get(b_2727, W[766], &C[1708]), i_2728);
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:351 */
static V b413(V *E, V v_2752) {
return js_mcall(E[0], W[449], M_none, 3, Vs({ v_2752, N((float)(0)), E[1] }));
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:351 */
static V b414(V *E, V v_2753, V fn_2754) {
if (((num(idx(get(E[0], W[787], &C[1720]), 2)) < 0.05f))) { return UNDEF; }
V o_2755 = b242(js_call(E[1], 1, Vs({ v_2753 }))); (void)o_2755;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(o_2755, 0), idx(o_2755, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[785], &C[1721]), 0)), num(idx(get(E[0], W[785], &C[1722]), 1)))) }));
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N(((num(S_1620) * num(E[2])) * num(js_call(cl_1605, 3, Vs({ idx(get(E[0], W[94], &C[1723]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_1620) * num(E[2]))) }));
(void)js_call(fn_2754, 0, nullptr);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:352 */
static V b415(V *E) {
{ V l_3267 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3267.t != T_OBJ || l_3267.o->kind != K_ARR) js_bad("for of"); else for (int i_3268 = 0; i_3268 < l_3267.o->n; i_3268++) { V m_2756 = l_3267.o->v[i_3268]; (void)m_2756; { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((num(m_2756) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N((num(m_2756) * 0.3f)), N((-0.28f)), N((num(m_2756) * 0.56f)), N((-0.36f)), N((num(m_2756) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((num(m_2756) * 0.5f)), N(0.02f), N((num(m_2756) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N((num(m_2756) * 0.56f)), N(0.38f), N((num(m_2756) * 0.3f)), N(0.28f), N((num(m_2756) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], E[0], &C[1724]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); } } }
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[238], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_1619, W[215], b239(E[0], N(0.3f)), &C[1725]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E)); }
/* a function, avatar-draw.js:353 */
static V b416(V *E) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], E[0], &C[1726]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], b239(E[0], N(0.25f)), &C[1727]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E)); }
/* loop, avatar-draw.js:354 */
static V b417(V *E, V v0_2757, V v1_2758, float n_2759, float w_2760, V col_2761) {
V o_2762 = js_arr(nullptr, 0); (void)o_2762;
{ int i_2763 = 0; (void)i_2763; for (; (((float)(i_2763) <= n_2759)); i_2763++) { V a_2764 = js_call(mix_1604, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2763) / n_2759)) })); (void)a_2764;
V v_2765 = js_call(mix_1604, 3, Vs({ v0_2757, v1_2758, N(cosf(((num(a_2764) * PI_1606) / (float)(3)))) })); (void)v_2765;
V q_2766 = js_mcall(E[0], W[449], M_none, 3, Vs({ v_2765, N((num(a_2764) * 0.8f)), E[1] })); (void)q_2766;
if (((num(idx(js_call(sub_1599, 2, Vs({ q_2766, js_mcall(E[0], W[889], M_none, 1, Vs({ v_2765 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_2762, W[221], M_push, 1, Vs({ b242(q_2766) })); } } }
(void)b243(o_2762, N((w_2760 * num(S_1620))), col_2761, UNDEF);
return UNDEF;
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:355 */
static V b418(V *E) {
(void)b245(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[578]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[578]))) ? S(W[878]) : E[1]));
if ((eq(E[0], S(W[578])))) { (void)b299(0.14f, 0.45f);
set(g_1619, W[215], S(W[928]), &C[1728]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr); }
return UNDEF;
}
static V w418(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b418(E)); }
/* a function, avatar-draw.js:357 */
static V b419(V *E, V q_2774, float i_2775) {
if (((eq(get(q_2774, W[171], &C[1730]), S(W[186]))) && ((num(idx(get(get(get(E[0], W[888], &C[1731]), W[559], &C[1732]), W[787], &C[1733]), 2)) > (-0.2f))))) { (void)b282(q_2774, b239(E[1], N((tru(fmodf(i_2775, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w419(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b419(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:358 */
static V b420(V *E) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], E[0], &C[1736]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
{ V l_3270 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_3270.t != T_OBJ || l_3270.o->kind != K_ARR) js_bad("for of"); else for (int i_3271 = 0; i_3271 < l_3270.o->n; i_3271++) { V t_3272 = l_3270.o->v[i_3271]; V x_2776 = idx(t_3272, 0); (void)x_2776; V y_2777 = idx(t_3272, 1); (void)y_2777; { (void)b245(x_2776, y_2777, N(0.05f), b240(E[0])); } } }
return UNDEF;
}
static V w420(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b420(E)); }
/* a function, avatar-draw.js:349 */
static V b412(V *E, V b_2741) {
if ((eq(js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2741, W[769], &C[1705]), S(W[186]) })), S(W[580])))) { if (tru(get(E[0], W[683], &C[1706]))) { V c_2750 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2741, W[769], &C[1707]), S(W[186]) })); (void)c_2750;
V l_2751 = js_mcall(js_arr(Vs({ b408(b_2741, get(I_1597, W[807], &C[1709])), js_mcall(E[0], W[889], M_none, 1, Vs({ N(0.94f) })), b408(b_2741, get(I_1597, W[808], &C[1710])) }), 3), W[248], M_map, 1, Vs({ at_1623 })); (void)l_2751;
(void)b243(b248(({ V t_3264 = js_arr(nullptr, 0); js_push_all(t_3264, idx(l_2751, 0)); js_push(t_3264, N((float)(0))); t_3264; }), js_arr(Vs({ idx(idx(l_2751, 1), 0), js_add(idx(idx(l_2751, 1), 1), (0.12f * num(S_1620))), N((float)(0)) }), 3), ({ V t_3265 = js_arr(nullptr, 0); js_push_all(t_3265, idx(l_2751, 2)); js_push(t_3265, N((float)(0))); t_3265; }), (float)(8), 0.4f), N((0.16f * num(S_1620))), c_2750, UNDEF);
(void)b245(idx(idx(l_2751, 1), 0), js_add(idx(idx(l_2751, 1), 1), (0.06f * num(S_1620))), N((0.12f * num(S_1620))), S(W[878])); }
return UNDEF; }
V kind_2742 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2741, W[769], &C[1711]), S(W[186]) })); (void)kind_2742;
V c_2743 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(b_2741, W[769], &C[1712]), S(W[186]) })); (void)c_2743;
V s_2744 = b278(num(get(get(get(b_2741, W[769], &C[1713]), W[186], &C[1714]), W[24], &C[1715]))); (void)s_2744;
V F_2745 = get(get(E[0], W[888], &C[1716]), W[559], &C[1717]); (void)F_2745;
if ((eq(kind_2742, S(W[325])))) { return UNDEF; }
V fat_2746 = js_add(({ auto t_3266 = get(idx(SHIRT_1674, js_mcall(P_1595, W[23], M_none, 2, Vs({ get(b_2741, W[769], &C[1718]), S(W[331]) }))), W[860], &C[1719]); tru(t_3266) ? t_3266 : N((float)(0)); }), 0.06f); (void)fat_2746;
V p_2747 = js_fn(w413, Vs({ E[0], fat_2746 }), 2); (void)p_2747;
V flat_2748 = js_fn(w414, Vs({ F_2745, p_2747, s_2744 }), 3); (void)flat_2748;
if ((eq(kind_2742, S(W[334])))) { (void)js_call(flat_2748, 2, Vs({ N(0.93f), js_fn(w415, Vs({ c_2743 }), 1) })); }
if ((eq(kind_2742, S(W[575])))) { (void)js_call(flat_2748, 2, Vs({ N(0.93f), js_fn(w416, Vs({ c_2743 }), 1) })); }
V loop_2749 = js_fn(w417, Vs({ E[0], fat_2746 }), 2); (void)loop_2749;
if (((eq(kind_2742, S(W[577]))) || (eq(kind_2742, S(W[578]))))) { (void)js_call(loop_2749, 5, Vs({ N(1.04f), N(((eq(kind_2742, S(W[578]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_2742, S(W[578]))) ? 0.1f : 0.06f)), ((eq(kind_2742, S(W[578]))) ? c_2743 : S(W[878])) }));
(void)js_call(flat_2748, 2, Vs({ N(((eq(kind_2742, S(W[578]))) ? 0.48f : 0.74f)), js_fn(w418, Vs({ kind_2742, c_2743 }), 2) })); }
if (((eq(kind_2742, S(W[552]))) || (eq(kind_2742, S(W[581]))))) { { int i_2767 = 0; (void)i_2767; for (; ((i_2767 < 13)); i_2767++) { V a_2768 = js_call(mix_1604, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_2767) / (float)(12))) })); (void)a_2768;
V q_2769 = js_mcall(E[0], W[449], M_none, 3, Vs({ js_call(mix_1604, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_2768) / 1.7f) * PI_1606) / (float)(2))), 0.8f)) })), N((num(a_2768) * 0.75f)), fat_2746 })); (void)q_2769;
V o_2770 = b242(q_2769); (void)o_2770;
if (((num(idx(js_call(sub_1599, 2, Vs({ q_2769, js_mcall(E[0], W[889], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_2742, S(W[581])))) { (void)b245(idx(o_2770, 0), idx(o_2770, 1), N(((0.085f * num(s_2744)) * num(S_1620))), c_2743); } else { float k_2771 = ((0.13f * num(s_2744)) * num(S_1620)); (void)k_2771;
{ int j_2772 = 0; (void)j_2772; for (; ((j_2772 < 5)); j_2772++) { (void)b245(js_add(idx(o_2770, 0), ((cosf(((float)(j_2772) * 1.257f)) * k_2771) * 0.75f)), js_add(idx(o_2770, 1), ((sinf(((float)(j_2772) * 1.257f)) * k_2771) * 0.75f)), N((k_2771 * 0.6f)), (tru((i_2767 % 2)) ? c_2743 : b236(c_2743, PALE_1611, N(0.5f)))); } }
(void)b245(idx(o_2770, 0), idx(o_2770, 1), N((k_2771 * 0.5f)), S(W[444])); } } } }
if ((eq(kind_2742, S(W[576])))) { (void)js_mcall(get(b_2741, W[773], &C[1729]), W[206], M_forEach, 1, Vs({ js_fn(w419, Vs({ E[0], c_2743 }), 2) }));
V y_2773 = b242(js_mcall(E[0], W[889], M_none, 1, Vs({ N(1.f) }))); (void)y_2773;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(y_2773, 0), idx(y_2773, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_2745, W[785], &C[1734]), 0)), num(idx(get(F_2745, W[785], &C[1735]), 1)))) }));
(void)b246(N((float)(0)), N(((-0.06f) * num(S_1620))), N(((0.6f * powr(num(s_2744), 0.5f)) * num(S_1620))), N(((0.27f * powr(num(s_2744), 0.5f)) * num(S_1620))), N((float)(0)), c_2743);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr); }
if ((eq(kind_2742, S(W[579])))) { (void)js_call(flat_2748, 2, Vs({ N(0.94f), js_fn(w420, Vs({ c_2743 }), 1) })); }
return UNDEF;
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:348 */
static V b411(V B_2738, V L_2739, V T_2740) {
(void)js_call(L_2739, 2, Vs({ S(W[186]), js_fn(w412, Vs({ T_2740 }), 1) }));
return UNDEF;
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:363 */
static V b422(V *E, float k_2792) {
return b242(js_call(add_1598, 3, Vs({ E[0], E[1], N((k_2792 * num(E[2]))) })));
}
static V w422(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b422(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:363 */
static V b423(V *E, V k_2793, V fn_2794) {
V o_2795 = js_call(E[0], 1, Vs({ k_2793 })); (void)o_2795;
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(o_2795, 0), idx(o_2795, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_1619, W[285], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_2794, 0, nullptr);
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w423(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b423(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static bool b424(V v_2800) {
return (eq(get(v_2800, W[171], &C[1748]), S(W[342])));
}
static V w424(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b424((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:365 */
static V b425(V *E) {
(void)b299(0.34f, 0.45f);
set(g_1619, W[215], E[0], &C[1752]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w425(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b425(E)); }
/* a function, avatar-draw.js:366 */
static V b426(V *E) {
{ int i_2803 = 0; (void)i_2803; for (; ((i_2803 < 6)); i_2803++) { (void)b245(N((cosf(((float)(i_2803) * 1.047f)) * 0.22f)), N((sinf(((float)(i_2803) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b245(N((float)(0)), N((float)(0)), N(0.15f), S(W[444]));
return UNDEF;
}
static V w426(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b426(E)); }
/* a function, avatar-draw.js:366 */
static V b427(V *E) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], S(W[929]), &C[1753]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)b245(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b245(N((float)(0)), N((-0.72f)), N(0.2f), b236(E[0], PALE_1611, N(0.55f)));
return UNDEF;
}
static V w427(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b427(E)); }
/* a function, avatar-draw.js:367 */
static V b428(V *E) {
float w_2804 = (sinf((num(({ auto t_3273 = get(E[0], W[203], &C[1754]); tru(t_3273) ? t_3273 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_2804;
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_2804)), N(0.7f), N((0.16f - w_2804)), N(1.1f), N(w_2804) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_2804)) }));
(void)js_mcall(g_1619, W[280], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_2804)), N(0.4f), N((0.52f + w_2804)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], E[1], &C[1755]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w428(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b428(E)); }
/* a function, avatar-draw.js:368 */
static V b429(V *E) {
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[209], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_1606), N(TAU_1607) }));
{ int i_2805 = 0; (void)i_2805; for (; ((i_2805 < 4)); i_2805++) { (void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_2805) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_2805) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], E[0], &C[1756]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
{ V l_3274 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_3274.t != T_OBJ || l_3274.o->kind != K_ARR) js_bad("for of"); else for (int i_3275 = 0; i_3275 < l_3274.o->n; i_3275++) { V x_2806 = l_3274.o->v[i_3275]; (void)x_2806; { (void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_1619, W[232], M_quadraticCurveTo, 4, Vs({ N((num(x_2806) * 1.9f)), N((-0.3f)), N((num(x_2806) * (float)(2))), N(0.52f) }));
set(g_1619, W[214], val(0.04f), &C[1757]);
set(g_1619, W[216], b239(E[0], N(0.25f)), &C[1758]);
(void)js_mcall(g_1619, W[218], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w429(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b429(E)); }
/* hold, avatar-draw.js:362 */
static V b421(V B_2778) {
V kind_2779 = js_mcall(P_1595, W[23], M_none, 2, Vs({ get(B_2778, W[769], &C[1737]), S(W[342]) })); (void)kind_2779;
if ((eq(kind_2779, S(W[325])))) { return UNDEF; }
V c_2780 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2778, W[769], &C[1738]), S(W[342]) })); (void)c_2780;
float s_2781 = (1.25f * num(b278(num(get(get(get(B_2778, W[769], &C[1739]), W[342], &C[1740]), W[24], &C[1741]))))); (void)s_2781;
V q_2782 = get(B_2778, W[766], &C[1742]); (void)q_2782;
V F_2783 = get(js_mcall(B_2778, W[803], M_none, 0, nullptr), W[559], &C[1743]); (void)F_2783;
V h_2784 = idx(q_2782, get(I_1597, W[812], &C[1744])); (void)h_2784;
V e_2785 = js_call(unit_1601, 1, Vs({ js_call(sub_1599, 2, Vs({ h_2784, idx(q_2782, get(I_1597, W[810], &C[1745])) })) })); (void)e_2785;
V up_2786 = js_call(unit_1601, 1, Vs({ js_call(add_1598, 3, Vs({ js_call(add_1598, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2783, W[785], &C[1746]), N(0.9f) })), e_2785, N(0.35f) })) })); (void)up_2786;
V P1_2787 = js_fn(w422, Vs({ h_2784, up_2786, val(s_2781) }), 3); (void)P1_2787;
V a_2788 = js_call(P1_2787, 1, Vs({ N((float)(0)) })); (void)a_2788;
float z_2789 = atan2f((num(idx(js_call(P1_2787, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_2788, 0))), (num(idx(a_2788, 1)) - num(idx(js_call(P1_2787, 1, Vs({ N((float)(1)) })), 1)))); (void)z_2789;
float K_2790 = (num(S_1620) * s_2781); (void)K_2790;
V turned_2791 = js_fn(w423, Vs({ P1_2787, val(z_2789), val(K_2790) }), 3); (void)turned_2791;
if ((eq(kind_2779, S(W[615])))) { V t_2796 = js_mcall(get(B_2778, W[773], &C[1747]), W[311], M_find, 1, Vs({ js_fn(w424, nullptr, 0) })); (void)t_2796;
if ((!tru(t_2796) || !tru(get(t_2796, W[656], &C[1749])))) { return UNDEF; }
V p_2797 = js_mcall(get(t_2796, W[656], &C[1750]), W[248], M_map, 1, Vs({ at_1623 })); (void)p_2797;
V o_2798 = idx(p_2797, (js_len(p_2797) - (float)(1))); (void)o_2798;
V d_2799 = idx(p_2797, (js_len(p_2797) - (float)(2))); (void)d_2799;
(void)b243(p_2797, N((0.045f * num(S_1620))), DARK_1609, UNDEF);
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ idx(o_2798, 0), idx(o_2798, 1) }));
(void)js_mcall(g_1619, W[284], M_rotate, 1, Vs({ N(atan2f((num(idx(o_2798, 0)) - num(idx(d_2799, 0))), (num(idx(d_2799, 1)) - num(idx(o_2798, 1))))) }));
(void)b246(N((float)(0)), N(((-0.75f) * K_2790)), N((0.68f * K_2790)), N((0.82f * K_2790)), N((float)(0)), c_2780);
(void)js_mcall(g_1619, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_1619, W[208], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_2790)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N(((-0.12f) * K_2790)), N((0.12f * K_2790)) }));
(void)js_mcall(g_1619, W[223], M_lineTo, 2, Vs({ N((0.12f * K_2790)), N((0.12f * K_2790)) }));
(void)js_mcall(g_1619, W[217], M_closePath, 0, nullptr);
set(g_1619, W[215], c_2780, &C[1751]);
(void)js_mcall(g_1619, W[167], M_fill, 0, nullptr);
(void)b246(N(((-0.26f) * K_2790)), N(((-1.02f) * K_2790)), N((0.11f * K_2790)), N((0.2f * K_2790)), N(0.5f), b236(c_2780, PALE_1611, N(0.6f)));
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_2779, S(W[616])))) { (void)b243(js_arr(Vs({ js_call(P1_2787, 1, Vs({ N((-0.15f)) })), js_call(P1_2787, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_2790)), DARK_1609, UNDEF);
V o_2801 = js_call(P1_2787, 1, Vs({ N(0.8f) })); (void)o_2801;
(void)b245(idx(o_2801, 0), idx(o_2801, 1), N((0.23f * K_2790)), c_2780); }
if ((eq(kind_2779, S(W[619])))) { (void)b243(js_arr(Vs({ js_call(P1_2787, 1, Vs({ N((-0.2f)) })), js_call(P1_2787, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_2790)), DARK_1609, UNDEF);
(void)js_call(turned_2791, 2, Vs({ N(1.15f), js_fn(w425, Vs({ c_2780 }), 1) })); }
if ((eq(kind_2779, S(W[618])))) { V o_2802 = js_call(P1_2787, 1, Vs({ N(0.5f) })); (void)o_2802;
(void)b245(idx(o_2802, 0), idx(o_2802, 1), N((0.38f * K_2790)), c_2780);
(void)b245(N((num(idx(o_2802, 0)) - (0.12f * K_2790))), N((num(idx(o_2802, 1)) - (0.13f * K_2790))), N((0.09f * K_2790)), b236(c_2780, PALE_1611, N(0.6f))); }
if ((eq(kind_2779, S(W[617])))) { (void)b243(js_arr(Vs({ js_call(P1_2787, 1, Vs({ N((-0.35f)) })), js_call(P1_2787, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_2790)), S(W[442]), UNDEF);
(void)js_call(turned_2791, 2, Vs({ N(0.9f), js_fn(w426, Vs({ c_2780 }), 1) })); }
if ((eq(kind_2779, S(W[622])))) { (void)js_call(turned_2791, 2, Vs({ N(0.42f), js_fn(w427, Vs({ c_2780 }), 1) })); }
if ((eq(kind_2779, S(W[620])))) { (void)b243(js_arr(Vs({ js_call(P1_2787, 1, Vs({ N((-0.3f)) })), js_call(P1_2787, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_2790)), DARK_1609, UNDEF);
(void)js_call(turned_2791, 2, Vs({ N(1.68f), js_fn(w428, Vs({ B_2778, c_2780 }), 2) })); }
if ((eq(kind_2779, S(W[621])))) { (void)b243(js_arr(Vs({ js_call(P1_2787, 1, Vs({ N((-0.25f)) })), js_call(P1_2787, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_2790)), DARK_1609, UNDEF);
(void)js_call(turned_2791, 2, Vs({ N(1.75f), js_fn(w429, Vs({ c_2780 }), 1) })); }
return UNDEF;
}
static V w421(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b421((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:375 */
static V b431(V *E, V part_2830, V fn_2831) {
if ((tru(get(E[0], W[779], &C[1775])) && tru(idx(get(E[0], W[779], &C[1776]), part_2830)))) { return UNDEF; }
if ((!tru(E[1]) || (!eq(get(E[2], W[171], &C[1777]), part_2830)))) { return js_call(fn_2831, 1, Vs({ E[0] })); }
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ N((float)(0)), get(E[2], W[932], &C[1778]) }));
(void)js_call(fn_2831, 1, Vs({ E[0] }));
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
(void)js_mcall(g_1619, W[283], M_translate, 2, Vs({ N((float)(0)), N((num(get(E[2], W[932], &C[1779])) - (sgn(num(({ auto t_3279 = get(E[2], W[932], &C[1780]); tru(t_3279) ? t_3279 : N((float)(1)); }))) * num(get(E[2], W[237], &C[1781]))))) }));
(void)js_call(fn_2831, 1, Vs({ get(E[2], W[931], &C[1782]) }));
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w431(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b431(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:376 */
static bool b432(V *E, V m_2832) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1597, W[811], &C[1789]), m_2832)), 2), idx(idx(E[0], js_add(get(I_1597, W[809], &C[1790]), m_2832)), 2))) / (float)(2)) > (num(js_call(mix_1604, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w432(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b432(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:376 */
static bool b433(V *E, V m_2833) {
return ((num(idx(idx(E[0], js_add(get(I_1597, W[811], &C[1791]), m_2833)), 2)) > num(js_add(idx(idx(E[0], get(I_1597, W[806], &C[1792])), 2), (0.35f * num(get(get(E[1], W[770], &C[1793]), W[463], &C[1794])))))));
}
static V w433(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b433(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:376 */
static bool b434(V *E, V m_2834) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1597, W[815], &C[1795]), m_2834)), 2), idx(idx(E[0], js_add(get(I_1597, W[817], &C[1796]), m_2834)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w434(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b434(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b297(V *E, V s_2063, float i_2064) {
if (((eq(get(s_2063, W[171], &C[1808]), S(W[161]))) && (eq(B((!!tru(get(s_2063, W[683], &C[1809])))), E[0])))) { (void)b282(s_2063, (((eq(get(s_2063, W[105], &C[1810]), S(W[850]))) && tru(fmodf(i_2064, (float)(2)))) ? b239(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b296(V B_2060, V front_2061) {
V c_2062 = js_mcall(P_1595, W[30], M_none, 2, Vs({ get(B_2060, W[769], &C[1806]), S(W[161]) })); (void)c_2062;
(void)js_mcall(get(B_2060, W[773], &C[1807]), W[206], M_forEach, 1, Vs({ js_fn(w297, Vs({ front_2061, c_2062 }), 2) }));
return UNDEF;
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b436(V b_2837) {
(void)b296(b_2837, B(false));
return UNDEF;
}
static V w436(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b436((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:378 */
static V b435(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w436, nullptr, 0) }));
return UNDEF;
}
static V w435(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b435(E)); }
/* a function, avatar-draw.js:378 */
static V b439(V *E, V s_2839) {
if ((eq(get(s_2839, W[171], &C[1812]), S(W[327])))) { (void)b282(s_2839, js_mcall(P_1595, W[30], M_none, 2, Vs({ get(E[0], W[769], &C[1813]), S(W[327]) }))); }
return UNDEF;
}
static V w439(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b439(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b438(V b_2838) {
return js_mcall(get(b_2838, W[773], &C[1811]), W[206], M_forEach, 1, Vs({ js_fn(w439, Vs({ b_2838 }), 1) }));
}
static V w438(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b438((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:378 */
static V b437(V *E) {
return js_call(E[0], 2, Vs({ S(W[327]), js_fn(w438, nullptr, 0) }));
}
static V w437(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b437(E)); }
/* a function, avatar-draw.js:380 */
static V b441(V *E, V b_2841) {
return b342(b_2841, E[0], B(true));
}
static V w441(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b441(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b442(V *E, V b_2842) {
return b287(b_2842, E[0], B(true));
}
static V w442(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b442(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b443(V *E, V b_2843) {
return b336(b_2843, E[0], B(true));
}
static V w443(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b443(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b444(V *E, V b_2845) {
return b316(b_2845, E[0], num(E[1]), B(false));
}
static V w444(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b444(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b445(V *E, V b_2848) {
return b287(b_2848, E[0], B(false));
}
static V w445(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b445(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b446(V *E, V b_2850) {
return b316(b_2850, E[0], num(E[1]), B(true));
}
static V w446(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b446(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b447(V *E, V b_2851) {
return b317(b_2851, E[0]);
}
static V w447(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b447(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b448(V b_2852) {
return b296(b_2852, B(true));
}
static V w448(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b448((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b449(V b_2853) {

return UNDEF;
}
static V w449(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b449((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b450(V *E, V b_2854) {
return b336(b_2854, E[0], B(false));
}
static V w450(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b450(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b451(V *E, V b_2855) {
return b342(b_2855, E[0], B(false));
}
static V w451(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b451(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:379 */
static V b440(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w441, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w442, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[327]), js_fn(w443, Vs({ E[1] }), 1) }));
{ V l_3280 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3280.t != T_OBJ || l_3280.o->kind != K_ARR) js_bad("for of"); else for (int i_3281 = 0; i_3281 < l_3280.o->n; i_3281++) { V m_2844 = l_3280.o->v[i_3281]; (void)m_2844; { (void)js_call(E[0], 2, Vs({ S(W[162]), js_fn(w444, Vs({ E[1], m_2844 }), 2) })); } } }
V o_2840 = js_arr(nullptr, 0); (void)o_2840;
{ int i_2846 = 0; (void)i_2846; for (; ((i_2846 < 40)); i_2846++) { float a_2847 = (((float)(i_2846) / (float)(40)) * TAU_1607); (void)a_2847;
(void)js_mcall(o_2840, W[221], M_push, 1, Vs({ js_mcall(E[1], W[837], M_none, 2, Vs({ N(cosf(a_2847)), N(sinf(a_2847)) })) })); } }
(void)b244(o_2840, idx(get(get(P_1595, W[628], &C[1814]), W[449], &C[1815]), get(get(get(E[2], W[769], &C[1816]), W[310], &C[1817]), W[309], &C[1818])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[787], &C[1819]), 2)) > (-0.45f))))) { (void)b325(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w445, Vs({ E[1] }), 1) }));
{ V l_3283 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3283.t != T_OBJ || l_3283.o->kind != K_ARR) js_bad("for of"); else for (int i_3284 = 0; i_3284 < l_3283.o->n; i_3284++) { V m_2849 = l_3283.o->v[i_3284]; (void)m_2849; { (void)js_call(E[0], 2, Vs({ S(W[162]), js_fn(w446, Vs({ E[1], m_2849 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[326]), js_fn(w447, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w448, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w449, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[327]), js_fn(w450, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w451, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w440(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b440(E)); }
/* a function, avatar-draw.js:386 */
static V b452(V b_2858) {
if ((tru(get(b_2858, W[774], &C[1830])) && (eq(get(get(b_2858, W[774], &C[1831]), W[171], &C[1832]), S(W[331]))))) { (void)b405(b_2858); }
return UNDEF;
}
static V w452(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b452((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:386 */
static V b453(V b_2859) {
if ((tru(get(b_2859, W[774], &C[1833])) && (eq(get(get(b_2859, W[774], &C[1834]), W[171], &C[1835]), S(W[335]))))) { (void)b405(b_2859); }
return UNDEF;
}
static V w453(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b453((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:373 */
static V b430(V ctx_2807, V B_2808, V cam_2809, V slide_2810) {
g_1619 = ctx_2807;
S_1620 = get(cam_2809, W[930], &C[1759]);
ox_1621 = get(cam_2809, W[278], &C[1760]);
oy_1622 = get(cam_2809, W[81], &C[1761]);
(void)js_mcall(g_1619, W[210], M_save, 0, nullptr);
set(g_1619, W[213], ({ auto t_3277 = S(W[211]); set(g_1619, W[212], t_3277, &C[1762]); t_3277; }), &C[1763]);
V q_2811 = get(B_2808, W[766], &C[1764]); (void)q_2811;
V two_2812 = ({ auto t_3278 = slide_2810; tru(t_3278) ? get(slide_2810, W[931], &C[1765]) : t_3278; }); (void)two_2812;
set(B_2808, W[463], b253(B_2808), &C[1766]);
if (tru(two_2812)) { set(get(slide_2810, W[931], &C[1768]), W[766], get(B_2808, W[766], &C[1767]), &C[1769]);
set(get(slide_2810, W[931], &C[1771]), W[463], get(B_2808, W[463], &C[1770]), &C[1772]); }
set(B_2808, W[919], (tru(two_2812) ? get(slide_2810, W[171], &C[1773]) : NUL_()), &C[1774]);
V L_2813 = js_fn(w431, Vs({ B_2808, two_2812, slide_2810 }), 3); (void)L_2813;
V H_2814 = get(B_2808, W[463], &C[1783]); (void)H_2814;
V T_2815 = b367(B_2808); (void)T_2815;
V F_2816 = get(T_2815, W[888], &C[1784]); (void)F_2816;
bool facing_2817 = (num(idx(get(get(F_2816, W[463], &C[1785]), W[787], &C[1786]), 2)) >= (-0.08f)); (void)facing_2817;
V chestZ_2818 = idx(idx(q_2811, get(I_1597, W[805], &C[1787])), 2); (void)chestZ_2818;
V hipZ_2819 = idx(idx(q_2811, get(I_1597, W[804], &C[1788])), 2); (void)hipZ_2819;
V front_2820 = js_fn(w432, Vs({ q_2811, chestZ_2818, hipZ_2819 }), 3); (void)front_2820;
V high_2821 = js_fn(w433, Vs({ q_2811, B_2808 }), 2); (void)high_2821;
V fore_2822 = js_fn(w434, Vs({ q_2811, hipZ_2819 }), 2); (void)fore_2822;
if ((!eq(get(cam_2809, W[62], &C[1797]), N((float)(0))))) { V x_2835 = js_add(ox_1621, ((num(js_add(idx(idx(q_2811, get(I_1597, W[804], &C[1798])), 0), (num(js_add(idx(idx(q_2811, get(I_1597, W[817], &C[1799])), 0), idx(idx(q_2811, get(I_1597, W[818], &C[1800])), 0))) / (float)(2)))) / (float)(2)) * num(S_1620))); (void)x_2835;
V h_2836 = js_call(cl_1605, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_2811, get(I_1597, W[817], &C[1801])), 1)), num(idx(idx(q_2811, get(I_1597, W[818], &C[1802])), 1))), num(idx(idx(q_2811, get(I_1597, W[804], &C[1803])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2836;
set(g_1619, W[228], val(0.16f), &C[1804]);
(void)b246(x_2835, js_add(oy_1622, (0.06f * num(S_1620))), N(((1.7f * num(h_2836)) * num(S_1620))), N(((0.34f * num(h_2836)) * num(S_1620))), N((float)(0)), DARK_1609);
set(g_1619, W[228], val(1), &C[1805]); }
V hangBack_2823 = js_fn(w435, Vs({ L_2813 }), 1); (void)hangBack_2823;
V wires_2824 = js_fn(w437, Vs({ L_2813 }), 1); (void)wires_2824;
V head_2825 = js_fn(w440, Vs({ L_2813, H_2814, B_2808, val(facing_2817) }), 4); (void)head_2825;
bool body0_2826 = (num(idx(get(get(F_2816, W[559], &C[1820]), W[787], &C[1821]), 2)) >= (float)(0)); (void)body0_2826;
if ((body0_2826)) { (void)js_call(L_2813, 2, Vs({ S(W[186]), cape_1685 })); }
if ((facing_2817)) { (void)js_call(hangBack_2823, 0, nullptr); }
bool low_2827 = (num(idx(idx(q_2811, get(I_1597, W[806], &C[1822])), 2)) < (num(chestZ_2818) - 0.5f)); (void)low_2827;
V order_2828 = (((num(js_add(idx(idx(q_2811, get(I_1597, W[815], &C[1823])), 2), idx(idx(q_2811, get(I_1597, W[817], &C[1824])), 2))) < num(js_add(idx(idx(q_2811, get(I_1597, W[816], &C[1825])), 2), idx(idx(q_2811, get(I_1597, W[818], &C[1826])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2828;
if ((low_2827)) { (void)js_call(head_2825, 0, nullptr); }
{ V l_3286 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3286.t != T_OBJ || l_3286.o->kind != K_ARR) js_bad("for of"); else for (int i_3287 = 0; i_3287 < l_3286.o->n; i_3287++) { V m_2856 = l_3286.o->v[i_3287]; (void)m_2856; { if (!tru(js_call(front_2820, 1, Vs({ m_2856 })))) { if (tru(m_2856)) { (void)js_call(L_2813, 2, Vs({ S(W[342]), hold_1687 })); }
(void)b391(B_2808, m_2856, L_2813, B(true)); } } } }
V farLeg_2829 = (((fabsf(num(idx(get(get(F_2816, W[762], &C[1827]), W[94], &C[1828]), 0))) < 0.8f)) ? idx(order_2828, 0) : N((float)((-1)))); (void)farLeg_2829;
{ V l_3289 = order_2828; if (l_3289.t != T_OBJ || l_3289.o->kind != K_ARR) js_bad("for of"); else for (int i_3290 = 0; i_3290 < l_3289.o->n; i_3290++) { V m_2857 = l_3289.o->v[i_3290]; (void)m_2857; { if (!tru(js_call(fore_2822, 1, Vs({ m_2857 })))) { (void)b380(B_2808, m_2857, L_2813, B(eq(m_2857, farLeg_2829))); } } } }
if ((!eq(idx(idx(q_2811, get(I_1597, W[804], &C[1829])), 1), UNDEF))) { (void)js_call(L_2813, 2, Vs({ S(W[331]), js_fn(w452, nullptr, 0) })); }
(void)js_call(L_2813, 2, Vs({ S(W[335]), js_fn(w453, nullptr, 0) }));
(void)b397(B_2808, L_2813, T_2815);
{ V l_3292 = order_2828; if (l_3292.t != T_OBJ || l_3292.o->kind != K_ARR) js_bad("for of"); else for (int i_3293 = 0; i_3293 < l_3292.o->n; i_3293++) { V m_2860 = l_3292.o->v[i_3293]; (void)m_2860; { if (tru(js_call(fore_2822, 1, Vs({ m_2860 })))) { (void)b380(B_2808, m_2860, L_2813, B(eq(m_2860, farLeg_2829))); } } } }
(void)b411(B_2808, L_2813, T_2815);
(void)js_call(wires_2824, 0, nullptr);
if (!(body0_2826)) { (void)js_call(L_2813, 2, Vs({ S(W[186]), cape_1685 })); }
{ V l_3295 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3295.t != T_OBJ || l_3295.o->kind != K_ARR) js_bad("for of"); else for (int i_3296 = 0; i_3296 < l_3295.o->n; i_3296++) { V m_2861 = l_3295.o->v[i_3296]; (void)m_2861; { if ((tru(js_call(front_2820, 1, Vs({ m_2861 }))) && !tru(js_call(high_2821, 1, Vs({ m_2861 }))))) { if (tru(m_2861)) { (void)js_call(L_2813, 2, Vs({ S(W[342]), hold_1687 })); }
(void)b391(B_2808, m_2861, L_2813, B(false)); } } } }
if (!(low_2827)) { (void)js_call(head_2825, 0, nullptr); }
if (!(facing_2817)) { (void)js_call(hangBack_2823, 0, nullptr); }
{ V l_3298 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3298.t != T_OBJ || l_3298.o->kind != K_ARR) js_bad("for of"); else for (int i_3299 = 0; i_3299 < l_3298.o->n; i_3299++) { V m_2862 = l_3298.o->v[i_3299]; (void)m_2862; { if ((tru(js_call(front_2820, 1, Vs({ m_2862 }))) && tru(js_call(high_2821, 1, Vs({ m_2862 }))))) { if (tru(m_2862)) { (void)js_call(L_2813, 2, Vs({ S(W[342]), hold_1687 })); }
(void)b391(B_2808, m_2862, L_2813, B(false)); } } } }
(void)js_mcall(g_1619, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w430(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b430((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:390 */
static V b454(V B_2863, V view_2864, float R_2865, float cx_2866, V cy_2867, float follow_2868) {
V D_2869 = get(B_2863, W[770], &C[1836]); (void)D_2869;
V q_2870 = get(B_2863, W[766], &C[1837]); (void)q_2870;
V all_2871 = js_mcall(Y_1596, W[824], M_none, 1, Vs({ D_2869 })); (void)all_2871;
V t_3301 = view_2864; V what_2872 = idx(t_3301, 0); (void)what_2872; V r_2873 = idx(t_3301, 1); (void)r_2873;
V k_2874 = get(D_2869, W[463], &C[1838]); (void)k_2874;
V y_2875 = UNDEF; (void)y_2875;
V x_2876 = val(0); (void)x_2876;
V S0_2877 = UNDEF; (void)S0_2877;
V hd_2878 = (tru(q_2870) ? idx(q_2870, get(I_1597, W[806], &C[1839])) : js_arr(Vs({ N((float)(0)), N((num(all_2871) - num(k_2874))), N((float)(0)) }), 3)); (void)hd_2878;
if ((eq(what_2872, S(W[457])))) { float h_2879 = (mx(6.4f, num(js_call(mix_1604, 3, Vs({ N(7.4f), all_2871, N(0.62f) })))) + 0.5f); (void)h_2879;
S0_2877 = val(((((float)(2) * R_2865) * 0.8f) / h_2879));
return js_objlit(KT[274], Vs({ S0_2877, N((cx_2866 - (((num(idx(idx(q_2870, get(I_1597, W[804], &C[1840])), 0)) * 0.35f) * follow_2868) * num(S0_2877)))), js_add(cy_2867, (R_2865 * 0.8f)) }), 3); }
if ((((eq(what_2872, S(W[463]))) || (eq(what_2872, S(W[161])))) || (eq(what_2872, S(W[160]))))) { S0_2877 = val(((R_2865 * 0.72f) / (num(r_2873) * num(k_2874))));
y_2875 = js_add(idx(hd_2878, 1), (((eq(what_2872, S(W[160]))) ? 0.55f : ((eq(what_2872, S(W[161]))) ? 0.18f : (float)(0))) * num(k_2874)));
x_2876 = idx(hd_2878, 0);
V z_2880 = idx(hd_2878, 2); (void)z_2880;
return js_objlit(KT[274], Vs({ S0_2877, N((cx_2866 - (num(x_2876) * num(S0_2877)))), js_add(cy_2867, ((num(y_2875) - (num(z_2880) * 0.16f)) * num(S0_2877))) }), 3); }
if ((eq(what_2872, S(W[343])))) { S0_2877 = val(((R_2865 * 0.7f) / num(r_2873)));
y_2875 = val((num(js_add(idx(idx(q_2870, get(I_1597, W[811], &C[1841])), 1), idx(idx(q_2870, get(I_1597, W[812], &C[1842])), 1))) / (float)(2)));
x_2876 = val((num(js_add(idx(idx(q_2870, get(I_1597, W[811], &C[1843])), 0), idx(idx(q_2870, get(I_1597, W[812], &C[1844])), 0))) / (float)(2)));
return js_objlit(KT[274], Vs({ S0_2877, N((cx_2866 - (num(x_2876) * num(S0_2877)))), js_add(cy_2867, ((num(y_2875) - (num(js_add(idx(idx(q_2870, get(I_1597, W[811], &C[1845])), 2), idx(idx(q_2870, get(I_1597, W[812], &C[1846])), 2))) * 0.08f)) * num(S0_2877))) }), 3); }
if ((eq(what_2872, S(W[559])))) { S0_2877 = val(((R_2865 * 0.64f) / num(r_2873)));
y_2875 = val((num(idx(idx(q_2870, get(I_1597, W[805], &C[1847])), 1)) - 0.55f));
x_2876 = idx(idx(q_2870, get(I_1597, W[805], &C[1848])), 0); }
if ((eq(what_2872, S(W[590])))) { S0_2877 = val(((R_2865 * 0.6f) / ((num(get(D_2869, W[758], &C[1849])) * 0.5f) + 0.55f)));
y_2875 = val(((num(idx(idx(q_2870, get(I_1597, W[804], &C[1850])), 1)) * 0.5f) + 0.2f));
x_2876 = idx(idx(q_2870, get(I_1597, W[804], &C[1851])), 0); }
if ((eq(what_2872, S(W[602])))) { S0_2877 = val(((R_2865 * 0.6f) / num(r_2873)));
y_2875 = val((mn(num(idx(idx(q_2870, get(I_1597, W[817], &C[1852])), 1)), num(idx(idx(q_2870, get(I_1597, W[818], &C[1853])), 1))) + 0.4f));
x_2876 = val((num(js_add(idx(idx(q_2870, get(I_1597, W[817], &C[1854])), 0), idx(idx(q_2870, get(I_1597, W[818], &C[1855])), 0))) / (float)(2))); }
return js_objlit(KT[274], Vs({ S0_2877, N((cx_2866 - (num(x_2876) * num(S0_2877)))), js_add(cy_2867, (num(y_2875) * num(S0_2877))) }), 3);
return UNDEF;
}
static V w454(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b454((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* bez, avatar-draw.js:16 */
static V b247(V a_1729, V b_1730, V c_1731, V d_1732, float n_1733) {
V o_1734 = js_arr(nullptr, 0); (void)o_1734;
{ int i_1735 = 0; (void)i_1735; for (; (((float)(i_1735) <= n_1733)); i_1735++) { float t_1736 = ((float)(i_1735) / n_1733); (void)t_1736;
float u_1737 = ((float)(1) - t_1736); (void)u_1737;
float k0_1738 = ((u_1737 * u_1737) * u_1737); (void)k0_1738;
float k1_1739 = ((((float)(3) * u_1737) * u_1737) * t_1736); (void)k1_1739;
float k2_1740 = ((((float)(3) * u_1737) * t_1736) * t_1736); (void)k2_1740;
float k3_1741 = ((t_1736 * t_1736) * t_1736); (void)k3_1741;
(void)js_mcall(o_1734, W[221], M_push, 1, Vs({ js_arr(Vs({ N(((((k0_1738 * num(idx(a_1729, 0))) + (k1_1739 * num(idx(b_1730, 0)))) + (k2_1740 * num(idx(c_1731, 0)))) + (k3_1741 * num(idx(d_1732, 0))))), N(((((k0_1738 * num(idx(a_1729, 1))) + (k1_1739 * num(idx(b_1730, 1)))) + (k2_1740 * num(idx(c_1731, 1)))) + (k3_1741 * num(idx(d_1732, 1))))) }), 2) })); } }
return o_1734;
return UNDEF;
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b272(V *E, V a_1886) {
return b270(num(a_1886), ({ V t_3316 = js_arr(nullptr, 0); js_push_all(t_3316, E[0]); js_push_all(t_3316, SIDE_1638); t_3316; }));
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b271(V p_3315) {
V front_1885 = p_3315; (void)front_1885; return js_fn(w272, Vs({ front_1885 }), 1);
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b273(V a_1887) {
return ((((num(a_1887) > (-0.45f))) && ((num(a_1887) < 1.1f))) ? b270((1.1f - num(a_1887)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1887 })));
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b274(V a_1888) {
return b270(num(a_1888), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b275(V a_1889) {
return b270(num(a_1889), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b276(V a_1890) {
return b270(num(a_1890), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part105(void) { return js_objlit(KT[293], Vs({ js_objlit(KT[277], Vs({ S(W[869]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[278], Vs({ S(W[869]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[279], Vs({ S(W[869]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[280], Vs({ S(W[67]), N(1.16f) }), 2), js_objlit(KT[281], Vs({ S(W[164]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[282], Vs({ S(W[869]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[283], Vs({ S(W[869]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[284], Vs({ S(W[922]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[285], Vs({ S(W[866]), N((float)(1)) }), 2), js_objlit(KT[280], Vs({ S(W[934]), N(1.13f) }), 2), js_objlit(KT[286], Vs({ S(W[922]), N(1.12f), S(W[842]) }), 3), js_objlit(KT[286], Vs({ S(W[933]), N(1.08f), S(W[38]) }), 3), js_objlit(KT[286], Vs({ S(W[67]), N(1.13f), S(W[847]) }), 3), js_objlit(KT[286], Vs({ S(W[164]), N(1.05f), S(W[846]) }), 3), js_objlit(KT[287], Vs({ S(W[164]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[286], Vs({ S(W[933]), N(1.05f), S(W[848]) }), 3), js_objlit(KT[286], Vs({ S(W[933]), N(1.05f), S(W[849]) }), 3), js_objlit(KT[286], Vs({ S(W[869]), N(1.12f), S(W[850]) }), 3), js_objlit(KT[287], Vs({ S(W[933]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[288], Vs({ S(W[164]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[289], Vs({ S(W[869]), N(1.09f), N((float)(1)), S(W[845]) }), 4), js_objlit(KT[286], Vs({ S(W[67]), N(1.07f), S(W[67]) }), 3), js_objlit(KT[290], Vs({ S(W[164]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[38]) }), 4), js_objlit(KT[291], Vs({ S(W[269]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[292], Vs({ S(W[869]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[286], Vs({ S(W[922]), N(1.1f), S(W[38]) }), 3), js_objlit(KT[286], Vs({ S(W[67]), N(1.12f), S(W[844]) }), 3) }), 28); }
static __attribute__((noinline)) V part106(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24); }
static __attribute__((noinline)) V part107(void) { return js_objlit(KT[311], Vs({ js_objlit(KT[295], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[295], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[296], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[297], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[298], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[299], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[300], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[301], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[302], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[303], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[304], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[305], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[306], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[307], Vs({ N(0.4f), N((-0.1f)), S(W[927]) }), 3), js_objlit(KT[307], Vs({ N(0.93f), N((-0.1f)), S(W[679]) }), 3), js_objlit(KT[308], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[309], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[310], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18); }
static __attribute__((noinline)) V part108(void) { return js_objlit(KT[325], Vs({ js_objlit(KT[312], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[313], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[314], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[314], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[315], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[316], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[317], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[318], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[319], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[320], Vs({ N((float)(1)) }), 1), js_objlit(KT[321], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[322], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[323], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[324], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14); }
static __attribute__((noinline)) V part109(void) { return js_objlit(KT[326], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[902]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[901]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[903]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[904]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[905]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[906]) }), 3) }), 14); }
/* the script avatar-draw.js */
static void s455(void) {
line_1624 = js_fn(w243, nullptr, 0); area_1625 = js_fn(w244, nullptr, 0); ball_1626 = js_fn(w245, nullptr, 0); oval_1627 = js_fn(w246, nullptr, 0); headOf_1631 = js_fn(w253, nullptr, 0); on_1632 = js_fn(w258, nullptr, 0); cap_1633 = js_fn(w259, nullptr, 0); rings_1634 = js_fn(w264, nullptr, 0); hangs_1645 = js_fn(w279, nullptr, 0); strand_1646 = js_fn(w282, nullptr, 0); tufts_1647 = js_fn(w284, nullptr, 0); hairTop_1652 = js_fn(w287, nullptr, 0); eye_1657 = js_fn(w301, nullptr, 0); brow_1658 = js_fn(w302, nullptr, 0); nose_1659 = js_fn(w303, nullptr, 0); mouth_1660 = js_fn(w304, nullptr, 0); beard_1661 = js_fn(w306, nullptr, 0); ear_1662 = js_fn(w316, nullptr, 0); glasses_1663 = js_fn(w317, nullptr, 0); marks_1664 = js_fn(w323, nullptr, 0); face_1665 = js_fn(w325, nullptr, 0); phones_1666 = js_fn(w336, nullptr, 0); hat_1668 = js_fn(w342, nullptr, 0); torsoOf_1669 = js_fn(w367, nullptr, 0); hull_1671 = js_fn(w375, nullptr, 0); trunk_1672 = js_fn(w378, nullptr, 0); leg_1677 = js_fn(w380, nullptr, 0); shoe_1678 = js_fn(w384, nullptr, 0); hands_1680 = js_fn(w388, nullptr, 0); arm_1681 = js_fn(w391, nullptr, 0); body_1682 = js_fn(w397, nullptr, 0); hem_1683 = js_fn(w405, nullptr, 0); cape_1685 = js_fn(w409, nullptr, 0); tie_1686 = js_fn(w411, nullptr, 0); hold_1687 = js_fn(w421, nullptr, 0); draw_1688 = js_fn(w430, nullptr, 0); camera_1689 = js_fn(w454, nullptr, 0); 
P_1595 = get(js_global("window"), W[641], &C[1856]);
Y_1596 = get(js_global("window"), W[833], &C[1857]);
V t_3302 = Y_1596; I_1597 = get(t_3302, W[832], &C[1858]); add_1598 = get(t_3302, W[825], &C[1859]); sub_1599 = get(t_3302, W[826], &C[1860]); dot_1600 = get(t_3302, W[68], &C[1861]); unit_1601 = get(t_3302, W[827], &C[1862]); len_1602 = get(t_3302, W[27], &C[1863]); mid_1603 = get(t_3302, W[828], &C[1864]); mix_1604 = get(t_3302, W[829], &C[1865]); cl_1605 = get(t_3302, W[830], &C[1866]);
PI_1606 = 3.14159265f;
TAU_1607 = ((float)(2) * PI_1606);
HOUSE_1608 = ({ auto t_3312 = get(js_global("window"), W[6], &C[1867]); tru(t_3312) ? t_3312 : js_objlit(nullptr, nullptr, 0); });
DARK_1609 = ({ auto t_3313 = get(HOUSE_1608, W[3], &C[1868]); tru(t_3313) ? t_3313 : S(W[0]); });
LIGHT_1610 = ({ auto t_3314 = get(HOUSE_1608, W[4], &C[1869]); tru(t_3314) ? t_3314 : S(W[1]); });
PALE_1611 = S(W[333]);
rgb_1612 = js_fn(w234, nullptr, 0);
tint_1613 = js_fn(w236, nullptr, 0);
lum_1614 = js_fn(w238, nullptr, 0);
down_1615 = js_fn(w239, nullptr, 0);
other_1616 = js_fn(w240, nullptr, 0);
trim_1617 = js_fn(w241, nullptr, 0);
TALL_1618 = js_objlit(KT[275], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_1620 = val(40);
ox_1621 = val(0);
oy_1622 = val(0);
at_1623 = js_fn(w242, nullptr, 0);




bez_1628 = js_fn(w247, nullptr, 0);
curve_1629 = js_fn(w248, nullptr, 0);
some_1630 = js_fn(w250, nullptr, 0);




smooth_1635 = js_fn(w268, nullptr, 0);
mid2_1636 = js_fn(w269, nullptr, 0);
step_1637 = js_fn(w270, nullptr, 0);
SIDE_1638 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_1639 = js_fn(w271, nullptr, 0);
LINE_1640 = js_objlit(KT[276], Vs({ b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w273, nullptr, 0), js_fn(w274, nullptr, 0), js_fn(w275, nullptr, 0), js_fn(w276, nullptr, 0) }), 8);
HAIR_1641 = part105();
HATS_1642 = js_objlit(KT[294], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_1643 = js_fn(w277, nullptr, 0);
big_1644 = js_fn(w278, nullptr, 0);



BASE_1648 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_1649 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_1650 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_1651 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_1653 = js_fn(w296, nullptr, 0);
seg_1654 = js_fn(w298, nullptr, 0);
star_1655 = js_fn(w299, nullptr, 0);
heart_1656 = js_fn(w300, nullptr, 0);










HOME_1667 = part106();


under_1670 = js_fn(w374, nullptr, 0);


RAINBOW_1673 = js_arr(Vs({ S(W[330]), S(W[445]), S(W[444]), S(W[442]), S(W[337]) }), 5);
SHIRT_1674 = part107();
SHOE_1675 = part108();
PANTS_1676 = part109();


GRIP_1679 = js_objlit(KT[327], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_1684 = js_fn(w408, nullptr, 0);





set(js_global("window"), W[625], js_objlit(KT[328], Vs({ draw_1688, hangs_1645, camera_1689, tint_1613, lum_1614, down_1615, other_1616, DARK_1609, LIGHT_1610, PALE_1611 }), 10), &C[1870]);

}
/* a function, avatar-stage.js:11 */
static V b464(V *E, V B_3352, V dt_3353, V at_3354) {
bset(E[0].o, js_add(E[0].o->v[0], dt_3353));
bset(E[1].o, val((num(E[1].o->v[0]) - num(dt_3353))));
if (((num(E[1].o->v[0]) < (-0.13f)))) { bset(E[1].o, val((1.6f + (js_random() * (float)(3))))); }
set(B_3352, W[884], val((((num(E[1].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1871]);
V to_3355 = ({ auto t_3464 = at_3354; tru(t_3464) ? t_3464 : js_arr(Vs({ N((sinf((num(E[0].o->v[0]) / 1.9f)) * 0.7f)), N((sinf((num(E[0].o->v[0]) / 2.7f)) * 0.3f)) }), 2); }); (void)to_3355;
V was_3356 = ({ auto t_3465 = get(B_3352, W[105], &C[1872]); tru(t_3465) ? t_3465 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3356;
set(B_3352, W[105], js_arr(Vs({ js_call(mix_3322, 3, Vs({ idx(was_3356, 0), idx(to_3355, 0), N(0.12f) })), js_call(mix_3322, 3, Vs({ idx(was_3356, 1), idx(to_3355, 1), N(0.12f) })) }), 2), &C[1873]);
return UNDEF;
}
static V w464(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b464(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* alive, avatar-stage.js:10 */
static V b463() {
Obj *blink_3350 = box(val(2));
Obj *clock_3351 = box(val(0));
return js_objlit(KT[329], Vs({ js_fn(w464, Vs({ O(clock_3351), O(blink_3350) }), 2) }), 1);
return UNDEF;
}
static V w463(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b463()); }
/* less, avatar-stage.js:17 */
static V b465(V av_3357, V on_3358) {
V a_3359 = js_mcall(P_3317, W[636], M_none, 1, Vs({ av_3357 })); (void)a_3359;
V hide_3360 = js_objlit(nullptr, nullptr, 0); (void)hide_3360;
V left_3361 = on_3358; (void)left_3361;
{ V l_3466 = BOXES_3329; if (l_3466.t != T_OBJ || l_3466.o->kind != K_ARR) js_bad("for of"); else for (int i_3467 = 0; i_3467 < l_3466.o->n; i_3467++) { V id_3362 = l_3466.o->v[i_3467]; (void)id_3362; { float yes_3363 = fmodf(num(left_3361), (float)(2)); (void)yes_3363;
left_3361 = val(floorf((num(left_3361) / (float)(2))));
if (tru(yes_3363)) { continue; }
V s_3364 = js_mcall(P_3317, W[13], M_none, 2, Vs({ id_3362, ({ auto t_3469 = idx(NOTHING_3330, id_3362); tru(t_3469) ? t_3469 : S(W[325]); }) })); (void)s_3364;
if (((num(s_3364) >= (float)(0)))) { set(idx(a_3359, id_3362), W[308], s_3364, &C[1874]); } else { setidx(hide_3360, id_3362, val(1)); } } } }
return js_objlit(KT[330], Vs({ a_3359, hide_3360 }), 2);
return UNDEF;
}
static V w465(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b465((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* eyes, avatar-stage.js:28 */
static V b468(V *E, V g_3373, V x_3374, V y_3375, V r_3376, V lx_3377, V ly_3378) {
return js_mcall(E[0], W[255], M_none, 9, Vs({ g_3373, x_3374, y_3375, r_3376, ({ V t_3470 = js_objlit(nullptr, nullptr, 0); js_assign(t_3470, get(E[0], W[275], &C[1875])); js_put(t_3470, W[109], lx_3377); js_put(t_3470, W[110], ly_3378); js_put(t_3470, W[225], get(E[1], W[884], &C[1876])); js_put(t_3470, W[226], get(E[1], W[884], &C[1877])); t_3470; }), js_objlit(nullptr, nullptr, 0), idx(LINES_3333, 0), idx(LINES_3333, 1), PAGE_3334 }));
}
static V w468(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b468(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-stage.js:30 */
static V b469(V *E, V dt_3379) {
(void)js_mcall(E[0], W[163], M_none, 3, Vs({ E[1], dt_3379, NUL_() }));
return UNDEF;
}
static V w469(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b469(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:30 */
static V b470(V *E, V g_3380, V r_3381, V eye_3382, V lx_3383, V ly_3384) {
(void)js_call(E[0], 6, Vs({ g_3380, N((float)(0)), N((float)(0)), eye_3382, lx_3383, ly_3384 }));
return UNDEF;
}
static V w470(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b470(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:31 */
static V b471(V *E, V g_3385, V x_3386, V y_3387, float k_3388, V p_3389) {
float e_3390 = ((float)(E_3332) * k_3388); (void)e_3390;
V on_3391 = js_mcall(E[0], W[260], M_none, 0, nullptr); (void)on_3391;
V has_3392 = js_mcall(E[0], W[273], M_none, 0, nullptr); (void)has_3392;
V q_3393 = ({ V t_3471 = js_objlit(nullptr, nullptr, 0); js_assign(t_3471, get(E[0], W[275], &C[1878])); js_assign(t_3471, p_3389); js_put(t_3471, W[225], get(E[1], W[884], &C[1879])); js_put(t_3471, W[226], get(E[1], W[884], &C[1880])); t_3471; }); (void)q_3393;
(void)js_mcall(g_3385, W[210], M_save, 0, nullptr);
(void)js_mcall(g_3385, W[283], M_translate, 2, Vs({ x_3386, js_add(y_3387, ({ auto t_3472 = get(p_3389, W[302], &C[1881]); tru(t_3472) ? t_3472 : N((float)(0)); })) }));
if (tru(get(p_3389, W[301], &C[1882]))) { (void)js_mcall(g_3385, W[284], M_rotate, 1, Vs({ get(p_3389, W[301], &C[1883]) })); }
if (tru(js_len(on_3391))) { (void)js_mcall(E[0], W[262], M_none, 10, Vs({ g_3385, N((float)(0)), N((float)(0)), N(e_3390), on_3391, idx(LINES_3333, 0), idx(LINES_3333, 1), PAGE_3334, has_3392, q_3393 })); }
(void)js_mcall(E[0], W[255], M_none, 9, Vs({ g_3385, N((float)(0)), N((float)(0)), N(e_3390), q_3393, has_3392, idx(LINES_3333, 0), idx(LINES_3333, 1), PAGE_3334 }));
(void)js_mcall(g_3385, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w471(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b471(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* jonemo, avatar-stage.js:27 */
static V b467(V FACE_3369) {
V life_3370 = b463(); (void)life_3370;
V B_3371 = js_objlit(KT[331], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), N((float)(0)) }), 2); (void)B_3371;
V eyes_3372 = js_fn(w468, Vs({ FACE_3369, B_3371 }), 2); (void)eyes_3372;
return js_objlit(KT[332], Vs({ js_fn(w469, Vs({ life_3370, B_3371 }), 2), js_fn(w470, Vs({ eyes_3372 }), 1), js_fn(w471, Vs({ FACE_3369, B_3371 }), 2) }), 3);
return UNDEF;
}
static V w467(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b467((n > 0 ? A[0] : UNDEF))); }
/* head, avatar-stage.js:38 */
static V b473(V *E, V g_3398, V x_3399, V y_3400, V r_3401) {
(void)js_mcall(g_3398, W[210], M_save, 0, nullptr);
(void)js_mcall(g_3398, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_3398, W[209], M_arc, 5, Vs({ x_3399, y_3400, r_3401, N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3398, W[227], M_clip, 0, nullptr);
(void)js_mcall(V_3319, W[255], M_none, 4, Vs({ g_3398, E[0], js_mcall(V_3319, W[936], M_none, 5, Vs({ E[0], js_arr(Vs({ S(W[463]), N(1.22f) }), 2), r_3401, x_3399, y_3400 })), NUL_() }));
(void)js_mcall(g_3398, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w473(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b473(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b474(V *E, V dt_3402) {
(void)js_mcall(E[0], W[163], M_none, 1, Vs({ dt_3402 }));
(void)js_mcall(E[1], W[163], M_none, 3, Vs({ E[0], dt_3402, E[2].o->v[0] }));
return UNDEF;
}
static V w474(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b474(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b475(V *E, V g_3403, V r_3404, V eye_3405, V lx_3406, V ly_3407) {
bset(E[0].o, js_arr(Vs({ lx_3406, ly_3407 }), 2));
(void)js_call(E[1], 4, Vs({ g_3403, N((float)(0)), N((float)(0)), r_3404 }));
return UNDEF;
}
static V w475(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b475(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b476(V *E, V g_3408, V x_3409, V y_3410, float k_3411, V p_3412) {
bset(E[0].o, js_arr(Vs({ get(p_3412, W[109], &C[1884]), get(p_3412, W[110], &C[1885]) }), 2));
(void)js_call(E[1], 4, Vs({ g_3408, x_3409, js_add(y_3410, ({ auto t_3473 = get(p_3412, W[302], &C[1886]); tru(t_3473) ? t_3473 : N((float)(0)); })), N((k_3411 * (float)(150))) }));
return UNDEF;
}
static V w476(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b476(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* other, avatar-stage.js:37 */
static V b472(V B_3394) {
V life_3395 = b463(); (void)life_3395;
Obj *at_3396 = box(NUL_());
V head_3397 = js_fn(w473, Vs({ B_3394 }), 1); (void)head_3397;
return js_objlit(KT[332], Vs({ js_fn(w474, Vs({ B_3394, life_3395, O(at_3396) }), 3), js_fn(w475, Vs({ O(at_3396), head_3397 }), 2), js_fn(w476, Vs({ O(at_3396), head_3397 }), 2) }), 3);
return UNDEF;
}
static V w472(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b472((n > 0 ? A[0] : UNDEF))); }
/* any, avatar-stage.js:6 */
static float b458(float n_3346) {
return floorf((js_random() * n_3346));
}
static V w458(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b458((n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-stage.js:8 */
static V b461(V *E) {
return js_objlit(KT[333], Vs({ E[0], b459(E[0]) }), 2);
}
static V w461(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b461(E)); }
/* a function, avatar-stage.js:8 */
static V b460(V *E) {
return js_objlit(KT[333], Vs({ rest_3325, js_fn(w461, Vs({ E[0] }), 1) }), 2);
}
static V w460(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b460(E)); }
/* again, avatar-stage.js:8 */
static V b459(V m_3347) {
return js_fn(w460, Vs({ m_3347 }), 1);
}
static V w459(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b459((n > 0 ? A[0] : UNDEF))); }
/* start, avatar-stage.js:9 */
static V b462(V B_3348, V m_3349) {
(void)js_mcall(B_3348, W[783], M_none, 2, Vs({ m_3349, ((tru(get(m_3349, W[654], &C[1894])) || tru(get(m_3349, W[667], &C[1895]))) ? NUL_() : b459(m_3349)) }));
return UNDEF;
}
static V w462(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b462((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-stage.js:23 */
static int b466(V av_3365) {
int n_3366 = 0; (void)n_3366;
int bit_3367 = 1; (void)bit_3367;
{ V l_3478 = BOXES_3329; if (l_3478.t != T_OBJ || l_3478.o->kind != K_ARR) js_bad("for of"); else for (int i_3479 = 0; i_3479 < l_3478.o->n; i_3479++) { V id_3368 = l_3478.o->v[i_3479]; (void)id_3368; { if ((!eq(get(idx(av_3365, id_3368), W[308], &C[1897]), js_mcall(P_3317, W[13], M_none, 2, Vs({ id_3368, ({ auto t_3481 = idx(NOTHING_3330, id_3368); tru(t_3481) ? t_3481 : S(W[325]); }) }))))) { n_3366 += bit_3367; }
bit_3367 *= 2; } } }
return n_3366;
return 0;
}
static V w466(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b466((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:46 */
static bool b477(V minute_3413, float second_3414) {
return (((eq(minute_3413, N((float)(59)))) && ((second_3414 >= (float)(46)))) || ((eq(minute_3413, N((float)(0)))) && ((second_3414 < (float)(7)))));
}
static V w477(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b477((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* soft, avatar-stage.js:49 */
static float b478(float t_3415) {
t_3415 = mx((float)(0), mn((float)(1), t_3415));
return ((t_3415 * t_3415) * ((float)(3) - ((float)(2) * t_3415)));
return 0;
}
static V w478(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b478((n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-stage.js:52 */
static V b482(V *E, V av_3443) {
V l_3444 = b465(av_3443, get(E[0], W[181], &C[1902])); (void)l_3444;
if (tru(E[1].o->v[0])) { (void)js_mcall(E[1].o->v[0], W[782], M_none, 1, Vs({ get(l_3444, W[769], &C[1903]) })); } else { bset(E[1].o, js_mcall(Y_3318, W[820], M_none, 1, Vs({ get(l_3444, W[769], &C[1904]) }))); }
set(E[1].o->v[0], W[779], get(l_3444, W[779], &C[1905]), &C[1906]);
return UNDEF;
}
static V w482(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b482(E, (n > 0 ? A[0] : UNDEF))); }
/* next, avatar-stage.js:54 */
static V b484(V *E) {
if (tru(get(E[0], W[463], &C[1907]))) { bset(E[1].o, val(4));
if (((eq(get(E[0], W[40], &C[1908]), N((float)(2)))) && tru(E[2].o->v[0]))) { (void)js_call(E[3].o->v[0], 1, Vs({ js_mcall(P_3317, W[44], M_none, 1, Vs({ N(((float)(1) + b458((float)(999999)))) })) })); }
(void)({ float t_3483 = num(E[2].o->v[0]); bset(E[2].o, val((t_3483 + 1))); t_3483; });
return UNDEF; }
float k_3446 = fmodf(num(E[2].o->v[0]), (float)(4)); (void)k_3446;
V l_3447 = (tru(k_3446) ? E[4].o->v[0] : E[5].o->v[0]); (void)l_3447;
(void)({ float t_3484 = num(E[2].o->v[0]); bset(E[2].o, val((t_3484 + 1))); t_3484; });
if (((k_3446 == (float)(3)))) { bset(E[6].o, val(1));
bset(E[7].o, val(0));
(void)js_mcall(E[8].o->v[0], W[783], M_none, 1, Vs({ idle_3324 }));
return UNDEF; }
bset(E[1].o, val((((k_3446 == (float)(1))) ? 6 : 8)));
(void)b462(E[8].o->v[0], (((k_3446 == (float)(1))) ? js_mcall(M_3320, W[753], M_none, 1, Vs({ S(W[705]) })) : idx(l_3447, b458(js_len(l_3447)))));
return UNDEF;
}
static V w484(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b484(E)); }
/* tell, avatar-stage.js:58 */
static V b485(V *E) {
(void)({ float t_3485 = num(E[0].o->v[0]); bset(E[0].o, val((t_3485 + 1))); t_3485; });
V near_3448 = js_call(HOUR_NEAR_3341, 2, Vs({ js_mcall(E[1], W[304], M_none, 0, nullptr), js_mcall(E[1], W[305], M_none, 0, nullptr) })); (void)near_3448;
bool digits_3449 = ((eq(get(E[1], W[947], &C[1909]), N((float)(2)))) || ((eq(get(E[1], W[947], &C[1910]), N((float)(3)))) && ((fmodf(num(E[0].o->v[0]), (float)(5)) > (float)(2))))); (void)digits_3449;
float face_3450 = ((tru(near_3448) && tru(E[2].o->v[0])) ? (float)(4) : ((digits_3449) ? (float)((((((eq(get(E[1], W[947], &C[1911]), N((float)(2)))) ? ((fmodf(num(E[0].o->v[0]), (float)(3)) == (float)(2))) : ((fmodf(num(E[0].o->v[0]), (float)(5)) == (float)(4))))) && tru(E[2].o->v[0])) ? 4 : 3)) : fmodf(num(E[0].o->v[0]), (float)(((eq(get(E[1], W[947], &C[1912]), N((float)(3)))) ? 5 : 3))))); (void)face_3450;
bset(E[3].o, js_mcall(js_global("window"), W[307], M_none, 1, Vs({ js_objlit(KT[336], Vs({ N(face_3450), get(E[1], W[288], &C[1913]), get(E[1], W[180], &C[1914]), get(E[1], W[303], &C[1915]), get(E[1], W[304], &C[1916]), get(E[1], W[305], &C[1917]), E[2].o->v[0] }), 7) })));
bset(E[4].o, val(0));
bset(E[5].o, val((face_3450 == (float)(4))));
return UNDEF;
}
static V w485(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b485(E)); }
/* change, avatar-stage.js:62 */
static V b486(V *E) {
bset(E[0].o, E[1].o->v[0]);
(void)js_call(E[2].o->v[0], 0, nullptr);
bset(E[3].o, val(0));
return UNDEF;
}
static V w486(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b486(E)); }
/* a function, avatar-stage.js:51 */
static bool b480(V m_3441) {
return ((eq(get(m_3441, W[652], &C[1921]), S(W[651]))) && (!eq(get(m_3441, W[312], &C[1922]), S(W[705]))));
}
static V w480(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b480((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:51 */
static bool b481(V m_3442) {
return (eq(get(m_3442, W[652], &C[1924]), S(W[678])));
}
static V w481(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b481((n > 0 ? A[0] : UNDEF))); }
/* him, avatar-stage.js:53 */
static V b483(V *E, V g_3445) {
(void)js_mcall(g_3445, W[210], M_save, 0, nullptr);
(void)js_mcall(g_3445, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_3445, W[209], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(HEAD_3342), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3445, W[227], M_clip, 0, nullptr);
(void)js_mcall(V_3319, W[255], M_none, 4, Vs({ g_3445, E[0].o->v[0], js_mcall(V_3319, W[936], M_none, 5, Vs({ E[0].o->v[0], VIEW_3343, N(HEAD_3342), N((float)(0)), N((float)(0)) })), NUL_() }));
(void)js_mcall(g_3445, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w483(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b483(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:67 */
static V b487(V *E, V dt_3451) {
dt_3451 = val(mn(0.05f, num(dt_3451)));
bset(E[0].o, js_add(E[0].o->v[0], dt_3451));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_3451) / OPENS_S_3340))))));
if (((num(E[1].o->v[0]) >= (float)(1)))) { bset(E[2].o, NUL_()); }
V hour_3452 = ({ auto t_3486 = B((((num(get(E[3], W[947], &C[1933])) > (float)(0))) && !tru(get(E[3], W[463], &C[1934])))); tru(t_3486) ? js_call(HOUR_NEAR_3341, 2, Vs({ js_mcall(E[3], W[304], M_none, 0, nullptr), js_mcall(E[3], W[305], M_none, 0, nullptr) })) : t_3486; }); (void)hour_3452;
if ((tru(E[4].o->v[0]) && !tru(E[2].o->v[0]))) { if ((((tru(hour_3452) && tru(E[5].o->v[0])) && !tru(E[6].o->v[0])) || ((((num(get(E[3], W[40], &C[1935])) < (float)(0))) && (!eq(get(E[3], W[947], &C[1936]), N((float)(2))))) && ((num(E[0].o->v[0]) > (float)(ALONE_S_3339)))))) { (void)js_call(E[7].o->v[0], 0, nullptr); } }
if (((tru(E[8])) && tru(get(E[3], W[947], &C[1937])))) { if ((tru(hour_3452) && (eq(E[9].o->v[0], N((float)(2)))))) { (void)js_mcall(get(E[3], W[949], &C[1938]), W[950], M_none, 0, nullptr); }
if (((!tru(E[4].o->v[0]) && !tru(E[9].o->v[0])) && (((num(E[0].o->v[0]) > (float)(MOVES_S_3337))) || tru(hour_3452)))) { (void)js_mcall(E[10].o->v[0], W[783], M_none, 1, Vs({ idle_3324 }));
(void)js_call(E[11].o->v[0], 0, nullptr); }
if (((tru(E[4].o->v[0]) && ((num(E[0].o->v[0]) > (float)(CLOCK_S_3338)))) && !tru(hour_3452))) { bset(E[12].o, val((num(E[12].o->v[0]) - (num(dt_3451) / OPENS_S_3340))));
if (((num(E[12].o->v[0]) <= (float)(0)))) { bset(E[12].o, val(0));
bset(E[4].o, NUL_());
bset(E[0].o, val(({ auto t_3487 = 0; bset(E[13].o, val(t_3487)); t_3487; }))); } } else { if (tru(E[4].o->v[0])) { bset(E[12].o, val(mn((float)(1), num(js_add(E[12].o->v[0], (num(dt_3451) / OPENS_S_3340)))))); } } }
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[163], M_none, 1, Vs({ dt_3451 }));
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[163], M_none, 1, Vs({ dt_3451 })); }
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[163], M_none, 1, Vs({ dt_3451 })); } }
if ((((num(get(E[3], W[40], &C[1939])) <= (float)(0))) || tru(E[4].o->v[0]))) { return UNDEF; }
if ((eq(E[9].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[3], W[949], &C[1940]), W[163], M_none, 1, Vs({ dt_3451 }));
float n_3455 = mn((float)(1), (num(dt_3451) * (float)(12))); (void)n_3455;
V was_3456 = ({ auto t_3488 = get(E[10].o->v[0], W[105], &C[1941]); tru(t_3488) ? t_3488 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3456;
set(E[10].o->v[0], W[105], js_arr(Vs({ js_call(mix_3322, 3, Vs({ idx(was_3456, 0), js_mcall(get(E[3], W[949], &C[1942]), W[785], M_none, 0, nullptr), N(n_3455) })), js_call(mix_3322, 3, Vs({ idx(was_3456, 1), js_mcall(get(E[3], W[949], &C[1943]), W[296], M_none, 0, nullptr), N(n_3455) })) }), 2), &C[1944]);
set(E[10].o->v[0], W[884], val((((num(js_mcall(get(E[3], W[949], &C[1945]), W[951], M_none, 0, nullptr)) < 0.24f)) ? 1 : 0)), &C[1946]);
if (!tru(js_mcall(get(E[3], W[949], &C[1947]), W[252], M_none, 0, nullptr))) { bset(E[9].o, val(3));
bset(E[14].o, val(0)); }
return UNDEF; }
if (tru(E[9].o->v[0])) { bset(E[14].o, js_add(E[14].o->v[0], dt_3451));
float p_3457 = b478((num(E[14].o->v[0]) / TRIP_S_3344)); (void)p_3457;
bset(E[15].o, val(((eq(E[9].o->v[0], N((float)(1)))) ? p_3457 : ((float)(1) - p_3457))));
if (((num(E[14].o->v[0]) > (TRIP_S_3344 + 0.3f)))) { if ((eq(E[9].o->v[0], N((float)(1))))) { bset(E[9].o, val(2));
set(E[10].o->v[0], W[884], val(0), &C[1948]);
(void)js_mcall(get(E[3], W[949], &C[1949]), W[952], M_none, 1, Vs({ E[16] }));
return UNDEF; }
bset(E[9].o, val(0));
bset(E[13].o, val(0.5f)); } } else { bset(E[13].o, val((num(E[13].o->v[0]) - num(dt_3451))));
if (((num(E[13].o->v[0]) < (float)(0)))) { (void)js_call(E[17].o->v[0], 0, nullptr); } }
(void)js_mcall(E[10].o->v[0], W[163], M_none, 1, Vs({ dt_3451 }));
(void)js_mcall(E[18], W[163], M_none, 3, Vs({ E[10].o->v[0], dt_3451, NUL_() }));
V to_3453 = ((eq(E[9].o->v[0], N((float)(1)))) ? js_mcall(V_3319, W[936], M_none, 5, Vs({ E[10].o->v[0], VIEW_3343, N(HEAD_3342), N((float)(R_3321)), N((float)(R_3321)) })) : (tru(get(E[3], W[463], &C[1950])) ? js_mcall(V_3319, W[936], M_none, 5, Vs({ E[10].o->v[0], js_arr(Vs({ S(W[160]), N(1.75f) }), 2), N((float)(R_3321)), N((float)(R_3321)), N(((float)(R_3321) + (0.06f * (float)(R_3321)))) })) : js_mcall(V_3319, W[936], M_none, 6, Vs({ E[10].o->v[0], js_arr(Vs({ S(W[457]) }), 1), N((0.86f * (float)(R_3321))), N((float)(R_3321)), N((0.95f * (float)(R_3321))), N((float)(1)) })))); (void)to_3453;
float k_3454 = mn((float)(1), (num(dt_3451) * (float)(5))); (void)k_3454;
if (!tru(E[19].o->v[0])) { bset(E[19].o, ({ V t_3489 = js_objlit(nullptr, nullptr, 0); js_assign(t_3489, to_3453); t_3489; })); } else { set(E[19].o->v[0], W[930], js_call(mix_3322, 3, Vs({ get(E[19].o->v[0], W[930], &C[1951]), get(to_3453, W[930], &C[1952]), N(k_3454) })), &C[1953]);
set(E[19].o->v[0], W[278], js_call(mix_3322, 3, Vs({ get(E[19].o->v[0], W[278], &C[1954]), get(to_3453, W[278], &C[1955]), N(k_3454) })), &C[1956]);
set(E[19].o->v[0], W[81], js_call(mix_3322, 3, Vs({ get(E[19].o->v[0], W[81], &C[1957]), get(to_3453, W[81], &C[1958]), N(k_3454) })), &C[1959]); }
return UNDEF;
}
static V w487(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b487(E, (n > 0 ? A[0] : UNDEF))); }
/* it, avatar-stage.js:80 */
static V b489(V *E, V c_3463) {
(void)js_mcall(E[0], W[210], M_save, 0, nullptr);
(void)js_mcall(E[0], W[283], M_translate, 2, Vs({ N((float)(R_3321)), js_add((float)(R_3321), E[1]) }));
(void)js_mcall(E[0], W[285], M_scale, 2, Vs({ E[2], E[2] }));
(void)js_mcall(c_3463, W[306], M_none, 1, Vs({ E[0] }));
(void)js_mcall(E[0], W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w489(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b489(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:77 */
static V b488(V *E, V g_3458, V y_3459, V k_3460) {
float o_3461 = ((num(E[0].o->v[0]) * num(E[0].o->v[0])) * ((float)(3) - ((float)(2) * num(E[0].o->v[0])))); (void)o_3461;
(void)js_mcall(g_3458, W[210], M_save, 0, nullptr);
(void)js_mcall(g_3458, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_3458, W[209], M_arc, 5, Vs({ N((float)(R_3321)), N((float)(R_3321)), N((float)(R_3321)), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3458, W[227], M_clip, 0, nullptr);
if ((((o_3461 < (float)(1))) && tru(E[1].o->v[0]))) { set(g_3458, W[215], get(V_3319, W[940], &C[1960]), &C[1961]);
(void)js_mcall(g_3458, W[229], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3321))), N((float)((2 * R_3321))) }));
(void)js_mcall(g_3458, W[210], M_save, 0, nullptr);
(void)js_mcall(g_3458, W[283], M_translate, 2, Vs({ N((float)(R_3321)), js_add((float)(R_3321), y_3459) }));
(void)js_mcall(g_3458, W[285], M_scale, 2, Vs({ k_3460, k_3460 }));
if ((eq(E[2].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[3], W[949], &C[1962]), W[306], M_none, 2, Vs({ g_3458, E[4] })); } else { if (((num(E[5].o->v[0]) > (float)(0)))) { (void)js_mcall(g_3458, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_3458, W[209], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), js_call(mix_3322, 3, Vs({ N((1.5f * (float)(R_3321))), N(HEAD_3342), E[5].o->v[0] })), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3458, W[227], M_clip, 0, nullptr); }
(void)js_mcall(g_3458, W[283], M_translate, 2, Vs({ N((float)((-R_3321))), N((float)((-R_3321))) }));
(void)js_mcall(V_3319, W[255], M_none, 4, Vs({ g_3458, E[6].o->v[0], E[1].o->v[0], NUL_() })); }
(void)js_mcall(g_3458, W[219], M_restore, 0, nullptr); }
if (tru(E[7].o->v[0])) { if (((o_3461 < (float)(1)))) { (void)js_mcall(g_3458, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_3458, W[209], M_arc, 5, Vs({ N((float)(R_3321)), N((float)(R_3321)), N(mx((float)(1), ((float)(R_3321) * o_3461))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3458, W[227], M_clip, 0, nullptr); }
set(g_3458, W[215], PAGE_3334, &C[1963]);
(void)js_mcall(g_3458, W[229], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3321))), N((float)((2 * R_3321))) }));
V it_3462 = js_fn(w489, Vs({ g_3458, y_3459, k_3460 }), 3); (void)it_3462;
if (tru(E[8].o->v[0])) { (void)js_call(it_3462, 1, Vs({ E[8].o->v[0] }));
(void)js_mcall(g_3458, W[207], M_beginPath, 0, nullptr);
(void)js_mcall(g_3458, W[209], M_arc, 5, Vs({ N((float)(R_3321)), N((float)(R_3321)), N(mx((float)(1), ((((float)(R_3321) * num(E[9].o->v[0])) * num(E[9].o->v[0])) * ((float)(3) - ((float)(2) * num(E[9].o->v[0])))))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3458, W[227], M_clip, 0, nullptr);
(void)js_mcall(g_3458, W[229], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3321))), N((float)((2 * R_3321))) })); }
(void)js_call(it_3462, 1, Vs({ E[7].o->v[0] }));
if (tru(get(E[3], W[953], &C[1964]))) { (void)js_mcall(E[3], W[953], M_none, 1, Vs({ g_3458 })); } }
(void)js_mcall(g_3458, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w488(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b488(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-stage.js:83 */
static bool b490(V *E) {
return ((num(E[0].o->v[0]) > 0.5f));
}
static V w490(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b490(E)); }
/* a function, avatar-stage.js:50 */
static V b479(V opt_3416) {
Obj *B_3417 = box(UNDEF); Obj *turn_3419 = box(UNDEF); Obj *left_3420 = box(UNDEF); Obj *clock_3421 = box(UNDEF); Obj *stands_3422 = box(UNDEF); Obj *held_3424 = box(UNDEF); Obj *was_3425 = box(UNDEF); Obj *over_3426 = box(UNDEF); Obj *juggled_3427 = box(UNDEF); Obj *no_3428 = box(UNDEF); Obj *trip_3429 = box(UNDEF); Obj *tt_3430 = box(UNDEF); Obj *DANCES_3434 = box(UNDEF); Obj *JUMPS_3435 = box(UNDEF); Obj *put_3436 = box(UNDEF); Obj *next_3438 = box(UNDEF); Obj *tell_3439 = box(UNDEF); Obj *change_3440 = box(UNDEF); bset(put_3436, js_fn(w482, Vs({ opt_3416, O(B_3417) }), 2)); bset(next_3438, js_fn(w484, Vs({ opt_3416, O(left_3420), O(turn_3419), O(put_3436), O(JUMPS_3435), O(DANCES_3434), O(trip_3429), O(tt_3430), O(B_3417) }), 9)); bset(tell_3439, js_fn(w485, Vs({ O(no_3428), opt_3416, O(stands_3422), O(clock_3421), O(held_3424), O(juggled_3427) }), 6)); bset(change_3440, js_fn(w486, Vs({ O(was_3425), O(clock_3421), O(tell_3439), O(over_3426) }), 4)); bset(B_3417, NUL_());
Obj *cam_3418 = box(NUL_());
bset(turn_3419, val(0));
bset(left_3420, val(0));
bset(clock_3421, NUL_());
bset(stands_3422, NUL_());
Obj *open_3423 = box(val(0));
bset(held_3424, val(0));
bset(was_3425, NUL_());
bset(over_3426, val(1));
bset(juggled_3427, val(false));
bset(no_3428, val(b458((float)(3))));
bset(trip_3429, val(0));
bset(tt_3430, val(0));
Obj *close_3431 = box(val(0));
V life_3432 = b463(); (void)life_3432;
bool moves_3433 = (((num(get(opt_3416, W[40], &C[1918])) > (float)(0))) && !tru(get(opt_3416, W[463], &C[1919]))); (void)moves_3433;
bset(DANCES_3434, js_mcall(get(M_3320, W[752], &C[1920]), W[253], M_filter, 1, Vs({ js_fn(w480, nullptr, 0) })));
bset(JUMPS_3435, js_mcall(get(M_3320, W[752], &C[1923]), W[253], M_filter, 1, Vs({ js_fn(w481, nullptr, 0) })));

V him_3437 = js_fn(w483, Vs({ O(B_3417) }), 1); (void)him_3437;



if (((num(get(opt_3416, W[40], &C[1925])) > (float)(0)))) { (void)js_call(put_3436->v[0], 1, Vs({ ((eq(get(opt_3416, W[40], &C[1926]), N((float)(2)))) ? js_mcall(P_3317, W[44], M_none, 1, Vs({ N(((float)(1) + b458((float)(999999)))) })) : get(opt_3416, W[50], &C[1927])) }));
(void)js_mcall(B_3417->v[0], W[783], M_none, 1, Vs({ idle_3324 }));
(void)js_mcall(B_3417->v[0], W[163], M_none, 1, Vs({ N(0.05f) }));
if (!tru(get(opt_3416, W[463], &C[1928]))) { bset(left_3420, val(1.2f)); } }
if (tru(get(opt_3416, W[947], &C[1929]))) { bset(stands_3422, (((num(get(opt_3416, W[40], &C[1930])) < (float)(0))) ? NUL_() : (tru(get(opt_3416, W[40], &C[1931])) ? b472(B_3417->v[0]) : b467(get(opt_3416, W[948], &C[1932])))));
if (!(moves_3433)) { (void)js_call(tell_3439->v[0], 0, nullptr);
bset(open_3423, val(1)); } }
return js_objlit(KT[337], Vs({ js_fn(w487, Vs({ O(held_3424), O(over_3426), O(was_3425), opt_3416, O(clock_3421), O(stands_3422), O(juggled_3427), O(change_3440), val(moves_3433), O(trip_3429), O(B_3417), O(tell_3439), O(open_3423), O(left_3420), O(tt_3430), O(close_3431), him_3437, O(next_3438), life_3432, O(cam_3418) }), 20), js_fn(w488, Vs({ O(open_3423), O(cam_3418), O(trip_3429), opt_3416, him_3437, O(close_3431), O(B_3417), O(clock_3421), O(was_3425), O(over_3426) }), 10), js_fn(w490, Vs({ O(open_3423) }), 1) }), 3);
return UNDEF;
}
static V w479(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b479((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-stage.js */
static void s491(void) {
alive_3328 = js_fn(w463, nullptr, 0); less_3331 = js_fn(w465, nullptr, 0); jonemo_3335 = js_fn(w467, nullptr, 0); other_3336 = js_fn(w472, nullptr, 0); 
P_3317 = get(js_global("window"), W[641], &C[1887]);
Y_3318 = get(js_global("window"), W[833], &C[1888]);
V_3319 = get(js_global("window"), W[625], &C[1889]);
M_3320 = get(js_global("window"), W[756], &C[1890]);
R_3321 = 180;
V t_3474 = Y_3318; mix_3322 = get(t_3474, W[829], &C[1891]);
any_3323 = js_fn(w458, nullptr, 0);
idle_3324 = js_mcall(M_3320, W[753], M_none, 1, Vs({ S(W[657]) }));
rest_3325 = ({ V t_3476 = js_objlit(nullptr, nullptr, 0); js_assign(t_3476, idle_3324); js_put(t_3476, W[654], N((float)(0))); js_put(t_3476, W[653], js_arr(Vs({ idx(get(idle_3324, W[653], &C[1892]), 0), ({ V t_3477 = js_objlit(nullptr, nullptr, 0); js_assign(t_3477, idx(get(idle_3324, W[653], &C[1893]), 1)); js_put(t_3477, W[203], N(0.5f)); t_3477; }) }), 2)); t_3476; });
again_3326 = js_fn(w459, nullptr, 0);
start_3327 = js_fn(w462, nullptr, 0);

set(js_global("window"), W[944], js_objlit(KT[334], Vs({ start_3327, alive_3328 }), 2), &C[1896]);
BOXES_3329 = js_arr(Vs({ S(W[161]), S(W[320]), S(W[80]), S(W[79]), S(W[324]), S(W[340]), S(W[162]), S(W[326]), S(W[327]), S(W[160]), S(W[331]), S(W[186]), S(W[343]), S(W[335]), S(W[338]), S(W[342]) }), 16);
NOTHING_3330 = js_objlit(KT[335], Vs({ S(W[373]), S(W[609]) }), 2);

set(js_global("window"), W[945], js_fn(w466, nullptr, 0), &C[1898]);
E_3332 = 30;
LINES_3333 = js_arr(Vs({ get(V_3319, W[940], &C[1899]), get(V_3319, W[939], &C[1900]) }), 2);
PAGE_3334 = S(W[286]);


MOVES_S_3337 = 23;
CLOCK_S_3338 = 20;
ALONE_S_3339 = 60;
OPENS_S_3340 = 0.7f;
HOUR_NEAR_3341 = ({ auto t_3482 = js_fn(w477, nullptr, 0); set(js_global("window"), W[946], t_3482, &C[1901]); t_3482; });
HEAD_3342 = (0.8f * (float)(R_3321));
VIEW_3343 = js_arr(Vs({ S(W[463]), N(1.25f) }), 2);
TRIP_S_3344 = 1.4f;
soft_3345 = js_fn(w478, nullptr, 0);
set(js_global("window"), W[954], js_fn(w479, nullptr, 0), &C[1965]);

}
/* beside, avatar-round.js:17 */
static V b503(V *E, V way_3578) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1966]), S(W[40])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[769], &C[1967])); }
return (((num(js_add(E[1].o->v[0], way_3578)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_3578) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1968]), S(W[43])))) { return get(E[3].o->v[0], W[769], &C[1969]); }
float n_3579 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[313], &C[1970])); (void)n_3579;
return js_mcall(E[6].o->v[0], W[637], M_none, 4, Vs({ get(E[3].o->v[0], W[769], &C[1971]), get(js_call(E[5].o->v[0], 0, nullptr), W[312], &C[1972]), S(W[23]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[769], &C[1973]), get(js_call(E[5].o->v[0], 0, nullptr), W[312], &C[1974])), W[308], &C[1975]), way_3578), n_3579)), n_3579)) }));
return UNDEF;
}
static V w503(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b503(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b504(V *E, V av_3580) {
(void)js_mcall(E[0].o->v[0], W[782], M_none, 1, Vs({ av_3580 }));
return UNDEF;
}
static V w504(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b504(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b505(V *E, V way_3581) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1976]), S(W[43])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_3581) }));
return UNDEF; }
V av_3582 = js_call(E[3].o->v[0], 1, Vs({ way_3581 })); (void)av_3582;
if (!tru(av_3582)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1977]), S(W[40])))) { bset(E[4].o, js_add(E[4].o->v[0], way_3581)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_3582 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w505(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b505(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b506(V *E, V i_3583) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_3583 })));
V m_3584 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_3584;
(void)js_call(E[3].o->v[0], 1, Vs({ m_3584 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w506(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b506(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b508(V *E, V i_3586, V a_3587) {
V was_3588 = get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1978]); (void)was_3588;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_3586, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_3587) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[45], &C[1979]), W[247], M_includes, 1, Vs({ a_3587 })))) ? a_3587 : S(W[23])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, NUL_());
bset(E[8].o, NUL_());
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1980]), S(W[43])))) { if ((!eq(was_3588, S(W[43])))) { (void)js_call(E[9].o->v[0], 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ E[11].o->v[0] })) })); } } else { if ((eq(was_3588, S(W[43])))) { (void)js_mcall(E[12].o->v[0], W[783], M_none, 1, Vs({ E[13].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[1981]), S(W[40])))) { bset(E[14].o, js_arr(Vs({ get(E[12].o->v[0], W[769], &C[1982]) }), 1));
bset(E[15].o, val(0)); }
(void)js_call(E[16].o->v[0], 0, nullptr);
return UNDEF;
}
static V w508(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b508(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b510(V p_3590) {
return (eq(get(p_3590, W[312], &C[1984]), S(W[197])));
}
static V w510(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b510((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b511(V *E) {
return js_objlit(KT[338], Vs({ E[0].o->v[0] }), 1);
}
static V w511(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b511(E)); }
/* anyone, avatar-round.js:31 */
static V b509(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_3589 = js_mcall(E[1].o->v[0], W[44], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_3589;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[627], &C[1983]), W[955], M_findIndex, 1, Vs({ js_fn(w510, nullptr, 0) }))));
bset(E[3].o, S(W[23]));
bset(E[4].o, E[2].o->v[0]);
bset(E[5].o, val(0));
bset(E[6].o, NUL_());
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_3589 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_3589 }));
bset(E[11].o, get(E[12].o->v[0], W[74], &C[1985]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[783], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[753], M_none, 1, Vs({ S(W[108]) })), js_fn(w511, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w509(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b509(E)); }
/* to, avatar-round.js:37 */
static V b512(V *E, V i_3591) {
bset(E[0].o, js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(i_3591))), N((float)(0)), E[2].o->v[0] })));
return UNDEF;
}
static V w512(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b512(E, (n > 0 ? A[0] : UNDEF))); }
/* roll, avatar-round.js:38 */
static V b513(V *E, V p_3592) {
bset(E[0].o, p_3592);
V i_3593 = js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(p_3592))), N((float)(0)), E[2].o->v[0] })); (void)i_3593;
if ((!eq(i_3593, E[3].o->v[0]))) { (void)js_call(E[4].o->v[0], 1, Vs({ i_3593 })); }
return UNDEF;
}
static V w513(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b513(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:39 */
static float b515(V *E, V s_3595) {
return (num(get(js_mcall(E[0].o->v[0], W[235], M_measureText, 1, Vs({ get(s_3595, W[459], &C[1988]) })), W[236], &C[1989])) / num(E[1]));
}
static V w515(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b515(E, (n > 0 ? A[0] : UNDEF))); }
/* widths, avatar-round.js:39 */
static V b514(V *E) {
float px_3594 = (num(get(E[0].o->v[0], W[54], &C[1986])) * num(E[1].o->v[0])); (void)px_3594;
set(E[2].o->v[0], W[234], js_add(js_add(js_add(S(W[956]), px_3594), S(W[957])), E[3].o->v[0]), &C[1987]);
bset(E[4].o, js_mcall(E[5].o->v[0], W[248], M_map, 1, Vs({ js_fn(w515, Vs({ O(E[2].o), val(px_3594) }), 2) })));
return UNDEF;
}
static V w514(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b514(E)); }
/* settle, avatar-round.js:45 */
static V b523(V *E) {
if (tru(E[0].o->v[0])) { V w_3598 = get(E[0].o->v[0], W[788], &C[1990]); (void)w_3598;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_3598)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_3598 })); } }
return UNDEF;
}
static V w523(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b523(E)); }
/* press, avatar-round.js:46 */
static V b524(V *E, V p_3599) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
bset(E[3].o, js_objlit(KT[339], Vs({ p_3599, p_3599, E[4].o->v[0], E[5].o->v[0], NUL_(), js_arr(Vs({ ({ V t_3740 = js_arr(nullptr, 0); js_push(t_3740, E[4].o->v[0]); js_push_all(t_3740, p_3599); t_3740; }) }), 1), (((tru(js_call(E[6].o->v[0], 0, nullptr)) && (!eq(E[7].o->v[0], S(W[23])))) && !tru(js_call(E[8].o->v[0], 0, nullptr))) ? idx(idx(get(E[9].o->v[0], W[769], &C[1991]), get(js_call(E[10].o->v[0], 0, nullptr), W[312], &C[1992])), E[7].o->v[0]) : N((float)(0))), ((tru(js_call(E[6].o->v[0], 0, nullptr)) && tru(js_call(E[8].o->v[0], 0, nullptr))) ? idx(idx(get(E[9].o->v[0], W[769], &C[1993]), get(js_call(E[10].o->v[0], 0, nullptr), W[312], &C[1994])), js_call(E[11].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 9));
(void)js_call(E[12].o->v[0], 1, Vs({ p_3599 }));
return UNDEF;
}
static V w524(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b524(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:47 */
static V b525(V *E, V p_3600) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_3600 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_3601 = E[1].o->v[0]; (void)d_3601;
float dx_3602 = (num(idx(p_3600, 0)) - num(idx(get(d_3601, W[656], &C[1995]), 0))); (void)dx_3602;
float dy_3603 = (num(idx(p_3600, 1)) - num(idx(get(d_3601, W[656], &C[1996]), 1))); (void)dy_3603;
set(d_3601, W[958], p_3600, &C[1997]);
(void)js_mcall(get(d_3601, W[961], &C[1998]), W[221], M_push, 1, Vs({ ({ V t_3741 = js_arr(nullptr, 0); js_push(t_3741, E[2].o->v[0]); js_push_all(t_3741, p_3600); t_3741; }) }));
if (((js_len(get(d_3601, W[961], &C[1999])) > (float)(6)))) { (void)js_mcall(get(d_3601, W[961], &C[2000]), W[964], M_shift, 0, nullptr); }
if (tru(get(d_3601, W[771], &C[2001]))) { (void)js_mcall(E[3].o->v[0], W[795], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_3600 })) }));
return UNDEF; }
if (!tru(get(d_3601, W[960], &C[2002]))) { if (((hyp(dx_3602, dy_3603) < (float)(9)))) { return UNDEF; }
set(d_3601, W[960], (((fabsf(dx_3602) > fabsf(dy_3603))) ? S(W[278]) : S(W[81])), &C[2003]); }
if ((eq(get(d_3601, W[960], &C[2004]), S(W[278])))) { if (!tru(E[5].o->v[0])) { return UNDEF; }
float n_3604 = (num(get(d_3601, W[959], &C[2005])) - (dx_3602 / num(js_call(E[6].o->v[0], 1, Vs({ js_call(E[7].o->v[0], 3, Vs({ N(floorf(num(js_add(get(d_3601, W[959], &C[2006]), (((dx_3602 < (float)(0))) ? (float)(0) : (-0.01f)))))), N((float)(0)), N((num(E[8].o->v[0]) - (float)(1))) })) }))))); (void)n_3604;
(void)js_call(E[9].o->v[0], 1, Vs({ (((n_3604 < (float)(0))) ? N((n_3604 * 0.3f)) : (((n_3604 > num(E[8].o->v[0]))) ? js_add(E[8].o->v[0], ((n_3604 - num(E[8].o->v[0])) * 0.3f)) : N(n_3604))) }));
return UNDEF; }
{ if ((eq(E[10].o->v[0], S(W[23])))) { int w_3605 = (((dy_3603 < (float)(0))) ? 1 : (-1)); (void)w_3605;
V ok_3606 = js_call(E[11].o->v[0], 1, Vs({ N((float)(w_3605)) })); (void)ok_3606;
bset(E[12].o, val((tru(ok_3606) ? dy_3603 : (dy_3603 * 0.25f))));
if (((((!eq(get(js_call(E[13].o->v[0], 0, nullptr), W[312], &C[2007]), S(W[43]))) && tru(ok_3606)) && !tru(js_call(E[14].o->v[0], 0, nullptr))) && (!tru(E[15].o->v[0]) || (!eq(get(E[15].o->v[0], W[87], &C[2008]), N((float)(w_3605))))))) { bset(E[15].o, js_objlit(KT[340], Vs({ N((float)(w_3605)), js_mcall(E[16].o->v[0], W[821], M_none, 2, Vs({ E[3].o->v[0], ok_3606 })) }), 2)); }
if (((tru(js_call(E[14].o->v[0], 0, nullptr)) && tru(ok_3606)) && (!tru(E[15].o->v[0]) || (!eq(get(E[15].o->v[0], W[87], &C[2009]), N((float)(w_3605))))))) { bset(E[15].o, js_objlit(KT[340], Vs({ N((float)(w_3605)), js_mcall(E[16].o->v[0], W[821], M_none, 2, Vs({ E[3].o->v[0], ok_3606 })) }), 2)); }
if (!tru(ok_3606)) { bset(E[15].o, NUL_()); } } else { if (tru(js_call(E[17].o->v[0], 0, nullptr))) { float n_3607 = js_len(js_call(E[18].o->v[0], 0, nullptr)); (void)n_3607;
V f_3608 = js_call(E[7].o->v[0], 3, Vs({ N((num(get(d_3601, W[963], &C[2010])) - (dy_3603 / num(E[19].o->v[0])))), N((float)(0)), N((n_3607 - (float)(1))) })); (void)f_3608;
float i_3609 = rnd(num(f_3608)); (void)i_3609;
bset(E[20].o, val((num(f_3608) - i_3609)));
if ((!eq(N(i_3609), idx(idx(get(E[3].o->v[0], W[769], &C[2011]), get(js_call(E[21].o->v[0], 0, nullptr), W[312], &C[2012])), js_call(E[22].o->v[0], 0, nullptr))))) { (void)js_call(E[23].o->v[0], 1, Vs({ js_mcall(E[24].o->v[0], W[637], M_none, 4, Vs({ get(E[3].o->v[0], W[769], &C[2013]), get(js_call(E[21].o->v[0], 0, nullptr), W[312], &C[2014]), E[10].o->v[0], N(i_3609) })) }));
(void)js_call(E[25].o->v[0], 0, nullptr); } } else { V v_3610 = js_call(E[7].o->v[0], 1, Vs({ N((num(get(d_3601, W[962], &C[2015])) - (dy_3603 / num(E[26].o->v[0])))) })); (void)v_3610;
(void)js_call(E[23].o->v[0], 1, Vs({ js_mcall(E[24].o->v[0], W[637], M_none, 4, Vs({ get(E[3].o->v[0], W[769], &C[2016]), get(js_call(E[21].o->v[0], 0, nullptr), W[312], &C[2017]), E[10].o->v[0], N((rnd((num(v_3610) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[25].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w525(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b525(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:55 */
static V b526(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
if ((eq(get(js_call(E[1].o->v[0], 0, nullptr), W[312], &C[2018]), S(W[43])))) { bset(E[2].o, val(0)); }
V d_3611 = E[0].o->v[0]; (void)d_3611;
V p_3612 = get(d_3611, W[958], &C[2019]); (void)p_3612;
V a_3613 = idx(get(d_3611, W[961], &C[2020]), 0); (void)a_3613;
V z_3614 = idx(get(d_3611, W[961], &C[2021]), (js_len(get(d_3611, W[961], &C[2022])) - (float)(1))); (void)z_3614;
float dt_3615 = mx((float)(16), (num(idx(z_3614, 0)) - num(idx(a_3613, 0)))); (void)dt_3615;
float vx_3616 = ((num(idx(z_3614, 1)) - num(idx(a_3613, 1))) / dt_3615); (void)vx_3616;
float vy_3617 = ((num(idx(z_3614, 2)) - num(idx(a_3613, 2))) / dt_3615); (void)vy_3617;
float dx_3618 = (num(idx(p_3612, 0)) - num(idx(get(d_3611, W[656], &C[2023]), 0))); (void)dx_3618;
float dy_3619 = (num(idx(p_3612, 1)) - num(idx(get(d_3611, W[656], &C[2024]), 1))); (void)dy_3619;
bset(E[0].o, NUL_());
if (tru(get(d_3611, W[771], &C[2025]))) { { V l_3742 = get(E[3].o->v[0], W[296], &C[2026]); if (l_3742.t != T_OBJ || l_3742.o->kind != K_ARR) js_bad("for of"); else for (int i_3743 = 0; i_3743 < l_3742.o->n; i_3743++) { V v_3622 = l_3742.o->v[i_3743]; (void)v_3622; { ({ V t_3745 = v_3622; auto t_3746 = 0; auto t_3747 = js_add(idx(t_3745, t_3746), (num(js_call(E[4].o->v[0], 3, Vs({ N(((vx_3616 * (float)(1000)) / num(get(E[5].o->v[0], W[930], &C[2027])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_3745, t_3746, t_3747); (void)0; });
({ V t_3748 = v_3622; auto t_3749 = 1; auto t_3750 = js_add(idx(t_3748, t_3749), (num(js_call(E[4].o->v[0], 3, Vs({ N((((-vy_3617) * (float)(1000)) / num(get(E[5].o->v[0], W[930], &C[2028])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_3748, t_3749, t_3750); (void)0; }); } } }
(void)js_mcall(E[3].o->v[0], W[796], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_3611, W[960], &C[2029]))) { return js_call(E[6].o->v[0], 1, Vs({ p_3612 })); }
if ((eq(get(d_3611, W[960], &C[2030]), S(W[278])))) { V n_3623 = (((fabsf(vx_3616) > 0.3f)) ? N((num(E[7].o->v[0]) - ((vx_3616 * (float)(160)) / num(js_call(E[8].o->v[0], 1, Vs({ js_call(E[4].o->v[0], 3, Vs({ E[9].o->v[0], N((float)(0)), N((num(E[10].o->v[0]) - (float)(1))) })) })))))) : E[7].o->v[0]); (void)n_3623;
(void)js_call(E[11].o->v[0], 1, Vs({ ((((rnd(num(n_3623)) == rnd(num(get(d_3611, W[959], &C[2031]))))) && ((fabsf(vx_3616) > 0.3f))) ? N((num(get(d_3611, W[959], &C[2032])) - sgn(vx_3616))) : n_3623) }));
return UNDEF; }
if ((!eq(E[12].o->v[0], S(W[23])))) { bset(E[13].o, val(0));
return UNDEF; }
int w_3620 = (((num(E[14].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_3620;
V yes_3621 = ({ auto t_3751 = B(((((fabsf(dy_3619) > (0.3f * num(E[15].o->v[0])))) || ((fabsf(vy_3617) > 0.4f))) && ((sgn(({ auto t_3752 = vy_3617; tru(t_3752) ? t_3752 : dy_3619; })) == sgn(dy_3619))))); tru(t_3751) ? js_call(E[16].o->v[0], 1, Vs({ N((float)(w_3620)) })) : t_3751; }); (void)yes_3621;
bset(E[17].o, js_objlit(KT[341], Vs({ N((float)((tru(yes_3621) ? w_3620 : 0))), N((tru(yes_3621) ? ((float)((-w_3620)) * num(js_call(E[18].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w526(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b526(E)); }
/* a function, avatar-round.js:70 */
static V b529(V *E) {
return js_objlit(KT[338], Vs({ E[0].o->v[0] }), 1);
}
static V w529(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b529(E)); }
/* tap, avatar-round.js:62 */
static V b528(V *E, V p_3626) {
if ((((fabsf((num(idx(p_3626, 0)) - (num(idx(get(E[0].o->v[0], W[44], &C[2033]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[73], &C[2034])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_3626, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[44], &C[2035]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[73], &C[2036])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
{ V l_3753 = E[3].o->v[0]; if (l_3753.t != T_OBJ || l_3753.o->kind != K_ARR) js_bad("for of"); else for (int i_3754 = 0; i_3754 < l_3753.o->n; i_3754++) { V w_3628 = l_3753.o->v[i_3754]; (void)w_3628; { if ((((fabsf((num(idx(p_3626, 0)) - num(get(w_3628, W[278], &C[2037])))) < ((num(get(w_3628, W[87], &C[2038])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_3626, 1)) - num(get(w_3628, W[81], &C[2039])))) < (float)(22))))) { bset(E[4].o, get(w_3628, W[835], &C[2040]));
bset(E[5].o, val(0));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((hyp(num(idx(p_3626, 0)), (num(idx(p_3626, 1)) - (num(get(E[0].o->v[0], W[61], &C[2041])) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[60], &C[2042])) * num(E[1].o->v[0]))))) { if (tru(E[7].o->v[0])) { V x_3629 = idx(p_3626, 0); (void)x_3629;
V i_3630 = E[8].o->v[0]; (void)i_3630;
while ((((num(x_3629) > ((((num(idx(E[7].o->v[0], i_3630)) / (float)(2)) * num(get(E[0].o->v[0], W[54], &C[2043]))) + (num(get(E[0].o->v[0], W[57], &C[2044])) / (float)(2))) * num(E[1].o->v[0])))) && ((num(i_3630) < num(E[9].o->v[0]))))) { x_3629 = val((num(x_3629) - num(js_call(E[10].o->v[0], 1, Vs({ i_3630 })))));
(void)({ float t_3756 = num(i_3630); i_3630 = val((t_3756 + 1)); t_3756; }); }
while ((((num(x_3629) < ((-(((num(idx(E[7].o->v[0], i_3630)) / (float)(2)) * num(get(E[0].o->v[0], W[54], &C[2045]))) + (num(get(E[0].o->v[0], W[57], &C[2046])) / (float)(2)))) * num(E[1].o->v[0])))) && ((num(i_3630) > (float)(0))))) { (void)({ float t_3757 = num(i_3630); i_3630 = val((t_3757 + -1)); t_3757; });
x_3629 = js_add(x_3629, js_call(E[10].o->v[0], 1, Vs({ i_3630 }))); }
(void)js_call(E[11].o->v[0], 1, Vs({ i_3630 })); }
return UNDEF; }
if (((((tru(js_call(E[12].o->v[0], 0, nullptr)) && (!eq(E[4].o->v[0], S(W[23])))) && ((fabsf((num(idx(p_3626, 0)) - (num(get(E[0].o->v[0], W[66], &C[2047])) * num(E[1].o->v[0])))) < (0.16f * num(E[1].o->v[0]))))) && ((num(idx(p_3626, 1)) > ((num(idx(get(E[0].o->v[0], W[67], &C[2048]), 0)) - 0.12f) * num(E[1].o->v[0]))))) && ((num(idx(p_3626, 1)) < (num(js_add(idx(get(E[0].o->v[0], W[67], &C[2049]), 1), 0.12f)) * num(E[1].o->v[0])))))) { if (!tru(js_call(E[13].o->v[0], 0, nullptr))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[637], M_none, 4, Vs({ get(E[16].o->v[0], W[769], &C[2050]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2051]), E[4].o->v[0], N((rnd((num(js_call(E[18].o->v[0], 1, Vs({ N((((num(idx(get(E[0].o->v[0], W[67], &C[2052]), 1)) * num(E[1].o->v[0])) - num(idx(p_3626, 1))) / num(E[19].o->v[0]))) }))) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; }
V i_3631 = js_add(idx(idx(get(E[16].o->v[0], W[769], &C[2053]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2054])), js_call(E[20].o->v[0], 0, nullptr)), rnd(((num(idx(p_3626, 1)) - ((num(js_add(idx(get(E[0].o->v[0], W[67], &C[2055]), 0), idx(get(E[0].o->v[0], W[67], &C[2056]), 1))) / (float)(2)) * num(E[1].o->v[0]))) / num(E[21].o->v[0])))); (void)i_3631;
if ((((num(i_3631) >= (float)(0))) && ((num(i_3631) < js_len(js_call(E[22].o->v[0], 0, nullptr)))))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[637], M_none, 4, Vs({ get(E[16].o->v[0], W[769], &C[2057]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2058]), E[4].o->v[0], i_3631 })) }));
(void)js_call(E[6].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[23].o->v[0], 0, nullptr), W[312], &C[2059]), S(W[43])))) { (void)js_call(E[24].o->v[0], 1, Vs({ js_call(E[25].o->v[0], 1, Vs({ E[26].o->v[0] })) }));
return UNDEF; }
V m_3627 = idx(js_arr(Vs({ S(W[677]), S(W[108]), S(W[691]) }), 3), floorf((js_random() * (float)(3)))); (void)m_3627;
(void)js_mcall(E[16].o->v[0], W[783], M_none, 2, Vs({ js_mcall(E[27].o->v[0], W[753], M_none, 1, Vs({ m_3627 })), js_fn(w529, Vs({ O(E[28].o) }), 1) }));
return UNDEF;
}
static V w528(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b528(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:72 */
static V b530(V *E, V k_3632) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_3632, S(W[966]))) || (eq(k_3632, S(W[967]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(((eq(E[2].o->v[0], NUL_())) ? E[3].o->v[0] : E[2].o->v[0]), (float)(((eq(k_3632, S(W[967]))) ? 1 : (-1)))) })); }
int w_3633 = ((eq(k_3632, S(W[968]))) ? 1 : (-1)); (void)w_3633;
if ((eq(E[4].o->v[0], S(W[23])))) { V ok_3634 = js_call(E[5].o->v[0], 1, Vs({ N((float)(w_3633)) })); (void)ok_3634;
if (!tru(ok_3634)) { return UNDEF; }
if ((eq(get(js_call(E[6].o->v[0], 0, nullptr), W[312], &C[2060]), S(W[43])))) { return js_call(E[7].o->v[0], 1, Vs({ N((float)(w_3633)) })); }
bset(E[8].o, js_objlit(KT[340], Vs({ N((float)(w_3633)), js_mcall(E[9].o->v[0], W[821], M_none, 2, Vs({ E[10].o->v[0], ok_3634 })) }), 2));
bset(E[11].o, val((-w_3633)));
bset(E[12].o, js_objlit(KT[341], Vs({ N((float)(w_3633)), N(((float)((-w_3633)) * num(js_call(E[13].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[14].o->v[0], 0, nullptr))) { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[637], M_none, 4, Vs({ get(E[10].o->v[0], W[769], &C[2061]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2062]), E[4].o->v[0], js_call(E[18].o->v[0], 3, Vs({ js_add(idx(idx(get(E[10].o->v[0], W[769], &C[2063]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2064])), js_call(E[19].o->v[0], 0, nullptr)), (float)(w_3633)), N((float)(0)), N((js_len(js_call(E[20].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[637], M_none, 4, Vs({ get(E[10].o->v[0], W[769], &C[2065]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2066]), E[4].o->v[0], js_call(E[18].o->v[0], 1, Vs({ N((num(idx(idx(get(E[10].o->v[0], W[769], &C[2067]), get(js_call(E[17].o->v[0], 0, nullptr), W[312], &C[2068])), E[4].o->v[0])) - ((float)(w_3633) * 0.06f))) })) })) })); } }
(void)js_call(E[21].o->v[0], 0, nullptr);
return UNDEF;
}
static V w530(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b530(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:75 */
static V b531(V *E, V t_3635, V x_3636, V y_3637, V px_3638, V weight_3639, V c_3640, V a_3641) {
if (a_3641.t == T_UNDEF) a_3641 = N((float)(1)); set(E[0].o->v[0], W[228], a_3641, &C[2069]);
set(E[0].o->v[0], W[234], js_add(js_add(js_add(js_add(weight_3639, S(W[969])), px_3638), S(W[957])), E[1].o->v[0]), &C[2070]);
set(E[0].o->v[0], W[240], S(W[246]), &C[2071]);
set(E[0].o->v[0], W[242], S(W[241]), &C[2072]);
set(E[0].o->v[0], W[215], c_3640, &C[2073]);
(void)js_mcall(E[0].o->v[0], W[243], M_fillText, 3, Vs({ t_3635, x_3636, y_3637 }));
set(E[0].o->v[0], W[228], val(1), &C[2074]);
return UNDEF;
}
static V w531(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b531(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:77 */
static V b534(V *E) {
V held_3645 = ({ auto t_3758 = ({ auto t_3759 = E[0].o->v[0]; tru(t_3759) ? get(E[0].o->v[0], W[771], &C[2075]) : t_3759; }); tru(t_3758) ? t_3758 : get(E[1].o->v[0], W[676], &C[2076]); }); (void)held_3645;
V all_3646 = ({ auto t_3760 = ({ auto t_3761 = held_3645; tru(t_3761) ? t_3761 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_3760) ? t_3760 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[460], &C[2077]), 0), S(W[457]))); }); (void)all_3646;
if (tru(all_3646)) { V tools_3648 = ({ auto t_3762 = ({ auto t_3763 = js_call(E[4].o->v[0], 0, nullptr); tru(t_3763) ? B((!tru(held_3645))) : t_3763; }); tru(t_3762) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_3762; }); (void)tools_3648;
bool who_3649 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[312], &C[2078]), S(W[40]))) && !tru(held_3645)); (void)who_3649;
float r_3650 = ((tru(tools_3648) ? 0.64f : ((who_3649) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_3650;
return js_mcall(E[6].o->v[0], W[936], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[457]) }), 1), N(r_3650), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_3648) ? (-0.03f) : ((who_3649) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_3645) ? 0 : 1))) })); }
V c_3647 = js_mcall(E[6].o->v[0], W[936], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[460], &C[2079]), E[5].o->v[0], E[5].o->v[0], N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_3647;
if ((!eq(E[7].o->v[0], S(W[23])))) { ({ V t_3764 = c_3647;  auto t_3766 = (num(get(t_3764, W[81], &C[2080])) - (0.1f * num(E[5].o->v[0]))); set(t_3764, W[81], val(t_3766), &C[2080]); (void)0; }); }
return c_3647;
return UNDEF;
}
static V w534(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b534(E)); }
/* step, avatar-round.js:81 */
static V b535(V *E, V dt_3651) {
set(E[0].o->v[0], W[802], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[312], &C[2081]), S(W[343]))), &C[2082]);
dt_3651 = val(mn(0.05f, num(dt_3651)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_3651) * (float)(1000))));
bset(E[3].o, js_add(E[3].o->v[0], dt_3651));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_3651)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - (num(dt_3651) * 1.6f)))));
if (((((tru(E[6].o->v[0]) && !tru(get(E[6].o->v[0], W[960], &C[2083]))) && !tru(get(E[6].o->v[0], W[771], &C[2084]))) && (((num(E[2].o->v[0]) - num(get(E[6].o->v[0], W[203], &C[2085]))) > num(get(E[7].o->v[0], W[69], &C[2086]))))) && ((num(idx(get(E[6].o->v[0], W[656], &C[2087]), 1)) < (num(get(E[7].o->v[0], W[70], &C[2088])) * num(E[8].o->v[0])))))) { set(E[6].o->v[0], W[771], val(true), &C[2089]);
(void)js_mcall(E[0].o->v[0], W[794], M_none, 1, Vs({ js_call(E[9].o->v[0], 1, Vs({ get(E[6].o->v[0], W[958], &C[2090]) })) }));
(void)js_mcall(E[0].o->v[0], W[795], M_none, 1, Vs({ js_call(E[9].o->v[0], 1, Vs({ get(E[6].o->v[0], W[958], &C[2091]) })) }));
if (tru(get(js_global("navigator"), W[970], &C[2092]))) { { (void)js_mcall(js_global("navigator"), W[970], M_none, 1, Vs({ N((float)(8)) })); } } }
if ((!eq(E[10].o->v[0], NUL_()))) { V n_3655 = js_add(js_add(E[11].o->v[0], ((num(E[10].o->v[0]) - num(E[11].o->v[0])) * mn((float)(1), (num(dt_3651) * (float)(11))))), (sgn((num(E[10].o->v[0]) - num(E[11].o->v[0]))) * mn(fabsf((num(E[10].o->v[0]) - num(E[11].o->v[0]))), (num(dt_3651) * 0.6f)))); (void)n_3655;
if (((fabsf((num(E[10].o->v[0]) - num(n_3655))) < 0.01f))) { V i_3656 = E[10].o->v[0]; (void)i_3656;
bset(E[10].o, NUL_());
(void)js_call(E[12].o->v[0], 1, Vs({ i_3656 })); } else { (void)js_call(E[12].o->v[0], 1, Vs({ n_3655 })); } }
if (tru(E[13].o->v[0])) { bset(E[14].o, js_add(E[14].o->v[0], (((num(get(E[13].o->v[0], W[965], &C[2093])) - num(E[14].o->v[0])) * mn((float)(1), (num(dt_3651) * (float)(15)))) + (sgn((num(get(E[13].o->v[0], W[965], &C[2094])) - num(E[14].o->v[0]))) * mn(fabsf((num(get(E[13].o->v[0], W[965], &C[2095])) - num(E[14].o->v[0]))), (num(dt_3651) * (float)(260)))))));
if (((fabsf((num(get(E[13].o->v[0], W[965], &C[2096])) - num(E[14].o->v[0]))) < (float)(3)))) { (void)js_call(E[15].o->v[0], 0, nullptr); } }
bool still_3652 = ((!!tru(E[13].o->v[0]) || (!eq(E[10].o->v[0], NUL_()))) || !!(((tru(E[6].o->v[0]) && !tru(get(E[6].o->v[0], W[771], &C[2097]))) && tru(get(E[6].o->v[0], W[960], &C[2098]))) && ((eq(get(E[6].o->v[0], W[960], &C[2099]), S(W[278]))) || (eq(E[16].o->v[0], S(W[23])))))); (void)still_3652;
if (!(still_3652)) { (void)js_mcall(E[0].o->v[0], W[163], M_none, 1, Vs({ dt_3651 })); }
if ((tru(E[17].o->v[0]) && (!(still_3652) || !tru(get(E[17].o->v[0], W[971], &C[2100]))))) { (void)js_mcall(get(E[17].o->v[0], W[931], &C[2101]), W[163], M_none, 0, nullptr);
set(E[17].o->v[0], W[971], val(true), &C[2102]); }
(void)js_mcall(E[18].o->v[0], W[163], M_none, 3, Vs({ E[0].o->v[0], dt_3651, (tru(E[6].o->v[0]) ? E[19].o->v[0] : NUL_()) }));
if (tru(E[17].o->v[0])) { set(get(E[17].o->v[0], W[931], &C[2104]), W[884], get(E[0].o->v[0], W[884], &C[2103]), &C[2105]);
set(get(E[17].o->v[0], W[931], &C[2107]), W[105], get(E[0].o->v[0], W[105], &C[2106]), &C[2108]);
set(get(E[17].o->v[0], W[931], &C[2110]), W[197], get(E[0].o->v[0], W[197], &C[2109]), &C[2111]); }
if (((still_3652) && tru(E[20].o->v[0]))) { return UNDEF; }
V to_3653 = js_call(E[21].o->v[0], 0, nullptr); (void)to_3653;
float k_3654 = mn((float)(1), (num(dt_3651) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[7].o->v[0], W[74], &C[2112]), 1.5f))))) || (!eq(idx(E[22].o->v[0], 0), get(E[0].o->v[0], W[769], &C[2113])))) ? 9 : 4)))); (void)k_3654;
if (!tru(E[20].o->v[0])) { bset(E[20].o, ({ V t_3767 = js_objlit(nullptr, nullptr, 0); js_assign(t_3767, to_3653); t_3767; })); } else { set(E[20].o->v[0], W[930], val(expf(num(js_call(E[23].o->v[0], 3, Vs({ N(logf(num(get(E[20].o->v[0], W[930], &C[2114])))), N(logf(num(get(to_3653, W[930], &C[2115])))), N(k_3654) }))))), &C[2116]);
set(E[20].o->v[0], W[278], js_call(E[23].o->v[0], 3, Vs({ get(E[20].o->v[0], W[278], &C[2117]), get(to_3653, W[278], &C[2118]), N(k_3654) })), &C[2119]);
set(E[20].o->v[0], W[81], js_call(E[23].o->v[0], 3, Vs({ get(E[20].o->v[0], W[81], &C[2120]), get(to_3653, W[81], &C[2121]), N(k_3654) })), &C[2122]); }
return UNDEF;
}
static V w535(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b535(E, (n > 0 ? A[0] : UNDEF))); }
/* ring, avatar-round.js:97 */
static V b537(V *E, V r_3678, V w_3679, V c_3680) {
(void)js_mcall(E[0].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[0].o->v[0], W[209], M_arc, 5, Vs({ E[1].o->v[0], E[2], r_3678, N(0.3f), N((3.14159265f - 0.3f)) }));
set(E[0].o->v[0], W[214], w_3679, &C[2133]);
set(E[0].o->v[0], W[216], c_3680, &C[2134]);
(void)js_mcall(E[0].o->v[0], W[218], M_stroke, 0, nullptr);
return UNDEF;
}
static V w537(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b537(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sq, avatar-round.js:97 */
static float b538(float v_3681) {
return (v_3681 * v_3681);
}
static V w538(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b538((n > 0 ? num(A[0]) : NAN))); }
/* half, avatar-round.js:101 */
static float b539(V *E, V i_3684, V big_3685) {
return (((num(idx(E[0].o->v[0], i_3684)) * num(js_call(E[1].o->v[0], 3, Vs({ get(E[2].o->v[0], W[55], &C[2142]), get(E[2].o->v[0], W[54], &C[2143]), big_3685 })))) / (float)(2)) * num(E[3].o->v[0]));
}
static V w539(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b539(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, avatar-round.js:101 */
static V b540(V *E, float i_3686) {
return js_call(E[0].o->v[0], 1, Vs({ N(((float)(1) - fabsf((i_3686 - num(E[1].o->v[0]))))) }));
}
static V w540(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b540(E, (n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-round.js:101 */
static V b541(V *E, V i_3687, V x_3688) {
return js_call(E[0].o->v[0], 7, Vs({ get(idx(E[1].o->v[0], i_3687), W[459], &C[2144]), js_add(E[2].o->v[0], x_3688), js_add(js_add(E[2].o->v[0], (num(get(E[3].o->v[0], W[53], &C[2145])) * num(E[2].o->v[0]))), num(E[4])), N((num(js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[55], &C[2146]), get(E[3].o->v[0], W[54], &C[2147]), js_call(E[6], 1, Vs({ i_3687 })) }))) * num(E[2].o->v[0]))), N((float)(600)), E[7].o->v[0], js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[56], &C[2148]), N((float)(1)), js_call(E[6], 1, Vs({ i_3687 })) })) }));
}
static V w541(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b541(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b542(V *E, V n_3711) {
return js_objlit(KT[343], Vs({ n_3711, ({ auto t_3772 = ({ auto t_3773 = B(eq(n_3711, S(W[30]))); tru(t_3773) ? get(js_call(E[0].o->v[0], 0, nullptr), W[461], &C[2162]) : t_3773; }); tru(t_3772) ? t_3772 : idx(get(E[1].o->v[0], W[629], &C[2163]), n_3711); }) }), 2);
}
static V w542(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b542(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b543(V *E, V l_3712) {
return js_add(get(js_mcall(E[0].o->v[0], W[235], M_measureText, 1, Vs({ get(l_3712, W[203], &C[2166]) })), W[236], &C[2167]), (0.12f * num(E[1].o->v[0])));
}
static V w543(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b543(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b544(V s_3713, V v_3714) {
return js_add(s_3713, v_3714);
}
static V w544(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b544((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b545(V *E, float v_3715, V i_3716) {
setidx(E[0], i_3716, val((v_3715 * num(E[1]))));
return UNDEF;
}
static V w545(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b545(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:108 */
static V b546(V *E, V l_3717, V i_3718) {
V mid_3719 = js_add(E[0].o->v[0], (num(idx(E[1], i_3718)) / (float)(2))); (void)mid_3719;
bool on_3720 = eq(get(l_3717, W[835], &C[2169]), E[2].o->v[0]); (void)on_3720;
if ((on_3720)) { (void)js_mcall(E[3].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[238], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[64], &C[2170])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3718), N((num(get(E[6].o->v[0], W[64], &C[2171])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[64], &C[2172])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[215], S(W[976]), &C[2173]);
(void)js_mcall(E[3].o->v[0], W[167], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[238], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[64], &C[2174])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3718), N((num(get(E[6].o->v[0], W[64], &C[2175])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[64], &C[2176])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[215], S(W[975]), &C[2177]);
(void)js_mcall(E[3].o->v[0], W[167], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_3717, W[203], &C[2178]), js_add(E[4].o->v[0], mid_3719), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_3720) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[221], M_push, 1, Vs({ js_objlit(KT[344], Vs({ get(l_3717, W[835], &C[2179]), mid_3719, N(num(E[5])), idx(E[1], i_3718) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_3718), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w546(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b546(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:91 */
static V b536(V *E, V ctx_3657) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_3657);
(void)js_mcall(E[2].o->v[0], W[210], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[227], M_clip, 0, nullptr);
set(E[2].o->v[0], W[215], E[4].o->v[0], &C[2123]);
(void)js_mcall(E[2].o->v[0], W[229], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
if (!tru(E[5].o->v[0])) { (void)js_call(E[6].o->v[0], 0, nullptr); }
V c_3658 = E[0].o->v[0]; (void)c_3658;
bool moves_3659 = eq(get(js_call(E[7].o->v[0], 0, nullptr), W[312], &C[2124]), S(W[43])); (void)moves_3659;
if (((tru(E[8].o->v[0]) && tru(js_call(E[9].o->v[0], 0, nullptr))) && tru(E[10].o->v[0]))) { (void)js_mcall(E[11].o->v[0], W[255], M_none, 3, Vs({ E[2].o->v[0], E[12].o->v[0], ({ V t_3768 = js_objlit(nullptr, nullptr, 0); js_assign(t_3768, c_3658); js_put(t_3768, W[81], js_add(get(c_3658, W[81], &C[2125]), E[8].o->v[0])); t_3768; }) }));
(void)js_mcall(E[11].o->v[0], W[255], M_none, 3, Vs({ E[2].o->v[0], get(E[10].o->v[0], W[931], &C[2126]), ({ V t_3769 = js_objlit(nullptr, nullptr, 0); js_assign(t_3769, c_3658); js_put(t_3769, W[81], N((num(js_add(get(c_3658, W[81], &C[2127]), E[8].o->v[0])) - (sgn(num(E[8].o->v[0])) * num(js_call(E[13].o->v[0], 0, nullptr)))))); t_3769; }) })); } else { (void)js_mcall(E[11].o->v[0], W[255], M_none, 4, Vs({ E[2].o->v[0], E[12].o->v[0], c_3658, (((tru(E[8].o->v[0]) && tru(E[10].o->v[0])) && !(moves_3659)) ? js_objlit(KT[342], Vs({ get(js_call(E[14].o->v[0], 0, nullptr), W[312], &C[2128]), get(E[10].o->v[0], W[931], &C[2129]), E[8].o->v[0], js_call(E[13].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_3660 = (((num(E[15].o->v[0]) > (float)(0))) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[17].o->v[0], W[74], &C[2130])) - num(E[15].o->v[0])) * (float)(5)))) })) : (((moves_3659) && !tru(E[18].o->v[0])) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[19].o->v[0]) - num(get(E[17].o->v[0], W[75], &C[2131]))) * 2.5f))) })) : N((float)(1)))); (void)a_3660;
float fade_3661 = (num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[8].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf((num(E[20].o->v[0]) - num(E[21].o->v[0]))) * 2.4f))) })))); (void)fade_3661;
float up_3662 = (((-((float)(1) - num(a_3660))) * 0.36f) * num(E[3].o->v[0])); (void)up_3662;
if (((num(a_3660) > (float)(0)))) { V ay_3663 = js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[61], &C[2132])) * num(E[3].o->v[0]))), up_3662); (void)ay_3663;
V ring_3664 = js_fn(w537, Vs({ O(E[2].o), O(E[3].o), ay_3663 }), 3); (void)ring_3664;
V t_3770 = get(E[17].o->v[0], W[62], &C[2135]); V n_3665 = idx(t_3770, 0); (void)n_3665; V w_3666 = idx(t_3770, 1); (void)w_3666; V inner_3667 = idx(t_3770, 2); (void)inner_3667; V outer_3668 = idx(t_3770, 3); (void)outer_3668;
V sq_3669 = js_fn(w538, nullptr, 0); (void)sq_3669;
set(E[2].o->v[0], W[213], S(W[230]), &C[2136]);
{ int i_3682 = 0; (void)i_3682; for (; (((float)(i_3682) < num(n_3665))); i_3682++) { (void)js_call(ring_3664, 3, Vs({ N(((num(get(E[17].o->v[0], W[60], &C[2137])) * num(E[3].o->v[0])) + (((num(w_3666) * num(E[3].o->v[0])) * ((float)(i_3682) + 0.5f)) / num(n_3665)))), N(((num(w_3666) * num(E[3].o->v[0])) / num(n_3665))), js_add(js_add(S(W[972]), (num(outer_3668) * num(js_call(sq_3669, 1, Vs({ N(((float)(1) - ((float)(i_3682) / num(n_3665)))) }))))), S(W[973])) })); } }
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ E[3].o->v[0], ay_3663, N((num(get(E[17].o->v[0], W[60], &C[2138])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[215], E[22].o->v[0], &C[2139]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
{ int i_3683 = 0; (void)i_3683; for (; (((float)(i_3683) < num(n_3665))); i_3683++) { (void)js_call(ring_3664, 3, Vs({ N(((num(get(E[17].o->v[0], W[60], &C[2140])) * num(E[3].o->v[0])) - (((num(w_3666) * num(E[3].o->v[0])) * ((float)(i_3683) + 0.5f)) / num(n_3665)))), N(((num(w_3666) * num(E[3].o->v[0])) / num(n_3665))), js_add(js_add(S(W[974]), (num(inner_3667) * num(js_call(sq_3669, 1, Vs({ N(((float)(1) - ((float)(i_3683) / num(n_3665)))) }))))), S(W[973])) })); } }
(void)js_mcall(E[2].o->v[0], W[210], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ E[3].o->v[0], ay_3663, N((num(get(E[17].o->v[0], W[60], &C[2141])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[227], M_clip, 0, nullptr);
V b_3670 = js_call(E[16].o->v[0], 3, Vs({ N(floorf(num(E[20].o->v[0]))), N((float)(0)), N((num(E[23].o->v[0]) - (float)(1))) })); (void)b_3670;
float f_3671 = (num(E[20].o->v[0]) - num(b_3670)); (void)f_3671;
V half_3672 = js_fn(w539, Vs({ O(E[5].o), O(E[24].o), O(E[17].o), O(E[3].o) }), 4); (void)half_3672;
V big_3673 = js_fn(w540, Vs({ O(E[16].o), O(E[20].o) }), 2); (void)big_3673;
V put_3674 = js_fn(w541, Vs({ O(E[25].o), O(E[26].o), O(E[3].o), O(E[17].o), val(up_3662), O(E[24].o), big_3673, O(E[4].o) }), 8); (void)put_3674;
float gap_3675 = (num(get(E[17].o->v[0], W[57], &C[2149])) * num(E[3].o->v[0])); (void)gap_3675;
V d_3676 = js_add(js_add(js_call(half_3672, 2, Vs({ b_3670, js_call(big_3673, 1, Vs({ b_3670 })) })), js_call(half_3672, 2, Vs({ js_add(b_3670, (float)(1)), js_call(big_3673, 1, Vs({ js_add(b_3670, (float)(1)) })) }))), gap_3675); (void)d_3676;
V x_3677 = val(((-f_3671) * num(d_3676))); (void)x_3677;
(void)js_call(put_3674, 2, Vs({ b_3670, x_3677 }));
{ float i_3689 = (num(b_3670) - (float)(1)); (void)i_3689; for (; (((i_3689 >= (float)(0))) && ((num(x_3677) > (-num(E[3].o->v[0]))))); ({ float u_ = i_3689; i_3689 += -1; u_; })) { x_3677 = val((num(x_3677) - num(js_add(js_add(js_call(half_3672, 2, Vs({ N((i_3689 + (float)(1))), js_call(big_3673, 1, Vs({ N((i_3689 + (float)(1))) })) })), js_call(half_3672, 2, Vs({ N(i_3689), js_call(big_3673, 1, Vs({ N(i_3689) })) }))), gap_3675))));
(void)js_call(put_3674, 2, Vs({ N(i_3689), x_3677 })); } }
x_3677 = val((((float)(1) - f_3671) * num(d_3676)));
(void)js_call(put_3674, 2, Vs({ js_add(b_3670, (float)(1)), x_3677 }));
{ V i_3690 = js_add(b_3670, (float)(2)); (void)i_3690; for (; (((num(i_3690) <= num(E[23].o->v[0]))) && ((num(x_3677) < num(E[3].o->v[0])))); ({ float t_3771 = num(i_3690); i_3690 = val((t_3771 + 1)); t_3771; })) { x_3677 = js_add(x_3677, js_add(js_add(js_call(half_3672, 2, Vs({ N((num(i_3690) - (float)(1))), js_call(big_3673, 1, Vs({ N((num(i_3690) - (float)(1))) })) })), js_call(half_3672, 2, Vs({ i_3690, js_call(big_3673, 1, Vs({ i_3690 })) }))), gap_3675));
(void)js_call(put_3674, 2, Vs({ i_3690, x_3677 })); } }
(void)js_mcall(E[2].o->v[0], W[219], M_restore, 0, nullptr);
(void)js_call(E[25].o->v[0], 7, Vs({ js_call(E[27].o->v[0], 0, nullptr), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[58], &C[2150])) * num(E[3].o->v[0]))), up_3662), N((num(get(E[17].o->v[0], W[59], &C[2151])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N(fade_3661) })); }
{ V X_3691 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[44], &C[2152]), 0)) * num(E[3].o->v[0]))); (void)X_3691;
V Y_3692 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[44], &C[2153]), 1)) * num(E[3].o->v[0]))); (void)Y_3692;
float q_3693 = (num(get(E[17].o->v[0], W[71], &C[2154])) * num(E[3].o->v[0])); (void)q_3693;
float a0_3694 = ((-0.9f) + (6.283f * num(js_call(E[28].o->v[0], 1, Vs({ E[29].o->v[0] }))))); (void)a0_3694;
float a1_3695 = (a0_3694 + 5.1f); (void)a1_3695;
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[238], M_roundRect, 5, Vs({ N((num(X_3691) - (0.16f * num(E[3].o->v[0])))), N((num(Y_3692) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[215], S(W[975]), &C[2155]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
set(E[2].o->v[0], W[216], E[22].o->v[0], &C[2156]);
set(E[2].o->v[0], W[214], val((0.022f * num(E[3].o->v[0]))), &C[2157]);
set(E[2].o->v[0], W[213], S(W[211]), &C[2158]);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ X_3691, Y_3692, N(q_3693), N(a0_3694), N(a1_3695) }));
(void)js_mcall(E[2].o->v[0], W[218], M_stroke, 0, nullptr);
V ex_3696 = js_add(X_3691, (q_3693 * cosf(a1_3695))); (void)ex_3696;
V ey_3697 = js_add(Y_3692, (q_3693 * sinf(a1_3695))); (void)ey_3697;
float z_3698 = (0.62f * q_3693); (void)z_3698;
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[208], M_moveTo, 2, Vs({ js_add(ex_3696, (z_3698 * cosf((a1_3695 - 2.5f)))), js_add(ey_3697, (z_3698 * sinf((a1_3695 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[223], M_lineTo, 2, Vs({ ex_3696, ey_3697 }));
(void)js_mcall(E[2].o->v[0], W[223], M_lineTo, 2, Vs({ js_add(ex_3696, (z_3698 * cosf((a1_3695 - 0.75f)))), js_add(ey_3697, (z_3698 * sinf((a1_3695 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[218], M_stroke, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ get(E[30].o->v[0], W[44], &C[2159]), X_3691, js_add(Y_3692, (0.155f * num(E[3].o->v[0]))), N((num(get(E[17].o->v[0], W[72], &C[2160])) * num(E[3].o->v[0]))), N((float)(550)), E[22].o->v[0] })); }
bset(E[31].o, js_arr(nullptr, 0));
if ((tru(js_call(E[32].o->v[0], 0, nullptr)) && !((num(E[15].o->v[0]) > (float)(0))))) { V list_3699 = js_mcall(get(js_call(E[7].o->v[0], 0, nullptr), W[45], &C[2161]), W[248], M_map, 1, Vs({ js_fn(w542, Vs({ O(E[14].o), O(E[33].o) }), 2) })); (void)list_3699;
float px_3700 = (num(get(E[17].o->v[0], W[65], &C[2164])) * num(E[3].o->v[0])); (void)px_3700;
set(E[2].o->v[0], W[234], js_add(js_add(js_add(S(W[956]), px_3700), S(W[957])), E[34].o->v[0]), &C[2165]);
V w_3701 = js_mcall(list_3699, W[248], M_map, 1, Vs({ js_fn(w543, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_3701;
V sum0_3702 = js_add(js_mcall(w_3701, W[886], M_reduce, 2, Vs({ js_fn(w544, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_3699) - (float)(1)))); (void)sum0_3702;
float fit_3703 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_3702))); (void)fit_3703;
float sum_3704 = (num(sum0_3702) * fit_3703); (void)sum_3704;
(void)js_mcall(w_3701, W[206], M_forEach, 1, Vs({ js_fn(w545, Vs({ w_3701, val(fit_3703) }), 2) }));
Obj *x_3705 = box(val(((-sum_3704) / (float)(2))));
float y_3706 = (num(get(E[17].o->v[0], W[63], &C[2168])) * num(E[3].o->v[0])); (void)y_3706;
(void)js_mcall(list_3699, W[206], M_forEach, 1, Vs({ js_fn(w546, Vs({ O(x_3705), w_3701, O(E[35].o), O(E[2].o), O(E[3].o), val(y_3706), O(E[17].o), O(E[25].o), val(px_3700), val(fit_3703), O(E[4].o), O(E[22].o), O(E[31].o) }), 13) }));
V X_3707 = js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[66], &C[2180])) * num(E[3].o->v[0]))); (void)X_3707;
V y0_3708 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[67], &C[2181]), 0)) * num(E[3].o->v[0]))); (void)y0_3708;
V y1_3709 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[67], &C[2182]), 1)) * num(E[3].o->v[0]))); (void)y1_3709;
float px1_3710 = (0.066f * num(E[3].o->v[0])); (void)px1_3710;
if (tru(js_call(E[36].o->v[0], 0, nullptr))) { V C_3721 = js_call(E[37].o->v[0], 0, nullptr); (void)C_3721;
V n_3722 = js_add(idx(idx(get(E[12].o->v[0], W[769], &C[2183]), get(js_call(E[14].o->v[0], 0, nullptr), W[312], &C[2184])), js_call(E[38].o->v[0], 0, nullptr)), E[39].o->v[0]); (void)n_3722;
float y_3723 = (num(js_add(y0_3708, y1_3709)) / (float)(2)); (void)y_3723;
{ int i_3724 = 0; (void)i_3724; for (; (((float)(i_3724) < js_len(C_3721))); i_3724++) { float d_3725 = (((float)(i_3724) - num(n_3722)) * num(E[40].o->v[0])); (void)d_3725;
if (((fabsf(d_3725) > (2.4f * num(E[40].o->v[0]))))) { continue; }
float k_3726 = expf(((-powr(((float)(i_3724) - num(n_3722)), (float)(2))) * 1.2f)); (void)k_3726;
float r_3727 = ((0.066f + (0.04f * k_3726)) * num(E[3].o->v[0])); (void)r_3727;
set(E[2].o->v[0], W[228], js_call(E[16].o->v[0], 1, Vs({ N((2.4f - fabsf(((float)(i_3724) - num(n_3722))))) })), &C[2185]);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ X_3707, N((y_3723 + d_3725)), N((r_3727 + (0.014f * num(E[3].o->v[0])))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[215], E[4].o->v[0], &C[2186]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ X_3707, N((y_3723 + d_3725)), N(r_3727), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[215], ({ auto t_3774 = idx(C_3721, i_3724); tru(t_3774) ? t_3774 : js_mcall(E[33].o->v[0], W[633], M_none, 3, Vs({ get(E[12].o->v[0], W[769], &C[2187]), get(js_call(E[14].o->v[0], 0, nullptr), W[312], &C[2188]), E[35].o->v[0] })); }), &C[2189]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
set(E[2].o->v[0], W[228], val(1), &C[2190]); } } } else { if ((!eq(E[35].o->v[0], S(W[23])))) { V v_3728 = idx(idx(get(E[12].o->v[0], W[769], &C[2191]), get(js_call(E[14].o->v[0], 0, nullptr), W[312], &C[2192])), E[35].o->v[0]); (void)v_3728;
V t_3775 = idx(get(E[33].o->v[0], W[630], &C[2193]), E[35].o->v[0]); V e0_3729 = idx(t_3775, 0); (void)e0_3729; V e1_3730 = idx(t_3775, 1); (void)e1_3730;
float y_3731 = (num(y1_3709) - ((num(y1_3709) - num(y0_3708)) * num(v_3728))); (void)y_3731;
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[238], M_roundRect, 5, Vs({ N((num(X_3707) - (0.13f * num(E[3].o->v[0])))), N((num(y0_3708) - (0.19f * num(E[3].o->v[0])))), N((0.26f * num(E[3].o->v[0]))), N(((num(y1_3709) - num(y0_3708)) + (0.38f * num(E[3].o->v[0])))), N((0.12f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[215], S(W[977]), &C[2194]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
set(E[2].o->v[0], W[213], S(W[211]), &C[2195]);
set(E[2].o->v[0], W[214], val((0.028f * num(E[3].o->v[0]))), &C[2196]);
set(E[2].o->v[0], W[216], S(W[978]), &C[2197]);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[208], M_moveTo, 2, Vs({ X_3707, y0_3708 }));
(void)js_mcall(E[2].o->v[0], W[223], M_lineTo, 2, Vs({ X_3707, y1_3709 }));
(void)js_mcall(E[2].o->v[0], W[218], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[216], E[22].o->v[0], &C[2198]);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[208], M_moveTo, 2, Vs({ X_3707, y1_3709 }));
(void)js_mcall(E[2].o->v[0], W[223], M_lineTo, 2, Vs({ X_3707, N(y_3731) }));
(void)js_mcall(E[2].o->v[0], W[218], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ X_3707, N(y_3731), N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[215], E[22].o->v[0], &C[2199]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ e1_3730, X_3707, N((num(y0_3708) - (0.125f * num(E[3].o->v[0])))), N(px1_3710), N((float)(500)), E[22].o->v[0] }));
(void)js_call(E[25].o->v[0], 6, Vs({ e0_3729, X_3707, js_add(y1_3709, (0.125f * num(E[3].o->v[0]))), N(px1_3710), N((float)(500)), E[22].o->v[0] })); } } }
if ((!eq(get(E[41].o->v[0], W[270], &C[2200]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[207], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[209], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[215], E[22].o->v[0], &C[2201]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ ({ auto t_3776 = get(E[41].o->v[0], W[209], &C[2202]); tru(t_3776) ? t_3776 : S(W[979]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w536(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b536(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b495(V *E, V m_3574) {
return (eq(get(m_3574, W[652], &C[2218]), E[0]));
}
static V w495(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b495(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b494(V *E, V n_3573) {
return js_mcall(get(E[0].o->v[0], W[752], &C[2217]), W[253], M_filter, 1, Vs({ js_fn(w495, Vs({ n_3573 }), 1) }));
}
static V w494(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b494(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b496(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w496(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b496(E)); }
/* part, avatar-round.js:11 */
static V b497(V *E) {
return idx(get(E[0].o->v[0], W[627], &C[2223]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w497(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b497(E)); }
/* isPart, avatar-round.js:11 */
static bool b498(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[627], &C[2224])))));
}
static V w498(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b498(E)); }
/* tell, avatar-round.js:11 */
static V b499(V *E) {
return ({ auto t_3786 = get(E[0].o->v[0], W[637], &C[2225]); tru(t_3786) ? js_mcall(E[0].o->v[0], W[637], M_none, 1, Vs({ E[1].o->v[0] })) : t_3786; });
}
static V w499(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b499(E)); }
/* moveOf, avatar-round.js:15 */
static V b500(V *E, float i_3575) {
return (((i_3575 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[754], M_none, 1, Vs({ N(((i_3575 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_3575 + js_len(E[0])), js_len(E[0]))));
}
static V w500(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b500(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b501(V *E, float i_3576) {
return (((i_3576 < (float)(0))) ? (i_3576 + js_len(E[0])) : i_3576);
}
static V w501(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b501(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b502(V *E, float i_3577) {
while (((js_len(E[0].o->v[0]) <= i_3577))) { (void)js_mcall(E[0].o->v[0], W[221], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[44], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_3577);
return UNDEF;
}
static V w502(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b502(E, (n > 0 ? num(A[0]) : NAN))); }
/* start, avatar-round.js:26 */
static V b507(V *E, V m_3585) {
(void)js_mcall(get(js_global("window"), W[944], &C[2226]), W[942], M_none, 2, Vs({ E[0].o->v[0], m_3585 }));
return UNDEF;
}
static V w507(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b507(E, (n > 0 ? A[0] : UNDEF))); }
/* next_, avatar-round.js:40 */
static float b516(V *E, V i_3596) {
return (num(js_add((((num(js_add(idx(E[0].o->v[0], i_3596), idx(E[0].o->v[0], js_add(i_3596, (float)(1))))) / (float)(2)) * num(js_add(get(E[1].o->v[0], W[54], &C[2227]), get(E[1].o->v[0], W[55], &C[2228])))) / (float)(2)), get(E[1].o->v[0], W[57], &C[2229]))) * num(E[2].o->v[0]));
}
static V w516(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b516(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:43 */
static V b517(V *E, V p_3597) {
return js_arr(Vs({ N(((num(js_add(idx(p_3597, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[278], &C[2230]))) / num(get(E[1].o->v[0], W[930], &C[2231])))), N((((num(get(E[1].o->v[0], W[81], &C[2232])) - num(idx(p_3597, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[930], &C[2233])))) }), 2);
}
static V w517(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b517(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:44 */
static V b518(V *E) {
return idx(js_objlit(KT[346], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[2234]));
}
static V w518(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b518(E)); }
/* WIDE, avatar-round.js:44 */
static float b519(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w519(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b519(E)); }
/* colors, avatar-round.js:44 */
static V b520(V *E) {
return js_mcall(E[0].o->v[0], W[632], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w520(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b520(E)); }
/* isColor, avatar-round.js:44 */
static bool b521(V *E) {
return ((eq(E[0].o->v[0], S(W[30]))) || (eq(E[0].o->v[0], S(W[31]))));
}
static V w521(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b521(E)); }
/* cKey, avatar-round.js:44 */
static V b522(V *E) {
return ((eq(E[0].o->v[0], S(W[31]))) ? S(W[203]) : S(W[309]));
}
static V w522(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b522(E)); }
/* aim, avatar-round.js:61 */
static V b527(V *E, V p_3624) {
float n_3625 = ({ auto t_3787 = ({ V t_3788 = ({ V t_3789 = js_arr(nullptr, 0); js_push_all(t_3789, p_3624); t_3789; }); js_hypot(t_3788.o->n, t_3788.o->v); }); tru(t_3787) ? t_3787 : (float)(1); }); (void)n_3625;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_3624, 0)) / mx(n_3625, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_3624, 1)) / mx(n_3625, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w527(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b527(E, (n > 0 ? A[0] : UNDEF))); }
/* nth, avatar-round.js:76 */
static V b532(V *E, V t_3642, V i_3643, V n_3644) {
return js_add(js_add(js_add(js_add(js_add(js_add(t_3642, S(W[981])), js_add(i_3643, (float)(1))), S(W[969])), get(E[0].o->v[0], W[13], &C[2238])), S(W[969])), n_3644);
}
static V w532(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b532(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* name, avatar-round.js:76 */
static V b533(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[2239]), S(W[40]))) ? (tru(E[1].o->v[0]) ? get(E[2].o->v[0], W[40], &C[2240]) : get(E[2].o->v[0], W[41], &C[2241])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[2242]), S(W[43]))) ? (((num(E[3].o->v[0]) < js_len(E[4]))) ? js_call(E[5], 3, Vs({ get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[459], &C[2243]), E[3].o->v[0], N(js_len(E[4])) })) : get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[459], &C[2244])) : js_call(E[5], 3, Vs({ idx(get(js_call(E[7].o->v[0], 0, nullptr), W[313], &C[2245]), get(idx(get(E[8].o->v[0], W[769], &C[2246]), get(js_call(E[7].o->v[0], 0, nullptr), W[312], &C[2247])), W[308], &C[2248])), get(idx(get(E[8].o->v[0], W[769], &C[2249]), get(js_call(E[7].o->v[0], 0, nullptr), W[312], &C[2250])), W[308], &C[2251]), N(js_len(get(js_call(E[7].o->v[0], 0, nullptr), W[313], &C[2252]))) }))));
}
static V w533(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b533(E)); }
/* a function, avatar-round.js:116 */
static V b547(V *E) {
return get(E[0].o->v[0], W[769], &C[2253]);
return UNDEF;
}
static V w547(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b547(E)); }
/* a function, avatar-round.js:116 */
static V b548(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[312], &C[2254]);
return UNDEF;
}
static V w548(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b548(E)); }
/* a function, avatar-round.js:116 */
static V b549(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w549(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b549(E)); }
/* a function, avatar-round.js:116 */
static V b550(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[312], &C[2255]);
return UNDEF;
}
static V w550(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b550(E)); }
/* a function, avatar-round.js:117 */
static V b551(V *E, V av_3732) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_3732 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[312], &C[2256]), S(W[40])))) { bset(E[3].o, js_arr(Vs({ av_3732 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w551(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b551(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:117 */
static bool b553(V *E, V s_3735) {
return (eq(get(s_3735, W[312], &C[2257]), E[0]));
}
static V w553(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b553(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:117 */
static V b552(V *E, V id_3733, V a_3734) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, NUL_());
bset(E[2].o, js_mcall(E[3].o->v[0], W[955], M_findIndex, 1, Vs({ js_fn(w553, Vs({ id_3733 }), 1) })));
(void)js_call(E[4].o->v[0], 2, Vs({ E[2].o->v[0], a_3734 }));
return UNDEF;
}
static V w552(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b552(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:118 */
static bool b555(V *E, V m_3737) {
return (eq(get(m_3737, W[312], &C[2259]), E[0]));
}
static V w555(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b555(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:118 */
static V b554(V *E, V id_3736) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[312], &C[2258]), S(W[43])))) { bset(E[2].o, val(({ auto t_3791 = (js_len(E[4].o->v[0]) - (float)(1)); bset(E[3].o, val(t_3791)); t_3791; })));
bset(E[5].o, NUL_());
bset(E[6].o, S(W[23])); }
(void)js_call(E[7].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_3736)), S(W[649]))) ? N((num(js_add(js_len(E[8]), id_3736)) - (float)(1))) : js_mcall(E[8], W[955], M_findIndex, 1, Vs({ js_fn(w555, Vs({ id_3736 }), 1) }))) }));
return UNDEF;
}
static V w554(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b554(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:118 */
static V b556(V *E, V v_3738) {
set(E[0].o->v[0], W[132], v_3738, &C[2260]);
return UNDEF;
}
static V w556(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b556(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:118 */
static V b557(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[459], &C[2261]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w557(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b557(E)); }
/* a function, avatar-round.js:5 */
static V b493(V p_3739) {
Obj *opt_3490 = box(p_3739); Obj *P_3491 = box(UNDEF); Obj *Y_3492 = box(UNDEF); Obj *V_3493 = box(UNDEF); Obj *M_3494 = box(UNDEF); Obj *cl_3495 = box(UNDEF); Obj *mix_3496 = box(UNDEF); Obj *soft_3497 = box(UNDEF); Obj *LIGHT_3498 = box(UNDEF); Obj *DARK_3499 = box(UNDEF); Obj *FACE_3500 = box(UNDEF); Obj *T_3501 = box(UNDEF); Obj *L_3502 = box(UNDEF); Obj *STOPS_3503 = box(UNDEF); Obj *g_3506 = box(UNDEF); Obj *B_3507 = box(UNDEF); Obj *R_3508 = box(UNDEF); Obj *at_3509 = box(UNDEF); Obj *attr_3510 = box(UNDEF); Obj *cam_3511 = box(UNDEF); Obj *down_3512 = box(UNDEF); Obj *slide_3513 = box(UNDEF); Obj *goal_3514 = box(UNDEF); Obj *tw_3515 = box(UNDEF); Obj *shown_3516 = box(UNDEF); Obj *moveNo_3517 = box(UNDEF); Obj *people_3518 = box(UNDEF); Obj *who_3519 = box(UNDEF); Obj *strip_3521 = box(UNDEF); Obj *words_3522 = box(UNDEF); Obj *row_3523 = box(UNDEF); Obj *wide_3524 = box(UNDEF); Obj *run_3525 = box(UNDEF); Obj *look_3526 = box(UNDEF); Obj *clock_3527 = box(UNDEF); Obj *meet_3528 = box(UNDEF); Obj *turn_3529 = box(UNDEF); Obj *life_3530 = box(UNDEF); Obj *idle_3531 = box(UNDEF); Obj *stop_3532 = box(UNDEF); Obj *part_3533 = box(UNDEF); Obj *isPart_3534 = box(UNDEF); Obj *tell_3535 = box(UNDEF); Obj *moveOf_3536 = box(UNDEF); Obj *fix_3537 = box(UNDEF); Obj *person_3538 = box(UNDEF); Obj *beside_3539 = box(UNDEF); Obj *wear_3540 = box(UNDEF); Obj *take_3541 = box(UNDEF); Obj *play_3542 = box(UNDEF); Obj *start_3543 = box(UNDEF); Obj *go_3544 = box(UNDEF); Obj *anyone_3545 = box(UNDEF); Obj *last__3546 = box(UNDEF); Obj *to_3547 = box(UNDEF); Obj *roll_3548 = box(UNDEF); Obj *widths_3549 = box(UNDEF); Obj *next__3550 = box(UNDEF); Obj *toBody_3551 = box(UNDEF); Obj *whole_3552 = box(UNDEF); Obj *WIDE_3553 = box(UNDEF); Obj *LONG_3554 = box(UNDEF); Obj *STEP_3555 = box(UNDEF); Obj *colors_3556 = box(UNDEF); Obj *isColor_3557 = box(UNDEF); Obj *cKey_3558 = box(UNDEF); Obj *settle_3559 = box(UNDEF); Obj *aim_3563 = box(UNDEF); Obj *tap_3564 = box(UNDEF); Obj *text_3566 = box(UNDEF); Obj *name_3568 = box(UNDEF); Obj *where_3569 = box(UNDEF); Obj *step_3570 = box(UNDEF); Obj *api_3572 = box(UNDEF); bset(beside_3539, js_fn(w503, Vs({ O(stop_3532), O(who_3519), O(people_3518), O(B_3507), O(person_3538), O(part_3533), O(P_3491) }), 7)); bset(wear_3540, js_fn(w504, Vs({ O(B_3507) }), 1)); bset(take_3541, js_fn(w505, Vs({ O(stop_3532), O(play_3542), O(moveNo_3517), O(beside_3539), O(who_3519), O(wear_3540), O(shown_3516), O(tell_3535) }), 8)); bset(play_3542, js_fn(w506, Vs({ O(moveNo_3517), O(fix_3537), O(moveOf_3536), O(start_3543), O(shown_3516), O(tell_3535) }), 6)); bset(go_3544, js_fn(w508, Vs({ O(stop_3532), O(at_3509), O(cl_3495), O(STOPS_3503), O(attr_3510), O(shown_3516), O(slide_3513), O(goal_3514), O(tw_3515), O(start_3543), O(moveOf_3536), O(moveNo_3517), O(B_3507), O(idle_3531), O(people_3518), O(who_3519), O(tell_3535) }), 17)); bset(anyone_3545, js_fn(w509, Vs({ O(settle_3559), O(P_3491), O(at_3509), O(attr_3510), O(run_3525), O(slide_3513), O(tw_3515), O(shown_3516), O(people_3518), O(who_3519), O(wear_3540), O(meet_3528), O(L_3502), O(turn_3529), O(B_3507), O(M_3494), O(idle_3531), O(tell_3535) }), 18)); bset(to_3547, js_fn(w512, Vs({ O(run_3525), O(cl_3495), O(last__3546) }), 3)); bset(roll_3548, js_fn(w513, Vs({ O(row_3523), O(cl_3495), O(last__3546), O(at_3509), O(go_3544) }), 5)); bset(widths_3549, js_fn(w514, Vs({ O(L_3502), O(R_3508), O(g_3506), O(FACE_3500), O(wide_3524), O(STOPS_3503) }), 6)); bset(settle_3559, js_fn(w523, Vs({ O(goal_3514), O(slide_3513), O(tw_3515), O(take_3541) }), 4)); V press_3560 = js_fn(w524, Vs({ O(settle_3559), O(meet_3528), O(run_3525), O(down_3512), O(clock_3527), O(row_3523), O(isPart_3534), O(attr_3510), O(isColor_3557), O(B_3507), O(part_3533), O(cKey_3558), O(aim_3563) }), 13); (void)press_3560; V drag_3561 = js_fn(w525, Vs({ O(aim_3563), O(down_3512), O(clock_3527), O(B_3507), O(toBody_3551), O(wide_3524), O(next__3550), O(cl_3495), O(last__3546), O(roll_3548), O(attr_3510), O(beside_3539), O(slide_3513), O(stop_3532), O(whole_3552), O(tw_3515), O(Y_3492), O(isColor_3557), O(colors_3556), O(STEP_3555), O(strip_3521), O(part_3533), O(cKey_3558), O(wear_3540), O(P_3491), O(tell_3535), O(LONG_3554) }), 27); (void)drag_3561; V end_3562 = js_fn(w526, Vs({ O(down_3512), O(stop_3532), O(shown_3516), O(B_3507), O(cl_3495), O(cam_3511), O(tap_3564), O(row_3523), O(next__3550), O(at_3509), O(last__3546), O(to_3547), O(attr_3510), O(strip_3521), O(slide_3513), O(R_3508), O(beside_3539), O(goal_3514), O(WIDE_3553) }), 19); (void)end_3562; bset(tap_3564, js_fn(w528, Vs({ O(L_3502), O(R_3508), O(anyone_3545), O(words_3522), O(attr_3510), O(shown_3516), O(tell_3535), O(wide_3524), O(at_3509), O(last__3546), O(next__3550), O(to_3547), O(isPart_3534), O(isColor_3557), O(wear_3540), O(P_3491), O(B_3507), O(part_3533), O(cl_3495), O(LONG_3554), O(cKey_3558), O(STEP_3555), O(colors_3556), O(stop_3532), O(start_3543), O(moveOf_3536), O(moveNo_3517), O(M_3494), O(idle_3531) }), 29)); V key_3565 = js_fn(w530, Vs({ O(settle_3559), O(to_3547), O(run_3525), O(at_3509), O(attr_3510), O(beside_3539), O(stop_3532), O(take_3541), O(tw_3515), O(Y_3492), O(B_3507), O(slide_3513), O(goal_3514), O(WIDE_3553), O(isColor_3557), O(wear_3540), O(P_3491), O(part_3533), O(cl_3495), O(cKey_3558), O(colors_3556), O(tell_3535) }), 22); (void)key_3565; bset(text_3566, js_fn(w531, Vs({ O(g_3506), O(FACE_3500) }), 2)); bset(where_3569, js_fn(w534, Vs({ O(down_3512), O(B_3507), O(meet_3528), O(stop_3532), O(isPart_3534), O(R_3508), O(V_3493), O(attr_3510) }), 8)); bset(step_3570, js_fn(w535, Vs({ O(B_3507), O(stop_3532), O(clock_3527), O(shown_3516), O(meet_3528), O(turn_3529), O(down_3512), O(L_3502), O(R_3508), O(toBody_3551), O(run_3525), O(row_3523), O(roll_3548), O(goal_3514), O(slide_3513), O(settle_3559), O(attr_3510), O(tw_3515), O(life_3530), O(look_3526), O(cam_3511), O(where_3569), O(people_3518), O(mix_3496) }), 24)); V paint_3571 = js_fn(w536, Vs({ O(cam_3511), O(step_3570), O(g_3506), O(R_3508), O(LIGHT_3498), O(wide_3524), O(widths_3549), O(stop_3532), O(slide_3513), O(whole_3552), O(tw_3515), O(V_3493), O(B_3507), O(WIDE_3553), O(part_3533), O(meet_3528), O(cl_3495), O(L_3502), O(down_3512), O(shown_3516), O(row_3523), O(at_3509), O(DARK_3499), O(last__3546), O(mix_3496), O(text_3566), O(STOPS_3503), O(name_3568), O(soft_3497), O(turn_3529), O(T_3501), O(words_3522), O(isPart_3534), O(P_3491), O(FACE_3500), O(attr_3510), O(isColor_3557), O(colors_3556), O(cKey_3558), O(strip_3521), O(STEP_3555), O(opt_3490) }), 42); (void)paint_3571; 
bset(opt_3490, ({ auto t_3777 = opt_3490->v[0]; tru(t_3777) ? t_3777 : js_objlit(nullptr, nullptr, 0); }));
bset(P_3491, get(js_global("window"), W[641], &C[2203]));
bset(Y_3492, get(js_global("window"), W[833], &C[2204]));
bset(V_3493, get(js_global("window"), W[625], &C[2205]));
bset(M_3494, get(js_global("window"), W[756], &C[2206]));
V t_3778 = Y_3492->v[0]; bset(cl_3495, get(t_3778, W[830], &C[2207])); bset(mix_3496, get(t_3778, W[829], &C[2208])); bset(soft_3497, get(t_3778, W[831], &C[2209]));
bset(LIGHT_3498, get(V_3493->v[0], W[940], &C[2210]));
bset(DARK_3499, get(V_3493->v[0], W[939], &C[2211]));
bset(FACE_3500, S(W[980]));
bset(T_3501, ({ V t_3782 = js_objlit(nullptr, nullptr, 0); js_put(t_3782, W[40], S(W[8])); js_put(t_3782, W[41], S(W[9])); js_put(t_3782, W[42], S(W[10])); js_put(t_3782, W[43], S(W[11])); js_put(t_3782, W[44], S(W[12])); js_put(t_3782, W[13], S(W[13])); js_assign(t_3782, get(opt_3490->v[0], W[49], &C[2212])); t_3782; }));
bset(L_3502, ({ V t_3783 = js_objlit(nullptr, nullptr, 0); js_put(t_3783, W[53], N((-0.86f))); js_put(t_3783, W[54], N(0.122f)); js_put(t_3783, W[55], N(0.072f)); js_put(t_3783, W[56], N(0.52f)); js_put(t_3783, W[57], N(0.115f)); js_put(t_3783, W[58], N((-0.725f))); js_put(t_3783, W[59], N(0.076f)); js_put(t_3783, W[60], N(1.82f)); js_put(t_3783, W[61], N((-2.455f))); js_put(t_3783, W[62], js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4)); js_put(t_3783, W[63], N(0.595f)); js_put(t_3783, W[64], N(0.146f)); js_put(t_3783, W[65], N(0.074f)); js_put(t_3783, W[66], N((-0.76f))); js_put(t_3783, W[67], js_arr(Vs({ N((-0.27f)), N(0.33f) }), 2)); js_put(t_3783, W[68], N(0.2f)); js_put(t_3783, W[69], N((float)(360))); js_put(t_3783, W[70], N(0.5f)); js_put(t_3783, W[44], js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2)); js_put(t_3783, W[71], N(0.07f)); js_put(t_3783, W[72], N(0.068f)); js_put(t_3783, W[73], N(0.2f)); js_put(t_3783, W[74], N(1.8f)); js_put(t_3783, W[75], N((float)(4))); js_assign(t_3783, get(opt_3490->v[0], W[105], &C[2213])); t_3783; }));
bset(STOPS_3503, ({ V t_3784 = js_arr(nullptr, 0); js_push(t_3784, js_objlit(KT[345], Vs({ S(W[40]), get(T_3501->v[0], W[42], &C[2214]), js_arr(Vs({ S(W[457]) }), 1), js_arr(Vs({ S(W[23]) }), 1) }), 4)); js_push_all(t_3784, get(P_3491->v[0], W[627], &C[2215])); js_push(t_3784, js_objlit(KT[345], Vs({ S(W[43]), get(T_3501->v[0], W[43], &C[2216]), js_arr(Vs({ S(W[457]) }), 1), js_arr(Vs({ S(W[23]) }), 1) }), 4)); t_3784; }));
V ORDER_3504 = js_arr(Vs({ S(W[651]), S(W[678]), S(W[698]), S(W[693]), S(W[659]) }), 5); (void)ORDER_3504;
V MOVES_3505 = js_mcall(ORDER_3504, W[394], M_flatMap, 1, Vs({ js_fn(w494, Vs({ O(M_3494) }), 1) })); (void)MOVES_3505;
bset(g_3506, NUL_());
bset(B_3507, js_mcall(Y_3492->v[0], W[820], M_none, 1, Vs({ ({ auto t_3785 = get(opt_3490->v[0], W[50], &C[2219]); tru(t_3785) ? t_3785 : js_mcall(P_3491->v[0], W[634], M_none, 0, nullptr); }) })));
bset(R_3508, val(180));
bset(at_3509, ((eq(get(opt_3490->v[0], W[92], &C[2220]), UNDEF)) ? N((float)(1)) : get(opt_3490->v[0], W[92], &C[2221])));
bset(attr_3510, S(W[23]));
bset(cam_3511, NUL_());
bset(down_3512, NUL_());
bset(slide_3513, val(0));
bset(goal_3514, NUL_());
bset(tw_3515, NUL_());
bset(shown_3516, val(0));
bset(moveNo_3517, val(0));
bset(people_3518, js_arr(Vs({ NUL_() }), 1));
bset(who_3519, val(0));
int last_3520 = 0; (void)last_3520;
bset(strip_3521, val(0));
bset(words_3522, js_arr(nullptr, 0));
bset(row_3523, val(0));
bset(wide_3524, NUL_());
bset(run_3525, NUL_());
bset(look_3526, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_3527, val(0));
bset(meet_3528, val(0));
bset(turn_3529, val(0));
bset(life_3530, js_mcall(get(js_global("window"), W[944], &C[2222]), W[943], M_none, 0, nullptr));
bset(idle_3531, js_mcall(M_3494->v[0], W[753], M_none, 1, Vs({ S(W[657]) })));
bset(stop_3532, js_fn(w496, Vs({ O(STOPS_3503), O(at_3509) }), 2));
bset(part_3533, js_fn(w497, Vs({ O(P_3491), O(at_3509) }), 2));
bset(isPart_3534, js_fn(w498, Vs({ O(at_3509), O(P_3491) }), 2));
bset(tell_3535, js_fn(w499, Vs({ O(opt_3490), O(api_3572) }), 2));
(void)js_mcall(B_3507->v[0], W[783], M_none, 1, Vs({ idle_3531->v[0] }));
(void)js_mcall(B_3507->v[0], W[163], M_none, 1, Vs({ N(0.05f) }));
bset(row_3523, at_3509->v[0]);
bset(moveOf_3536, js_fn(w500, Vs({ MOVES_3505, O(M_3494) }), 2));
bset(fix_3537, js_fn(w501, Vs({ MOVES_3505 }), 1));
bset(person_3538, js_fn(w502, Vs({ O(people_3518), O(P_3491) }), 2));




bset(start_3543, js_fn(w507, Vs({ O(B_3507) }), 1));


bset(last__3546, val((js_len(STOPS_3503->v[0]) - (float)(1))));



bset(next__3550, js_fn(w516, Vs({ O(wide_3524), O(L_3502), O(R_3508) }), 3));
bset(toBody_3551, js_fn(w517, Vs({ O(R_3508), O(cam_3511) }), 2));
bset(whole_3552, js_fn(w518, Vs({ O(stop_3532) }), 1));
bset(WIDE_3553, js_fn(w519, Vs({ O(R_3508) }), 1));
bset(LONG_3554, val(((num(idx(get(L_3502->v[0], W[67], &C[2235]), 1)) - num(idx(get(L_3502->v[0], W[67], &C[2236]), 0))) * num(R_3508->v[0]))));
bset(STEP_3555, val((num(get(L_3502->v[0], W[68], &C[2237])) * num(R_3508->v[0]))));
bset(colors_3556, js_fn(w520, Vs({ O(P_3491), O(part_3533), O(attr_3510) }), 3));
bset(isColor_3557, js_fn(w521, Vs({ O(attr_3510) }), 1));
bset(cKey_3558, js_fn(w522, Vs({ O(attr_3510) }), 1));




bset(aim_3563, js_fn(w527, Vs({ O(look_3526), O(R_3508) }), 2));



V nth_3567 = js_fn(w532, Vs({ O(T_3501) }), 1); (void)nth_3567;
bset(name_3568, js_fn(w533, Vs({ O(stop_3532), O(who_3519), O(T_3501), O(moveNo_3517), MOVES_3505, nth_3567, O(moveOf_3536), O(part_3533), O(B_3507) }), 9));



bset(api_3572, ({ V t_3790 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w547, Vs({ O(B_3507) }), 1); g_.t = T_GET; js_put(t_3790, W[50], g_); } { V g_ = js_fn(w548, Vs({ O(stop_3532) }), 1); g_.t = T_GET; js_put(t_3790, W[982], g_); } { V g_ = js_fn(w549, Vs({ O(attr_3510) }), 1); g_.t = T_GET; js_put(t_3790, W[983], g_); } { V g_ = js_fn(w550, Vs({ O(moveOf_3536), O(moveNo_3517) }), 2); g_.t = T_GET; js_put(t_3790, W[43], g_); } js_put(t_3790, W[984], MOVES_3505); js_put(t_3790, W[310], B_3507->v[0]); js_put(t_3790, W[782], js_fn(w551, Vs({ O(settle_3559), O(wear_3540), O(stop_3532), O(people_3518), O(tell_3535) }), 5)); js_put(t_3790, W[952], js_fn(w552, Vs({ O(settle_3559), O(run_3525), O(row_3523), O(STOPS_3503), O(go_3544) }), 5)); js_put(t_3790, W[985], anyone_3545->v[0]); js_put(t_3790, W[783], js_fn(w554, Vs({ O(settle_3559), O(stop_3532), O(at_3509), O(row_3523), O(STOPS_3503), O(run_3525), O(attr_3510), O(play_3542), MOVES_3505 }), 9)); js_put(t_3790, W[132], js_fn(w556, Vs({ O(B_3507) }), 1)); js_put(t_3790, W[986], press_3560); js_put(t_3790, W[789], drag_3561); js_put(t_3790, W[950], end_3562); js_put(t_3790, W[987], aim_3563->v[0]); js_put(t_3790, W[988], key_3565); js_put(t_3790, W[163], step_3570->v[0]); js_put(t_3790, W[306], paint_3571); { V g_ = js_fn(w557, Vs({ O(stop_3532), O(name_3568) }), 2); g_.t = T_GET; js_put(t_3790, W[47], g_); } t_3790; }));
return api_3572->v[0];
return UNDEF;
}
static V w493(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b493((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s558(void) {
set(js_global("window"), W[989], js_fn(w493, nullptr, 0), &C[2262]);

}
/* kept, circle-avatar.js:6 */
static V b561(V *E) {
{ return js_mcall(get(js_global("window"), W[641], &C[2275]), W[640], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[991], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w561(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b561(E)); }
/* keep, circle-avatar.js:6 */
static V b562(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[992], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[641], &C[2276]), W[639], M_none, 1, Vs({ get(E[1].o->v[0], W[50], &C[2277]) })) })); }
return UNDEF;
}
static V w562(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b562(E)); }
/* open, circle-avatar.js:7 */
static V b563(V *E) {
return ({ auto t_3839 = E[0].o->v[0]; tru(t_3839) ? t_3839 : ({ auto t_3840 = js_mcall(js_global("window"), W[989], M_none, 1, Vs({ js_objlit(KT[347], Vs({ ({ auto t_3841 = js_call(E[1], 0, nullptr); tru(t_3841) ? t_3841 : js_mcall(get(js_global("window"), W[641], &C[2278]), W[634], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3] }), 5) })); bset(E[0].o, t_3840); t_3840; }); });
}
static V w563(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b563(E)); }
/* at, circle-avatar.js:7 */
static V b564(V *E, float x_3804, float y_3805) {
V t_3842 = js_mcall(E[0], W[993], M_none, 0, nullptr); V cx_3806 = get(t_3842, W[994], &C[2279]); (void)cx_3806; V cy_3807 = get(t_3842, W[995], &C[2280]); (void)cy_3807; V R_3808 = get(t_3842, W[644], &C[2281]); (void)R_3808;
return js_arr(Vs({ N((((x_3804 - num(cx_3806)) / num(R_3808)) * (float)(180))), N((((y_3805 - num(cy_3807)) / num(R_3808)) * (float)(180))) }), 2);
return UNDEF;
}
static V w564(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b564(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b566(V *E, V x_3809, float cx_3810, float cy_3811, float R_3812) {
(void)js_mcall(x_3809, W[210], M_save, 0, nullptr);
(void)js_mcall(x_3809, W[283], M_translate, 2, Vs({ N((cx_3810 - R_3812)), N((cy_3811 - R_3812)) }));
(void)js_mcall(x_3809, W[285], M_scale, 2, Vs({ N((R_3812 / (float)(180))), N((R_3812 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[306], M_none, 1, Vs({ x_3809 }));
(void)js_mcall(x_3809, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w566(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b566(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b568(V *E, V p_3815, V q_3816) {
return js_mcall(E[0].o->v[0], W[789], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_3815, q_3816 })) }));
}
static V w568(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b568(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b569(V *E) {
(void)js_mcall(E[0].o->v[0], W[950], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w569(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b569(E)); }
/* a function, circle-avatar.js:10 */
static V b567(V *E, V x_3813, V y_3814) {
(void)({ V t_3846 = js_call(E[0], 0, nullptr); js_mcall(t_3846, W[986], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_3813, y_3814 })) })); });
return js_objlit(KT[348], Vs({ js_fn(w568, Vs({ O(E[2].o), E[1] }), 2), js_fn(w569, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w567(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b567(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b570(V *E, V dt_3817) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[163], M_none, 1, Vs({ dt_3817 }));
return (true);
return 0;
}
static V w570(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b570(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b571(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[950], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w571(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b571(E)); }
/* page, circle-avatar.js:8 */
static V b565(V *E) {
return js_objlit(KT[349], Vs({ B(true), S(W[393]), B(true), js_arr(nullptr, 0), js_fn(w566, Vs({ E[0] }), 1), js_fn(w567, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w570, Vs({ E[0] }), 1), js_fn(w571, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w565(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b565(E)); }
/* a function, circle-avatar.js:15 */
static V b573(V *E) {
return js_mcall(E[0], W[1001], M_none, 0, nullptr);
}
static V w573(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b573(E)); }
/* a function, circle-avatar.js:15 */
static bool b574(V *E) {
return ((num(js_mcall(E[0], W[1002], M_none, 0, nullptr)) > (float)(0)));
}
static V w574(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b574(E)); }
/* a function, circle-avatar.js:15 */
static V b575(V *E, V dt_3819) {
return js_mcall(E[0], W[1003], M_none, 1, Vs({ dt_3819 }));
}
static V w575(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b575(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:15 */
static V b576(V *E) {
return js_mcall(E[0], W[1004], M_none, 0, nullptr);
}
static V w576(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b576(E)); }
/* a function, circle-avatar.js:15 */
static V b577(V *E) {
return js_mcall(E[0], W[1005], M_none, 0, nullptr);
}
static V w577(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b577(E)); }
/* a function, circle-avatar.js:15 */
static V b578(V *E) {
return js_mcall(E[0], W[1006], M_none, 0, nullptr);
}
static V w578(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b578(E)); }
/* a function, circle-avatar.js:15 */
static V b579(V *E) {
return js_mcall(E[0], W[1007], M_none, 0, nullptr);
}
static V w579(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b579(E)); }
/* a function, circle-avatar.js:15 */
static V b580(V *E, V g_3820, V him_3821) {
(void)js_mcall(g_3820, W[210], M_save, 0, nullptr);
(void)js_mcall(g_3820, W[283], M_translate, 2, Vs({ js_mcall(E[0], W[1008], M_none, 0, nullptr), js_mcall(E[0], W[1009], M_none, 0, nullptr) }));
(void)js_mcall(g_3820, W[284], M_rotate, 1, Vs({ js_mcall(E[0], W[1010], M_none, 0, nullptr) }));
(void)js_mcall(g_3820, W[285], M_scale, 2, Vs({ js_mcall(E[0], W[1011], M_none, 0, nullptr), js_mcall(E[0], W[1011], M_none, 0, nullptr) }));
(void)js_mcall(g_3820, W[283], M_translate, 2, Vs({ N((float)(0)), N((-num(js_mcall(E[0], W[1012], M_none, 0, nullptr)))) }));
(void)js_call(him_3821, 1, Vs({ g_3820 }));
(void)js_mcall(g_3820, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w580(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b580(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b581(V *E, V him_3822) {
V q_3823 = js_mcall(get(js_global("window"), W[1000], &C[2283]), W[1013], M_none, 2, Vs({ him_3822, get(E[0], W[1014], &C[2284]) })); (void)q_3823;
bset(E[1].o, (tru(q_3823) ? js_mcall(js_global("window"), W[1000], M_none, 2, Vs({ get(q_3823, W[151], &C[2285]), get(q_3823, W[828], &C[2286]) })) : NUL_()));
return UNDEF;
}
static V w581(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b581(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static bool b582(V *E) {
return !!tru(E[0].o->v[0]);
}
static V w582(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b582(E)); }
/* a function, circle-avatar.js:16 */
static V b583(V *E, V dt_3824) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[163], M_none, 1, Vs({ dt_3824 }));
if (tru(get(E[0].o->v[0], W[1015], &C[2287]))) { bset(E[0].o, NUL_()); } }
return UNDEF;
}
static V w583(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b583(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b584(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[950], M_none, 0, nullptr); }
return UNDEF;
}
static V w584(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b584(E)); }
/* a function, circle-avatar.js:16 */
static V b585(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1016], &C[2288]), 0) : N((float)(0)));
}
static V w585(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b585(E)); }
/* a function, circle-avatar.js:16 */
static V b586(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1016], &C[2289]), 1) : N((float)(0)));
}
static V w586(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b586(E)); }
/* a function, circle-avatar.js:16 */
static V b587(V *E) {
return (tru(E[0].o->v[0]) ? get(E[0].o->v[0], W[1017], &C[2290]) : N((float)(9)));
}
static V w587(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b587(E)); }
/* a function, circle-avatar.js:16 */
static V b588(V *E, V g_3825, V him_3826) {
V m_3827 = js_mcall(g_3825, W[1018], M_none, 0, nullptr); (void)m_3827;
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[306], M_none, 4, Vs({ g_3825, N(hyp(num(get(m_3827, W[835], &C[2291])), num(get(m_3827, W[642], &C[2292])))), him_3826, get(E[1], W[1014], &C[2293]) })); } else { (void)js_call(him_3826, 1, Vs({ g_3825 })); }
return UNDEF;
}
static V w588(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b588(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* across, circle-avatar.js:14 */
static V b572(V *E) {
if (!tru(get(js_global("window"), W[1000], &C[2282]))) { return js_objlit(KT[350], Vs({ js_fn(w573, Vs({ E[0] }), 1), js_fn(w574, Vs({ E[0] }), 1), js_fn(w575, Vs({ E[0] }), 1), js_fn(w576, Vs({ E[0] }), 1), js_fn(w577, Vs({ E[0] }), 1), js_fn(w578, Vs({ E[0] }), 1), js_fn(w579, Vs({ E[0] }), 1), js_fn(w580, Vs({ E[0] }), 1) }), 8); }
Obj *b_3818 = box(NUL_());
return js_objlit(KT[350], Vs({ js_fn(w581, Vs({ E[0], O(b_3818) }), 2), js_fn(w582, Vs({ O(b_3818) }), 1), js_fn(w583, Vs({ O(b_3818) }), 1), js_fn(w584, Vs({ O(b_3818) }), 1), js_fn(w585, Vs({ O(b_3818) }), 1), js_fn(w586, Vs({ O(b_3818) }), 1), js_fn(w587, Vs({ O(b_3818) }), 1), js_fn(w588, Vs({ O(b_3818), E[0] }), 2) }), 8);
return UNDEF;
}
static V w572(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b572(E)); }
/* a function, circle-avatar.js:19 */
static V b590(V *E, V q_3831) {
return js_mcall(E[0], W[252], M_none, 1, Vs({ q_3831 }));
}
static V w590(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b590(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:19 */
static bool b591() {
return (false);
}
static V w591(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b591()); }
/* a function, circle-avatar.js:20 */
static V b592(V *E) {
return js_mcall(E[0], W[303], M_none, 0, nullptr);
}
static V w592(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b592(E)); }
/* a function, circle-avatar.js:20 */
static V b593(V *E) {
return js_mcall(E[0], W[304], M_none, 0, nullptr);
}
static V w593(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b593(E)); }
/* a function, circle-avatar.js:20 */
static V b594(V *E) {
return js_mcall(E[0], W[305], M_none, 0, nullptr);
}
static V w594(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b594(E)); }
/* a function, circle-avatar.js:21 */
static bool b595(V *E, V dt_3832) {
(void)js_mcall(E[0], W[163], M_none, 1, Vs({ dt_3832 }));
return (true);
return 0;
}
static V w595(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b595(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:21 */
static V b596(V *E, V x_3833, float cx_3834, float cy_3835, float R_3836) {
(void)js_mcall(x_3833, W[210], M_save, 0, nullptr);
(void)js_mcall(x_3833, W[283], M_translate, 2, Vs({ N((cx_3834 - R_3836)), N((cy_3835 - R_3836)) }));
(void)js_mcall(x_3833, W[285], M_scale, 2, Vs({ N((R_3836 / (float)(180))), N((R_3836 / (float)(180))) }));
(void)js_mcall(E[0], W[306], M_none, 3, Vs({ x_3833, js_mcall(E[1], W[1019], M_none, 0, nullptr), js_mcall(E[1], W[1020], M_none, 0, nullptr) }));
(void)js_mcall(x_3833, W[219], M_restore, 0, nullptr);
return UNDEF;
}
static V w596(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b596(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:21 */
static V b597() {

return UNDEF;
}
static V w597(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b597()); }
/* a function, circle-avatar.js:21 */
static V b598(V *E) {
return js_mcall(E[0], W[896], M_none, 0, nullptr);
}
static V w598(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b598(E)); }
/* stage, circle-avatar.js:18 */
static V b589(V *E) {
V own_3828 = ({ auto t_3847 = js_call(E[0], 0, nullptr); tru(t_3847) ? t_3847 : js_mcall(get(js_global("window"), W[641], &C[2294]), W[634], M_none, 0, nullptr); }); (void)own_3828;
V FACE_3829 = js_mcall(js_global("window"), W[277], M_none, 1, Vs({ js_objlit(KT[351], Vs({ js_fn(w590, Vs({ E[1] }), 1), js_fn(w591, nullptr, 0) }), 2) })); (void)FACE_3829;
(void)js_mcall(E[1], W[273], M_none, 1, Vs({ js_mcall(js_global("window"), W[945], M_none, 1, Vs({ own_3828 })) }));
V S_3830 = js_mcall(js_global("window"), W[954], M_none, 1, Vs({ js_objlit(KT[352], Vs({ own_3828, js_mcall(E[1], W[40], M_none, 0, nullptr), js_mcall(E[1], W[181], M_none, 0, nullptr), js_mcall(E[1], W[463], M_none, 0, nullptr), js_mcall(E[1], W[947], M_none, 0, nullptr), js_mcall(E[1], W[288], M_none, 0, nullptr), js_mcall(E[1], W[180], M_none, 0, nullptr), js_fn(w592, Vs({ E[1] }), 1), js_fn(w593, Vs({ E[1] }), 1), js_fn(w594, Vs({ E[1] }), 1), FACE_3829, get(E[1], W[953], &C[2295]), js_call(E[2], 0, nullptr) }), 13) })); (void)S_3830;
return js_objlit(KT[353], Vs({ js_fn(w595, Vs({ S_3830 }), 1), js_fn(w596, Vs({ S_3830, E[1] }), 2), js_fn(w597, nullptr, 0), js_fn(w598, Vs({ S_3830 }), 1) }), 4);
return UNDEF;
}
static V w589(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b589(E)); }
/* a function, circle-avatar.js:23 */
static bool b599(V *E) {
return !!tru(js_call(E[0], 0, nullptr));
}
static V w599(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b599(E)); }
/* a function, circle-avatar.js:23 */
static V b600(V *E) {
{ return ({ auto t_3848 = js_mcall(js_global("localStorage"), W[991], M_getItem, 1, Vs({ E[0] })); tru(t_3848) ? t_3848 : S(W[393]); }); }
return UNDEF;
}
static V w600(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b600(E)); }
/* a function, circle-avatar.js:23 */
static V b601(V *E) {
return js_mcall(js_global("window"), W[945], M_none, 1, Vs({ ({ auto t_3849 = js_call(E[0], 0, nullptr); tru(t_3849) ? t_3849 : js_mcall(get(js_global("window"), W[641], &C[2296]), W[634], M_none, 0, nullptr); }) }));
}
static V w601(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b601(E)); }
/* a function, circle-avatar.js:23 */
static V b602(V *E) {
return E[0].o->v[0];
}
static V w602(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b602(E)); }
/* a function, circle-avatar.js:3 */
static V b560(V api_3792) {

V KEY_3793 = S(W[990]); (void)KEY_3793;
V T_3794 = get(get(get(get(js_global("window"), W[52], &C[2263]), W[51], &C[2264]), W[50], &C[2265]), W[49], &C[2266]); (void)T_3794;
V L_3795 = get(get(js_global("window"), W[202], &C[2267]), W[50], &C[2268]); (void)L_3795;
Obj *A_3796 = box(NUL_());
(void)({ V t_3837 = get(get(js_global("window"), W[641], &C[2269]), W[629], &C[2270]); js_assign(t_3837, get(T_3794, W[45], &C[2271])); t_3837; });
(void)({ V t_3838 = get(get(js_global("window"), W[641], &C[2272]), W[630], &C[2273]); js_assign(t_3838, get(T_3794, W[46], &C[2274])); t_3838; });
V kept_3797 = js_fn(w561, Vs({ KEY_3793 }), 1); (void)kept_3797;
V keep_3798 = js_fn(w562, Vs({ KEY_3793, O(A_3796) }), 2); (void)keep_3798;
V open_3799 = js_fn(w563, Vs({ O(A_3796), kept_3797, T_3794, L_3795 }), 4); (void)open_3799;
V at_3800 = js_fn(w564, Vs({ api_3792 }), 1); (void)at_3800;
V page_3801 = js_fn(w565, Vs({ open_3799, at_3800, O(A_3796), keep_3798 }), 4); (void)page_3801;
V across_3802 = js_fn(w572, Vs({ api_3792 }), 1); (void)across_3802;
V stage_3803 = js_fn(w589, Vs({ kept_3797, api_3792, across_3802 }), 3); (void)stage_3803;
return js_objlit(KT[355], Vs({ js_objlit(KT[354], Vs({ page_3801, stage_3803 }), 2), stage_3803, js_fn(w599, Vs({ kept_3797 }), 1), js_fn(w600, Vs({ KEY_3793 }), 1), js_fn(w601, Vs({ kept_3797 }), 1), js_fn(w602, Vs({ O(A_3796) }), 1) }), 6);
return UNDEF;
}
static V w560(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b560((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s603(void) {
set(js_global("window"), W[1024], js_fn(w560, nullptr, 0), &C[2297]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 356; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s59(); s71(); s111(); s153(); s172(); s231(); s455(); s491(); s558(); s603(); }
extern const JsPart js_avatar = { WS, W, 1025, G, 250, start };
