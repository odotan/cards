/* made by tools/js2cpp.mjs from shared/, js/circle-face.js, js/his-hand.js, js/clock-faces.js, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-stage.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create another avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "of", "Select", "He's on your screensaver now", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "use", "used", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "beside_px", "beside", "gap", "style_y", "style_px", "arc_r", "arc_y", "shade", "words_y", "words_h", "words_px", "side_x", "side", "dot", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "use_r", "use_off", "use_px", "use_w", "used_s", "used_px", "used_w", "whole_s", "row_s", "brow", "lash", "eye", "mouth", "nose", "y", "y_lash", "in_x", "out_x", "arch", "out_y", "w", "lift", "tilt_in", "tilt_out", "shut_y", "at", "open", "r", "turn", "line", "y_nose", "bend", "open_up", "bl", "br", "mw", "mc", "mo", "look", "line_min", "pr", "wave", "px", "py", "mx", "tilt", "hear", "work", "good", "care", "calm", "huh", "faces", "every_ms", "for_ms", "ease", "h", "low_h", "eye_px", "room", "face_w", "pad", "word_px", "ring", "ring_rest", "speed", "edge_gap", "eye_y", "top_gap", "edge", "pupil", "tops", "bottoms", "rest", "asleep", "on_light", "moods", "self", "follow", "title_gap", "bar", "open_y", "side_y", "middle_y", "reach", "line_end", "clear_from", "blink_down_ms", "blink_up_ms", "sleep_ms", "wake_ms", "tie", "headphones", "hat", "hair", "ears", "step", "high", "grip", "both", "fill", "pair", "page", "ink", "part", "kind", "form", "tone", "pts", "whole", "one", "beside_hat", "under_hat", "half", "parts", "contact", "band", "tie_high", "tie_free", "neck", "out", "layers", "shut", "point", "folds", "track", "ms", "eyes_y", "eyes_px", "eyes_room", "rows", "left", "right", "wide", "up", "off", "low", "much", "x", "sign", "sign_gap", "stand", "dots_y", "stays_s", "fades_s", "veil", "go", "end", "pace", "secs", "circles", "shades", "wheel", "step_deg", "first", "mark", "pen", "colon", "title_y", "title_px", "saver", "clocks", "avatars", "page_wheel", "face", "eyelids", "clothes", "hand", "meter", "live", "SHARED_STYLES", "t", "e", "forEach", "beginPath", "moveTo", "arc", "save", "round", "lineJoin", "lineCap", "lineWidth", "fillStyle", "strokeStyle", "closePath", "stroke", "restore", "tm", "push", "unshift", "lineTo", "CLOCK_SMALL", "time", "eyes", "lid", "lidR", "clip", "globalAlpha", "fillRect", "butt", "lk", "quadraticCurveTo", "nk", "font", "measureText", "width", "roundRect", "textAlign", "middle", "textBaseline", "fillText", "0px", "letterSpacing", "center", "includes", "map", "concat", "reverse", "on", "filter", "slice", "draw", "smile", "seat", "place", "wears", "dress", "dressed", "down", "CL", "barFits", "meterHigh", "mood", "top", "bottom", "MOODS", "BAR", "has", "smallWide", "REST", "sleepy", "CIRCLE_FACE", "U", "bezierCurveTo", "pointing", "HIS_HAND", "translate", "rotate", "scale", "#1C2841", "#C8D3EB", "#7A859D", "CLOCK_DIGITS", "seconds", "glide", "him", "M", "H", "T", "fly", "Y", "n", "v", "was", "X", "sx", "air", "lean", "nod", "hour", "minute", "second", "paint", "CLOCK_FACE", "s", "c", "body", "find", "id", "styles", "indexOf", "pal", "Man", "Round", "Windblown", "Rings", "brows", "Soft", "Button", "Smile", "beard", "None", "glasses", "phones", "Big round", "wear", "#D9483B", "shirt", "T-shirt", "#F4F6FB", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "hands", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "Holding", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "sliders", "palette", "auto", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "b", "L", "R", "l", "k", "o", "lin", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "idle", "Stand", "Easy", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "front", "Front flip", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "prance", "Prance", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "thick", "limb", "q", "P", "over", "av", "D", "held", "fade", "strings", "hem", "ghost", "next", "wild", "limpFor", "hide", "bones", "hang", "set", "play", "hangs", "u", "some", "f", "way", "drag", "stiff", "old", "waist", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "sizes", "total", "add", "sub", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "ellipse", "a", "K", "put", "see", "pt", "away", "locks", "bob", "lock", "curl", "mullet", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "none", "thin", "sides", "plain", "crop", "tufts", "quiff", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "#E9C25A", "rgba(200,211,234,.28)", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "F", "C", "pop", "bare", "heel", "shaft", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "gi", "buttons", "collar", "heart", "#B98A22", "#D9A15E", "S", "B", "by", "parted", "bowl", "full", "camera", "tint", "lum", "DARK", "LIGHT", "PALE", "alone", "start", "alive", "AVATAR_LIFE", "AVATAR_HAS", "HOUR_NEAR", "clock", "FACE", "ride", "since", "glass", "stop", "AVATAR_STAGE", "findIndex", "600 ", "px ", "now", "row", "axis", "trail", "v0", "c0", "shift", "to", "ArrowLeft", "ArrowRight", "ArrowDown", " ", "vibrate", "ready", "rgba(10,16,30,", ")", "rgba(0,0,0,", "rgba(200,211,234,.72)", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "Developer", "Inter, -apple-system, system-ui, sans-serif", " \302\267 ", "attr", "MOVES", "anyone", "press", "aim", "key", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "BOUNCE", "bounce_go", "bounce_on", "bounce_step", "bounce_off", "bounce_u", "bounce_v", "bounce_since", "bounce_x", "bounce_y", "bounce_a", "bounce_k", "bounce_mid", "outline", "fresh", "done", "toward", "bumped", "getTransform", "room_x", "room_y", "room_k", "stage", "made", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[1065];
JS_OUT static const Str *KT_[2039]; JS_OUT static const Str **KT[366];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 25, 26, 27, 28, 29, 30, 31, 32, 33, 6, 26, 27, 28, 29, 30, 31, 10, 42, 43, 44, 45, 46, 13, 47, 48, 49, 50, 3, 51, 52, 53, 1, 54, 1, 55, 33, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 50, 72, 73, 74, 46, 75, 76, 77, 47, 78, 79, 80, 81, 82, 83, 84, 85, 86, 3, 87, 88, 89, 3, 90, 91, 89, 11, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 6, 103, 29, 104, 105, 106, 107, 2, 92, 105, 5, 92, 108, 109, 98, 110, 5, 111, 112, 113, 114, 115, 2, 105, 116, 2, 107, 117, 6, 111, 112, 118, 113, 114, 119, 7, 120, 121, 111, 112, 113, 114, 122, 7, 121, 118, 111, 112, 113, 114, 115, 7, 111, 112, 123, 118, 121, 113, 114, 4, 111, 112, 113, 114, 8, 111, 112, 120, 118, 113, 114, 115, 122, 6, 124, 125, 126, 127, 128, 129, 2, 113, 114, 4, 130, 131, 132, 133, 15, 92, 134, 135, 136, 137, 138, 139, 61, 140, 107, 141, 142, 143, 73, 144, 23, 136, 145, 146, 137, 30, 147, 148, 116, 149, 150, 87, 88, 91, 90, 151, 152, 34, 153, 154, 155, 156, 157, 158, 11, 159, 160, 161, 162, 107, 163, 164, 165, 166, 167, 168, 7, 5, 174, 87, 88, 172, 170, 171, 7, 172, 87, 88, 89, 175, 176, 99, 4, 90, 177, 91, 89, 4, 170, 173, 171, 172, 6, 182, 183, 184, 185, 147, 186, 5, 182, 183, 184, 185, 186, 6, 182, 183, 184, 185, 98, 186, 14, 192, 193, 120, 147, 137, 191, 194, 172, 195, 196, 171, 197, 198, 199, 6, 104, 200, 201, 202, 107, 26, 10, 98, 134, 203, 61, 140, 204, 92, 205, 206, 207, 8, 208, 209, 210, 211, 120, 212, 213, 34, 4, 214, 71, 37, 215, 7, 216, 174, 120, 181, 61, 217, 218, 14, 219, 57, 58, 220, 221, 222, 223, 72, 213, 224, 225, 5, 226, 227, 3, 219, 228, 229, 6, 219, 230, 175, 231, 232, 233, 5, 175, 234, 61, 235, 72, 8, 236, 237, 238, 239, 240, 192, 241, 34, 7, 54, 242, 243, 244, 245, 246, 247, 2, 250, 92, 4, 120, 98, 250, 211, 3, 181, 191, 180, 3, 103, 249, 204, 4, 87, 88, 91, 90, 31, 213, 299, 90, 300, 301, 302, 303, 304, 305, 212, 306, 198, 307, 158, 308, 246, 309, 155, 133, 310, 311, 312, 313, 314, 315, 34, 316, 317, 318, 156, 157, 3, 299, 322, 26, 8, 216, 92, 105, 71, 320, 200, 201, 107, 4, 120, 121, 114, 113, 7, 216, 92, 105, 343, 340, 344, 311, 7, 216, 92, 105, 71, 320, 200, 201, 9, 120, 121, 345, 346, 111, 112, 113, 114, 115, 6, 336, 337, 342, 338, 212, 103, 3, 339, 341, 340, 2, 334, 335, 2, 174, 350, 1, 353, 1, 249, 19, 354, 242, 172, 271, 364, 91, 90, 368, 173, 370, 371, 171, 375, 197, 379, 382, 384, 386, 387, 1, 352, 3, 352, 353, 26, 5, 493, 172, 271, 494, 373, 5, 495, 496, 497, 498, 499, 7, 356, 503, 504, 359, 505, 49, 357, 5, 356, 503, 504, 49, 357, 6, 356, 503, 504, 359, 49, 357, 7, 356, 503, 394, 504, 359, 49, 357, 21, 671, 672, 673, 674, 182, 13, 675, 676, 677, 245, 33, 678, 679, 680, 681, 46, 682, 683, 684, 32, 25, 12, 134, 216, 352, 686, 98, 339, 687, 688, 689, 105, 690, 115, 4, 212, 687, 688, 134, 5, 356, 503, 696, 697, 698, 21, 134, 216, 699, 687, 688, 689, 105, 686, 352, 98, 339, 92, 700, 691, 342, 690, 250, 115, 212, 344, 692, 2, 687, 688, 4, 134, 687, 688, 339, 3, 216, 352, 339, 6, 134, 216, 352, 687, 688, 339, 3, 134, 216, 352, 1, 698, 4, 688, 352, 339, 115, 3, 688, 352, 339, 7, 686, 134, 699, 687, 688, 339, 250, 3, 687, 688, 115, 4, 687, 688, 134, 115, 6, 134, 686, 699, 687, 688, 92, 8, 134, 686, 699, 689, 105, 687, 688, 92, 9, 134, 686, 699, 689, 105, 687, 688, 92, 339, 1, 711, 6, 134, 686, 699, 687, 688, 690, 6, 134, 689, 105, 690, 687, 688, 8, 134, 686, 689, 105, 690, 687, 688, 250, 7, 134, 689, 105, 690, 687, 688, 250, 6, 134, 92, 700, 687, 688, 339, 5, 134, 686, 92, 687, 688, 2, 689, 134, 4, 687, 688, 689, 105, 5, 687, 688, 689, 105, 339, 3, 250, 115, 687, 6, 134, 686, 92, 250, 687, 688, 8, 134, 699, 689, 105, 92, 250, 687, 688, 3, 250, 687, 688, 5, 250, 687, 688, 115, 686, 5, 687, 688, 250, 686, 352, 6, 687, 688, 250, 686, 352, 134, 1, 720, 6, 134, 686, 699, 687, 688, 339, 3, 134, 344, 115, 5, 134, 689, 105, 344, 115, 3, 134, 687, 688, 2, 134, 686, 4, 134, 687, 688, 344, 7, 134, 687, 688, 689, 105, 344, 115, 5, 134, 687, 688, 689, 105, 6, 134, 687, 688, 689, 105, 344, 9, 134, 686, 687, 688, 689, 105, 339, 344, 692, 1, 92, 6, 134, 92, 700, 344, 692, 686, 2, 92, 700, 5, 92, 700, 134, 687, 688, 1, 700, 5, 134, 92, 700, 344, 692, 7, 212, 134, 687, 688, 689, 105, 692, 1, 342, 3, 342, 105, 352, 2, 342, 691, 3, 342, 691, 689, 1, 691, 5, 212, 134, 687, 688, 691, 2, 352, 689, 2, 689, 105, 3, 689, 105, 691, 2, 691, 689, 4, 134, 686, 687, 688, 2, 134, 344, 3, 134, 344, 692, 4, 134, 700, 687, 688, 5, 134, 686, 700, 687, 688, 7, 212, 134, 700, 92, 687, 688, 339, 8, 212, 134, 700, 92, 687, 688, 339, 250, 5, 134, 98, 687, 688, 686, 4, 687, 688, 92, 692, 4, 687, 688, 92, 134, 7, 134, 105, 687, 688, 690, 689, 692, 6, 134, 689, 105, 687, 688, 690, 6, 134, 92, 687, 688, 105, 690, 4, 134, 689, 105, 690, 5, 687, 688, 98, 92, 115, 4, 687, 688, 98, 92, 5, 688, 687, 98, 92, 115, 4, 688, 687, 98, 92, 7, 134, 689, 105, 687, 688, 690, 352, 7, 134, 92, 344, 689, 105, 687, 688, 9, 134, 92, 344, 689, 105, 687, 688, 686, 115, 5, 687, 688, 686, 339, 250, 4, 134, 689, 105, 92, 3, 686, 339, 250, 4, 687, 688, 98, 115, 3, 687, 688, 98, 8, 134, 689, 105, 687, 688, 352, 339, 115, 7, 134, 689, 105, 687, 688, 352, 339, 2, 688, 687, 5, 134, 686, 688, 687, 115, 4, 134, 686, 688, 687, 4, 134, 92, 689, 105, 6, 134, 92, 689, 105, 687, 98, 7, 134, 92, 689, 105, 688, 98, 115, 6, 134, 92, 216, 352, 689, 105, 8, 216, 688, 687, 352, 134, 689, 105, 115, 6, 216, 688, 687, 134, 689, 105, 7, 216, 688, 687, 352, 134, 689, 105, 4, 134, 105, 687, 688, 9, 134, 344, 689, 105, 687, 688, 352, 339, 115, 9, 134, 98, 92, 216, 687, 688, 689, 105, 690, 6, 134, 687, 688, 689, 105, 690, 2, 98, 339, 4, 687, 688, 352, 339, 6, 92, 686, 687, 688, 339, 134, 3, 342, 689, 105, 5, 342, 689, 105, 687, 688, 5, 342, 92, 687, 688, 692, 4, 342, 92, 687, 688, 5, 342, 92, 688, 687, 689, 6, 134, 105, 686, 687, 688, 115, 7, 216, 352, 134, 687, 688, 689, 105, 6, 216, 134, 687, 688, 689, 105, 7, 92, 686, 134, 689, 105, 687, 688, 7, 212, 134, 700, 699, 687, 688, 692, 6, 212, 691, 134, 687, 688, 692, 6, 134, 689, 105, 687, 688, 98, 6, 134, 105, 689, 688, 687, 98, 5, 134, 686, 687, 688, 690, 3, 689, 105, 92, 8, 134, 691, 92, 686, 687, 688, 689, 105, 3, 92, 689, 105, 4, 92, 689, 105, 690, 5, 92, 691, 689, 105, 692, 7, 134, 686, 691, 92, 687, 688, 690, 7, 92, 687, 688, 686, 689, 105, 339, 2, 134, 92, 5, 134, 92, 98, 689, 105, 7, 134, 92, 689, 105, 687, 688, 692, 9, 134, 92, 689, 105, 352, 687, 688, 115, 692, 7, 134, 92, 689, 105, 352, 687, 688, 2, 342, 92, 7, 342, 92, 686, 689, 105, 687, 688, 8, 342, 92, 686, 134, 689, 105, 687, 688, 9, 342, 92, 134, 344, 689, 105, 687, 688, 692, 10, 342, 92, 134, 344, 686, 689, 105, 687, 688, 115, 1, 686, 5, 134, 344, 692, 691, 342, 9, 134, 691, 342, 344, 692, 687, 688, 689, 105, 5, 134, 691, 342, 687, 688, 2, 691, 342, 7, 134, 689, 105, 687, 688, 344, 115, 5, 134, 689, 105, 687, 688, 6, 134, 686, 689, 105, 687, 688, 8, 134, 689, 105, 690, 687, 688, 250, 352, 7, 134, 689, 105, 92, 686, 687, 688, 8, 134, 689, 105, 92, 688, 687, 115, 339, 7, 134, 689, 105, 92, 688, 687, 339, 5, 134, 687, 688, 344, 115, 4, 134, 687, 688, 115, 5, 686, 687, 688, 115, 250, 6, 686, 134, 687, 688, 115, 250, 6, 686, 687, 688, 115, 250, 339, 7, 342, 92, 686, 105, 689, 688, 687, 8, 342, 92, 700, 105, 689, 687, 688, 115, 10, 342, 92, 700, 134, 105, 689, 687, 688, 115, 344, 9, 342, 92, 700, 134, 105, 689, 687, 688, 115, 5, 134, 686, 339, 687, 688, 6, 134, 686, 339, 687, 688, 250, 5, 134, 686, 688, 98, 115, 4, 134, 686, 688, 98, 7, 134, 686, 688, 98, 115, 250, 339, 3, 687, 688, 216, 4, 687, 688, 352, 134, 3, 687, 688, 134, 8, 216, 352, 98, 134, 687, 688, 689, 105, 3, 92, 134, 212, 6, 700, 686, 687, 688, 339, 342, 7, 700, 686, 134, 687, 688, 339, 342, 8, 700, 686, 134, 687, 688, 689, 105, 342, 7, 700, 686, 687, 688, 689, 105, 342, 6, 700, 686, 134, 687, 688, 342, 5, 700, 686, 687, 688, 342, 6, 134, 686, 92, 342, 687, 688, 5, 700, 134, 212, 692, 339, 8, 134, 686, 92, 700, 687, 688, 689, 105, 5, 92, 689, 105, 687, 688, 9, 134, 686, 92, 700, 687, 688, 689, 105, 690, 5, 794, 795, 796, 797, 798, 13, 800, 39, 801, 802, 507, 803, 197, 804, 805, 806, 191, 807, 808, 3, 809, 810, 811, 2, 250, 115, 21, 812, 813, 809, 340, 45, 249, 143, 720, 814, 341, 815, 242, 816, 817, 209, 818, 819, 820, 821, 725, 822, 2, 816, 817, 3, 105, 828, 830, 4, 105, 828, 830, 353, 4, 507, 603, 245, 805, 2, 836, 700, 16, 847, 848, 849, 850, 851, 852, 853, 854, 855, 856, 857, 858, 859, 860, 861, 862, 20, 863, 864, 865, 302, 103, 866, 867, 846, 198, 868, 869, 72, 870, 29, 871, 872, 873, 874, 712, 875, 12, 878, 105, 828, 830, 353, 879, 880, 881, 882, 211, 813, 883, 4, 216, 92, 878, 686, 3, 833, 831, 116, 1, 116, 3, 116, 831, 727, 2, 116, 727, 2, 116, 831, 9, 296, 103, 339, 174, 832, 98, 182, 116, 727, 10, 296, 103, 339, 174, 832, 98, 182, 116, 833, 831, 9, 296, 103, 339, 174, 832, 212, 98, 182, 116, 5, 835, 211, 175, 40, 182, 8, 365, 421, 393, 523, 524, 525, 526, 527, 9, 930, 813, 931, 191, 493, 141, 830, 727, 71, 3, 970, 216, 92, 7, 361, 390, 396, 508, 509, 422, 510, 8, 912, 214, 175, 973, 71, 974, 311, 975, 3, 107, 903, 914, 3, 107, 903, 913, 3, 107, 903, 910, 2, 107, 903, 3, 107, 903, 915, 3, 107, 903, 907, 3, 107, 903, 906, 3, 107, 903, 904, 2, 107, 908, 3, 107, 903, 884, 3, 107, 903, 905, 4, 107, 903, 910, 905, 4, 107, 903, 913, 884, 4, 107, 903, 905, 884, 4, 107, 903, 915, 911, 3, 107, 903, 208, 28, 362, 411, 412, 404, 413, 414, 402, 403, 415, 416, 395, 396, 397, 391, 398, 399, 400, 405, 401, 417, 406, 418, 407, 408, 419, 420, 409, 410, 24, 369, 579, 580, 581, 582, 583, 584, 585, 586, 587, 588, 589, 590, 591, 592, 593, 594, 595, 596, 597, 598, 599, 600, 601, 2, 31, 214, 4, 31, 214, 965, 966, 4, 31, 214, 959, 903, 4, 31, 214, 963, 903, 3, 31, 214, 962, 3, 31, 214, 957, 3, 31, 214, 304, 5, 31, 214, 964, 903, 953, 4, 31, 214, 958, 903, 4, 31, 214, 960, 903, 3, 31, 214, 951, 3, 31, 214, 956, 3, 31, 214, 217, 4, 31, 214, 959, 952, 5, 31, 214, 955, 966, 965, 3, 31, 214, 954, 18, 376, 604, 605, 432, 606, 607, 608, 431, 609, 610, 611, 612, 514, 613, 614, 615, 616, 617, 2, 937, 940, 3, 937, 940, 935, 3, 937, 938, 935, 3, 38, 937, 938, 2, 38, 934, 4, 933, 939, 937, 938, 4, 935, 936, 940, 937, 2, 903, 942, 1, 933, 4, 38, 935, 937, 938, 2, 38, 40, 2, 38, 939, 2, 903, 941, 14, 383, 647, 435, 648, 649, 434, 650, 651, 652, 653, 654, 655, 656, 657, 14, 380, 635, 509, 636, 433, 637, 638, 639, 640, 641, 642, 643, 644, 616, 6, 436, 627, 629, 630, 600, 365, 10, 299, 827, 976, 977, 978, 306, 670, 979, 980, 981, 1, 174, 2, 812, 822, 2, 116, 926, 2, 120, 121, 4, 174, 286, 982, 333, 3, 174, 286, 333, 2, 45, 842, 2, 983, 984, 2, 172, 382, 8, 242, 331, 332, 191, 347, 348, 349, 42, 5, 174, 880, 350, 938, 225, 1, 45, 10, 700, 998, 249, 999, 5, 1000, 1001, 1002, 1003, 814, 2, 98, 971, 2, 831, 1005, 4, 182, 971, 972, 211, 2, 878, 249, 4, 878, 216, 92, 98, 4, 356, 503, 504, 49, 2, 42, 354, 7, 54, 103, 312, 53, 116, 48, 47, 2, 45, 212, 8, 293, 51, 1035, 1036, 350, 837, 1037, 1038, 8, 224, 296, 174, 993, 828, 340, 991, 350, 2, 296, 213, 13, 54, 42, 192, 988, 331, 332, 191, 347, 348, 349, 989, 992, 990, 4, 1037, 350, 1038, 938, 2, 54, 1061, 6, 55, 1061, 1062, 683, 315, 1063 };
JS_OUT static uint8_t C[2331];
JS_OUT static V G[249];
#define PT_402 G[0]
#define cl_403 G[1]
#define smooth_404 G[2]
#define draw_405 G[3]
#define DARK_451 G[4]
#define LIGHT_452 G[5]
#define HALF_453 G[6]
#define PT_454 G[7]
#define cl_456 G[8]
#define mix_457 G[9]
#define ease_458 G[10]
#define px_459 G[11]
#define py_460 G[12]
#define DIGITS_461 G[13]
#define digit_462 G[14]
#define number_463 G[15]
#define disc_464 G[16]
#define bar_465 G[17]
#define ring_466 G[18]
#define part_467 G[19]
#define ball_470 G[20]
#define seconds_471 G[21]
#define COLORS_781 G[22]
#define GLOVES_782 G[23]
#define STYLE_783 G[24]
#define COLOR_784 G[25]
#define TRIM_785 G[26]
#define PARTS_786 G[27]
#define ATTR_787 G[28]
#define ENDS_788 G[29]
#define part_789 G[30]
#define of_790 G[31]
#define sliders_791 G[32]
#define palette_792 G[33]
#define col_793 G[34]
#define set_794 G[35]
#define MAN_795 G[36]
#define WOMAN_796 G[37]
#define copy_797 G[38]
#define change_798 G[39]
#define dice_799 G[40]
#define random_800 G[41]
#define ABC_801 G[42]
#define list_802 G[43]
#define fields_803 G[44]
#define isSlider_804 G[45]
#define code_805 G[46]
#define read_806 G[47]
#define hand_807 G[48]
#define STAND_912 G[49]
#define q_913 G[50]
#define M_914 G[51]
#define flip_915 G[52]
#define move_916 G[53]
#define both_917 G[54]
#define GUARD_918 G[55]
#define UP_919 G[56]
#define FISTS_920 G[57]
#define LIE_921 G[58]
#define DOWN_922 G[59]
#define LAND_923 G[60]
#define TUCK_924 G[61]
#define WHEEL_925 G[62]
#define HAND_926 G[63]
#define TOE_927 G[64]
#define HORSE_928 G[65]
#define FRONT_929 G[66]
#define RB_930 G[67]
#define G1_931 G[68]
#define CRAB_932 G[69]
#define HEADS_933 G[70]
#define W2_934 G[71]
#define GTR_935 G[72]
#define FLAT_936 G[73]
#define BACK_937 G[74]
#define made_938 G[75]
#define dance_939 G[76]
#define UPS_940 G[77]
#define cl_1055 G[78]
#define mix_1056 G[79]
#define soft_1057 G[80]
#define add_1058 G[81]
#define sub_1059 G[82]
#define dot_1060 G[83]
#define len_1061 G[84]
#define unit_1062 G[85]
#define cross_1063 G[86]
#define mid_1064 G[87]
#define HIP_1065 G[88]
#define CHEST_1066 G[89]
#define HEAD_1067 G[90]
#define SL_1068 G[91]
#define SR_1069 G[92]
#define EL_1070 G[93]
#define ER_1071 G[94]
#define HL_1072 G[95]
#define HR_1073 G[96]
#define PL_1074 G[97]
#define PR_1075 G[98]
#define KL_1076 G[99]
#define KR_1077 G[100]
#define FL_1078 G[101]
#define FR_1079 G[102]
#define NOSE_1080 G[103]
#define sizes_1081 G[104]
#define total_1082 G[105]
#define bend_1083 G[106]
#define place_1084 G[107]
#define rest_1085 G[108]
#define heart_1086 G[109]
#define between_1087 G[110]
#define at_1088 G[111]
#define BONES_1089 G[112]
#define APART_1090 G[113]
#define FIRM_1091 G[114]
#define make_1092 G[115]
#define pull_1093 G[116]
#define tick_1094 G[117]
#define frames_1095 G[118]
#define out_1096 G[119]
#define settle_1097 G[120]
#define put_1098 G[121]
#define copy_1099 G[122]
#define ROOT_1100 G[123]
#define WAY_1101 G[124]
#define IDEAL_1102 G[125]
#define WAS_1103 G[126]
#define SPOT_1104 G[127]
#define speeds_1105 G[128]
#define balloon_1106 G[129]
#define string_1107 G[130]
#define skirt_1108 G[131]
#define hangs_1109 G[132]
#define twin_1110 G[133]
#define still_1111 G[134]
#define P_1639 G[135]
#define Y_1640 G[136]
#define I_1641 G[137]
#define add_1642 G[138]
#define sub_1643 G[139]
#define dot_1644 G[140]
#define unit_1645 G[141]
#define len_1646 G[142]
#define mid_1647 G[143]
#define mix_1648 G[144]
#define cl_1649 G[145]
#define HOUSE_1652 G[146]
#define DARK_1653 G[147]
#define LIGHT_1654 G[148]
#define PALE_1655 G[149]
#define rgb_1656 G[150]
#define tint_1657 G[151]
#define lum_1658 G[152]
#define down_1659 G[153]
#define other_1660 G[154]
#define trim_1661 G[155]
#define TALL_1662 G[156]
#define g_1663 G[157]
#define S_1664 G[158]
#define ox_1665 G[159]
#define oy_1666 G[160]
#define at_1667 G[161]
#define line_1668 G[162]
#define area_1669 G[163]
#define ball_1670 G[164]
#define oval_1671 G[165]
#define bez_1672 G[166]
#define curve_1673 G[167]
#define some_1674 G[168]
#define headOf_1675 G[169]
#define on_1676 G[170]
#define cap_1677 G[171]
#define rings_1678 G[172]
#define smooth_1679 G[173]
#define mid2_1680 G[174]
#define step_1681 G[175]
#define SIDE_1682 G[176]
#define edge_1683 G[177]
#define LINE_1684 G[178]
#define HAIR_1685 G[179]
#define HATS_1686 G[180]
#define long_1687 G[181]
#define big_1688 G[182]
#define hangs_1689 G[183]
#define strand_1690 G[184]
#define tufts_1691 G[185]
#define BASE_1692 G[186]
#define TIPS_1693 G[187]
#define FRONT_1694 G[188]
#define DROP_1695 G[189]
#define hairTop_1696 G[190]
#define locks_1697 G[191]
#define seg_1698 G[192]
#define star_1699 G[193]
#define heart_1700 G[194]
#define eye_1701 G[195]
#define brow_1702 G[196]
#define nose_1703 G[197]
#define mouth_1704 G[198]
#define beard_1705 G[199]
#define ear_1706 G[200]
#define glasses_1707 G[201]
#define marks_1708 G[202]
#define face_1709 G[203]
#define phones_1710 G[204]
#define HOME_1711 G[205]
#define hat_1712 G[206]
#define torsoOf_1713 G[207]
#define under_1714 G[208]
#define hull_1715 G[209]
#define trunk_1716 G[210]
#define RAINBOW_1717 G[211]
#define SHIRT_1718 G[212]
#define SHOE_1719 G[213]
#define PANTS_1720 G[214]
#define leg_1721 G[215]
#define shoe_1722 G[216]
#define GRIP_1723 G[217]
#define hands_1724 G[218]
#define arm_1725 G[219]
#define body_1726 G[220]
#define hem_1727 G[221]
#define q0_1728 G[222]
#define cape_1729 G[223]
#define tie_1730 G[224]
#define hold_1731 G[225]
#define draw_1732 G[226]
#define camera_1733 G[227]
#define P_3361 G[228]
#define Y_3362 G[229]
#define V_3363 G[230]
#define M_3364 G[231]
#define mix_3366 G[232]
#define any_3367 G[233]
#define idle_3368 G[234]
#define rest_3369 G[235]
#define again_3370 G[236]
#define start_3371 G[237]
#define alive_3372 G[238]
#define BOXES_3373 G[239]
#define NOTHING_3374 G[240]
#define less_3375 G[241]
#define PAGE_3377 G[242]
#define LINES_3378 G[243]
#define jonemo_3379 G[244]
#define other_3380 G[245]
#define HOUR_NEAR_3383 G[246]
#define VIEW_3385 G[247]
#define soft_3387 G[248]
static float TAU_455;
static float EDGE_468;
static float BALL_469;
static float PI_1051;
static float TAU_1052;
static int G_1053;
static float DT_1054;
static float PI_1650;
static float TAU_1651;
static int R_3365;
static int E_3376;
static int FACE_S_3381;
static float OPENS_S_3382;
static float HEAD_3384;
static float TRIP_S_3386;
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
static V b80(V *E, V q_493, V i_494);
static V w80(V *E, int n, const V *A);
static V b79(V g_482, V n_483, V x_484, V y_485, float h_486, float pen_487, V ink_488, V r_489, V sx_490, V rim_491);
static V w79(V *E, int n, const V *A);
static V b81(V g_495, float v_496, V two_497, float x_498, V y_499, float h_500, V pen_501, V gap_502, V ink_503);
static V w81(V *E, int n, const V *A);
static V b82(V g_506, V x_507, V y_508, V r_509, V c_510);
static V w82(V *E, int n, const V *A);
static float b77(V a_478, float r_479);
static V w77(V *E, int n, const V *A);
static float b78(V a_480, float r_481);
static V w78(V *E, int n, const V *A);
static V b87(V g_547, V a_548, V r_549);
static V w87(V *E, int n, const V *A);
static float b74(V v_472);
static V w74(V *E, int n, const V *A);
static float b76(V v_476);
static V w76(V *E, int n, const V *A);
static float b75(float a_473, float b_474, float k_475);
static V w75(V *E, int n, const V *A);
static V b85(V g_523, float a_524, V f_525);
static V w85(V *E, int n, const V *A);
static V b84(V g_517, V x_518, V y_519, V r_520, V w_521, V c_522);
static V w84(V *E, int n, const V *A);
static V b89(V *E);
static V w89(V *E, int n, const V *A);
static V b83(V g_511, V a_512, V r0_513, V r1_514, V pen_515, V c_516);
static V w83(V *E, int n, const V *A);
static V b88(V g_550, V how_551, V glide_552, float s_553, V from_554);
static V w88(V *E, int n, const V *A);
static V b86(V g_527, V t_528, float x_529, V y_530, float e_531, V ink_532);
static V w86(V *E, int n, const V *A);
static V b97(V *E, V w_603);
static V w97(V *E, int n, const V *A);
static V b96(V *E, V g_592, V a_593, float tip_594, V U_595, V full_596);
static V w96(V *E, int n, const V *A);
static V b98(V *E, V g_606, V s_607);
static V w98(V *E, int n, const V *A);
static V b99(V *E, V g_612, V s_613);
static V w99(V *E, int n, const V *A);
static V b101(V *E);
static V w101(V *E, int n, const V *A);
static V b100(V *E, V g_616, V s_617);
static V w100(V *E, int n, const V *A);
static V b103(V *E, V v_630, V i_631);
static V w103(V *E, int n, const V *A);
static V b102(V *E, V g_624, V s_625);
static V w102(V *E, int n, const V *A);
static V b104(V *E, float i_632, V target_633);
static V w104(V *E, int n, const V *A);
static V b106(V *E, V v_661, V i_662);
static V w106(V *E, int n, const V *A);
static V b108(V *E, V i_675);
static V w108(V *E, int n, const V *A);
static V b109(V *E, V i_676, V j_677, V k_678);
static V w109(V *E, int n, const V *A);
static V b107(V *E, V e_665);
static V w107(V *E, int n, const V *A);
static V b105(V *E, V g_648, V s_649);
static V w105(V *E, int n, const V *A);
static V b91(V g_584, V H_585, V ink_586, V back_587);
static V w91(V *E, int n, const V *A);
static float b92(V *E, float q_588);
static V w92(V *E, int n, const V *A);
static V b93(V *E);
static V w93(V *E, int n, const V *A);
static V b94(V v_590);
static V w94(V *E, int n, const V *A);
static V b95(V *E);
static V w95(V *E, int n, const V *A);
static V b110(V *E, V dt_682);
static V w110(V *E, int n, const V *A);
static V b111(V *E, V g_686);
static V w111(V *E, int n, const V *A);
static V b90(V opt_561);
static V w90(V *E, int n, const V *A);
static V part53(void);
static V part54(void);
static V part55(void);
static V part56(void);
static V part57(void);
static V part58(void);
static void s112(void);
static V b126(V a_823);
static V w126(V *E, int n, const V *A);
static bool b116(V *E, V p_809);
static V w116(V *E, int n, const V *A);
static V b115(V id_808);
static V w115(V *E, int n, const V *A);
static V b117(V id_810, V name_811);
static V w117(V *E, int n, const V *A);
static bool b119(V a_813);
static V w119(V *E, int n, const V *A);
static V b118(V p_812);
static V w118(V *E, int n, const V *A);
static V b123(V a_822);
static V w123(V *E, int n, const V *A);
static V b122(V id_818, V style_819, V c_820, V more_821);
static V w122(V *E, int n, const V *A);
static V b121(V pal_816, V hex_817);
static V w121(V *E, int n, const V *A);
static V b124();
static V w124(V *E, int n, const V *A);
static V b125();
static V w125(V *E, int n, const V *A);
static V b127(V av_824, V id_825, V attr_826, V v_827);
static V w127(V *E, int n, const V *A);
static float b129(V *E);
static V w129(V *E, int n, const V *A);
V js_dice(V);
static V b128(float seed_833);
static V w128(V *E, int n, const V *A);
static float b131(V *E, float n_845);
static V w131(V *E, int n, const V *A);
static float b132(V *E, float w_846);
static V w132(V *E, int n, const V *A);
static V b133(V *E, V l_847);
static V w133(V *E, int n, const V *A);
static V b134(V *E, V id_850, V p_901);
static V w134(V *E, int n, const V *A);
static V b135(V *E, V id_852, float chance_853);
static V w135(V *E, int n, const V *A);
static V b130(V seed_836);
static V w130(V *E, int n, const V *A);
static V b138(V *E, V a_856);
static V w138(V *E, int n, const V *A);
static V b137(V p_855);
static V w137(V *E, int n, const V *A);
static V b136(V l_854);
static V w136(V *E, int n, const V *A);
static bool b148(V p_870);
static V w148(V *E, int n, const V *A);
static bool b144(V k_862);
static V w144(V *E, int n, const V *A);
static V b147(V text_866);
static V w147(V *E, int n, const V *A);
static V b120(V p_814, V attr_815);
static V w120(V *E, int n, const V *A);
static bool b139(V p_857);
static V w139(V *E, int n, const V *A);
static bool b140(V p_858);
static V w140(V *E, int n, const V *A);
static V b141(V p_859);
static V w141(V *E, int n, const V *A);
static V b142(V p_860);
static V w142(V *E, int n, const V *A);
static bool b143(V p_861);
static V w143(V *E, int n, const V *A);
static V b146(V *E, V p_909);
static V w146(V *E, int n, const V *A);
static V b145(V av_863);
static V w145(V *E, int n, const V *A);
static V b149(V av_876);
static V w149(V *E, int n, const V *A);
static V b150(V av_877, V id_878, V attr_879);
static V w150(V *E, int n, const V *A);
static V b151(V av_880, V id_881);
static V w151(V *E, int n, const V *A);
static V b152(V av_882, V id_883);
static V w152(V *E, int n, const V *A);
static V b153(V av_884, V id_885);
static V w153(V *E, int n, const V *A);
static V part59(void);
static void s154(void);
static float b165(V *E, float a_970, float b_971);
static V w165(V *E, int n, const V *A);
static V b166(V *E);
static V w166(V *E, int n, const V *A);
static V b168(V *E, V m_981);
static V w168(V *E, int n, const V *A);
static V b157(V p_993);
static V w157(V *E, int n, const V *A);
static V b167(V *E);
static V w167(V *E, int n, const V *A);
static V b169(V *E, V P_982, V dt_983);
static V w169(V *E, int n, const V *A);
static V b158(V P_942);
static V w158(V *E, int n, const V *A);
static V b170();
static V w170(V *E, int n, const V *A);
static V b164(V seed_959);
static V w164(V *E, int n, const V *A);
static V b160(V p_1020);
static V w160(V *E, int n, const V *A);
static V b159(V id_943, V name_944, V group_945, V keys_946, V more_947);
static V w159(V *E, int n, const V *A);
static V b162(V *E, V p_1025);
static V w162(V *E, int n, const V *A);
static V b161(V len_950, V keys_951, V on_952);
static V w161(V *E, int n, const V *A);
static V b163(V p_1038);
static V w163(V *E, int n, const V *A);
static bool b172(V *E, V m_992);
static V w172(V *E, int n, const V *A);
static V b171(V id_991);
static V w171(V *E, int n, const V *A);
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
static void s173(void);
static float b177(float a_1115, float b_1116, float k_1117);
static V w177(V *E, int n, const V *A);
static V b186(V av_1134);
static V w186(V *E, int n, const V *A);
static V b180(V a_1122, V b_1123);
static V w180(V *E, int n, const V *A);
static float b182(V a_1126);
static V w182(V *E, int n, const V *A);
static V b183(V a_1127, V or_1128);
static V w183(V *E, int n, const V *A);
static V b179(V a_1119, V b_1120, float k_1121);
static V w179(V *E, int n, const V *A);
static float b181(V a_1124, V b_1125);
static V w181(V *E, int n, const V *A);
static V b184(V a_1130, V b_1131);
static V w184(V *E, int n, const V *A);
static V b188(V a_1143, V t_1144, float l_1145, V pole_1146);
static V w188(V *E, int n, const V *A);
static float b176(float v_1112, float a_1113, float b_1114);
static V w176(V *E, int n, const V *A);
static V b190(V i_1196, V D_1197);
static V w190(V *E, int n, const V *A);
static V b189(V P_1150, V D_1151);
static V w189(V *E, int n, const V *A);
static float b193(V *E, V v_1204, V i_1205);
static V w193(V *E, int n, const V *A);
static V b192(V a_1199, V b_1200, V k_1201);
static V w192(V *E, int n, const V *A);
static float b178(float k_1118);
static V w178(V *E, int n, const V *A);
static float b191(V q_1198);
static V w191(V *E, int n, const V *A);
static V b194(V M_1206, float t_1207, V D_1208, V carry_1209);
static V w194(V *E, int n, const V *A);
static V b195(V D_1227);
static V w195(V *E, int n, const V *A);
static V b196(V D_1228);
static V w196(V *E, int n, const V *A);
static V b198(V *E, V a_1231);
static V w198(V *E, int n, const V *A);
static V b200(V v_1235);
static V w200(V *E, int n, const V *A);
static V b199(V *E, V M_1233, V then_1234);
static V w199(V *E, int n, const V *A);
static V b202(V *E, V s_1239, V i_1240);
static V w202(V *E, int n, const V *A);
static bool b203(V s_1243);
static V w203(V *E, int n, const V *A);
static V b216(V r_1306, V u_1307, V or_1308);
static V w216(V *E, int n, const V *A);
static V b215(V q_1301, V D_1302);
static V w215(V *E, int n, const V *A);
static V b219(V a_1315, V F_1316, float x_1317, float y_1318, float z_1319, float k_1320);
static V w219(V *E, int n, const V *A);
static V b217(V F_1309, V v_1310, float k_1311);
static V w217(V *E, int n, const V *A);
static V b220(V a_1326, V b_1327);
static V w220(V *E, int n, const V *A);
static V b221(V u_1329, V a_1330, V was_1331, V most_1332);
static V w221(V *E, int n, const V *A);
static V b222(V s_1334);
static V w222(V *E, int n, const V *A);
static V b224();
static V w224(V *E, int n, const V *A);
static V b223(V s_1346, V f_1347, V F_1348, V D_1349);
static V w223(V *E, int n, const V *A);
static V b225(V H_1407, V f_1408, V q_1409);
static V w225(V *E, int n, const V *A);
static V b226(V B_1434, V G0_1435);
static V w226(V *E, int n, const V *A);
static V b218(V B_1312);
static V w218(V *E, int n, const V *A);
static V b201(V *E);
static V w201(V *E, int n, const V *A);
static V b204(V *E, V p_1244);
static V w204(V *E, int n, const V *A);
static V b205(V *E, V p_1250);
static V w205(V *E, int n, const V *A);
static V b206(V *E);
static V w206(V *E, int n, const V *A);
static V b211(V *E, V v_1276, V i_1277);
static V w211(V *E, int n, const V *A);
static V b212(V v_1278);
static V w212(V *E, int n, const V *A);
static V b213();
static V w213(V *E, int n, const V *A);
static V b214(V a_1279);
static V w214(V *E, int n, const V *A);
static V b209(V a_1252, V b_1253, float l_1254, V both_1255);
static V w209(V *E, int n, const V *A);
static V b210(V B_1261);
static V w210(V *E, int n, const V *A);
static V b207(V *E, V dt_1251);
static V w207(V *E, int n, const V *A);
static V b208(V *E);
static V w208(V *E, int n, const V *A);
static V b197(V av_1229);
static V w197(V *E, int n, const V *A);
static V b228(V *E);
static V w228(V *E, int n, const V *A);
static V b229(V *E);
static V w229(V *E, int n, const V *A);
static V b227(V B_1444, V av_1445);
static V w227(V *E, int n, const V *A);
static V b231();
static V w231(V *E, int n, const V *A);
static V b230(V av_1451, V move_1452, float t_1453, V show_1454);
static V w230(V *E, int n, const V *A);
static V b185(V a_1132, V b_1133);
static V w185(V *E, int n, const V *A);
static V b187(V D_1142);
static V w187(V *E, int n, const V *A);
static void s232(void);
static V b244(V p_1754, V w_1755, V c_1756, V close_1757);
static V w244(V *E, int n, const V *A);
static V b245(V p_1759, V c_1760, V round_1761);
static V w245(V *E, int n, const V *A);
static V b246(V x_1763, V y_1764, V r_1765, V c_1766);
static V w246(V *E, int n, const V *A);
static V b247(V x_1767, V y_1768, V a_1769, V b_1770, V turn_1771, V c_1772);
static V w247(V *E, int n, const V *A);
static V b255(V *E, V v_1833);
static V w255(V *E, int n, const V *A);
static V b243(V p_1753);
static V w243(V *E, int n, const V *A);
static V b256(V *E, float x_1834, float y_1835);
static V w256(V *E, int n, const V *A);
static V b257(V *E, float x_1836, float y_1837, float z_1838);
static V w257(V *E, int n, const V *A);
static V b258(V *E, V x_1839, V y_1840, V z_1841);
static V w258(V *E, int n, const V *A);
static V b254(V B_1812);
static V w254(V *E, int n, const V *A);
static V b259(V H_1844, V x_1845, V y_1846, float size_1847, V fn_1848, V z_1849);
static V w259(V *E, int n, const V *A);
static V b261(V *E, V q_1879);
static V w261(V *E, int n, const V *A);
static V b262(V q_1881);
static V w262(V *E, int n, const V *A);
static float b263(V *E, float a_1883);
static V w263(V *E, int n, const V *A);
static V b264(V *E, V q_1884);
static V w264(V *E, int n, const V *A);
static V b260(V H_1855, V height_1856, float fat_1857, V c_1858, V under_1859);
static V w260(V *E, int n, const V *A);
static V b266(V *E, V p_2927);
static V w266(V *E, int n, const V *A);
static V b267(V __1897, V i_1898);
static V w267(V *E, int n, const V *A);
static V b268(V *E, V e_1899);
static V w268(V *E, int n, const V *A);
static V b265(V H_1889, V list_1890, V c_1891);
static V w265(V *E, int n, const V *A);
static V b278(float v_1935);
static V w278(V *E, int n, const V *A);
static V b279(float v_1936);
static V w279(V *E, int n, const V *A);
static V b281(V *E, V at_1950, V n_1951, float step_1952, float w_1953, V more_1954);
static V w281(V *E, int n, const V *A);
static V b282(V a_1955, V y_1956, float r_1957);
static V w282(V *E, int n, const V *A);
static V b280(V av_1937, V D_1938);
static V w280(V *E, int n, const V *A);
static float b284(V *E, V j_1996);
static V w284(V *E, int n, const V *A);
static V b236(V *E, V i_1735);
static V w236(V *E, int n, const V *A);
static V b235(V h_1734);
static V w235(V *E, int n, const V *A);
static V b238(V *E, V v_1741, V i_1742);
static V w238(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b237(V a_1736, V b_1737, V k_1738);
static V w237(V *E, int n, const V *A);
V js_lum(V);
static float b239(V h_1743);
static V w239(V *E, int n, const V *A);
static V b240(V h_1747, V k_1748);
static V w240(V *E, int n, const V *A);
static V b283(V s_1981, V c_1982);
static V w283(V *E, int n, const V *A);
static float b286(V *E, V j_2016);
static V w286(V *E, int n, const V *A);
static float b287(V *E, V j_2020);
static V w287(V *E, int n, const V *A);
static V b285(V tips_2003, V base_2004, float bend_2005);
static V w285(V *E, int n, const V *A);
static V b289(V *E, V v_2033);
static V w289(V *E, int n, const V *A);
static V b290(V *E, V t_2088);
static V w290(V *E, int n, const V *A);
static V b291(V *E, V t_2089);
static V w291(V *E, int n, const V *A);
static V b292(V *E, V t_2092, V i_2093);
static V w292(V *E, int n, const V *A);
static V b293(V *E, V t_2095);
static V w293(V *E, int n, const V *A);
static V b294(V *E, V t_2096, V i_2097);
static V w294(V *E, int n, const V *A);
static V b295(V *E, V t_2098);
static V w295(V *E, int n, const V *A);
static V b296(V *E, V t_2102);
static V w296(V *E, int n, const V *A);
static V b270(V a_1919, V b_1920);
static V w270(V *E, int n, const V *A);
static V b269(V p_1906, float n_1907);
static V w269(V *E, int n, const V *A);
static V b288(V B_2021, V H_2022, V back_2023);
static V w288(V *E, int n, const V *A);
static V b299(V c_2109, V w_2110, V p_2967);
static V w299(V *E, int n, const V *A);
static V b301(float r_2118);
static V w301(V *E, int n, const V *A);
static V b241(V h_1749);
static V w241(V *E, int n, const V *A);
static V b300(float r_2113, float k_2114);
static V w300(V *E, int n, const V *A);
static V b302(V kind_2119, V m_2120, V c_2121, V skin_2122, float shut_2123, V look_2124);
static V w302(V *E, int n, const V *A);
static V b303(V kind_2139, V m_2140, V c_2141);
static V w303(V *E, int n, const V *A);
static V b304(V kind_2143, V c_2144, V dark_2145);
static V w304(V *E, int n, const V *A);
static V b306(V *E, V w_2153, float h_2154, V y_2155, V teeth_2156);
static V w306(V *E, int n, const V *A);
static V b305(V kind_2146, V c_2147, V ink_2148, float open_2149);
static V w305(V *E, int n, const V *A);
static V b271(float a_1921, V l_1922);
static V w271(V *E, int n, const V *A);
static V b309(V *E, V a_2168);
static V w309(V *E, int n, const V *A);
static V b308(V top_2166, V side_2167);
static V w308(V *E, int n, const V *A);
static V b310(V *E);
static V w310(V *E, int n, const V *A);
static V b311(V *E, V t_2172);
static V w311(V *E, int n, const V *A);
static V b312(V *E);
static V w312(V *E, int n, const V *A);
static V b313(V *E);
static V w313(V *E, int n, const V *A);
static V b314(V *E);
static V w314(V *E, int n, const V *A);
static V b315(V *E, V p_3003);
static V w315(V *E, int n, const V *A);
static V b316(V *E, V q_2181);
static V w316(V *E, int n, const V *A);
static V b307(V B_2159, V H_2160, V L_2161);
static V w307(V *E, int n, const V *A);
static V b317(V B_2182, V H_2183, float m_2184, V near_2185);
static V w317(V *E, int n, const V *A);
static V b319(V *E);
static V w319(V *E, int n, const V *A);
static V b320(V *E, V p_3004);
static V w320(V *E, int n, const V *A);
static bool b321(V q_2211);
static V w321(V *E, int n, const V *A);
static V b322(V *E, V q_2212);
static V w322(V *E, int n, const V *A);
static V b323(V *E);
static V w323(V *E, int n, const V *A);
static V b318(V B_2193, V H_2194);
static V w318(V *E, int n, const V *A);
static V b325(V *E);
static V w325(V *E, int n, const V *A);
static V b324(V B_2221, V H_2222, V skin_2223);
static V w324(V *E, int n, const V *A);
static V b327(V *E, V b_2238);
static V w327(V *E, int n, const V *A);
static V b328(V *E, V b_2239);
static V w328(V *E, int n, const V *A);
static V b330(V *E);
static V w330(V *E, int n, const V *A);
static V b329(V *E, V b_2240);
static V w329(V *E, int n, const V *A);
static V b332(V *E);
static V w332(V *E, int n, const V *A);
static V b331(V *E, V b_2242);
static V w331(V *E, int n, const V *A);
static V b334(V *E);
static V w334(V *E, int n, const V *A);
static V b333(V *E, V b_2246);
static V w333(V *E, int n, const V *A);
static V b336(V *E);
static V w336(V *E, int n, const V *A);
static V b335(V *E, V b_2252);
static V w335(V *E, int n, const V *A);
static V b326(V B_2232, V L_2233);
static V w326(V *E, int n, const V *A);
static V b338(V *E, float m_2265, float x_2266, float w_2267, float h_2268, float d_2269, V col_2270, float round_2271);
static V w338(V *E, int n, const V *A);
static V b339(V *E, V p_3044);
static V w339(V *E, int n, const V *A);
static V b340(V *E, V p_3045);
static V w340(V *E, int n, const V *A);
static V b341(V *E, V t_2302);
static V w341(V *E, int n, const V *A);
static V b342(V *E, V t_2304);
static V w342(V *E, int n, const V *A);
static V b337(V B_2254, V H_2255, V back_2256);
static V w337(V *E, int n, const V *A);
static V b242(V av_1750, V id_1751, V c_1752);
static V w242(V *E, int n, const V *A);
static V b344(V *E, float k_2322, V y_2323);
static V w344(V *E, int n, const V *A);
static V b346(V *E);
static V w346(V *E, int n, const V *A);
static V b345(V *E, V y_2324, V r_2325, V z0_2326, V col_2327, V hole_2328);
static V w345(V *E, int n, const V *A);
static V b348(V *E, V p_3054);
static V w348(V *E, int n, const V *A);
static V b347(V *E, float m_2329, V col_2330);
static V w347(V *E, int n, const V *A);
static V b349(V *E, V r_2343, V y_2344, V col_2345, float w_2346);
static V w349(V *E, int n, const V *A);
static V b350(V *E, float h_2351, float r_2352);
static V w350(V *E, int n, const V *A);
static V b351(V *E, V x_2360, V i_2361);
static V w351(V *E, int n, const V *A);
static float b352(V *E);
static V w352(V *E, int n, const V *A);
static float b353(V *E, float a_2365);
static V w353(V *E, int n, const V *A);
static float b354(V *E, float a_2366);
static V w354(V *E, int n, const V *A);
static float b355(V *E, V a_2367);
static V w355(V *E, int n, const V *A);
static V b356(V *E, V t_2371);
static V w356(V *E, int n, const V *A);
static V b357(V *E, V t_2385);
static V w357(V *E, int n, const V *A);
static V b358(V q_2386, V t_2387);
static V w358(V *E, int n, const V *A);
static float b359(V a_2388, V b_2389);
static V w359(V *E, int n, const V *A);
static V b361(V *E, V q_2392);
static V w361(V *E, int n, const V *A);
static V b360(V *E, V p_3061);
static V w360(V *E, int n, const V *A);
static V b362(V *E);
static V w362(V *E, int n, const V *A);
static V b363(V *E, V t_2407);
static V w363(V *E, int n, const V *A);
static V b364(V *E, V t_2427);
static V w364(V *E, int n, const V *A);
static V b365(V *E, V t_2431);
static V w365(V *E, int n, const V *A);
static V b250(V *E, V j_1793);
static V w250(V *E, int n, const V *A);
static V b249(V a_1786, V e_1787, V b_1788, float n_1789, float k_1790);
static V w249(V *E, int n, const V *A);
static V b366(V a_2433);
static V w366(V *E, int n, const V *A);
static V b367(V *E, V p_3101);
static V w367(V *E, int n, const V *A);
static V b343(V B_2305, V H_2306, V back_2307);
static V w343(V *E, int n, const V *A);
static float b369(V *E, float v_2460);
static V w369(V *E, int n, const V *A);
static V b370(V *E, V v_2461);
static V w370(V *E, int n, const V *A);
static V b371(V *E, V v_2462);
static V w371(V *E, int n, const V *A);
static V b372(V *E, float v_2467);
static V w372(V *E, int n, const V *A);
static V b373(V *E, V v_2468, V a_2469, V more_2470);
static V w373(V *E, int n, const V *A);
static V b374(V *E, V v_2476, float n_2477, V more_2478);
static V w374(V *E, int n, const V *A);
static V b368(V B_2445);
static V w368(V *E, int n, const V *A);
static float b377(V a_2494, V b_2495);
static V w377(V *E, int n, const V *A);
static float b378(V o_2496, V a_2497, V b_2498);
static V w378(V *E, int n, const V *A);
static V b376(V p_2491);
static V w376(V *E, int n, const V *A);
static V b380(V *E, V v_2513);
static V w380(V *E, int n, const V *A);
static V b379(V T_2502, V v0_2503, V v1_2504, float more_2505, V c_2506, float round_2507);
static V w379(V *E, int n, const V *A);
static V b382(V *E, V c_2538);
static V w382(V *E, int n, const V *A);
static V b387(V *E, V c_2585);
static V w387(V *E, int n, const V *A);
static V b253(V *E, V v_1809, V j_1810);
static V w253(V *E, int n, const V *A);
static V b252(V *E, float t_1806);
static V w252(V *E, int n, const V *A);
static V b251(V p_1800, V a_1801, V b_1802);
static V w251(V *E, int n, const V *A);
static V b388(V p_2590);
static V w388(V *E, int n, const V *A);
static V b386(V *E, V b_2573);
static V w386(V *E, int n, const V *A);
static V b385(V B_2558, V m_2559, V L_2560, V far_2561, V over_2562);
static V w385(V *E, int n, const V *A);
static V b384(V *E, V v_2554);
static V w384(V *E, int n, const V *A);
static V b383(V *E, V b_2539);
static V w383(V *E, int n, const V *A);
static V b381(V B_2528, V m_2529, V L_2530, V far_2531);
static V w381(V *E, int n, const V *A);
static V b390(V *E, V x0_2625, V y0_2626, V x1_2627, V y1_2628, V w_2629, V col_2630);
static V w390(V *E, int n, const V *A);
static V b391(V *E, V x_2631, V w_2632, V col_2633);
static V w391(V *E, int n, const V *A);
static V b389(V B_2600, V m_2601, V far_2602);
static V w389(V *E, int n, const V *A);
static V b393(V *E, V c_2661);
static V w393(V *E, int n, const V *A);
static V b394(V *E, V b_2662);
static V w394(V *E, int n, const V *A);
static V b395(V *E, V b_2663);
static V w395(V *E, int n, const V *A);
static V b375(V c_2490);
static V w375(V *E, int n, const V *A);
static V b396(V *E, V b_2664);
static V w396(V *E, int n, const V *A);
static V b397(V *E, V b_2680);
static V w397(V *E, int n, const V *A);
static V b392(V B_2650, V m_2651, V L_2652, V far_2653);
static V w392(V *E, int n, const V *A);
static V b399(V *E, V b_2687);
static V w399(V *E, int n, const V *A);
static V b401(V *E, V v_2701, V a_2702, V k_2703);
static V w401(V *E, int n, const V *A);
static V b402(V *E, V v_2705, float w_2706, V col_2707);
static V w402(V *E, int n, const V *A);
static V b403(V *E, V v_2712, V a_2713);
static V w403(V *E, int n, const V *A);
static V b404(V *E, V v_2721);
static V w404(V *E, int n, const V *A);
static V b405(V *E, float d_2731, V w_2732, V col_2733);
static V w405(V *E, int n, const V *A);
static V b400(V *E, V b_2689);
static V w400(V *E, int n, const V *A);
static V b398(V B_2681, V L_2682, V T_2683);
static V w398(V *E, int n, const V *A);
static V b407(V s_2765, V p_2766);
static V w407(V *E, int n, const V *A);
static V b408(V s_2767, V p_2768);
static V w408(V *E, int n, const V *A);
static V b406(V B_2757);
static V w406(V *E, int n, const V *A);
static bool b411(V s_2777);
static V w411(V *E, int n, const V *A);
static V b410(V B_2773);
static V w410(V *E, int n, const V *A);
static V b409(V b_2771, V i_2772);
static V w409(V *E, int n, const V *A);
static V b414(V *E, V v_2796);
static V w414(V *E, int n, const V *A);
static V b415(V *E, V v_2797, V fn_2798);
static V w415(V *E, int n, const V *A);
static V b416(V *E);
static V w416(V *E, int n, const V *A);
static V b417(V *E);
static V w417(V *E, int n, const V *A);
static V b418(V *E, V v0_2801, V v1_2802, float n_2803, float w_2804, V col_2805);
static V w418(V *E, int n, const V *A);
static V b419(V *E);
static V w419(V *E, int n, const V *A);
static V b420(V *E, V q_2818, float i_2819);
static V w420(V *E, int n, const V *A);
static V b421(V *E);
static V w421(V *E, int n, const V *A);
static V b413(V *E, V b_2785);
static V w413(V *E, int n, const V *A);
static V b412(V B_2782, V L_2783, V T_2784);
static V w412(V *E, int n, const V *A);
static V b423(V *E, float k_2836);
static V w423(V *E, int n, const V *A);
static V b424(V *E, V k_2837, V fn_2838);
static V w424(V *E, int n, const V *A);
static bool b425(V v_2844);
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
static V b422(V B_2822);
static V w422(V *E, int n, const V *A);
static V b432(V *E, V part_2874, V fn_2875);
static V w432(V *E, int n, const V *A);
static bool b433(V *E, V m_2876);
static V w433(V *E, int n, const V *A);
static bool b434(V *E, V m_2877);
static V w434(V *E, int n, const V *A);
static bool b435(V *E, V m_2878);
static V w435(V *E, int n, const V *A);
static V b298(V *E, V s_2107, float i_2108);
static V w298(V *E, int n, const V *A);
static V b297(V B_2104, V front_2105);
static V w297(V *E, int n, const V *A);
static V b437(V b_2881);
static V w437(V *E, int n, const V *A);
static V b436(V *E);
static V w436(V *E, int n, const V *A);
static V b440(V *E, V s_2883);
static V w440(V *E, int n, const V *A);
static V b439(V b_2882);
static V w439(V *E, int n, const V *A);
static V b438(V *E);
static V w438(V *E, int n, const V *A);
static V b442(V *E, V b_2885);
static V w442(V *E, int n, const V *A);
static V b443(V *E, V b_2886);
static V w443(V *E, int n, const V *A);
static V b444(V *E, V b_2887);
static V w444(V *E, int n, const V *A);
static V b445(V *E, V b_2889);
static V w445(V *E, int n, const V *A);
static V b446(V *E, V b_2892);
static V w446(V *E, int n, const V *A);
static V b447(V *E, V b_2894);
static V w447(V *E, int n, const V *A);
static V b448(V *E, V b_2895);
static V w448(V *E, int n, const V *A);
static V b449(V b_2896);
static V w449(V *E, int n, const V *A);
static V b450(V b_2897);
static V w450(V *E, int n, const V *A);
static V b451(V *E, V b_2898);
static V w451(V *E, int n, const V *A);
static V b452(V *E, V b_2899);
static V w452(V *E, int n, const V *A);
static V b441(V *E);
static V w441(V *E, int n, const V *A);
static V b453(V b_2902);
static V w453(V *E, int n, const V *A);
static V b454(V b_2903);
static V w454(V *E, int n, const V *A);
static V b431(V ctx_2851, V B_2852, V cam_2853, V slide_2854);
static V w431(V *E, int n, const V *A);
static V b455(V B_2907, V view_2908, float R_2909, float cx_2910, V cy_2911, float follow_2912);
static V w455(V *E, int n, const V *A);
static V b248(V a_1773, V b_1774, V c_1775, V d_1776, float n_1777);
static V w248(V *E, int n, const V *A);
static V b273(V *E, V a_1930);
static V w273(V *E, int n, const V *A);
static V b272(V p_3359);
static V w272(V *E, int n, const V *A);
static V b274(V a_1931);
static V w274(V *E, int n, const V *A);
static V b275(V a_1932);
static V w275(V *E, int n, const V *A);
static V b276(V a_1933);
static V w276(V *E, int n, const V *A);
static V b277(V a_1934);
static V w277(V *E, int n, const V *A);
static V part107(void);
static V part108(void);
static V part109(void);
static V part110(void);
static V part111(void);
static void s456(void);
static V b465(V *E, V B_3394, V dt_3395, V at_3396);
static V w465(V *E, int n, const V *A);
static V b464();
static V w464(V *E, int n, const V *A);
static V b466(V av_3399, V on_3400);
static V w466(V *E, int n, const V *A);
static V b469(V *E, V g_3416, V x_3417, V y_3418, V r_3419, V lx_3420, V ly_3421);
static V w469(V *E, int n, const V *A);
static V b470(V *E, V g_3422, V x_3423, V y_3424, float k_3425, V p_3426);
static V w470(V *E, int n, const V *A);
static V b471(V *E, V dt_3431);
static V w471(V *E, int n, const V *A);
static V b472(V *E, V g_3432, V r_3433, V eye_3434, V lx_3435, V ly_3436);
static V w472(V *E, int n, const V *A);
static V b473(V *E, V g_3437);
static V w473(V *E, int n, const V *A);
static V b468(V FACE_3411);
static V w468(V *E, int n, const V *A);
static V b475(V *E, V g_3447, V x_3448, V y_3449, V r_3450);
static V w475(V *E, int n, const V *A);
static V b476(V *E, V dt_3451);
static V w476(V *E, int n, const V *A);
static V b477(V *E, V g_3452, V r_3453, V eye_3454, V lx_3455, V ly_3456);
static V w477(V *E, int n, const V *A);
static V b478(V *E, V g_3457, V x_3458, V y_3459, float k_3460, V p_3461);
static V w478(V *E, int n, const V *A);
static V b474(V B_3443);
static V w474(V *E, int n, const V *A);
static float b459(float n_3388);
static V w459(V *E, int n, const V *A);
static V b462(V *E);
static V w462(V *E, int n, const V *A);
static V b461(V *E);
static V w461(V *E, int n, const V *A);
static V b460(V m_3389);
static V w460(V *E, int n, const V *A);
static V b463(V B_3390, V m_3391);
static V w463(V *E, int n, const V *A);
static int b467(V av_3407);
static V w467(V *E, int n, const V *A);
static bool b479(V minute_3462, float second_3463);
static V w479(V *E, int n, const V *A);
static float b480(float t_3464);
static V w480(V *E, int n, const V *A);
static V b484(V *E, V av_3492);
static V w484(V *E, int n, const V *A);
static V b486(V *E);
static V w486(V *E, int n, const V *A);
static V b487(V *E);
static V w487(V *E, int n, const V *A);
static V b488(V *E);
static V w488(V *E, int n, const V *A);
static bool b482(V m_3490);
static V w482(V *E, int n, const V *A);
static bool b483(V m_3491);
static V w483(V *E, int n, const V *A);
static V b485(V *E, V g_3494);
static V w485(V *E, int n, const V *A);
static V b489(V *E, V dt_3499);
static V w489(V *E, int n, const V *A);
static V b490(V *E, V parts_3506);
static V w490(V *E, int n, const V *A);
static V b492(V *E, V f_3512);
static V w492(V *E, int n, const V *A);
static V b493(V *E);
static V w493(V *E, int n, const V *A);
static V b494(V *E);
static V w494(V *E, int n, const V *A);
static V b495(V *E);
static V w495(V *E, int n, const V *A);
static V b496(V *E);
static V w496(V *E, int n, const V *A);
static V b491(V *E, V g_3507, V x_3508, V y_3509, V k_3510);
static V w491(V *E, int n, const V *A);
static bool b497(V *E);
static V w497(V *E, int n, const V *A);
static V b498(V *E);
static V w498(V *E, int n, const V *A);
static V b481(V opt_3465);
static V w481(V *E, int n, const V *A);
static void s499(void);
static V b511(V *E, V way_3631);
static V w511(V *E, int n, const V *A);
static V b512(V *E, V av_3633);
static V w512(V *E, int n, const V *A);
static V b513(V *E, V way_3634);
static V w513(V *E, int n, const V *A);
static V b514(V *E, V i_3636);
static V w514(V *E, int n, const V *A);
static V b516(V *E, V i_3639, V a_3640);
static V w516(V *E, int n, const V *A);
static bool b518(V p_3643);
static V w518(V *E, int n, const V *A);
static V b519(V *E);
static V w519(V *E, int n, const V *A);
static V b517(V *E);
static V w517(V *E, int n, const V *A);
static V b520(V *E, V i_3644);
static V w520(V *E, int n, const V *A);
static V b521(V *E, V p_3645);
static V w521(V *E, int n, const V *A);
static float b523(V *E, V s_3648);
static V w523(V *E, int n, const V *A);
static V b522(V *E);
static V w522(V *E, int n, const V *A);
static V b531(V *E);
static V w531(V *E, int n, const V *A);
static V b532(V *E, V p_3652);
static V w532(V *E, int n, const V *A);
static V b533(V *E, V p_3654);
static V w533(V *E, int n, const V *A);
static V b534(V *E);
static V w534(V *E, int n, const V *A);
static V b537(V *E);
static V w537(V *E, int n, const V *A);
static V b536(V *E, V p_3681);
static V w536(V *E, int n, const V *A);
static V b538(V *E, V k_3687);
static V w538(V *E, int n, const V *A);
static V b539(V *E, V t_3690, V x_3691, V y_3692, V px_3693, V weight_3694, V c_3695, V a_3696);
static V w539(V *E, int n, const V *A);
static V b542(V *E);
static V w542(V *E, int n, const V *A);
static V b543(V *E, V dt_3706);
static V w543(V *E, int n, const V *A);
static V b545(V *E, V r_3733, V w_3734, V c_3735);
static V w545(V *E, int n, const V *A);
static float b546(float v_3736);
static V w546(V *E, int n, const V *A);
static float b547(V *E, V i_3739, V big_3740);
static V w547(V *E, int n, const V *A);
static V b548(V *E, float i_3741);
static V w548(V *E, int n, const V *A);
static V b549(V *E, V i_3742, V x_3743);
static V w549(V *E, int n, const V *A);
static V b550(V *E, V n_3771);
static V w550(V *E, int n, const V *A);
static V b551(V *E, V l_3772);
static V w551(V *E, int n, const V *A);
static V b552(V s_3773, V v_3774);
static V w552(V *E, int n, const V *A);
static V b553(V *E, float v_3775, V i_3776);
static V w553(V *E, int n, const V *A);
static V b554(V *E, V l_3777, V i_3778);
static V w554(V *E, int n, const V *A);
static V b544(V *E, V ctx_3712);
static V w544(V *E, int n, const V *A);
static bool b503(V *E, V m_3627);
static V w503(V *E, int n, const V *A);
static V b502(V *E, V n_3626);
static V w502(V *E, int n, const V *A);
static V b504(V *E);
static V w504(V *E, int n, const V *A);
static V b505(V *E);
static V w505(V *E, int n, const V *A);
static bool b506(V *E);
static V w506(V *E, int n, const V *A);
static V b507(V *E);
static V w507(V *E, int n, const V *A);
static V b508(V *E, float i_3628);
static V w508(V *E, int n, const V *A);
static float b509(V *E, float i_3629);
static V w509(V *E, int n, const V *A);
static V b510(V *E, float i_3630);
static V w510(V *E, int n, const V *A);
static V b515(V *E, V m_3638);
static V w515(V *E, int n, const V *A);
static float b524(V *E, V i_3649);
static V w524(V *E, int n, const V *A);
static V b525(V *E, V p_3650);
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
static V b535(V *E, V p_3679);
static V w535(V *E, int n, const V *A);
static V b540(V *E, V t_3697, V i_3698, V n_3699);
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
static V b559(V *E, V av_3793);
static V w559(V *E, int n, const V *A);
static bool b561(V *E, V s_3796);
static V w561(V *E, int n, const V *A);
static V b560(V *E, V id_3794, V a_3795);
static V w560(V *E, int n, const V *A);
static bool b563(V *E, V m_3798);
static V w563(V *E, int n, const V *A);
static V b562(V *E, V id_3797);
static V w562(V *E, int n, const V *A);
static V b564(V *E, V v_3799);
static V w564(V *E, int n, const V *A);
static V b565(V *E);
static V w565(V *E, int n, const V *A);
static V b501(V p_3800);
static V w501(V *E, int n, const V *A);
static void s566(void);
static V b569(V *E);
static V w569(V *E, int n, const V *A);
static V b570(V *E);
static V w570(V *E, int n, const V *A);
static V b572(V *E);
static V w572(V *E, int n, const V *A);
static V b573(V *E);
static V w573(V *E, int n, const V *A);
static V b571(V *E);
static V w571(V *E, int n, const V *A);
static V b574(V *E, float x_3866, float y_3867);
static V w574(V *E, int n, const V *A);
static V b576(V *E, V x_3871, float cx_3872, float cy_3873, float R_3874);
static V w576(V *E, int n, const V *A);
static V b578(V *E, V p_3877, V q_3878);
static V w578(V *E, int n, const V *A);
static V b579(V *E);
static V w579(V *E, int n, const V *A);
static V b577(V *E, V x_3875, V y_3876);
static V w577(V *E, int n, const V *A);
static bool b580(V *E, V dt_3879);
static V w580(V *E, int n, const V *A);
static V b581(V *E);
static V w581(V *E, int n, const V *A);
static V b575(V *E);
static V w575(V *E, int n, const V *A);
static V b583(V *E);
static V w583(V *E, int n, const V *A);
static bool b584(V *E);
static V w584(V *E, int n, const V *A);
static V b585(V *E, V dt_3881);
static V w585(V *E, int n, const V *A);
static V b586(V *E);
static V w586(V *E, int n, const V *A);
static V b587(V *E);
static V w587(V *E, int n, const V *A);
static V b588(V *E);
static V w588(V *E, int n, const V *A);
static V b589(V *E);
static V w589(V *E, int n, const V *A);
static V b590(V *E, V g_3882, V him_3883);
static V w590(V *E, int n, const V *A);
static V b591(V *E, V him_3884);
static V w591(V *E, int n, const V *A);
static bool b592(V *E);
static V w592(V *E, int n, const V *A);
static V b593(V *E, V dt_3886);
static V w593(V *E, int n, const V *A);
static V b594(V *E);
static V w594(V *E, int n, const V *A);
static V b595(V *E);
static V w595(V *E, int n, const V *A);
static V b596(V *E);
static V w596(V *E, int n, const V *A);
static V b597(V *E);
static V w597(V *E, int n, const V *A);
static V b598(V *E, V g_3887, V him_3888);
static V w598(V *E, int n, const V *A);
static V b582(V *E);
static V w582(V *E, int n, const V *A);
static V b600(V *E, V q_3895);
static V w600(V *E, int n, const V *A);
static bool b601();
static V w601(V *E, int n, const V *A);
static V b603(V *E);
static V w603(V *E, int n, const V *A);
static V b604(V *E);
static V w604(V *E, int n, const V *A);
static V b605(V *E);
static V w605(V *E, int n, const V *A);
static V b606(V *E);
static V w606(V *E, int n, const V *A);
static V b607(V *E);
static V w607(V *E, int n, const V *A);
static V b602(V *E);
static V w602(V *E, int n, const V *A);
static bool b608(V *E, V dt_3897);
static V w608(V *E, int n, const V *A);
static V b609(V *E, V x_3898, float cx_3899, float cy_3900, float R_3901);
static V w609(V *E, int n, const V *A);
static V b610();
static V w610(V *E, int n, const V *A);
static V b611(V *E);
static V w611(V *E, int n, const V *A);
static V b599(V *E);
static V w599(V *E, int n, const V *A);
static bool b612(V *E);
static V w612(V *E, int n, const V *A);
static V b613(V *E);
static V w613(V *E, int n, const V *A);
static V b614(V *E);
static V w614(V *E, int n, const V *A);
static V b615(V *E);
static V w615(V *E, int n, const V *A);
static V b568(V api_3854);
static V w568(V *E, int n, const V *A);
static void s616(void);
static __attribute__((noinline)) V part1(void) { return js_objlit(KT[6], Vs({ js_objlit(KT[5], Vs({ js_objlit(KT[4], Vs({ S(W[7]), js_arr(nullptr, 0), js_objlit(KT[3], Vs({ S(W[8]), S(W[9]), S(W[10]), S(W[11]), S(W[12]), S(W[13]), S(W[14]), S(W[15]), js_objlit(KT[1], Vs({ S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]), S(W[23]), S(W[24]) }), 9), js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[38]), S(W[39]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2), js_arr(Vs({ S(W[41]), S(W[30]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2) }), 6) }), 10) }), 3) }), 1) }), 1); }
static __attribute__((noinline)) V part2(void) { return js_objlit(KT[23], Vs({ js_objlit(KT[17], Vs({ N(0.35f), N(0.35f), N(0.52f), N((float)(1)), N(0.35f), N(0.13f) }), 6), js_objlit(KT[18], Vs({ N(0.75f), N((-0.86f)), N(0.1f), N(0.5f), N(0.5f), N((-0.1f)), N(0.45f) }), 7), js_objlit(KT[19], Vs({ N((-0.54f)), N(0.38f), N(0.3f), N(0.3f), N(1.15f), N((float)(1)), N(0.5f) }), 7), js_objlit(KT[20], Vs({ N(0.2f), N(0.2f), N(0.5f), N(0.36f), N(0.21f), N(0.8f), N((-0.55f)) }), 7), js_objlit(KT[21], Vs({ N(0.1f), N(0.1f), N(0.7f), N((float)(0)) }), 4), js_objlit(KT[22], Vs({ N((-0.25f)), N(0.55f), N((-0.32f)), N(0.4f), N(0.22f), N((float)(0)), N(0.32f), N(0.1f) }), 8) }), 6); }
static __attribute__((noinline)) V part3(void) { return js_objlit(KT[27], Vs({ N((float)(15)), N((float)(45)), N((float)(13)), N((float)(54)), N(1.2f), N(0.0667f), N(0.45f), N(0.42f), js_objlit(KT[8], Vs({ N(2.3f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[9], Vs({ N(2.9f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[10], Vs({ N((-1.5f)), N((-1.6f)), N(0.72f), N(0.82f), N(0.26f), N(0.1f), N(0.27f), N(0.75f), N(0.55f), N(0.35f), N(0.15f) }), 11), js_objlit(KT[11], Vs({ js_arr(Vs({ N(0.1f), N(0.5f), N(0.92f) }), 3), js_arr(Vs({ N(0.2f), N(0.26f), N(0.31f) }), 3), js_arr(Vs({ N(0.16f), N(0.19f), N(0.21f) }), 3), js_arr(Vs({ N(0.06f), N(0.032f) }), 2), js_arr(Vs({ N(0.72f), N((float)(1)) }), 2), N(0.1f) }), 6), js_objlit(KT[12], Vs({ N(1.06f), N(0.225f) }), 2), js_objlit(KT[13], Vs({ N(2.1f), N(2.4f), N(0.62f), N(0.18f), N(0.35f) }), 5), js_objlit(KT[14], Vs({ N((float)(0)), N((float)(0)), N(0.75f), N(0.35f), N((float)(0)) }), 5), js_objlit(KT[14], Vs({ N((-0.2f)), N((-0.2f)), N(0.3f), N(0.1f), N(0.12f) }), 5), js_objlit(KT[15], Vs({ N(0.62f), js_arr(Vs({ N((-0.35f)), N(0.35f) }), 2) }), 2), js_objlit(KT[16], Vs({ N(0.1f), N(1.3f) }), 2), part2(), js_objlit(KT[25], Vs({ js_arr(Vs({ js_arr(Vs({ N(0.6f), js_objlit(KT[24], Vs({ N(0.95f), N((float)(1)) }), 2) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[24], Vs({ N(0.5f), N((float)(0)) }), 2) }), 2) }), 2), js_arr(Vs({ N((float)(5000)), N((float)(12000)) }), 2), js_arr(Vs({ N((float)(1800)), N((float)(3500)) }), 2), N((float)(5)) }), 4), N((float)(11)), N((float)(20)), js_objlit(KT[26], Vs({ N((float)(56)), N((float)(58)), N((float)(44)), N((float)(11)), N((float)(46)), N(5.3f), N((float)(26)), N((float)(7)), N((float)(14)), N(1.5f), N((float)(3)), N(0.35f), N((float)(8)), N((float)(2600)), N((float)(6)) }), 15) }), 23); }
static __attribute__((noinline)) V part5(void) { return js_arr(Vs({ js_arr(Vs({ N(0.06f), N(0.42f) }), 2), js_arr(Vs({ N(0.1058f), N(0.4018f) }), 2), js_arr(Vs({ N(0.1531f), N(0.378f) }), 2), js_arr(Vs({ N(0.2019f), N(0.3495f) }), 2), js_arr(Vs({ N(0.2519f), N(0.3174f) }), 2), js_arr(Vs({ N(0.3029f), N(0.2826f) }), 2), js_arr(Vs({ N(0.355f), N(0.2462f) }), 2), js_arr(Vs({ N(0.4079f), N(0.2092f) }), 2), js_arr(Vs({ N(0.4615f), N(0.1726f) }), 2), js_arr(Vs({ N(0.5156f), N(0.1373f) }), 2), js_arr(Vs({ N(0.5702f), N(0.1045f) }), 2), js_arr(Vs({ N(0.625f), N(0.075f) }), 2), js_arr(Vs({ N(0.68f), N(0.05f) }), 2), js_arr(Vs({ N(0.7235f), N(0.036f) }), 2), js_arr(Vs({ N(0.7639f), N(0.0287f) }), 2), js_arr(Vs({ N(0.8011f), N(0.0277f) }), 2), js_arr(Vs({ N(0.8348f), N(0.0326f) }), 2), js_arr(Vs({ N(0.8649f), N(0.0431f) }), 2), js_arr(Vs({ N(0.8912f), N(0.0587f) }), 2), js_arr(Vs({ N(0.9136f), N(0.0792f) }), 2), js_arr(Vs({ N(0.9319f), N(0.1041f) }), 2), js_arr(Vs({ N(0.9458f), N(0.133f) }), 2), js_arr(Vs({ N(0.9552f), N(0.1655f) }), 2), js_arr(Vs({ N(0.96f), N(0.2013f) }), 2), js_arr(Vs({ N(0.96f), N(0.24f) }), 2), js_arr(Vs({ N(0.9554f), N(0.2796f) }), 2), js_arr(Vs({ N(0.9517f), N(0.3185f) }), 2), js_arr(Vs({ N(0.9489f), N(0.3569f) }), 2), js_arr(Vs({ N(0.947f), N(0.3948f) }), 2), js_arr(Vs({ N(0.9461f), N(0.4325f) }), 2), js_arr(Vs({ N(0.9462f), N(0.47f) }), 2), js_arr(Vs({ N(0.9474f), N(0.5075f) }), 2), js_arr(Vs({ N(0.9496f), N(0.5452f) }), 2), js_arr(Vs({ N(0.953f), N(0.5831f) }), 2), js_arr(Vs({ N(0.9575f), N(0.6215f) }), 2), js_arr(Vs({ N(0.9631f), N(0.6604f) }), 2), js_arr(Vs({ N(0.97f), N(0.7f) }), 2), js_arr(Vs({ N(0.9721f), N(0.7406f) }), 2), js_arr(Vs({ N(0.9687f), N(0.7772f) }), 2), js_arr(Vs({ N(0.96f), N(0.8097f) }), 2), js_arr(Vs({ N(0.9463f), N(0.8378f) }), 2), js_arr(Vs({ N(0.9279f), N(0.8613f) }), 2), js_arr(Vs({ N(0.905f), N(0.88f) }), 2), js_arr(Vs({ N(0.878f), N(0.8937f) }), 2), js_arr(Vs({ N(0.847f), N(0.9022f) }), 2), js_arr(Vs({ N(0.8125f), N(0.9053f) }), 2), js_arr(Vs({ N(0.7746f), N(0.9028f) }), 2), js_arr(Vs({ N(0.7337f), N(0.8944f) }), 2), js_arr(Vs({ N(0.69f), N(0.88f) }), 2), js_arr(Vs({ N(0.6327f), N(0.8534f) }), 2), js_arr(Vs({ N(0.576f), N(0.8243f) }), 2), js_arr(Vs({ N(0.5198f), N(0.7931f) }), 2), js_arr(Vs({ N(0.4644f), N(0.7607f) }), 2), js_arr(Vs({ N(0.4099f), N(0.7278f) }), 2), js_arr(Vs({ N(0.3563f), N(0.695f) }), 2), js_arr(Vs({ N(0.3037f), N(0.663f) }), 2), js_arr(Vs({ N(0.2522f), N(0.6326f) }), 2), js_arr(Vs({ N(0.202f), N(0.6044f) }), 2), js_arr(Vs({ N(0.1532f), N(0.5791f) }), 2), js_arr(Vs({ N(0.1058f), N(0.5574f) }), 2), js_arr(Vs({ N(0.06f), N(0.54f) }), 2) }), 61); }
static __attribute__((noinline)) V part6(void) { return js_objlit(KT[33], Vs({ S(W[169]), S(W[178]), S(W[179]), S(W[180]), S(W[181]), part5() }), 6); }
static __attribute__((noinline)) V part7(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.25f) }), 2), js_arr(Vs({ N(0.0404f), N(0.2515f) }), 2), js_arr(Vs({ N(0.0768f), N(0.2559f) }), 2), js_arr(Vs({ N(0.1092f), N(0.2634f) }), 2), js_arr(Vs({ N(0.1378f), N(0.2741f) }), 2), js_arr(Vs({ N(0.1626f), N(0.2879f) }), 2), js_arr(Vs({ N(0.1837f), N(0.305f) }), 2), js_arr(Vs({ N(0.2014f), N(0.3254f) }), 2), js_arr(Vs({ N(0.2156f), N(0.3493f) }), 2), js_arr(Vs({ N(0.2264f), N(0.3766f) }), 2), js_arr(Vs({ N(0.234f), N(0.4074f) }), 2), js_arr(Vs({ N(0.2385f), N(0.4419f) }), 2), js_arr(Vs({ N(0.24f), N(0.48f) }), 2), js_arr(Vs({ N(0.2385f), N(0.5181f) }), 2), js_arr(Vs({ N(0.234f), N(0.5526f) }), 2), js_arr(Vs({ N(0.2264f), N(0.5834f) }), 2), js_arr(Vs({ N(0.2156f), N(0.6107f) }), 2), js_arr(Vs({ N(0.2014f), N(0.6346f) }), 2), js_arr(Vs({ N(0.1837f), N(0.655f) }), 2), js_arr(Vs({ N(0.1626f), N(0.6721f) }), 2), js_arr(Vs({ N(0.1378f), N(0.6859f) }), 2), js_arr(Vs({ N(0.1092f), N(0.6966f) }), 2), js_arr(Vs({ N(0.0768f), N(0.7041f) }), 2), js_arr(Vs({ N(0.0404f), N(0.7085f) }), 2), js_arr(Vs({ N((float)(0)), N(0.71f) }), 2) }), 25); }
static __attribute__((noinline)) V part8(void) { return js_objlit(KT[33], Vs({ S(W[169]), S(W[178]), S(W[187]), S(W[180]), S(W[181]), part7() }), 6); }
static __attribute__((noinline)) V part9(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.917f)), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.479f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.984f)), N((-1.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.104f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.917f)), N((-0.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.895f)), N((-1.287f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.84f)), N((-1.624f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.752f)), N((-1.926f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.631f)), N((-2.195f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.531f)), N((-2.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.417f)), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.356f)), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.28f)), N((-2.303f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.189f)), N((-2.227f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.042f)), N((-2.435f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.973f)), N((-2.65f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.876f)), N((-2.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.75f)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.703f)), N((-2.759f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.632f)), N((-2.616f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.537f)), N((-2.488f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.417f)), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.348f)), N((-2.617f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.255f)), N((-2.802f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.139f)), N((-2.93f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-1))), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N((-0.967f)), N((-2.79f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.901f)), N((-2.595f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.801f)), N((-2.415f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.667f)), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.609f)), N((-2.544f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.521f)), N((-2.781f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.401f)), N((-2.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-3.083f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.194f)), N((-2.878f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.105f)), N((-2.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.015f), N((-2.524f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.167f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.224f), N((-2.571f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.299f), N((-2.712f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.391f), N((-2.8f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-2.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.541f), N((-2.655f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.61f), N((-2.491f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.708f), N((-2.342f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-2.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.893f), N((-2.492f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-2.719f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.101f), N((-2.888f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.21f), N((-2.977f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.25f), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N(1.355f), N((-2.753f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.472f), N((-2.581f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.62f), N((-2.431f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.75f), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.78f), N((-2.556f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.831f), N((-2.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.905f), N((-2.847f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(2)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.038f), N((-2.728f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.107f), N((-2.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.205f), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.382f), N((-2.389f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.44f), N((-2.477f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.507f), N((-2.514f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.545f), N((-2.108f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.573f), N((-1.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.67f), N((-1.358f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((float)((-1))), N((float)(0)) }), 3), js_arr(Vs({ N(2.821f), N((-1.38f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.848f), N((-1.535f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-1.623f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.109f), N((-1.705f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.271f), N((-1.788f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.401f), N((-1.914f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.5f), N((-2.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.279f), N((-2.229f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.094f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.945f), N((-2.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((-2.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.096f), N((-2.749f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.208f), N((-2.811f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.308f), N((-2.887f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.396f), N((-2.978f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.471f), N((-3.082f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.583f), N((-3.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.255f), N((-3.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.938f), N((-3.344f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.63f), N((-3.404f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-3.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.503f), N((-3.57f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.654f), N((-3.656f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.786f), N((-3.758f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.9f), N((-3.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.995f), N((-4.008f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-4.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.128f), N((-4.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.81f), N((-4.31f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.427f), N((-4.177f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.018f), N((-4.102f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.583f), N((-4.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.76f), N((-4.217f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.909f), N((-4.362f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.033f), N((-4.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.129f), N((-4.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.199f), N((-4.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.243f), N((-5.071f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.26f), N((-5.279f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.25f), N((-5.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.111f), N((-5.314f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.956f), N((-5.143f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.783f), N((-4.986f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.594f), N((-4.844f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.387f), N((-4.715f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.164f), N((-4.602f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.924f), N((-4.502f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.667f), N((-4.417f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.786f), N((-4.593f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.877f), N((-4.773f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.94f), N((-4.956f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.975f), N((-5.142f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-5.331f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.96f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.911f), N((-5.718f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-5.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.775f), N((-5.717f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.695f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.593f), N((-5.337f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.469f), N((-5.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.322f), N((-4.982f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.154f), N((-4.815f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.037f)), N((-4.654f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.89f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.3f)), N((-5.242f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.375f)), N((-5.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.475f)), N((-5.556f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.6f)), N((-5.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.75f)), N((-5.833f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.72f)), N((-5.66f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.714f)), N((-5.482f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.73f)), N((-5.3f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.771f)), N((-5.115f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.835f)), N((-4.925f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.922f)), N((-4.732f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.167f)), N((-4.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.216f)), N((-4.518f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.283f)), N((-4.686f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.37f)), N((-4.837f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.475f)), N((-4.971f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.599f)), N((-5.087f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.742f)), N((-5.186f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.903f)), N((-5.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-5.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((-5.208f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.938f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.76f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.588f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((float)((-4))), N((float)(0)) }), 3), js_arr(Vs({ N((-2.097f)), N((-4.144f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.205f)), N((-4.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.324f)), N((-4.371f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.454f)), N((-4.454f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.595f)), N((-4.517f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.747f)), N((-4.559f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.91f)), N((-4.582f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.083f)), N((-4.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-4.497f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.87f)), N((-4.393f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.79f)), N((-4.273f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.729f)), N((-4.135f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.686f)), N((-3.981f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.661f)), N((-3.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.667f)), N((-3.417f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.877f)), N((-3.561f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.1f)), N((-3.637f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.335f)), N((-3.645f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-3.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.456f)), N((-3.527f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.344f)), N((-3.451f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.247f)), N((-3.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-3.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.102f)), N((-3.105f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.052f)), N((-2.951f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-3))), N((-2.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.174f)), N((-2.586f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.329f)), N((-2.546f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.466f)), N((-2.461f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.464f)), N((-2.323f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.354f)), N((-2.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.255f)), N((-2.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.089f)), N((-2.073f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.021f)), N((-1.958f)), N((float)(0)) }), 3) }), 204); }
static __attribute__((noinline)) V part10(void) { return js_objlit(KT[34], Vs({ S(W[172]), S(W[178]), S(W[188]), S(W[181]), part9() }), 5); }
static __attribute__((noinline)) V part11(void) { return js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33); }
static __attribute__((noinline)) V part12(void) { return js_objlit(KT[35], Vs({ S(W[170]), S(W[107]), S(W[188]), S(W[180]), N(0.7f), part11() }), 6); }
static __attribute__((noinline)) V part13(void) { return js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33); }
static __attribute__((noinline)) V part14(void) { return js_objlit(KT[35], Vs({ S(W[170]), S(W[107]), S(W[188]), S(W[181]), N(0.375f), part13() }), 6); }
static __attribute__((noinline)) V part15(void) { return js_arr(Vs({ js_arr(Vs({ N((-4.8f)), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N(0.302f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N((-4.8f)), N(0.771f), N((float)(2)) }), 3) }), 19); }
static __attribute__((noinline)) V part16(void) { return js_objlit(KT[34], Vs({ S(W[190]), S(W[178]), S(W[188]), S(W[180]), part15() }), 5); }
static __attribute__((noinline)) V part17(void) { return js_arr(Vs({ js_arr(Vs({ N(2.583f), N((-0.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.717f), N((-0.713f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-0.855f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-0.926f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N((-0.929f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.442f), N((-0.867f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.596f), N((-0.741f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.708f), N((-0.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.765f), N((-0.305f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.75f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(3.689f), N(0.253f), N((float)(0)) }), 3), js_arr(Vs({ N(3.599f), N(0.444f), N((float)(0)) }), 3), js_arr(Vs({ N(3.49f), N(0.594f), N((float)(0)) }), 3), js_arr(Vs({ N(3.373f), N(0.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N(0.851f), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(3.066f), N(1.126f), N((float)(0)) }), 3), js_arr(Vs({ N(2.941f), N(1.176f), N((float)(0)) }), 3), js_arr(Vs({ N(2.812f), N(1.156f), N((float)(0)) }), 3), js_arr(Vs({ N(2.698f), N(1.074f), N((float)(0)) }), 3), js_arr(Vs({ N(2.615f), N(0.936f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(0.75f), N((float)(0)) }), 3) }), 22); }
static __attribute__((noinline)) V part18(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[107]), S(W[179]), S(W[181]), N(0.21f), part17() }), 6); }
static __attribute__((noinline)) V part19(void) { return js_arr(Vs({ js_arr(Vs({ N(4.667f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N((-0.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.667f), N((-0.833f)), N((float)(0)) }), 3) }), 28); }
static __attribute__((noinline)) V part20(void) { return js_objlit(KT[34], Vs({ S(W[170]), S(W[178]), S(W[179]), S(W[180]), part19() }), 5); }
static __attribute__((noinline)) V part21(void) { return js_arr(Vs({ js_arr(Vs({ N(4.542f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N((-0.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.542f), N((-0.875f)), N((float)(0)) }), 3) }), 28); }
static __attribute__((noinline)) V part22(void) { return js_objlit(KT[34], Vs({ S(W[170]), S(W[178]), S(W[179]), S(W[181]), part21() }), 5); }
static __attribute__((noinline)) V part23(void) { return js_arr(Vs({ js_arr(Vs({ N(2.958f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-1.062f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.958f), N((-1.062f)), N((float)(0)) }), 3) }), 20); }
static __attribute__((noinline)) V part24(void) { return js_objlit(KT[34], Vs({ S(W[170]), S(W[178]), S(W[179]), S(W[181]), part23() }), 5); }
static __attribute__((noinline)) V part25(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27); }
static __attribute__((noinline)) V part26(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[181]), part25() }), 5); }
static __attribute__((noinline)) V part27(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27); }
static __attribute__((noinline)) V part28(void) { return js_objlit(KT[35], Vs({ S(W[171]), S(W[107]), S(W[188]), S(W[181]), N(0.25f), part27() }), 6); }
static __attribute__((noinline)) V part29(void) { return js_arr(Vs({ js_arr(Vs({ N(0.208f), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.208f)), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.549f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.549f)), N((float)(2)) }), 3) }), 14); }
static __attribute__((noinline)) V part30(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[181]), part29() }), 5); }
static __attribute__((noinline)) V part31(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-1.271f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.483f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.228f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.483f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-1.271f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part32(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[180]), part31() }), 5); }
static __attribute__((noinline)) V part33(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.31f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-1.319f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.435f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.18f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.435f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-1.319f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part34(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[181]), part33() }), 5); }
static __attribute__((noinline)) V part35(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-1.371f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.381f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.126f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.381f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-1.371f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part36(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[180]), part35() }), 5); }
static __attribute__((noinline)) V part37(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.272f)), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.225f)), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.174f)), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.118f)), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.059f)), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.585f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.059f), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.118f), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.174f), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.225f), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.272f), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.24f), N((-1.449f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.205f), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.127f), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.086f), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.043f), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.043f)), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.086f)), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.127f)), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.205f)), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.24f)), N((-1.449f)), N((float)(2)) }), 3) }), 24); }
static __attribute__((noinline)) V part38(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[181]), part37() }), 5); }
static __attribute__((noinline)) V part39(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3) }), 37); }
static __attribute__((noinline)) V part40(void) { return js_objlit(KT[35], Vs({ S(W[171]), S(W[107]), S(W[188]), S(W[180]), N(0.46f), part39() }), 6); }
static __attribute__((noinline)) V part41(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3) }), 36); }
static __attribute__((noinline)) V part42(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[180]), part41() }), 5); }
static __attribute__((noinline)) V part43(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.927f)), N(0.452f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.624f)), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.271f)), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.872f)), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.436f)), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.972f)), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.491f)), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.01f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.491f), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.972f), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N(1.436f), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N(1.872f), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N(2.271f), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N(2.624f), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N(2.948f), N(0.458f), N((float)(2)) }), 3), js_arr(Vs({ N(2.97f), N(0.457f), N((float)(2)) }), 3), js_arr(Vs({ N(3.01f), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N(3.036f), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N(3.041f), N(0.383f), N((float)(2)) }), 3), js_arr(Vs({ N(3.034f), N(0.34f), N((float)(2)) }), 3), js_arr(Vs({ N(2.934f), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N(2.767f), N((-0.1f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.566f), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.327f), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.055f), N((-0.581f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.755f), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.432f), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.095f), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.734f), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.368f), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.002f)), N((-0.958f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.368f)), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.734f)), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.095f)), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.432f)), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.755f)), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.063f)), N((-0.577f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.327f)), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.566f)), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.777f)), N((-0.088f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.934f)), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.041f)), N(0.361f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.036f)), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.01f)), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.97f)), N(0.457f), N((float)(2)) }), 3) }), 45); }
static __attribute__((noinline)) V part44(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[178]), S(W[188]), S(W[191]), part43() }), 5); }
static __attribute__((noinline)) V part45(void) { return js_arr(Vs({ part6(), part8(), part10(), js_objlit(KT[34], Vs({ S(W[189]), S(W[178]), S(W[179]), S(W[180]), js_arr(Vs({ js_arr(Vs({ N(2.37f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N(3.4f), N((float)(2)) }), 3), js_arr(Vs({ N(2.37f), N(3.4f), N((float)(2)) }), 3) }), 4) }), 5), part12(), part14(), part16(), part18(), part20(), part22(), part24(), part26(), part28(), part30(), part32(), part34(), part36(), part38(), part40(), part42(), part44() }), 21); }
static __attribute__((noinline)) V part47(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2), js_arr(Vs({ N((-0.524f)), N((-0.281f)) }), 2), js_arr(Vs({ N((-0.598f)), N((-0.575f)) }), 2), js_arr(Vs({ N((-0.478f)), N((-0.708f)) }), 2), js_arr(Vs({ N((-0.308f)), N((-0.653f)) }), 2), js_arr(Vs({ N((-0.225f)), N((-0.362f)) }), 2), js_arr(Vs({ N((-0.148f)), N((-0.136f)) }), 2), js_arr(Vs({ N((-0.13f)), N((-0.453f)) }), 2), js_arr(Vs({ N((-0.119f)), N((-0.807f)) }), 2), js_arr(Vs({ N(0.038f), N((-0.905f)) }), 2), js_arr(Vs({ N(0.192f), N((-0.802f)) }), 2), js_arr(Vs({ N(0.19f), N((-0.447f)) }), 2), js_arr(Vs({ N(0.196f), N((-0.116f)) }), 2), js_arr(Vs({ N(0.36f), N((-0.571f)) }), 2), js_arr(Vs({ N(0.527f), N((-0.619f)) }), 2), js_arr(Vs({ N(0.639f), N((-0.486f)) }), 2), js_arr(Vs({ N(0.561f), N((-0.216f)) }), 2), js_arr(Vs({ N(0.515f), N(0.25f) }), 2), js_arr(Vs({ N(0.37f), N(0.54f) }), 2), js_arr(Vs({ N(0.08f), N(0.655f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.6f) }), 2), js_arr(Vs({ N((-0.38f)), N(0.45f) }), 2), js_arr(Vs({ N((-0.824f)), N(0.117f) }), 2), js_arr(Vs({ N((-0.833f)), N((-0.05f)) }), 2), js_arr(Vs({ N((-0.683f)), N((-0.126f)) }), 2), js_arr(Vs({ N((-0.45f)), N(0.02f) }), 2), js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2) }), 27); }
static __attribute__((noinline)) V part48(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.35f)), N((float)(0)) }), 2), js_arr(Vs({ N((-0.335f)), N((-0.07f)) }), 2), js_arr(Vs({ N((-0.3f)), N((-0.13f)) }), 2), js_arr(Vs({ N((-0.25f)), N((-0.18f)) }), 2), js_arr(Vs({ N((-0.19f)), N((-0.213f)) }), 2), js_arr(Vs({ N((-0.125f)), N((-0.23f)) }), 2), js_arr(Vs({ N((-0.06f)), N((-0.236f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27); }
static __attribute__((noinline)) V part49(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.303f)), N((-0.185f)) }), 2), js_arr(Vs({ N((-0.289f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.274f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.17f)), N((-1.147f)) }), 2), js_arr(Vs({ N((-0.067f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.059f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.052f)), N((-0.215f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27); }
static __attribute__((noinline)) V part50(void) { return js_objlit(KT[37], Vs({ part47(), part48(), part49(), js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N(0.081f), N((-0.007f)) }), 2), js_arr(Vs({ N(0.111f), N(0.141f) }), 2) }), 2), js_arr(Vs({ js_arr(Vs({ N(0.259f), N(0.052f) }), 2), js_arr(Vs({ N(0.259f), N(0.185f) }), 2) }), 2) }), 2), N(0.115f), N(1.36f) }), 6); }
static __attribute__((noinline)) V part51(void) { return js_objlit(KT[46], Vs({ N((-0.76f)), N((float)(23)), js_objlit(KT[39], Vs({ js_arr(Vs({ N((-0.46f)), N((-0.1f)), N(0.26f) }), 3), N((-0.38f)), N(0.38f), N(0.74f), N((float)(20)), N(0.055f), N(0.32f), N(0.72f) }), 8), js_objlit(KT[42], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3), N(0.72f), N((float)(20)), N(0.61f), N((float)(2)), N(0.4f), js_objlit(KT[40], Vs({ js_arr(Vs({ N(0.38f), N(0.58f) }), 2), js_arr(Vs({ N(0.62f), N(0.82f) }), 2), js_arr(Vs({ N(0.44f), N(0.24f) }), 2), N((float)(1)) }), 4), js_arr(Vs({ N(0.016f), N(0.07f) }), 2), N(0.35f), N(0.16f), N(0.3f), N(1.3f), N((float)(11)), js_objlit(KT[41], Vs({ N(0.87f), N(0.2f), N((float)(16)), N(0.62f), N(0.055f), js_arr(Vs({ N(0.036f), N(0.018f), N(0.012f) }), 3), N(0.075f) }), 7) }), 14), js_objlit(KT[43], Vs({ js_arr(Vs({ N((float)(0)), N((-0.13f)), N(0.62f) }), 3), js_arr(Vs({ js_arr(Vs({ N((-0.33f)), N(0.66f), N(0.2f) }), 3), js_arr(Vs({ N(0.24f), N(0.63f), N(0.26f) }), 3) }), 2), js_arr(Vs({ N(0.4f), N((float)(1)) }), 2) }), 3), js_objlit(KT[44], Vs({ js_arr(Vs({ N(0.45f), N(0.06f), N(0.72f) }), 3), js_arr(Vs({ N((-0.39f)), N(0.05f), N((float)(1)), N((float)(22)) }), 4), N(1.42f), N((float)(20)), N((float)(3)), N(1.15f) }), 6), js_arr(Vs({ N((float)(0)), N(0.12f), N(0.7f), N((float)(24)) }), 4), js_objlit(KT[45], Vs({ N(1.5f), N(0.15f), N(0.17f), N(0.34f), N(0.09f) }), 5) }), 8); }
/* the script avatar-shared.js */
static void s2(void) {
set(js_global("window"), W[6], js_objlit(KT[0], Vs({ S(W[0]), S(W[1]), S(W[2]) }), 3), &C[0]);
set(js_global("window"), W[56], part1(), &C[1]);
set(js_global("window"), W[248], js_objlit(KT[47], Vs({ js_objlit(KT[7], Vs({ N((-0.86f)), N(0.122f), N(0.072f), N(0.52f), N(0.115f), N((-0.725f)), N(0.076f), N(1.82f), N((-2.455f)), js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4), N(0.595f), N(0.146f), N(0.074f), N((-0.76f)), js_arr(Vs({ N((-0.06f)), N(0.33f) }), 2), N(0.19f), N(0.2f), N((float)(360)), N(0.5f), js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2), N(0.07f), N(0.068f), N(0.2f), js_arr(Vs({ N((-0.74f)), N((-0.43f)) }), 2), N(0.1f), N(0.35f), N(0.068f), N(0.2f), N(2.6f), N(0.07f), N(1.06f), N(1.8f), N((float)(4)) }), 33), part3(), js_objlit(KT[28], Vs({ N((-1.25f)), N(0.12f), N(0.8f), N(1.02f), js_arr(Vs({ N(0.08f), N(0.19f) }), 2), N(0.87f), N(0.8f), N((float)(160)), N((float)(200)), N((float)(1500)), N((float)(280)) }), 11), js_objlit(KT[36], Vs({ js_arr(Vs({ S(W[169]), S(W[170]), S(W[171]), S(W[172]), S(W[173]) }), 5), js_objlit(KT[29], Vs({ N((-2.4f)), N(0.1f), js_arr(Vs({ NUL_(), NUL_(), N(0.17f), N(1.52f), N(1.55f), N(1.6f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.6f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.63f), N(1.57f), N(1.55f), N(1.5f), NUL_(), NUL_(), NUL_() }), 49), js_arr(Vs({ NUL_(), NUL_(), N(0.8f), N(0.72f), N(0.68f), N(0.72f), N(1.07f), N((float)(1)), N(0.93f), N(0.95f), N(1.18f), N(1.13f), N((float)(1)), N((float)(1)), N(0.97f), N(0.95f), N(0.93f), N(0.85f), N(0.8f), N(0.7f), N(0.57f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(0.63f), N(0.72f), N(0.82f), N(0.88f), N(0.93f), N(0.95f), N(0.97f), N((float)(1)), N((float)(1)), N(1.18f), N(0.97f), N(0.95f), N(0.93f), N(1.02f), N(1.1f), N(0.7f), N(0.7f), N(0.75f), N(0.78f), NUL_(), NUL_() }), 49), js_arr(Vs({ N(4.4f), N(4.35f), N(4.25f), N(4.13f), N(5.3f), N(5.25f), N(5.2f), N(5.15f), N(5.08f), N(4.97f), N(4.85f), N(4.7f), N(4.4f), N(4.45f), N(4.63f), N(4.8f), N(5.08f), N(5.78f), N(5.67f), N(5.58f), N(5.42f), N(5.2f), N(4.55f), N(4.63f), N(4.7f), N(4.78f), N(4.88f), N(4.97f), N(5.1f), N(5.22f), N(5.38f), N(5.58f), N(5.85f), N(5.7f), N(4.53f), N(4.58f), N(4.63f), N(4.67f), N(4.72f), N(4.8f), N(4.85f), N(4.92f), N(5.03f), N(5.1f), N(5.2f), N(5.33f), N(5.45f), N(4.15f), N(4.17f) }), 49), js_arr(Vs({ N(3.67f), N(3.75f), N(3.83f), N(3.9f), N(3.95f), N(4.03f), N(4.08f), N(4.13f), N(4.17f), N(4.2f), N(4.25f), N(4.28f), N(4.33f), N(4.35f), N(4.38f), N(4.4f), N(4.42f), N(4.45f), N(4.45f), N(4.47f), N(4.47f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.47f), N(4.47f), N(4.45f), N(4.42f), N(4.4f), N(4.4f), N(4.38f), N(4.35f), N(4.3f), N(4.28f), N(4.25f), N(4.2f), N(4.15f), N(4.1f), N(4.05f), N((float)(4)), N(3.95f), N(3.88f), N(3.83f), N(3.73f), N(3.65f) }), 49), js_arr(Vs({ N(1.55f), N(1.65f), N(1.75f), N(1.85f), N(1.93f), N((float)(2)), N(2.05f), N(2.1f), N(2.15f), N(2.2f), N(2.25f), N(2.28f), N(2.33f), N(2.35f), N(2.38f), N(2.4f), N(2.42f), N(2.45f), N(2.45f), N(2.48f), N(2.48f), N(2.5f), N(2.55f), N(2.65f), N(2.67f), N(2.63f), N(2.5f), N(2.5f), N(2.48f), N(2.48f), N(2.45f), N(2.45f), N(2.42f), N(2.4f), N(2.38f), N(2.35f), N(2.3f), N(2.28f), N(2.22f), N(2.2f), N(2.15f), N(2.1f), N(2.05f), N(1.97f), N(1.9f), N(1.82f), N(1.72f), N(1.62f), N(1.5f) }), 49) }), 7), N((float)(21)), N(0.17f), N((float)(126)), N(0.5f), N(4.52f), N(5.95f), N(0.95f), N(0.24f), js_objlit(KT[30], Vs({ N(3.5f), N(2.8f), N(1.95f), N(1.55f), N(2.7f), N(2.95f), N(0.5f) }), 7), js_objlit(KT[31], Vs({ N(3.05f), N(0.22f), N(2.55f), N(2.4f) }), 4), js_objlit(KT[32], Vs({ N(4.56f), N(3.9f), N(3.1f), N(3.62f) }), 4), part45() }), 14), part50(), js_objlit(KT[38], Vs({ N((float)(150)), N((float)(8)), N(0.18f), N((float)(5)), N((float)(13)), N((float)(200)), N((float)((-130))), N((float)((-153))), N((float)(11)), N((float)(22)) }), 10), part51() }), 7), &C[2]);

}
/* self, circle-face.js:13 */
static V b9(V *E, float dt_56, V can_57) {
if ((!tru(can_57) || !tru(get(js_call(E[0].o->v[0], 0, nullptr), W[90], &C[3])))) { set(E[1].o->v[0], W[103], val((-1)), &C[4]);
set(E[1].o->v[0], W[204], val(0), &C[5]);
return UNDEF; }
({ V t_303 = E[1].o->v[0];  auto t_305 = js_add(get(t_303, W[249], &C[6]), (dt_56 * (float)(1000))); set(t_303, W[249], t_305, &C[6]); (void)0; });
if ((tru(get(E[1].o->v[0], W[204], &C[7])) && ((num(get(E[1].o->v[0], W[249], &C[8])) < num(get(E[1].o->v[0], W[204], &C[9])))))) { return UNDEF; }
if ((tru(get(E[1].o->v[0], W[204], &C[10])) && ((num(get(E[1].o->v[0], W[103], &C[11])) < (float)(0))))) { float r_58 = js_random(); (void)r_58;
set(E[1].o->v[0], W[103], val(0), &C[12]);
while ((((num(get(E[1].o->v[0], W[103], &C[13])) < (js_len(get(E[2].o->v[0], W[130], &C[14])) - (float)(1)))) && ((r_58 >= num(idx(idx(get(E[2].o->v[0], W[130], &C[15]), get(E[1].o->v[0], W[103], &C[16])), 0)))))) { r_58 -= num(idx(idx(get(E[2].o->v[0], W[130], &C[17]), ({ V t_306 = E[1].o->v[0];  float t_308 = num(get(t_306, W[103], &C[18])); set(t_306, W[103], N(t_308 + 1), &C[18]); t_308; })), 0)); } } else { set(E[1].o->v[0], W[103], val((-1)), &C[19]); }
set(E[1].o->v[0], W[249], val(0), &C[20]);
set(E[1].o->v[0], W[204], js_call(E[3].o->v[0], 1, Vs({ (((num(get(E[1].o->v[0], W[103], &C[21])) < (float)(0))) ? get(E[2].o->v[0], W[131], &C[22]) : get(E[2].o->v[0], W[132], &C[23])) })), &C[24]);
return UNDEF;
}
static V w9(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b9(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* place, circle-face.js:29 */
static V b23(V *E, V h_72, float k_73, V worn_74) {
V on_75 = (tru(worn_74) ? js_call(E[0].o->v[0], 0, nullptr) : js_arr(nullptr, 0)); (void)on_75;
V a_76 = js_call(E[1].o->v[0], 2, Vs({ h_72, on_75 })); (void)a_76;
V b_77 = js_call(E[2].o->v[0], 2, Vs({ h_72, on_75 })); (void)b_77;
float e_78 = mn(num(get(E[3].o->v[0], W[136], &C[25])), (num((tru(js_len(on_75)) ? get(E[4].o->v[0], W[137], &C[26]) : get(E[3].o->v[0], W[137], &C[27]))) / num(js_add(a_76, b_77)))); (void)e_78;
return js_objlit(KT[48], Vs({ N((e_78 * k_73)), N((mx(num(get(E[3].o->v[0], W[145], &C[28])), num(js_add(get(E[3].o->v[0], W[146], &C[29]), (num(a_76) * e_78)))) * k_73)) }), 2);
return UNDEF;
}
static V w23(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b23(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* a function, circle-face.js:41 */
static V b29(V *E, V p_107, float j_108) {
V t_309 = js_call(E[0], 2, Vs({ N((num(E[1]) * num(idx(p_107, 0)))), idx(p_107, 1) })); V X_109 = idx(t_309, 0); (void)X_109; V Y_110 = idx(t_309, 1); (void)Y_110;
float r_111 = (num(js_call(E[2].o->v[0], 3, Vs({ idx(get(E[3], W[105], &C[38]), 0), idx(get(E[3], W[105], &C[39]), 1), N((j_108 / (float)(36))) }))) * num(E[4])); (void)r_111;
(void)js_mcall(E[5], W[253], M_moveTo, 2, Vs({ js_add(X_109, r_111), Y_110 }));
(void)js_mcall(E[5], W[254], M_arc, 5, Vs({ X_109, Y_110, N(r_111), N((float)(0)), E[6].o->v[0] }));
return UNDEF;
}
static V w29(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b29(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-face.js:38 */
static V b28(V *E, float q_99, V i_100) {
V X_101 = js_call(E[0].o->v[0], 3, Vs({ N(sinf(q_99)), N((q_99 * 0.95f)), E[1] })); (void)X_101;
V m_102 = js_arr(Vs({ X_101, N(mx((-sqrtf(mx((float)(0), ((float)(1) - (num(X_101) * num(X_101)))))), num(js_call(E[2], 1, Vs({ X_101 }))))) }), 2); (void)m_102;
float l_103 = (num(((tru(E[3])) ? js_add(idx(get(E[4], W[29], &C[35]), i_100), get(E[4], W[107], &C[36])) : idx(get(E[4], W[104], &C[37]), i_100))) * num(E[5])); (void)l_103;
V d_104 = ((tru(E[3])) ? js_arr(Vs({ N(((0.05f + (0.35f * q_99)) * l_103)), N((0.95f * l_103)) }), 2) : js_arr(Vs({ N((sinf(q_99) * l_103)), N(((-cosf(q_99)) * l_103)) }), 2)); (void)d_104;
V a_105 = js_arr(Vs({ js_add(idx(m_102, 0), (num(idx(d_104, 0)) * 0.75f)), js_add(idx(m_102, 1), (num(idx(d_104, 1)) * 0.75f)) }), 2); (void)a_105;
V line_106 = js_call(E[6].o->v[0], 2, Vs({ js_arr(Vs({ m_102, a_105, js_arr(Vs({ js_add(js_add(idx(a_105, 0), (num(idx(d_104, 0)) * 0.05f)), (((tru(E[3])) ? 0.15f : 0.3f) * l_103)), N((num(js_add(idx(a_105, 1), (num(idx(d_104, 1)) * 0.05f))) - (((tru(E[3])) ? (float)(0) : 0.25f) * l_103))) }), 2) }), 3), N((float)(36)) })); (void)line_106;
(void)js_mcall(E[7], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(line_106, W[251], M_forEach, 1, Vs({ js_fn(w29, Vs({ E[8], val(num(E[9])), O(E[0].o), E[4], val(num(E[10])), E[7], O(E[11].o) }), 7) }));
(void)js_mcall(E[7], W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w28(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b28(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lashes, circle-face.js:35 */
static V b27(V *E, V x_88, V at_89, float e_90, float u_91, V shut_92, V lidY_93, V grow_94) {
V LASH_95 = get(E[0].o->v[0], W[88], &C[30]); (void)LASH_95;
float s_96 = mx((float)(0), mn((float)(1), ((num(shut_92) - num(idx(get(LASH_95, W[106], &C[31]), 0))) / (num(idx(get(LASH_95, W[106], &C[32]), 1)) - num(idx(get(LASH_95, W[106], &C[33]), 0)))))); (void)s_96;
bool down_97 = (s_96 > 0.5f); (void)down_97;
float k_98 = (fabsf((((float)(2) * s_96) - (float)(1))) * mx((float)(0), num(grow_94))); (void)k_98;
if (((k_98 < 0.08f))) { return UNDEF; }
(void)js_mcall(get(LASH_95, W[103], &C[34]), W[251], M_forEach, 1, Vs({ js_fn(w28, Vs({ O(E[1].o), shut_92, lidY_93, val(down_97), LASH_95, val(k_98), O(E[2].o), x_88, at_89, val(u_91), val(e_90), O(E[3].o) }), 12) }));
return UNDEF;
}
static V w27(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b27(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* arc, circle-face.js:47 */
static V b31(V *E, float d_121, V back_122) {
float r_123 = (((num(E[0]) * num(E[0])) + (d_121 * d_121)) / ((float)(2) * d_121)); (void)r_123;
float a_124 = atan2f(num(E[0]), (r_123 - d_121)); (void)a_124;
(void)js_mcall(E[1], W[254], M_arc, 6, Vs({ E[2], N((((num(E[3]) - num(E[4])) + d_121) - r_123)), N(r_123), N(((3.14159265f / (float)(2)) + (tru(back_122) ? (-a_124) : a_124))), N(((3.14159265f / (float)(2)) + (tru(back_122) ? a_124 : (-a_124)))), B((!tru(back_122))) }));
return UNDEF;
}
static V w31(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b31(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* smile, circle-face.js:46 */
static V b30(V g_112, V x_113, float y_114, float w_115, V s_116, V o_117, V line_118, V ink_119) {
V arc_120 = js_fn(w31, Vs({ val(w_115), g_112, x_113, val(y_114), s_116 }), 5); (void)arc_120;
(void)js_mcall(g_112, W[255], M_save, 0, nullptr);
set(g_112, W[258], ({ auto t_310 = S(W[256]); set(g_112, W[257], t_310, &C[40]); t_310; }), &C[41]);
set(g_112, W[259], line_118, &C[42]);
set(g_112, W[261], ({ auto t_311 = ink_119; set(g_112, W[260], t_311, &C[43]); t_311; }), &C[44]);
(void)js_mcall(g_112, W[252], M_beginPath, 0, nullptr);
(void)js_call(arc_120, 1, Vs({ s_116 }));
if (((num(o_117) > (0.02f * w_115)))) { (void)js_call(arc_120, 2, Vs({ js_add(s_116, o_117), B(true) }));
(void)js_mcall(g_112, W[262], M_closePath, 0, nullptr);
(void)js_mcall(g_112, W[178], M_fill, 0, nullptr); }
(void)js_mcall(g_112, W[263], M_stroke, 0, nullptr);
(void)js_mcall(g_112, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w30(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b30((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* a function, circle-face.js:53 */
static V b33(V *E, V q_142, V i_143) {
if (tru(i_143)) { (void)({ V t_315 = E[0]; V t_316 = ({ V t_317 = js_arr(nullptr, 0); js_push_all(t_317, q_142); t_317; }); js_mcall(t_315, W[268], M_lineTo, t_316.o->n, t_316.o->v); }); } else { (void)({ V t_318 = E[0]; V t_319 = ({ V t_320 = js_arr(nullptr, 0); js_push_all(t_320, q_142); t_320; }); js_mcall(t_318, W[253], M_moveTo, t_319.o->n, t_319.o->v); }); }
return UNDEF;
}
static V w33(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b33(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:53 */
static V b34(V *E, V q_144) {
return ({ V t_321 = E[0]; V t_322 = ({ V t_323 = js_arr(nullptr, 0); js_push_all(t_323, q_144); t_323; }); js_mcall(t_321, W[268], M_lineTo, t_322.o->n, t_322.o->v); });
}
static V w34(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b34(E, (n > 0 ? A[0] : UNDEF))); }
/* mouth, circle-face.js:50 */
static V b32(V *E, V x_125, V cx_126, V cy_127, float e_128, V p_129, V ink_130, V back_131, V w_132) {
if (w_132.t == T_UNDEF) w_132 = get(get(E[0].o->v[0], W[90], &C[45]), W[98], &C[46]); V T_133 = js_arr(nullptr, 0); (void)T_133;
V B_134 = js_arr(nullptr, 0); (void)B_134;
V wave_135 = ({ auto t_312 = get(p_129, W[119], &C[47]); tru(t_312) ? t_312 : N((float)(0)); }); (void)wave_135;
V tm_136 = ({ auto t_313 = get(p_129, W[265], &C[48]); tru(t_313) ? t_313 : N((float)(0)); }); (void)tm_136;
{ int i_137 = 0; (void)i_137; for (; ((i_137 <= 28)); i_137++) { float t_138 = (((float)(i_137) / (float)(14)) - (float)(1)); (void)t_138;
float b_139 = (((num(get(p_129, W[114], &C[49])) * num(get(get(E[0].o->v[0], W[90], &C[50]), W[109], &C[51]))) * (0.5f - (t_138 * t_138))) + (((num(wave_135) * sinf(((t_138 * (float)(8)) + (num(tm_136) * (float)(9))))) * ((float)(1) - (t_138 * t_138))) * (0.6f + (0.4f * sinf((num(tm_136) * 5.3f)))))); (void)b_139;
float o_140 = (num(get(p_129, W[115], &C[52])) * sqrtf(((float)(1) - (t_138 * t_138)))); (void)o_140;
V X_141 = js_add(cx_126, (num(js_add((t_138 * num(get(p_129, W[113], &C[53]))), get(p_129, W[122], &C[54]))) * e_128)); (void)X_141;
(void)js_mcall(T_133, W[266], M_push, 1, Vs({ js_arr(Vs({ X_141, js_add(cy_127, ((b_139 - (o_140 * num(get(get(E[0].o->v[0], W[90], &C[55]), W[110], &C[56])))) * e_128)) }), 2) }));
(void)js_mcall(B_134, W[267], M_unshift, 1, Vs({ js_arr(Vs({ X_141, js_add(cy_127, ((b_139 + o_140) * e_128)) }), 2) })); } }
(void)js_mcall(x_125, W[255], M_save, 0, nullptr);
set(x_125, W[258], ({ auto t_314 = S(W[256]); set(x_125, W[257], t_314, &C[57]); t_314; }), &C[58]);
(void)js_mcall(x_125, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(T_133, W[251], M_forEach, 1, Vs({ js_fn(w33, Vs({ x_125 }), 1) }));
if (((num(get(p_129, W[115], &C[59])) > 0.02f))) { (void)js_mcall(B_134, W[251], M_forEach, 1, Vs({ js_fn(w34, Vs({ x_125 }), 1) }));
(void)js_mcall(x_125, W[262], M_closePath, 0, nullptr);
set(x_125, W[260], back_131, &C[60]);
(void)js_mcall(x_125, W[178], M_fill, 0, nullptr); }
set(x_125, W[259], val((num(w_132) * e_128)), &C[61]);
set(x_125, W[261], ink_130, &C[62]);
(void)js_mcall(x_125, W[263], M_stroke, 0, nullptr);
(void)js_mcall(x_125, W[264], M_restore, 0, nullptr);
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
(void)js_mcall(E[0], W[252], M_beginPath, 0, nullptr);
(void)js_call(path_165, 0, nullptr);
set(E[0], W[259], val((w_164 * num(E[1]))), &C[65]);
set(E[0], W[261], E[2], &C[66]);
(void)js_mcall(E[0], W[263], M_stroke, 0, nullptr);
return UNDEF;
}
static V w37(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b37(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lidY, circle-face.js:64 */
static V b38(V *E, float q_173) {
return js_add(E[0], ((num(E[1]) - num(E[0])) * powr((q_173 / num(get(E[2].o->v[0], W[162], &C[79]))), (float)(2))));
}
static V w38(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b38(E, (n > 0 ? num(A[0]) : NAN))); }
/* edge, circle-face.js:70 */
static V b39(V *E, float w_176) {
{ int i_177 = (-20); (void)i_177; for (; ((i_177 <= 20)); i_177++) { float q_178 = (((float)(i_177) / (float)(20)) * w_176); (void)q_178;
V a_179 = js_call(E[0], 3, Vs({ E[1], N(q_178), js_call(E[2], 1, Vs({ N(q_178) })) })); (void)a_179;
if ((((float)(i_177) == (float)((-20))))) { (void)({ V t_337 = E[3]; V t_338 = ({ V t_339 = js_arr(nullptr, 0); js_push_all(t_339, a_179); t_339; }); js_mcall(t_337, W[253], M_moveTo, t_338.o->n, t_338.o->v); }); } else { (void)({ V t_340 = E[3]; V t_341 = ({ V t_342 = js_arr(nullptr, 0); js_push_all(t_342, a_179); t_342; }); js_mcall(t_340, W[268], M_lineTo, t_341.o->n, t_341.o->v); }); } } }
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
(void)({ V t_361 = E[0]; V t_362 = ({ V t_363 = js_arr(nullptr, 0); js_push_all(t_363, js_call(E[1], 3, Vs({ E[2], N(((-num(E[3])) * num(get(E[4], W[94], &C[133])))), N((num(E[5]) + num(E[6]))) }))); t_363; }); js_mcall(t_361, W[253], M_moveTo, t_362.o->n, t_362.o->v); });
(void)({ V t_364 = E[0]; V t_365 = ({ V t_366 = js_arr(nullptr, 0); js_push_all(t_366, js_call(E[1], 3, Vs({ E[2], N((float)(0)), N(((num(E[5]) - num(get(E[4], W[96], &C[134]))) + ((num(E[6]) + num(E[7])) / (float)(3)))) }))); js_push_all(t_366, js_call(E[1], 3, Vs({ E[2], N((num(E[3]) * num(get(E[4], W[95], &C[135])))), js_add(js_add(num(E[5]), get(E[4], W[97], &C[136])), num(E[7])) }))); t_366; }); js_mcall(t_364, W[279], M_quadraticCurveTo, t_365.o->n, t_365.o->v); });
return UNDEF;
}
static V w41(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b41(E)); }
/* draw, circle-face.js:57 */
static V b35(V *E, V x_145, V cx_146, V cy_147, V e_148, V p_149, V h_150, V ink_151, V dark_152, V back_153) {
if (tru(js_call(E[0].o->v[0], 0, nullptr))) { return UNDEF; }
if (tru(js_call(E[1].o->v[0], 0, nullptr))) { (void)js_mcall(js_global("window"), W[269], M_none, 6, Vs({ x_145, js_mcall(E[2], W[270], M_none, 0, nullptr), cx_146, cy_147, e_148, ink_151 }));
return UNDEF; }
(void)js_mcall(x_145, W[255], M_save, 0, nullptr);
set(x_145, W[258], ({ auto t_324 = S(W[256]); set(x_145, W[257], t_324, &C[63]); t_324; }), &C[64]);
bool day_154 = (num(js_call(E[3].o->v[0], 1, Vs({ dark_152 }))) > num(js_call(E[3].o->v[0], 1, Vs({ ink_151 })))); (void)day_154;
V eye_155 = ((day_154) ? dark_152 : ink_151); (void)eye_155;
V pupil_156 = ((day_154) ? ink_151 : dark_152); (void)pupil_156;
V at_157 = js_fn(w36, Vs({ e_148, cy_147 }), 2); (void)at_157;
V line_158 = js_fn(w37, Vs({ x_145, e_148, ink_151 }), 3); (void)line_158;
V its_159 = (tru(get(E[2], W[271], &C[67])) ? js_mcall(E[2], W[271], M_none, 0, nullptr) : NUL_()); (void)its_159;
V alone_160 = ({ auto t_325 = ({ auto t_326 = ({ auto t_327 = ({ auto t_328 = ({ auto t_329 = ({ auto t_330 = back_153; tru(t_330) ? B(!eq(get(E[2], W[147], &C[68]), B(false))) : t_330; }); tru(t_329) ? B((!tru(get(h_150, W[87], &C[69])))) : t_329; }); tru(t_328) ? B((!tru(get(h_150, W[88], &C[70])))) : t_328; }); tru(t_327) ? B((!tru(get(h_150, W[91], &C[71])))) : t_327; }); tru(t_326) ? B((!tru(get(h_150, W[90], &C[72])))) : t_326; }); tru(t_325) ? B((!tru(js_len(js_call(E[4].o->v[0], 0, nullptr))))) : t_325; }); (void)alone_160;
{ V l_331 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_331.t != T_OBJ || l_331.o->kind != K_ARR) js_bad("for of"); else for (int i_332 = 0; i_332 < l_331.o->n; i_332++) { V u_166 = l_331.o->v[i_332]; (void)u_166; { V t_167 = (((num(u_166) < (float)(0))) ? get(p_149, W[272], &C[73]) : get(p_149, W[273], &C[74])); (void)t_167;
float shut_168 = ((num(t_167) * num(t_167)) * ((float)(3) - ((float)(2) * num(t_167)))); (void)shut_168;
V side_169 = js_call(E[5].o->v[0], 3, Vs({ get(E[6].o->v[0], W[159], &C[75]), get(E[6].o->v[0], W[160], &C[76]), N(shut_168) })); (void)side_169;
V mid_170 = js_call(E[5].o->v[0], 3, Vs({ get(E[6].o->v[0], W[159], &C[77]), get(E[6].o->v[0], W[161], &C[78]), N(shut_168) })); (void)mid_170;
V lidY_171 = js_fn(w38, Vs({ mid_170, side_169, O(E[6].o) }), 3); (void)lidY_171;
V ex_172 = js_add(cx_146, ((num(u_166) * num(get(E[7].o->v[0], W[30], &C[80]))) * num(e_148))); (void)ex_172;
if (tru(alone_160)) { (void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[254], M_arc, 5, Vs({ ex_172, cy_147, e_148, N((float)(0)), E[8].o->v[0] }));
set(x_145, W[259], val((((float)(2) * num(get(E[7].o->v[0], W[147], &C[81]))) * num(e_148))), &C[82]);
set(x_145, W[261], back_153, &C[83]);
(void)js_mcall(x_145, W[263], M_stroke, 0, nullptr); }
if (tru(its_159)) { (void)js_mcall(E[2], W[89], M_none, 12, Vs({ x_145, its_159, u_166, ex_172, cy_147, e_148, N(shut_168), N(((num(get(p_149, W[120], &C[84])) * num(get(E[7].o->v[0], W[116], &C[85]))) / 0.28f)), N(((num(get(p_149, W[121], &C[86])) * num(get(E[7].o->v[0], W[116], &C[87]))) / 0.28f)), ink_151, dark_152, back_153 }));
continue; }
(void)js_mcall(x_145, W[255], M_save, 0, nullptr);
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[254], M_arc, 5, Vs({ ex_172, cy_147, e_148, N((float)(0)), E[8].o->v[0] }));
set(x_145, W[260], eye_155, &C[88]);
if (((shut_168 < 0.97f))) { (void)js_mcall(x_145, W[178], M_fill, 0, nullptr); }
(void)js_mcall(x_145, W[274], M_clip, 0, nullptr);
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)({ V t_334 = x_145; V t_335 = ({ V t_336 = js_arr(nullptr, 0); js_push_all(t_336, js_call(at_157, 3, Vs({ ex_172, N((num(get(p_149, W[120], &C[89])) * num(get(E[7].o->v[0], W[116], &C[90])))), N((num(get(p_149, W[121], &C[91])) * num(get(E[7].o->v[0], W[116], &C[92])))) }))); js_push(t_336, N((num(get(p_149, W[118], &C[93])) * num(e_148)))); js_push(t_336, N((float)(0))); js_push(t_336, E[8].o->v[0]); t_336; }); js_mcall(t_334, W[254], M_arc, t_335.o->n, t_335.o->v); });
set(x_145, W[260], pupil_156, &C[94]);
(void)js_mcall(x_145, W[178], M_fill, 0, nullptr);
if (((num(t_167) > (float)(0)))) { V edge_174 = js_fn(w39, Vs({ at_157, ex_172, lidY_171, x_145 }), 4); (void)edge_174;
float all_175 = ((shut_168 - num(get(E[6].o->v[0], W[164], &C[95]))) / ((float)(1) - num(get(E[6].o->v[0], W[164], &C[96])))); (void)all_175;
set(x_145, W[260], ({ auto t_343 = back_153; tru(t_343) ? t_343 : dark_152; }), &C[97]);
if (((all_175 > (float)(0)))) { (void)js_mcall(x_145, W[255], M_save, 0, nullptr);
({ V t_344 = x_145;  auto t_346 = (num(get(t_344, W[275], &C[98])) * all_175); set(t_344, W[275], val(t_346), &C[98]); (void)0; });
(void)js_mcall(x_145, W[276], M_fillRect, 4, Vs({ N((num(ex_172) - num(e_148))), N((num(cy_147) - num(e_148))), N(((float)(2) * num(e_148))), N(((float)(2) * num(e_148))) }));
(void)js_mcall(x_145, W[264], M_restore, 0, nullptr); }
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)js_call(edge_174, 1, Vs({ get(E[6].o->v[0], W[162], &C[99]) }));
(void)({ V t_347 = x_145; V t_348 = ({ V t_349 = js_arr(nullptr, 0); js_push_all(t_349, js_call(at_157, 3, Vs({ ex_172, N(1.1f), N((-1.1f)) }))); t_349; }); js_mcall(t_347, W[268], M_lineTo, t_348.o->n, t_348.o->v); });
(void)({ V t_350 = x_145; V t_351 = ({ V t_352 = js_arr(nullptr, 0); js_push_all(t_352, js_call(at_157, 3, Vs({ ex_172, N((-1.1f)), N((-1.1f)) }))); t_352; }); js_mcall(t_350, W[268], M_lineTo, t_351.o->n, t_351.o->v); });
(void)js_mcall(x_145, W[262], M_closePath, 0, nullptr);
(void)js_mcall(x_145, W[178], M_fill, 0, nullptr);
(void)js_mcall(x_145, W[255], M_save, 0, nullptr);
({ V t_353 = x_145;  auto t_355 = (num(get(t_353, W[275], &C[100])) * mn((float)(1), (shut_168 * (float)(4)))); set(t_353, W[275], val(t_355), &C[100]); (void)0; });
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)js_call(edge_174, 1, Vs({ get(E[6].o->v[0], W[163], &C[101]) }));
set(x_145, W[259], val((num(js_call(E[5].o->v[0], 3, Vs({ idx(get(E[6].o->v[0], W[107], &C[102]), 0), idx(get(E[6].o->v[0], W[107], &C[103]), 1), N(shut_168) }))) * num(e_148))), &C[104]);
set(x_145, W[261], ink_151, &C[105]);
(void)js_mcall(x_145, W[263], M_stroke, 0, nullptr);
(void)js_mcall(x_145, W[264], M_restore, 0, nullptr); }
(void)js_mcall(x_145, W[264], M_restore, 0, nullptr);
if ((((num(t_167) > 0.02f)) && ((num(side_169) > (float)((-1)))))) { float a_180 = asinf(num(js_call(E[9].o->v[0], 3, Vs({ side_169, N((float)((-1))), N((float)(1)) })))); (void)a_180;
(void)js_mcall(x_145, W[255], M_save, 0, nullptr);
set(x_145, W[261], ({ auto t_356 = back_153; tru(t_356) ? t_356 : dark_152; }), &C[106]);
set(x_145, W[259], val((0.047f * num(e_148))), &C[107]);
set(x_145, W[258], S(W[277]), &C[108]);
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[254], M_arc, 5, Vs({ ex_172, cy_147, js_add(e_148, (0.013f * num(e_148))), N((3.14159265f - a_180)), js_add(a_180, E[8].o->v[0]) }));
(void)js_mcall(x_145, W[263], M_stroke, 0, nullptr);
(void)js_mcall(x_145, W[264], M_restore, 0, nullptr); }
if (((day_154) && ((shut_168 < 0.97f)))) { float a_181 = asinf(num(js_call(E[9].o->v[0], 3, Vs({ side_169, N((float)((-1))), N((float)(1)) })))); (void)a_181;
float w_182 = mx(num(get(get(E[7].o->v[0], W[153], &C[109]), W[117], &C[110])), (num(get(get(E[7].o->v[0], W[153], &C[111]), W[107], &C[112])) * num(e_148))); (void)w_182;
(void)js_mcall(x_145, W[255], M_save, 0, nullptr);
set(x_145, W[258], S(W[277]), &C[113]);
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)({ V t_357 = x_145; V t_358 = ({ V t_359 = js_arr(nullptr, 0); js_push(t_359, ex_172); js_push(t_359, cy_147); js_push(t_359, N((num(e_148) - (w_182 / (float)(2))))); js_push_all(t_359, (((num(side_169) > (float)((-1)))) ? js_arr(Vs({ N(a_181), N((3.14159265f - a_181)) }), 2) : js_arr(Vs({ N((float)(0)), E[8].o->v[0] }), 2))); t_359; }); js_mcall(t_357, W[254], M_arc, t_358.o->n, t_358.o->v); });
set(x_145, W[259], val(w_182), &C[114]);
set(x_145, W[261], ink_151, &C[115]);
(void)js_mcall(x_145, W[263], M_stroke, 0, nullptr);
(void)js_mcall(x_145, W[264], M_restore, 0, nullptr); }
if (tru(get(h_150, W[88], &C[116]))) { set(x_145, W[260], ink_151, &C[117]);
(void)js_call(E[10].o->v[0], 7, Vs({ x_145, js_fn(w40, Vs({ at_157, ex_172 }), 2), e_148, u_166, N(shut_168), lidY_171, ({ auto t_360 = get(p_149, W[278], &C[118]); t_360.t > T_NULL ? t_360 : N((float)(1)); }) })); }
if (tru(get(h_150, W[87], &C[119]))) { V B_185 = get(E[7].o->v[0], W[87], &C[120]); (void)B_185;
float y_186 = ((num((tru(get(h_150, W[88], &C[121])) ? get(B_185, W[93], &C[122]) : get(B_185, W[92], &C[123]))) - (num((((num(u_166) < (float)(0))) ? get(p_149, W[111], &C[124]) : get(p_149, W[112], &C[125]))) * num(get(B_185, W[99], &C[126])))) + (((num(t_167) > 0.5f)) ? (num(get(B_185, W[102], &C[127])) * mn((float)(1), ((num(t_167) - 0.5f) * (float)(4)))) : (float)(0))); (void)y_186;
float i_187 = ((-num(get(p_149, W[123], &C[128]))) * num(get(B_185, W[100], &C[129]))); (void)i_187;
float o_188 = (num(get(p_149, W[123], &C[130])) * num(get(B_185, W[101], &C[131]))); (void)o_188;
(void)js_call(line_158, 2, Vs({ get(B_185, W[98], &C[132]), js_fn(w41, Vs({ x_145, at_157, ex_172, u_166, B_185, val(y_186), val(i_187), val(o_188) }), 8) })); } } } }
if (tru(get(h_150, W[91], &C[137]))) { V t_367 = js_call(at_157, 3, Vs({ cx_146, N((float)(0)), get(get(E[7].o->v[0], W[91], &C[138]), W[92], &C[139]) })); V X_189 = idx(t_367, 0); (void)X_189; V Y_190 = idx(t_367, 1); (void)Y_190;
set(x_145, W[260], ink_151, &C[140]);
(void)js_mcall(x_145, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[254], M_arc, 5, Vs({ X_189, Y_190, N(mx((float)(0), ((num(get(get(E[7].o->v[0], W[91], &C[141]), W[105], &C[142])) * num(e_148)) * num(({ auto t_368 = get(p_149, W[280], &C[143]); t_368.t > T_NULL ? t_368 : N((float)(1)); }))))), N((float)(0)), E[8].o->v[0] }));
(void)js_mcall(x_145, W[178], M_fill, 0, nullptr); }
if (tru(get(h_150, W[90], &C[144]))) { (void)js_call(E[11].o->v[0], 7, Vs({ x_145, cx_146, js_add(cy_147, (num((tru(get(h_150, W[91], &C[145])) ? get(get(E[7].o->v[0], W[90], &C[146]), W[108], &C[147]) : get(get(E[7].o->v[0], W[90], &C[148]), W[92], &C[149]))) * num(e_148))), e_148, p_149, ink_151, ({ auto t_369 = back_153; tru(t_369) ? t_369 : dark_152; }) })); }
(void)js_mcall(x_145, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w35(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b35(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* barFits, circle-face.js:89 */
static V b44(V *E, V x_194, V text_195, float room_196, V font_197, V k_198, V q_199, float h_200) {
float e_201 = (mn(num(get(E[0].o->v[0], W[136], &C[150])), (((num(get(E[0].o->v[0], W[137], &C[151])) * h_200) / (num(get(E[0].o->v[0], W[134], &C[152])) * num(k_198))) / num(js_call(E[1].o->v[0], 1, Vs({ q_199 }))))) * num(k_198)); (void)e_201;
{ V l_370 = js_arr(Vs({ get(E[0].o->v[0], W[140], &C[153]), N((num(get(E[0].o->v[0], W[140], &C[154])) - (float)(1))), N((num(get(E[0].o->v[0], W[140], &C[155])) - (float)(2))) }), 3); if (l_370.t != T_OBJ || l_370.o->kind != K_ARR) js_bad("for of"); else for (int i_371 = 0; i_371 < l_370.o->n; i_371++) { V px_202 = l_370.o->v[i_371]; (void)px_202; { set(x_194, W[281], js_call(font_197, 1, Vs({ px_202 })), &C[156]);
V w_203 = get(js_mcall(x_194, W[282], M_measureText, 1, Vs({ text_195 })), W[283], &C[157]); (void)w_203;
V fw_204 = js_call(E[2].o->v[0], 2, Vs({ N(e_201), k_198 })); (void)fw_204;
if (((num(js_add(js_add(fw_204, w_203), (num(get(E[0].o->v[0], W[139], &C[158])) * num(k_198)))) <= room_196))) { return js_objlit(KT[49], Vs({ px_202, w_203, N(e_201), js_add(js_add(fw_204, w_203), (num(get(E[0].o->v[0], W[139], &C[159])) * num(k_198))) }), 4); } } } }
return NUL_();
return UNDEF;
}
static V w44(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b44(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* pill, circle-face.js:93 */
static V b46(V *E) {
(void)js_mcall(E[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[284], M_roundRect, 5, Vs({ N(num(E[1])), N((num(E[2]) - (num(E[3]) / (float)(2)))), E[4], E[3], N((num(E[3]) / (float)(2))) }));
return UNDEF;
}
static V w46(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b46(E)); }
/* bar, circle-face.js:90 */
static bool b45(V *E, V x_205, float cx_206, V y_207, V h_208, V k_209, V open_210, V from_211, V p_212, V q_213, V text_214, V room_215, V font_216, V ink_217, V dark_218, V back_219) {
V f_220 = js_call(E[0].o->v[0], 7, Vs({ x_205, text_214, room_215, font_216, k_209, q_213, h_208 })); (void)f_220;
if (!tru(f_220)) { return (false); }
V e_221 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ get(from_211, W[250], &C[160]), get(f_220, W[250], &C[161]), open_210 })) : get(f_220, W[250], &C[162])); (void)e_221;
V fw_222 = js_call(E[2].o->v[0], 2, Vs({ e_221, k_209 })); (void)fw_222;
V w_223 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ js_add(fw_222, ((float)(6) * num(k_209))), get(f_220, W[211], &C[163]), open_210 })) : N((num(get(f_220, W[211], &C[164])) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_210 })))))); (void)w_223;
V hh_224 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ N(mn(num(h_208), ((num(js_call(E[3].o->v[0], 1, Vs({ q_213 }))) * num(e_221)) + ((float)(6) * num(k_209))))), h_208, open_210 })) : N((num(h_208) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_210 })))))); (void)hh_224;
V my_225 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ get(from_211, W[92], &C[165]), y_207, open_210 })) : y_207); (void)my_225;
float L_226 = (cx_206 - (num(w_223) / (float)(2))); (void)L_226;
V a0_227 = get(x_205, W[275], &C[166]); (void)a0_227;
V pill_228 = js_fn(w46, Vs({ x_205, val(L_226), my_225, hh_224, w_223 }), 5); (void)pill_228;
float a_229 = (num(a0_227) * num(js_call(E[4].o->v[0], 1, Vs({ N((num(open_210) * 1.5f)) })))); (void)a_229;
(void)js_mcall(x_205, W[255], M_save, 0, nullptr);
set(x_205, W[275], val(a_229), &C[167]);
(void)js_call(pill_228, 0, nullptr);
set(x_205, W[260], back_219, &C[168]);
(void)js_mcall(x_205, W[178], M_fill, 0, nullptr);
set(x_205, W[261], ink_217, &C[169]);
set(x_205, W[259], val((num(get(E[5].o->v[0], W[107], &C[170])) * num(k_209))), &C[171]);
(void)js_call(pill_228, 0, nullptr);
(void)js_mcall(x_205, W[263], M_stroke, 0, nullptr);
(void)js_call(pill_228, 0, nullptr);
(void)js_mcall(x_205, W[274], M_clip, 0, nullptr);
set(x_205, W[275], val((num(a0_227) * num(js_call(E[4].o->v[0], 1, Vs({ N(((num(open_210) * (float)(2)) - (float)(1))) }))))), &C[172]);
set(x_205, W[260], ink_217, &C[173]);
set(x_205, W[281], js_call(font_216, 1, Vs({ get(f_220, W[120], &C[174]) })), &C[175]);
set(x_205, W[285], S(W[209]), &C[176]);
set(x_205, W[287], S(W[286]), &C[177]);
(void)js_mcall(x_205, W[288], M_fillText, 3, Vs({ text_214, js_add(js_add(L_226, fw_222), (num(get(E[5].o->v[0], W[61], &C[178])) * num(k_209))), js_add(my_225, 0.5f) }));
(void)js_mcall(x_205, W[264], M_restore, 0, nullptr);
if (!tru(from_211)) { (void)js_mcall(x_205, W[255], M_save, 0, nullptr);
set(x_205, W[275], val(a_229), &C[179]); }
(void)js_call(E[6].o->v[0], 9, Vs({ x_205, N(((L_226 + (num(fw_222) / (float)(2))) + (num(js_call(E[1].o->v[0], 3, Vs({ N((float)(3)), N((float)(4)), open_210 }))) * num(k_209)))), N((num(my_225) - (((num(js_call(E[7].o->v[0], 1, Vs({ q_213 }))) - num(js_call(E[8].o->v[0], 1, Vs({ q_213 })))) / (float)(2)) * num(e_221)))), e_221, p_212, q_213, ink_217, dark_218, back_219 }));
if (!tru(from_211)) { (void)js_mcall(x_205, W[264], M_restore, 0, nullptr); }
return (true);
return 0;
}
static V w45(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b45(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF), (n > 13 ? A[13] : UNDEF), (n > 14 ? A[14] : UNDEF))); }
/* pill, circle-face.js:103 */
static V b48(V *E, V l_250) {
(void)js_mcall(E[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[284], M_roundRect, 5, Vs({ N((num(E[1]) - (num(E[2]) / (float)(2)))), N((num(E[3]) - (num(E[4]) / (float)(2)))), l_250, N(num(E[4])), N((num(E[4]) / (float)(2))) }));
(void)js_mcall(E[0], W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w48(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b48(E, (n > 0 ? A[0] : UNDEF))); }
/* meter, circle-face.js:102 */
static V b47(V *E, V x_230, V cx_231, float y_232, float k_233, float a_234, V part_235, V p_236, V q_237, V text_238, V font_239, V ink_240, V dark_241, V back_242) {
float u_243 = ((k_233 * (float)(390)) / (float)(360)); (void)u_243;
float w_244 = (num(get(E[0].o->v[0], W[98], &C[180])) * u_243); (void)w_244;
float h_245 = (num(get(E[0].o->v[0], W[134], &C[181])) * u_243); (void)h_245;
float e_246 = (mn(num(get(E[0].o->v[0], W[206], &C[182])), (num(get(E[0].o->v[0], W[207], &C[183])) / num(js_call(E[1].o->v[0], 1, Vs({ q_237 }))))) * u_243); (void)e_246;
float by_247 = (y_232 - ((num(js_add(js_add((((num(get(E[0].o->v[0], W[205], &C[184])) - num(get(E[0].o->v[0], W[92], &C[185]))) - num(get(E[0].o->v[0], W[206], &C[186]))) + (num(get(E[0].o->v[0], W[134], &C[187])) / (float)(2))), get(E[0].o->v[0], W[61], &C[188])), get(E[0].o->v[0], W[140], &C[189]))) / (float)(2)) * u_243)); (void)by_247;
V a0_248 = get(x_230, W[275], &C[190]); (void)a0_248;
V pill_249 = js_fn(w48, Vs({ x_230, cx_231, val(w_244), val(by_247), val(h_245) }), 5); (void)pill_249;
(void)js_mcall(x_230, W[255], M_save, 0, nullptr);
set(x_230, W[260], ink_240, &C[191]);
set(x_230, W[275], val(((num(a0_248) * a_234) * num(get(E[0].o->v[0], W[203], &C[192])))), &C[193]);
(void)js_call(pill_249, 1, Vs({ N(w_244) }));
set(x_230, W[275], val((num(a0_248) * a_234)), &C[194]);
if (((num(part_235) > (float)(0)))) { (void)js_call(pill_249, 1, Vs({ N(mx(h_245, (w_244 * num(js_call(E[2].o->v[0], 1, Vs({ part_235 })))))) })); }
set(x_230, W[290], S(W[289]), &C[195]);
set(x_230, W[281], js_call(font_239, 1, Vs({ N(((num(get(E[0].o->v[0], W[140], &C[196])) * (float)(390)) / (float)(360))) })), &C[197]);
set(x_230, W[285], S(W[291]), &C[198]);
set(x_230, W[287], S(W[286]), &C[199]);
(void)js_mcall(x_230, W[288], M_fillText, 3, Vs({ text_238, cx_231, N((by_247 + (num(js_add(js_add((num(get(E[0].o->v[0], W[134], &C[200])) / (float)(2)), get(E[0].o->v[0], W[61], &C[201])), (num(get(E[0].o->v[0], W[140], &C[202])) * 0.6f))) * u_243))) }));
(void)js_call(E[3].o->v[0], 9, Vs({ x_230, cx_231, N(((by_247 + ((num(get(E[0].o->v[0], W[205], &C[203])) - num(get(E[0].o->v[0], W[92], &C[204]))) * u_243)) - (((num(js_call(E[4].o->v[0], 1, Vs({ q_237 }))) - num(js_call(E[5].o->v[0], 1, Vs({ q_237 })))) / (float)(2)) * e_246))), N(e_246), p_236, q_237, ink_240, dark_241, back_242 }));
(void)js_mcall(x_230, W[264], M_restore, 0, nullptr);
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
return js_call(E[0], 2, Vs({ q_280, B(eq(get(E[1], W[182], &C[223]), S(W[172]))) }));
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:119 */
static V b54(V *E, V r_281, V i_282) {
if (tru(i_282)) { (void)({ V t_385 = E[0]; V t_386 = ({ V t_387 = js_arr(nullptr, 0); js_push_all(t_387, r_281); t_387; }); js_mcall(t_385, W[268], M_lineTo, t_386.o->n, t_386.o->v); }); } else { (void)({ V t_388 = E[0]; V t_389 = ({ V t_390 = js_arr(nullptr, 0); js_push_all(t_390, r_281); t_390; }); js_mcall(t_388, W[253], M_moveTo, t_389.o->n, t_389.o->v); }); }
return UNDEF;
}
static V w54(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b54(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dress, circle-face.js:113 */
static V b50(V *E, V x_252, V cx_253, V y_254, float c_255, V on_256, V ink_257, V dark_258, V back_259, V ey_260, float e_261, V h_262, V raise_263, float grow_264) {
if (raise_263.t == T_UNDEF) raise_263 = N((float)(0)); V shown_265 = get(x_252, W[275], &C[205]); (void)shown_265;
V tone_266 = js_objlit(KT[50], Vs({ ink_257, ink_257, ({ auto t_373 = back_259; tru(t_373) ? t_373 : dark_258; }) }), 3); (void)tone_266;
V rest_267 = (tru(js_mcall(on_256, W[292], M_includes, 1, Vs({ S(W[171]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_262, on_256 })), raise_263) : N((float)(0))); (void)rest_267;
V all_268 = ((tru(js_mcall(on_256, W[292], M_includes, 1, Vs({ S(W[171]) }))) && (tru(js_mcall(on_256, W[292], M_includes, 1, Vs({ S(W[172]) }))) || tru(js_mcall(on_256, W[292], M_includes, 1, Vs({ S(W[170]) }))))) ? ({ V t_374 = js_arr(nullptr, 0); js_push_all(t_374, on_256); js_push(t_374, S(W[190])); js_push_all(t_374, (tru(js_mcall(on_256, W[292], M_includes, 1, Vs({ S(W[172]) }))) ? js_arr(Vs({ S(W[189]) }), 1) : js_arr(nullptr, 0))); t_374; }) : on_256); (void)all_268;
V at_269 = js_fn(w51, Vs({ cx_253, val(grow_264), val(e_261), ey_260, O(E[1].o), raise_263, rest_267, val(c_255), y_254 }), 9); (void)at_269;
(void)js_mcall(x_252, W[255], M_save, 0, nullptr);
set(x_252, W[258], ({ auto t_376 = S(W[256]); set(x_252, W[257], t_376, &C[206]); t_376; }), &C[207]);
{ V l_377 = get(E[2].o->v[0], W[199], &C[208]); if (l_377.t != T_OBJ || l_377.o->kind != K_ARR) js_bad("for of"); else for (int i_378 = 0; i_378 < l_377.o->n; i_378++) { V l_274 = l_377.o->v[i_378]; (void)l_274; { if ((!tru(js_mcall(all_268, W[292], M_includes, 1, Vs({ get(l_274, W[182], &C[209]) }))) || ((eq(get(l_274, W[182], &C[210]), S(W[172]))) && ((grow_264 < 0.03f))))) { continue; }
V flip_275 = js_mcall(get(l_274, W[186], &C[211]), W[293], M_map, 1, Vs({ js_fn(w52, nullptr, 0) })); (void)flip_275;
{ V l_381 = ((eq(get(l_274, W[184], &C[212]), S(W[187]))) ? js_arr(Vs({ js_mcall(get(l_274, W[186], &C[213]), W[294], M_concat, 1, Vs({ js_mcall(flip_275, W[295], M_reverse, 0, nullptr) })) }), 1) : ((eq(get(l_274, W[184], &C[214]), S(W[179]))) ? js_arr(Vs({ get(l_274, W[186], &C[215]), flip_275 }), 2) : js_arr(Vs({ get(l_274, W[186], &C[216]) }), 1))); if (l_381.t != T_OBJ || l_381.o->kind != K_ARR) js_bad("for of"); else for (int i_382 = 0; i_382 < l_381.o->n; i_382++) { V pts_279 = l_381.o->v[i_382]; (void)pts_279; { set(x_252, W[275], ((eq(get(l_274, W[185], &C[217]), S(W[191]))) ? N((num(shown_265) * num(get(E[2].o->v[0], W[191], &C[218])))) : shown_265), &C[219]);
set(x_252, W[260], ({ auto t_384 = idx(tone_266, get(l_274, W[185], &C[220])); set(x_252, W[261], t_384, &C[221]); t_384; }), &C[222]);
(void)js_mcall(x_252, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(js_mcall(pts_279, W[293], M_map, 1, Vs({ js_fn(w53, Vs({ at_269, l_274 }), 2) })), W[251], M_forEach, 1, Vs({ js_fn(w54, Vs({ x_252 }), 1) }));
if ((eq(get(l_274, W[183], &C[224]), S(W[107])))) { set(x_252, W[259], val((num(get(l_274, W[98], &C[225])) * e_261)), &C[226]);
(void)js_mcall(x_252, W[263], M_stroke, 0, nullptr);
continue; }
(void)js_mcall(x_252, W[262], M_closePath, 0, nullptr);
(void)js_mcall(x_252, W[178], M_fill, 0, nullptr);
if (tru(get(l_274, W[147], &C[227]))) { set(x_252, W[261], idx(tone_266, get(l_274, W[147], &C[228])), &C[229]);
set(x_252, W[259], val((num(get(E[2].o->v[0], W[147], &C[230])) * e_261)), &C[231]);
(void)js_mcall(x_252, W[263], M_stroke, 0, nullptr); } } } } } } }
(void)js_mcall(x_252, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w50(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b50(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? num(A[9]) : NAN), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 && A[12].t != T_UNDEF ? num(A[12]) : (float)(1)))); }
/* small, circle-face.js:128 */
static float b57(V *E, V x_295, V cx_296, V cy_297, float h_298, V ink_299, V dark_300) {
float r_301 = (h_298 * num(get(get(E[0].o->v[0], W[34], &C[232]), W[105], &C[233]))); (void)r_301;
(void)js_call(E[1].o->v[0], 9, Vs({ x_295, cx_296, cy_297, N(r_301), ({ V t_391 = js_objlit(nullptr, nullptr, 0); js_assign(t_391, E[2].o->v[0]); js_put(t_391, W[120], N((num(idx(get(get(E[0].o->v[0], W[34], &C[234]), W[116], &C[235]), 0)) / num(get(E[0].o->v[0], W[116], &C[236]))))); js_put(t_391, W[121], N((num(idx(get(get(E[0].o->v[0], W[34], &C[237]), W[116], &C[238]), 1)) / num(get(E[0].o->v[0], W[116], &C[239]))))); t_391; }), E[3].o->v[0], ink_299, dark_300, NUL_() }));
return (((float)(2) * num(js_add(get(E[0].o->v[0], W[30], &C[240]), (float)(1)))) * r_301);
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
return ({ V t_393 = js_objlit(nullptr, nullptr, 0); js_assign(t_393, E[0].o->v[0]); js_assign(t_393, ((!tru(idx(E[1], n_54)) && ((num(get(E[2].o->v[0], W[103], &C[252])) >= (float)(0)))) ? idx(idx(get(E[3].o->v[0], W[130], &C[253]), get(E[2].o->v[0], W[103], &C[254])), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_393, ({ auto t_394 = idx(E[1], n_54); tru(t_394) ? t_394 : js_objlit(nullptr, nullptr, 0); })); t_393; });
}
static V w7(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b7(E, (n > 0 ? A[0] : UNDEF))); }
/* some, circle-face.js:12 */
static V b8(V q_55) {
return js_add(idx(q_55, 0), (js_random() * (num(idx(q_55, 1)) - num(idx(q_55, 0)))));
}
static V w8(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b8((n > 0 ? A[0] : UNDEF))); }
/* off, circle-face.js:18 */
static bool b10(V *E) {
return !!(tru(get(E[0], W[213], &C[255])) && tru(js_mcall(E[0], W[213], M_none, 0, nullptr)));
}
static V w10(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b10(E)); }
/* clock, circle-face.js:19 */
static bool b11(V *E) {
return !!(tru(get(E[0], W[270], &C[256])) && tru(js_mcall(E[0], W[270], M_none, 0, nullptr)));
}
static V w11(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b11(E)); }
/* has, circle-face.js:20 */
static V b12(V *E) {
bool on_59 = (!tru(js_call(E[0].o->v[0], 0, nullptr)) && !tru(js_call(E[1].o->v[0], 0, nullptr))); (void)on_59;
return js_objlit(KT[52], Vs({ ({ auto t_395 = B(on_59); tru(t_395) ? js_mcall(E[2], W[296], M_none, 1, Vs({ S(W[87]) })) : t_395; }), ({ auto t_396 = B(on_59); tru(t_396) ? js_mcall(E[2], W[296], M_none, 1, Vs({ S(W[88]) })) : t_396; }), ({ auto t_397 = B(on_59); tru(t_397) ? js_mcall(E[2], W[296], M_none, 1, Vs({ S(W[91]) })) : t_397; }), ({ auto t_398 = B(on_59); tru(t_398) ? js_mcall(E[2], W[296], M_none, 1, Vs({ S(W[90]) })) : t_398; }) }), 4);
return UNDEF;
}
static V w12(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b12(E)); }
/* a function, circle-face.js:21 */
static V b14(V *E, V q_60) {
return js_mcall(E[0], W[296], M_none, 1, Vs({ q_60 }));
}
static V w14(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b14(E, (n > 0 ? A[0] : UNDEF))); }
/* wears, circle-face.js:21 */
static V b13(V *E) {
return ((tru(js_call(E[0].o->v[0], 0, nullptr)) || tru(js_call(E[1].o->v[0], 0, nullptr))) ? js_arr(nullptr, 0) : js_mcall(get(E[2].o->v[0], W[192], &C[257]), W[297], M_filter, 1, Vs({ js_fn(w14, Vs({ E[3] }), 1) })));
}
static V w13(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b13(E)); }
/* seat, circle-face.js:23 */
static V b15(V *E, V h_61, V on_62) {
return idx(get(E[0].o->v[0], W[171], &C[258]), (tru(js_mcall(on_62, W[292], M_includes, 1, Vs({ S(W[172]) }))) ? S(W[172]) : (tru(get(h_61, W[87], &C[259])) ? S(W[87]) : (tru(get(h_61, W[88], &C[260])) ? S(W[88]) : S(W[89])))));
}
static V w15(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b15(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* up, circle-face.js:24 */
static V b16(V *E, V h_63, V on_64) {
return (tru(js_mcall(on_64, W[292], M_includes, 1, Vs({ S(W[171]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_63, on_64 })), get(get(E[1].o->v[0], W[171], &C[261]), W[175], &C[262])) : N(mx(mx(num(js_call(E[2].o->v[0], 1, Vs({ h_63 }))), num((tru(js_mcall(on_64, W[292], M_includes, 1, Vs({ S(W[170]) }))) ? get(E[1].o->v[0], W[194], &C[263]) : N((float)(0))))), num((tru(js_mcall(on_64, W[292], M_includes, 1, Vs({ S(W[172]) }))) ? get(E[1].o->v[0], W[172], &C[264]) : N((float)(0)))))));
}
static V w16(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b16(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* neck, circle-face.js:25 */
static V b17(V *E, V h_65) {
return (tru(get(h_65, W[90], &C[265])) ? js_add(get(get(E[0].o->v[0], W[197], &C[266]), W[90], &C[267]), (tru(get(h_65, W[91], &C[268])) ? get(get(E[0].o->v[0], W[197], &C[269]), W[177], &C[270]) : N((float)(0)))) : (tru(get(h_65, W[91], &C[271])) ? get(get(E[0].o->v[0], W[197], &C[272]), W[91], &C[273]) : get(get(E[0].o->v[0], W[197], &C[274]), W[89], &C[275])));
}
static V w17(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b17(E, (n > 0 ? A[0] : UNDEF))); }
/* down, circle-face.js:26 */
static V b18(V *E, V h_66, V on_67) {
return (tru(js_mcall(on_67, W[292], M_includes, 1, Vs({ S(W[169]) }))) ? js_add(js_call(E[0], 1, Vs({ h_66 })), ((num(get(E[1].o->v[0], W[195], &C[276])) * num(get(E[1].o->v[0], W[120], &C[277]))) / (float)(15))) : js_call(E[2].o->v[0], 1, Vs({ h_66 })));
}
static V w18(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b18(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:26 */
static V b20(V *E, V q_69) {
return ({ auto t_401 = idx(get(E[0].o->v[0], W[198], &C[279]), q_69); tru(t_401) ? t_401 : N((float)(0)); });
}
static V w20(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b20(E, (n > 0 ? A[0] : UNDEF))); }
/* out, circle-face.js:26 */
static float b19(V *E, V on_68) {
return ({ V t_399 = ({ V t_400 = js_arr(nullptr, 0); js_push(t_400, js_add(get(E[0].o->v[0], W[30], &C[278]), (float)(1))); js_push_all(t_400, js_mcall(on_68, W[293], M_map, 1, Vs({ js_fn(w20, Vs({ O(E[1].o) }), 1) }))); t_400; }); js_minmax(true, t_399.o->n, t_399.o->v); });
}
static V w19(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b19(E, (n > 0 ? A[0] : UNDEF))); }
/* top, circle-face.js:27 */
static V b21(V *E, V h_70) {
return (tru(get(h_70, W[87], &C[280])) ? get(get(E[0].o->v[0], W[149], &C[281]), W[87], &C[282]) : (tru(get(h_70, W[88], &C[283])) ? get(get(E[0].o->v[0], W[149], &C[284]), W[88], &C[285]) : get(get(E[0].o->v[0], W[149], &C[286]), W[89], &C[287])));
}
static V w21(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b21(E, (n > 0 ? A[0] : UNDEF))); }
/* bottom, circle-face.js:27 */
static V b22(V *E, V h_71) {
return (tru(get(h_71, W[90], &C[288])) ? get(get(E[0].o->v[0], W[150], &C[289]), W[90], &C[290]) : (tru(get(h_71, W[91], &C[291])) ? get(get(E[0].o->v[0], W[150], &C[292]), W[91], &C[293]) : get(get(E[0].o->v[0], W[150], &C[294]), W[89], &C[295])));
}
static V w22(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b22(E, (n > 0 ? A[0] : UNDEF))); }
/* light, circle-face.js:31 */
static float b24(V c_79) {
V v_80 = N(js_parseint(js_mcall(c_79, W[298], M_slice, 1, Vs({ N((float)(1)) })), (float)(16))); (void)v_80;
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
(void)js_mcall(l_83, W[266], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w26, Vs({ p_81, val(v_86), val(t_85) }), 3) })) })); } }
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
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? (((num(get(E[1].o->v[0], W[139], &C[296])) - ((float)(2) * num(get(E[1].o->v[0], W[61], &C[297])))) / (float)(2)) * k_193) : (num(get(E[1].o->v[0], W[138], &C[298])) * e_192));
}
static V w43(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b43(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* meterHigh, circle-face.js:108 */
static float b49(V *E, float k_251) {
return (((num(js_add((num(js_add(js_add(js_add((num(get(E[0].o->v[0], W[134], &C[301])) / (float)(2)), get(E[0].o->v[0], W[61], &C[302])), get(E[0].o->v[0], W[140], &C[303])), get(E[0].o->v[0], W[92], &C[304]))) - num(get(E[0].o->v[0], W[205], &C[305]))), get(E[0].o->v[0], W[206], &C[306]))) * k_251) * (float)(390)) / (float)(360));
}
static V w49(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b49(E, (n > 0 ? num(A[0]) : NAN))); }
/* lips, circle-face.js:125 */
static V b55(V *E, V h_283, V p_284) {
return ((tru(get(h_283, W[90], &C[307])) && tru(p_284)) ? js_add(js_add(js_add((tru(get(h_283, W[91], &C[308])) ? get(get(E[0].o->v[0], W[90], &C[309]), W[108], &C[310]) : get(get(E[0].o->v[0], W[90], &C[311]), W[92], &C[312])), ((fabsf(num(get(p_284, W[114], &C[313]))) * num(get(get(E[0].o->v[0], W[90], &C[314]), W[109], &C[315]))) / (float)(2))), mx((float)(0), num(get(p_284, W[115], &C[316])))), (num(get(get(E[0].o->v[0], W[90], &C[317]), W[98], &C[318])) / (float)(2))) : N((float)(0)));
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dressed, circle-face.js:126 */
static V b56(V *E, V x_285, V cx_286, V ey_287, V e_288, V on_289, V ink_290, V dark_291, V back_292, V h_293, V p_294) {
return js_call(E[0].o->v[0], 12, Vs({ x_285, cx_286, js_add(ey_287, (mx(num(js_call(E[1], 1, Vs({ h_293 }))), num(js_add(js_call(E[2], 2, Vs({ h_293, p_294 })), get(E[3].o->v[0], W[196], &C[319])))) * num(e_288))), N(((num(get(E[3].o->v[0], W[120], &C[320])) * num(e_288)) / (float)(15))), on_289, ink_290, dark_291, back_292, ey_287, e_288, h_293, N(((tru(get(h_293, W[87], &C[321])) && tru(p_294)) ? ((num(js_add(get(p_294, W[111], &C[322]), get(p_294, W[112], &C[323]))) / (float)(2)) * num(get(get(E[4].o->v[0], W[87], &C[324]), W[99], &C[325]))) : (float)(0))) }));
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* smallWide, circle-face.js:129 */
static float b58(V *E, float h_302) {
return ((((float)(2) * num(js_add(get(E[0].o->v[0], W[30], &C[326]), (float)(1)))) * h_302) * num(get(get(E[0].o->v[0], W[34], &C[327]), W[105], &C[328])));
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:5 */
static V b4(V api_1) {
Obj *F_2 = box(UNDEF); Obj *LID_3 = box(UNDEF); Obj *TAU_4 = box(UNDEF); Obj *mx_5 = box(UNDEF); Obj *cl_6 = box(UNDEF); Obj *REST_7 = box(UNDEF); Obj *BAR_9 = box(UNDEF); Obj *CL_10 = box(UNDEF); Obj *SELF_11 = box(UNDEF); Obj *by_12 = box(UNDEF); Obj *some_14 = box(UNDEF); Obj *off_16 = box(UNDEF); Obj *clock_17 = box(UNDEF); Obj *has_18 = box(UNDEF); Obj *wears_19 = box(UNDEF); Obj *seat_20 = box(UNDEF); Obj *up_21 = box(UNDEF); Obj *down_23 = box(UNDEF); Obj *top_25 = box(UNDEF); Obj *bottom_26 = box(UNDEF); Obj *light_28 = box(UNDEF); Obj *curve_29 = box(UNDEF); Obj *lashes_30 = box(UNDEF); Obj *mouth_32 = box(UNDEF); Obj *draw_33 = box(UNDEF); Obj *span_34 = box(UNDEF); Obj *faceWide_35 = box(UNDEF); Obj *barFits_36 = box(UNDEF); Obj *MT_38 = box(UNDEF); Obj *ROOT_41 = box(UNDEF); Obj *dress_42 = box(UNDEF); Obj *NONE_45 = box(UNDEF); V self_15 = js_fn(w9, Vs({ O(has_18), O(by_12), O(SELF_11), O(some_14) }), 4); (void)self_15; V place_27 = js_fn(w23, Vs({ O(wears_19), O(up_21), O(down_23), O(F_2), O(CL_10) }), 5); (void)place_27; bset(lashes_30, js_fn(w27, Vs({ O(F_2), O(mx_5), O(curve_29), O(TAU_4) }), 4)); V smile_31 = js_fn(w30, nullptr, 0); (void)smile_31; bset(mouth_32, js_fn(w32, Vs({ O(F_2) }), 1)); bset(draw_33, js_fn(w35, Vs({ O(off_16), O(clock_17), api_1, O(light_28), O(wears_19), O(mx_5), O(LID_3), O(F_2), O(TAU_4), O(cl_6), O(lashes_30), O(mouth_32) }), 12)); bset(barFits_36, js_fn(w44, Vs({ O(BAR_9), O(span_34), O(faceWide_35) }), 3)); V bar_37 = js_fn(w45, Vs({ O(barFits_36), O(mx_5), O(faceWide_35), O(span_34), O(cl_6), O(BAR_9), O(draw_33), O(bottom_26), O(top_25) }), 9); (void)bar_37; V meter_39 = js_fn(w47, Vs({ O(MT_38), O(span_34), O(cl_6), O(draw_33), O(bottom_26), O(top_25) }), 6); (void)meter_39; bset(dress_42, js_fn(w50, Vs({ O(seat_20), O(ROOT_41), O(CL_10) }), 3)); V small_46 = js_fn(w57, Vs({ O(F_2), O(draw_33), O(REST_7), O(NONE_45) }), 4); (void)small_46; 
bset(F_2, get(get(js_global("window"), W[248], &C[241]), W[242], &C[242]));
bset(LID_3, get(get(js_global("window"), W[248], &C[243]), W[243], &C[244]));
bset(TAU_4, val((3.14159265f * (float)(2))));
bset(mx_5, js_fn(w5, nullptr, 0));
bset(cl_6, js_fn(w6, nullptr, 0));
bset(REST_7, ({ V t_392 = js_objlit(nullptr, nullptr, 0); js_put(t_392, W[272], N((float)(0))); js_put(t_392, W[273], N((float)(0))); js_put(t_392, W[120], N((float)(0))); js_put(t_392, W[121], N((float)(0))); js_put(t_392, W[118], get(F_2->v[0], W[148], &C[245])); js_put(t_392, W[123], N((float)(0))); js_put(t_392, W[122], N((float)(0))); js_put(t_392, W[119], N((float)(0))); js_put(t_392, W[265], N((float)(0))); js_assign(t_392, get(F_2->v[0], W[151], &C[246])); t_392; }));
V MOODS_8 = get(F_2->v[0], W[154], &C[247]); (void)MOODS_8;
bset(BAR_9, get(F_2->v[0], W[158], &C[248]));
bset(CL_10, get(get(js_global("window"), W[248], &C[249]), W[244], &C[250]));
bset(SELF_11, get(F_2->v[0], W[155], &C[251]));
bset(by_12, js_objlit(KT[51], Vs({ N((float)((-1))), N((float)(0)), N((float)(0)) }), 3));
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


bset(MT_38, get(get(js_global("window"), W[248], &C[299]), W[246], &C[300]));

V meterHigh_40 = js_fn(w49, Vs({ O(MT_38) }), 1); (void)meterHigh_40;
bset(ROOT_41, val((-2.2f)));

V lips_43 = js_fn(w55, Vs({ O(F_2) }), 1); (void)lips_43;
V dressed_44 = js_fn(w56, Vs({ O(dress_42), neck_22, lips_43, O(CL_10), O(F_2) }), 5); (void)dressed_44;
bset(NONE_45, js_objlit(nullptr, nullptr, 0));

V smallWide_47 = js_fn(w58, Vs({ O(F_2) }), 1); (void)smallWide_47;
return js_objlit(KT[53], Vs({ off_16->v[0], draw_33->v[0], mouth_32->v[0], smile_31, seat_20->v[0], place_27, wears_19->v[0], dress_42->v[0], dressed_44, up_21->v[0], down_23->v[0], out_24, CL_10->v[0], bar_37, barFits_36->v[0], meter_39, meterHigh_40, self_15, get(SELF_11->v[0], W[133], &C[329]), mood_13, top_25->v[0], bottom_26->v[0], MOODS_8, BAR_9->v[0], has_18->v[0], small_46, smallWide_47, REST_7->v[0], get(F_2->v[0], W[152], &C[330]), get(F_2->v[0], W[156], &C[331]), get(F_2->v[0], W[157], &C[332]) }), 31);
return UNDEF;
}
static V w4(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b4((n > 0 ? A[0] : UNDEF))); }
/* the script circle-face.js */
static void s59(void) {
set(js_global("window"), W[319], js_fn(w4, nullptr, 0), &C[333]);

}
/* cl, his-hand.js:4 */
static float b62(V v_406) {
return mx((float)(0), mn((float)(1), num(v_406)));
}
static V w62(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b62((n > 0 ? A[0] : UNDEF))); }
/* at, his-hand.js:8 */
static V b66(V *E, V p_438) {
V u_426 = idx(p_438, 0); (void)u_426; V v_427 = idx(p_438, 1); (void)v_427; return js_arr(Vs({ js_add(get(E[0], W[216], &C[338]), ((((num(u_426) * num(get(E[0], W[71], &C[339]))) * num(E[1])) - (num(v_427) * num(E[2]))) * num(get(E[0], W[320], &C[340])))), js_add(get(E[0], W[92], &C[341]), ((((num(u_426) * num(get(E[0], W[71], &C[342]))) * num(E[2])) + (num(v_427) * num(E[1]))) * num(get(E[0], W[320], &C[343])))) }), 2);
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
(void)js_mcall(x_407, W[252], M_beginPath, 0, nullptr);
(void)({ V t_441 = x_407; V t_442 = ({ V t_443 = js_arr(nullptr, 0); js_push_all(t_443, idx(P_408, 0)); t_443; }); js_mcall(t_441, W[253], M_moveTo, t_442.o->n, t_442.o->v); });
{ int i_411 = 0; (void)i_411; for (; (((float)((i_411 + 1)) < js_len(P_408))); i_411++) { V a_412 = js_call(p_409, 1, Vs({ N((float)((i_411 - 1))) })); (void)a_412; V b_413 = js_call(p_409, 1, Vs({ N((float)(i_411)) })); (void)b_413; V c_414 = js_call(p_409, 1, Vs({ N((float)((i_411 + 1))) })); (void)c_414; V d_415 = js_call(p_409, 1, Vs({ N((float)((i_411 + 2))) })); (void)d_415;
(void)({ V t_444 = x_407; V t_445 = ({ V t_446 = js_arr(nullptr, 0); js_push(t_446, js_add(idx(b_413, 0), ((num(idx(c_414, 0)) - num(idx(a_412, 0))) / (float)(6)))); js_push(t_446, js_add(idx(b_413, 1), ((num(idx(c_414, 1)) - num(idx(a_412, 1))) / (float)(6)))); js_push(t_446, N((num(idx(c_414, 0)) - ((num(idx(d_415, 0)) - num(idx(b_413, 0))) / (float)(6))))); js_push(t_446, N((num(idx(c_414, 1)) - ((num(idx(d_415, 1)) - num(idx(b_413, 1))) / (float)(6))))); js_push_all(t_446, c_414); t_446; }); js_mcall(t_444, W[321], M_bezierCurveTo, t_445.o->n, t_445.o->v); }); } }
return UNDEF;
}
static V w63(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b63((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b68(V *E, V k_430) {
return js_add(idx(E[0], k_430), ((num(js_add(idx(idx(get(PT_402, W[200], &C[353]), E[1]), k_430), ((num(idx(idx(get(PT_402, W[201], &C[354]), E[1]), k_430)) - num(idx(idx(get(PT_402, W[200], &C[355]), E[1]), k_430))) * num(E[2])))) - num(idx(E[0], k_430))) * num(E[3])));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b67(V *E, V o_428, V i_429) {
return js_call(E[0], 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w68, Vs({ o_428, i_429, val(num(E[1])), val(num(E[2])) }), 4) })) }));
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:11 */
static V b69(V *E, V k_433) {
return js_add(idx(E[0], k_433), ((num(idx(E[1], k_433)) - num(idx(E[0], k_433))) * num(E[2])));
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69(E, (n > 0 ? A[0] : UNDEF))); }
/* draw, his-hand.js:7 */
static V b65(V x_416, V H_417, V ink_418, V back_419) {
float co_420 = cosf(num(get(H_417, W[105], &C[334]))); (void)co_420;
float si_421 = sinf(num(get(H_417, W[105], &C[335]))); (void)si_421;
float c_422 = b62(get(H_417, W[200], &C[336])); (void)c_422;
float f_423 = b62(get(H_417, W[201], &C[337])); (void)f_423;
V at_424 = js_fn(w66, Vs({ H_417, val(co_420), val(si_421) }), 3); (void)at_424;
(void)js_mcall(x_416, W[255], M_save, 0, nullptr);
set(x_416, W[258], ({ auto t_439 = S(W[256]); set(x_416, W[257], t_439, &C[344]); t_439; }), &C[345]);
set(x_416, W[261], ink_418, &C[346]);
set(x_416, W[260], back_419, &C[347]);
set(x_416, W[259], val(((num(get(PT_402, W[107], &C[348])) * num(get(H_417, W[320], &C[349]))) * num(({ auto t_440 = get(H_417, W[107], &C[350]); tru(t_440) ? t_440 : N((float)(1)); })))), &C[351]);
(void)b63(x_416, js_mcall(get(PT_402, W[104], &C[352]), W[293], M_map, 1, Vs({ js_fn(w67, Vs({ at_424, val(f_423), val(c_422) }), 3) })));
(void)js_mcall(x_416, W[178], M_fill, 0, nullptr);
(void)js_mcall(x_416, W[263], M_stroke, 0, nullptr);
float fold_425 = b62(N((((float)(2) * c_422) - (float)(1)))); (void)fold_425;
if (((fold_425 > (float)(0)))) { { V l_447 = get(PT_402, W[202], &C[356]); if (l_447.t != T_OBJ || l_447.o->kind != K_ARR) js_bad("for of"); else for (int i_448 = 0; i_448 < l_447.o->n; i_448++) { V t_449 = l_447.o->v[i_448]; V a_431 = idx(t_449, 0); (void)a_431; V b_432 = idx(t_449, 1); (void)b_432; { (void)b63(x_416, js_arr(Vs({ js_call(at_424, 1, Vs({ a_431 })), js_call(at_424, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w69, Vs({ a_431, b_432, val(fold_425) }), 3) })) })) }), 2));
(void)js_mcall(x_416, W[263], M_stroke, 0, nullptr); } } } }
(void)js_mcall(x_416, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w65(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b65((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, his-hand.js:13 */
static V b70(V x_434, V H_435, V ink_436, V back_437) {
return b65(x_434, ({ V t_450 = js_objlit(nullptr, nullptr, 0); js_put(t_450, W[200], N((float)(1))); js_put(t_450, W[201], N((float)(1))); js_assign(t_450, H_435); t_450; }), ink_436, back_437);
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* the script his-hand.js */
static void s71(void) {
draw_405 = js_fn(w65, nullptr, 0); 
PT_402 = get(get(js_global("window"), W[248], &C[357]), W[245], &C[358]);
cl_403 = js_fn(w62, nullptr, 0);
smooth_404 = js_fn(w63, nullptr, 0);

set(js_global("window"), W[323], js_objlit(KT[54], Vs({ draw_405, js_fn(w70, nullptr, 0), get(PT_402, W[26], &C[359]) }), 3), &C[360]);

}
/* a function, clock-faces.js:28 */
static V b80(V *E, V q_493, V i_494) {
if (!tru(i_494)) { (void)js_mcall(E[0], W[253], M_moveTo, 2, Vs({ idx(q_493, 0), idx(q_493, 1) })); } else { if (((js_len(q_493) == (float)(2)))) { (void)js_mcall(E[0], W[268], M_lineTo, 2, Vs({ idx(q_493, 0), idx(q_493, 1) })); } else { if (((js_len(q_493) == (float)(6)))) { (void)js_mcall(E[0], W[321], M_bezierCurveTo, 6, Vs({ idx(q_493, 0), idx(q_493, 1), idx(q_493, 2), idx(q_493, 3), idx(q_493, 4), idx(q_493, 5) })); } else { (void)js_mcall(E[0], W[262], M_closePath, 0, nullptr); } } }
return UNDEF;
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* digit, clock-faces.js:26 */
static V b79(V g_482, V n_483, V x_484, V y_485, float h_486, float pen_487, V ink_488, V r_489, V sx_490, V rim_491) {
float k_492 = (h_486 / (float)(100)); (void)k_492;
(void)js_mcall(g_482, W[255], M_save, 0, nullptr);
(void)js_mcall(g_482, W[324], M_translate, 2, Vs({ x_484, y_485 }));
if (tru(r_489)) { (void)js_mcall(g_482, W[325], M_rotate, 1, Vs({ r_489 })); }
(void)js_mcall(g_482, W[326], M_scale, 2, Vs({ N((k_492 * mx(0.04f, num(sx_490)))), N(k_492) }));
(void)js_mcall(g_482, W[324], M_translate, 2, Vs({ N((float)((-30))), N((float)((-50))) }));
set(g_482, W[258], ({ auto t_689 = S(W[256]); set(g_482, W[257], t_689, &C[361]); t_689; }), &C[362]);
(void)js_mcall(g_482, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(idx(DIGITS_461, n_483), W[251], M_forEach, 1, Vs({ js_fn(w80, Vs({ g_482 }), 1) }));
if (tru(rim_491)) { set(g_482, W[261], DARK_451, &C[363]);
set(g_482, W[259], val(((pen_487 + (float)(9)) / k_492)), &C[364]);
(void)js_mcall(g_482, W[263], M_stroke, 0, nullptr); }
set(g_482, W[261], ink_488, &C[365]);
set(g_482, W[259], val((pen_487 / k_492)), &C[366]);
(void)js_mcall(g_482, W[263], M_stroke, 0, nullptr);
(void)js_mcall(g_482, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* number, clock-faces.js:31 */
static V b81(V g_495, float v_496, V two_497, float x_498, V y_499, float h_500, V pen_501, V gap_502, V ink_503) {
V wide_504 = js_add((h_500 * 0.6f), gap_502); (void)wide_504;
V both_505 = ({ auto t_690 = two_497; tru(t_690) ? t_690 : B((v_496 > (float)(9))); }); (void)both_505;
if (tru(both_505)) { (void)b79(g_495, N(floorf((v_496 / (float)(10)))), N((x_498 - (num(wide_504) / (float)(2)))), y_499, h_500, num(pen_501), ink_503, N((float)(0)), N((float)(1)), B(false)); }
(void)b79(g_495, N(fmodf(v_496, (float)(10))), N((tru(both_505) ? (x_498 + (num(wide_504) / (float)(2))) : x_498)), y_499, h_500, num(pen_501), ink_503, N((float)(0)), N((float)(1)), B(false));
return UNDEF;
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* disc, clock-faces.js:32 */
static V b82(V g_506, V x_507, V y_508, V r_509, V c_510) {
if (((num(r_509) <= (float)(0)))) { return UNDEF; }
set(g_506, W[260], c_510, &C[367]);
(void)js_mcall(g_506, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_506, W[254], M_arc, 5, Vs({ x_507, y_508, r_509, N((float)(0)), N(TAU_455) }));
(void)js_mcall(g_506, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* px, clock-faces.js:9 */
static float b77(V a_478, float r_479) {
return (sinf(num(a_478)) * r_479);
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* py, clock-faces.js:9 */
static float b78(V a_480, float r_481) {
return ((-cosf(num(a_480))) * r_481);
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* ball, clock-faces.js:45 */
static V b87(V g_547, V a_548, V r_549) {
if (((num(r_549) > (float)(0)))) { (void)({ auto a_691 = g_547; auto a_692 = N(b77(a_548, EDGE_468)); auto a_693 = N(b78(a_548, EDGE_468)); auto a_694 = js_add(r_549, 3.5f); auto a_695 = DARK_451; b82(a_691, a_692, a_693, a_694, a_695); });
(void)({ auto a_696 = g_547; auto a_697 = N(b77(a_548, EDGE_468)); auto a_698 = N(b78(a_548, EDGE_468)); auto a_699 = r_549; auto a_700 = LIGHT_452; b82(a_696, a_697, a_698, a_699, a_700); }); }
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* cl, clock-faces.js:9 */
static float b74(V v_472) {
return mx((float)(0), mn((float)(1), num(v_472)));
}
static V w74(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b74((n > 0 ? A[0] : UNDEF))); }
/* ease, clock-faces.js:9 */
static float b76(V v_476) {
float k_477 = b74(v_476); (void)k_477;
return ((k_477 * k_477) * ((float)(3) - ((float)(2) * k_477)));
return 0;
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? A[0] : UNDEF))); }
/* mix, clock-faces.js:9 */
static float b75(float a_473, float b_474, float k_475) {
return (a_473 + ((b_474 - a_473) * k_475));
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* part, clock-faces.js:35 */
static V b85(V g_523, float a_524, V f_525) {
V was_526 = get(g_523, W[275], &C[368]); (void)was_526;
set(g_523, W[275], val((num(was_526) * a_524)), &C[369]);
(void)js_call(f_525, 0, nullptr);
set(g_523, W[275], was_526, &C[370]);
return UNDEF;
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* ring, clock-faces.js:34 */
static V b84(V g_517, V x_518, V y_519, V r_520, V w_521, V c_522) {
set(g_517, W[261], c_522, &C[371]);
set(g_517, W[259], w_521, &C[372]);
(void)js_mcall(g_517, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_517, W[254], M_arc, 5, Vs({ x_518, y_519, r_520, N((float)(0)), N(TAU_455) }));
(void)js_mcall(g_517, W[263], M_stroke, 0, nullptr);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, clock-faces.js:50 */
static V b89(V *E) {
return b84(E[0], N((float)(0)), N((float)(0)), N((float)(174)), N((float)(6)), LIGHT_452);
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89(E)); }
/* bar, clock-faces.js:33 */
static V b83(V g_511, V a_512, V r0_513, V r1_514, V pen_515, V c_516) {
set(g_511, W[261], c_516, &C[376]);
set(g_511, W[259], pen_515, &C[377]);
set(g_511, W[258], S(W[256]), &C[378]);
(void)js_mcall(g_511, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_511, W[253], M_moveTo, 2, Vs({ N(b77(a_512, num(r0_513))), N(b78(a_512, num(r0_513))) }));
(void)js_mcall(g_511, W[268], M_lineTo, 2, Vs({ N(b77(a_512, num(r1_514))), N(b78(a_512, num(r1_514))) }));
(void)js_mcall(g_511, W[263], M_stroke, 0, nullptr);
return UNDEF;
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* seconds, clock-faces.js:46 */
static V b88(V g_550, V how_551, V glide_552, float s_553, V from_554) {
float n_555 = floorf(s_553); (void)n_555;
float f_556 = (s_553 - n_555); (void)f_556;
float a_557 = ((n_555 / (float)(60)) * TAU_455); (void)a_557;
if (((eq(how_551, N((float)(1)))) && !tru(glide_552))) { if (((f_556 < 0.22f))) { (void)b87(g_550, N((a_557 - (TAU_455 / (float)(60)))), N((BALL_469 * ((float)(1) - b76(N((f_556 / 0.22f))))))); }
(void)b87(g_550, N(a_557), N((BALL_469 * (((f_556 < 0.22f)) ? (b76(N((f_556 / 0.22f))) * 1.15f) : b75(1.15f, (float)(1), b76(N(((f_556 - 0.22f) / 0.15f)))))))); }
if (((eq(how_551, N((float)(1)))) && tru(glide_552))) { (void)b87(g_550, N(((s_553 / (float)(60)) * TAU_455)), N(BALL_469)); }
if ((eq(how_551, N((float)(2))))) { float to_558 = (tru(glide_552) ? s_553 : (tru(n_555) ? ((n_555 - (float)(1)) + b76(N((f_556 / 0.22f)))) : (float)(0))); (void)to_558;
(void)b85(g_550, 0.16f, js_fn(w89, Vs({ g_550 }), 1));
set(g_550, W[259], val(6), &C[373]);
set(g_550, W[258], S(W[256]), &C[374]);
set(g_550, W[261], LIGHT_452, &C[375]);
float top_559 = ((-TAU_455) / (float)(4)); (void)top_559;
if (((s_553 < 0.8f))) { (void)js_mcall(g_550, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_550, W[254], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(((b76(N((s_553 / 0.8f))) * TAU_455) + top_559)), N((TAU_455 + top_559)) }));
(void)js_mcall(g_550, W[263], M_stroke, 0, nullptr); }
(void)js_mcall(g_550, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_550, W[254], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(top_559), N((mx(0.001f, ((to_558 / (float)(60)) * TAU_455)) + top_559)) }));
(void)js_mcall(g_550, W[263], M_stroke, 0, nullptr); }
if (((eq(how_551, N((float)(3)))) && tru(glide_552))) { (void)b83(g_550, N(((s_553 / (float)(60)) * TAU_455)), from_554, N((float)(168)), N(2.6f), LIGHT_452); }
if (((eq(how_551, N((float)(3)))) && !tru(glide_552))) { float k_560 = (((f_556 < 0.14f)) ? (b76(N((f_556 / 0.14f))) * 1.12f) : ((float)(1) + ((0.12f * expf(((-(f_556 - 0.14f)) * (float)(22)))) * cosf(((f_556 - 0.14f) * (float)(40)))))); (void)k_560;
(void)b83(g_550, N(((((n_555 - (float)(1)) + k_560) / (float)(60)) * TAU_455)), from_554, N((float)(168)), N(2.6f), LIGHT_452); }
return UNDEF;
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, clock-faces.js:38 */
static V b86(V g_527, V t_528, float x_529, V y_530, float e_531, V ink_532) {
V Z_533 = get(get(get(js_global("window"), W[248], &C[382]), W[247], &C[383]), W[34], &C[384]); (void)Z_533;
float h_534 = (num(get(Z_533, W[175], &C[385])) * e_531); (void)h_534;
float w_535 = (0.6f * h_534); (void)w_535;
V D_536 = ((((num(idx(t_528, 0)) > (float)(9))) || tru(idx(t_528, 2))) ? js_arr(Vs({ N(floorf((num(idx(t_528, 0)) / (float)(10)))), N(fmodf(num(idx(t_528, 0)), (float)(10))) }), 2) : js_arr(Vs({ idx(t_528, 0) }), 1)); (void)D_536;
float gap_537 = (num(get(Z_533, W[61], &C[386])) * h_534); (void)gap_537;
float mid_538 = (num(get(Z_533, W[235], &C[387])) * h_534); (void)mid_538;
float step_539 = (w_535 + gap_537); (void)step_539;
float all_540 = ((((js_len(D_536) + (float)(2)) * w_535) + (js_len(D_536) * gap_537)) + mid_538); (void)all_540;
float at_541 = ((x_529 - (all_540 / (float)(2))) + (w_535 / (float)(2))); (void)at_541;
{ V l_701 = D_536; if (l_701.t != T_OBJ || l_701.o->kind != K_ARR) js_bad("for of"); else for (int i_702 = 0; i_702 < l_701.o->n; i_702++) { V n_543 = l_701.o->v[i_702]; (void)n_543; { (void)b79(g_527, n_543, N(at_541), y_530, h_534, (num(get(Z_533, W[234], &C[388])) * h_534), ink_532, N((float)(0)), N((float)(1)), B(false));
at_541 += step_539; } } }
float edge_542 = ((at_541 - gap_537) - (w_535 / (float)(2))); (void)edge_542;
{ V l_704 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_704.t != T_OBJ || l_704.o->kind != K_ARR) js_bad("for of"); else for (int i_705 = 0; i_705 < l_704.o->n; i_705++) { V s_544 = l_704.o->v[i_705]; (void)s_544; { (void)b82(g_527, N((edge_542 + (mid_538 / (float)(2)))), js_add(y_530, ((num(s_544) * 0.2f) * h_534)), N((num(get(Z_533, W[72], &C[389])) * h_534)), ink_532); } } }
{ V l_707 = js_arr(Vs({ js_arr(Vs({ N(floorf((num(idx(t_528, 1)) / (float)(10)))), N((float)(0)) }), 2), js_arr(Vs({ N(fmodf(num(idx(t_528, 1)), (float)(10))), N((float)(1)) }), 2) }), 2); if (l_707.t != T_OBJ || l_707.o->kind != K_ARR) js_bad("for of"); else for (int i_708 = 0; i_708 < l_707.o->n; i_708++) { V t_709 = l_707.o->v[i_708]; V n_545 = idx(t_709, 0); (void)n_545; V i_546 = idx(t_709, 1); (void)i_546; { (void)b79(g_527, n_545, N((((edge_542 + mid_538) + (w_535 / (float)(2))) + (num(i_546) * step_539))), y_530, h_534, (num(get(Z_533, W[234], &C[390])) * h_534), ink_532, N((float)(0)), N((float)(1)), B(false)); } } }
return UNDEF;
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* H, clock-faces.js:62 */
static V b97(V *E, V w_603) {
return js_objlit(KT[55], Vs({ N(num(E[0])), N(num(E[1])), E[2], N((float)(num(E[3]))), E[4], N((float)(1)), N((float)(1)), w_603 }), 8);
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, clock-faces.js:61 */
static V b96(V *E, V g_592, V a_593, float tip_594, V U_595, V full_596) {
int side_597 = (((sinf(num(a_593)) >= (-0.000001f))) ? 1 : (-1)); (void)side_597;
float off_598 = ((0.17f * num(U_595)) * (float)(side_597)); (void)off_598;
float line_599 = (tru(full_596) ? 1.9f : 1.1f); (void)line_599;
float x_600 = (b77(a_593, (tip_594 - (1.2f * num(U_595)))) + (off_598 * cosf(num(a_593)))); (void)x_600;
float y_601 = (b78(a_593, (tip_594 - (1.2f * num(U_595)))) + (off_598 * sinf(num(a_593)))); (void)y_601;
V H_602 = js_fn(w97, Vs({ val(x_600), val(y_601), a_593, val(side_597), U_595 }), 5); (void)H_602;
(void)js_call(E[0].o->v[0], 4, Vs({ g_592, js_call(H_602, 1, Vs({ N((line_599 + (69.6f / num(U_595)))) })), DARK_451, DARK_451 }));
(void)js_call(E[0].o->v[0], 4, Vs({ g_592, js_call(H_602, 1, Vs({ N(line_599) })), LIGHT_452, (tru(full_596) ? LIGHT_452 : DARK_451) }));
if (!tru(full_596)) { return UNDEF; }
(void)js_mcall(g_592, W[255], M_save, 0, nullptr);
(void)js_mcall(g_592, W[324], M_translate, 2, Vs({ N(x_600), N(y_601) }));
(void)js_mcall(g_592, W[325], M_rotate, 1, Vs({ a_593 }));
(void)js_mcall(g_592, W[326], M_scale, 2, Vs({ N(((float)(side_597) * num(U_595))), U_595 }));
set(g_592, W[261], DARK_451, &C[392]);
set(g_592, W[259], val(0.1f), &C[393]);
set(g_592, W[258], S(W[256]), &C[394]);
{ V l_710 = get(PT_454, W[202], &C[395]); if (l_710.t != T_OBJ || l_710.o->kind != K_ARR) js_bad("for of"); else for (int i_711 = 0; i_711 < l_710.o->n; i_711++) { V t_712 = l_710.o->v[i_711]; V p_604 = idx(t_712, 0); (void)p_604; V q_605 = idx(t_712, 1); (void)q_605; { (void)js_mcall(g_592, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_592, W[253], M_moveTo, 2, Vs({ idx(p_604, 0), idx(p_604, 1) }));
(void)js_mcall(g_592, W[268], M_lineTo, 2, Vs({ idx(q_605, 0), idx(q_605, 1) }));
(void)js_mcall(g_592, W[263], M_stroke, 0, nullptr); } } }
(void)js_mcall(g_592, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_592, W[253], M_moveTo, 2, Vs({ N((-0.29f)), N(0.06f) }));
(void)js_mcall(g_592, W[268], M_lineTo, 2, Vs({ N((-0.155f)), N(0.19f) }));
(void)js_mcall(g_592, W[263], M_stroke, 0, nullptr);
(void)js_mcall(g_592, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* hands, clock-faces.js:66 */
static V b98(V *E, V g_606, V s_607) {
V T_608 = js_call(E[0].o->v[0], 0, nullptr); (void)T_608;
V quiet_609 = js_mcall(E[1], W[331], M_none, 0, nullptr); (void)quiet_609;
V glide_610 = js_mcall(E[1], W[332], M_none, 0, nullptr); (void)glide_610;
if (((num(quiet_609) > (float)(1)))) { (void)b88(g_606, quiet_609, glide_610, num(s_607), N((float)((tru(E[2].o->v[0]) ? 74 : 12)))); }
{ int i_611 = 0; (void)i_611; for (; ((i_611 < 12)); i_611++) { (void)({ auto a_713 = g_606; auto a_714 = N(b77(N((((float)(i_611) * TAU_455) / (float)(12))), 174.5f)); auto a_715 = N(b78(N((((float)(i_611) * TAU_455) / (float)(12))), 174.5f)); auto a_716 = N((tru((i_611 % 3)) ? 2.6f : (tru(quiet_609) ? ((eq(quiet_609, N((float)(2)))) ? 2.9f : (float)(4)) : (float)(5)))); auto a_717 = ((tru((i_611 % 3)) || tru(quiet_609)) ? HALF_453 : LIGHT_452); b82(a_713, a_714, a_715, a_716, a_717); }); } }
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[333], M_none, 5, Vs({ g_606, N((float)(0)), N((float)(5)), N(0.44f), js_objlit(KT[56], Vs({ N(b77(get(T_608, W[334], &C[396]), 0.8f)), N(b78(get(T_608, W[334], &C[397]), 0.8f)), N(0.8f), N(0.9f) }), 4) })); } else { (void)b82(g_606, N((float)(0)), N((float)(0)), N((float)(7)), LIGHT_452); }
(void)js_call(E[3].o->v[0], 5, Vs({ g_606, get(T_608, W[334], &C[398]), N((float)(165)), N(23.5f), B(false) }));
(void)js_call(E[3].o->v[0], 5, Vs({ g_606, get(T_608, W[335], &C[399]), N((float)(125)), N(29.5f), B(true) }));
if ((eq(quiet_609, N((float)(1))))) { (void)b88(g_606, quiet_609, glide_610, num(s_607), N((float)(0))); }
return UNDEF;
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bars, clock-faces.js:72 */
static V b99(V *E, V g_612, V s_613) {
V T_614 = js_call(E[0].o->v[0], 0, nullptr); (void)T_614;
{ int i_615 = 0; (void)i_615; for (; ((i_615 < 60)); i_615++) { if (tru((i_615 % 5))) { (void)({ auto a_718 = g_612; auto a_719 = N(b77(N((((float)(i_615) * TAU_455) / (float)(60))), (float)(171))); auto a_720 = N(b78(N((((float)(i_615) * TAU_455) / (float)(60))), (float)(171))); auto a_721 = N(1.4f); auto a_722 = HALF_453; b82(a_718, a_719, a_720, a_721, a_722); }); } else { if (tru((i_615 % 15))) { (void)b83(g_612, N((((float)(i_615) * TAU_455) / (float)(60))), N((float)(147)), N((float)(160)), N((float)(6)), LIGHT_452); } else { (void)({ auto a_724 = g_612; auto a_725 = ({ auto t_723 = ((float)(i_615) / (float)(5)); tru(t_723) ? t_723 : (float)(12); }); auto a_726 = B(false); auto a_727 = b77(N((((float)(i_615) * TAU_455) / (float)(60))), (float)(149)); auto a_728 = N(b78(N((((float)(i_615) * TAU_455) / (float)(60))), (float)(149))); auto a_729 = (float)(27); auto a_730 = N(5.4f); auto a_731 = N((float)(5)); auto a_732 = LIGHT_452; b81(a_724, a_725, a_726, a_727, a_728, a_729, a_730, a_731, a_732); }); } } } }
(void)({ auto a_733 = g_612; auto a_734 = js_mcall(E[1], W[331], M_none, 0, nullptr); auto a_735 = js_mcall(E[1], W[332], M_none, 0, nullptr); auto a_736 = num(s_613); auto a_737 = N((float)(43)); b88(a_733, a_734, a_735, a_736, a_737); });
(void)b83(g_612, get(T_614, W[334], &C[400]), N((float)(43)), N((float)(121)), N((float)(17)), DARK_451);
(void)b83(g_612, get(T_614, W[334], &C[401]), N((float)(43)), N((float)(121)), N((float)(9)), LIGHT_452);
(void)b83(g_612, get(T_614, W[335], &C[402]), N((float)(43)), N((float)(82)), N((float)(27)), DARK_451);
(void)b83(g_612, get(T_614, W[335], &C[403]), N((float)(43)), N((float)(82)), N((float)(19)), LIGHT_452);
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[286], M_none, 5, Vs({ g_612, N((float)(40)), N((float)(15)), N(b77(get(T_614, W[334], &C[404]), (float)(1))), N(b78(get(T_614, W[334], &C[405]), (float)(1))) })); } else { (void)b82(g_612, N((float)(0)), N((float)(0)), N((float)(9)), LIGHT_452); }
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:78 */
static V b101(V *E) {
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(72)), N((float)(3)), LIGHT_452);
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(138)), N((float)(3)), LIGHT_452);
return UNDEF;
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101(E)); }
/* rolling, clock-faces.js:77 */
static V b100(V *E, V g_616, V s_617) {
V T_618 = js_call(E[0].o->v[0], 0, nullptr); (void)T_618;
(void)b85(g_616, 0.2f, js_fn(w101, Vs({ g_616 }), 1));
{ int i_623 = 0; (void)i_623; for (; ((i_623 < 12)); i_623++) { (void)({ auto a_738 = g_616; auto a_739 = N(b77(N((((float)(i_623) * TAU_455) / (float)(12))), (float)(138))); auto a_740 = N(b78(N((((float)(i_623) * TAU_455) / (float)(12))), (float)(138))); auto a_741 = N((tru((i_623 % 3)) ? (float)(3) : 5.5f)); auto a_742 = HALF_453; b82(a_738, a_739, a_740, a_741, a_742); }); } }
(void)({ auto a_743 = g_616; auto a_744 = js_mcall(E[1], W[331], M_none, 0, nullptr); auto a_745 = js_mcall(E[1], W[332], M_none, 0, nullptr); auto a_746 = num(s_617); auto a_747 = N((float)(43)); b88(a_743, a_744, a_745, a_746, a_747); });
float X_619 = b77(get(T_618, W[335], &C[406]), (float)(72)); (void)X_619;
float Y_620 = b78(get(T_618, W[335], &C[407]), (float)(72)); (void)Y_620;
float x_621 = b77(get(T_618, W[334], &C[408]), (float)(138)); (void)x_621;
float y_622 = b78(get(T_618, W[334], &C[409]), (float)(138)); (void)y_622;
(void)b82(g_616, N(X_619), N(Y_620), N((float)(40)), DARK_451);
(void)b82(g_616, N(X_619), N(Y_620), N((float)(36)), LIGHT_452);
(void)b81(g_616, num(js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] }))), B(false), X_619, N(Y_620), (float)(34), N((float)(7)), N((float)(8)), DARK_451);
(void)b82(g_616, N(x_621), N(y_622), N((float)(34)), DARK_451);
(void)b84(g_616, N(x_621), N(y_622), N(28.3f), N(3.5f), LIGHT_452);
(void)b81(g_616, num(E[4].o->v[0]), B(true), x_621, N(y_622), (float)(25), N((float)(5)), N((float)(6)), LIGHT_452);
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[286], M_none, 5, Vs({ g_616, N((float)(32)), N(11.5f), N(b77(get(T_618, W[334], &C[410]), (float)(1))), N(b78(get(T_618, W[334], &C[411]), (float)(1))) })); }
return UNDEF;
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:85 */
static V b103(V *E, V v_630, V i_631) {
if ((tru(E[0]) && !tru(i_631))) { return UNDEF; }
(void)b79(E[1], ((tru(E[2])) ? idx(E[3].o->v[0], i_631) : v_630), N((float)(((tru(E[0]) && (eq(i_631, N((float)(1))))) ? 0 : (tru(fmodf(num(i_631), (float)(2))) ? 46 : (-46))))), N((float)((((num(i_631) < (float)(2))) ? (-90) : 90))), (float)(88), (float)((((num(i_631) < (float)(2))) ? 19 : 10)), LIGHT_452, N((float)(0)), N(((eq(idx(E[3].o->v[0], i_631), v_630)) ? (float)(1) : num(E[4]))), B(false));
return UNDEF;
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, clock-faces.js:83 */
static V b102(V *E, V g_624, V s_625) {
V now_626 = js_call(E[0].o->v[0], 0, nullptr); (void)now_626;
bool half_627 = (num(E[1].o->v[0]) < 0.5f); (void)half_627;
(void)({ auto a_748 = g_624; auto a_749 = js_mcall(E[2], W[331], M_none, 0, nullptr); auto a_750 = js_mcall(E[2], W[332], M_none, 0, nullptr); auto a_751 = num(s_625); auto a_752 = N((float)(148)); b88(a_748, a_749, a_750, a_751, a_752); });
float wide_628 = (((num(E[1].o->v[0]) < (float)(1))) ? fabsf(cosf((b76(E[1].o->v[0]) * 3.14159265f))) : (float)(1)); (void)wide_628;
V one_629 = ({ auto t_753 = ({ auto t_754 = get(E[2], W[191], &C[412]); tru(t_754) ? B(eq(idx(now_626, 0), N((float)(0)))) : t_754; }); tru(t_753) ? B((!(half_627) || (eq(idx(E[3].o->v[0], 0), N((float)(0)))))) : t_753; }); (void)one_629;
(void)js_mcall(now_626, W[251], M_forEach, 1, Vs({ js_fn(w103, Vs({ one_629, g_624, val(half_627), O(E[3].o), val(wide_628) }), 5) }));
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[286], M_none, 5, Vs({ g_624, N((float)(40)), N(23.5f), N(0.3f), N((-0.2f)) })); } else { (void)b82(g_624, N((float)((-16))), N((float)(0)), N((float)(8)), LIGHT_452);
(void)b82(g_624, N((float)(16)), N((float)(0)), N((float)(8)), LIGHT_452); }
return UNDEF;
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* column, clock-faces.js:88 */
static V b104(V *E, float i_632, V target_633) {
V t_755 = E[0].o->v[0]; V T_634 = get(t_755, W[336], &C[413]); (void)T_634; V fly_635 = get(t_755, W[337], &C[414]); (void)fly_635;
V q_636 = idx(E[1].o->v[0], i_632); (void)q_636;
V n_637 = val(floorf(((num(E[2].o->v[0]) / num(T_634)) - num(idx(get(E[0].o->v[0], W[103], &C[415]), i_632))))); (void)n_637;
float u_638 = (((num(E[2].o->v[0]) / num(T_634)) - num(idx(get(E[0].o->v[0], W[103], &C[416]), i_632))) - num(n_637)); (void)u_638;
V y_639 = idx(get(E[0].o->v[0], W[338], &C[417]), i_632); (void)y_639;
float r_640 = (float)(0); (void)r_640;
float sx_641 = (float)(1); (void)sx_641;
if (((eq(n_637, js_add(E[3].o->v[0], (float)(1)))) && (((u_638 + (float)(1)) < num(js_add((float)(1), fly_635)))))) { n_637 = E[3].o->v[0];
u_638 += (float)(1); }
bool up_642 = eq(n_637, E[3].o->v[0]); (void)up_642;
float k_643 = (u_638 / num(((up_642) ? js_add((float)(1), fly_635) : fly_635))); (void)k_643;
bool air_644 = (((k_643 < (float)(1))) && ((num(n_637) >= (float)(0)))); (void)air_644;
if (((num(n_637) > num(get(q_636, W[339], &C[418]))))) { set(q_636, W[339], n_637, &C[419]);
set(q_636, W[341], get(q_636, W[340], &C[420]), &C[421]);
if (!((num(n_637) < num(E[3].o->v[0])))) { set(q_636, W[340], target_633, &C[422]); } }
V v_645 = get(q_636, W[340], &C[423]); (void)v_645;
if ((air_644)) { float p_646 = ((up_642) ? (((k_643 < 0.21f)) ? (k_643 / 0.42f) : (((k_643 > 0.79f)) ? (0.5f + ((k_643 - 0.79f) / 0.42f)) : 0.5f)) : k_643); (void)p_646;
float over_647 = ((up_642) ? b74(N(((((num(E[2].o->v[0]) / num(T_634)) - num(E[3].o->v[0])) - 1.12f) / 0.24f))) : b74(N(((k_643 - 0.36f) / 0.28f)))); (void)over_647;
y_639 = val((num(y_639) - (((num(get(E[0].o->v[0], W[212], &C[424])) * (float)(4)) * p_646) * ((float)(1) - p_646))));
r_640 = ((((float)((tru(fmodf(i_632, (float)(2))) ? 1 : (-1))) * 0.16f) * sinf((k_643 * TAU_455))) * ((up_642) ? 0.5f : (float)(1)));
if (((up_642) && ((p_646 == 0.5f)))) { y_639 = js_add(y_639, ((float)(3) * sinf(((num(E[2].o->v[0]) * (float)(9)) + i_632)))); }
if ((!eq(get(q_636, W[340], &C[425]), get(q_636, W[341], &C[426])))) { sx_641 = fabsf(cosf((over_647 * 3.14159265f)));
if (((over_647 < 0.5f))) { v_645 = get(q_636, W[341], &C[427]); } } } else { if (((num(n_637) >= (float)(0)))) { y_639 = js_add(y_639, ((float)(9) * sinf(((3.14159265f * (u_638 - num(fly_635))) / ((float)(1) - num(fly_635)))))); } }
return js_objlit(KT[57], Vs({ idx(get(E[0].o->v[0], W[342], &C[428]), i_632), y_639, N(r_640), N(sx_641), v_645, B(air_644), N(((air_644) ? ((float)(1) - (fabsf((num(y_639) - (num(idx(get(E[0].o->v[0], W[338], &C[429]), i_632)) - num(get(E[0].o->v[0], W[212], &C[430]))))) / num(get(E[0].o->v[0], W[212], &C[431])))) : (float)(0))) }), 7);
return UNDEF;
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:98 */
static V b106(V *E, V v_661, V i_662) {
return js_call(E[0].o->v[0], 2, Vs({ i_662, v_661 }));
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* Y, clock-faces.js:100 */
static V b108(V *E, V i_675) {
return (tru(get(idx(E[0], i_675), W[344], &C[438])) ? idx(get(E[1].o->v[0], W[338], &C[439]), i_675) : get(idx(E[0], i_675), W[92], &C[440]));
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108(E, (n > 0 ? A[0] : UNDEF))); }
/* way, clock-faces.js:100 */
static V b109(V *E, V i_676, V j_677, V k_678) {
return js_arr(Vs({ N(b75(num(get(idx(E[0], i_676), W[216], &C[441])), num(get(idx(E[0], j_677), W[216], &C[442])), b76(k_678))), N((({ auto a_769 = num(js_call(E[1], 1, Vs({ i_676 }))); auto a_770 = num(js_call(E[1], 1, Vs({ j_677 }))); auto a_771 = b76(k_678); b75(a_769, a_770, a_771); }) + ((float)(10) * sinf((3.14159265f * num(k_678)))))) }), 2);
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, clock-faces.js:99 */
static V b107(V *E, V e_665) {
int a_666 = (((num(e_665) < (float)(0))) ? 0 : 3); (void)a_666;
int b_667 = (((num(e_665) < (float)(0))) ? 1 : 2); (void)b_667;
float n_668 = floorf(((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[103], &C[436]), a_666)))); (void)n_668;
float u_669 = (((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[103], &C[437]), a_666))) - n_668); (void)u_669;
V Y_670 = js_fn(w108, Vs({ E[3], O(E[2].o) }), 2); (void)Y_670;
V way_671 = js_fn(w109, Vs({ E[3], Y_670 }), 2); (void)way_671;
V p_672 = (((u_669 < (0.5f - num(E[4])))) ? js_call(way_671, 3, Vs({ N((float)(a_666)), N((float)(b_667)), N((u_669 / (0.5f - num(E[4])))) })) : (((u_669 < 0.5f)) ? js_arr(Vs({ get(idx(E[3], b_667), W[216], &C[443]), js_call(Y_670, 1, Vs({ N((float)(b_667)) })) }), 2) : (((u_669 < num(E[5]))) ? js_call(way_671, 3, Vs({ N((float)(b_667)), N((float)(a_666)), N(((u_669 - 0.5f) / (num(E[5]) - 0.5f))) })) : js_arr(Vs({ get(idx(E[3], a_666), W[216], &C[444]), js_call(Y_670, 1, Vs({ N((float)(a_666)) })) }), 2)))); (void)p_672;
float free_673 = ((num(E[0].o->v[0]) / num(E[1])) - num(js_add(js_add(E[6].o->v[0], idx(get(E[2].o->v[0], W[103], &C[445]), a_666)), 0.5f))); (void)free_673;
float k_674 = (((num(E[6].o->v[0]) >= (float)(0))) ? b76(N(mn(b74(N((free_673 / 0.22f))), b74(N(((num(js_add(E[5], 0.5f)) - free_673) / 0.2f)))))) : (float)(0)); (void)k_674;
if (((num(e_665) < (float)(0)))) { bset(E[7].o, val(k_674)); }
return js_objlit(KT[58], Vs({ N(b75(num(idx(p_672, 0)), (num(e_665) * (float)(132)), k_674)), N(b75(num(js_add(idx(p_672, 1), (float)(51))), (float)(62), k_674)), N(((k_674 * num(e_665)) * (0.3f + (0.16f * sinf((num(E[0].o->v[0]) * (float)(14))))))), e_665, N((float)(27)), N((float)(0)), N((float)(0)) }), 7);
return UNDEF;
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107(E, (n > 0 ? A[0] : UNDEF))); }
/* juggles, clock-faces.js:97 */
static V b105(V *E, V g_648, V s_649) {
V t_758 = E[0].o->v[0]; V T_650 = get(t_758, W[336], &C[432]); (void)T_650; V fly_651 = get(t_758, W[337], &C[433]); (void)fly_651;
V now_652 = js_call(E[1].o->v[0], 0, nullptr); (void)now_652;
V D_653 = js_mcall(now_652, W[293], M_map, 1, Vs({ js_fn(w106, Vs({ O(E[2].o) }), 1) })); (void)D_653;
float hold_654 = ((float)(1) - num(fly_651)); (void)hold_654;
(void)({ auto a_761 = g_648; auto a_762 = js_mcall(E[3], W[331], M_none, 0, nullptr); auto a_763 = js_mcall(E[3], W[332], M_none, 0, nullptr); auto a_764 = num(s_649); auto a_765 = N((float)(148)); b88(a_761, a_762, a_763, a_764, a_765); });
float lx_655 = (float)(0); (void)lx_655;
float ly_656 = (float)(0); (void)ly_656;
float sum_657 = (float)(0); (void)sum_657;
Obj *wide_658 = box(val(0));
{ V l_766 = D_653; if (l_766.t != T_OBJ || l_766.o->kind != K_ARR) js_bad("for of"); else for (int i_767 = 0; i_767 < l_766.o->n; i_767++) { V d_663 = l_766.o->v[i_767]; (void)d_663; { float w_664 = powr(mx(0.05f, num(get(d_663, W[311], &C[434]))), (float)(3)); (void)w_664;
lx_655 += (num(get(d_663, W[216], &C[435])) * w_664);
ly_656 += w_664;
sum_657 += w_664; } } }
V H_659 = js_mcall(js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w107, Vs({ O(E[4].o), T_650, O(E[0].o), D_653, val(hold_654), fly_651, O(E[5].o), O(wide_658) }), 8) })); (void)H_659;
float tap_660 = fmodf(((num(E[4].o->v[0]) / num(T_650)) * (float)(4)), (float)(1)); (void)tap_660;
(void)js_mcall(E[6].o->v[0], W[333], M_none, 5, Vs({ g_648, N((float)(0)), N((float)(92)), N(0.47f), js_objlit(KT[59], Vs({ N((mx((float)((-1)), mn((float)(1), ((lx_655 / sum_657) / (float)(85)))) * 0.75f)), N(((-0.85f) + (0.1f * num(wide_658->v[0])))), N(((0.045f * sinf((((num(E[4].o->v[0]) / num(T_650)) * TAU_455) * (float)(2)))) * ((float)(1) - num(wide_658->v[0])))), N((((float)(5) * expf(((-tap_660) * (float)(5)))) * ((float)(1) - num(wide_658->v[0])))), N(b75(0.35f, 0.95f, num(wide_658->v[0]))), N(b75(0.35f, 0.95f, num(wide_658->v[0]))), N(b75(0.85f, 0.75f, num(wide_658->v[0]))), N(b75(0.75f, 0.6f, num(wide_658->v[0]))), N((0.5f * num(wide_658->v[0]))) }), 9) }));
{ int i_679 = 0; (void)i_679; for (; ((i_679 < 2)); i_679++) { (void)b82(g_648, N((float)(0)), N(((float)(((-92) + (i_679 * 30))) - ((float)(5) * fabsf(sinf((((num(E[4].o->v[0]) / num(T_650)) + ((float)(i_679) * 0.25f)) * TAU_455)))))), N(6.5f), LIGHT_452); } }
{ V l_772 = H_659; if (l_772.t != T_OBJ || l_772.o->kind != K_ARR) js_bad("for of"); else for (int i_773 = 0; i_773 < l_772.o->n; i_773++) { V q_680 = l_772.o->v[i_773]; (void)q_680; { (void)js_call(E[7].o->v[0], 4, Vs({ g_648, q_680, LIGHT_452, DARK_451 })); } } }
{ V l_775 = D_653; if (l_775.t != T_OBJ || l_775.o->kind != K_ARR) js_bad("for of"); else for (int i_776 = 0; i_776 < l_775.o->n; i_776++) { V d_681 = l_775.o->v[i_776]; (void)d_681; { (void)b79(g_648, get(d_681, W[340], &C[446]), get(d_681, W[216], &C[447]), get(d_681, W[92], &C[448]), (float)(66), (float)(13), LIGHT_452, get(d_681, W[105], &C[449]), get(d_681, W[343], &C[450]), B(true)); } } }
return UNDEF;
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hand, clock-faces.js:56 */
static V b91(V g_584, V H_585, V ink_586, V back_587) {
return js_mcall(get(js_global("window"), W[323], &C[452]), W[299], M_none, 4, Vs({ g_584, H_585, ink_586, back_587 }));
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* shown, clock-faces.js:57 */
static float b92(V *E, float q_588) {
return (tru(get(E[0], W[191], &C[453])) ? ({ auto t_780 = fmodf(q_588, (float)(12)); tru(t_780) ? t_780 : (float)(12); }) : q_588);
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92(E, (n > 0 ? num(A[0]) : NAN))); }
/* four, clock-faces.js:57 */
static V b93(V *E) {
V H_589 = js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })); (void)H_589;
return js_arr(Vs({ N(floorf((num(H_589) / (float)(10)))), N(fmodf(num(H_589), (float)(10))), N(floorf((num(E[2].o->v[0]) / (float)(10)))), N(fmodf(num(E[2].o->v[0]), (float)(10))) }), 4);
return UNDEF;
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93(E)); }
/* a function, clock-faces.js:57 */
static V b94(V v_590) {
return js_objlit(KT[61], Vs({ N((float)((-1))), v_590, v_590 }), 3);
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94((n > 0 ? A[0] : UNDEF))); }
/* dial, clock-faces.js:58 */
static V b95(V *E) {
float M_591 = ((num(E[0].o->v[0]) - (float)(1)) + b76(E[1].o->v[0])); (void)M_591;
return js_objlit(KT[62], Vs({ N(((M_591 / (float)(60)) * TAU_455)), N((((fmodf(num(E[2].o->v[0]), (float)(12)) + (M_591 / (float)(60))) / (float)(12)) * TAU_455)) }), 2);
return UNDEF;
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95(E)); }
/* a function, clock-faces.js:108 */
static V b110(V *E, V dt_682) {
bset(E[0].o, js_add(E[0].o->v[0], dt_682));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_682) * (float)(2)))))));
V s_683 = js_mcall(E[2], W[349], M_none, 0, nullptr); (void)s_683;
if ((!eq(s_683, E[3].o->v[0]))) { bset(E[3].o, s_683);
bset(E[4].o, val(0)); } else { bset(E[4].o, val(mn(0.999f, num(js_add(E[4].o->v[0], dt_682))))); }
V H_684 = js_mcall(E[2], W[347], M_none, 0, nullptr); (void)H_684;
V M_685 = js_mcall(E[2], W[348], M_none, 0, nullptr); (void)M_685;
if (((!eq(H_684, E[5].o->v[0])) || (!eq(M_685, E[6].o->v[0])))) { bset(E[7].o, js_call(E[8].o->v[0], 0, nullptr));
bset(E[5].o, H_684);
bset(E[6].o, M_685);
bset(E[1].o, val(0));
if ((!tru(M_685) && (eq(get(E[2], W[242], &C[454]), N((float)(4)))))) { bset(E[9].o, val((floorf((num(E[0].o->v[0]) / num(get(E[10].o->v[0], W[336], &C[455])))) + (float)(1)))); } }
return UNDEF;
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:112 */
static V b111(V *E, V g_686) {
V s_687 = js_add(E[0].o->v[0], E[1].o->v[0]); (void)s_687;
V f_688 = get(E[2], W[242], &C[456]); (void)f_688;
if ((eq(f_688, N((float)(0))))) { (void)js_call(E[3].o->v[0], 2, Vs({ g_686, s_687 })); } else { if ((eq(f_688, N((float)(1))))) { (void)js_call(E[4].o->v[0], 2, Vs({ g_686, s_687 })); } else { if ((eq(f_688, N((float)(2))))) { (void)js_call(E[5].o->v[0], 2, Vs({ g_686, s_687 })); } else { if (((eq(f_688, N((float)(3)))) || !tru(E[6].o->v[0]))) { (void)js_call(E[7].o->v[0], 2, Vs({ g_686, s_687 })); } else { (void)js_call(E[8].o->v[0], 2, Vs({ g_686, s_687 })); } } } }
return UNDEF;
}
static V w111(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b111(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:55 */
static V b90(V opt_561) {
Obj *who_562 = box(UNDEF); Obj *hand_563 = box(UNDEF); Obj *h_564 = box(UNDEF); Obj *m_565 = box(UNDEF); Obj *turn_568 = box(UNDEF); Obj *old_569 = box(UNDEF); Obj *t_570 = box(UNDEF); Obj *hour_571 = box(UNDEF); Obj *J_572 = box(UNDEF); Obj *shown_573 = box(UNDEF); Obj *four_574 = box(UNDEF); Obj *col_575 = box(UNDEF); Obj *dial_576 = box(UNDEF); Obj *arm_577 = box(UNDEF); Obj *hands_578 = box(UNDEF); Obj *bars_579 = box(UNDEF); Obj *rolling_580 = box(UNDEF); Obj *big_581 = box(UNDEF); Obj *column_582 = box(UNDEF); Obj *juggles_583 = box(UNDEF); bset(arm_577, js_fn(w96, Vs({ O(hand_563) }), 1)); bset(hands_578, js_fn(w98, Vs({ O(dial_576), opt_561, O(who_562), O(arm_577) }), 4)); bset(bars_579, js_fn(w99, Vs({ O(dial_576), opt_561, O(who_562) }), 3)); bset(rolling_580, js_fn(w100, Vs({ O(dial_576), opt_561, O(shown_573), O(h_564), O(m_565), O(who_562) }), 6)); bset(big_581, js_fn(w102, Vs({ O(four_574), O(turn_568), opt_561, O(old_569), O(who_562) }), 5)); bset(column_582, js_fn(w104, Vs({ O(J_572), O(col_575), O(t_570), O(hour_571) }), 4)); bset(juggles_583, js_fn(w105, Vs({ O(J_572), O(four_574), O(column_582), opt_561, O(t_570), O(hour_571), O(who_562), O(hand_563) }), 8)); V t_778 = opt_561; bset(who_562, get(t_778, W[42], &C[451]));
bset(hand_563, js_fn(w91, nullptr, 0));
bset(h_564, js_mcall(opt_561, W[347], M_none, 0, nullptr));
bset(m_565, js_mcall(opt_561, W[348], M_none, 0, nullptr));
Obj *whole_566 = box(js_mcall(opt_561, W[349], M_none, 0, nullptr));
Obj *frac_567 = box(val(0));
bset(turn_568, val(1));
bset(old_569, js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 4));
bset(t_570, val(0));
bset(hour_571, val((-9)));
bset(J_572, js_objlit(KT[60], Vs({ N(1.25f), N(0.74f), js_arr(Vs({ N((float)((-113))), N((float)((-41))), N((float)(41)), N((float)(113)) }), 4), js_arr(Vs({ N((float)(0)), N((float)((-45))), N((float)((-45))), N((float)(0)) }), 4), N((float)(74)), js_arr(Vs({ N((float)(0)), N(0.5f), N(0.75f), N(0.25f) }), 4) }), 6));
bset(shown_573, js_fn(w92, Vs({ opt_561 }), 1));
bset(four_574, js_fn(w93, Vs({ O(shown_573), O(h_564), O(m_565) }), 3));
bset(col_575, js_mcall(js_call(four_574->v[0], 0, nullptr), W[293], M_map, 1, Vs({ js_fn(w94, nullptr, 0) })));
bset(dial_576, js_fn(w95, Vs({ O(m_565), O(turn_568), O(h_564) }), 3));







return js_objlit(KT[63], Vs({ js_fn(w110, Vs({ O(t_570), O(turn_568), opt_561, O(whole_566), O(frac_567), O(h_564), O(m_565), O(old_569), O(four_574), O(hour_571), O(J_572) }), 11), js_fn(w111, Vs({ O(whole_566), O(frac_567), opt_561, O(hands_578), O(bars_579), O(rolling_580), O(who_562), O(big_581), O(juggles_583) }), 9) }), 2);
return UNDEF;
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part53(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(4)), N((float)(16)) }), 2), js_arr(Vs({ N((float)(9)), N((float)(5)), N((float)(18)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(38)), N((float)(45)), N((float)(47)), N((float)(26)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(47)), N((float)(59)), N((float)(57)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(89)), N((float)(46)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(81)) }), 6) }), 7); }
static __attribute__((noinline)) V part54(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(54)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(11)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(7)), N((float)(45)) }), 2), js_arr(Vs({ N((float)(14)), N((float)(38)), N((float)(22)), N((float)(35)), N((float)(31)), N((float)(35)) }), 6), js_arr(Vs({ N((float)(48)), N((float)(35)), N((float)(60)), N((float)(48)), N((float)(60)), N((float)(67)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(87)), N((float)(47)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(82)) }), 6) }), 7); }
static __attribute__((noinline)) V part55(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(46)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(17)), N((float)(1)), N((float)(41)), N((float)(1)), N((float)(68)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(87)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(87)), N((float)(59)), N((float)(69)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(51)), N((float)(47)), N((float)(39)), N((float)(31)), N((float)(39)) }), 6), js_arr(Vs({ N((float)(18)), N((float)(39)), N((float)(6)), N((float)(47)), N((float)(2)), N((float)(61)) }), 6) }), 6); }
static __attribute__((noinline)) V part56(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(47)) }), 2), js_arr(Vs({ N((float)(15)), N((float)(47)), N((float)(5)), N((float)(37)), N((float)(5)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(5)), N((float)(10)), N((float)(15)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(37)), N((float)(45)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(47)), N((float)(1)), N((float)(57)), N((float)(1)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(89)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(89)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(57)), N((float)(47)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(nullptr, 0) }), 10); }
static __attribute__((noinline)) V part57(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(14)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(38)), N((float)(83)), N((float)(59)), N((float)(59)), N((float)(59)), N((float)(32)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(13)), N((float)(47)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(0)), N((float)(1)), N((float)(13)), N((float)(1)), N((float)(31)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(49)), N((float)(13)), N((float)(61)), N((float)(29)), N((float)(61)) }), 6), js_arr(Vs({ N((float)(42)), N((float)(61)), N((float)(54)), N((float)(53)), N((float)(58)), N((float)(39)) }), 6) }), 6); }
static __attribute__((noinline)) V part58(void) { return js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(52)), N((float)(0)), N((float)(60)), N((float)(22)), N((float)(60)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(78)), N((float)(52)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(8)), N((float)(100)), N((float)(0)), N((float)(78)), N((float)(0)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(0)), N((float)(22)), N((float)(8)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(nullptr, 0) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(13)), N((float)(19)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(100)) }), 2) }), 3), js_arr(Vs({ js_arr(Vs({ N((float)(3)), N((float)(26)) }), 2), js_arr(Vs({ N((float)(5)), N((float)(9)), N((float)(16)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(46)), N((float)(0)), N((float)(57)), N((float)(11)), N((float)(57)), N((float)(27)) }), 6), js_arr(Vs({ N((float)(57)), N((float)(41)), N((float)(48)), N((float)(52)), N((float)(34)), N((float)(66)) }), 6), js_arr(Vs({ N((float)(2)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(60)), N((float)(100)) }), 2) }), 6), part53(), js_arr(Vs({ js_arr(Vs({ N((float)(44)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(44)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(70)) }), 2), js_arr(Vs({ N((float)(62)), N((float)(70)) }), 2) }), 4), part54(), part55(), js_arr(Vs({ js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(59)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(100)) }), 2) }), 3), part56(), part57() }), 10); }
/* the script clock-faces.js */
static void s112(void) {
digit_462 = js_fn(w79, nullptr, 0); number_463 = js_fn(w81, nullptr, 0); seconds_471 = js_fn(w88, nullptr, 0); 
DARK_451 = S(W[327]);
LIGHT_452 = S(W[328]);
HALF_453 = S(W[329]);
PT_454 = get(get(js_global("window"), W[248], &C[379]), W[245], &C[380]);
TAU_455 = ((float)(2) * 3.14159265f);
cl_456 = js_fn(w74, nullptr, 0);
mix_457 = js_fn(w75, nullptr, 0);
ease_458 = js_fn(w76, nullptr, 0);
px_459 = js_fn(w77, nullptr, 0);
py_460 = js_fn(w78, nullptr, 0);
DIGITS_461 = part58();
set(js_global("window"), W[330], DIGITS_461, &C[381]);


disc_464 = js_fn(w82, nullptr, 0);
bar_465 = js_fn(w83, nullptr, 0);
ring_466 = js_fn(w84, nullptr, 0);
part_467 = js_fn(w85, nullptr, 0);
set(js_global("window"), W[269], js_fn(w86, nullptr, 0), &C[391]);
EDGE_468 = 172.5f;
BALL_469 = 5.5f;
ball_470 = js_fn(w87, nullptr, 0);

set(js_global("window"), W[351], js_fn(w90, nullptr, 0), &C[457]);

}
/* copy, avatar-parts.js:52 */
static V b126(V a_823) {
return js_copy(a_823);
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:42 */
static bool b116(V *E, V p_809) {
return (eq(get(p_809, W[356], &C[462]), E[0]));
}
static V w116(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b116(E, (n > 0 ? A[0] : UNDEF))); }
/* part, avatar-parts.js:42 */
static V b115(V id_808) {
return js_mcall(PARTS_786, W[355], M_find, 1, Vs({ js_fn(w116, Vs({ id_808 }), 1) }));
}
static V w115(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b115((n > 0 ? A[0] : UNDEF))); }
/* of, avatar-parts.js:42 */
static V b117(V id_810, V name_811) {
return js_mcall(get(b115(id_810), W[357], &C[463]), W[358], M_indexOf, 1, Vs({ name_811 }));
}
static V w117(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b117((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:43 */
static bool b119(V a_813) {
return (((!eq(a_813, STYLE_783)) && (!eq(a_813, COLOR_784))) && (!eq(a_813, TRIM_785)));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119((n > 0 ? A[0] : UNDEF))); }
/* sliders, avatar-parts.js:43 */
static V b118(V p_812) {
return js_mcall(get(p_812, W[49], &C[466]), W[297], M_filter, 1, Vs({ js_fn(w119, nullptr, 0) }));
}
static V w118(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b118((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:46 */
static V b123(V a_822) {
return js_arr(Vs({ a_822, N(0.5f) }), 2);
}
static V w123(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b123((n > 0 ? A[0] : UNDEF))); }
/* set, avatar-parts.js:46 */
static V b122(V id_818, V style_819, V c_820, V more_821) {
return ({ V t_887 = js_objlit(nullptr, nullptr, 0); js_put(t_887, W[352], N(mx((float)(0), num(b117(id_818, style_819))))); js_assign(t_887, (tru(get(b115(id_818), W[359], &C[464])) ? js_objlit(KT[64], Vs({ N(mx((float)(0), num(c_820))) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_887, (tru(js_mcall(get(b115(id_818), W[49], &C[465]), W[292], M_includes, 1, Vs({ TRIM_785 }))) ? js_objlit(KT[65], Vs({ N((float)(0)) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_887, js_fromEntries(js_mcall(b118(b115(id_818)), W[293], M_map, 1, Vs({ js_fn(w123, nullptr, 0) })))); js_assign(t_887, more_821); t_887; });
}
static V w122(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b122((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* col, avatar-parts.js:46 */
static V b121(V pal_816, V hex_817) {
return js_mcall(idx(COLORS_781, pal_816), W[358], M_indexOf, 1, Vs({ hex_817 }));
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* MAN, avatar-parts.js:47 */
static V b124() {
return js_objlit(KT[66], Vs({ b122(S(W[354]), S(W[360]), N((float)(2)), UNDEF), b122(S(W[242]), S(W[361]), UNDEF, UNDEF), b122(S(W[172]), S(W[362]), N((float)(0)), UNDEF), b122(S(W[271]), S(W[363]), N((float)(0)), UNDEF), b122(S(W[364]), S(W[365]), N((float)(0)), UNDEF), b122(S(W[91]), S(W[366]), UNDEF, UNDEF), b122(S(W[90]), S(W[367]), N((float)(0)), UNDEF), b122(S(W[368]), S(W[369]), N((float)(0)), UNDEF), b122(S(W[173]), S(W[361]), UNDEF, UNDEF), b122(S(W[370]), S(W[369]), N((float)(0)), UNDEF), b122(S(W[371]), S(W[372]), b121(S(W[373]), S(W[374])), UNDEF), b122(S(W[171]), S(W[369]), b121(S(W[373]), S(W[374])), UNDEF), b122(S(W[375]), S(W[376]), b121(S(W[373]), S(W[377])), UNDEF), b122(S(W[197]), S(W[378]), N((float)(0)), UNDEF), b122(S(W[379]), S(W[380]), b121(S(W[373]), S(W[381])), UNDEF), b122(S(W[382]), S(W[383]), b121(S(W[373]), S(W[374])), UNDEF), b122(S(W[384]), S(W[369]), b121(S(W[373]), S(W[385])), UNDEF), b122(S(W[386]), S(W[369]), b121(S(W[373]), S(W[374])), UNDEF), b122(S(W[387]), S(W[388]), N((float)(0)), UNDEF) }), 19);
}
static V w124(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b124()); }
/* WOMAN, avatar-parts.js:51 */
static V b125() {
return ({ V t_886 = js_objlit(nullptr, nullptr, 0); js_assign(t_886, b124()); js_put(t_886, W[354], b122(S(W[354]), S(W[389]), N((float)(2)), UNDEF)); js_put(t_886, W[242], b122(S(W[242]), S(W[390]), UNDEF, UNDEF)); js_put(t_886, W[172], b122(S(W[172]), S(W[391]), N((float)(0)), UNDEF)); js_put(t_886, W[271], b122(S(W[271]), S(W[392]), N((float)(0)), UNDEF)); js_put(t_886, W[364], b122(S(W[364]), S(W[393]), N((float)(0)), UNDEF)); js_put(t_886, W[90], b122(S(W[90]), S(W[367]), N((float)(1)), UNDEF)); t_886; });
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125()); }
/* change, avatar-parts.js:53 */
static V b127(V av_824, V id_825, V attr_826, V v_827) {
V a_828 = b126(av_824); (void)a_828;
if ((eq(attr_826, STYLE_783))) { attr_826 = S(W[352]); }
if ((eq(attr_826, COLOR_784))) { attr_826 = S(W[353]); }
if ((eq(attr_826, TRIM_785))) { attr_826 = S(W[249]); }
if ((((eq(id_825, S(W[354]))) && (eq(attr_826, S(W[352])))) && (!eq(v_827, get(get(a_828, W[354], &C[458]), W[352], &C[459]))))) { V was_829 = (tru(get(get(a_828, W[354], &C[460]), W[352], &C[461])) ? b125() : b124()); (void)was_829;
V now_830 = (tru(v_827) ? b125() : b124()); (void)now_830;
{ V l_888 = PARTS_786; if (l_888.t != T_OBJ || l_888.o->kind != K_ARR) js_bad("for of"); else for (int i_889 = 0; i_889 < l_888.o->n; i_889++) { V p_831 = l_888.o->v[i_889]; (void)p_831; { if (((!eq(get(p_831, W[356], &C[467]), S(W[354]))) && (eq(js_json(idx(a_828, get(p_831, W[356], &C[468]))), js_json(idx(was_829, get(p_831, W[356], &C[469]))))))) { setidx(a_828, get(p_831, W[356], &C[471]), idx(now_830, get(p_831, W[356], &C[470]))); } } } } }
if (((eq(id_825, S(W[172]))) && (eq(attr_826, S(W[353]))))) { { V l_891 = js_arr(Vs({ S(W[364]), S(W[368]) }), 2); if (l_891.t != T_OBJ || l_891.o->kind != K_ARR) js_bad("for of"); else for (int i_892 = 0; i_892 < l_891.o->n; i_892++) { V k_832 = l_891.o->v[i_892]; (void)k_832; { if ((eq(get(idx(a_828, k_832), W[353], &C[472]), get(get(a_828, W[172], &C[473]), W[353], &C[474])))) { set(idx(a_828, k_832), W[353], v_827, &C[475]); } } } } }
setidx(idx(a_828, id_825), attr_826, v_827);
return a_828;
return UNDEF;
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-parts.js:61 */
static float b129(V *E) {
bset(E[0].o, val((float)((int32_t)num(js_add(E[0].o->v[0], 1831565813.f)) | (int32_t)(float)(0))));
float q_835 = (float)((int32_t)(float)((int32_t)num(E[0].o->v[0]) ^ (int32_t)(float)((uint32_t)(int32_t)num(E[0].o->v[0]) >> (int32_t)(float)(15))) * (int32_t)(float)((int32_t)(float)(1) | (int32_t)num(E[0].o->v[0]))); (void)q_835;
q_835 = (float)((int32_t)(q_835 + (float)((int32_t)(float)((int32_t)q_835 ^ (int32_t)(float)((uint32_t)(int32_t)q_835 >> (int32_t)(float)(7))) * (int32_t)(float)((int32_t)(float)(61) | (int32_t)q_835))) ^ (int32_t)q_835);
return ((float)((uint32_t)(int32_t)(float)((int32_t)q_835 ^ (int32_t)(float)((uint32_t)(int32_t)q_835 >> (int32_t)(float)(14))) >> (int32_t)(float)(0)) / 4294967296.f);
return 0;
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129(E)); }
/* dice, avatar-parts.js:61 */
static V b128(float seed_833) {
return js_dice(val(seed_833));
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128((n > 0 ? num(A[0]) : NAN))); }
/* any, avatar-parts.js:63 */
static float b131(V *E, float n_845) {
return floorf((num(js_call(E[0], 0, nullptr)) * n_845));
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131(E, (n > 0 ? num(A[0]) : NAN))); }
/* near, avatar-parts.js:63 */
static float b132(V *E, float w_846) {
return mx((float)(0), mn((float)(1), (0.5f + ((num(js_add(js_call(E[0], 0, nullptr), js_call(E[0], 0, nullptr))) - (float)(1)) * w_846))));
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132(E, (n > 0 && A[0].t != T_UNDEF ? num(A[0]) : 0.3f))); }
/* one, avatar-parts.js:63 */
static V b133(V *E, V l_847) {
return idx(l_847, js_call(E[0], 1, Vs({ N(js_len(l_847)) })));
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133(E, (n > 0 ? A[0] : UNDEF))); }
/* pick, avatar-parts.js:65 */
static V b134(V *E, V id_850, V p_901) {
V names_851 = p_901; (void)names_851; set(idx(E[0], id_850), W[352], b117(id_850, js_call(E[1], 1, Vs({ names_851 }))), &C[488]);
return UNDEF;
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134(E, (n > 0 ? A[0] : UNDEF), js_arr(n > 1 ? A + 1 : nullptr, n > 1 ? n - 1 : 0))); }
/* none, avatar-parts.js:65 */
static V b135(V *E, V id_852, float chance_853) {
if (((num(js_call(E[0], 0, nullptr)) < chance_853))) { set(idx(E[1], id_852), W[352], b117(id_852, S(W[369])), &C[489]); }
return UNDEF;
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* random, avatar-parts.js:62 */
static V b130(V seed_836) {
V d_837 = b128(num(seed_836)); (void)d_837;
V av_838 = js_objlit(nullptr, nullptr, 0); (void)av_838;
V any_839 = js_fn(w131, Vs({ d_837 }), 1); (void)any_839;
V near_840 = js_fn(w132, Vs({ d_837 }), 1); (void)near_840;
V one_841 = js_fn(w133, Vs({ any_839 }), 1); (void)one_841;
bool woman_842 = (num(js_call(d_837, 0, nullptr)) < 0.5f); (void)woman_842;
{ V l_895 = PARTS_786; if (l_895.t != T_OBJ || l_895.o->kind != K_ARR) js_bad("for of"); else for (int i_896 = 0; i_896 < l_895.o->n; i_896++) { V p_848 = l_895.o->v[i_896]; (void)p_848; { if ((eq(get(p_848, W[394], &C[476]), N((float)(2))))) { continue; }
setidx(av_838, get(p_848, W[356], &C[478]), js_objlit(KT[67], Vs({ js_call(any_839, 1, Vs({ N(js_len(get(p_848, W[357], &C[477]))) })) }), 1));
if (tru(get(p_848, W[359], &C[479]))) { set(idx(av_838, get(p_848, W[356], &C[481])), W[353], js_call(any_839, 1, Vs({ N(js_len(idx(COLORS_781, get(p_848, W[359], &C[480])))) })), &C[482]); }
{ V l_898 = b118(p_848); if (l_898.t != T_OBJ || l_898.o->kind != K_ARR) js_bad("for of"); else for (int i_899 = 0; i_899 < l_898.o->n; i_899++) { V a_849 = l_898.o->v[i_899]; (void)a_849; { setidx(idx(av_838, get(p_848, W[356], &C[483])), a_849, js_call(near_840, 1, Vs({ N(0.45f) }))); } } }
if (tru(js_mcall(get(p_848, W[49], &C[484]), W[292], M_includes, 1, Vs({ TRIM_785 })))) { set(idx(av_838, get(p_848, W[356], &C[486])), W[249], (((num(js_call(d_837, 0, nullptr)) < 0.55f)) ? N((float)(0)) : js_add((float)(1), js_call(any_839, 1, Vs({ N(js_len(get(COLORS_781, W[373], &C[485]))) })))), &C[487]); } } } }
V pick_843 = js_fn(w134, Vs({ av_838, one_841 }), 2); (void)pick_843;
V none_844 = js_fn(w135, Vs({ d_837, av_838 }), 2); (void)none_844;
set(get(av_838, W[354], &C[490]), W[352], val(((woman_842) ? 1 : 0)), &C[491]);
set(get(av_838, W[354], &C[492]), W[27], js_call(near_840, 1, Vs({ N(0.5f) })), &C[493]);
set(get(av_838, W[354], &C[494]), W[353], (((num(js_call(d_837, 0, nullptr)) < 0.93f)) ? js_call(any_839, 1, Vs({ N((float)(9)) })) : js_add((float)(9), js_call(any_839, 1, Vs({ N((float)(6)) })))), &C[495]);
if (((num(js_call(d_837, 0, nullptr)) < 0.8f))) { if ((woman_842)) { (void)js_call(pick_843, 18, Vs({ S(W[172]), S(W[395]), S(W[396]), S(W[397]), S(W[391]), S(W[398]), S(W[399]), S(W[400]), S(W[401]), S(W[402]), S(W[403]), S(W[404]), S(W[405]), S(W[406]), S(W[407]), S(W[408]), S(W[409]), S(W[410]) })); } else { (void)js_call(pick_843, 18, Vs({ S(W[172]), S(W[362]), S(W[411]), S(W[412]), S(W[404]), S(W[413]), S(W[414]), S(W[402]), S(W[403]), S(W[415]), S(W[416]), S(W[405]), S(W[417]), S(W[418]), S(W[419]), S(W[420]), S(W[406]), S(W[410]) })); } }
set(get(av_838, W[172], &C[496]), W[353], (((num(js_call(d_837, 0, nullptr)) < 0.8f)) ? js_call(any_839, 1, Vs({ N((float)(12)) })) : js_add((float)(12), js_call(any_839, 1, Vs({ N((float)(5)) })))), &C[497]);
set(get(av_838, W[364], &C[502]), W[353], ({ auto t_902 = get(get(av_838, W[172], &C[498]), W[353], &C[499]); set(get(av_838, W[368], &C[500]), W[353], t_902, &C[501]); t_902; }), &C[503]);
(void)js_call(none_844, 2, Vs({ S(W[364]), N(0.02f) }));
if (((eq(get(get(av_838, W[364], &C[504]), W[352], &C[505]), b117(S(W[364]), S(W[369])))) && ((num(js_call(d_837, 0, nullptr)) < 0.8f)))) { (void)js_call(pick_843, 3, Vs({ S(W[364]), S(W[365]), S(W[421]) })); }
(void)js_call(none_844, 2, Vs({ S(W[368]), N(((woman_842) ? (float)(1) : 0.55f)) }));
if (!(woman_842)) { (void)js_call(pick_843, 4, Vs({ S(W[173]), S(W[361]), S(W[361]), S(W[422]) })); }
if (((eq(get(get(av_838, W[173], &C[506]), W[352], &C[507]), N((float)(1)))) && ((num(js_call(d_837, 0, nullptr)) < 0.7f)))) { set(get(av_838, W[173], &C[508]), W[352], val(0), &C[509]); }
if (((woman_842) && ((num(js_call(d_837, 0, nullptr)) < 0.6f)))) { (void)js_call(pick_843, 5, Vs({ S(W[271]), S(W[392]), S(W[423]), S(W[424]), S(W[425]) })); }
set(get(av_838, W[90], &C[510]), W[353], ((woman_842) ? js_call(any_839, 1, Vs({ N((float)(6)) })) : (((num(js_call(d_837, 0, nullptr)) < 0.85f)) ? N((float)(0)) : js_call(any_839, 1, Vs({ N((float)(4)) })))), &C[511]);
if (((num(js_call(d_837, 0, nullptr)) < 0.6f))) { (void)js_call(pick_843, 5, Vs({ S(W[90]), S(W[367]), S(W[426]), S(W[427]), S(W[428]) })); }
(void)js_call(none_844, 2, Vs({ S(W[91]), N(0.5f) }));
if ((eq(get(get(av_838, W[91], &C[512]), W[352], &C[513]), b117(S(W[91]), S(W[369]))))) { (void)js_call(pick_843, 4, Vs({ S(W[91]), S(W[366]), S(W[429]), S(W[430]) })); }
(void)js_call(none_844, 2, Vs({ S(W[370]), N(0.7f) }));
(void)js_call(none_844, 2, Vs({ S(W[384]), N(0.68f) }));
(void)js_call(none_844, 2, Vs({ S(W[386]), N(0.78f) }));
(void)js_call(none_844, 2, Vs({ S(W[371]), N(0.5f) }));
(void)js_call(none_844, 2, Vs({ S(W[171]), N(0.55f) }));
(void)js_call(none_844, 2, Vs({ S(W[197]), N(0.55f) }));
if (!(woman_842)) { if ((eq(get(get(av_838, W[375], &C[514]), W[352], &C[515]), b117(S(W[375]), S(W[431]))))) { (void)js_call(pick_843, 3, Vs({ S(W[375]), S(W[376]), S(W[432]) })); }
if ((js_retest("kirt|Tutu", idx(get(b115(S(W[379])), W[357], &C[516]), get(get(av_838, W[379], &C[517]), W[352], &C[518]))))) { (void)js_call(pick_843, 3, Vs({ S(W[379]), S(W[380]), S(W[433]) })); }
if ((eq(get(get(av_838, W[382], &C[519]), W[352], &C[520]), b117(S(W[382]), S(W[434]))))) { (void)js_call(pick_843, 3, Vs({ S(W[382]), S(W[383]), S(W[435]) })); } }
set(av_838, W[387], js_objlit(KT[68], Vs({ (((num(js_call(d_837, 0, nullptr)) < 0.5f)) ? b117(S(W[387]), js_call(one_841, 1, Vs({ js_arr(Vs({ S(W[388]), S(W[436]) }), 2) }))) : js_call(any_839, 1, Vs({ N(js_len(get(b115(S(W[387])), W[357], &C[521]))) }))), (((num(js_call(d_837, 0, nullptr)) < 0.8f)) ? N((float)(0)) : js_add((float)(1), js_call(any_839, 1, Vs({ N(js_len(get(COLORS_781, W[373], &C[522]))) })))), js_call(near_840, 1, Vs({ N(0.45f) })) }), 3), &C[523]);
if ((eq(get(get(av_838, W[379], &C[524]), W[353], &C[525]), get(get(av_838, W[375], &C[526]), W[353], &C[527])))) { set(get(av_838, W[379], &C[531]), W[353], val(fmodf(num(js_add(get(get(av_838, W[375], &C[528]), W[353], &C[529]), (float)(3))), js_len(get(COLORS_781, W[373], &C[530])))), &C[532]); }
return av_838;
return UNDEF;
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b138(V *E, V a_856) {
return js_arr(Vs({ get(E[0], W[356], &C[536]), a_856 }), 2);
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b137(V p_855) {
return ({ V t_904 = js_arr(nullptr, 0); js_push(t_904, js_arr(Vs({ get(p_855, W[356], &C[533]), S(W[352]) }), 2)); js_push_all(t_904, (tru(get(p_855, W[359], &C[534])) ? js_arr(Vs({ js_arr(Vs({ get(p_855, W[356], &C[535]), S(W[353]) }), 2) }), 1) : js_arr(nullptr, 0))); js_push_all(t_904, js_mcall(b118(p_855), W[293], M_map, 1, Vs({ js_fn(w138, Vs({ p_855 }), 1) }))); t_904; });
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137((n > 0 ? A[0] : UNDEF))); }
/* list, avatar-parts.js:81 */
static V b136(V l_854) {
return js_mcall(l_854, W[438], M_flatMap, 1, Vs({ js_fn(w137, nullptr, 0) }));
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:85 */
static bool b148(V p_870) {
return !tru(get(p_870, W[394], &C[537]));
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148((n > 0 ? A[0] : UNDEF))); }
/* isSlider, avatar-parts.js:82 */
static bool b144(V k_862) {
return ((js_len(k_862) > (float)(1)));
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144((n > 0 ? A[0] : UNDEF))); }
/* read, avatar-parts.js:84 */
static V b147(V text_866) {
V t_867 = js_mcall(S(js_tostr(({ auto t_903 = text_866; tru(t_903) ? t_903 : S(W[437]); }))), W[33], M_trim, 0, nullptr); (void)t_867;
float least_868 = ((float)(1) + js_len(b136(js_mcall(PARTS_786, W[297], M_filter, 1, Vs({ js_fn(w148, nullptr, 0) }))))); (void)least_868;
if ((((!eq(idx(t_867, 0), S(W[439]))) || ((js_len(t_867) < least_868))) || ((js_len(t_867) > (js_len(fields_803) + (float)(1)))))) { return NUL_(); }
V av_869 = b124(); (void)av_869;
{ int i_871 = 0; (void)i_871; for (; (((float)(i_871) < (js_len(t_867) - (float)(1)))); i_871++) { V t_905 = idx(fields_803, i_871); V id_872 = idx(t_905, 0); (void)id_872; V k_873 = idx(t_905, 1); (void)k_873;
V n_874 = js_mcall(ABC_801, W[358], M_indexOf, 1, Vs({ idx(t_867, (i_871 + 1)) })); (void)n_874;
V p_875 = b115(id_872); (void)p_875;
if (((((((num(n_874) < (float)(0))) || ((eq(k_873, S(W[352]))) && ((num(n_874) >= js_len(get(p_875, W[357], &C[538])))))) || ((eq(k_873, S(W[353]))) && ((num(n_874) >= js_len(idx(COLORS_781, get(p_875, W[359], &C[539]))))))) || ((eq(k_873, S(W[249]))) && ((num(n_874) > js_len(get(COLORS_781, W[373], &C[540])))))) || ((b144(k_873)) && ((num(n_874) > (float)(50)))))) { return NUL_(); }
setidx(idx(av_869, id_872), k_873, ((b144(k_873)) ? N((num(n_874) / (float)(50))) : n_874)); } }
return av_869;
return UNDEF;
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147((n > 0 ? A[0] : UNDEF))); }
/* palette, avatar-parts.js:43 */
static V b120(V p_814, V attr_815) {
return ((eq(attr_815, TRIM_785)) ? ({ V t_907 = js_arr(nullptr, 0); js_push(t_907, S(W[437])); js_push_all(t_907, get(COLORS_781, W[373], &C[543])); t_907; }) : idx(COLORS_781, get(p_814, W[359], &C[544])));
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b139(V p_857) {
return !tru(get(p_857, W[394], &C[545]));
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b140(V p_858) {
return (eq(get(p_858, W[394], &C[546]), N((float)(1))));
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b141(V p_859) {
return js_mcall(get(p_859, W[49], &C[547]), W[292], M_includes, 1, Vs({ TRIM_785 }));
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b142(V p_860) {
return js_arr(Vs({ get(p_860, W[356], &C[548]), S(W[249]) }), 2);
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b143(V p_861) {
return (eq(get(p_861, W[394], &C[549]), N((float)(2))));
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:83 */
static V b146(V *E, V p_909) {
V id_864 = idx(p_909, 0); (void)id_864; V k_865 = idx(p_909, 1); (void)k_865; return idx(ABC_801, mx((float)(0), mn((js_len(ABC_801) - (float)(1)), num(((b144(k_865)) ? N(rnd((num(idx(idx(E[0], id_864), k_865)) * (float)(50)))) : idx(idx(E[0], id_864), k_865))))));
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146(E, (n > 0 ? A[0] : UNDEF))); }
/* code, avatar-parts.js:83 */
static V b145(V av_863) {
return js_add(S(W[439]), js_mcall(js_mcall(fields_803, W[293], M_map, 1, Vs({ js_fn(w146, Vs({ av_863 }), 1) })), W[668], M_join, 1, Vs({ S(W[437]) })));
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145((n > 0 ? A[0] : UNDEF))); }
/* hand, avatar-parts.js:89 */
static V b149(V av_876) {
return ({ auto t_910 = ({ auto t_911 = idx(get(COLORS_781, W[387], &C[550]), get(get(av_876, W[387], &C[551]), W[353], &C[552])); tru(t_911) ? t_911 : idx(GLOVES_782, idx(get(b115(S(W[387])), W[357], &C[553]), get(get(av_876, W[387], &C[554]), W[352], &C[555]))); }); tru(t_910) ? t_910 : idx(get(COLORS_781, W[493], &C[556]), get(get(av_876, W[354], &C[557]), W[353], &C[558])); });
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b150(V av_877, V id_878, V attr_879) {
return ((eq(attr_879, TRIM_785)) ? js_mcall(get(js_global("window"), W[669], &C[559]), W[670], M_none, 1, Vs({ idx(idx(COLORS_781, get(b115(id_878), W[359], &C[560])), get(idx(av_877, id_878), W[353], &C[561])) })) : ((eq(id_878, S(W[387]))) ? b149(av_877) : idx(get(COLORS_781, W[493], &C[562]), get(get(av_877, W[354], &C[563]), W[353], &C[564]))));
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b151(V av_880, V id_881) {
return (tru(get(idx(av_880, id_881), W[249], &C[565])) ? idx(get(COLORS_781, W[373], &C[566]), (num(get(idx(av_880, id_881), W[249], &C[567])) - (float)(1))) : NUL_());
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b152(V av_882, V id_883) {
return idx(idx(COLORS_781, get(b115(id_883), W[359], &C[568])), get(idx(av_882, id_883), W[353], &C[569]));
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b153(V av_884, V id_885) {
return idx(get(b115(id_885), W[357], &C[570]), get(idx(av_884, id_885), W[352], &C[571]));
}
static V w153(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b153((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
static __attribute__((noinline)) V part59(void) { return js_objlit(KT[69], Vs({ js_arr(Vs({ S(W[440]), S(W[441]), S(W[442]), S(W[443]), S(W[444]), S(W[445]), S(W[446]), S(W[447]), S(W[448]), S(W[449]), S(W[450]), S(W[451]), S(W[452]), S(W[453]), S(W[0]) }), 15), js_arr(Vs({ S(W[0]), S(W[454]), S(W[455]), S(W[456]), S(W[457]), S(W[458]), S(W[459]), S(W[460]), S(W[461]), S(W[462]), S(W[463]), S(W[464]), S(W[385]), S(W[465]), S(W[466]), S(W[467]), S(W[449]) }), 17), js_arr(Vs({ S(W[0]), S(W[468]), S(W[469]), S(W[470]), S(W[471]), S(W[472]), S(W[473]), S(W[474]), S(W[475]), S(W[476]), S(W[477]), S(W[478]) }), 12), js_arr(Vs({ S(W[437]), S(W[477]), S(W[479]), S(W[480]), S(W[481]), S(W[482]), S(W[465]), S(W[0]) }), 8), js_arr(Vs({ S(W[0]), S(W[449]), S(W[377]), S(W[483]), S(W[484]), S(W[381]), S(W[485]), S(W[467]), S(W[486]), S(W[487]), S(W[488]), S(W[489]), S(W[374]), S(W[481]), S(W[385]), S(W[490]), S(W[465]), S(W[491]), S(W[457]), S(W[492]) }), 20) }), 5); }
/* the script avatar-parts.js */
static void s154(void) {
change_798 = js_fn(w127, nullptr, 0); dice_799 = js_fn(w128, nullptr, 0); random_800 = js_fn(w130, nullptr, 0); read_806 = js_fn(w147, nullptr, 0); 
COLORS_781 = part59();
set(COLORS_781, W[387], ({ V t_906 = js_arr(nullptr, 0); js_push(t_906, S(W[437])); js_push_all(t_906, get(COLORS_781, W[373], &C[541])); t_906; }), &C[542]);
GLOVES_782 = js_objlit(KT[70], Vs({ S(W[374]), S(W[377]), S(W[374]), S(W[484]), S(W[484]) }), 5);
STYLE_783 = S(W[25]);
COLOR_784 = S(W[32]);
TRIM_785 = S(W[33]);
PARTS_786 = js_arr(Vs({ js_objlit(KT[71], Vs({ S(W[354]), S(W[500]), js_arr(Vs({ S(W[501]) }), 1), S(W[493]), S(W[502]), js_arr(Vs({ STYLE_783, S(W[27]), S(W[28]), COLOR_784 }), 4), js_arr(Vs({ S(W[360]), S(W[389]) }), 2) }), 7), js_objlit(KT[72], Vs({ S(W[242]), S(W[506]), js_arr(Vs({ S(W[507]), N(1.75f) }), 2), js_arr(Vs({ STYLE_783, S(W[26]) }), 2), js_arr(Vs({ S(W[361]), S(W[390]), S(W[396]), S(W[508]), S(W[509]), S(W[422]), S(W[510]) }), 7) }), 5), js_objlit(KT[73], Vs({ S(W[172]), S(W[511]), js_arr(Vs({ S(W[172]), N(2.35f) }), 2), S(W[172]), js_arr(Vs({ STYLE_783, S(W[29]), S(W[26]), COLOR_784 }), 4), js_arr(Vs({ S(W[362]), S(W[411]), S(W[412]), S(W[404]), S(W[413]), S(W[414]), S(W[402]), S(W[403]), S(W[415]), S(W[416]), S(W[395]), S(W[396]), S(W[397]), S(W[391]), S(W[398]), S(W[399]), S(W[400]), S(W[405]), S(W[401]), S(W[417]), S(W[406]), S(W[418]), S(W[407]), S(W[408]), S(W[419]), S(W[420]), S(W[409]), S(W[410]) }), 28) }), 6), js_objlit(KT[73], Vs({ S(W[271]), S(W[512]), js_arr(Vs({ S(W[507]), N(1.45f) }), 2), S(W[271]), js_arr(Vs({ STYLE_783, S(W[26]), S(W[30]), COLOR_784 }), 4), js_arr(Vs({ S(W[363]), S(W[361]), S(W[424]), S(W[423]), S(W[392]), S(W[513]), S(W[514]), S(W[515]), S(W[425]), S(W[516]), S(W[517]), S(W[518]), S(W[519]), S(W[520]), S(W[521]) }), 15) }), 6), js_objlit(KT[73], Vs({ S(W[364]), S(W[522]), js_arr(Vs({ S(W[507]), N(1.45f) }), 2), S(W[172]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[365]), S(W[421]), S(W[393]), S(W[523]), S(W[524]), S(W[525]), S(W[526]), S(W[527]), S(W[369]) }), 9) }), 6), js_objlit(KT[72], Vs({ S(W[91]), S(W[528]), js_arr(Vs({ S(W[507]), N(1.45f) }), 2), js_arr(Vs({ STYLE_783, S(W[26]) }), 2), js_arr(Vs({ S(W[366]), S(W[429]), S(W[430]), S(W[396]), S(W[509]), S(W[529]), S(W[530]), S(W[531]), S(W[514]), S(W[369]), S(W[532]), S(W[425]) }), 12) }), 5), js_objlit(KT[73], Vs({ S(W[90]), S(W[533]), js_arr(Vs({ S(W[507]), N(1.45f) }), 2), S(W[494]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[367]), S(W[426]), S(W[427]), S(W[428]), S(W[421]), S(W[534]), S(W[535]), S(W[536]), S(W[537]), S(W[538]), S(W[539]), S(W[540]), S(W[541]), S(W[542]), S(W[543]) }), 15) }), 6), js_objlit(KT[73], Vs({ S(W[368]), S(W[544]), js_arr(Vs({ S(W[507]), N(1.6f) }), 2), S(W[172]), js_arr(Vs({ STYLE_783, S(W[29]), COLOR_784 }), 3), js_arr(Vs({ S(W[369]), S(W[545]), S(W[546]), S(W[547]), S(W[548]), S(W[549]), S(W[550]), S(W[551]), S(W[552]), S(W[553]) }), 10) }), 6), js_objlit(KT[74], Vs({ S(W[384]), S(W[554]), N((float)(1)), js_arr(Vs({ S(W[507]), N(1.45f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[369]), S(W[555]), S(W[556]), S(W[557]), S(W[558]), S(W[559]), S(W[516]), S(W[560]), S(W[561]) }), 9) }), 7), js_objlit(KT[72], Vs({ S(W[173]), S(W[562]), js_arr(Vs({ S(W[507]), N(1.6f) }), 2), js_arr(Vs({ STYLE_783, S(W[26]) }), 2), js_arr(Vs({ S(W[361]), S(W[422]), S(W[563]), S(W[564]) }), 4) }), 5), js_objlit(KT[73], Vs({ S(W[370]), S(W[565]), js_arr(Vs({ S(W[507]), N(1.5f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[369]), S(W[361]), S(W[508]), S(W[566]), S(W[567]), S(W[568]), S(W[569]), S(W[516]), S(W[570]), S(W[518]), S(W[571]), S(W[572]) }), 12) }), 6), js_objlit(KT[73], Vs({ S(W[371]), S(W[573]), js_arr(Vs({ S(W[507]), N(1.9f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[369]), S(W[372]), S(W[508]), S(W[535]), S(W[574]), S(W[575]), S(W[576]), S(W[577]) }), 8) }), 6), js_objlit(KT[73], Vs({ S(W[171]), S(W[578]), js_arr(Vs({ S(W[171]), N(2.45f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784, TRIM_785 }), 4), js_arr(Vs({ S(W[369]), S(W[579]), S(W[580]), S(W[581]), S(W[582]), S(W[583]), S(W[584]), S(W[585]), S(W[586]), S(W[587]), S(W[588]), S(W[589]), S(W[590]), S(W[591]), S(W[592]), S(W[593]), S(W[594]), S(W[595]), S(W[596]), S(W[597]), S(W[598]), S(W[599]), S(W[600]), S(W[601]) }), 24) }), 6), js_objlit(KT[73], Vs({ S(W[375]), S(W[602]), js_arr(Vs({ S(W[603]), N(2.2f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), S(W[31]), COLOR_784, TRIM_785 }), 5), js_arr(Vs({ S(W[376]), S(W[604]), S(W[605]), S(W[432]), S(W[606]), S(W[607]), S(W[608]), S(W[431]), S(W[609]), S(W[610]), S(W[611]), S(W[612]), S(W[514]), S(W[613]), S(W[614]), S(W[615]), S(W[616]), S(W[617]) }), 18) }), 6), js_objlit(KT[73], Vs({ S(W[197]), S(W[618]), js_arr(Vs({ S(W[603]), N(1.6f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[369]), S(W[378]), S(W[619]), S(W[620]), S(W[621]), S(W[622]), S(W[623]), S(W[624]), S(W[596]), S(W[625]) }), 10) }), 6), js_objlit(KT[74], Vs({ S(W[387]), S(W[626]), N((float)(2)), js_arr(Vs({ S(W[387]), N(2.05f) }), 2), S(W[387]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[388]), S(W[436]), S(W[627]), S(W[628]), S(W[629]), S(W[630]), S(W[600]), S(W[365]), S(W[495]), S(W[496]), S(W[497]), S(W[631]), S(W[632]), S(W[498]), S(W[499]) }), 15) }), 7), js_objlit(KT[73], Vs({ S(W[379]), S(W[633]), js_arr(Vs({ S(W[634]), N((float)(2)) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), S(W[29]), COLOR_784, TRIM_785 }), 5), js_arr(Vs({ S(W[380]), S(W[635]), S(W[509]), S(W[636]), S(W[433]), S(W[637]), S(W[638]), S(W[639]), S(W[640]), S(W[641]), S(W[642]), S(W[643]), S(W[644]), S(W[616]) }), 14) }), 6), js_objlit(KT[73], Vs({ S(W[382]), S(W[645]), js_arr(Vs({ S(W[646]), N(1.3f) }), 2), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784, TRIM_785 }), 4), js_arr(Vs({ S(W[383]), S(W[647]), S(W[435]), S(W[648]), S(W[649]), S(W[434]), S(W[650]), S(W[651]), S(W[652]), S(W[653]), S(W[654]), S(W[655]), S(W[656]), S(W[657]) }), 14) }), 6), js_objlit(KT[74], Vs({ S(W[386]), S(W[658]), N((float)(1)), js_arr(Vs({ S(W[501]) }), 1), S(W[373]), js_arr(Vs({ STYLE_783, S(W[26]), COLOR_784 }), 3), js_arr(Vs({ S(W[369]), S(W[659]), S(W[660]), S(W[661]), S(W[662]), S(W[663]), S(W[664]), S(W[665]), S(W[666]) }), 9) }), 7) }), 19);
ATTR_787 = js_objlit(KT[1], Vs({ S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]), S(W[23]), S(W[24]) }), 9);
ENDS_788 = js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[38]), S(W[39]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2), js_arr(Vs({ S(W[41]), S(W[30]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2) }), 6);
part_789 = js_fn(w115, nullptr, 0);
of_790 = js_fn(w117, nullptr, 0);
sliders_791 = js_fn(w118, nullptr, 0);
palette_792 = js_fn(w120, nullptr, 0);
col_793 = js_fn(w121, nullptr, 0);
set_794 = js_fn(w122, nullptr, 0);
MAN_795 = js_fn(w124, nullptr, 0);
WOMAN_796 = js_fn(w125, nullptr, 0);
copy_797 = js_fn(w126, nullptr, 0);



ABC_801 = S(W[667]);
list_802 = js_fn(w136, nullptr, 0);
fields_803 = ({ V t_908 = js_arr(nullptr, 0); js_push_all(t_908, b136(js_mcall(PARTS_786, W[297], M_filter, 1, Vs({ js_fn(w139, nullptr, 0) })))); js_push_all(t_908, b136(js_mcall(PARTS_786, W[297], M_filter, 1, Vs({ js_fn(w140, nullptr, 0) })))); js_push_all(t_908, js_mcall(js_mcall(PARTS_786, W[297], M_filter, 1, Vs({ js_fn(w141, nullptr, 0) })), W[293], M_map, 1, Vs({ js_fn(w142, nullptr, 0) }))); js_push_all(t_908, b136(js_mcall(PARTS_786, W[297], M_filter, 1, Vs({ js_fn(w143, nullptr, 0) })))); t_908; });
isSlider_804 = js_fn(w144, nullptr, 0);
code_805 = js_fn(w145, nullptr, 0);

hand_807 = js_fn(w149, nullptr, 0);
set(js_global("window"), W[685], js_objlit(KT[75], Vs({ PARTS_786, COLORS_781, ATTR_787, ENDS_788, part_789, of_790, sliders_791, palette_792, js_fn(w150, nullptr, 0), hand_807, js_fn(w151, nullptr, 0), MAN_795, WOMAN_796, copy_797, change_798, random_800, dice_799, code_805, read_806, js_fn(w152, nullptr, 0), js_fn(w153, nullptr, 0) }), 21), &C[572]);

}
/* from, avatar-moves.js:102 */
static float b165(V *E, float a_970, float b_971) {
return (a_970 + ((b_971 - a_970) * num(js_call(E[0], 0, nullptr))));
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:103 */
static V b166(V *E) {
V a_972 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_972;
V l_973 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_973;
V f_974 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_974;
return js_arr(Vs({ N(((cosf(num(a_972)) * num(l_973)) * ((float)(1) - (fabsf(num(f_974)) * 0.3f)))), N((sinf(num(a_972)) * num(l_973))), f_974 }), 3);
return UNDEF;
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166(E)); }
/* foot, avatar-moves.js:104 */
static V b168(V *E, V m_981) {
return ((eq(N((float)(num(E[0]))), m_981)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b157(V p_993) {
V o_941 = p_993; (void)o_941; return ({ V t_995 = ({ V t_996 = js_arr(nullptr, 0); js_push(t_996, js_objlit(nullptr, nullptr, 0)); js_push(t_996, STAND_912); js_push_all(t_996, o_941); t_996; }); V t_994 = idx(t_995, 0); for (int i_ = 1; i_ < t_995.o->n; i_++) js_assign(t_994, t_995.o->v[i_]); t_994; });
}
static V w157(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b157(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:104 */
static V b167(V *E) {
bool low_975 = (num(js_call(E[0], 0, nullptr)) < 0.3f); (void)low_975;
int up_976 = (((num(js_call(E[0], 0, nullptr)) < 0.45f)) ? 0 : (((num(js_call(E[0], 0, nullptr)) < 0.5f)) ? 1 : 2)); (void)up_976;
V w_977 = js_call(E[1], 2, Vs({ N(0.12f), N(0.34f) })); (void)w_977;
V foot_978 = js_fn(w168, Vs({ val(up_976), E[1], w_977 }), 3); (void)foot_978;
V R_979 = js_call(E[2], 0, nullptr); (void)R_979;
V L_980 = (((num(js_call(E[0], 0, nullptr)) < 0.35f)) ? R_979 : js_call(E[2], 0, nullptr)); (void)L_980;
return b157(js_arr(Vs({ js_objlit(KT[76], Vs({ ((low_975) ? js_call(E[1], 2, Vs({ N(0.62f), N(0.78f) })) : js_call(E[1], 2, Vs({ N(0.86f), N(0.97f) }))), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.1f) })), js_call(E[1], 2, Vs({ N((-0.24f)), N(0.24f) })), js_call(E[1], 2, Vs({ N((-0.12f)), N(0.25f) })), js_call(E[1], 2, Vs({ N((-0.5f)), N(0.5f) })), js_arr(Vs({ js_call(E[1], 2, Vs({ N((-0.15f)), N(0.15f) })), js_call(E[1], 2, Vs({ N((-0.3f)), N(0.3f) })), js_call(E[1], 2, Vs({ N((-0.4f)), N(0.4f) })) }), 3), L_980, R_979, js_call(foot_978, 1, Vs({ N((float)(1)) })), js_call(foot_978, 1, Vs({ N((float)(2)) })), js_call(E[1], 2, Vs({ N((float)(0)), N(1.2f) })), N((((num(js_call(E[0], 0, nullptr)) < 0.3f)) ? 0.4f : (float)(0))) }), 12) }), 1));
return UNDEF;
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167(E)); }
/* put, avatar-moves.js:105 */
static V b169(V *E, V P_982, V dt_983) {
P_982 = ({ V t_997 = js_objlit(nullptr, nullptr, 0); js_assign(t_997, P_982); js_put(t_997, W[92], js_add(get(P_982, W[92], &C[574]), E[0].o->v[0])); t_997; });
(void)js_mcall(E[1], W[266], M_push, 1, Vs({ ({ V t_998 = js_objlit(nullptr, nullptr, 0); js_put(t_998, W[249], E[2].o->v[0]); js_assign(t_998, P_982); t_998; }) }));
bset(E[2].o, js_add(E[2].o->v[0], dt_983));
return UNDEF;
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* flip, avatar-moves.js:11 */
static V b158(V P_942) {
return ({ V t_999 = js_objlit(nullptr, nullptr, 0); js_assign(t_999, P_942); js_put(t_999, W[687], get(P_942, W[688], &C[575])); js_put(t_999, W[688], get(P_942, W[687], &C[576])); js_put(t_999, W[689], get(P_942, W[105], &C[577])); js_put(t_999, W[105], get(P_942, W[689], &C[578])); js_put(t_999, W[216], N((-num(get(P_942, W[216], &C[579]))))); js_put(t_999, W[352], N((-num(get(P_942, W[352], &C[580]))))); js_put(t_999, W[98], N((-num(get(P_942, W[98], &C[581]))))); js_put(t_999, W[339], js_arr(Vs({ idx(get(P_942, W[339], &C[582]), 0), N((-num(idx(get(P_942, W[339], &C[583]), 1)))), N((-num(idx(get(P_942, W[339], &C[584]), 2)))) }), 3)); js_put(t_999, W[92], N((-num(get(P_942, W[92], &C[585]))))); js_put(t_999, W[691], N((-num(get(P_942, W[691], &C[586]))))); js_put(t_999, W[342], N((-num(get(P_942, W[342], &C[587]))))); t_999; });
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158((n > 0 ? A[0] : UNDEF))); }
/* UPS, avatar-moves.js:118 */
static V b170() {
return b157(js_arr(Vs({ UP_919, js_objlit(KT[77], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170()); }
/* dance, avatar-moves.js:100 */
static V b164(V seed_959) {
if (tru(idx(made_938, seed_959))) { return idx(made_938, seed_959); }
V d_960 = js_mcall(get(js_global("window"), W[685], &C[573]), W[682], M_none, 1, Vs({ js_add(seed_959, (float)(7)) })); (void)d_960;
V from_961 = js_fn(w165, Vs({ d_960 }), 1); (void)from_961;
V keys_962 = js_arr(nullptr, 0); (void)keys_962;
float B_963 = 0.46f; (void)B_963;
Obj *t_964 = box(val(0));
Obj *turn_965 = box(val(0));
V hand_966 = js_fn(w166, Vs({ from_961 }), 1); (void)hand_966;
V pose_967 = js_fn(w167, Vs({ d_960, from_961, hand_966 }), 3); (void)pose_967;
V put_968 = js_fn(w169, Vs({ O(turn_965), keys_962, O(t_964) }), 3); (void)put_968;
{ int bar_984 = 0; (void)bar_984; for (; ((bar_984 < 8)); bar_984++) { V A_985 = js_call(pose_967, 0, nullptr); (void)A_985;
V C_986 = (((num(js_call(d_960, 0, nullptr)) < 0.6f)) ? b158(A_985) : js_call(pose_967, 0, nullptr)); (void)C_986;
V kind_987 = js_call(d_960, 0, nullptr); (void)kind_987;
if (((num(kind_987) < 0.16f))) { (void)js_call(put_968, 2, Vs({ ({ V t_1000 = js_objlit(nullptr, nullptr, 0); js_assign(t_1000, A_985); js_put(t_1000, W[134], N(0.7f)); js_put(t_1000, W[689], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1000, W[105], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1000; }), N((B_963 * 0.5f)) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1001 = js_objlit(nullptr, nullptr, 0); js_assign(t_1001, A_985); js_put(t_1001, W[134], N((float)(1))); js_put(t_1001, W[344], N((float)(1))); t_1001; }), N((B_963 * 0.55f)) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1002 = js_objlit(nullptr, nullptr, 0); js_assign(t_1002, C_986); js_put(t_1002, W[344], N((float)(1))); js_put(t_1002, W[134], N(0.85f)); js_put(t_1002, W[689], js_arr(Vs({ js_call(from_961, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_961, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1002, W[105], js_arr(Vs({ js_call(from_961, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_961, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); t_1002; }), N((B_963 * 0.55f)) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1003 = js_objlit(nullptr, nullptr, 0); js_assign(t_1003, C_986); js_put(t_1003, W[134], N(0.9f)); js_put(t_1003, W[689], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1003, W[105], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1003; }), N((B_963 * 0.4f)) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1004 = js_objlit(nullptr, nullptr, 0); js_assign(t_1004, C_986); js_put(t_1004, W[134], N(0.7f)); js_put(t_1004, W[689], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1004, W[105], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1004; }), N(B_963) })); } else { if (((num(kind_987) < 0.32f))) { int m_988 = (((num(js_call(d_960, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_988;
(void)js_call(put_968, 2, Vs({ A_985, N(B_963) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1005 = js_objlit(nullptr, nullptr, 0); js_assign(t_1005, C_986); js_put(t_1005, W[689], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1005, W[105], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); js_put(t_1005, W[692], N((float)(1))); t_1005; }), N((B_963 * 1.5f)) }));
bset(turn_965, js_add(turn_965->v[0], (float)((m_988 * (((num(js_call(d_960, 0, nullptr)) < 0.4f)) ? 2 : 1)))));
(void)js_call(put_968, 2, Vs({ ({ V t_1006 = js_objlit(nullptr, nullptr, 0); js_assign(t_1006, C_986); js_put(t_1006, W[689], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1006, W[105], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); t_1006; }), N((B_963 * 0.5f)) })); } else { if (((num(kind_987) < 0.42f))) { int m_989 = (((num(js_call(d_960, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_989;
(void)js_call(put_968, 2, Vs({ ({ V t_1007 = js_objlit(nullptr, nullptr, 0); js_assign(t_1007, b170()); js_put(t_1007, W[134], N(0.9f)); js_put(t_1007, W[692], N((float)(1))); js_put(t_1007, W[691], N((0.06f * (float)(m_989)))); t_1007; }), N(B_963) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1008 = js_objlit(nullptr, nullptr, 0); js_assign(t_1008, b170()); js_put(t_1008, W[689], js_arr(Vs({ js_call(from_961, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_961, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_961, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_1008, W[105], js_arr(Vs({ js_call(from_961, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_961, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_961, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_1008, W[691], N((0.5f * (float)(m_989)))); t_1008; }), N(B_963) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1009 = js_objlit(nullptr, nullptr, 0); js_assign(t_1009, b170()); js_put(t_1009, W[689], js_arr(Vs({ js_call(from_961, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_961, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1009, W[105], js_arr(Vs({ js_call(from_961, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_961, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1009, W[691], N((0.5f * (float)(m_989)))); t_1009; }), N(B_963) }));
(void)js_call(put_968, 2, Vs({ ({ V t_1010 = js_objlit(nullptr, nullptr, 0); js_assign(t_1010, b170()); js_put(t_1010, W[691], N((float)((1 * m_989)))); js_put(t_1010, W[689], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1010, W[105], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); t_1010; }), N(B_963) }));
set(idx(keys_962, (js_len(keys_962) - (float)(1))), W[213], val(m_989), &C[588]); } else { (void)js_call(put_968, 2, Vs({ A_985, N(B_963) }));
(void)js_call(put_968, 2, Vs({ C_986, N(B_963) }));
if (((num(js_call(d_960, 0, nullptr)) < 0.5f))) { (void)js_call(put_968, 2, Vs({ A_985, N(B_963) }));
(void)js_call(put_968, 2, Vs({ C_986, N(B_963) })); } } } } } }
V over_969 = val(0); (void)over_969;
{ V l_1011 = keys_962; if (l_1011.t != T_OBJ || l_1011.o->kind != K_ARR) js_bad("for of"); else for (int i_1012 = 0; i_1012 < l_1011.o->n; i_1012++) { V K_990 = l_1011.o->v[i_1012]; (void)K_990; { ({ V t_1014 = K_990;  auto t_1016 = js_add(get(t_1014, W[691], &C[589]), over_969); set(t_1014, W[691], t_1016, &C[589]); (void)0; });
if (tru(get(K_990, W[213], &C[590]))) { over_969 = js_add(over_969, get(K_990, W[213], &C[591])); } } } }
(void)js_mcall(keys_962, W[266], M_push, 1, Vs({ ({ V t_1017 = js_objlit(nullptr, nullptr, 0); js_assign(t_1017, idx(keys_962, 0)); js_put(t_1017, W[249], t_964->v[0]); js_put(t_1017, W[92], js_add(get(idx(keys_962, 0), W[92], &C[592]), turn_965->v[0])); js_put(t_1017, W[691], js_add(get(idx(keys_962, 0), W[691], &C[593]), over_969)); t_1017; }) }));
return ({ auto t_1018 = js_objlit(KT[78], Vs({ js_add(S(W[693]), seed_959), js_add(S(W[694]), seed_959), S(W[695]), keys_962, N((float)(1)) }), 5); setidx(made_938, seed_959, t_1018); t_1018; });
return UNDEF;
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:12 */
static V b160(V p_1020) {
V t_948 = idx(p_1020, 0); (void)t_948; V o_949 = js_slice(p_1020, 1); (void)o_949; return ({ V t_1021 = js_objlit(nullptr, nullptr, 0); js_put(t_1021, W[249], t_948); js_assign(t_1021, ({ V t_1022 = ({ V t_1023 = js_arr(nullptr, 0); js_push_all(t_1023, o_949); t_1023; }); w157(nullptr, t_1022.o->n, t_1022.o->v); })); t_1021; });
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF))); }
/* move, avatar-moves.js:12 */
static V b159(V id_943, V name_944, V group_945, V keys_946, V more_947) {
return js_mcall(M_914, W[266], M_push, 1, Vs({ ({ V t_1019 = js_objlit(nullptr, nullptr, 0); js_put(t_1019, W[356], id_943); js_put(t_1019, W[503], name_944); js_put(t_1019, W[696], group_945); js_put(t_1019, W[697], js_mcall(keys_946, W[293], M_map, 1, Vs({ js_fn(w160, nullptr, 0) }))); js_put(t_1019, W[698], N((float)(0))); js_assign(t_1019, more_947); t_1019; }) }));
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-moves.js:14 */
static V b162(V *E, V p_1025) {
V t_953 = idx(p_1025, 0); (void)t_953; V o_954 = js_slice(p_1025, 1); (void)o_954; V P_955 = b158(({ V t_1026 = ({ V t_1027 = js_arr(nullptr, 0); js_push_all(t_1027, o_954); t_1027; }); w157(nullptr, t_1026.o->n, t_1026.o->v); })); (void)P_955;
{ V l_1028 = js_keys(E[0]); for (int i_1029 = 0; i_1029 < l_1028.o->n; i_1029++) { V n_956 = l_1028.o->v[i_1029]; (void)n_956; { ({ V t_1030 = P_955; auto t_1031 = n_956; auto t_1032 = js_add(idx(t_1030, t_1031), idx(E[0], n_956)); setidx(t_1030, t_1031, t_1032); (void)0; }); } } }
return js_arr(Vs({ js_add(t_953, E[1]), P_955 }), 2);
return UNDEF;
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162(E, (n > 0 ? A[0] : UNDEF))); }
/* both, avatar-moves.js:14 */
static V b161(V len_950, V keys_951, V on_952) {
if (on_952.t == T_UNDEF) on_952 = js_objlit(nullptr, nullptr, 0); return ({ V t_1024 = js_arr(nullptr, 0); js_push_all(t_1024, keys_951); js_push_all(t_1024, js_mcall(keys_951, W[293], M_map, 1, Vs({ js_fn(w162, Vs({ on_952, len_950 }), 2) }))); t_1024; });
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-moves.js:69 */
static V b163(V p_1038) {
V t_957 = idx(p_1038, 0); (void)t_957; V o_958 = js_slice(p_1038, 1); (void)o_958; return ({ V t_1039 = js_arr(nullptr, 0); js_push(t_1039, t_957); js_push_all(t_1039, o_958); js_push(t_1039, js_objlit(KT[122], Vs({ N(0.2f) }), 1)); t_1039; });
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static bool b172(V *E, V m_992) {
return (eq(get(m_992, W[356], &C[594]), E[0]));
}
static V w172(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b172(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static V b171(V id_991) {
return ({ auto t_1050 = js_mcall(M_914, W[355], M_find, 1, Vs({ js_fn(w172, Vs({ id_991 }), 1) })); tru(t_1050) ? t_1050 : idx(M_914, 0); });
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part61(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(1.1f), js_objlit(KT[81], Vs({ N(0.955f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.03f), N((float)(0)), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[82], Vs({ N(0.05f), N(0.03f), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 3) }), 2), js_arr(Vs({ N(3.3f), js_objlit(KT[83], Vs({ N(0.955f), N(0.05f), N(0.03f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 6) }), 2), js_arr(Vs({ N(4.4f), js_objlit(KT[82], Vs({ N((-0.05f)), N((-0.03f)), js_arr(Vs({ N((float)(0)), N((-0.06f)), N((-0.15f)) }), 3) }), 3) }), 2), js_arr(Vs({ N(5.5f), js_objlit(KT[84], Vs({ N(0.955f), N((-0.05f)), N((-0.03f)) }), 3) }), 2), js_arr(Vs({ N(6.6f) }), 1) }), 7); }
static __attribute__((noinline)) V part62(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), js_objlit(KT[86], Vs({ js_arr(Vs({ N(0.42f), N(0.72f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.12f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.55f), js_objlit(KT[86], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[86], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[87], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[87], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[87], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.8f) }), 1) }), 8); }
static __attribute__((noinline)) V part63(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.55f), js_objlit(KT[88], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[88], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.75f) }), 1) }), 4); }
static __attribute__((noinline)) V part64(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[91], Vs({ N(0.5f), N(0.5f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), N(0.05f) }), 6) }), 2), js_arr(Vs({ N(1.05f), js_objlit(KT[92], Vs({ N(0.05f), N(0.12f), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[92], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[93], Vs({ N(0.05f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f), js_arr(Vs({ N((float)(0)), N(0.14f), N((-0.3f)) }), 3) }), 9) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[92], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2) }), 6); }
static __attribute__((noinline)) V part65(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[95], Vs({ N(0.5f), N(0.4f), N((-0.05f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[96], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[97], Vs({ N(0.06f), N((-0.04f)), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(4.2f), js_objlit(KT[98], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 7) }), 2) }), 5); }
static __attribute__((noinline)) V part69(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.18f), js_objlit(KT[116], Vs({ N(0.82f), N(0.15f) }), 2) }), 2), js_arr(Vs({ N(0.26f), js_objlit(KT[117], Vs({ N(0.98f), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.42f), js_objlit(KT[118], Vs({ N(0.93f), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), N((float)(1)), N(0.5f) }), 7) }), 2), js_arr(Vs({ N(0.56f), js_objlit(KT[119], Vs({ N(0.9f), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[119], Vs({ N(0.8f), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[120], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(1.02f) }), 1) }), 8); }
static __attribute__((noinline)) V part75(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[144], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.45f), js_objlit(KT[145], Vs({ N((float)(1)), N(0.97f), N(0.235f), N(0.22f), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 8) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[144], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 3); }
static __attribute__((noinline)) V part76(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), js_objlit(KT[146], Vs({ N(0.88f), N((-0.6f)), js_arr(Vs({ N(0.8f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N(0.7f) }), 3), N(0.1f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[147], Vs({ js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), N(0.25f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(1.7f), js_objlit(KT[147], Vs({ js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), N(2.75f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[148], Vs({ js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), N((float)(3)), N(0.92f) }), 4) }), 2), js_arr(Vs({ N(2.5f), js_objlit(KT[122], Vs({ N((float)(3)) }), 1) }), 2) }), 6); }
static __attribute__((noinline)) V part81(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[174], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[175], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[176], Vs({ N((-0.06f)), js_arr(Vs({ N((-0.45f)), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N((-0.12f)), N(0.94f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[175], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part82(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[177], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), js_objlit(KT[178], Vs({ N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.14f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.17f), N(0.5f), N(0.36f) }), 3), js_arr(Vs({ N(0.3f), N((-0.15f)), N(0.52f) }), 3), js_arr(Vs({ N(0.36f), N((-0.7f)), N((-0.38f)) }), 3), N(0.05f), js_arr(Vs({ N((-0.06f)), N(0.08f), N((float)(0)) }), 3), N(0.35f) }), 9) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[177], Vs({ N(0.95f), js_arr(Vs({ N(0.16f), N(0.28f), N(0.3f) }), 3), js_arr(Vs({ N(0.28f), N((-0.4f)), N(0.42f) }), 3), js_arr(Vs({ N(0.32f), N((-0.78f)), N((-0.26f)) }), 3) }), 4) }), 2) }), 3); }
static __attribute__((noinline)) V part83(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[179], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[180], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part86(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[115], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[177], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[115], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[189], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part87(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[190], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[191], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part88(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[192], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[192], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2); }
static __attribute__((noinline)) V part94(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[115], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[117], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[120], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[115], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[115], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5); }
static __attribute__((noinline)) V part96(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[96], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[98], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[223], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[223], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5); }
static __attribute__((noinline)) V part97(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[224], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[225], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[226], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4); }
static __attribute__((noinline)) V part99(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[229], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[230], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[229], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[230], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[231], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[229], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6); }
static __attribute__((noinline)) V part100(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[211], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[232], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[233], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[234], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[235], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5); }
static __attribute__((noinline)) V part103(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[241], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[242], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[243], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[242], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[241], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[242], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[243], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[242], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[241], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9); }
static __attribute__((noinline)) V part104(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[244], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[244], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[244], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3); }
/* the script avatar-moves.js */
static void s173(void) {
dance_939 = js_fn(w164, nullptr, 0); UPS_940 = js_fn(w170, nullptr, 0); 
STAND_912 = js_objlit(KT[79], Vs({ N(0.975f), N((float)(0)), N((float)(0)), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 21);
q_913 = js_fn(w157, nullptr, 0);
M_914 = js_arr(nullptr, 0);
flip_915 = js_fn(w158, nullptr, 0);
move_916 = js_fn(w159, nullptr, 0);
both_917 = js_fn(w161, nullptr, 0);
GUARD_918 = js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.42f) }), 3) }), 2);
UP_919 = js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3), js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3) }), 2);
FISTS_920 = js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3) }), 2);
(void)b159(S(W[701]), S(W[702]), S(W[703]), part61(), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[119]), S(W[704]), S(W[703]), part62(), UNDEF);
(void)b159(S(W[705]), S(W[706]), S(W[703]), part63(), UNDEF);
(void)b159(S(W[707]), S(W[708]), S(W[703]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[89], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2), js_arr(Vs({ N(0.16f), js_objlit(KT[90], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), N(0.95f), N(0.4f) }), 4) }), 2), js_arr(Vs({ N(0.32f), js_objlit(KT[89], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2) }), 3), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[709]), S(W[710]), S(W[703]), part64(), js_objlit(KT[94], Vs({ js_arr(Vs({ N(2.6f), N((float)(4)) }), 2) }), 1));
(void)b159(S(W[712]), S(W[713]), S(W[703]), part65(), js_objlit(KT[94], Vs({ js_arr(Vs({ N(2.6f), N(4.2f) }), 2) }), 1));
LIE_921 = js_objlit(KT[99], Vs({ N(0.98f), N(0.23f), N((-0.25f)), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.55f)) }), 3) }), 6);
(void)b159(S(W[714]), S(W[715]), S(W[703]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[100], Vs({ N(0.45f), N(0.4f), N(0.12f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 5) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[92], Vs({ N(0.06f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), N(0.2f) }), 8) }), 2), js_arr(Vs({ N(1.6f), LIE_921, js_objlit(KT[101], Vs({ js_arr(Vs({ N(0.16f), N((float)(0)), N(0.1f) }), 3), N(0.8f) }), 2) }), 3), js_arr(Vs({ N(2.4f), LIE_921, js_objlit(KT[102], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3), js_arr(Vs({ N(3.8f), LIE_921, js_objlit(KT[103], Vs({ js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.7f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(5.2f), LIE_921, js_objlit(KT[102], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3) }), 7), js_objlit(KT[94], Vs({ js_arr(Vs({ N(2.4f), N(5.2f) }), 2) }), 1));
(void)b159(S(W[716]), S(W[717]), S(W[703]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[104], Vs({ N(0.5f), N(0.8f), js_arr(Vs({ N(0.5f), N(0.8f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[105], Vs({ N(0.45f), N(0.5f), N(0.12f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.4f), js_objlit(KT[106], Vs({ N(0.06f), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(2.1f), LIE_921, js_objlit(KT[107], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.7f), LIE_921, js_objlit(KT[108], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), N(0.35f), N((-0.05f)) }), 5) }), 3), js_arr(Vs({ N(5.3f), LIE_921, js_objlit(KT[107], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3) }), 6), js_objlit(KT[94], Vs({ js_arr(Vs({ N(2.1f), N(5.3f) }), 2) }), 1));
(void)b159(S(W[718]), S(W[719]), S(W[703]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[109], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.12f)), N(0.15f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[110], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.25f)), N(0.3f), N(0.9f) }), 6) }), 2) }), 2), js_objlit(KT[111], Vs({ N((float)(1)) }), 1));
DOWN_922 = js_objlit(KT[112], Vs({ N(0.6f), N(0.55f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N((-0.3f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
LAND_923 = js_objlit(KT[112], Vs({ N(0.64f), N(0.45f), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N((-0.25f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
(void)b159(S(W[721]), S(W[722]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_922 }), 2), js_arr(Vs({ N(0.44f), UP_919, js_objlit(KT[113], Vs({ N((float)(1)), N((float)(1)), N(0.6f) }), 3) }), 3), js_arr(Vs({ N(0.78f), UP_919, js_objlit(KT[114], Vs({ N(0.85f), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), N((float)(1)), N(0.6f) }), 5) }), 3), js_arr(Vs({ N(1.12f), js_objlit(KT[115], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.26f), LAND_923 }), 2), js_arr(Vs({ N(1.6f) }), 1) }), 7), UNDEF);
(void)b159(S(W[723]), S(W[724]), S(W[722]), part69(), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
TUCK_924 = js_objlit(KT[121], Vs({ N(0.52f), N(0.75f), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)), N((float)(1)) }), 9);
(void)b159(S(W[725]), S(W[726]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[122], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_922, js_objlit(KT[122], Vs({ N(0.19f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_919, js_objlit(KT[123], Vs({ N((float)(1)), N(0.2f), N((-0.05f)), N((float)(1)), N((float)(1)), N((-0.15f)) }), 6) }), 3), js_arr(Vs({ N(0.7f), TUCK_924, js_objlit(KT[124], Vs({ N(0.2f), N((-0.36f)) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_924, js_objlit(KT[124], Vs({ N(0.2f), N((-0.76f)) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[125], Vs({ N(0.2f), N((-0.97f)), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_923, js_objlit(KT[124], Vs({ N(0.2f), N((float)((-1))) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1033 = js_objlit(nullptr, nullptr, 0); js_put(t_1033, W[92], N(0.1f)); js_put(t_1033, W[700], N((float)((-1)))); js_assign(t_1033, UP_919); js_put(t_1033, W[115], N(0.5f)); t_1033; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[126], Vs({ N((float)((-1))) }), 1) }), 2) }), 9), UNDEF);
(void)b159(S(W[727]), S(W[728]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[122], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_922, js_objlit(KT[122], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_919, js_objlit(KT[127], Vs({ N((float)(1)), N(0.2f), N(0.06f), N((float)(1)), N((float)(1)) }), 5) }), 3), js_arr(Vs({ N(0.7f), TUCK_924, js_objlit(KT[124], Vs({ N(0.2f), N(0.36f) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_924, js_objlit(KT[124], Vs({ N(0.2f), N(0.76f) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[125], Vs({ N(0.2f), N(0.98f), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_923, js_objlit(KT[124], Vs({ N(0.2f), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1034 = js_objlit(nullptr, nullptr, 0); js_put(t_1034, W[92], N(0.1f)); js_put(t_1034, W[700], N((float)(1))); js_assign(t_1034, UP_919); js_put(t_1034, W[115], N(0.5f)); t_1034; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[126], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
WHEEL_925 = js_objlit(KT[128], Vs({ N((float)(1)), N(0.9f), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b159(S(W[230]), S(W[729]), S(W[722]), b161(N(2.1f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[129], Vs({ N((-0.55f)) }), 1) }), 2), js_arr(Vs({ N(0.35f), UP_919, js_objlit(KT[130], Vs({ N((-0.6f)), js_arr(Vs({ N(0.3f), N(0.12f), N((float)(0)) }), 3), N((-0.08f)) }), 3) }), 3), js_arr(Vs({ N(0.55f), WHEEL_925, js_objlit(KT[131], Vs({ N((-0.42f)), N(0.1f) }), 2) }), 3), js_arr(Vs({ N(1.35f), WHEEL_925, js_objlit(KT[131], Vs({ N(0.42f), N(0.9f) }), 2) }), 3), js_arr(Vs({ N(1.6f), UP_919, js_objlit(KT[132], Vs({ N(0.55f), N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.05f), js_objlit(KT[131], Vs({ N(0.55f), N((float)(1)) }), 2) }), 2) }), 6), js_objlit(KT[133], Vs({ N((float)(1)) }), 1)), UNDEF);
HAND_926 = js_objlit(KT[134], Vs({ N((float)(1)), N(0.98f), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), N(0.5f) }), 5);
(void)b159(S(W[245]), S(W[730]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), UP_919, js_objlit(KT[135], Vs({ N(0.1f), js_arr(Vs({ N(0.3f), N(0.1f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.95f), HAND_926, js_objlit(KT[136], Vs({ js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.1f), N(0.2f) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.4f), HAND_926, js_objlit(KT[136], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.9f), HAND_926, js_objlit(KT[137], Vs({ js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), N(0.51f) }), 3) }), 3), js_arr(Vs({ N(2.4f), HAND_926, js_objlit(KT[137], Vs({ js_arr(Vs({ N(0.05f), N(0.02f), N(0.35f) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N((-0.35f)) }), 3), N(0.49f) }), 3) }), 3), js_arr(Vs({ N(2.9f), HAND_926, js_objlit(KT[136], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.5f), UP_919, js_objlit(KT[138], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N((float)(4)), js_objlit(KT[133], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
(void)b159(S(W[731]), S(W[732]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[139], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), UP_919, js_objlit(KT[140], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.55f), js_objlit(KT[118], Vs({ N(0.8f), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), N((float)(1)), N(0.7f) }), 7) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[115], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[139], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(1.24f), UP_919, js_objlit(KT[141], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(1.48f), TUCK_924, js_objlit(KT[126], Vs({ N((-0.35f)) }), 1) }), 3), js_arr(Vs({ N(1.86f), TUCK_924, js_objlit(KT[126], Vs({ N((-0.75f)) }), 1) }), 3), js_arr(Vs({ N(2.1f), js_objlit(KT[142], Vs({ N(0.95f), N((float)((-1))), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.24f), js_objlit(KT[143], Vs({ N(0.7f), N(0.2f), N((float)((-1))), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 5) }), 2) }), 10), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[266]), S(W[733]), S(W[722]), part75(), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[734]), S(W[735]), S(W[736]), part76(), UNDEF);
TOE_927 = js_objlit(KT[149], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), N((float)(2)), js_arr(Vs({ N(0.02f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b159(S(W[737]), S(W[738]), S(W[736]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[150], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.25f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.7f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), TOE_927, js_objlit(KT[122], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(2.3f), TOE_927, js_objlit(KT[122], Vs({ N((float)(4)) }), 1) }), 3), js_arr(Vs({ N(2.7f), js_objlit(KT[151], Vs({ N(0.9f), N((float)(4)), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(3.2f), js_objlit(KT[122], Vs({ N((float)(4)) }), 1) }), 2) }), 6), UNDEF);
HORSE_928 = js_objlit(KT[152], Vs({ N(0.66f), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), N(1.6f) }), 4);
(void)b159(S(W[739]), S(W[740]), S(W[741]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FISTS_920 }), 2), js_arr(Vs({ N(0.4f), HORSE_928, FISTS_920 }), 3), js_arr(Vs({ N(0.6f), HORSE_928, js_objlit(KT[153], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.8f), HORSE_928, js_objlit(KT[154], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f) }), 4) }), 3), js_arr(Vs({ N(0.95f), HORSE_928, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(1.2f), HORSE_928, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)) }), 4) }), 3), js_arr(Vs({ N(1.55f), js_objlit(KT[150], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), N(0.6f) }), 6) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[157], Vs({ N(0.97f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.52f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.36f), N(0.05f) }), 3), N(0.6f), N(0.05f) }), 7) }), 2), js_arr(Vs({ N(2.25f), js_objlit(KT[100], Vs({ N(0.7f), N(0.25f), N(0.18f), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3) }), 5) }), 2), js_arr(Vs({ N(2.37f), js_objlit(KT[158], Vs({ N((float)(1)), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.5f) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.56f), js_objlit(KT[159], Vs({ N(0.85f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.12f), N(0.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.08f), N(0.86f), N(0.8f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N((-0.4f)) }), 3), N((-0.2f)), N(0.8f) }), 9) }), 2), js_arr(Vs({ N(2.9f), ({ V t_1035 = js_objlit(nullptr, nullptr, 0); js_put(t_1035, W[134], N(0.85f)); js_put(t_1035, W[92], N(0.15f)); js_put(t_1035, W[689], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_put(t_1035, W[105], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.25f) }), 3)); js_assign(t_1035, GUARD_918); t_1035; }) }), 2), js_arr(Vs({ N(3.1f), HORSE_928, GUARD_918, js_objlit(KT[122], Vs({ N(0.1f) }), 1) }), 4), js_arr(Vs({ N(3.7f), js_objlit(KT[80], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.2f)), N(0.55f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.2f)), N(0.55f) }), 3) }), 2) }), 2), js_arr(Vs({ N(4.1f), js_objlit(KT[160], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.25f)), N(0.5f) }), 3), N(0.4f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(4.6f) }), 1) }), 16), UNDEF);
FRONT_929 = js_objlit(KT[161], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.36f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((-0.3f)) }), 3), N(0.17f) }), 4);
(void)b159(S(W[742]), S(W[743]), S(W[741]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[162], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N(0.85f) }), 1), js_arr(Vs({ N(1.1f), FRONT_929, js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.12f), N((float)(0)), N(0.6f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.35f), FRONT_929, js_objlit(KT[163], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)), N(0.6f) }), 4) }), 3), js_arr(Vs({ N(1.6f), FRONT_929, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)) }), 3) }), 3), js_arr(Vs({ N(1.75f), FRONT_929, js_objlit(KT[163], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f), N(0.6f) }), 4) }), 3), js_arr(Vs({ N((float)(2)), FRONT_929, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f) }), 3) }), 3), js_arr(Vs({ N(2.25f), ({ V t_1036 = js_objlit(nullptr, nullptr, 0); js_put(t_1036, W[134], N(0.97f)); js_put(t_1036, W[689], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1036, W[105], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_1036, GUARD_918); js_put(t_1036, W[92], N((float)(0))); t_1036; }) }), 2), js_arr(Vs({ N(2.42f), js_objlit(KT[165], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.95f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3), N(0.8f) }), 8) }), 2), js_arr(Vs({ N(2.72f), js_objlit(KT[166], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.97f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.95f), ({ V t_1037 = js_objlit(nullptr, nullptr, 0); js_put(t_1037, W[134], N(0.97f)); js_put(t_1037, W[689], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1037, W[105], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_1037, GUARD_918); t_1037; }) }), 2), js_arr(Vs({ N(3.2f), HORSE_928, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.2f), N(0.85f), N(0.3f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.4f), HORSE_928, js_objlit(KT[168], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.8f) }), 5) }), 3), js_arr(Vs({ N(3.8f), HORSE_928, js_objlit(KT[169], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(4.2f) }), 1), js_arr(Vs({ N(4.6f), js_objlit(KT[162], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N((float)(5)) }), 1) }), 18), UNDEF);
(void)b159(S(W[744]), S(W[745]), S(W[741]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_918, js_objlit(KT[170], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.14f), GUARD_918, js_objlit(KT[171], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N(0.35f) }), 6) }), 3), js_arr(Vs({ N(0.32f), GUARD_918, js_objlit(KT[170], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.46f), GUARD_918, js_objlit(KT[172], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N((-0.5f)), N(0.4f) }), 7) }), 3), js_arr(Vs({ N(0.66f), GUARD_918, js_objlit(KT[173], Vs({ N(0.74f), N(0.1f), N((-0.12f)), N((-0.25f)), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(0.86f), GUARD_918, js_objlit(KT[173], Vs({ N(0.74f), N(0.1f), N(0.12f), N(0.25f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(1.02f), GUARD_918, js_objlit(KT[172], Vs({ N(0.95f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.1f), N(0.8f), N(0.45f) }), 3), N((-0.5f)), N(0.5f) }), 7) }), 3), js_arr(Vs({ N(1.3f), GUARD_918, js_objlit(KT[170], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3) }), 8), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[746]), S(W[747]), S(W[695]), js_mcall(b161(N((float)(1)), part81(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[174], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[748]), S(W[749]), S(W[695]), js_mcall(b161(N(0.42f), part82(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.84f), js_objlit(KT[177], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[750]), S(W[751]), S(W[695]), js_mcall(b161(N(0.4f), part83(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[179], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
RB_930 = js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b159(S(W[752]), S(W[498]), S(W[695]), js_mcall(b161(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_930, js_objlit(KT[181], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_930, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_930, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_930, js_objlit(KT[182], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_930, js_objlit(KT[182], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_930, js_objlit(KT[181], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
G1_931 = js_objlit(KT[183], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b159(S(W[753]), S(W[754]), S(W[695]), b161(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_931, js_objlit(KT[184], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_931, js_objlit(KT[185], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_931, js_objlit(KT[185], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_931, js_objlit(KT[184], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_931, js_objlit(KT[184], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_931, js_objlit(KT[185], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_931, js_objlit(KT[185], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_931, js_objlit(KT[184], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[186], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[187], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[188], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[122], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[755]), S(W[756]), S(W[695]), js_mcall(b161(N((float)(1)), part86(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[115], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[757]), S(W[758]), S(W[695]), js_mcall(b161(N(0.5f), part87(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[190], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[759]), S(W[760]), S(W[695]), js_mcall(js_mcall(b161(N(0.27f), part88(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[192], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[293], M_map, 1, Vs({ js_fn(w163, nullptr, 0) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
CRAB_932 = js_objlit(KT[193], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_933 = js_objlit(KT[194], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b159(S(W[761]), S(W[762]), S(W[695]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[115], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[195], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[115], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[196], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[197], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_932, js_objlit(KT[198], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_932, js_objlit(KT[198], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_932, js_objlit(KT[198], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_932, js_objlit(KT[198], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[199], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_933, js_objlit(KT[200], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_933, js_objlit(KT[201], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_933, js_objlit(KT[200], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_933, js_objlit(KT[202], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_933, js_objlit(KT[202], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[203], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[204], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[204], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[122], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_934 = js_objlit(KT[136], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b159(S(W[763]), S(W[764]), S(W[741]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_918, js_objlit(KT[205], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_918, js_objlit(KT[206], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[207], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[208], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[209], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_918, js_objlit(KT[170], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_918, js_objlit(KT[205], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b159(S(W[337]), S(W[765]), S(W[741]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[210], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[211], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[212], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[213], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[214], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_1040 = js_objlit(nullptr, nullptr, 0); js_put(t_1040, W[342], N(0.42f)); js_put(t_1040, W[92], N(0.2f)); js_put(t_1040, W[134], N(0.82f)); js_put(t_1040, W[689], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_1040, W[105], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_1040, GUARD_918); t_1040; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_1041 = js_objlit(nullptr, nullptr, 0); js_put(t_1041, W[342], N(0.45f)); js_put(t_1041, W[92], N(0.2f)); js_put(t_1041, W[134], N(0.7f)); js_put(t_1041, W[689], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_1041, W[105], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_1041, GUARD_918); t_1041; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[210], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[210], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b159(S(W[766]), S(W[767]), S(W[741]), js_mcall(b161(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_928, FISTS_920 }), 3), js_arr(Vs({ N(0.2f), HORSE_928, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_928, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_928, js_objlit(KT[163], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_928, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_928, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_928, FISTS_920 }), 3) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[768]), S(W[769]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_922, js_objlit(KT[215], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_919, js_objlit(KT[216], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[217], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[217], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[218], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_923, js_objlit(KT[219], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1042 = js_objlit(nullptr, nullptr, 0); js_put(t_1042, W[691], N((float)(1))); js_put(t_1042, W[342], N(0.45f)); js_assign(t_1042, UP_919); js_put(t_1042, W[115], N(0.5f)); t_1042; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[219], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[219], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b159(S(W[770]), S(W[771]), S(W[722]), part94(), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[772]), S(W[773]), S(W[722]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_922 }), 2), js_arr(Vs({ N(0.42f), UP_919, js_objlit(KT[140], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_919, js_objlit(KT[220], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[221], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_1043 = js_objlit(nullptr, nullptr, 0); js_put(t_1043, W[134], N(0.04f)); js_put(t_1043, W[689], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1043, W[105], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1043, UP_919); js_put(t_1043, W[115], N(0.5f)); t_1043; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_1044 = js_objlit(nullptr, nullptr, 0); js_put(t_1044, W[134], N(0.04f)); js_put(t_1044, W[689], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1044, W[105], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1044, UP_919); js_put(t_1044, W[115], N(0.5f)); t_1044; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[222], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b159(S(W[774]), S(W[775]), S(W[703]), part96(), js_objlit(KT[94], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b159(S(W[776]), S(W[777]), S(W[703]), part97(), js_objlit(KT[94], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b159(S(W[778]), S(W[779]), S(W[703]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_1045 = js_objlit(nullptr, nullptr, 0); js_put(t_1045, W[134], N(0.84f)); js_assign(t_1045, W2_934); js_put(t_1045, W[687], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1045, W[688], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_1045; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[227], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[228], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_1046 = js_objlit(nullptr, nullptr, 0); js_put(t_1046, W[134], N(0.84f)); js_assign(t_1046, W2_934); js_put(t_1046, W[687], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1046, W[688], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1046, W[115], N(0.5f)); t_1046; }) }), 2) }), 4), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[780]), S(W[427]), S(W[703]), part99(), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[781]), S(W[782]), S(W[703]), part100(), js_objlit(KT[111], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[507]), S(W[783]), S(W[695]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_934, js_objlit(KT[236], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_934, js_objlit(KT[237], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_934, js_objlit(KT[236], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
GTR_935 = ({ V t_1047 = js_objlit(nullptr, nullptr, 0); js_put(t_1047, W[687], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_1047, W2_934); js_put(t_1047, W[105], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_1047; });
(void)b159(S(W[784]), S(W[785]), S(W[695]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_935, js_objlit(KT[238], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_935, js_objlit(KT[238], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_935, js_objlit(KT[239], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_935, js_objlit(KT[239], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_935, js_objlit(KT[240], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_935, js_objlit(KT[239], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_935, js_objlit(KT[238], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[786]), S(W[787]), S(W[695]), part103(), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[788]), S(W[789]), S(W[695]), js_mcall(b161(N(0.9f), part104(), UNDEF), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[244], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[85], Vs({ N((float)(1)) }), 1));
FLAT_936 = js_objlit(KT[245], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b159(S(W[790]), S(W[791]), S(W[695]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_936, js_objlit(KT[246], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_936, js_objlit(KT[247], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_936, js_objlit(KT[248], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_936, js_objlit(KT[249], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_936, js_objlit(KT[246], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_936, js_objlit(KT[250], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_936, js_objlit(KT[248], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_936, js_objlit(KT[251], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_936, js_objlit(KT[246], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[252], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[129], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[129], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_937 = js_objlit(KT[253], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b159(S(W[792]), S(W[793]), S(W[695]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[139], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[254], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_937, js_objlit(KT[255], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_937, js_objlit(KT[255], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[256], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[100], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_1048 = js_objlit(nullptr, nullptr, 0); js_put(t_1048, W[92], N((float)(3))); js_put(t_1048, W[687], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1048, W[688], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1048, W[686], N((-0.14f))); js_assign(t_1048, W2_934); t_1048; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_1049 = js_objlit(nullptr, nullptr, 0); js_put(t_1049, W[92], N((float)(3))); js_put(t_1049, W[687], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1049, W[688], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1049, W[686], N((-0.14f))); js_assign(t_1049, W2_934); t_1049; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[122], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_938 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[799], js_objlit(KT[257], Vs({ STAND_912, M_914, js_fn(w171, nullptr, 0), dance_939, flip_915 }), 5), &C[595]);

}
/* mix, avatar-body.js:6 */
static float b177(float a_1115, float b_1116, float k_1117) {
return (a_1115 + ((b_1116 - a_1115) * k_1117));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b186(V av_1134) {
V b_1135 = get(av_1134, W[354], &C[596]); (void)b_1135;
V tall_1136 = get(b_1135, W[27], &C[597]); (void)tall_1136;
bool woman_1137 = eq(get(b_1135, W[352], &C[598]), N((float)(1))); (void)woman_1137;
float broad_1138 = b177(0.72f, 1.34f, num(get(b_1135, W[28], &C[599]))); (void)broad_1138;
float leg_1139 = ((float)(3) * b177(0.5f, 1.42f, num(tall_1136))); (void)leg_1139;
float torso_1140 = ((float)(2) * b177(0.74f, 1.24f, num(tall_1136))); (void)torso_1140;
float head_1141 = b177(1.08f, 1.5f, num(get(get(av_1134, W[242], &C[600]), W[26], &C[601]))); (void)head_1141;
return js_objlit(KT[258], Vs({ B(woman_1137), N(broad_1138), N(leg_1139), N(torso_1140), N(head_1141), N(mx((2.62f * b177(0.72f, 1.26f, num(tall_1136))), ((head_1141 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_1137) ? 0.68f : 0.84f) * broad_1138)), N((((woman_1137) ? 0.4f : 0.34f) * broad_1138)), N(0.24f), ((woman_1137) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_1138), N(b177(0.86f, 1.16f, num(get(b_1135, W[28], &C[602])))) }), 13);
return UNDEF;
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b180(V a_1122, V b_1123) {
return js_arr(Vs({ N((num(idx(a_1122, 0)) - num(idx(b_1123, 0)))), N((num(idx(a_1122, 1)) - num(idx(b_1123, 1)))), N((num(idx(a_1122, 2)) - num(idx(b_1123, 2)))) }), 3);
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b182(V a_1126) {
return hyp(num(idx(a_1126, 0)), num(idx(a_1126, 1)), num(idx(a_1126, 2)));
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b183(V a_1127, V or_1128) {
if (or_1128.t == T_UNDEF) or_1128 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_1129 = b182(a_1127); (void)l_1129;
return (((l_1129 < 0.00001f)) ? or_1128 : js_arr(Vs({ N((num(idx(a_1127, 0)) / l_1129)), N((num(idx(a_1127, 1)) / l_1129)), N((num(idx(a_1127, 2)) / l_1129)) }), 3));
return UNDEF;
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b179(V a_1119, V b_1120, float k_1121) {
return js_arr(Vs({ js_add(idx(a_1119, 0), (num(idx(b_1120, 0)) * k_1121)), js_add(idx(a_1119, 1), (num(idx(b_1120, 1)) * k_1121)), js_add(idx(a_1119, 2), (num(idx(b_1120, 2)) * k_1121)) }), 3);
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b181(V a_1124, V b_1125) {
return (((num(idx(a_1124, 0)) * num(idx(b_1125, 0))) + (num(idx(a_1124, 1)) * num(idx(b_1125, 1)))) + (num(idx(a_1124, 2)) * num(idx(b_1125, 2))));
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b184(V a_1130, V b_1131) {
return js_arr(Vs({ N(((num(idx(a_1130, 1)) * num(idx(b_1131, 2))) - (num(idx(a_1130, 2)) * num(idx(b_1131, 1))))), N(((num(idx(a_1130, 2)) * num(idx(b_1131, 0))) - (num(idx(a_1130, 0)) * num(idx(b_1131, 2))))), N(((num(idx(a_1130, 0)) * num(idx(b_1131, 1))) - (num(idx(a_1130, 1)) * num(idx(b_1131, 0))))) }), 3);
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b188(V a_1143, V t_1144, float l_1145, V pole_1146) {
V v_1147 = b180(t_1144, a_1143); (void)v_1147;
float d_1148 = b182(v_1147); (void)d_1148;
if (((d_1148 > (1.995f * l_1145)))) { v_1147 = b183(v_1147, UNDEF);
t_1144 = b179(a_1143, v_1147, (1.995f * l_1145));
d_1148 = (1.995f * l_1145); }
v_1147 = b183(v_1147, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_1149 = b179(pole_1146, v_1147, (-b181(pole_1146, v_1147))); (void)p_1149;
p_1149 = b183(p_1149, b183(b184(v_1147, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b179(b179(a_1143, v_1147, (d_1148 / (float)(2))), p_1149, sqrtf(mx((float)(0), ((l_1145 * l_1145) - ((d_1148 * d_1148) / (float)(4)))))), t_1144 }), 2);
return UNDEF;
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b176(float v_1112, float a_1113, float b_1114) {
return (((v_1112 < a_1113)) ? a_1113 : (((v_1112 > b_1114)) ? b_1114 : v_1112));
}
static V w176(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b176((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b190(V i_1196, V D_1197) {
return ((eq(i_1196, HEAD_1067)) ? N((num(get(D_1197, W[507], &C[646])) * 1.02f)) : ((eq(i_1196, HIP_1065)) ? N(0.42f) : ((eq(i_1196, CHEST_1066)) ? N(0.5f) : (((eq(i_1196, HL_1072)) || (eq(i_1196, HR_1073))) ? N(0.24f) : (((eq(i_1196, FL_1078)) || (eq(i_1196, FR_1079))) ? get(D_1197, W[806], &C[647]) : N((((eq(i_1196, SL_1068)) || (eq(i_1196, SR_1069))) ? 0.32f : 0.2f)))))));
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b189(V P_1150, V D_1151) {
V hip_1152 = js_arr(Vs({ N((num(get(P_1150, W[216], &C[603])) * num(get(D_1151, W[801], &C[604])))), js_add((num(get(P_1150, W[134], &C[605])) * num(get(D_1151, W[801], &C[606]))), get(D_1151, W[806], &C[607])), N((num(get(P_1150, W[699], &C[608])) * num(get(D_1151, W[801], &C[609])))) }), 3); (void)hip_1152;
float cb_1153 = cosf(num(get(P_1150, W[686], &C[610]))); (void)cb_1153;
float sb_1154 = sinf(num(get(P_1150, W[686], &C[611]))); (void)sb_1154;
float cs_1155 = cosf(num(get(P_1150, W[352], &C[612]))); (void)cs_1155;
float ss_1156 = sinf(num(get(P_1150, W[352], &C[613]))); (void)ss_1156;
V up_1157 = js_arr(Vs({ N(ss_1156), N((cs_1155 * cb_1153)), N((cs_1155 * sb_1154)) }), 3); (void)up_1157;
V r_1158 = js_arr(Vs({ N(cosf(num(get(P_1150, W[98], &C[614])))), N((float)(0)), N((-sinf(num(get(P_1150, W[98], &C[615]))))) }), 3); (void)r_1158;
r_1158 = b183(b179(r_1158, up_1157, (-b181(r_1158, up_1157))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_1159 = b184(r_1158, up_1157); (void)f_1159;
V chest_1160 = b179(hip_1152, up_1157, num(get(D_1151, W[802], &C[616]))); (void)chest_1160;
V q_1161 = js_newarr(N((float)(16))); (void)q_1161;
V t_1458 = get(P_1150, W[339], &C[617]); V nod_1162 = idx(t_1458, 0); (void)nod_1162; V tilt_1163 = idx(t_1458, 1); (void)tilt_1163; V turn_1164 = idx(t_1458, 2); (void)turn_1164;
V hu_1165 = ({ auto a_1459 = b179(up_1157, f_1159, tanf(b176(num(nod_1162), (-1.2f), 1.2f))); auto a_1460 = r_1158; auto a_1461 = tanf(b176(num(tilt_1163), (-1.2f), 1.2f)); b179(a_1459, a_1460, a_1461); }); (void)hu_1165;
hu_1165 = b183(hu_1165, UNDEF);
V hf_1166 = b179(f_1159, r_1158, tanf(b176(num(turn_1164), (-1.3f), 1.3f))); (void)hf_1166;
hf_1166 = b183(b179(hf_1166, hu_1165, (-b181(hf_1166, hu_1165))), f_1159);
setidx(q_1161, HIP_1065, hip_1152);
setidx(q_1161, CHEST_1066, chest_1160);
setidx(q_1161, HEAD_1067, b179(chest_1160, hu_1165, num(js_add(get(D_1151, W[197], &C[618]), get(D_1151, W[507], &C[619])))));
setidx(q_1161, NOSE_1080, b179(idx(q_1161, HEAD_1067), hf_1166, num(get(D_1151, W[507], &C[620]))));
{ V l_1462 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_1462.t != T_OBJ || l_1462.o->kind != K_ARR) js_bad("for of"); else for (int i_1463 = 0; i_1463 < l_1462.o->n; i_1463++) { V m_1179 = l_1462.o->v[i_1463]; (void)m_1179; { int s_1180 = (tru(m_1179) ? 1 : (-1)); (void)s_1180;
V a_1181 = (tru(m_1179) ? get(P_1150, W[688], &C[621]) : get(P_1150, W[687], &C[622])); (void)a_1181;
V g_1182 = (tru(m_1179) ? get(P_1150, W[105], &C[623]) : get(P_1150, W[689], &C[624])); (void)g_1182;
V sh_1183 = b179(b179(chest_1160, up_1157, (-0.24f)), r_1158, ((float)(s_1180) * num(get(D_1151, W[804], &C[625])))); (void)sh_1183;
V hj_1184 = b179(hip_1152, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_1180) * num(get(D_1151, W[805], &C[626])))); (void)hj_1184;
V pole_1185 = b179(b179(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1159, (-0.7f)), r_1158, ((float)(s_1180) * 0.7f)); (void)pole_1185;
({ V t_1465 = pole_1185; auto t_1466 = 1; auto t_1467 = (num(idx(t_1465, t_1466)) - 0.25f); setidx(t_1465, t_1466, val(t_1467)); (void)0; });
V t_1468 = b188(sh_1183, b179(b179(b179(sh_1183, r_1158, (((float)(s_1180) * num(idx(a_1181, 0))) * num(get(D_1151, W[803], &C[627])))), up_1157, (num(idx(a_1181, 1)) * num(get(D_1151, W[803], &C[628])))), f_1159, (num(idx(a_1181, 2)) * num(get(D_1151, W[803], &C[629])))), (num(get(D_1151, W[803], &C[630])) / (float)(2)), pole_1185); V e_1186 = idx(t_1468, 0); (void)e_1186; V h_1187 = idx(t_1468, 1); (void)h_1187;
V t_1469 = b188(hj_1184, js_arr(Vs({ N(((float)(s_1180) * ((num(idx(g_1182, 0)) * num(get(D_1151, W[801], &C[631]))) + (float)((((num(idx(g_1182, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_1182, 1)) * num(get(D_1151, W[801], &C[632]))), get(D_1151, W[806], &C[633])), N((num(idx(g_1182, 2)) * num(get(D_1151, W[801], &C[634])))) }), 3), (num(get(D_1151, W[801], &C[635])) / (float)(2)), js_arr(Vs({ N(((float)(s_1180) * num(js_add(0.22f, get(P_1150, W[690], &C[636]))))), N((float)(0)), N((float)(1)) }), 3)); V k_1188 = idx(t_1469, 0); (void)k_1188; V a2_1189 = idx(t_1469, 1); (void)a2_1189;
setidx(q_1161, js_add(SL_1068, m_1179), sh_1183);
setidx(q_1161, js_add(EL_1070, m_1179), e_1186);
setidx(q_1161, js_add(HL_1072, m_1179), h_1187);
setidx(q_1161, js_add(PL_1074, m_1179), hj_1184);
setidx(q_1161, js_add(KL_1076, m_1179), k_1188);
setidx(q_1161, js_add(FL_1078, m_1179), a2_1189); } } }
V c_1167 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_1151, W[806], &C[637]), (num(get(D_1151, W[801], &C[638])) * num(get(P_1150, W[134], &C[639])))), (0.3f * num(get(D_1151, W[802], &C[640])))), N((float)(0)) }), 3); (void)c_1167;
float ap_1168 = (num(get(P_1150, W[700], &C[641])) * TAU_1052); (void)ap_1168;
float ao_1169 = (num(get(P_1150, W[691], &C[642])) * TAU_1052); (void)ao_1169;
float ay_1170 = (num(get(P_1150, W[92], &C[643])) * TAU_1052); (void)ay_1170;
float cp_1171 = cosf(ap_1168); (void)cp_1171;
float sp_1172 = sinf(ap_1168); (void)sp_1172;
float co_1173 = cosf(ao_1169); (void)co_1173;
float so_1174 = sinf(ao_1169); (void)so_1174;
float cy_1175 = cosf(ay_1170); (void)cy_1175;
float sy_1176 = sinf(ay_1170); (void)sy_1176;
float low_1177 = 1000000000.f; (void)low_1177;
float reach_1178 = 1000000000.f; (void)reach_1178;
{ int i_1190 = 0; (void)i_1190; for (; ((i_1190 < 16)); i_1190++) { V t_1470 = idx(q_1161, i_1190); V x_1191 = idx(t_1470, 0); (void)x_1191; V y_1192 = idx(t_1470, 1); (void)y_1192; V z_1193 = idx(t_1470, 2); (void)z_1193;
y_1192 = val((num(y_1192) - num(idx(c_1167, 1))));
{ auto t_1471 = ((num(y_1192) * cp_1171) - (num(z_1193) * sp_1172)); auto t_1472 = ((num(y_1192) * sp_1172) + (num(z_1193) * cp_1171)); y_1192 = val(t_1471); z_1193 = val(t_1472); }
{ auto t_1473 = ((num(x_1191) * co_1173) + (num(y_1192) * so_1174)); auto t_1474 = (((-num(x_1191)) * so_1174) + (num(y_1192) * co_1173)); x_1191 = val(t_1473); y_1192 = val(t_1474); }
{ auto t_1475 = ((num(x_1191) * cy_1175) + (num(z_1193) * sy_1176)); auto t_1476 = (((-num(x_1191)) * sy_1176) + (num(z_1193) * cy_1175)); x_1191 = val(t_1475); z_1193 = val(t_1476); }
setidx(q_1161, i_1190, js_arr(Vs({ js_add(x_1191, ((num(get(P_1150, W[342], &C[644])) * num(get(D_1151, W[801], &C[645]))) * 1.2f)), js_add(y_1192, idx(c_1167, 1)), z_1193 }), 3));
if (((((eq(N((float)(i_1190)), HL_1072)) || (eq(N((float)(i_1190)), HR_1073))) || (eq(N((float)(i_1190)), EL_1070))) || (eq(N((float)(i_1190)), ER_1071)))) { reach_1178 = mn(reach_1178, (num(idx(idx(q_1161, i_1190), 1)) - num(b190(N((float)(i_1190)), D_1151)))); } else { if ((!eq(N((float)(i_1190)), NOSE_1080))) { low_1177 = mn(low_1177, (num(idx(idx(q_1161, i_1190), 1)) - num(b190(N((float)(i_1190)), D_1151)))); } } } }
low_1177 = mn(low_1177, b177(low_1177, reach_1178, num(get(P_1150, W[212], &C[648]))));
{ V l_1477 = js_arr(Vs({ EL_1070, ER_1071, HL_1072, HR_1073 }), 4); if (l_1477.t != T_OBJ || l_1477.o->kind != K_ARR) js_bad("for of"); else for (int i_1478 = 0; i_1478 < l_1477.o->n; i_1478++) { V i_1194 = l_1477.o->v[i_1478]; (void)i_1194; { setidx(idx(q_1161, i_1194), 1, val(mx(num(idx(idx(q_1161, i_1194), 1)), num(js_add(low_1177, b190(i_1194, D_1151)))))); } } }
{ V l_1480 = q_1161; if (l_1480.t != T_OBJ || l_1480.o->kind != K_ARR) js_bad("for of"); else for (int i_1481 = 0; i_1481 < l_1480.o->n; i_1481++) { V v_1195 = l_1480.o->v[i_1481]; (void)v_1195; { ({ V t_1483 = v_1195; auto t_1484 = 1; auto t_1485 = (num(idx(t_1483, t_1484)) - low_1177); setidx(t_1483, t_1484, val(t_1485)); (void)0; }); } } }
return q_1161;
return UNDEF;
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b193(V *E, V v_1204, V i_1205) {
return b177(num(idx(idx(E[0], E[1]), i_1205)), num(v_1204), num(E[2]));
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b192(V a_1199, V b_1200, V k_1201) {
V o_1202 = js_objlit(nullptr, nullptr, 0); (void)o_1202;
{ V l_1486 = js_keys(b_1200); for (int i_1487 = 0; i_1487 < l_1486.o->n; i_1487++) { V n_1203 = l_1486.o->v[i_1487]; (void)n_1203; { setidx(o_1202, n_1203, ((eq(S(js_typeof(idx(b_1200, n_1203))), S(W[693]))) ? N(b177(num(idx(a_1199, n_1203)), num(idx(b_1200, n_1203)), num(k_1201))) : ((({ V t_1488 = idx(b_1200, n_1203); t_1488.t == T_OBJ && t_1488.o->kind == K_ARR; })) ? js_mcall(idx(b_1200, n_1203), W[293], M_map, 1, Vs({ js_fn(w193, Vs({ a_1199, n_1203, k_1201 }), 3) })) : idx(b_1200, n_1203)))); } } }
return o_1202;
return UNDEF;
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b178(float k_1118) {
return ((k_1118 * k_1118) * ((float)(3) - ((float)(2) * k_1118)));
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b191(V q_1198) {
return (num(js_add(idx(idx(q_1198, HIP_1065), 1), idx(idx(q_1198, CHEST_1066), 1))) / (float)(2));
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b194(V M_1206, float t_1207, V D_1208, V carry_1209) {
V K_1210 = get(M_1206, W[697], &C[649]); (void)K_1210;
V end_1211 = get(idx(K_1210, (js_len(K_1210) - (float)(1))), W[249], &C[650]); (void)end_1211;
int i_1212 = 0; (void)i_1212;
while (((((float)(i_1212) < (js_len(K_1210) - (float)(2)))) && ((num(get(idx(K_1210, (i_1212 + 1)), W[249], &C[651])) <= t_1207)))) { (void)i_1212++; }
V a_1213 = idx(K_1210, i_1212); (void)a_1213;
V b_1214 = ({ auto t_1489 = idx(K_1210, (i_1212 + 1)); tru(t_1489) ? t_1489 : a_1213; }); (void)b_1214;
float k_1215 = b176(((t_1207 - num(get(a_1213, W[249], &C[652]))) / mx(0.0001f, (num(get(b_1214, W[249], &C[653])) - num(get(a_1213, W[249], &C[654]))))), (float)(0), (float)(1)); (void)k_1215;
V P_1216 = b192(a_1213, b_1214, N((tru(get(a_1213, W[692], &C[655])) ? k_1215 : b178(k_1215)))); (void)P_1216;
if ((tru(carry_1209) && (eq(get(M_1206, W[356], &C[656]), S(W[701]))))) { set(P_1216, W[688], js_arr(Vs({ js_add(idx(get(P_1216, W[688], &C[657]), 0), 0.24f), js_add(idx(get(P_1216, W[688], &C[658]), 1), 0.6f), js_add(idx(get(P_1216, W[688], &C[659]), 2), 0.42f) }), 3), &C[660]);
if (((num(carry_1209) > (float)(1)))) { set(P_1216, W[688], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[661]);
set(P_1216, W[687], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[662]); } }
V q_1217 = b189(P_1216, D_1208); (void)q_1217;
if (tru(get(a_1213, W[344], &C[663]))) { int i0_1218 = i_1212; (void)i0_1218;
int i1_1219 = (i_1212 + 1); (void)i1_1219;
while ((((i0_1218 > 0)) && tru(get(idx(K_1210, (i0_1218 - 1)), W[344], &C[664])))) { (void)i0_1218--; }
while (((((float)(i1_1219) < (js_len(K_1210) - (float)(1)))) && tru(get(idx(K_1210, i1_1219), W[344], &C[665])))) { (void)i1_1219++; }
V t0_1220 = get(idx(K_1210, i0_1218), W[249], &C[666]); (void)t0_1220;
V t1_1221 = get(idx(K_1210, i1_1219), W[249], &C[667]); (void)t1_1221;
float u_1222 = ((t_1207 - num(t0_1220)) / (num(t1_1221) - num(t0_1220))); (void)u_1222;
float y0_1223 = b191(b189(idx(K_1210, i0_1218), D_1208)); (void)y0_1223;
float y1_1224 = b191(b189(idx(K_1210, i1_1219), D_1208)); (void)y1_1224;
float y_1225 = ((b177(y0_1223, y1_1224, u_1222) + ((((float)(G_1053) / (float)(2)) * (t_1207 - num(t0_1220))) * (num(t1_1221) - t_1207))) - b191(q_1217)); (void)y_1225;
{ V l_1490 = q_1217; if (l_1490.t != T_OBJ || l_1490.o->kind != K_ARR) js_bad("for of"); else for (int i_1491 = 0; i_1491 < l_1490.o->n; i_1491++) { V v_1226 = l_1490.o->v[i_1491]; (void)v_1226; { ({ V t_1493 = v_1226; auto t_1494 = 1; auto t_1495 = js_add(idx(t_1493, t_1494), y_1225); setidx(t_1493, t_1494, t_1495); (void)0; }); } } } }
return js_objlit(KT[259], Vs({ q_1217, P_1216, B((t_1207 >= num(end_1211))) }), 3);
return UNDEF;
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b195(V D_1227) {
return js_arr(Vs({ js_arr(Vs({ HIP_1065, CHEST_1066, get(D_1227, W[802], &C[673]) }), 3), js_arr(Vs({ CHEST_1066, HEAD_1067, js_add(get(D_1227, W[197], &C[674]), get(D_1227, W[507], &C[675])) }), 3), js_arr(Vs({ HEAD_1067, NOSE_1080, get(D_1227, W[507], &C[676]) }), 3), js_arr(Vs({ SL_1068, SR_1069, N(((float)(2) * num(get(D_1227, W[804], &C[677])))) }), 3), js_arr(Vs({ CHEST_1066, SL_1068, N(hyp(0.24f, num(get(D_1227, W[804], &C[678])))) }), 3), js_arr(Vs({ CHEST_1066, SR_1069, N(hyp(0.24f, num(get(D_1227, W[804], &C[679])))) }), 3), js_arr(Vs({ PL_1074, PR_1075, N(((float)(2) * num(get(D_1227, W[805], &C[680])))) }), 3), js_arr(Vs({ HIP_1065, PL_1074, get(D_1227, W[805], &C[681]) }), 3), js_arr(Vs({ HIP_1065, PR_1075, get(D_1227, W[805], &C[682]) }), 3), js_arr(Vs({ CHEST_1066, PL_1074, N(hyp(num(get(D_1227, W[802], &C[683])), num(get(D_1227, W[805], &C[684])))) }), 3), js_arr(Vs({ CHEST_1066, PR_1075, N(hyp(num(get(D_1227, W[802], &C[685])), num(get(D_1227, W[805], &C[686])))) }), 3), js_arr(Vs({ HIP_1065, SL_1068, N(hyp((num(get(D_1227, W[802], &C[687])) - 0.24f), num(get(D_1227, W[804], &C[688])))) }), 3), js_arr(Vs({ HIP_1065, SR_1069, N(hyp((num(get(D_1227, W[802], &C[689])) - 0.24f), num(get(D_1227, W[804], &C[690])))) }), 3), js_arr(Vs({ SL_1068, EL_1070, N((num(get(D_1227, W[803], &C[691])) / (float)(2))) }), 3), js_arr(Vs({ SR_1069, ER_1071, N((num(get(D_1227, W[803], &C[692])) / (float)(2))) }), 3), js_arr(Vs({ EL_1070, HL_1072, N((num(get(D_1227, W[803], &C[693])) / (float)(2))) }), 3), js_arr(Vs({ ER_1071, HR_1073, N((num(get(D_1227, W[803], &C[694])) / (float)(2))) }), 3), js_arr(Vs({ PL_1074, KL_1076, N((num(get(D_1227, W[801], &C[695])) / (float)(2))) }), 3), js_arr(Vs({ PR_1075, KR_1077, N((num(get(D_1227, W[801], &C[696])) / (float)(2))) }), 3), js_arr(Vs({ KL_1076, FL_1078, N((num(get(D_1227, W[801], &C[697])) / (float)(2))) }), 3), js_arr(Vs({ KR_1077, FR_1079, N((num(get(D_1227, W[801], &C[698])) / (float)(2))) }), 3), js_arr(Vs({ SL_1068, HEAD_1067, N(hyp(num(js_add(js_add(get(D_1227, W[197], &C[699]), get(D_1227, W[507], &C[700])), 0.24f)), num(get(D_1227, W[804], &C[701])))) }), 3), js_arr(Vs({ SR_1069, HEAD_1067, N(hyp(num(js_add(js_add(get(D_1227, W[197], &C[702]), get(D_1227, W[507], &C[703])), 0.24f)), num(get(D_1227, W[804], &C[704])))) }), 3), js_arr(Vs({ CHEST_1066, NOSE_1080, N(hyp(num(js_add(get(D_1227, W[197], &C[705]), get(D_1227, W[507], &C[706]))), num(get(D_1227, W[507], &C[707])))) }), 3) }), 24);
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b196(V D_1228) {
return js_arr(Vs({ js_arr(Vs({ HL_1072, SL_1068, N(0.5f) }), 3), js_arr(Vs({ HR_1073, SR_1069, N(0.5f) }), 3), js_arr(Vs({ FL_1078, PL_1074, N((num(get(D_1228, W[801], &C[710])) * 0.8f)) }), 3), js_arr(Vs({ FR_1079, PR_1075, N((num(get(D_1228, W[801], &C[711])) * 0.8f)) }), 3), js_arr(Vs({ KL_1076, KR_1077, N(0.3f) }), 3), js_arr(Vs({ HEAD_1067, HIP_1065, N(((num(get(D_1228, W[802], &C[712])) * 0.9f) + (num(get(D_1228, W[507], &C[713])) * 0.5f))) }), 3), js_arr(Vs({ KL_1076, CHEST_1066, N((num(get(D_1228, W[802], &C[714])) * 1.1f)) }), 3), js_arr(Vs({ KR_1077, CHEST_1066, N((num(get(D_1228, W[802], &C[715])) * 1.1f)) }), 3), js_arr(Vs({ HL_1072, HEAD_1067, js_add(get(D_1228, W[507], &C[716]), 0.2f) }), 3), js_arr(Vs({ HR_1073, HEAD_1067, js_add(get(D_1228, W[507], &C[717]), 0.2f) }), 3), js_arr(Vs({ NOSE_1080, HIP_1065, N((num(get(D_1228, W[802], &C[718])) * 0.7f)) }), 3) }), 11);
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b198(V *E, V a_1231) {
V D_1232 = get(E[0], W[813], &C[668]); (void)D_1232;
set(E[0], W[812], a_1231, &C[669]);
set(E[0], W[813], b186(a_1231), &C[670]);
if ((tru(get(E[0], W[809], &C[671])) && (!eq(js_json(D_1232), js_json(get(E[0], W[813], &C[672])))))) { set(E[0], W[823], b195(get(E[0], W[813], &C[708])), &C[709]);
set(E[0], W[30], b196(get(E[0], W[813], &C[719])), &C[720]); }
(void)js_mcall(E[0], W[824], M_none, 0, nullptr);
return UNDEF;
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b200(V v_1235) {
return ({ V t_1496 = js_arr(nullptr, 0); js_push_all(t_1496, v_1235); t_1496; });
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b199(V *E, V M_1233, V then_1234) {
set(E[0], W[341], (tru(get(E[0], W[809], &C[722])) ? js_mcall(get(E[0], W[809], &C[723]), W[293], M_map, 1, Vs({ js_fn(w200, nullptr, 0) })) : NUL_()), &C[724]);
set(E[0], W[815], val((tru(get(E[0], W[341], &C[725])) ? 0 : 1)), &C[726]);
set(E[0], W[45], M_1233, &C[727]);
set(E[0], W[249], val(0), &C[728]);
set(E[0], W[819], ({ auto t_1497 = then_1234; tru(t_1497) ? t_1497 : NUL_(); }), &C[729]);
if ((tru(get(E[0], W[720], &C[730])) && !tru(get(E[0], W[814], &C[731])))) { set(E[0], W[725], ({ auto t_1498 = get(E[0], W[725], &C[732]); tru(t_1498) ? t_1498 : N(0.001f); }), &C[733]); }
return UNDEF;
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b202(V *E, V s_1239, V i_1240) {
V o_1241 = idx(E[0], i_1240); (void)o_1241;
V keep_1242 = ({ auto t_1499 = ({ auto t_1500 = o_1241; tru(t_1500) ? B(eq(get(o_1241, W[339], &C[741]), get(s_1239, W[339], &C[742]))) : t_1500; }); tru(t_1499) ? B(eq(get(o_1241, W[183], &C[743]), get(s_1239, W[183], &C[744]))) : t_1499; }); (void)keep_1242;
return ({ V t_1501 = js_objlit(nullptr, nullptr, 0); js_assign(t_1501, s_1239); js_put(t_1501, W[700], (tru(keep_1242) ? get(o_1241, W[700], &C[745]) : NUL_())); js_put(t_1501, W[828], (tru(keep_1242) ? get(o_1241, W[828], &C[746]) : NUL_())); t_1501; });
return UNDEF;
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b203(V s_1243) {
return !tru(get(s_1243, W[700], &C[756]));
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:107 */
static V b216(V r_1306, V u_1307, V or_1308) {
u_1307 = b183(u_1307, UNDEF);
r_1306 = b183(b179(r_1306, u_1307, (-b181(r_1306, u_1307))), or_1308);
return js_objlit(KT[263], Vs({ r_1306, u_1307, b184(r_1306, u_1307) }), 3);
return UNDEF;
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:106 */
static V b215(V q_1301, V D_1302) {
V fr_1303 = js_fn(w216, nullptr, 0); (void)fr_1303;
V hu_1304 = b183(b180(idx(q_1301, HEAD_1067), idx(q_1301, CHEST_1066)), UNDEF); (void)hu_1304;
V hf_1305 = b183(({ auto a_1505 = b180(idx(q_1301, NOSE_1080), idx(q_1301, HEAD_1067)); auto a_1506 = hu_1304; auto a_1507 = (-b181(b180(idx(q_1301, NOSE_1080), idx(q_1301, HEAD_1067)), hu_1304)); b179(a_1505, a_1506, a_1507); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_1305;
return js_objlit(KT[265], Vs({ js_objlit(KT[264], Vs({ b184(hu_1304, hf_1305), hu_1304, hf_1305, idx(q_1301, HEAD_1067) }), 4), ({ V t_1508 = js_objlit(nullptr, nullptr, 0); js_assign(t_1508, js_call(fr_1303, 3, Vs({ b180(idx(q_1301, SR_1069), idx(q_1301, SL_1068)), b180(idx(q_1301, CHEST_1066), idx(q_1301, HIP_1065)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1508, W[353], idx(q_1301, CHEST_1066)); t_1508; }), ({ V t_1509 = js_objlit(nullptr, nullptr, 0); js_assign(t_1509, js_call(fr_1303, 3, Vs({ b180(idx(q_1301, SR_1069), idx(q_1301, SL_1068)), b180(idx(q_1301, CHEST_1066), idx(q_1301, HIP_1065)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1509, W[353], idx(q_1301, HR_1073)); t_1509; }), ({ V t_1510 = js_objlit(nullptr, nullptr, 0); js_assign(t_1510, js_call(fr_1303, 3, Vs({ b180(idx(q_1301, PR_1075), idx(q_1301, PL_1074)), b180(idx(q_1301, CHEST_1066), idx(q_1301, HIP_1065)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1510, W[353], idx(q_1301, HIP_1065)); t_1510; }) }), 4);
return UNDEF;
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-body.js:115 */
static V b219(V a_1315, V F_1316, float x_1317, float y_1318, float z_1319, float k_1320) {
V c_1321 = get(F_1316, W[353], &C[770]); (void)c_1321;
V r_1322 = get(F_1316, W[105], &C[771]); (void)r_1322;
V u_1323 = get(F_1316, W[828], &C[772]); (void)u_1323;
V f_1324 = get(F_1316, W[830], &C[773]); (void)f_1324;
{ int j_1325 = 0; (void)j_1325; for (; ((j_1325 < 3)); j_1325++) { setidx(a_1315, j_1325, js_add(idx(c_1321, j_1325), ((((num(idx(r_1322, j_1325)) * x_1317) + (num(idx(u_1323, j_1325)) * y_1318)) + (num(idx(f_1324, j_1325)) * z_1319)) * k_1320))); } }
return a_1315;
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN))); }
/* out, avatar-body.js:110 */
static V b217(V F_1309, V v_1310, float k_1311) {
return js_arr(Vs({ js_add(idx(get(F_1309, W[353], &C[779]), 0), ((((num(idx(get(F_1309, W[105], &C[780]), 0)) * num(idx(v_1310, 0))) + (num(idx(get(F_1309, W[828], &C[781]), 0)) * num(idx(v_1310, 1)))) + (num(idx(get(F_1309, W[830], &C[782]), 0)) * num(idx(v_1310, 2)))) * k_1311)), js_add(idx(get(F_1309, W[353], &C[783]), 1), ((((num(idx(get(F_1309, W[105], &C[784]), 1)) * num(idx(v_1310, 0))) + (num(idx(get(F_1309, W[828], &C[785]), 1)) * num(idx(v_1310, 1)))) + (num(idx(get(F_1309, W[830], &C[786]), 1)) * num(idx(v_1310, 2)))) * k_1311)), js_add(idx(get(F_1309, W[353], &C[787]), 2), ((((num(idx(get(F_1309, W[105], &C[788]), 2)) * num(idx(v_1310, 0))) + (num(idx(get(F_1309, W[828], &C[789]), 2)) * num(idx(v_1310, 1)))) + (num(idx(get(F_1309, W[830], &C[790]), 2)) * num(idx(v_1310, 2)))) * k_1311)) }), 3);
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* copy, avatar-body.js:115 */
static V b220(V a_1326, V b_1327) {
{ int j_1328 = 0; (void)j_1328; for (; ((j_1328 < 3)); j_1328++) { setidx(a_1326, j_1328, idx(b_1327, j_1328)); } }
return UNDEF;
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* speeds, avatar-body.js:116 */
static V b221(V u_1329, V a_1330, V was_1331, V most_1332) {
{ int j_1333 = 0; (void)j_1333; for (; ((j_1333 < 3)); j_1333++) { setidx(u_1329, j_1333, val(b176(((num(idx(a_1330, j_1333)) - num(idx(was_1331, j_1333))) / DT_1054), (-num(most_1332)), num(most_1332)))); } }
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* balloon, avatar-body.js:117 */
static V b222(V s_1334) {
V e_1335 = idx(get(s_1334, W[700], &C[799]), get(s_1334, W[339], &C[800])); (void)e_1335;
V u_1336 = idx(get(s_1334, W[828], &C[801]), get(s_1334, W[339], &C[802])); (void)u_1336;
float most_1337 = (num(get(s_1334, W[339], &C[803])) * num(get(s_1334, W[174], &C[804]))); (void)most_1337;
(void)b220(WAS_1103, e_1335);
({ V t_1516 = u_1336; auto t_1517 = 1; auto t_1518 = js_add(idx(t_1516, t_1517), (((float)(G_1053) * num(get(s_1334, W[212], &C[805]))) * DT_1054)); setidx(t_1516, t_1517, t_1518); (void)0; });
{ int j_1340 = 0; (void)j_1340; for (; ((j_1340 < 3)); j_1340++) { ({ V t_1519 = u_1336; auto t_1520 = j_1340; auto t_1521 = (num(idx(t_1519, t_1520)) * ((float)(1) - (num(get(s_1334, W[832], &C[806])) * DT_1054))); setidx(t_1519, t_1520, val(t_1521)); (void)0; });
({ V t_1522 = e_1335; auto t_1523 = j_1340; auto t_1524 = js_add(idx(t_1522, t_1523), (num(idx(u_1336, j_1340)) * DT_1054)); setidx(t_1522, t_1523, t_1524); (void)0; }); } }
float l_1338 = ({ auto t_1525 = hyp((num(idx(e_1335, 0)) - num(idx(ROOT_1100, 0))), (num(idx(e_1335, 1)) - num(idx(ROOT_1100, 1))), (num(idx(e_1335, 2)) - num(idx(ROOT_1100, 2)))); tru(t_1525) ? t_1525 : 0.00001f; }); (void)l_1338;
if (((l_1338 > most_1337))) { { int j_1341 = 0; (void)j_1341; for (; ((j_1341 < 3)); j_1341++) { setidx(e_1335, j_1341, js_add(idx(ROOT_1100, j_1341), (((num(idx(e_1335, j_1341)) - num(idx(ROOT_1100, j_1341))) / l_1338) * most_1337))); } } }
if (((num(idx(e_1335, 1)) < (float)(1)))) { setidx(e_1335, 1, val(1)); }
(void)b221(u_1336, e_1335, WAS_1103, N((float)(14)));
float slack_1339 = (mx((float)(0), (most_1337 - l_1338)) * 0.5f); (void)slack_1339;
(void)b220(idx(get(s_1334, W[700], &C[807]), 0), ROOT_1100);
{ int i_1342 = 1; (void)i_1342; for (; (((float)(i_1342) < num(get(s_1334, W[339], &C[808])))); i_1342++) { float k_1343 = ((float)(i_1342) / num(get(s_1334, W[339], &C[809]))); (void)k_1343;
V a_1344 = idx(get(s_1334, W[700], &C[810]), i_1342); (void)a_1344;
{ int j_1345 = 0; (void)j_1345; for (; ((j_1345 < 3)); j_1345++) { setidx(a_1344, j_1345, val(b177(num(idx(ROOT_1100, j_1345)), num(idx(e_1335, j_1345)), k_1343))); } }
({ V t_1526 = a_1344; auto t_1527 = 1; auto t_1528 = (num(idx(t_1526, t_1527)) - ((((slack_1339 * (float)(4)) * k_1343) * ((float)(1) - k_1343)) * 0.6f)); setidx(t_1526, t_1527, val(t_1528)); (void)0; }); } }
return UNDEF;
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:123 */
static V b224() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224()); }
/* string, avatar-body.js:122 */
static V b223(V s_1346, V f_1347, V F_1348, V D_1349) {
V p_1350 = get(s_1346, W[700], &C[811]); (void)p_1350;
V n_1351 = get(s_1346, W[339], &C[812]); (void)n_1351;
V step_1352 = get(s_1346, W[174], &C[813]); (void)step_1352;
float slow_1353 = ((float)(1) - (num(get(s_1346, W[832], &C[814])) * DT_1054)); (void)slow_1353;
V stiff_1354 = ({ auto t_1529 = get(s_1346, W[833], &C[815]); tru(t_1529) ? t_1529 : N((float)(0)); }); (void)stiff_1354;
int front_1355 = (tru(get(s_1346, W[727], &C[816])) ? 1 : 0); (void)front_1355;
if (!tru(get(s_1346, W[834], &C[817]))) { set(s_1346, W[834], js_mcall(p_1350, W[293], M_map, 1, Vs({ js_fn(w224, nullptr, 0) })), &C[818]); }
V old_1356 = get(s_1346, W[834], &C[819]); (void)old_1356;
{ int i_1369 = 0; (void)i_1369; for (; (((float)(i_1369) <= num(n_1351))); i_1369++) { (void)b220(idx(old_1356, i_1369), idx(p_1350, i_1369)); } }
(void)b220(idx(p_1350, 0), ROOT_1100);
if (tru(stiff_1354)) { V w_1370 = get(s_1346, W[831], &C[820]); (void)w_1370;
V c_1371 = get(f_1347, W[353], &C[821]); (void)c_1371;
(void)b219(WAY_1101, f_1347, num(idx(w_1370, 0)), num(idx(w_1370, 1)), num(idx(w_1370, 2)), (float)(1));
{ int j_1372 = 0; (void)j_1372; for (; ((j_1372 < 3)); j_1372++) { ({ V t_1530 = WAY_1101; auto t_1531 = j_1372; auto t_1532 = (num(idx(t_1530, t_1531)) - num(idx(c_1371, j_1372))); setidx(t_1530, t_1531, val(t_1532)); (void)0; }); } } }
{ int i_1373 = 1; (void)i_1373; for (; (((float)(i_1373) <= num(n_1351))); i_1373++) { V a_1374 = idx(p_1350, i_1373); (void)a_1374;
V b_1375 = idx(p_1350, (i_1373 - 1)); (void)b_1375;
V u_1376 = idx(get(s_1346, W[828], &C[822]), i_1373); (void)u_1376;
({ V t_1533 = u_1376; auto t_1534 = 1; auto t_1535 = (num(idx(t_1533, t_1534)) - (((float)(G_1053) * 0.8f) * DT_1054)); setidx(t_1533, t_1534, val(t_1535)); (void)0; });
{ int j_1377 = 0; (void)j_1377; for (; ((j_1377 < 3)); j_1377++) { ({ V t_1536 = u_1376; auto t_1537 = j_1377; auto t_1538 = (num(idx(t_1536, t_1537)) * slow_1353); setidx(t_1536, t_1537, val(t_1538)); (void)0; });
({ V t_1539 = a_1374; auto t_1540 = j_1377; auto t_1541 = js_add(idx(t_1539, t_1540), (num(idx(u_1376, j_1377)) * DT_1054)); setidx(t_1539, t_1540, t_1541); (void)0; }); } }
if (tru(stiff_1354)) { V x_1378 = idx(WAY_1101, 0); (void)x_1378;
V y_1379 = idx(WAY_1101, 1); (void)y_1379;
V z_1380 = idx(WAY_1101, 2); (void)z_1380;
if (((i_1373 > 1))) { V c_1382 = idx(p_1350, (i_1373 - 2)); (void)c_1382;
x_1378 = val(((num(idx(b_1375, 0)) - num(idx(c_1382, 0))) + (num(x_1378) * 0.3f)));
y_1379 = val(((num(idx(b_1375, 1)) - num(idx(c_1382, 1))) + (num(y_1379) * 0.3f)));
z_1380 = val(((num(idx(b_1375, 2)) - num(idx(c_1382, 2))) + (num(z_1380) * 0.3f))); }
float l_1381 = hyp(num(x_1378), num(y_1379), num(z_1380)); (void)l_1381;
if (((l_1381 < 0.00001f))) { x_1378 = val(0);
y_1379 = val(1);
z_1380 = val(0); } else { x_1378 = val((num(x_1378) / l_1381));
y_1379 = val((num(y_1379) / l_1381));
z_1380 = val((num(z_1380) / l_1381)); }
({ V t_1542 = a_1374; auto t_1543 = 0; auto t_1544 = js_add(idx(t_1542, t_1543), ((num(js_add(idx(b_1375, 0), (num(x_1378) * num(step_1352)))) - num(idx(a_1374, 0))) * num(stiff_1354))); setidx(t_1542, t_1543, t_1544); (void)0; });
({ V t_1545 = a_1374; auto t_1546 = 1; auto t_1547 = js_add(idx(t_1545, t_1546), ((num(js_add(idx(b_1375, 1), (num(y_1379) * num(step_1352)))) - num(idx(a_1374, 1))) * num(stiff_1354))); setidx(t_1545, t_1546, t_1547); (void)0; });
({ V t_1548 = a_1374; auto t_1549 = 2; auto t_1550 = js_add(idx(t_1548, t_1549), ((num(js_add(idx(b_1375, 2), (num(z_1380) * num(step_1352)))) - num(idx(a_1374, 2))) * num(stiff_1354))); setidx(t_1548, t_1549, t_1550); (void)0; }); } } }
V hc_1357 = get(get(F_1348, W[507], &C[823]), W[353], &C[824]); (void)hc_1357;
V cc_1358 = get(get(F_1348, W[603], &C[825]), W[353], &C[826]); (void)cc_1358;
V cu_1359 = get(get(F_1348, W[603], &C[827]), W[828], &C[828]); (void)cu_1359;
V cf_1360 = get(get(F_1348, W[603], &C[829]), W[830], &C[830]); (void)cf_1360;
V cr_1361 = get(get(F_1348, W[603], &C[831]), W[105], &C[832]); (void)cr_1361;
float hx_1362 = (num(idx(hc_1357, 0)) * (float)(1)); (void)hx_1362;
float hy_1363 = (num(idx(hc_1357, 1)) * (float)(1)); (void)hy_1363;
float hz_1364 = (num(idx(hc_1357, 2)) * (float)(1)); (void)hz_1364;
float r_1365 = (num(get(D_1349, W[507], &C[833])) * (tru(front_1355) ? 0.98f : 1.04f)); (void)r_1365;
V wide_1366 = js_add(get(D_1349, W[804], &C[834]), 0.15f); (void)wide_1366;
float deep0_1367 = (0.55f * num(get(D_1349, W[807], &C[835]))); (void)deep0_1367;
float foot_1368 = ((-num(get(D_1349, W[802], &C[836]))) - 0.4f); (void)foot_1368;
{ int m_1383 = 2; (void)m_1383; for (; tru(m_1383--); ) { { int i_1384 = 1; (void)i_1384; for (; (((float)(i_1384) <= num(n_1351))); i_1384++) { V a_1385 = idx(p_1350, i_1384); (void)a_1385;
V b_1386 = idx(p_1350, (i_1384 - 1)); (void)b_1386;
float bx_1387 = (num(idx(b_1386, 0)) * (float)(1)); (void)bx_1387;
float by_1388 = (num(idx(b_1386, 1)) * (float)(1)); (void)by_1388;
float bz_1389 = (num(idx(b_1386, 2)) * (float)(1)); (void)bz_1389;
float x_1390 = (num(idx(a_1385, 0)) - bx_1387); (void)x_1390;
float y_1391 = (num(idx(a_1385, 1)) - by_1388); (void)y_1391;
float z_1392 = (num(idx(a_1385, 2)) - bz_1389); (void)z_1392;
float k_1393 = (num(step_1352) / ({ auto t_1551 = hyp(x_1390, y_1391, z_1392); tru(t_1551) ? t_1551 : 0.00001f; })); (void)k_1393;
x_1390 = (bx_1387 + (x_1390 * k_1393));
y_1391 = (by_1388 + (y_1391 * k_1393));
z_1392 = (bz_1389 + (z_1392 * k_1393));
float dx_1394 = (x_1390 - hx_1362); (void)dx_1394;
float dy_1395 = (y_1391 - hy_1363); (void)dy_1395;
float dz_1396 = (z_1392 - hz_1364); (void)dz_1396;
float l_1397 = hyp(dx_1394, dy_1395, dz_1396); (void)l_1397;
if (((l_1397 < r_1365))) { k_1393 = (r_1365 / ({ auto t_1552 = l_1397; tru(t_1552) ? t_1552 : 0.00001f; }));
x_1390 = (hx_1362 + (dx_1394 * k_1393));
y_1391 = (hy_1363 + (dy_1395 * k_1393));
z_1392 = (hz_1364 + (dz_1396 * k_1393)); }
float ex_1398 = (x_1390 - num(idx(cc_1358, 0))); (void)ex_1398;
float ey_1399 = (y_1391 - num(idx(cc_1358, 1))); (void)ey_1399;
float ez_1400 = (z_1392 - num(idx(cc_1358, 2))); (void)ez_1400;
float up_1401 = (((ex_1398 * num(idx(cu_1359, 0))) + (ey_1399 * num(idx(cu_1359, 1)))) + (ez_1400 * num(idx(cu_1359, 2)))); (void)up_1401;
if ((((up_1401 < 0.1f)) && ((up_1401 > foot_1368)))) { float o_1402 = (((ex_1398 * num(idx(cf_1360, 0))) + (ey_1399 * num(idx(cf_1360, 1)))) + (ez_1400 * num(idx(cf_1360, 2)))); (void)o_1402;
float t_1403 = ((((ex_1398 * num(idx(cr_1361, 0))) + (ey_1399 * num(idx(cr_1361, 1)))) + (ez_1400 * num(idx(cr_1361, 2)))) / num(wide_1366)); (void)t_1403;
float d_1404 = (deep0_1367 * sqrtf(mx((float)(0), ((float)(1) - (t_1403 * t_1403))))); (void)d_1404;
float g_1405 = (tru(front_1355) ? mx((float)(0), (d_1404 - o_1402)) : mn((float)(0), ((-d_1404) - o_1402))); (void)g_1405;
x_1390 += (num(idx(cf_1360, 0)) * g_1405);
y_1391 += (num(idx(cf_1360, 1)) * g_1405);
z_1392 += (num(idx(cf_1360, 2)) * g_1405); }
setidx(a_1385, 0, val(x_1390));
setidx(a_1385, 1, val((((y_1391 < 0.08f)) ? 0.08f : y_1391)));
setidx(a_1385, 2, val(z_1392)); } } } }
{ int i_1406 = 1; (void)i_1406; for (; (((float)(i_1406) <= num(n_1351))); i_1406++) { (void)b221(idx(get(s_1346, W[828], &C[837]), i_1406), idx(p_1350, i_1406), idx(old_1356, i_1406), N((float)(40))); } }
return UNDEF;
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* skirt, avatar-body.js:143 */
static V b225(V H_1407, V f_1408, V q_1409) {
int N_1410 = 8; (void)N_1410;
V c_1411 = get(f_1408, W[353], &C[839]); (void)c_1411;
float l_1412 = hyp((num(get(H_1407, W[211], &C[840])) - num(get(H_1407, W[835], &C[841]))), num(js_add(get(H_1407, W[40], &C[842]), get(H_1407, W[175], &C[843])))); (void)l_1412;
if (!tru(get(H_1407, W[700], &C[844]))) { set(H_1407, W[700], js_arr(nullptr, 0), &C[845]);
set(H_1407, W[828], js_arr(nullptr, 0), &C[846]);
{ int i_1413 = 0; (void)i_1413; for (; ((i_1413 < N_1410)); i_1413++) { float a_1414 = (((float)(i_1413) / (float)(N_1410)) * TAU_1052); (void)a_1414;
(void)js_mcall(get(H_1407, W[700], &C[847]), W[266], M_push, 1, Vs({ b219(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1408, (cosf(a_1414) * num(get(H_1407, W[211], &C[848]))), (-num(get(H_1407, W[40], &C[849]))), (sinf(a_1414) * num(get(H_1407, W[211], &C[850]))), (float)(1)) }));
(void)js_mcall(get(H_1407, W[828], &C[851]), W[266], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (!tru(get(H_1407, W[311], &C[852]))) { set(H_1407, W[311], js_arr(nullptr, 0), &C[853]);
{ int i_1415 = 0; (void)i_1415; for (; ((i_1415 < N_1410)); i_1415++) { (void)js_mcall(get(H_1407, W[311], &C[854]), W[266], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
{ int i_1416 = 0; (void)i_1416; for (; ((i_1416 < N_1410)); i_1416++) { float ca_1417 = cosf((((float)(i_1416) / (float)(N_1410)) * TAU_1052)); (void)ca_1417;
float sa_1418 = sinf((((float)(i_1416) / (float)(N_1410)) * TAU_1052)); (void)sa_1418;
V w_1419 = b219(idx(get(H_1407, W[311], &C[855]), i_1416), f_1408, (ca_1417 * num(get(H_1407, W[835], &C[856]))), num(get(H_1407, W[175], &C[857])), ((sa_1418 * num(get(H_1407, W[835], &C[858]))) * 0.8f), (float)(1)); (void)w_1419;
V p_1420 = idx(get(H_1407, W[700], &C[859]), i_1416); (void)p_1420;
V u_1421 = idx(get(H_1407, W[828], &C[860]), i_1416); (void)u_1421;
(void)b219(IDEAL_1102, f_1408, (ca_1417 * num(get(H_1407, W[211], &C[861]))), (-num(get(H_1407, W[40], &C[862]))), ((sa_1418 * num(get(H_1407, W[211], &C[863]))) * 0.85f), (float)(1));
(void)b220(WAS_1103, p_1420);
({ V t_1553 = u_1421; auto t_1554 = 1; auto t_1555 = (num(idx(t_1553, t_1554)) - (((float)(G_1053) * 0.5f) * DT_1054)); setidx(t_1553, t_1554, val(t_1555)); (void)0; });
{ int j_1424 = 0; (void)j_1424; for (; ((j_1424 < 3)); j_1424++) { ({ V t_1556 = u_1421; auto t_1557 = j_1424; auto t_1558 = js_add(idx(t_1556, t_1557), (((num(idx(IDEAL_1102, j_1424)) - num(idx(p_1420, j_1424))) * (float)(110)) * DT_1054)); setidx(t_1556, t_1557, t_1558); (void)0; });
({ V t_1559 = u_1421; auto t_1560 = j_1424; auto t_1561 = (num(idx(t_1559, t_1560)) * ((float)(1) - ((float)(7) * DT_1054))); setidx(t_1559, t_1560, val(t_1561)); (void)0; });
({ V t_1562 = p_1420; auto t_1563 = j_1424; auto t_1564 = js_add(idx(t_1562, t_1563), (num(idx(u_1421, j_1424)) * DT_1054)); setidx(t_1562, t_1563, t_1564); (void)0; }); } }
{ int m_1425 = 0; (void)m_1425; for (; ((m_1425 < 4)); m_1425++) { V a_1426 = idx(q_1409, (((m_1425 < 2)) ? KL_1076 : KR_1077)); (void)a_1426;
V b_1427 = idx(q_1409, (((m_1425 < 2)) ? FL_1078 : FR_1079)); (void)b_1427;
{ int j_1432 = 0; (void)j_1432; for (; ((j_1432 < 3)); j_1432++) { setidx(SPOT_1104, j_1432, val((tru((m_1425 % 2)) ? (num(js_add(idx(a_1426, j_1432), idx(b_1427, j_1432))) / (float)(2)) : (num(idx(a_1426, j_1432)) * (float)(1))))); } }
float x_1428 = (num(idx(p_1420, 0)) - num(idx(SPOT_1104, 0))); (void)x_1428;
float y_1429 = (num(idx(p_1420, 1)) - num(idx(SPOT_1104, 1))); (void)y_1429;
float z_1430 = (num(idx(p_1420, 2)) - num(idx(SPOT_1104, 2))); (void)z_1430;
float d_1431 = hyp(x_1428, y_1429, z_1430); (void)d_1431;
if (((d_1431 < 0.5f))) { if (((d_1431 < 0.00001f))) { setidx(p_1420, 1, js_add(idx(SPOT_1104, 1), 0.5f)); } else { setidx(p_1420, 0, js_add(idx(SPOT_1104, 0), ((x_1428 / d_1431) * 0.5f)));
setidx(p_1420, 1, js_add(idx(SPOT_1104, 1), ((y_1429 / d_1431) * 0.5f)));
setidx(p_1420, 2, js_add(idx(SPOT_1104, 2), ((z_1430 / d_1431) * 0.5f))); } } } }
float e_1422 = ({ auto t_1565 = hyp((num(idx(p_1420, 0)) - num(idx(w_1419, 0))), (num(idx(p_1420, 1)) - num(idx(w_1419, 1))), (num(idx(p_1420, 2)) - num(idx(w_1419, 2)))); tru(t_1565) ? t_1565 : 0.00001f; }); (void)e_1422;
float k_1423 = (b176(e_1422, (l_1412 * 0.8f), (l_1412 * 1.02f)) / e_1422); (void)k_1423;
{ int j_1433 = 0; (void)j_1433; for (; ((j_1433 < 3)); j_1433++) { setidx(p_1420, j_1433, js_add(idx(w_1419, j_1433), ((num(idx(p_1420, j_1433)) - num(idx(w_1419, j_1433))) * k_1423))); } }
if (((num(idx(p_1420, 1)) < 0.1f))) { setidx(p_1420, 1, val(0.1f)); }
(void)b221(u_1421, p_1420, WAS_1103, N((float)(40))); } }
return UNDEF;
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hangs, avatar-body.js:156 */
static V b226(V B_1434, V G0_1435) {
if ((!tru(js_len(get(B_1434, W[816], &C[762]))) && !tru(get(B_1434, W[817], &C[763])))) { return UNDEF; }
V F_1436 = ({ auto t_1511 = G0_1435; tru(t_1511) ? t_1511 : b215(get(B_1434, W[809], &C[764]), get(B_1434, W[813], &C[765])); }); (void)F_1436;
V D_1437 = get(B_1434, W[813], &C[766]); (void)D_1437;
{ V l_1512 = get(B_1434, W[816], &C[767]); if (l_1512.t != T_OBJ || l_1512.o->kind != K_ARR) js_bad("for of"); else for (int i_1513 = 0; i_1513 < l_1512.o->n; i_1513++) { V s_1438 = l_1512.o->v[i_1513]; (void)s_1438; { V f_1439 = idx(F_1436, get(s_1438, W[296], &C[768])); (void)f_1439;
V v_1440 = get(s_1438, W[103], &C[769]); (void)v_1440;
(void)b219(ROOT_1100, f_1439, num(idx(v_1440, 0)), num(idx(v_1440, 1)), num(idx(v_1440, 2)), num(((eq(get(s_1438, W[296], &C[774]), S(W[507]))) ? get(D_1437, W[507], &C[775]) : N((float)(1)))));
if (!tru(get(s_1438, W[700], &C[776]))) { V way_1441 = ({ auto t_1515 = get(s_1438, W[831], &C[777]); tru(t_1515) ? t_1515 : (tru(get(s_1438, W[212], &C[778])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_1441;
V to_1442 = (tru(way_1441) ? b183(b180(b217(f_1439, way_1441, (float)(1)), get(f_1439, W[353], &C[791])), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)); (void)to_1442;
set(s_1438, W[700], js_arr(nullptr, 0), &C[792]);
set(s_1438, W[828], js_arr(nullptr, 0), &C[793]);
{ int i_1443 = 0; (void)i_1443; for (; (((float)(i_1443) <= num(get(s_1438, W[339], &C[794])))); i_1443++) { (void)js_mcall(get(s_1438, W[700], &C[795]), W[266], M_push, 1, Vs({ b179(ROOT_1100, to_1442, ((float)(i_1443) * num(get(s_1438, W[174], &C[796])))) }));
(void)js_mcall(get(s_1438, W[828], &C[797]), W[266], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_1438, W[212], &C[798]))) { (void)b222(s_1438); } else { (void)b223(s_1438, f_1439, F_1436, D_1437); } } } }
if (tru(get(B_1434, W[817], &C[838]))) { (void)b225(get(B_1434, W[817], &C[864]), get(F_1436, W[805], &C[865]), get(B_1434, W[809], &C[866])); }
return UNDEF;
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* settle, avatar-body.js:112 */
static V b218(V B_1312) {
V F_1313 = b215(get(B_1312, W[809], &C[760]), get(B_1312, W[813], &C[761])); (void)F_1313;
{ int i_1314 = 0; (void)i_1314; for (; ((i_1314 < 60)); i_1314++) { (void)b226(B_1312, F_1313); } }
return UNDEF;
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b201(V *E) {
V H_1236 = (tru(get(js_global("window"), W[669], &C[735])) ? js_mcall(get(js_global("window"), W[669], &C[736]), W[827], M_none, 2, Vs({ get(E[0], W[812], &C[737]), get(E[0], W[813], &C[738]) })) : js_objlit(KT[262], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_1236;
V old_1237 = get(E[0], W[816], &C[739]); (void)old_1237;
set(E[0], W[816], js_mcall(get(H_1236, W[816], &C[740]), W[293], M_map, 1, Vs({ js_fn(w202, Vs({ old_1237 }), 1) })), &C[747]);
V h_1238 = get(E[0], W[817], &C[748]); (void)h_1238;
set(E[0], W[817], (tru(get(H_1236, W[817], &C[749])) ? ({ V t_1502 = js_objlit(nullptr, nullptr, 0); js_assign(t_1502, get(H_1236, W[817], &C[750])); js_put(t_1502, W[700], ({ auto t_1503 = h_1238; tru(t_1503) ? get(h_1238, W[700], &C[751]) : t_1503; })); js_put(t_1502, W[828], ({ auto t_1504 = h_1238; tru(t_1504) ? get(h_1238, W[828], &C[752]) : t_1504; })); t_1502; }) : NUL_()), &C[753]);
if ((tru(get(E[0], W[809], &C[754])) && (tru(js_mcall(get(E[0], W[816], &C[755]), W[829], M_some, 1, Vs({ js_fn(w203, nullptr, 0) }))) || (tru(get(E[0], W[817], &C[757])) && !tru(get(get(E[0], W[817], &C[758]), W[700], &C[759])))))) { (void)b218(E[0]); }
return UNDEF;
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201(E)); }
/* a function, avatar-body.js:70 */
static V b204(V *E, V p_1244) {
V best_1245 = val(0); (void)best_1245;
float d_1246 = 1000000000.f; (void)d_1246;
{ V l_1566 = js_arr(Vs({ HIP_1065, CHEST_1066, HEAD_1067, HL_1072, HR_1073, FL_1078, FR_1079 }), 7); if (l_1566.t != T_OBJ || l_1566.o->kind != K_ARR) js_bad("for of"); else for (int i_1567 = 0; i_1567 < l_1566.o->n; i_1567++) { V i_1247 = l_1566.o->v[i_1567]; (void)i_1247; { V v_1248 = idx(get(E[0], W[809], &C[872]), i_1247); (void)v_1248;
float l_1249 = hyp((num(idx(v_1248, 0)) - num(idx(p_1244, 0))), (num(idx(v_1248, 1)) - num(idx(p_1244, 1)))); (void)l_1249;
if (((l_1249 < d_1246))) { d_1246 = l_1249;
best_1245 = i_1247; } } } }
set(E[0], W[814], js_objlit(KT[266], Vs({ best_1245, js_arr(Vs({ idx(p_1244, 0), N(mx(0.2f, num(idx(p_1244, 1)))), idx(idx(get(E[0], W[809], &C[873]), best_1245), 2) }), 3) }), 2), &C[874]);
set(E[0], W[720], val(1), &C[875]);
set(E[0], W[725], val(0), &C[876]);
return UNDEF;
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b205(V *E, V p_1250) {
if (tru(get(E[0], W[814], &C[878]))) { setidx(get(get(E[0], W[814], &C[879]), W[700], &C[880]), 0, idx(p_1250, 0));
setidx(get(get(E[0], W[814], &C[881]), W[700], &C[882]), 1, val(mx(0.2f, num(idx(p_1250, 1))))); }
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b206(V *E) {
if (tru(get(E[0], W[814], &C[884]))) { set(E[0], W[814], NUL_(), &C[885]);
set(E[0], W[821], val(0), &C[886]); }
return UNDEF;
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E)); }
/* a function, avatar-body.js:85 */
static V b211(V *E, V v_1276, V i_1277) {
return js_arr(Vs({ N(b177(num(idx(idx(get(E[0], W[341], &C[951]), i_1277), 0)), num(idx(v_1276, 0)), num(E[1]))), N(b177(num(idx(idx(get(E[0], W[341], &C[952]), i_1277), 1)), num(idx(v_1276, 1)), num(E[1]))), N(b177(num(idx(idx(get(E[0], W[341], &C[953]), i_1277), 2)), num(idx(v_1276, 2)), num(E[1]))) }), 3);
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b212(V v_1278) {
return ({ V t_1584 = js_arr(nullptr, 0); js_push_all(t_1584, v_1278); t_1584; });
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b213() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213()); }
/* a function, avatar-body.js:87 */
static V b214(V a_1279) {
return ({ V t_1586 = js_arr(nullptr, 0); js_push_all(t_1586, a_1279); t_1586; });
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214((n > 0 ? A[0] : UNDEF))); }
/* pull, avatar-body.js:77 */
static V b209(V a_1252, V b_1253, float l_1254, V both_1255) {
float x_1256 = (num(idx(b_1253, 0)) - num(idx(a_1252, 0))); (void)x_1256;
float y_1257 = (num(idx(b_1253, 1)) - num(idx(a_1252, 1))); (void)y_1257;
float z_1258 = (num(idx(b_1253, 2)) - num(idx(a_1252, 2))); (void)z_1258;
float e_1259 = ({ auto t_1614 = hyp(x_1256, y_1257, z_1258); tru(t_1614) ? t_1614 : 0.00001f; }); (void)e_1259;
if ((!tru(both_1255) && ((e_1259 >= l_1254)))) { return UNDEF; }
float f_1260 = (((e_1259 - l_1254) / e_1259) / (float)(2)); (void)f_1260;
({ V t_1615 = a_1252; auto t_1616 = 0; auto t_1617 = js_add(idx(t_1615, t_1616), (x_1256 * f_1260)); setidx(t_1615, t_1616, t_1617); (void)0; });
({ V t_1618 = a_1252; auto t_1619 = 1; auto t_1620 = js_add(idx(t_1618, t_1619), (y_1257 * f_1260)); setidx(t_1618, t_1619, t_1620); (void)0; });
({ V t_1621 = a_1252; auto t_1622 = 2; auto t_1623 = js_add(idx(t_1621, t_1622), (z_1258 * f_1260)); setidx(t_1621, t_1622, t_1623); (void)0; });
({ V t_1624 = b_1253; auto t_1625 = 0; auto t_1626 = (num(idx(t_1624, t_1625)) - (x_1256 * f_1260)); setidx(t_1624, t_1625, val(t_1626)); (void)0; });
({ V t_1627 = b_1253; auto t_1628 = 1; auto t_1629 = (num(idx(t_1627, t_1628)) - (y_1257 * f_1260)); setidx(t_1627, t_1628, val(t_1629)); (void)0; });
({ V t_1630 = b_1253; auto t_1631 = 2; auto t_1632 = (num(idx(t_1630, t_1631)) - (z_1258 * f_1260)); setidx(t_1630, t_1631, val(t_1632)); (void)0; });
return UNDEF;
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* tick, avatar-body.js:80 */
static V b210(V B_1261) {
V D_1262 = get(B_1261, W[813], &C[892]); (void)D_1262;
V M_1263 = get(B_1261, W[45], &C[893]); (void)M_1263;
({ V t_1572 = B_1261;  auto t_1574 = js_add(get(t_1572, W[249], &C[894]), (DT_1054 * num(get(B_1261, W[143], &C[895])))); set(t_1572, W[249], t_1574, &C[894]); (void)0; });
V t_1264 = get(B_1261, W[249], &C[896]); (void)t_1264;
V end_1265 = get(idx(get(M_1263, W[697], &C[897]), (js_len(get(M_1263, W[697], &C[898])) - (float)(1))), W[249], &C[899]); (void)end_1265;
if ((tru(get(M_1263, W[711], &C[900])) && ((num(t_1264) > num(end_1265))))) { t_1264 = js_add(idx(get(M_1263, W[711], &C[901]), 0), fmodf((num(t_1264) - num(idx(get(M_1263, W[711], &C[902]), 0))), (num(idx(get(M_1263, W[711], &C[903]), 1)) - num(idx(get(M_1263, W[711], &C[904]), 0))))); } else { if (tru(get(M_1263, W[698], &C[905]))) { if (((num(t_1264) > num(end_1265)))) { set(B_1261, W[249], val(({ auto t_1575 = fmodf(num(t_1264), num(end_1265)); t_1264 = val(t_1575); t_1575; })), &C[906]);
set(B_1261, W[840], val(1), &C[907]); } } else { if (((num(t_1264) > num(end_1265)))) { if ((tru(get(M_1263, W[720], &C[908])) && !tru(get(B_1261, W[720], &C[909])))) { set(B_1261, W[720], val(1), &C[910]);
set(B_1261, W[821], val(0), &C[911]);
set(B_1261, W[725], val(0), &C[912]); } else { if (!tru(get(B_1261, W[720], &C[913]))) { V N_1273 = get(B_1261, W[819], &C[914]); (void)N_1273;
if (tru(N_1273)) { V n_1274 = ((eq(S(js_typeof(N_1273)), S(W[841]))) ? js_call(N_1273, 0, nullptr) : N_1273); (void)n_1274;
set(B_1261, W[341], NUL_(), &C[915]);
set(B_1261, W[45], ({ auto t_1576 = get(n_1274, W[45], &C[916]); tru(t_1576) ? t_1576 : n_1274; }), &C[917]);
set(B_1261, W[819], (tru(get(n_1274, W[45], &C[918])) ? get(n_1274, W[842], &C[919]) : NUL_()), &C[920]);
set(B_1261, W[249], val(({ auto t_1577 = 0; t_1264 = val(t_1577); t_1577; })), &C[921]);
set(B_1261, W[815], val(1), &C[922]);
set(B_1261, W[844], get(B_1261, W[843], &C[923]), &C[924]);
set(B_1261, W[815], val(0), &C[925]);
set(B_1261, W[341], get(B_1261, W[843], &C[926]), &C[927]); } else { t_1264 = end_1265; } } } } } }
V A_1266 = b194(get(B_1261, W[45], &C[928]), num(t_1264), D_1262, N((float)((tru(get(B_1261, W[845], &C[929])) ? 2 : (tru(get(get(get(B_1261, W[812], &C[930]), W[386], &C[931]), W[352], &C[932])) ? 1 : 0))))); (void)A_1266;
V q_1267 = get(A_1266, W[809], &C[933]); (void)q_1267;
({ V t_1578 = get(B_1261, W[242], &C[939]);  auto t_1580 = js_add(get(t_1578, W[250], &C[934]), ((num(get(get(A_1266, W[810], &C[935]), W[250], &C[936])) - num(get(get(B_1261, W[242], &C[937]), W[250], &C[938]))) * 0.12f)); set(t_1578, W[250], t_1580, &C[934]); (void)0; });
({ V t_1581 = get(B_1261, W[242], &C[945]);  auto t_1583 = js_add(get(t_1581, W[115], &C[940]), ((num(get(get(A_1266, W[810], &C[941]), W[115], &C[942])) - num(get(get(B_1261, W[242], &C[943]), W[115], &C[944]))) * 0.16f)); set(t_1581, W[115], t_1583, &C[940]); (void)0; });
if ((((num(get(B_1261, W[815], &C[946])) < (float)(1))) && tru(get(B_1261, W[341], &C[947])))) { set(B_1261, W[815], val(mn((float)(1), num(js_add(get(B_1261, W[815], &C[948]), (DT_1054 / 0.28f))))), &C[949]);
float k_1275 = b178(num(get(B_1261, W[815], &C[950]))); (void)k_1275;
q_1267 = js_mcall(q_1267, W[293], M_map, 1, Vs({ js_fn(w211, Vs({ B_1261, val(k_1275) }), 2) })); }
if (!tru(get(B_1261, W[809], &C[954]))) { set(B_1261, W[809], js_mcall(q_1267, W[293], M_map, 1, Vs({ js_fn(w212, nullptr, 0) })), &C[955]);
set(B_1261, W[340], js_mcall(q_1267, W[293], M_map, 1, Vs({ js_fn(w213, nullptr, 0) })), &C[956]);
(void)b218(B_1261); }
V goal_1268 = ({ auto t_1585 = get(B_1261, W[843], &C[957]); tru(t_1585) ? t_1585 : q_1267; }); (void)goal_1268;
V p_1269 = get(B_1261, W[809], &C[958]); (void)p_1269;
V v_1270 = get(B_1261, W[340], &C[959]); (void)v_1270;
V old_1271 = js_mcall(p_1269, W[293], M_map, 1, Vs({ js_fn(w214, nullptr, 0) })); (void)old_1271;
float m_1272 = (float)(1); (void)m_1272;
if (tru(get(B_1261, W[720], &C[960]))) { m_1272 = (float)(0);
if (!tru(get(B_1261, W[814], &C[961]))) { ({ V t_1587 = B_1261;  auto t_1589 = js_add(get(t_1587, W[821], &C[962]), DT_1054); set(t_1587, W[821], t_1589, &C[962]); (void)0; });
if ((((num(get(B_1261, W[821], &C[963])) > 1.7f)) && !tru(get(B_1261, W[725], &C[964])))) { set(B_1261, W[725], val(0.001f), &C[965]); } }
if (tru(get(B_1261, W[725], &C[966]))) { if (tru(get(get(B_1261, W[45], &C[967]), W[720], &C[968]))) { set(B_1261, W[45], js_mcall(get(js_global("window"), W[799], &C[969]), W[796], M_none, 1, Vs({ S(W[701]) })), &C[970]);
set(B_1261, W[249], val(0), &C[971]); }
({ V t_1590 = B_1261;  auto t_1592 = js_add(get(t_1590, W[725], &C[972]), (DT_1054 / 1.1f)); set(t_1590, W[725], t_1592, &C[972]); (void)0; });
m_1272 = b178(b176(num(get(B_1261, W[725], &C[973])), (float)(0), (float)(1)));
m_1272 *= m_1272;
if (((num(get(B_1261, W[725], &C[974])) >= (float)(1)))) { set(B_1261, W[720], val(0), &C[975]);
set(B_1261, W[725], val(0), &C[976]);
m_1272 = (float)(1); }
({ V t_1593 = get(B_1261, W[242], &C[978]);  auto t_1595 = (num(get(t_1593, W[250], &C[977])) * 0.97f); set(t_1593, W[250], val(t_1595), &C[977]); (void)0; }); } else { ({ V t_1596 = get(B_1261, W[242], &C[983]);  auto t_1598 = js_add(get(t_1596, W[250], &C[979]), (((float)((tru(get(B_1261, W[814], &C[980])) ? 0 : 1)) - num(get(get(B_1261, W[242], &C[981]), W[250], &C[982]))) * 0.05f)); set(t_1596, W[250], t_1598, &C[979]); (void)0; }); }
if (tru(get(B_1261, W[814], &C[984]))) { ({ V t_1599 = get(B_1261, W[242], &C[988]);  auto t_1601 = js_add(get(t_1599, W[115], &C[985]), ((0.7f - num(get(get(B_1261, W[242], &C[986]), W[115], &C[987]))) * 0.1f)); set(t_1599, W[115], t_1601, &C[985]); (void)0; }); } }
{ int i_1280 = 0; (void)i_1280; for (; ((i_1280 < 16)); i_1280++) { float k_1281 = (num(idx(FIRM_1091, i_1280)) * m_1272); (void)k_1281;
float c_1282 = ((((float)(2) * 0.62f) * sqrtf(k_1281)) + (((float)(1) - m_1272) * 0.6f)); (void)c_1282;
{ int j_1283 = 0; (void)j_1283; for (; ((j_1283 < 3)); j_1283++) { float gv_1284 = (tru(get(B_1261, W[843], &C[989])) ? b176(((num(idx(idx(q_1267, i_1280), j_1283)) - num(idx(idx(goal_1268, i_1280), j_1283))) / DT_1054), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_1284;
({ V t_1602 = idx(v_1270, i_1280); auto t_1603 = j_1283; auto t_1604 = js_add(idx(t_1602, t_1603), (((((num(idx(idx(q_1267, i_1280), j_1283)) - num(idx(idx(p_1269, i_1280), j_1283))) * k_1281) + ((((gv_1284 * 0.85f) * m_1272) - num(idx(idx(v_1270, i_1280), j_1283))) * c_1282)) - ((((float)(j_1283) == (float)(1))) ? ((float)(G_1053) * ((float)(1) - m_1272)) : (float)(0))) * DT_1054)); setidx(t_1602, t_1603, t_1604); (void)0; });
({ V t_1605 = idx(p_1269, i_1280); auto t_1606 = j_1283; auto t_1607 = js_add(idx(t_1605, t_1606), (num(idx(idx(v_1270, i_1280), j_1283)) * DT_1054)); setidx(t_1605, t_1606, t_1607); (void)0; }); } } } }
if (tru(get(B_1261, W[814], &C[990]))) { V h_1285 = get(B_1261, W[814], &C[991]); (void)h_1285;
V a_1286 = idx(p_1269, get(h_1285, W[836], &C[992])); (void)a_1286;
{ int j_1287 = 0; (void)j_1287; for (; ((j_1287 < 3)); j_1287++) { ({ V t_1608 = a_1286; auto t_1609 = j_1287; auto t_1610 = js_add(idx(t_1608, t_1609), ((num(idx(get(h_1285, W[700], &C[993]), j_1287)) - num(idx(a_1286, j_1287))) * 0.35f)); setidx(t_1608, t_1609, t_1610); (void)0; }); } } }
{ int n_1288 = (tru(get(B_1261, W[720], &C[994])) ? 8 : 3); (void)n_1288; for (; tru(n_1288--); ) { { V l_1611 = get(B_1261, W[823], &C[995]); if (l_1611.t != T_OBJ || l_1611.o->kind != K_ARR) js_bad("for of"); else for (int i_1612 = 0; i_1612 < l_1611.o->n; i_1612++) { V t_1613 = l_1611.o->v[i_1612]; V a_1289 = idx(t_1613, 0); (void)a_1289; V b_1290 = idx(t_1613, 1); (void)b_1290; V l_1291 = idx(t_1613, 2); (void)l_1291; { (void)b209(idx(p_1269, a_1289), idx(p_1269, b_1290), num(l_1291), N((float)(1))); } } }
if (tru(get(B_1261, W[720], &C[996]))) { { V l_1633 = get(B_1261, W[30], &C[997]); if (l_1633.t != T_OBJ || l_1633.o->kind != K_ARR) js_bad("for of"); else for (int i_1634 = 0; i_1634 < l_1633.o->n; i_1634++) { V t_1635 = l_1633.o->v[i_1634]; V a_1292 = idx(t_1635, 0); (void)a_1292; V b_1293 = idx(t_1635, 1); (void)b_1293; V l_1294 = idx(t_1635, 2); (void)l_1294; { (void)b209(idx(p_1269, a_1292), idx(p_1269, b_1293), num(l_1294), N((float)(0))); } } } }
{ int i_1295 = 0; (void)i_1295; for (; ((i_1295 < 15)); i_1295++) { float r_1296 = (num(b190(N((float)(i_1295)), D_1262)) * (tru(get(B_1261, W[720], &C[998])) ? (float)(1) : 0.96f)); (void)r_1296;
if (((num(idx(idx(p_1269, i_1295), 1)) < r_1296))) { setidx(idx(p_1269, i_1295), 1, val(r_1296)); } } }
if (tru(get(B_1261, W[720], &C[999]))) { { int i_1297 = 0; (void)i_1297; for (; ((i_1297 < 16)); i_1297++) { setidx(idx(p_1269, i_1297), 0, val(b176(num(idx(idx(p_1269, i_1297), 0)), (-3.4f), 3.4f)));
setidx(idx(p_1269, i_1297), 2, val(b176(num(idx(idx(p_1269, i_1297), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_1298 = 0; (void)i_1298; for (; ((i_1298 < 16)); i_1298++) { bool down_1299 = (num(idx(idx(p_1269, i_1298), 1)) <= (num(b190(N((float)(i_1298)), D_1262)) * 1.01f)); (void)down_1299;
{ int j_1300 = 0; (void)j_1300; for (; ((j_1300 < 3)); j_1300++) { setidx(idx(v_1270, i_1298), j_1300, val((((num(idx(idx(p_1269, i_1298), j_1300)) - num(idx(idx(old_1271, i_1298), j_1300))) / DT_1054) * (((tru(get(B_1261, W[720], &C[1000])) && (down_1299)) && (((float)(j_1300) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_1261, W[843], q_1267, &C[1001]);
(void)b226(B_1261, UNDEF);
return UNDEF;
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b207(V *E, V dt_1251) {
set(E[0], W[209], val(mn(0.05f, num(js_add(get(E[0], W[209], &C[888]), dt_1251)))), &C[889]);
while (((num(get(E[0], W[209], &C[890])) >= DT_1054))) { ({ V t_1569 = E[0];  auto t_1571 = (num(get(t_1569, W[209], &C[891])) - DT_1054); set(t_1569, W[209], val(t_1571), &C[891]); (void)0; });
(void)b210(E[0]); }
return UNDEF;
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b208(V *E) {
return b215(get(E[0], W[809], &C[1003]), get(E[0], W[813], &C[1004]));
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208(E)); }
/* make, avatar-body.js:64 */
static V b197(V av_1229) {
V B_1230 = js_objlit(KT[261], Vs({ av_1229, b186(av_1229), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[260], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)), NUL_() }), 21); (void)B_1230;
set(B_1230, W[825], js_fn(w198, Vs({ B_1230 }), 1), &C[721]);
set(B_1230, W[826], js_fn(w199, Vs({ B_1230 }), 1), &C[734]);
set(B_1230, W[824], js_fn(w201, Vs({ B_1230 }), 1), &C[867]);
set(B_1230, W[823], b195(get(B_1230, W[813], &C[868])), &C[869]);
set(B_1230, W[30], b196(get(B_1230, W[813], &C[870])), &C[871]);
set(B_1230, W[837], js_fn(w204, Vs({ B_1230 }), 1), &C[877]);
set(B_1230, W[838], js_fn(w205, Vs({ B_1230 }), 1), &C[883]);
set(B_1230, W[839], js_fn(w206, Vs({ B_1230 }), 1), &C[887]);
set(B_1230, W[174], js_fn(w207, Vs({ B_1230 }), 1), &C[1002]);
set(B_1230, W[846], js_fn(w208, Vs({ B_1230 }), 1), &C[1005]);
(void)js_mcall(B_1230, W[824], M_none, 0, nullptr);
return B_1230;
return UNDEF;
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:166 */
static V b228(V *E) {
V F_1450 = b215(get(E[0], W[809], &C[1014]), get(E[0], W[813], &C[1015])); (void)F_1450;
(void)b226(E[1], F_1450);
(void)b226(E[1], F_1450);
return UNDEF;
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228(E)); }
/* a function, avatar-body.js:166 */
static V b229(V *E) {
return b215(get(E[0], W[809], &C[1017]), get(E[0], W[813], &C[1018]));
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229(E)); }
/* twin, avatar-body.js:166 */
static V b227(V B_1444, V av_1445) {
V T_1446 = ({ V t_1636 = js_objlit(nullptr, nullptr, 0); js_assign(t_1636, B_1444); js_put(t_1636, W[812], av_1445); js_put(t_1636, W[813], ({ V t_1637 = js_objlit(nullptr, nullptr, 0); js_assign(t_1637, get(B_1444, W[813], &C[1006])); t_1637; })); js_put(t_1636, W[816], js_arr(nullptr, 0)); js_put(t_1636, W[817], NUL_()); t_1636; }); (void)T_1446;
V H_1447 = js_mcall(get(js_global("window"), W[669], &C[1007]), W[827], M_none, 2, Vs({ av_1445, b186(av_1445) })); (void)H_1447;
set(T_1446, W[816], get(H_1447, W[816], &C[1008]), &C[1009]);
set(T_1446, W[817], get(H_1447, W[817], &C[1010]), &C[1011]);
V F0_1448 = b215(get(B_1444, W[809], &C[1012]), get(B_1444, W[813], &C[1013])); (void)F0_1448;
{ int i_1449 = 0; (void)i_1449; for (; ((i_1449 < 50)); i_1449++) { (void)b226(T_1446, F0_1448); } }
set(T_1446, W[174], js_fn(w228, Vs({ B_1444, T_1446 }), 2), &C[1016]);
set(T_1446, W[846], js_fn(w229, Vs({ B_1444 }), 1), &C[1019]);
return T_1446;
return UNDEF;
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:167 */
static V b231() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w231(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b231()); }
/* still, avatar-body.js:167 */
static V b230(V av_1451, V move_1452, float t_1453, V show_1454) {
if (move_1452.t == T_UNDEF) move_1452 = S(W[701]); if (show_1454.t == T_UNDEF) show_1454 = B(false); V B_1455 = b197(av_1451); (void)B_1455;
set(B_1455, W[45], js_mcall(get(js_global("window"), W[799], &C[1020]), W[796], M_none, 1, Vs({ move_1452 })), &C[1021]);
set(B_1455, W[809], get(b194(get(B_1455, W[45], &C[1022]), t_1453, get(B_1455, W[813], &C[1023]), N((float)((tru(show_1454) ? 2 : (tru(get(get(av_1451, W[386], &C[1024]), W[352], &C[1025])) ? 1 : 0))))), W[809], &C[1026]), &C[1027]);
set(B_1455, W[340], js_mcall(get(B_1455, W[809], &C[1028]), W[293], M_map, 1, Vs({ js_fn(w231, nullptr, 0) })), &C[1029]);
V F_1456 = b215(get(B_1455, W[809], &C[1030]), get(B_1455, W[813], &C[1031])); (void)F_1456;
{ int i_1457 = 0; (void)i_1457; for (; ((i_1457 < 90)); i_1457++) { (void)b226(B_1455, F_1456); } }
return B_1455;
return UNDEF;
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b185(V a_1132, V b_1133) {
return js_arr(Vs({ N((num(js_add(idx(a_1132, 0), idx(b_1133, 0))) / (float)(2))), N((num(js_add(idx(a_1132, 1), idx(b_1133, 1))) / (float)(2))), N((num(js_add(idx(a_1132, 2), idx(b_1133, 2))) / (float)(2))) }), 3);
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b187(V D_1142) {
return js_add(js_add(js_add(js_add(get(D_1142, W[806], &C[1032]), get(D_1142, W[801], &C[1033])), get(D_1142, W[802], &C[1034])), get(D_1142, W[197], &C[1035])), ((float)(2) * num(get(D_1142, W[507], &C[1036]))));
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s232(void) {
sizes_1081 = js_fn(w186, nullptr, 0); bend_1083 = js_fn(w188, nullptr, 0); place_1084 = js_fn(w189, nullptr, 0); between_1087 = js_fn(w192, nullptr, 0); at_1088 = js_fn(w194, nullptr, 0); make_1092 = js_fn(w197, nullptr, 0); pull_1093 = js_fn(w209, nullptr, 0); tick_1094 = js_fn(w210, nullptr, 0); frames_1095 = js_fn(w215, nullptr, 0); speeds_1105 = js_fn(w221, nullptr, 0); balloon_1106 = js_fn(w222, nullptr, 0); string_1107 = js_fn(w223, nullptr, 0); skirt_1108 = js_fn(w225, nullptr, 0); hangs_1109 = js_fn(w226, nullptr, 0); twin_1110 = js_fn(w227, nullptr, 0); still_1111 = js_fn(w230, nullptr, 0); 
PI_1051 = 3.14159265f;
TAU_1052 = ((float)(2) * PI_1051);
G_1053 = 36;
DT_1054 = ((float)(1) / (float)(120));
cl_1055 = js_fn(w176, nullptr, 0);
mix_1056 = js_fn(w177, nullptr, 0);
soft_1057 = js_fn(w178, nullptr, 0);
add_1058 = js_fn(w179, nullptr, 0);
sub_1059 = js_fn(w180, nullptr, 0);
dot_1060 = js_fn(w181, nullptr, 0);
len_1061 = js_fn(w182, nullptr, 0);
unit_1062 = js_fn(w183, nullptr, 0);
cross_1063 = js_fn(w184, nullptr, 0);
mid_1064 = js_fn(w185, nullptr, 0);
V t_1638 = js_mcall(js_newarr(N((float)(16))), W[697], M_keys, 0, nullptr); HIP_1065 = idx(t_1638, 0); CHEST_1066 = idx(t_1638, 1); HEAD_1067 = idx(t_1638, 2); SL_1068 = idx(t_1638, 3); SR_1069 = idx(t_1638, 4); EL_1070 = idx(t_1638, 5); ER_1071 = idx(t_1638, 6); HL_1072 = idx(t_1638, 7); HR_1073 = idx(t_1638, 8); PL_1074 = idx(t_1638, 9); PR_1075 = idx(t_1638, 10); KL_1076 = idx(t_1638, 11); KR_1077 = idx(t_1638, 12); FL_1078 = idx(t_1638, 13); FR_1079 = idx(t_1638, 14); NOSE_1080 = idx(t_1638, 15);

total_1082 = js_fn(w187, nullptr, 0);


rest_1085 = js_fn(w190, nullptr, 0);
heart_1086 = js_fn(w191, nullptr, 0);


BONES_1089 = js_fn(w195, nullptr, 0);
APART_1090 = js_fn(w196, nullptr, 0);
FIRM_1091 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);




out_1096 = js_fn(w217, nullptr, 0);
settle_1097 = js_fn(w218, nullptr, 0);
put_1098 = js_fn(w219, nullptr, 0);
copy_1099 = js_fn(w220, nullptr, 0);
ROOT_1100 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAY_1101 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
IDEAL_1102 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAS_1103 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
SPOT_1104 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);







set(js_global("window"), W[876], js_objlit(KT[268], Vs({ make_1092, twin_1110, still_1111, place_1084, at_1088, sizes_1081, total_1082, frames_1095, out_1096, add_1058, sub_1059, dot_1060, unit_1062, len_1061, mid_1064, mix_1056, cl_1055, soft_1057, cross_1063, js_objlit(KT[267], Vs({ HIP_1065, CHEST_1066, HEAD_1067, SL_1068, SR_1069, EL_1070, ER_1071, HL_1072, HR_1073, PL_1074, PR_1075, KL_1076, KR_1077, FL_1078, FR_1079, NOSE_1080 }), 16) }), 20), &C[1037]);

}
/* line, avatar-draw.js:12 */
static V b244(V p_1754, V w_1755, V c_1756, V close_1757) {
if (((js_len(p_1754) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ idx(idx(p_1754, 0), 0), idx(idx(p_1754, 0), 1) }));
if (((js_len(p_1754) == (float)(1)))) { (void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ js_add(idx(idx(p_1754, 0), 0), 0.01f), idx(idx(p_1754, 0), 1) })); }
{ int i_1758 = 1; (void)i_1758; for (; (((float)(i_1758) < js_len(p_1754))); i_1758++) { (void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ idx(idx(p_1754, i_1758), 0), idx(idx(p_1754, i_1758), 1) })); } }
if (tru(close_1757)) { (void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr); }
set(g_1663, W[259], w_1755, &C[1038]);
set(g_1663, W[261], c_1756, &C[1039]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr);
return UNDEF;
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b245(V p_1759, V c_1760, V round_1761) {
if (round_1761.t == T_UNDEF) round_1761 = N((float)(0)); if (((js_len(p_1759) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ idx(idx(p_1759, 0), 0), idx(idx(p_1759, 0), 1) }));
{ int i_1762 = 1; (void)i_1762; for (; (((float)(i_1762) < js_len(p_1759))); i_1762++) { (void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ idx(idx(p_1759, i_1762), 0), idx(idx(p_1759, i_1762), 1) })); } }
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], c_1760, &C[1040]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
if (tru(round_1761)) { set(g_1663, W[259], round_1761, &C[1041]);
set(g_1663, W[261], c_1760, &C[1042]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b246(V x_1763, V y_1764, V r_1765, V c_1766) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ x_1763, y_1764, N(mx((float)(0), num(r_1765))), N((float)(0)), N(TAU_1651) }));
set(g_1663, W[260], c_1766, &C[1043]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b247(V x_1767, V y_1768, V a_1769, V b_1770, V turn_1771, V c_1772) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[877], M_ellipse, 7, Vs({ x_1767, y_1768, N(mx((float)(0), num(a_1769))), N(mx((float)(0), num(b_1770))), turn_1771, N((float)(0)), N(TAU_1651) }));
set(g_1663, W[260], c_1772, &C[1044]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b255(V *E, V v_1833) {
return js_arr(Vs({ N(((num(idx(v_1833, 0)) * num(E[0])) - (num(idx(v_1833, 1)) * num(E[1])))), N(((num(idx(v_1833, 0)) * num(E[1])) + (num(idx(v_1833, 1)) * num(E[0])))), idx(v_1833, 2) }), 3);
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b243(V p_1753) {
return js_arr(Vs({ js_add(ox_1665, (num(idx(p_1753, 0)) * num(S_1664))), N((num(oy_1666) - ((num(idx(p_1753, 1)) - (num(idx(p_1753, 2)) * 0.16f)) * num(S_1664)))) }), 2);
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b256(V *E, float x_1834, float y_1835) {
x_1834 *= (num(E[0]) * (((y_1835 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_1835) * y_1835) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_1835)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_1835 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_1834 * num(E[4])) + (y_1835 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_1834) * num(E[5])) + (y_1835 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b257(V *E, float x_1836, float y_1837, float z_1838) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_1836) + (num(idx(E[1], 0)) * y_1837)) + (num(idx(E[2], 0)) * z_1838))), N((((num(idx(E[0], 1)) * x_1836) + (num(idx(E[1], 1)) * y_1837)) + (num(idx(E[2], 1)) * z_1838))), N((((num(idx(E[0], 2)) * x_1836) + (num(idx(E[1], 2)) * y_1837)) + (num(idx(E[2], 2)) * z_1838))) }), 3);
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b258(V *E, V x_1839, V y_1840, V z_1841) {
V q_1842 = js_call(E[0], 3, Vs({ x_1839, y_1840, z_1841 })); (void)q_1842;
V o_1843 = js_call(E[1], 2, Vs({ idx(q_1842, 0), idx(q_1842, 1) })); (void)o_1843;
(void)js_mcall(o_1843, W[266], M_push, 1, Vs({ idx(q_1842, 2) }));
return o_1843;
return UNDEF;
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b254(V B_1812) {
V F_1813 = get(js_mcall(B_1812, W[846], M_none, 0, nullptr), W[507], &C[1045]); (void)F_1813;
float up_1814 = hyp(num(idx(get(F_1813, W[828], &C[1046]), 0)), num(idx(get(F_1813, W[828], &C[1047]), 1))); (void)up_1814;
int s_1815 = ((((num(idx(get(F_1813, W[830], &C[1048]), 2)) < (float)(0))) && ((up_1814 < 0.35f))) ? (-1) : 1); (void)s_1815;
float a_1816 = (((up_1814 > 0.35f)) ? atan2f(num(idx(get(F_1813, W[828], &C[1049]), 0)), num(idx(get(F_1813, W[828], &C[1050]), 1))) : atan2f(((-num(idx(get(F_1813, W[105], &C[1051]), 1))) * (float)(s_1815)), (num(idx(get(F_1813, W[105], &C[1052]), 0)) * (float)(s_1815)))); (void)a_1816;
float ca_1817 = cosf(a_1816); (void)ca_1817;
float sa_1818 = sinf(a_1816); (void)sa_1818;
V turn_1819 = js_fn(w255, Vs({ val(ca_1817), val(sa_1818) }), 2); (void)turn_1819;
V r_1820 = js_call(turn_1819, 1, Vs({ get(F_1813, W[105], &C[1053]) })); (void)r_1820;
V u_1821 = js_call(turn_1819, 1, Vs({ get(F_1813, W[828], &C[1054]) })); (void)u_1821;
V f_1822 = js_call(turn_1819, 1, Vs({ get(F_1813, W[830], &C[1055]) })); (void)f_1822;
V c_1823 = b243(get(F_1813, W[353], &C[1056])); (void)c_1823;
float K_1824 = (num(S_1664) * num(get(get(B_1812, W[813], &C[1057]), W[507], &C[1058]))); (void)K_1824;
V t_2925 = idx(TALL_1662, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_1812, W[812], &C[1059]), S(W[242]) }))); V W_1825 = idx(t_2925, 0); (void)W_1825; V T_1826 = idx(t_2925, 1); (void)T_1826; V J_1827 = idx(t_2925, 2); (void)J_1827;
V wide_1828 = js_call(mix_1648, 3, Vs({ N((float)(1)), W_1825, N(fabsf(num(idx(r_1820, 0)))) })); (void)wide_1828;
V tall_1829 = js_call(mix_1648, 3, Vs({ N((float)(1)), T_1826, N(mx((float)(0), num(idx(u_1821, 1)))) })); (void)tall_1829;
V put_1830 = js_fn(w256, Vs({ wide_1828, J_1827, tall_1829, c_1823, val(ca_1817), val(sa_1818), val(K_1824) }), 7); (void)put_1830;
V see_1831 = js_fn(w257, Vs({ r_1820, u_1821, f_1822 }), 3); (void)see_1831;
V pt_1832 = js_fn(w258, Vs({ see_1831, put_1830 }), 2); (void)pt_1832;
return js_objlit(KT[269], Vs({ N(a_1816), r_1820, u_1821, f_1822, c_1823, N(K_1824), put_1830, see_1831, pt_1832, wide_1828, get(B_1812, W[813], &C[1060]), B((num(idx(f_1822, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b259(V H_1844, V x_1845, V y_1846, float size_1847, V fn_1848, V z_1849) {
V w_1850 = ((eq(z_1849, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_1845)) * num(x_1845))) - ((0.36f * num(y_1846)) * num(y_1846))))) : z_1849); (void)w_1850;
V n_1851 = idx(js_mcall(H_1844, W[881], M_none, 3, Vs({ N((num(x_1845) * 0.85f)), N((num(y_1846) * 0.5f)), N(0.75f) })), 2); (void)n_1851;
if (((num(n_1851) < 0.1f))) { return UNDEF; }
V c_1852 = js_mcall(H_1844, W[882], M_none, 3, Vs({ x_1845, y_1846, w_1850 })); (void)c_1852;
V sx_1853 = js_call(cl_1649, 3, Vs({ N((num(idx(get(H_1844, W[105], &C[1061]), 0)) - ((0.45f * num(x_1845)) * num(idx(get(H_1844, W[830], &C[1062]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1853;
V sy_1854 = js_call(cl_1649, 3, Vs({ idx(get(H_1844, W[828], &C[1063]), 1), N(0.25f), N((float)(1)) })); (void)sy_1854;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(c_1852, 0), idx(c_1852, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ get(H_1844, W[878], &C[1064]) }));
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N(((num(sx_1853) * size_1847) * num(get(H_1844, W[879], &C[1065])))), N(((num(sy_1854) * size_1847) * num(get(H_1844, W[879], &C[1066])))) }));
(void)js_call(fn_1848, 0, nullptr);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b261(V *E, V q_1879) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ N((num(idx(q_1879, 0)) * 1.01f)), N((num(idx(q_1879, 1)) * 1.01f)) }));
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b262(V q_1881) {
float l_1882 = ({ auto t_2926 = hyp(num(idx(q_1881, 0)), num(idx(q_1881, 1))); tru(t_2926) ? t_2926 : (float)(1); }); (void)l_1882;
return js_arr(Vs({ N((num(idx(q_1881, 0)) / l_1882)), N((num(idx(q_1881, 1)) / l_1882)) }), 2);
return UNDEF;
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b263(V *E, float a_1883) {
a_1883 -= num(E[0]);
while (((a_1883 > PI_1650))) { a_1883 -= TAU_1651; }
while (((a_1883 <= (-PI_1650)))) { a_1883 += TAU_1651; }
return a_1883;
return 0;
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b264(V *E, V q_1884) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ N((num(idx(q_1884, 0)) * 1.01f)), N((num(idx(q_1884, 1)) * 1.01f)) }));
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b260(V H_1855, V height_1856, float fat_1857, V c_1858, V under_1859) {
int N_1860 = 48; (void)N_1860;
V p_1861 = js_arr(nullptr, 0); (void)p_1861;
int hid_1862 = 0; (void)hid_1862;
{ int i_1874 = 0; (void)i_1874; for (; ((i_1874 < N_1860)); i_1874++) { float a_1875 = (((float)(i_1874) / (float)(N_1860)) * TAU_1651); (void)a_1875;
V y_1876 = js_call(height_1856, 1, Vs({ N((((a_1875 > PI_1650)) ? (a_1875 - TAU_1651) : a_1875)) })); (void)y_1876;
float k_1877 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1876) * num(y_1876))))); (void)k_1877;
V q_1878 = js_mcall(H_1855, W[881], M_none, 3, Vs({ N((sinf(a_1875) * k_1877)), y_1876, N((cosf(a_1875) * k_1877)) })); (void)q_1878;
if (((fabsf(num(y_1876)) > 0.985f))) { setidx(q_1878, 2, val((-1))); }
(void)js_mcall(p_1861, W[266], M_push, 1, Vs({ q_1878 }));
if (((fabsf(num(idx(q_1878, 2))) < 1e-9f))) { setidx(q_1878, 2, val(0)); }
if (((num(idx(q_1878, 2)) < (float)(0)))) { (void)hid_1862++; } } }
if ((((float)(hid_1862) == (float)(N_1860)))) { return UNDEF; }
if (!tru(hid_1862)) { return b245(js_mcall(p_1861, W[293], M_map, 1, Vs({ js_fn(w261, Vs({ H_1855 }), 1) })), c_1858, UNDEF); }
int i0_1863 = 0; (void)i0_1863;
while (!(((num(idx(idx(p_1861, (((i0_1863 + N_1860) - 1) % N_1860)), 2)) < (float)(0))) && ((num(idx(idx(p_1861, i0_1863), 2)) >= (float)(0))))) { (void)i0_1863++; }
V seen_1864 = js_arr(nullptr, 0); (void)seen_1864;
{ int i_1880 = 0; (void)i_1880; for (; (((i_1880 < N_1860)) && ((num(idx(idx(p_1861, ((i0_1863 + i_1880) % N_1860)), 2)) >= (float)(0)))); i_1880++) { (void)js_mcall(seen_1864, W[266], M_push, 1, Vs({ idx(p_1861, ((i0_1863 + i_1880) % N_1860)) })); } }
V rim_1865 = js_fn(w262, nullptr, 0); (void)rim_1865;
V A_1866 = js_call(rim_1865, 1, Vs({ idx(seen_1864, 0) })); (void)A_1866;
V Z_1867 = js_call(rim_1865, 1, Vs({ idx(seen_1864, (js_len(seen_1864) - (float)(1))) })); (void)Z_1867;
float way_1868 = (tru(under_1859) ? ((-PI_1650) / (float)(2)) : (PI_1650 / (float)(2))); (void)way_1868;
V a0_1869 = val(atan2f(num(idx(Z_1867, 1)), num(idx(Z_1867, 0)))); (void)a0_1869;
V a1_1870 = val(atan2f(num(idx(A_1866, 1)), num(idx(A_1866, 0)))); (void)a1_1870;
V norm_1871 = js_fn(w263, Vs({ val(way_1868) }), 1); (void)norm_1871;
a0_1869 = js_call(norm_1871, 1, Vs({ a0_1869 }));
a1_1870 = js_call(norm_1871, 1, Vs({ a1_1870 }));
V o_1872 = js_mcall(seen_1864, W[293], M_map, 1, Vs({ js_fn(w264, Vs({ H_1855 }), 1) })); (void)o_1872;
int n_1873 = 26; (void)n_1873;
{ int i_1885 = 0; (void)i_1885; for (; ((i_1885 <= n_1873)); i_1885++) { float t_1886 = ((float)(i_1885) / (float)(n_1873)); (void)t_1886;
V a_1887 = js_add(js_call(mix_1648, 3, Vs({ a0_1869, a1_1870, N(t_1886) })), way_1868); (void)a_1887;
float k_1888 = (1.01f + ((fat_1857 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1886)), ((float)(5) * ((float)(1) - t_1886))))); (void)k_1888;
(void)js_mcall(o_1872, W[266], M_push, 1, Vs({ js_mcall(H_1855, W[880], M_none, 2, Vs({ N((cosf(num(a_1887)) * k_1888)), N((sinf(num(a_1887)) * k_1888)) })) })); } }
(void)b245(o_1872, c_1858, UNDEF);
return UNDEF;
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b266(V *E, V p_2927) {
V y_1895 = idx(p_2927, 0); (void)y_1895; V r_1896 = idx(p_2927, 1); (void)r_1896; return js_objlit(KT[270], Vs({ N((float)(0)), N((num(idx(get(E[0], W[828], &C[1067]), 1)) * num(y_1895))), r_1896, N((num(r_1896) * fabsf(num(idx(get(E[0], W[828], &C[1068]), 2))))) }), 4);
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b267(V __1897, V i_1898) {
return i_1898;
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b268(V *E, V e_1899) {
V o_1900 = js_arr(nullptr, 0); (void)o_1900;
{ int i_1901 = 0; (void)i_1901; for (; ((i_1901 < 24)); i_1901++) { float a_1902 = (((float)(i_1901) / (float)(24)) * TAU_1651); (void)a_1902;
(void)js_mcall(o_1900, W[266], M_push, 1, Vs({ js_mcall(E[0], W[880], M_none, 2, Vs({ js_add(get(e_1899, W[216], &C[1070]), (cosf(a_1902) * num(get(e_1899, W[878], &C[1071])))), N((mx((-0.4f), num(get(e_1899, W[92], &C[1072]))) + (sinf(a_1902) * num(get(e_1899, W[686], &C[1073]))))) })) })); } }
return o_1900;
return UNDEF;
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b265(V H_1889, V list_1890, V c_1891) {
V E_1892 = js_mcall(list_1890, W[293], M_map, 1, Vs({ js_fn(w266, Vs({ H_1889 }), 1) })); (void)E_1892;
V order_1893 = js_mcall(E_1892, W[293], M_map, 1, Vs({ js_fn(w267, nullptr, 0) })); (void)order_1893;
if (((num(idx(get(H_1889, W[828], &C[1069]), 2)) < (float)(0)))) { (void)js_mcall(order_1893, W[295], M_reverse, 0, nullptr); }
V el_1894 = js_fn(w268, Vs({ H_1889 }), 1); (void)el_1894;
{ int j_1903 = 0; (void)j_1903; for (; (((float)(j_1903) < js_len(order_1893))); j_1903++) { V e_1904 = idx(E_1892, idx(order_1893, j_1903)); (void)e_1904;
(void)b245(js_call(el_1894, 1, Vs({ e_1904 })), c_1891, N((float)(1)));
if (tru(j_1903)) { V d_1905 = idx(E_1892, idx(order_1893, (j_1903 - 1))); (void)d_1905;
(void)b245(js_arr(Vs({ js_mcall(H_1889, W[880], M_none, 2, Vs({ N((-num(get(d_1905, W[878], &C[1074])))), get(d_1905, W[92], &C[1075]) })), js_mcall(H_1889, W[880], M_none, 2, Vs({ get(d_1905, W[878], &C[1076]), get(d_1905, W[92], &C[1077]) })), js_mcall(H_1889, W[880], M_none, 2, Vs({ get(e_1904, W[878], &C[1078]), get(e_1904, W[92], &C[1079]) })), js_mcall(H_1889, W[880], M_none, 2, Vs({ N((-num(get(e_1904, W[878], &C[1080])))), get(e_1904, W[92], &C[1081]) })) }), 4), c_1891, N((float)(1))); } } }
return UNDEF;
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b278(float v_1935) {
return (((v_1935 < 0.5f)) ? js_call(mix_1648, 3, Vs({ N(0.45f), N((float)(1)), N((v_1935 * (float)(2))) })) : js_call(mix_1648, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1935 * (float)(2)) - (float)(1))) })));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b279(float v_1936) {
return (((v_1936 < 0.5f)) ? js_call(mix_1648, 3, Vs({ N(0.6f), N((float)(1)), N((v_1936 * (float)(2))) })) : js_call(mix_1648, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1936 * (float)(2)) - (float)(1))) })));
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b281(V *E, V at_1950, V n_1951, float step_1952, float w_1953, V more_1954) {
return js_mcall(E[0], W[266], M_push, 1, Vs({ ({ V t_2928 = js_objlit(nullptr, nullptr, 0); js_put(t_2928, W[296], S(W[507])); js_put(t_2928, W[103], at_1950); js_put(t_2928, W[339], n_1951); js_put(t_2928, W[174], N((step_1952 * num(E[1])))); js_put(t_2928, W[832], N(2.4f)); js_put(t_2928, W[98], N((w_1953 * num(E[1])))); js_put(t_2928, W[182], S(W[172])); js_assign(t_2928, more_1954); t_2928; }) }));
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b282(V a_1955, V y_1956, float r_1957) {
if (y_1956.t == T_UNDEF) y_1956 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1955)) * r_1957)), y_1956, N((cosf(num(a_1955)) * r_1957)) }), 3);
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b280(V av_1937, V D_1938) {
V strings_1939 = js_arr(nullptr, 0); (void)strings_1939;
V h_1940 = idx(HAIR_1685, js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[172]) }))); (void)h_1940;
V L_1941 = b278(num(get(get(av_1937, W[172], &C[1082]), W[29], &C[1083]))); (void)L_1941;
V W_1942 = b279(num(get(get(av_1937, W[172], &C[1084]), W[26], &C[1085]))); (void)W_1942;
V T_1943 = get(D_1938, W[507], &C[1086]); (void)T_1943;
V lock_1944 = js_fn(w281, Vs({ strings_1939, T_1943 }), 2); (void)lock_1944;
V around_1945 = js_fn(w282, nullptr, 0); (void)around_1945;
if ((eq(get(h_1940, W[884], &C[1087]), S(W[885])))) { { int i_1958 = 0; (void)i_1958; for (; ((i_1958 < 9)); i_1958++) { V a_1959 = js_call(mix_1648, 3, Vs({ N(1.25f), N((TAU_1651 - 1.25f)), N(((float)(i_1958) / (float)(8))) })); (void)a_1959;
(void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 2, Vs({ a_1959, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1941))), N((0.52f * num(W_1942))), js_objlit(KT[271], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1959)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1959)) * 0.25f)) }), 3), S(W[886]) }), 3) })); } } }
if ((eq(get(h_1940, W[884], &C[1088]), S(W[887])))) { { int i_1960 = 0; (void)i_1960; for (; ((i_1960 < 9)); i_1960++) { V a_1961 = js_call(mix_1648, 3, Vs({ N(1.3f), N((TAU_1651 - 1.3f)), N(((float)(i_1960) / (float)(8))) })); (void)a_1961;
(void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 2, Vs({ a_1961, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1941))), N((0.46f * num(W_1942))), js_objlit(KT[272], Vs({ S(W[119]) }), 1) })); } } }
if ((eq(get(h_1940, W[884], &C[1089]), S(W[888])))) { { int i_1962 = 0; (void)i_1962; for (; ((i_1962 < 6)); i_1962++) { V a_1963 = js_call(mix_1648, 3, Vs({ N(2.1f), N((TAU_1651 - 2.1f)), N(((float)(i_1962) / (float)(5))) })); (void)a_1963;
(void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 2, Vs({ a_1963, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1941))), N((0.46f * num(W_1942))), js_objlit(KT[272], Vs({ S(W[886]) }), 1) })); } } }
if ((eq(get(h_1940, W[884], &C[1090]), S(W[71])))) { (void)js_call(lock_1944, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1941))), N((0.46f * num(W_1942))), js_objlit(KT[273], Vs({ S(W[889]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1940, W[884], &C[1091]), S(W[40]))) || (eq(get(h_1940, W[884], &C[1092]), S(W[890]))))) { bool wave_1964 = eq(get(h_1940, W[884], &C[1093]), S(W[890])); (void)wave_1964;
{ int i_1965 = 0; (void)i_1965; for (; ((i_1965 < 7)); i_1965++) { V a_1966 = js_call(mix_1648, 3, Vs({ N(1.75f), N((TAU_1651 - 1.75f)), N(((float)(i_1965) / (float)(6))) })); (void)a_1966;
(void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 2, Vs({ a_1966, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1941))), N((0.56f * num(W_1942))), js_objlit(KT[272], Vs({ ((wave_1964) ? S(W[119]) : S(W[886])) }), 1) })); } }
{ V l_2929 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2929.t != T_OBJ || l_2929.o->kind != K_ARR) js_bad("for of"); else for (int i_2930 = 0; i_2930 < l_2929.o->n; i_2930++) { V m_1967 = l_2929.o->v[i_2930]; (void)m_1967; { (void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 3, Vs({ N((num(m_1967) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1941))), N((0.36f * num(W_1942))), js_objlit(KT[274], Vs({ ((wave_1964) ? S(W[119]) : S(W[886])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1940, W[884], &C[1094]), S(W[889])))) { (void)js_call(lock_1944, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1941))), N((0.52f * num(W_1942))), js_objlit(KT[275], Vs({ S(W[889]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1940, W[884], &C[1095]), S(W[891])))) { { V l_2932 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2932.t != T_OBJ || l_2932.o->kind != K_ARR) js_bad("for of"); else for (int i_2933 = 0; i_2933 < l_2932.o->n; i_2933++) { V m_1968 = l_2932.o->v[i_2933]; (void)m_1968; { (void)js_call(lock_1944, 5, Vs({ js_arr(Vs({ N((num(m_1968) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1941))), N((0.46f * num(W_1942))), js_objlit(KT[275], Vs({ S(W[889]), js_arr(Vs({ m_1968, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1940, W[884], &C[1096]), S(W[892])))) { { V l_2935 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2935.t != T_OBJ || l_2935.o->kind != K_ARR) js_bad("for of"); else for (int i_2936 = 0; i_2936 < l_2935.o->n; i_2936++) { V m_1969 = l_2935.o->v[i_2936]; (void)m_1969; { (void)js_call(lock_1944, 5, Vs({ js_arr(Vs({ N((num(m_1969) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1941))), N((0.34f * num(W_1942))), js_objlit(KT[274], Vs({ S(W[892]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1940, W[884], &C[1097]), S(W[893])))) { { int i_1970 = 0; (void)i_1970; for (; ((i_1970 < 13)); i_1970++) { V a_1971 = js_call(mix_1648, 3, Vs({ N(1.62f), N((TAU_1651 - 1.62f)), N(((float)(i_1970) / (float)(12))) })); (void)a_1971;
(void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 2, Vs({ a_1971, N((0.02f - (0.25f * (float)((i_1970 % 2))))) })), N((float)(4)), N((0.42f * num(L_1941))), N((0.2f * num(W_1942))), js_objlit(KT[272], Vs({ S(W[893]) }), 1) })); } }
{ V l_2938 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2938.t != T_OBJ || l_2938.o->kind != K_ARR) js_bad("for of"); else for (int i_2939 = 0; i_2939 < l_2938.o->n; i_2939++) { V m_1972 = l_2938.o->v[i_2939]; (void)m_1972; { { V l_2941 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2941.t != T_OBJ || l_2941.o->kind != K_ARR) js_bad("for of"); else for (int i_2942 = 0; i_2942 < l_2941.o->n; i_2942++) { V t_2943 = l_2941.o->v[i_2942]; V a_1973 = idx(t_2943, 0); (void)a_1973; V l_1974 = idx(t_2943, 1); (void)l_1974; { (void)js_call(lock_1944, 5, Vs({ js_call(around_1945, 3, Vs({ N((num(m_1972) * num(a_1973))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1974) * num(L_1941))), N((0.19f * num(W_1942))), js_objlit(KT[274], Vs({ S(W[893]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[197]) })), S(W[620])))) { { V l_2944 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2944.t != T_OBJ || l_2944.o->kind != K_ARR) js_bad("for of"); else for (int i_2945 = 0; i_2945 < l_2944.o->n; i_2945++) { V m_1975 = l_2944.o->v[i_2945]; (void)m_1975; { (void)js_mcall(strings_1939, W[266], M_push, 1, Vs({ js_objlit(KT[276], Vs({ S(W[603]), js_arr(Vs({ N((0.3f + (num(m_1975) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1938, W[807], &C[1098])))) }), 3), N((float)(4)), N((0.36f * num(b279(num(get(get(av_1937, W[197], &C[1099]), W[26], &C[1100])))))), N(2.2f), N((0.36f * num(b279(num(get(get(av_1937, W[197], &C[1101]), W[26], &C[1102])))))), S(W[197]), S(W[894]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[197]) })), S(W[624])))) { { int i_1976 = 0; (void)i_1976; for (; ((i_1976 < 6)); i_1976++) { V x_1977 = js_call(mix_1648, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1976) / (float)(5))) })); (void)x_1977;
(void)js_mcall(strings_1939, W[266], M_push, 1, Vs({ js_objlit(KT[277], Vs({ S(W[603]), js_arr(Vs({ N(((num(x_1977) * num(get(D_1938, W[804], &C[1103]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1938, W[807], &C[1104])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1938, W[802], &C[1105]), get(D_1938, W[801], &C[1106])))) * num(js_call(mix_1648, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1937, W[197], &C[1107]), W[26], &C[1108]) }))))), N(3.2f), N(0.2f), S(W[197]), S(W[895]), N(0.05f), js_arr(Vs({ N((num(x_1977) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[386]) })), S(W[659])))) { (void)js_mcall(strings_1939, W[266], M_push, 1, Vs({ js_objlit(KT[278], Vs({ S(W[245]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[386]), S(W[896]) }), 9) })); }
if ((eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[371]) })), S(W[575])))) { { V l_2947 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2947.t != T_OBJ || l_2947.o->kind != K_ARR) js_bad("for of"); else for (int i_2948 = 0; i_2948 < l_2947.o->n; i_2948++) { V m_1978 = l_2947.o->v[i_2948]; (void)m_1978; { (void)js_mcall(strings_1939, W[266], M_push, 1, Vs({ js_objlit(KT[276], Vs({ S(W[507]), js_arr(Vs({ N((num(m_1978) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[371]), S(W[896]), N((float)(1)) }), 9) })); } } } }
V pants_1946 = js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[379]) })); (void)pants_1946;
bool dress_1947 = eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ av_1937, S(W[375]) })), S(W[431])); (void)dress_1947;
bool skirt_1948 = js_retest("kirt|Kilt|Tutu", pants_1946); (void)skirt_1948;
V hem_1949 = NUL_(); (void)hem_1949;
if (((dress_1947) || (skirt_1948))) { V s_1979 = ((dress_1947) ? get(av_1937, W[375], &C[1109]) : get(av_1937, W[379], &C[1110])); (void)s_1979;
V l_1980 = ((dress_1947) ? js_call(mix_1648, 3, Vs({ N(0.3f), N(0.62f), get(s_1979, W[26], &C[1111]) })) : ((eq(pants_1946, S(W[639]))) ? js_call(mix_1648, 3, Vs({ N(0.6f), N(0.95f), get(s_1979, W[29], &C[1112]) })) : ((eq(pants_1946, S(W[644]))) ? js_call(mix_1648, 3, Vs({ N(0.12f), N(0.3f), get(s_1979, W[29], &C[1113]) })) : ((eq(pants_1946, S(W[643]))) ? js_call(mix_1648, 3, Vs({ N(0.3f), N(0.6f), get(s_1979, W[29], &C[1114]) })) : js_call(mix_1648, 3, Vs({ N(0.22f), N(0.55f), get(s_1979, W[29], &C[1115]) })))))); (void)l_1980;
hem_1949 = js_objlit(KT[279], Vs({ N(((num(idx(get(D_1938, W[191], &C[1116]), 0)) * num(get(D_1938, W[807], &C[1117]))) * 0.9f)), N((((num(idx(get(D_1938, W[191], &C[1118]), 0)) * num(get(D_1938, W[807], &C[1119]))) * ((dress_1947) ? 1.5f : (((eq(pants_1946, S(W[644]))) ? 1.9f : ((eq(pants_1946, S(W[643]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1979, W[26], &C[1120])))))) + 0.15f)), N(((dress_1947) ? 0.55f : 0.4f)), N((num(l_1980) * num(get(D_1938, W[801], &C[1121])))), ((dress_1947) ? S(W[375]) : S(W[379])) }), 5); }
return js_objlit(KT[262], Vs({ strings_1939, hem_1949 }), 2);
return UNDEF;
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b284(V *E, V j_1996) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1996))) + ((num(idx(E[1], j_1996)) - num(idx(E[2], j_1996))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1996))) - ((float)(5) * num(idx(E[0], j_1996)))) + ((float)(4) * num(idx(E[1], j_1996)))) - num(idx(E[4], j_1996))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1996))) - num(idx(E[2], j_1996))) - ((float)(3) * num(idx(E[1], j_1996)))), idx(E[4], j_1996))) * num(E[6]))));
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b236(V *E, V i_1735) {
return N(js_parseint(js_mcall(E[0], W[298], M_slice, 2, Vs({ i_1735, js_add(i_1735, (float)(2)) })), (float)(16)));
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b235(V h_1734) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[293], M_map, 1, Vs({ js_fn(w236, Vs({ h_1734 }), 1) }));
}
static V w235(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b235((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b238(V *E, V v_1741, V i_1742) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_1648, 3, Vs({ v_1741, idx(E[0], i_1742), E[1] }))))), W[898], M_toString, 1, Vs({ N((float)(16)) })), W[899], M_padStart, 2, Vs({ N((float)(2)), S(W[900]) }));
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b237(V a_1736, V b_1737, V k_1738) {
return js_tint(val(a_1736), val(b_1737), val(k_1738));
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b239(V h_1743) {
return num(js_lum(val(h_1743)));
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b240(V h_1747, V k_1748) {
if (k_1748.t == T_UNDEF) k_1748 = N(0.14f); return b237(h_1747, (((b239(h_1747) < 0.16f)) ? S(W[901]) : S(W[902])), k_1748);
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b283(V s_1981, V c_1982) {
V p_1983 = js_mcall(get(s_1981, W[700], &C[1122]), W[293], M_map, 1, Vs({ at_1667 })); (void)p_1983;
float n_1984 = js_len(p_1983); (void)n_1984;
float w_1985 = (num(get(s_1981, W[98], &C[1123])) * num(S_1664)); (void)w_1985;
if (((n_1984 < (float)(2)))) { return UNDEF; }
V q_1986 = js_arr(nullptr, 0); (void)q_1986;
{ int i_1987 = 0; (void)i_1987; for (; (((float)(i_1987) < (n_1984 - (float)(1)))); i_1987++) { V a_1988 = idx(p_1983, mx((float)(0), (float)((i_1987 - 1)))); (void)a_1988;
V b_1989 = idx(p_1983, i_1987); (void)b_1989;
V d_1990 = idx(p_1983, (i_1987 + 1)); (void)d_1990;
V e_1991 = idx(p_1983, mn((n_1984 - (float)(1)), (float)((i_1987 + 2)))); (void)e_1991;
{ int k_1992 = 0; (void)k_1992; for (; ((k_1992 < 4)); k_1992++) { float t_1993 = ((float)(k_1992) / (float)(4)); (void)t_1993;
float u_1994 = (t_1993 * t_1993); (void)u_1994;
float v_1995 = (u_1994 * t_1993); (void)v_1995;
(void)js_mcall(q_1986, W[266], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w284, Vs({ b_1989, d_1990, a_1988, val(t_1993), e_1991, val(u_1994), val(v_1995) }), 7) })) })); } } } }
(void)js_mcall(q_1986, W[266], M_push, 1, Vs({ idx(p_1983, (n_1984 - (float)(1))) }));
if ((eq(get(s_1981, W[116], &C[1124]), S(W[119])))) { { int i_1997 = 1; (void)i_1997; for (; (((float)(i_1997) < js_len(q_1986))); i_1997++) { V d_1998 = js_arr(Vs({ N((num(idx(idx(q_1986, i_1997), 0)) - num(idx(idx(q_1986, (i_1997 - 1)), 0)))), N((num(idx(idx(q_1986, i_1997), 1)) - num(idx(idx(q_1986, (i_1997 - 1)), 1)))) }), 2); (void)d_1998;
float l_1999 = ({ auto t_2950 = ({ V t_2951 = ({ V t_2952 = js_arr(nullptr, 0); js_push_all(t_2952, d_1998); t_2952; }); js_hypot(t_2951.o->n, t_2951.o->v); }); tru(t_2950) ? t_2950 : (float)(1); }); (void)l_1999;
float k_2000 = ((sinf(((float)(i_1997) * 1.05f)) * w_1985) * 0.3f); (void)k_2000;
setidx(q_1986, i_1997, js_arr(Vs({ N((num(idx(idx(q_1986, i_1997), 0)) - ((num(idx(d_1998, 1)) / l_1999) * k_2000))), js_add(idx(idx(q_1986, i_1997), 1), ((num(idx(d_1998, 0)) / l_1999) * k_2000)) }), 2)); } } }
if ((eq(get(s_1981, W[116], &C[1125]), S(W[889])))) { { int i_2001 = 1; (void)i_2001; for (; (((float)(i_2001) < js_len(q_1986))); i_2001++) { (void)b244(js_arr(Vs({ idx(q_1986, (i_2001 - 1)), idx(q_1986, i_2001) }), 2), N(((w_1985 * (0.55f + (0.9f * sinf((PI_1650 * mn((float)(1), ((((float)(i_2001) / js_len(q_1986)) * 0.78f) + 0.12f))))))) * ((((float)(i_2001) > (js_len(q_1986) - (float)(5)))) ? 0.72f : (float)(1)))), c_1982, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1981, W[116], &C[1126]), S(W[892])))) { { int i_2002 = 0; (void)i_2002; for (; (((float)(i_2002) < js_len(q_1986))); ({ auto t_2953 = (i_2002 + 2); i_2002 = t_2953; t_2953; })) { (void)b246(idx(idx(q_1986, i_2002), 0), idx(idx(q_1986, i_2002), 1), N((w_1985 * 0.56f)), (tru((i_2002 % 4)) ? c_1982 : b240(c_1982, N(0.12f)))); } }
(void)b246(idx(idx(p_1983, (n_1984 - (float)(1))), 0), idx(idx(p_1983, (n_1984 - (float)(1))), 1), N((w_1985 * 0.36f)), b240(c_1982, N(0.3f)));
return UNDEF; }
(void)b244(q_1986, N(w_1985), c_1982, UNDEF);
return UNDEF;
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b286(V *E, V j_2016) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_2016))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_2016)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_2016))));
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b287(V *E, V j_2020) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_2020))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_2020)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_2020))));
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b285(V tips_2003, V base_2004, float bend_2005) {
V o_2006 = js_arr(nullptr, 0); (void)o_2006;
{ int i_2007 = 0; (void)i_2007; for (; (((float)(i_2007) < js_len(tips_2003))); i_2007++) { V t_2008 = idx(tips_2003, i_2007); (void)t_2008;
V a_2009 = idx(base_2004, i_2007); (void)a_2009;
V b_2010 = idx(base_2004, (i_2007 + 1)); (void)b_2010;
V m_2011 = js_arr(Vs({ N(((num(js_add(idx(a_2009, 0), idx(t_2008, 0))) / (float)(2)) + ((bend_2005 * (num(idx(t_2008, 1)) - num(idx(a_2009, 1)))) * 0.25f))), N(((num(js_add(idx(a_2009, 1), idx(t_2008, 1))) / (float)(2)) - ((bend_2005 * (num(idx(t_2008, 0)) - num(idx(a_2009, 0)))) * 0.25f))) }), 2); (void)m_2011;
V n_2012 = js_arr(Vs({ N(((num(js_add(idx(b_2010, 0), idx(t_2008, 0))) / (float)(2)) + ((bend_2005 * (num(idx(t_2008, 1)) - num(idx(b_2010, 1)))) * 0.3f))), N(((num(js_add(idx(b_2010, 1), idx(t_2008, 1))) / (float)(2)) - ((bend_2005 * (num(idx(t_2008, 0)) - num(idx(b_2010, 0)))) * 0.3f))) }), 2); (void)n_2012;
{ int k_2013 = 0; (void)k_2013; for (; ((k_2013 <= 6)); k_2013++) { float s_2014 = ((float)(k_2013) / (float)(6)); (void)s_2014;
float u_2015 = ((float)(1) - s_2014); (void)u_2015;
(void)js_mcall(o_2006, W[266], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w286, Vs({ val(u_2015), a_2009, val(s_2014), m_2011, t_2008 }), 5) })) })); } }
{ int k_2017 = 1; (void)k_2017; for (; ((k_2017 <= 6)); k_2017++) { float s_2018 = ((float)(k_2017) / (float)(6)); (void)s_2018;
float u_2019 = ((float)(1) - s_2018); (void)u_2019;
(void)js_mcall(o_2006, W[266], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[293], M_map, 1, Vs({ js_fn(w287, Vs({ val(u_2019), t_2008, val(s_2018), n_2012, b_2010 }), 5) })) })); } } } }
return o_2006;
return UNDEF;
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b289(V *E, V v_2033) {
return ((tru(E[0])) ? N(mn(num(v_2033), 0.5f)) : v_2033);
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b290(V *E, V t_2088) {
return js_arr(Vs({ N((num(idx(t_2088, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_2088, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b291(V *E, V t_2089) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ N(((num(idx(t_2089, 0)) * num(E[1])) / 1.1f)), idx(t_2089, 1) }));
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b292(V *E, V t_2092, V i_2093) {
V b_2094 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_1692, i_2093), 0), idx(idx(BASE_1692, js_add(i_2093, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_1692, i_2093), 1), idx(idx(BASE_1692, js_add(i_2093, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_2094;
return js_arr(Vs({ js_add(idx(b_2094, 0), ((num(idx(t_2092, 0)) - num(idx(b_2094, 0))) * num(E[0]))), js_add(idx(b_2094, 1), ((num(idx(t_2092, 1)) - num(idx(b_2094, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b293(V *E, V t_2095) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ N((((num(idx(t_2095, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_2095, 1)) * num(E[2])) / 1.02f)) }));
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b294(V *E, V t_2096, V i_2097) {
return js_arr(Vs({ idx(t_2096, 0), js_call(mix_1648, 3, Vs({ idx(idx(FRONT_1694, i_2097), 1), idx(t_2096, 1), js_call(cl_1649, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b295(V *E, V t_2098) {
V q_2099 = js_mcall(E[0], W[881], M_none, 3, Vs({ idx(t_2098, 0), idx(t_2098, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_2098, 0)) * num(idx(t_2098, 0)))) - (num(idx(t_2098, 1)) * num(idx(t_2098, 1))))))) })); (void)q_2099;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2099, 0), idx(q_2099, 1) }));
return UNDEF;
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b296(V *E, V t_2102) {
V q_2103 = js_mcall(E[0], W[881], M_none, 3, Vs({ idx(t_2102, 0), idx(t_2102, 1), idx(t_2102, 2) })); (void)q_2103;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2103, 0), idx(q_2103, 1) }));
return UNDEF;
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b270(V a_1919, V b_1920) {
return js_arr(Vs({ N((num(js_add(idx(a_1919, 0), idx(b_1920, 0))) / (float)(2))), N((num(js_add(idx(a_1919, 1), idx(b_1920, 1))) / (float)(2))) }), 2);
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b269(V p_1906, float n_1907) {
V o_1908 = js_arr(nullptr, 0); (void)o_1908;
float N_1909 = js_len(p_1906); (void)N_1909;
{ int i_1910 = 0; (void)i_1910; for (; (((float)(i_1910) < N_1909)); i_1910++) { V a_1911 = idx(p_1906, fmodf((((float)(i_1910) + N_1909) - (float)(1)), N_1909)); (void)a_1911;
V b_1912 = idx(p_1906, i_1910); (void)b_1912;
V c_1913 = idx(p_1906, fmodf((float)((i_1910 + 1)), N_1909)); (void)c_1913;
V m_1914 = b270(a_1911, b_1912); (void)m_1914;
V e_1915 = b270(b_1912, c_1913); (void)e_1915;
{ int k_1916 = 0; (void)k_1916; for (; (((float)(k_1916) < n_1907)); k_1916++) { float t_1917 = ((float)(k_1916) / n_1907); (void)t_1917;
float u_1918 = ((float)(1) - t_1917); (void)u_1918;
(void)js_mcall(o_1908, W[266], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1918 * u_1918) * num(idx(m_1914, 0))) + ((((float)(2) * u_1918) * t_1917) * num(idx(b_1912, 0)))) + ((t_1917 * t_1917) * num(idx(e_1915, 0))))), N(((((u_1918 * u_1918) * num(idx(m_1914, 1))) + ((((float)(2) * u_1918) * t_1917) * num(idx(b_1912, 1)))) + ((t_1917 * t_1917) * num(idx(e_1915, 1))))) }), 2) })); } } } }
return o_1908;
return UNDEF;
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b288(V B_2021, V H_2022, V back_2023) {
V h_2024 = idx(HAIR_1685, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2021, W[812], &C[1127]), S(W[172]) }))); (void)h_2024;
V c_2025 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2021, W[812], &C[1128]), S(W[172]) })); (void)c_2025;
V hat_2026 = idx(HATS_1686, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2021, W[812], &C[1129]), S(W[171]) }))); (void)hat_2026;
V L_2027 = b278(num(get(get(get(B_2021, W[812], &C[1130]), W[172], &C[1131]), W[29], &C[1132]))); (void)L_2027;
V W_2028 = b279(num(get(get(get(B_2021, W[812], &C[1133]), W[172], &C[1134]), W[26], &C[1135]))); (void)W_2028;
bool low_2029 = eq(hat_2026, N((float)(1))); (void)low_2029;
float fat_2030 = ((float)(1) + ((num(({ auto t_2955 = get(h_2024, W[903], &C[1136]); tru(t_2955) ? t_2955 : N((float)(1)); })) - (float)(1)) * num(W_2028))); (void)fat_2030;
V F_2031 = js_fn(w289, Vs({ val(low_2029) }), 1); (void)F_2031;
bool front_2032 = (num(idx(get(H_2022, W[830], &C[1137]), 2)) >= (float)(0)); (void)front_2032;
if (tru(get(h_2024, W[904], &C[1138]))) { float R_2034 = ((1.18f + (0.42f * num(L_2027))) * ((low_2029) ? 0.92f : (float)(1))); (void)R_2034;
V q_2035 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((float)(0)), N(((low_2029) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_2035;
V o_2036 = js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(q_2035, 0), idx(q_2035, 1) })); (void)o_2036;
if ((eq(back_2023, B(front_2032)))) { (void)b246(idx(o_2036, 0), idx(o_2036, 1), N(((R_2034 * (0.8f + (0.2f * num(W_2028)))) * num(get(H_2022, W[879], &C[1139])))), c_2025); } }
{ V l_2956 = ({ auto t_2959 = get(h_2024, W[905], &C[1140]); tru(t_2959) ? t_2959 : js_arr(nullptr, 0); }); if (l_2956.t != T_OBJ || l_2956.o->kind != K_ARR) js_bad("for of"); else for (int i_2957 = 0; i_2957 < l_2956.o->n; i_2957++) { V t_2958 = l_2956.o->v[i_2957]; V x_2037 = idx(t_2958, 0); (void)x_2037; V y_2038 = idx(t_2958, 1); (void)y_2038; V z_2039 = idx(t_2958, 2); (void)z_2039; V r_2040 = idx(t_2958, 3); (void)r_2040; { if (((low_2029) && ((num(y_2038) > 0.5f)))) { continue; }
float k_2041 = (num(r_2040) * num(W_2028)); (void)k_2041;
V q_2042 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((num(x_2037) * ((float)(1) + (0.25f * (num(W_2028) - (float)(1)))))), js_add(y_2038, ((num(W_2028) - (float)(1)) * 0.3f)), z_2039 })); (void)q_2042;
V o_2043 = js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(q_2042, 0), idx(q_2042, 1) })); (void)o_2043;
if ((eq(B((num(idx(q_2042, 2)) < (float)(0))), back_2023))) { (void)b246(idx(o_2043, 0), idx(o_2043, 1), N((k_2041 * num(get(H_2022, W[879], &C[1141])))), b240(c_2025, N(0.06f))); } } } }
if (tru(get(h_2024, W[906], &C[1142]))) { float R_2044 = (0.27f * num(W_2028)); (void)R_2044;
float far_2045 = ((float)(1) + (0.1f * num(L_2027))); (void)far_2045;
{ int k_2046 = 0; (void)k_2046; for (; ((k_2046 < 3)); k_2046++) { V y_2047 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_2046); (void)y_2047;
V n_2048 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_2046); (void)n_2048;
if (((low_2029) && tru(k_2046))) { break; }
{ int i_2049 = 0; (void)i_2049; for (; (((float)(i_2049) < num(n_2048))); i_2049++) { float a_2050 = ((((float)(i_2049) / num(n_2048)) * TAU_1651) + ((float)(k_2046) * 0.3f)); (void)a_2050;
float r_2051 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_2047) * num(y_2047))))) * far_2045) + ((((float)(k_2046) == (float)(1))) ? 0.1f : (float)(0))); (void)r_2051;
float lower_2052 = ((((fabsf((((a_2050 > PI_1650)) ? (a_2050 - TAU_1651) : a_2050)) > 1.2f)) && (((float)(k_2046) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_2052;
V q_2053 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((sinf(a_2050) * (r_2051 + (lower_2052 * 0.4f)))), N(((num(y_2047) - lower_2052) + ((((float)(k_2046) == (float)(2))) ? (0.12f * num(L_2027)) : (float)(0)))), N((cosf(a_2050) * (r_2051 + (lower_2052 * 0.4f)))) })); (void)q_2053;
if ((eq(B((num(idx(q_2053, 2)) < (float)(0))), back_2023))) { V o_2054 = js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(q_2053, 0), idx(q_2053, 1) })); (void)o_2054;
(void)b246(idx(o_2054, 0), idx(o_2054, 1), N((((R_2044 * ((((float)(k_2046) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_1648, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_2021, W[812], &C[1143]), W[172], &C[1144]), W[29], &C[1145]) })))) * num(get(H_2022, W[879], &C[1146])))), c_2025); } } } } } }
if ((tru(get(h_2024, W[907], &C[1147])) && !(low_2029))) { float d_2055 = ((num(L_2027) * 0.5f) * (0.7f + (0.3f * num(W_2028)))); (void)d_2055;
{ V l_2960 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2960.t != T_OBJ || l_2960.o->kind != K_ARR) js_bad("for of"); else for (int i_2961 = 0; i_2961 < l_2960.o->n; i_2961++) { V t_2962 = l_2960.o->v[i_2961]; V y_2056 = idx(t_2962, 0); (void)y_2056; V n_2057 = idx(t_2962, 1); (void)n_2057; { { int i_2058 = 0; (void)i_2058; for (; (((float)(i_2058) < num(n_2057))); i_2058++) { V a_2059 = js_add((((float)(i_2058) / num(n_2057)) * TAU_1651), y_2056); (void)a_2059;
float k_2060 = sqrtf(((float)(1) - (num(y_2056) * num(y_2056)))); (void)k_2060;
float ff_2061 = (cosf(num(a_2059)) * k_2060); (void)ff_2061;
V q_2062 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((sinf(num(a_2059)) * k_2060)), y_2056, N(ff_2061) })); (void)q_2062;
if (((!eq(B((num(idx(q_2062, 2)) < (float)(0))), back_2023)) || (((num(y_2056) < 0.5f)) && ((ff_2061 > 0.3f))))) { continue; }
float t_2063 = ((float)(1) + d_2055); (void)t_2063;
V tip_2064 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N(((sinf(num(a_2059)) * k_2060) * t_2063)), N(((num(y_2056) * t_2063) + (0.1f * d_2055))), N((ff_2061 * t_2063)) })); (void)tip_2064;
V p_2065 = js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(tip_2064, 0), idx(tip_2064, 1) })); (void)p_2065;
V m_2066 = js_mcall(H_2022, W[880], M_none, 2, Vs({ N((num(idx(q_2062, 0)) * 0.96f)), N((num(idx(q_2062, 1)) * 0.96f)) })); (void)m_2066;
V v_2067 = js_arr(Vs({ N((num(idx(p_2065, 0)) - num(idx(m_2066, 0)))), N((num(idx(p_2065, 1)) - num(idx(m_2066, 1)))) }), 2); (void)v_2067;
float l_2068 = ({ auto t_2963 = ({ V t_2964 = ({ V t_2965 = js_arr(nullptr, 0); js_push_all(t_2965, v_2067); t_2965; }); js_hypot(t_2964.o->n, t_2964.o->v); }); tru(t_2963) ? t_2963 : (float)(1); }); (void)l_2068;
float w_2069 = ((0.24f * num(W_2028)) * num(get(H_2022, W[879], &C[1148]))); (void)w_2069;
V e_2070 = js_arr(Vs({ N((((-num(idx(v_2067, 1))) / l_2068) * w_2069)), N(((num(idx(v_2067, 0)) / l_2068) * w_2069)) }), 2); (void)e_2070;
(void)b245(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_2066, 0), idx(e_2070, 0)), js_add(idx(m_2066, 1), idx(e_2070, 1)) }), 2), p_2065, js_arr(Vs({ N((num(idx(m_2066, 0)) - num(idx(e_2070, 0)))), N((num(idx(m_2066, 1)) - num(idx(e_2070, 1)))) }), 2) }), 3), c_2025, N((0.06f * num(get(H_2022, W[879], &C[1149]))))); } } } } } }
if ((tru(get(h_2024, W[908], &C[1150])) && !(low_2029))) { V o_2071 = js_arr(nullptr, 0); (void)o_2071;
{ int i_2072 = 0; (void)i_2072; for (; ((i_2072 <= 10)); i_2072++) { V a_2073 = js_call(mix_1648, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_2072) / (float)(10))) })); (void)a_2073;
float y_2074 = cosf(num(a_2073)); (void)y_2074;
float z_2075 = (-sinf(num(a_2073))); (void)z_2075;
float t_2076 = ((float)(1) + ((0.55f * num(L_2027)) * (0.75f + (0.25f * (float)((i_2072 % 2)))))); (void)t_2076;
V q_2077 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((float)(0)), N((y_2074 * 0.97f)), N((z_2075 * 0.97f)) })); (void)q_2077;
V s_2078 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((float)(0)), N((y_2074 * t_2076)), N((z_2075 * t_2076)) })); (void)s_2078;
(void)js_mcall(o_2071, W[266], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(q_2077, 0), idx(q_2077, 1) })), js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(s_2078, 0), idx(s_2078, 1) })), idx(q_2077, 2) }), 3) })); } }
{ int i_2079 = 0; (void)i_2079; for (; (((float)(i_2079) < js_len(o_2071))); i_2079++) { if ((eq(B((num(idx(idx(o_2071, i_2079), 2)) < (float)(0))), back_2023))) { (void)b244(js_arr(Vs({ idx(idx(o_2071, i_2079), 0), idx(idx(o_2071, i_2079), 1) }), 2), N(((0.27f * num(W_2028)) * num(get(H_2022, W[879], &C[1151])))), c_2025, UNDEF); } } }
if (!tru(back_2023)) { { int i_2080 = 1; (void)i_2080; for (; (((float)(i_2080) < js_len(o_2071))); i_2080++) { if ((((num(idx(idx(o_2071, i_2080), 2)) >= (-0.1f))) && ((num(idx(idx(o_2071, (i_2080 - 1)), 2)) >= (-0.1f))))) { (void)b244(js_arr(Vs({ idx(idx(o_2071, (i_2080 - 1)), 0), idx(idx(o_2071, i_2080), 0) }), 2), N(((0.3f * num(W_2028)) * num(get(H_2022, W[879], &C[1152])))), c_2025, UNDEF); } } } } }
if (tru(back_2023)) { return UNDEF; }
if ((tru(get(h_2024, W[107], &C[1153])) && (!eq(get(h_2024, W[107], &C[1154]), S(W[909]))))) { (void)b260(H_2022, idx(LINE_1684, get(h_2024, W[107], &C[1155])), fat_2030, (tru(get(h_2024, W[910], &C[1156])) ? b237(({ auto t_2966 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2021, W[812], &C[1157]), S(W[354]) })); tru(t_2966) ? c_2025 : t_2966; }), idx(get(get(P_1639, W[672], &C[1158]), W[493], &C[1159]), get(get(get(B_2021, W[812], &C[1160]), W[354], &C[1161]), W[353], &C[1162])), N(0.35f)) : c_2025), UNDEF); }
if (tru(get(h_2024, W[911], &C[1163]))) { (void)b260(H_2022, get(LINE_1684, W[912], &C[1164]), 1.015f, b237(c_2025, idx(get(get(P_1639, W[672], &C[1165]), W[493], &C[1166]), get(get(get(B_2021, W[812], &C[1167]), W[354], &C[1168]), W[353], &C[1169])), N(0.55f)), UNDEF);
(void)b260(H_2022, get(LINE_1684, W[311], &C[1170]), fat_2030, c_2025, UNDEF); }
if (tru(get(h_2024, W[208], &C[1171]))) { { int k_2081 = (-4); (void)k_2081; for (; ((k_2081 <= 4)); k_2081++) { V o_2082 = js_arr(nullptr, 0); (void)o_2082;
{ int i_2083 = 0; (void)i_2083; for (; ((i_2083 <= 10)); i_2083++) { V a_2084 = js_call(mix_1648, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_2083) / (float)(10))) })); (void)a_2084;
float x_2085 = ((float)(k_2081) * 0.2f); (void)x_2085;
float e_2086 = sqrtf(mx((float)(0), ((float)(1) - (x_2085 * x_2085)))); (void)e_2086;
V q_2087 = js_mcall(H_2022, W[881], M_none, 3, Vs({ N((x_2085 * 1.02f)), N(((cosf(num(a_2084)) * e_2086) * 1.03f)), N(((sinf(num(a_2084)) * e_2086) * 1.03f)) })); (void)q_2087;
if (((num(idx(q_2087, 2)) > (float)(0)))) { (void)js_mcall(o_2082, W[266], M_push, 1, Vs({ js_mcall(H_2022, W[880], M_none, 2, Vs({ idx(q_2087, 0), idx(q_2087, 1) })) })); } } }
(void)b244(o_2082, N(((0.05f * num(W_2028)) * num(get(H_2022, W[879], &C[1172])))), b237(c_2025, idx(get(get(P_1639, W[672], &C[1173]), W[493], &C[1174]), get(get(get(B_2021, W[812], &C[1175]), W[354], &C[1176]), W[353], &C[1177])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_2024, W[913], &C[1178])) && !(low_2029))) { (void)b245(js_mcall(b285(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[293], M_map, 1, Vs({ js_fn(w290, Vs({ L_2027 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[293], M_map, 1, Vs({ js_fn(w291, Vs({ H_2022, val(fat_2030) }), 2) })), c_2025, UNDEF); }
if (tru(get(h_2024, W[914], &C[1179]))) { int m_2090 = (tru(get(H_2022, W[883], &C[1180])) ? (-1) : 1); (void)m_2090;
if (!(low_2029)) { V T_2091 = js_mcall(TIPS_1693, W[293], M_map, 1, Vs({ js_fn(w292, Vs({ L_2027 }), 1) })); (void)T_2091;
(void)b245(js_mcall(js_mcall(b285(T_2091, BASE_1692, (float)((-1))), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[293], M_map, 1, Vs({ js_fn(w293, Vs({ H_2022, val(m_2090), val(fat_2030) }), 3) })), c_2025, UNDEF); }
if (((num(idx(get(H_2022, W[830], &C[1181]), 2)) > 0.1f))) { (void)b245(js_mcall(js_mcall(b285(js_mcall(DROP_1695, W[293], M_map, 1, Vs({ js_fn(w294, Vs({ L_2027 }), 1) })), FRONT_1694, (-0.6f)), W[294], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[293], M_map, 1, Vs({ js_fn(w295, Vs({ H_2022 }), 1) })), c_2025, UNDEF); } }
if (((tru(get(h_2024, W[915], &C[1182])) && !(low_2029)) && ((num(idx(get(H_2022, W[830], &C[1183]), 2)) > (-0.4f))))) { float k_2100 = (num(L_2027) * 0.9f); (void)k_2100;
V o_2101 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_2100))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_2100))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_2100))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[293], M_map, 1, Vs({ js_fn(w296, Vs({ H_2022 }), 1) })); (void)o_2101;
(void)b245(b269(o_2101, (float)(4)), c_2025, UNDEF); }
return UNDEF;
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b299(V c_2109, V w_2110, V p_2967) {
V p_2111 = p_2967; (void)p_2111; (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ idx(p_2111, 0), idx(p_2111, 1) }));
if (((js_len(p_2111) == (float)(6)))) { (void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ idx(p_2111, 2), idx(p_2111, 3), idx(p_2111, 4), idx(p_2111, 5) })); } else { if (((js_len(p_2111) == (float)(8)))) { (void)({ V t_2968 = g_1663; V t_2969 = ({ V t_2970 = js_arr(nullptr, 0); js_push_all(t_2970, js_mcall(p_2111, W[298], M_slice, 1, Vs({ N((float)(2)) }))); t_2970; }); js_mcall(t_2968, W[321], M_bezierCurveTo, t_2969.o->n, t_2969.o->v); }); } else { { int i_2112 = 2; (void)i_2112; for (; (((float)(i_2112) < js_len(p_2111))); ({ auto t_2971 = (i_2112 + 2); i_2112 = t_2971; t_2971; })) { (void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ idx(p_2111, i_2112), idx(p_2111, (i_2112 + 1)) })); } } } }
set(g_1663, W[259], w_2110, &C[1184]);
set(g_1663, W[261], c_2109, &C[1185]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr);
return UNDEF;
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b301(float r_2118) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)(0)), N((r_2118 * 0.9f)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N(((-r_2118) * 1.5f)), N(((-r_2118) * 0.1f)), N(((-r_2118) * 0.8f)), N(((-r_2118) * 1.15f)), N((float)(0)), N(((-r_2118) * 0.42f)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N((r_2118 * 0.8f)), N(((-r_2118) * 1.15f)), N((r_2118 * 1.5f)), N(((-r_2118) * 0.1f)), N((float)(0)), N((r_2118 * 0.9f)) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
return UNDEF;
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b241(V h_1749) {
return (((b239(h_1749) < 0.45f)) ? PALE_1655 : DARK_1653);
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b300(float r_2113, float k_2114) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
{ int i_2115 = 0; (void)i_2115; for (; ((i_2115 < 10)); i_2115++) { float a_2116 = ((((float)(i_2115) / (float)(10)) * TAU_1651) - (PI_1650 / (float)(2))); (void)a_2116;
float q_2117 = (tru((i_2115 % 2)) ? (r_2113 * k_2114) : r_2113); (void)q_2117;
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((cosf(a_2116) * q_2117)), N((sinf(a_2116) * q_2117)) })); } }
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b302(V kind_2119, V m_2120, V c_2121, V skin_2122, float shut_2123, V look_2124) {
V lid_2125 = b240(skin_2122, N(0.5f)); (void)lid_2125;
V ink_2126 = (((b239(skin_2122) < 0.3f)) ? PALE_1655 : DARK_1653); (void)ink_2126;
if ((eq(kind_2119, S(W[517])))) { if (((num(m_2120) > (float)(0)))) { shut_2123 = (float)(1); }
kind_2119 = S(W[361]); }
if ((eq(kind_2119, S(W[515])))) { (void)b299(ink_2126, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_2123 > 0.75f))) { (void)b299(ink_2126, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_2123 * 0.9f))) }));
V x_2127 = val((num(idx(look_2124, 0)) * 0.28f)); (void)x_2127; V y_2128 = val((num(idx(look_2124, 1)) * 0.28f)); (void)y_2128;
if ((eq(kind_2119, S(W[363])))) { if (((fabsf((b239(c_2121) - b239(skin_2122))) < 0.22f))) { (void)b246(N((float)(0)), N((float)(0)), N(1.16f), (((b239(c_2121) < 0.5f)) ? PALE_1655 : DARK_1653)); }
(void)b246(N((float)(0)), N((float)(0)), N((float)(1)), c_2121);
(void)b246(x_2127, y_2128, N(0.44f), (((b239(c_2121) < 0.6f)) ? PALE_1655 : DARK_1653)); } else { if ((eq(kind_2119, S(W[514])))) { if (((fabsf((b239(c_2121) - b239(skin_2122))) < 0.15f))) { (void)b246(N((float)(0)), N((float)(0)), N(0.72f), PALE_1655); }
(void)b246(x_2127, y_2128, N(0.55f), c_2121); } else { if ((eq(kind_2119, S(W[518])))) { (void)b301(1.25f);
set(g_1663, W[260], c_2121, &C[1186]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } else { if ((eq(kind_2119, S(W[519])))) { (void)b246(N((float)(0)), N((float)(0)), N((float)(1)), PALE_1655);
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
{ int i_2129 = 0; (void)i_2129; for (; ((i_2129 <= 40)); i_2129++) { float a_2130 = ((((float)(i_2129) / (float)(40)) * 4.6f) * PI_1650); (void)a_2130;
float q_2131 = ((0.85f * (float)(i_2129)) / (float)(40)); (void)q_2131;
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((cosf(a_2130) * q_2131)), N((sinf(a_2130) * q_2131)) })); } }
set(g_1663, W[259], val(0.17f), &C[1187]);
set(g_1663, W[261], c_2121, &C[1188]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); } else { if ((eq(kind_2119, S(W[520])))) { (void)b246(N((float)(0)), N((float)(0)), N((float)(1)), c_2121);
{ V l_2972 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2972.t != T_OBJ || l_2972.o->kind != K_ARR) js_bad("for of"); else for (int i_2973 = 0; i_2973 < l_2972.o->n; i_2973++) { V t_2974 = l_2972.o->v[i_2973]; V a_2132 = idx(t_2974, 0); (void)a_2132; V b_2133 = idx(t_2974, 1); (void)b_2133; { (void)b246(a_2132, b_2133, N(0.16f), b241(c_2121)); } } } } else { if ((eq(kind_2119, S(W[516])))) { (void)b300(1.3f, 0.45f);
set(g_1663, W[259], val(0.2f), &C[1189]);
set(g_1663, W[260], ({ auto t_2975 = c_2121; set(g_1663, W[261], t_2975, &C[1190]); t_2975; }), &C[1191]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); } else { bool almond_2134 = ((eq(kind_2119, S(W[423]))) || (eq(kind_2119, S(W[425])))); (void)almond_2134;
float R_2135 = ((eq(kind_2119, S(W[424]))) ? 1.28f : (float)(1)); (void)R_2135;
if ((almond_2134)) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_2120) * 0.22f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_2120)) * 0.22f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_2120) * 0.22f)) }));
set(g_1663, W[260], PALE_1655, &C[1192]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[274], M_clip, 0, nullptr); } else { (void)b246(N((float)(0)), N((float)(0)), N(R_2135), PALE_1655); }
if ((eq(kind_2119, S(W[425])))) { (void)b246(x_2127, y_2128, N(0.8f), c_2121);
(void)b247(x_2127, y_2128, N(0.2f), N(0.66f), N((float)(0)), DARK_1653); } else { (void)b246(x_2127, y_2128, N(((eq(kind_2119, S(W[424]))) ? 0.92f : 0.62f)), c_2121);
(void)b246(x_2127, y_2128, N(((eq(kind_2119, S(W[424]))) ? 0.5f : 0.32f)), (((b239(c_2121) < 0.2f)) ? S(W[916]) : DARK_1653));
(void)b246(N((num(x_2127) - (0.22f * R_2135))), N((num(y_2128) - (0.26f * R_2135))), N((0.17f * R_2135)), PALE_1655); } } } } } } }
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
if ((eq(kind_2119, S(W[392])))) { { V l_2976 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2976.t != T_OBJ || l_2976.o->kind != K_ARR) js_bad("for of"); else for (int i_2977 = 0; i_2977 < l_2976.o->n; i_2977++) { V t_2978 = l_2976.o->v[i_2977]; V a_2136 = idx(t_2978, 0); (void)a_2136; V l_2137 = idx(t_2978, 1); (void)l_2137; { V q_2138 = (((num(m_2120) > (float)(0))) ? a_2136 : N((PI_1650 - num(a_2136)))); (void)q_2138;
(void)b299(ink_2126, N(0.17f), js_arr(Vs({ N((cosf(num(q_2138)) * 1.02f)), N((sinf(num(q_2138)) * 1.02f)), N((cosf(num(q_2138)) * num(js_add(1.02f, l_2137)))), N(((sinf(num(q_2138)) * num(js_add(1.02f, l_2137))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_2119, S(W[423]))) || (eq(kind_2119, S(W[392]))))) { (void)b299(ink_2126, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_2119, S(W[423]))) ? (num(m_2120) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_2119, S(W[423]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_2119, S(W[423]))) ? ((-num(m_2120)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_2119, S(W[521])))) { (void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ m_2120, N((float)(1)) }));
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], skin_2122, &C[1193]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)b299(ink_2126, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr); }
if ((eq(kind_2119, S(W[513])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_1650), N(TAU_1651) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], b240(skin_2122, N(0.16f)), &C[1194]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)b299(lid_2125, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b303(V kind_2139, V m_2140, V c_2141) {
V b_2142 = idx(js_objlit(KT[280], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_2139); (void)b_2142;
if (!tru(b_2142)) { return UNDEF; }
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ m_2140, N((float)(1)) }));
if ((eq(kind_2139, S(W[365])))) { (void)b299(c_2141, idx(b_2142, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b299(c_2141, idx(b_2142, 0), js_arr(Vs({ N(((eq(kind_2139, S(W[527]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_2142, 2), ((eq(kind_2139, S(W[527]))) ? 0.06f : (float)(0))), idx(b_2142, 3), idx(b_2142, 4), idx(b_2142, 5), idx(b_2142, 6) }), 6)); }
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b304(V kind_2143, V c_2144, V dark_2145) {
if ((eq(kind_2143, S(W[366])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.09f), c_2144); }
if ((eq(kind_2143, S(W[429])))) { (void)b299(c_2144, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_2143, S(W[430])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], ({ auto t_2979 = c_2144; set(g_1663, W[261], t_2979, &C[1195]); t_2979; }), &C[1196]);
set(g_1663, W[259], val(0.06f), &C[1197]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
if ((eq(kind_2143, S(W[396])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_1663, W[260], c_2144, &C[1198]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); }
if ((eq(kind_2143, S(W[509])))) { (void)b247(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_2144);
(void)b246(N((-0.1f)), N(0.06f), N(0.035f), dark_2145);
(void)b246(N(0.1f), N(0.06f), N(0.035f), dark_2145); }
if ((eq(kind_2143, S(W[532])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.2f), S(W[374]));
(void)b246(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[480])); }
if ((eq(kind_2143, S(W[425])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], ({ auto t_2980 = S(W[917]); set(g_1663, W[261], t_2980, &C[1199]); t_2980; }), &C[1200]);
set(g_1663, W[259], val(0.05f), &C[1201]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr);
(void)b299(dark_2145, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_2143, S(W[529])))) { (void)b246(N((float)(0)), N(0.02f), N(0.21f), c_2144); }
if ((eq(kind_2143, S(W[530])))) { (void)b299(c_2144, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_2143, S(W[531])))) { (void)b299(c_2144, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b246(N((-0.06f)), N(0.06f), N(0.03f), dark_2145);
(void)b246(N(0.06f), N(0.06f), N(0.03f), dark_2145); }
if ((eq(kind_2143, S(W[514])))) { (void)b246(N((-0.07f)), N(0.04f), N(0.038f), c_2144);
(void)b246(N(0.07f), N(0.04f), N(0.038f), c_2144); }
return UNDEF;
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b306(V *E, V w_2153, float h_2154, V y_2155, V teeth_2156) {
if (y_2155.t == T_UNDEF) y_2155 = N((float)(0)); (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-num(w_2153))), y_2155 }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_2155) - (h_2154 * 0.25f))), w_2153, y_2155 }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ w_2153, js_add(y_2155, (h_2154 * 1.25f)), N((-num(w_2153))), js_add(y_2155, (h_2154 * 1.25f)), N((-num(w_2153))), y_2155 }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], E[0], &C[1202]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[274], M_clip, 0, nullptr);
(void)b247(N((float)(0)), js_add(y_2155, (h_2154 * 1.02f)), N((num(w_2153) * 0.6f)), N((h_2154 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_2156)) { set(g_1663, W[260], PALE_1655, &C[1203]);
(void)js_mcall(g_1663, W[276], M_fillRect, 4, Vs({ N((-num(w_2153))), N((num(y_2155) - (h_2154 * 0.3f))), N(((float)(2) * num(w_2153))), N((h_2154 * 0.46f)) })); }
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_1663, W[259], val(0.14f), &C[1204]);
set(g_1663, W[261], E[2], &C[1205]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b305(V kind_2146, V c_2147, V ink_2148, float open_2149) {
V IN_2150 = S(W[918]); (void)IN_2150;
V TONGUE_2151 = S(W[919]); (void)TONGUE_2151;
V hole_2152 = js_fn(w306, Vs({ IN_2150, TONGUE_2151, c_2147, ink_2148 }), 4); (void)hole_2152;
if ((((open_2149 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[427]), S(W[537]), S(W[426]), S(W[536]) }), 4), W[292], M_includes, 1, Vs({ kind_2146 }))))) { (void)js_call(hole_2152, 3, Vs({ N((0.55f + (0.25f * open_2149))), N((0.5f + open_2149)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_2146, S(W[367])))) { (void)b299(c_2147, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_2146, S(W[428])))) { (void)b299(c_2147, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_2146, S(W[421])))) { (void)b299(c_2147, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_2146, S(W[538])))) { (void)b299(c_2147, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_2146, S(W[535])))) { (void)b299(c_2147, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_2146, S(W[540])))) { (void)b246(N((float)(0)), N(0.05f), N(0.26f), c_2147);
(void)b246(N((float)(0)), N(0.05f), N(0.11f), IN_2150); }
if ((eq(kind_2146, S(W[541])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_1663, W[259], val(0.17f), &C[1206]);
set(g_1663, W[261], c_2147, &C[1207]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
if (((eq(kind_2146, S(W[542]))) || (eq(kind_2146, S(W[543]))))) { set(g_1663, W[260], PALE_1655, &C[1208]);
if ((eq(kind_2146, S(W[542])))) { (void)js_mcall(g_1663, W[276], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_1663, W[276], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2981 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2981.t != T_OBJ || l_2981.o->kind != K_ARR) js_bad("for of"); else for (int i_2982 = 0; i_2982 < l_2981.o->n; i_2982++) { V m_2157 = l_2981.o->v[i_2982]; (void)m_2157; { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((num(m_2157) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((num(m_2157) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((num(m_2157) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } } } }
(void)b299(c_2147, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_2146, S(W[543]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_2146, S(W[427])))) { (void)js_call(hole_2152, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_2149))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_2146, S(W[537])))) { (void)b247(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_2149))), N((float)(0)), IN_2150);
(void)b247(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_2151); }
if (((eq(kind_2146, S(W[426]))) || (eq(kind_2146, S(W[539]))))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], PALE_1655, &C[1209]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
if ((eq(kind_2146, S(W[539])))) { (void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[274], M_clip, 0, nullptr);
set(g_1663, W[260], IN_2150, &C[1210]);
(void)js_mcall(g_1663, W[276], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr); }
set(g_1663, W[259], val(0.13f), &C[1211]);
set(g_1663, W[261], c_2147, &C[1212]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
if ((eq(kind_2146, S(W[534])))) { V q_2158 = ((eq(c_2147, ink_2148)) ? b237(c_2147, S(W[479]), N(0.45f)) : c_2147); (void)q_2158;
set(g_1663, W[260], q_2158, &C[1213]);
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)b299(b240(q_2158, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_2146, S(W[536])))) { (void)b299(c_2147, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_1663, W[260], TONGUE_2151, &C[1214]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); }
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b271(float a_1921, V l_1922) {
a_1921 = fabsf(a_1921);
{ int i_1923 = 1; (void)i_1923; for (; (((float)(i_1923) < js_len(l_1922))); i_1923++) { if (((a_1921 <= num(idx(idx(l_1922, i_1923), 0))))) { V t_2984 = idx(l_1922, (i_1923 - 1)); V x0_1924 = idx(t_2984, 0); (void)x0_1924; V y0_1925 = idx(t_2984, 1); (void)y0_1925;
V t_2985 = idx(l_1922, i_1923); V x1_1926 = idx(t_2985, 0); (void)x1_1926; V y1_1927 = idx(t_2985, 1); (void)y1_1927;
float k_1928 = ((a_1921 - num(x0_1924)) / (num(x1_1926) - num(x0_1924))); (void)k_1928;
return js_call(mix_1648, 3, Vs({ y0_1925, y1_1927, N(((k_1928 * k_1928) * ((float)(3) - ((float)(2) * k_1928)))) })); } } }
return idx(idx(l_1922, (js_len(l_1922) - (float)(1))), 1);
return UNDEF;
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b309(V *E, V a_2168) {
return b271(num(a_2168), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b308(V top_2166, V side_2167) {
return js_fn(w309, Vs({ top_2166, side_2167 }), 2);
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b310(V *E) {
return b247(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310(E)); }
/* a function, avatar-draw.js:164 */
static V b311(V *E, V t_2172) {
V q_2173 = ({ V t_2991 = E[0]; V t_2992 = ({ V t_2993 = js_arr(nullptr, 0); js_push_all(t_2993, t_2172); t_2993; }); js_mcall(t_2991, W[881], M_none, t_2992.o->n, t_2992.o->v); }); (void)q_2173;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2173, 0), idx(q_2173, 1) }));
return UNDEF;
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b312(V *E) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_1663, W[260], E[1], &C[1226]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312(E)); }
/* a function, avatar-draw.js:166 */
static V b313(V *E) {
{ V l_2994 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2994.t != T_OBJ || l_2994.o->kind != K_ARR) js_bad("for of"); else for (int i_2995 = 0; i_2995 < l_2994.o->n; i_2995++) { V m_2174 = l_2994.o->v[i_2995]; (void)m_2174; { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((num(m_2174) * 0.24f)), N((-0.16f)), N(((num(m_2174) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((num(m_2174) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_1663, W[260], E[1], &C[1227]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E)); }
/* a function, avatar-draw.js:167 */
static V b314(V *E) {
{ V l_2997 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2997.t != T_OBJ || l_2997.o->kind != K_ARR) js_bad("for of"); else for (int i_2998 = 0; i_2998 < l_2997.o->n; i_2998++) { V m_2175 = l_2997.o->v[i_2998]; (void)m_2175; { (void)b299(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_2175) * 0.2f)), N(0.1f), N(((num(m_2175) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_2175) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E)); }
/* a function, avatar-draw.js:168 */
static V b315(V *E, V p_3003) {
V x_2178 = idx(p_3003, 0); (void)x_2178; V y_2179 = idx(p_3003, 1); (void)y_2179; V q_2180 = js_mcall(E[0], W[881], M_none, 3, Vs({ N(((num(E[1]) * num(x_2178)) * sqrtf(((float)(1) - ((num(y_2179) * num(y_2179)) * 0.8f))))), y_2179, N((((num(x_2178) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_2180;
return q_2180;
return UNDEF;
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b316(V *E, V q_2181) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2181, 0), idx(q_2181, 1) }));
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b307(V B_2159, V H_2160, V L_2161) {
V kind_2162 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2159, W[812], &C[1215]), S(W[368]) })); (void)kind_2162;
V c_2163 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2159, W[812], &C[1216]), S(W[368]) })); (void)c_2163;
V l_2164 = b278(num(get(get(get(B_2159, W[812], &C[1217]), W[368], &C[1218]), W[29], &C[1219]))); (void)l_2164;
if ((eq(kind_2162, S(W[369])))) { return UNDEF; }
V chin_2165 = js_fn(w308, nullptr, 0); (void)chin_2165;
if ((eq(kind_2162, S(W[545])))) { (void)({ auto a_2986 = H_2160; auto a_2987 = js_call(chin_2165, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2988 = 1.005f; auto a_2989 = b237(c_2163, idx(get(get(P_1639, W[672], &C[1220]), W[493], &C[1221]), get(get(get(B_2159, W[812], &C[1222]), W[354], &C[1223]), W[353], &C[1224])), N(0.68f)); auto a_2990 = N((float)(1)); b260(a_2986, a_2987, a_2988, a_2989, a_2990); }); }
if ((eq(kind_2162, S(W[552])))) { (void)b260(H_2160, js_call(chin_2165, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_2164))), c_2163, N((float)(1))); }
if ((eq(kind_2162, S(W[553])))) { (void)b259(H_2160, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w310, Vs({ l_2164, c_2163 }), 2), UNDEF); }
if (((eq(kind_2162, S(W[549]))) || (eq(kind_2162, S(W[550]))))) { (void)b260(H_2160, js_call(chin_2165, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_2164))), c_2163, N((float)(1)));
if (((eq(kind_2162, S(W[550]))) && ((num(idx(get(H_2160, W[830], &C[1225]), 2)) > (-0.2f))))) { float w_2169 = 0.62f; (void)w_2169;
float d_2170 = ((0.75f * num(l_2164)) + 0.1f); (void)d_2170;
V o_2171 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_2169)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_2169), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_2169 * 0.8f)), N(((float)((-1)) - (d_2170 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_2170)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_2169) * 0.8f)), N(((float)((-1)) - (d_2170 * 0.5f))), N(0.85f) }), 3) }), 5), W[293], M_map, 1, Vs({ js_fn(w311, Vs({ H_2160 }), 1) })); (void)o_2171;
(void)b245(b269(o_2171, (float)(4)), c_2163, UNDEF); } }
if ((eq(kind_2162, S(W[548])))) { (void)b259(H_2160, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w312, Vs({ l_2164, c_2163 }), 2), UNDEF); }
if ((((eq(kind_2162, S(W[546]))) || (eq(kind_2162, S(W[549])))) || (eq(kind_2162, S(W[550]))))) { (void)b259(H_2160, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w313, Vs({ l_2164, c_2163 }), 2), UNDEF); }
if ((eq(kind_2162, S(W[547])))) { (void)b259(H_2160, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w314, Vs({ c_2163, l_2164 }), 2), UNDEF); }
if ((eq(kind_2162, S(W[551])))) { { V l_3000 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3000.t != T_OBJ || l_3000.o->kind != K_ARR) js_bad("for of"); else for (int i_3001 = 0; i_3001 < l_3000.o->n; i_3001++) { V m_2176 = l_3000.o->v[i_3001]; (void)m_2176; { V o_2177 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_2164)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_2164)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[293], M_map, 1, Vs({ js_fn(w315, Vs({ H_2160, m_2176 }), 2) })); (void)o_2177;
if (((num(idx(idx(o_2177, 0), 2)) > (-0.25f)))) { (void)b245(js_mcall(o_2177, W[293], M_map, 1, Vs({ js_fn(w316, Vs({ H_2160 }), 1) })), c_2163, N((0.05f * num(get(H_2160, W[879], &C[1228]))))); } } } } }
return UNDEF;
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b317(V B_2182, V H_2183, float m_2184, V near_2185) {
V q_2186 = js_mcall(H_2183, W[881], M_none, 3, Vs({ N((m_2184 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_2186;
V kind_2187 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2182, W[812], &C[1229]), S(W[173]) })); (void)kind_2187;
if ((!eq(B((num(idx(q_2186, 2)) >= 0.15f)), near_2185))) { return UNDEF; }
float s_2188 = (num(b279(num(get(get(get(B_2182, W[812], &C[1230]), W[173], &C[1231]), W[26], &C[1232])))) * 0.22f); (void)s_2188;
V c_2189 = b240(idx(get(get(P_1639, W[672], &C[1233]), W[493], &C[1234]), get(get(get(B_2182, W[812], &C[1235]), W[354], &C[1236]), W[353], &C[1237])), N((tru(near_2185) ? 0.1f : 0.05f))); (void)c_2189;
V o_2190 = js_mcall(H_2183, W[880], M_none, 2, Vs({ idx(q_2186, 0), idx(q_2186, 1) })); (void)o_2190;
V w_2191 = js_call(mix_1648, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_2183, W[830], &C[1238]), 0)))) })); (void)w_2191;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(o_2190, 0), idx(o_2190, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ get(H_2183, W[878], &C[1239]) }));
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N((s_2188 * num(get(H_2183, W[879], &C[1240])))), N((s_2188 * num(get(H_2183, W[879], &C[1241])))) }));
if ((eq(kind_2187, S(W[422])))) { int d_2192 = (((num(idx(q_2186, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_2192;
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N(((float)((-d_2192)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2192) * 1.2f)), N(0.6f), N(((float)(d_2192) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2192) * 0.1f)), N((-1.1f)), N(((float)((-d_2192)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], c_2189, &C[1242]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } else { (void)b247(N((float)(0)), N((float)(0)), w_2191, N(1.12f), N((float)(0)), c_2189); }
if (tru(near_2185)) { (void)b247(N((float)(0)), N((float)(0)), N((num(w_2191) * 0.5f)), N(0.6f), N((float)(0)), b240(c_2189, N(0.18f))); }
if ((eq(kind_2187, S(W[563])))) { (void)b246(N((float)(0)), N(1.25f), N(0.34f), S(W[920])); }
if ((eq(kind_2187, S(W[564])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_1651) }));
set(g_1663, W[259], val(0.24f), &C[1243]);
set(g_1663, W[261], S(W[920]), &C[1244]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b319(V *E) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_1663, W[260], E[0], &C[1253]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319(E)); }
/* a function, avatar-draw.js:175 */
static V b320(V *E, V p_3004) {
V a_2209 = idx(p_3004, 0); (void)a_2209; V y_2210 = idx(p_3004, 1); (void)y_2210; return js_mcall(E[0], W[881], M_none, 3, Vs({ N((sinf(num(a_2209)) * 1.04f)), y_2210, N((cosf(num(a_2209)) * 1.04f)) }));
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b321(V q_2211) {
return ((num(idx(q_2211, 2)) > (-0.05f)));
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b322(V *E, V q_2212) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2212, 0), idx(q_2212, 1) }));
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b323(V *E) {
bool dark_2214 = (((eq(E[0], S(W[566]))) || (eq(E[0], S(W[516])))) || (eq(E[0], S(W[518])))); (void)dark_2214;
if ((eq(E[0], S(W[508])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[284], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[567])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[568])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_1650) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[566])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[516])))) { (void)b300(1.35f, 0.55f); } else { if ((eq(E[0], S(W[518])))) { (void)b301(1.25f); } else { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_1651) })); } } } } } }
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], ((dark_2214) ? E[2] : E[3]), &C[1258]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
set(g_1663, W[259], val(0.17f), &C[1259]);
set(g_1663, W[261], E[2], &C[1260]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr);
if ((dark_2214)) { (void)b299(S(W[922]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323(E)); }
/* glasses, avatar-draw.js:173 */
static V b318(V B_2193, V H_2194) {
V kind_2195 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2193, W[812], &C[1245]), S(W[370]) })); (void)kind_2195;
if ((eq(kind_2195, S(W[369])))) { return UNDEF; }
V c_2196 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2193, W[812], &C[1246]), S(W[370]) })); (void)c_2196;
V s_2197 = js_call(mix_1648, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_2193, W[812], &C[1247]), W[370], &C[1248]), W[26], &C[1249]) })); (void)s_2197;
float X_2198 = (0.4f * num(js_call(mix_1648, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_2193, W[812], &C[1250]), W[271], &C[1251]), W[30], &C[1252]) })))); (void)X_2198;
V glass_2199 = S(W[921]); (void)glass_2199;
if ((eq(kind_2195, S(W[572])))) { (void)b259(H_2194, N((-X_2198)), N(0.06f), (0.4f * num(s_2197)), js_fn(w319, Vs({ c_2196 }), 1), UNDEF);
V o_2200 = js_arr(nullptr, 0); (void)o_2200;
{ int i_2201 = 0; (void)i_2201; for (; ((i_2201 <= 14)); i_2201++) { V a_2202 = js_call(mix_1648, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2201) / (float)(14))) })); (void)a_2202;
V q_2203 = js_mcall(H_2194, W[881], M_none, 3, Vs({ N((sinf(num(a_2202)) * 1.02f)), N((0.22f + ((0.22f * num(a_2202)) / 1.5f))), N((cosf(num(a_2202)) * 1.f)) })); (void)q_2203;
if (((num(idx(q_2203, 2)) > (float)(0)))) { (void)js_mcall(o_2200, W[266], M_push, 1, Vs({ js_mcall(H_2194, W[880], M_none, 2, Vs({ idx(q_2203, 0), idx(q_2203, 1) })) })); } } }
(void)b244(o_2200, N((0.06f * num(get(H_2194, W[879], &C[1254])))), c_2196, UNDEF);
return UNDEF; }
if (((eq(kind_2195, S(W[570]))) || (eq(kind_2195, S(W[571]))))) { V o_2204 = js_arr(nullptr, 0); (void)o_2204;
{ int i_2206 = 0; (void)i_2206; for (; ((i_2206 <= 10)); i_2206++) { V a_2207 = js_call(mix_1648, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2206) / (float)(10))) })); (void)a_2207;
(void)js_mcall(o_2204, W[266], M_push, 1, Vs({ js_arr(Vs({ a_2207, N(((0.3f * num(s_2197)) + 0.06f)) }), 2) })); } }
{ int i_2208 = 10; (void)i_2208; for (; ((i_2208 >= 0)); i_2208--) { (void)js_mcall(o_2204, W[266], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_1648, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2208) / (float)(10))) })), N(((((-0.24f) * num(s_2197)) + 0.06f) + (0.1f * expf(((-powr((float)((i_2208 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_2205 = js_mcall(js_mcall(js_mcall(o_2204, W[293], M_map, 1, Vs({ js_fn(w320, Vs({ H_2194 }), 1) })), W[297], M_filter, 1, Vs({ js_fn(w321, nullptr, 0) })), W[293], M_map, 1, Vs({ js_fn(w322, Vs({ H_2194 }), 1) })); (void)p_2205;
if ((eq(kind_2195, S(W[571])))) { (void)b245(p_2205, c_2196, N((0.16f * num(get(H_2194, W[879], &C[1255])))));
(void)b245(p_2205, b237(c_2196, S(W[450]), N(0.75f)), N((0.01f * num(get(H_2194, W[879], &C[1256]))))); } else { (void)b245(p_2205, c_2196, N((0.04f * num(get(H_2194, W[879], &C[1257]))))); }
return UNDEF; }
{ V l_3005 = ((eq(kind_2195, S(W[569]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_3005.t != T_OBJ || l_3005.o->kind != K_ARR) js_bad("for of"); else for (int i_3006 = 0; i_3006 < l_3005.o->n; i_3006++) { V m_2213 = l_3005.o->v[i_3006]; (void)m_2213; { (void)b259(H_2194, N((num(m_2213) * X_2198)), N(0.06f), (0.4f * num(s_2197)), js_fn(w323, Vs({ kind_2195, m_2213, c_2196, glass_2199 }), 4), UNDEF); } } }
if ((eq(kind_2195, S(W[569])))) { V p_2215 = js_arr(Vs({ js_mcall(H_2194, W[882], M_none, 3, Vs({ N((X_2198 + (0.36f * num(s_2197)))), N((-0.05f)), N(0.85f) })), js_mcall(H_2194, W[882], M_none, 3, Vs({ N((X_2198 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_2194, W[882], M_none, 3, Vs({ N((X_2198 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_2215;
if (((num(idx(get(H_2194, W[830], &C[1261]), 2)) > 0.1f))) { (void)b244(p_2215, N((0.035f * num(get(H_2194, W[879], &C[1262])))), c_2196, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_2194, W[830], &C[1263]), 2)) > 0.1f))) { (void)b244(js_arr(Vs({ js_mcall(H_2194, W[882], M_none, 3, Vs({ N(((-X_2198) + (0.37f * num(s_2197)))), N(0.1f), N(0.96f) })), js_mcall(H_2194, W[882], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_2194, W[882], M_none, 3, Vs({ N((X_2198 - (0.37f * num(s_2197)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_2194, W[879], &C[1264])))), c_2196, UNDEF); }
{ V l_3008 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3008.t != T_OBJ || l_3008.o->kind != K_ARR) js_bad("for of"); else for (int i_3009 = 0; i_3009 < l_3008.o->n; i_3009++) { V m_2216 = l_3008.o->v[i_3009]; (void)m_2216; { V a_2217 = js_mcall(H_2194, W[881], M_none, 3, Vs({ N((num(m_2216) * (X_2198 + (0.37f * num(s_2197))))), N(0.12f), N(0.8f) })); (void)a_2217;
V b_2218 = js_mcall(H_2194, W[881], M_none, 3, Vs({ N((num(m_2216) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_2218;
if ((((num(idx(a_2217, 2)) > 0.1f)) || ((num(idx(b_2218, 2)) > 0.2f)))) { V p_2219 = js_mcall(H_2194, W[880], M_none, 2, Vs({ idx(a_2217, 0), idx(a_2217, 1) })); (void)p_2219;
V q_2220 = js_mcall(H_2194, W[880], M_none, 2, Vs({ idx(b_2218, 0), idx(b_2218, 1) })); (void)q_2220;
if (((num(idx(a_2217, 2)) > (-0.2f)))) { (void)b244(js_arr(Vs({ p_2219, q_2220 }), 2), N((0.07f * num(get(H_2194, W[879], &C[1265])))), c_2196, UNDEF); } } } } }
return UNDEF;
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b325(V *E) {
if ((eq(E[0], S(W[555])))) { (void)b247(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b237(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[556])))) { { V l_3014 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_3014.t != T_OBJ || l_3014.o->kind != K_ARR) js_bad("for of"); else for (int i_3015 = 0; i_3015 < l_3014.o->n; i_3015++) { V t_3016 = l_3014.o->v[i_3015]; V x_2229 = idx(t_3016, 0); (void)x_2229; V y_2230 = idx(t_3016, 1); (void)y_2230; { (void)b246(N((num(E[3]) * num(x_2229))), y_2230, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[558])))) { (void)b299(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b299(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[516])))) { (void)b300((float)(1), 0.45f);
set(g_1663, W[260], E[2], &C[1271]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[560])))) { { V l_3017 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_3017.t != T_OBJ || l_3017.o->kind != K_ARR) js_bad("for of"); else for (int i_3018 = 0; i_3018 < l_3017.o->n; i_3018++) { V y_2231 = l_3017.o->v[i_3018]; (void)y_2231; { (void)b299(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_2231) * 0.3f))), N((num(E[3]) * 1.4f)), y_2231 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[557]))))) { (void)b246(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[559]))))) { (void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[284], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_1663, W[260], S(W[925]), &C[1272]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
set(g_1663, W[260], E[2], &C[1273]);
(void)js_mcall(g_1663, W[276], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[561]))))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_1663, W[260], S(W[485]), &C[1274]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); }
return UNDEF;
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325(E)); }
/* marks, avatar-draw.js:183 */
static V b324(V B_2221, V H_2222, V skin_2223) {
V kind_2224 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2221, W[812], &C[1266]), S(W[384]) })); (void)kind_2224;
if ((eq(kind_2224, S(W[369])))) { return UNDEF; }
V c_2225 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2221, W[812], &C[1267]), S(W[384]) })); (void)c_2225;
V s_2226 = b279(num(get(get(get(B_2221, W[812], &C[1268]), W[384], &C[1269]), W[26], &C[1270]))); (void)s_2226;
V ink_2227 = (((b239(skin_2223) < 0.3f)) ? b237(skin_2223, S(W[923]), N(0.6f)) : b237(skin_2223, S(W[924]), N(0.55f))); (void)ink_2227;
{ V l_3011 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3011.t != T_OBJ || l_3011.o->kind != K_ARR) js_bad("for of"); else for (int i_3012 = 0; i_3012 < l_3011.o->n; i_3012++) { V m_2228 = l_3011.o->v[i_3012]; (void)m_2228; { (void)b259(H_2222, N((num(m_2228) * 0.58f)), N((-0.24f)), (0.2f * num(s_2226)), js_fn(w325, Vs({ kind_2224, skin_2223, c_2225, m_2228, ink_2227 }), 5), UNDEF); } } }
return UNDEF;
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b327(V *E, V b_2238) {
return b324(b_2238, E[0], E[1]);
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b328(V *E, V b_2239) {
return b307(b_2239, E[0], UNDEF);
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b330(V *E) {
return b305(js_mcall(P_1639, W[25], M_none, 2, Vs({ get(E[0], W[812], &C[1286]), S(W[90]) })), E[1], E[2], num(get(get(E[3], W[242], &C[1287]), W[115], &C[1288])));
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E)); }
/* a function, avatar-draw.js:193 */
static V b329(V *E, V b_2240) {
V c_2241 = ({ auto t_3020 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2240, W[812], &C[1282]), S(W[90]) })); tru(t_3020) ? t_3020 : E[0]; }); (void)c_2241;
(void)b259(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_1648, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_2240, W[812], &C[1283]), W[90], &C[1284]), W[26], &C[1285]) })))), js_fn(w330, Vs({ b_2240, c_2241, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b332(V *E) {
return ({ auto a_3026 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(E[0], W[812], &C[1295]), S(W[271]) })); auto a_3027 = E[1]; auto a_3028 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(E[0], W[812], &C[1296]), S(W[271]) })); auto a_3029 = E[2]; auto a_3030 = mx(num(get(get(E[3], W[242], &C[1297]), W[250], &C[1298])), num(({ auto t_3024 = get(E[3], W[926], &C[1299]); tru(t_3024) ? t_3024 : N((float)(0)); }))); auto a_3031 = ({ auto t_3025 = get(E[3], W[116], &C[1300]); tru(t_3025) ? t_3025 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b302(a_3026, a_3027, a_3028, a_3029, a_3030, a_3031); });
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E)); }
/* a function, avatar-draw.js:194 */
static V b331(V *E, V b_2242) {
float X_2243 = (0.4f * num(js_call(mix_1648, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_2242, W[812], &C[1289]), W[271], &C[1290]), W[30], &C[1291]) })))); (void)X_2243;
float s_2244 = (0.285f * num(js_call(mix_1648, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_2242, W[812], &C[1292]), W[271], &C[1293]), W[26], &C[1294]) })))); (void)s_2244;
{ V l_3021 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3021.t != T_OBJ || l_3021.o->kind != K_ARR) js_bad("for of"); else for (int i_3022 = 0; i_3022 < l_3021.o->n; i_3022++) { V m_2245 = l_3021.o->v[i_3022]; (void)m_2245; { (void)b259(E[0], N((num(m_2245) * X_2243)), N(0.06f), s_2244, js_fn(w332, Vs({ b_2242, m_2245, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b334(V *E) {
return b303(E[0], E[1], E[2].o->v[0]);
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334(E)); }
/* a function, avatar-draw.js:195 */
static V b333(V *E, V b_2246) {
V kind_2247 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2246, W[812], &C[1301]), S(W[364]) })); (void)kind_2247;
Obj *c_2248 = box(js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2246, W[812], &C[1302]), S(W[364]) })));
if (((fabsf((b239(c_2248->v[0]) - b239(E[0]))) < 0.1f))) { bset(c_2248, b237(c_2248->v[0], ((tru(E[1])) ? PALE_1655 : DARK_1653), N(0.4f))); }
float up_2249 = ((0.44f + (0.1f * (num(get(get(get(b_2246, W[812], &C[1303]), W[271], &C[1304]), W[26], &C[1305])) - 0.5f))) + (0.1f * num(get(get(E[2], W[242], &C[1306]), W[115], &C[1307])))); (void)up_2249;
float X_2250 = (0.42f * num(js_call(mix_1648, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_2246, W[812], &C[1308]), W[271], &C[1309]), W[30], &C[1310]) })))); (void)X_2250;
{ V l_3032 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3032.t != T_OBJ || l_3032.o->kind != K_ARR) js_bad("for of"); else for (int i_3033 = 0; i_3033 < l_3032.o->n; i_3033++) { V m_2251 = l_3032.o->v[i_3033]; (void)m_2251; { (void)b259(E[3], N((num(m_2251) * X_2250)), N(up_2249), (0.27f * num(js_call(mix_1648, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_2246, W[812], &C[1311]), W[364], &C[1312]), W[26], &C[1313]) })))), js_fn(w334, Vs({ kind_2247, m_2251, O(c_2248) }), 3), UNDEF); } } }
return UNDEF;
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b336(V *E) {
return ({ auto a_3035 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(E[0], W[812], &C[1317]), S(W[91]) })); auto a_3036 = E[1]; auto a_3037 = b240(E[1], N(0.45f)); b304(a_3035, a_3036, a_3037); });
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336(E)); }
/* a function, avatar-draw.js:196 */
static V b335(V *E, V b_2252) {
V c_2253 = ((tru(E[0])) ? b237(E[1], S(W[923]), N(0.4f)) : b240(E[1], N(0.3f))); (void)c_2253;
(void)b259(E[2], N((float)(0)), N((-0.22f)), num(b279(num(get(get(get(b_2252, W[812], &C[1314]), W[91], &C[1315]), W[26], &C[1316])))), js_fn(w336, Vs({ b_2252, c_2253 }), 2), N(1.06f));
return UNDEF;
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b326(V B_2232, V L_2233) {
V H_2234 = get(B_2232, W[507], &C[1275]); (void)H_2234;
V skin_2235 = idx(get(get(P_1639, W[672], &C[1276]), W[493], &C[1277]), get(get(get(B_2232, W[812], &C[1278]), W[354], &C[1279]), W[353], &C[1280])); (void)skin_2235;
bool dark_2236 = (b239(skin_2235) < 0.3f); (void)dark_2236;
V ink_2237 = ((dark_2236) ? b237(skin_2235, S(W[923]), N(0.62f)) : b237(skin_2235, S(W[924]), N(0.62f))); (void)ink_2237;
if (((num(idx(get(H_2234, W[830], &C[1281]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_2233, 2, Vs({ S(W[384]), js_fn(w327, Vs({ H_2234, skin_2235 }), 2) }));
(void)js_call(L_2233, 2, Vs({ S(W[368]), js_fn(w328, Vs({ H_2234 }), 1) }));
(void)js_call(L_2233, 2, Vs({ S(W[90]), js_fn(w329, Vs({ ink_2237, H_2234, B_2232 }), 3) }));
(void)js_call(L_2233, 2, Vs({ S(W[271]), js_fn(w331, Vs({ H_2234, skin_2235, B_2232 }), 3) }));
(void)js_call(L_2233, 2, Vs({ S(W[364]), js_fn(w333, Vs({ skin_2235, val(dark_2236), B_2232, H_2234 }), 4) }));
(void)js_call(L_2233, 2, Vs({ S(W[91]), js_fn(w335, Vs({ val(dark_2236), skin_2235, H_2234 }), 3) }));
return UNDEF;
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b338(V *E, float m_2265, float x_2266, float w_2267, float h_2268, float d_2269, V col_2270, float round_2271) {
V q_2272 = js_mcall(E[0], W[881], M_none, 3, Vs({ N((m_2265 * x_2266)), N((-0.04f)), N((float)(0)) })); (void)q_2272;
V o_2273 = js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2272, 0), idx(q_2272, 1) })); (void)o_2273;
float W_2274 = (((w_2267 * fabsf(num(idx(get(E[0], W[105], &C[1326]), 0)))) + (d_2269 * fabsf(num(idx(get(E[0], W[830], &C[1327]), 0))))) * num(get(E[0], W[879], &C[1328]))); (void)W_2274;
float T_2275 = (h_2268 * num(get(E[0], W[879], &C[1329]))); (void)T_2275;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(o_2273, 0), idx(o_2273, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ get(E[0], W[878], &C[1330]) }));
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[284], M_roundRect, 5, Vs({ N(((-W_2274) / (float)(2))), N(((-T_2275) / (float)(2))), N(W_2274), N(T_2275), N(((mn(W_2274, T_2275) / (float)(2)) * round_2271)) }));
set(g_1663, W[260], col_2270, &C[1331]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b339(V *E, V p_3044) {
V x_2291 = idx(p_3044, 0); (void)x_2291; V y_2292 = idx(p_3044, 1); (void)y_2292; V q_2293 = js_mcall(E[0], W[881], M_none, 3, Vs({ N((num(E[1]) * num(x_2291))), y_2292, N((float)(0)) })); (void)q_2293;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2293, 0), idx(q_2293, 1) }));
return UNDEF;
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b340(V *E, V p_3045) {
V x_2294 = idx(p_3045, 0); (void)x_2294; V y_2295 = idx(p_3045, 1); (void)y_2295; V q_2296 = js_mcall(E[0], W[881], M_none, 3, Vs({ N((num(E[1]) * num(x_2294))), y_2295, N(0.05f) })); (void)q_2296;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2296, 0), idx(q_2296, 1) }));
return UNDEF;
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b341(V *E, V t_2302) {
return ({ V t_3049 = E[0]; V t_3050 = ({ V t_3051 = js_arr(nullptr, 0); js_push_all(t_3051, t_2302); t_3051; }); js_mcall(t_3049, W[881], M_none, t_3050.o->n, t_3050.o->v); });
}
static V w341(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b341(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b342(V *E, V t_2304) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(t_2304, 0), idx(t_2304, 1) }));
}
static V w342(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b342(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b337(V B_2254, V H_2255, V back_2256) {
V kind_2257 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2254, W[812], &C[1318]), S(W[371]) })); (void)kind_2257;
if ((eq(kind_2257, S(W[369])))) { return UNDEF; }
V c_2258 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2254, W[812], &C[1319]), S(W[371]) })); (void)c_2258;
V s_2259 = b279(num(get(get(get(B_2254, W[812], &C[1320]), W[371], &C[1321]), W[26], &C[1322]))); (void)s_2259;
V hat_2260 = idx(HATS_1686, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2254, W[812], &C[1323]), S(W[171]) }))); (void)hat_2260;
V hair_2261 = idx(HAIR_1685, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2254, W[812], &C[1324]), S(W[172]) }))); (void)hair_2261;
float R_2262 = (tru(get(hair_2261, W[904], &C[1325])) ? 1.3f : 1.17f); (void)R_2262;
V soft_2263 = b240(c_2258, N(0.3f)); (void)soft_2263;
V cup_2264 = js_fn(w338, Vs({ H_2255 }), 1); (void)cup_2264;
if (((eq(kind_2257, S(W[574]))) || (eq(kind_2257, S(W[575]))))) { { V l_3038 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3038.t != T_OBJ || l_3038.o->kind != K_ARR) js_bad("for of"); else for (int i_3039 = 0; i_3039 < l_3038.o->n; i_3039++) { V m_2276 = l_3038.o->v[i_3039]; (void)m_2276; { V q_2277 = js_mcall(H_2255, W[881], M_none, 3, Vs({ N((num(m_2276) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_2277;
if ((!eq(B((num(idx(q_2277, 2)) < (-0.12f))), back_2256))) { continue; }
V o_2278 = js_mcall(H_2255, W[880], M_none, 2, Vs({ idx(q_2277, 0), idx(q_2277, 1) })); (void)o_2278;
V e_2279 = js_mcall(H_2255, W[880], M_none, 2, Vs({ idx(q_2277, 0), N((num(idx(q_2277, 1)) - (0.3f * num(s_2259)))) })); (void)e_2279;
if ((eq(kind_2257, S(W[574])))) { (void)b244(js_arr(Vs({ o_2278, e_2279 }), 2), N(((0.11f * num(s_2259)) * num(get(H_2255, W[879], &C[1332])))), c_2258, UNDEF); }
(void)b246(idx(o_2278, 0), idx(o_2278, 1), N(((0.12f * num(s_2259)) * num(get(H_2255, W[879], &C[1333])))), c_2258); } } }
return UNDEF; }
if ((!tru(back_2256) && (!eq(kind_2257, S(W[909]))))) { V o_2280 = js_arr(nullptr, 0); (void)o_2280;
float sq_2281 = ((eq(kind_2257, S(W[508]))) ? 0.55f : (float)(1)); (void)sq_2281;
float w_2282 = ((((eq(kind_2257, S(W[535]))) ? 0.07f : ((eq(kind_2257, S(W[508]))) ? 0.1f : 0.13f)) * sqrtf(num(s_2259))) * num(get(H_2255, W[879], &C[1334]))); (void)w_2282;
{ int i_2283 = 0; (void)i_2283; for (; ((i_2283 <= 28)); i_2283++) { float a_2284 = (((float)(i_2283) / (float)(28)) * PI_1650); (void)a_2284;
float ca_2285 = cosf(a_2284); (void)ca_2285;
float sa_2286 = sinf(a_2284); (void)sa_2286;
V q_2287 = js_mcall(H_2255, W[881], M_none, 3, Vs({ N(((sgn(ca_2285) * powr(fabsf(ca_2285), sq_2281)) * R_2262)), N((powr(sa_2286, sq_2281) * (R_2262 + 0.02f))), N((float)(0)) })); (void)q_2287;
if (((eq(hat_2260, N((float)(1)))) && ((sa_2286 > 0.5f)))) { if (tru(js_len(o_2280))) { (void)b244(o_2280, N(w_2282), c_2258, UNDEF); }
js_set(o_2280, W[927], val(0), &C[1335]);
continue; }
(void)js_mcall(o_2280, W[266], M_push, 1, Vs({ js_mcall(H_2255, W[880], M_none, 2, Vs({ idx(q_2287, 0), idx(q_2287, 1) })) })); } }
(void)b244(o_2280, N(w_2282), c_2258, UNDEF);
if (((eq(kind_2257, S(W[577]))) && (!eq(hat_2260, N((float)(1)))))) { { V l_3041 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3041.t != T_OBJ || l_3041.o->kind != K_ARR) js_bad("for of"); else for (int i_3042 = 0; i_3042 < l_3041.o->n; i_3042++) { V m_2288 = l_3041.o->v[i_3042]; (void)m_2288; { V a_2289 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[293], M_map, 1, Vs({ js_fn(w339, Vs({ H_2255, m_2288 }), 2) })); (void)a_2289;
(void)b245(a_2289, c_2258, N((0.1f * num(get(H_2255, W[879], &C[1336])))));
V z_2290 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[293], M_map, 1, Vs({ js_fn(w340, Vs({ H_2255, m_2288 }), 2) })); (void)z_2290;
if (((num(idx(get(H_2255, W[830], &C[1337]), 2)) > (float)(0)))) { (void)b245(z_2290, b237(c_2258, S(W[490]), N(0.7f)), N((0.03f * num(get(H_2255, W[879], &C[1338]))))); } } } } } }
{ V l_3046 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3046.t != T_OBJ || l_3046.o->kind != K_ARR) js_bad("for of"); else for (int i_3047 = 0; i_3047 < l_3046.o->n; i_3047++) { V m_2297 = l_3046.o->v[i_3047]; (void)m_2297; { V z_2298 = idx(js_mcall(H_2255, W[881], M_none, 3, Vs({ N((num(m_2297) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_2298;
if ((!eq(B((num(z_2298) < (-0.25f))), back_2256))) { continue; }
if ((eq(kind_2257, S(W[535])))) { (void)js_call(cup_2264, 7, Vs({ m_2297, N(1.12f), N((0.2f * num(s_2259))), N((0.56f * num(s_2259))), N((0.56f * num(s_2259))), c_2258, N((float)(1)) }));
continue; }
float h_2299 = (0.92f * num(s_2259)); (void)h_2299;
bool sq_2300 = eq(kind_2257, S(W[508])); (void)sq_2300;
(void)js_call(cup_2264, 7, Vs({ m_2297, N(1.03f), N((0.13f * num(s_2259))), N((h_2299 * 0.84f)), N((0.66f * num(s_2259))), soft_2263, N((float)(1)) }));
(void)js_call(cup_2264, 7, Vs({ m_2297, N((1.24f + (0.05f * (num(s_2259) - (float)(1))))), N((0.3f * num(s_2259))), N(h_2299), N((0.78f * num(s_2259))), c_2258, N(((sq_2300) ? 0.5f : 0.95f)) }));
if (((num(z_2298) > 0.3f))) { (void)js_call(cup_2264, 7, Vs({ m_2297, N(1.24f), N(0.1f), N((h_2299 * 0.46f)), N((0.4f * num(s_2259))), soft_2263, N((float)(1)) })); } } } }
if (((eq(kind_2257, S(W[576]))) && !tru(back_2256))) { V p_2301 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[293], M_map, 1, Vs({ js_fn(w341, Vs({ H_2255 }), 1) })); (void)p_2301;
if (((num(idx(idx(p_2301, 1), 2)) > (float)(0)))) { V q_2303 = js_mcall(p_2301, W[293], M_map, 1, Vs({ js_fn(w342, Vs({ H_2255 }), 1) })); (void)q_2303;
(void)b244(q_2303, N((0.07f * num(get(H_2255, W[879], &C[1339])))), c_2258, UNDEF);
(void)b246(idx(idx(q_2303, 2), 0), idx(idx(q_2303, 2), 1), N((0.12f * num(get(H_2255, W[879], &C[1340])))), c_2258); } }
return UNDEF;
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b242(V av_1750, V id_1751, V c_1752) {
return ({ auto t_3052 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ av_1750, id_1751 })); tru(t_3052) ? t_3052 : b241(c_1752); });
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b344(V *E, float k_2322, V y_2323) {
return js_arr(Vs({ y_2323, N((k_2322 * num(E[0]))) }), 2);
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b346(V *E) {
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N((float)(1)), js_call(cl_1649, 3, Vs({ N(((float)(1) - (1.1f * num(idx(get(E[0], W[830], &C[1351]), 1))))), N(0.4f), N((float)(1)) })) }));
(void)b246(N((float)(0)), N((float)(0)), N((float)(1)), E[1]);
if (tru(E[2])) { (void)b246(N((float)(0)), N((float)(0)), N(0.9f), E[2]);
(void)b246(N((float)(0)), N((float)(0)), N(0.79f), E[1]);
(void)b245(HOME_1711, E[2], UNDEF); }
return UNDEF;
}
static V w346(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b346(E)); }
/* badge, avatar-draw.js:214 */
static V b345(V *E, V y_2324, V r_2325, V z0_2326, V col_2327, V hole_2328) {
return b259(E[0], N((float)(0)), y_2324, num(r_2325), js_fn(w346, Vs({ E[0], col_2327, hole_2328 }), 3), z0_2326);
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b348(V *E, V p_3054) {
V a_2339 = idx(p_3054, 0); (void)a_2339; V r_2340 = idx(p_3054, 1); (void)r_2340; V y_2341 = idx(p_3054, 2); (void)y_2341; V q_2342 = js_mcall(E[0], W[881], M_none, 3, Vs({ N((sinf(num(a_2339)) * num(r_2340))), y_2341, N(((num(E[1]) * cosf(num(a_2339))) * num(r_2340))) })); (void)q_2342;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2342, 0), idx(q_2342, 1) }));
return UNDEF;
}
static V w348(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b348(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b347(V *E, float m_2329, V col_2330) {
V o_2331 = js_arr(nullptr, 0); (void)o_2331;
int N_2332 = 14; (void)N_2332;
float a0_2333 = 1.12f; (void)a0_2333;
{ int i_2335 = 0; (void)i_2335; for (; ((i_2335 <= N_2332)); i_2335++) { V a_2336 = js_call(mix_1648, 3, Vs({ N((-a0_2333)), N(a0_2333), N(((float)(i_2335) / (float)(N_2332))) })); (void)a_2336;
(void)js_mcall(o_2331, W[266], M_push, 1, Vs({ js_arr(Vs({ a_2336, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_2336) / a0_2333), (float)(2))))) }), 3) })); } }
{ int i_2337 = N_2332; (void)i_2337; for (; ((i_2337 >= 0)); i_2337--) { V a_2338 = js_call(mix_1648, 3, Vs({ N((-a0_2333)), N(a0_2333), N(((float)(i_2337) / (float)(N_2332))) })); (void)a_2338;
(void)js_mcall(o_2331, W[266], M_push, 1, Vs({ js_arr(Vs({ a_2338, N(((1.1f + (0.8f * powr(cosf((((num(a_2338) / a0_2333) * PI_1650) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_2338) / a0_2333), (float)(2)))) - (0.2f * cosf((((num(a_2338) / a0_2333) * PI_1650) / (float)(2)))))) }), 3) })); } }
V p_2334 = js_mcall(o_2331, W[293], M_map, 1, Vs({ js_fn(w348, Vs({ E[2], val(m_2329) }), 2) })); (void)p_2334;
(void)b245(p_2334, col_2330, N((0.07f * num(get(E[2], W[879], &C[1352])))));
return UNDEF;
}
static V w347(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b347(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b349(V *E, V r_2343, V y_2344, V col_2345, float w_2346) {
V o_2347 = js_arr(nullptr, 0); (void)o_2347;
{ int i_2348 = 0; (void)i_2348; for (; ((i_2348 < 40)); i_2348++) { float a_2349 = (((float)(i_2348) / (float)(40)) * TAU_1651); (void)a_2349;
V q_2350 = js_mcall(E[0], W[881], M_none, 3, Vs({ N((sinf(a_2349) * num(js_call(r_2343, 1, Vs({ N(a_2349) }))))), js_call(y_2344, 1, Vs({ N(a_2349) })), N((cosf(a_2349) * num(js_call(r_2343, 1, Vs({ N(a_2349) }))))) })); (void)q_2350;
(void)js_mcall(o_2347, W[266], M_push, 1, Vs({ js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2350, 0), idx(q_2350, 1) })) })); } }
(void)b245(o_2347, col_2345, N((w_2346 * num(get(E[0], W[879], &C[1353])))));
return UNDEF;
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b350(V *E, float h_2351, float r_2352) {
V o_2353 = js_arr(nullptr, 0); (void)o_2353;
{ int i_2354 = 0; (void)i_2354; for (; ((i_2354 <= 8)); i_2354++) { float a_2355 = ((((float)(i_2354) / (float)(8)) * PI_1650) / (float)(2)); (void)a_2355;
(void)js_mcall(o_2353, W[266], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_2355) * h_2351))), N(((r_2352 * num(E[1])) * mx(0.04f, powr(cosf(a_2355), 0.75f)))) }), 2) })); } }
(void)b265(E[2], o_2353, E[3]);
return UNDEF;
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b351(V *E, V x_2360, V i_2361) {
V t_2362 = js_mcall(E[0], W[881], M_none, 3, Vs({ x_2360, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_2361)), N((1.05f * num(E[2]))) })); (void)t_2362;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(t_2362, 0), idx(t_2362, 1) }));
return UNDEF;
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b352(V *E) {
return (1.62f * num(E[0]));
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E)); }
/* a function, avatar-draw.js:221 */
static float b353(V *E, float a_2365) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_2365))));
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b354(V *E, float a_2366) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_2366)))) * num(E[0]));
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b355(V *E, V a_2367) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_2367)), (float)(2))));
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b356(V *E, V t_2371) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ N(((num(idx(t_2371, 0)) * num(E[1])) * (float)((tru(get(E[0], W[883], &C[1363])) ? (-1) : 1)))), N(((num(idx(t_2371, 1)) * num(E[1])) + 0.02f)) }));
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b357(V *E, V t_2385) {
return ({ V t_3058 = E[0]; V t_3059 = ({ V t_3060 = js_arr(nullptr, 0); js_push_all(t_3060, t_2385); t_3060; }); js_mcall(t_3058, W[881], M_none, t_3059.o->n, t_3059.o->v); });
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b358(V q_2386, V t_2387) {
return js_add(q_2386, idx(t_2387, 2));
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b359(V a_2388, V b_2389) {
return (num(idx(a_2388, 0)) - num(idx(b_2389, 0)));
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b361(V *E, V q_2392) {
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(q_2392, 0), idx(q_2392, 1) }));
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b360(V *E, V p_3061) {
V front_2390 = idx(p_3061, 0); (void)front_2390; V f_2391 = idx(p_3061, 1); (void)f_2391; return b245(js_mcall(f_2391, W[293], M_map, 1, Vs({ js_fn(w361, Vs({ E[0] }), 1) })), (tru(front_2390) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[879], &C[1365])))));
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b362(V *E) {
if ((tru(E[0]))) { (void)b300(1.3f, 0.45f);
set(g_1663, W[260], E[1], &C[1367]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } else { (void)b246(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E)); }
/* a function, avatar-draw.js:231 */
static V b363(V *E, V t_2407) {
V p_2408 = js_mcall(E[0], W[881], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_2407, 0)))), idx(t_2407, 1), idx(t_2407, 2) })); (void)p_2408;
return js_mcall(E[0], W[880], M_none, 2, Vs({ idx(p_2408, 0), idx(p_2408, 1) }));
return UNDEF;
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b364(V *E, V t_2427) {
return ({ V t_3084 = E[0]; V t_3085 = ({ V t_3086 = js_arr(nullptr, 0); js_push_all(t_3086, t_2427); t_3086; }); js_mcall(t_3084, W[880], M_none, t_3085.o->n, t_3085.o->v); });
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b365(V *E, V t_2431) {
return js_mcall(E[0], W[882], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_2431, 0))) * num(E[2]))), idx(t_2431, 1), idx(t_2431, 2) }));
}
static V w365(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b365(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b250(V *E, V j_1793) {
return js_add(idx(E[0], j_1793), ((num(idx(E[0], j_1793)) - (num(js_add(idx(E[1], j_1793), idx(E[2], j_1793))) / (float)(2))) * num(E[3])));
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b249(V a_1786, V e_1787, V b_1788, float n_1789, float k_1790) {
V c_1791 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[293], M_map, 1, Vs({ js_fn(w250, Vs({ e_1787, a_1786, b_1788, val(k_1790) }), 4) })); (void)c_1791;
V o_1792 = js_arr(nullptr, 0); (void)o_1792;
{ int i_1794 = 0; (void)i_1794; for (; (((float)(i_1794) <= n_1789)); i_1794++) { float t_1795 = ((float)(i_1794) / n_1789); (void)t_1795;
float u_1796 = ((float)(1) - t_1795); (void)u_1796;
float k0_1797 = (u_1796 * u_1796); (void)k0_1797;
float k1_1798 = (((float)(2) * u_1796) * t_1795); (void)k1_1798;
float k2_1799 = (t_1795 * t_1795); (void)k2_1799;
(void)js_mcall(o_1792, W[266], M_push, 1, Vs({ js_arr(Vs({ N((((k0_1797 * num(idx(a_1786, 0))) + (k1_1798 * num(idx(c_1791, 0)))) + (k2_1799 * num(idx(b_1788, 0))))), N((((k0_1797 * num(idx(a_1786, 1))) + (k1_1798 * num(idx(c_1791, 1)))) + (k2_1799 * num(idx(b_1788, 1))))), N((((k0_1797 * num(idx(a_1786, 2))) + (k1_1798 * num(idx(c_1791, 2)))) + (k2_1799 * num(idx(b_1788, 2))))) }), 3) })); } }
return o_1792;
return UNDEF;
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b366(V a_2433) {
return b271(num(a_2433), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w366(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b366((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b367(V *E, V p_3101) {
V x_2440 = idx(p_3101, 0); (void)x_2440; V y_2441 = idx(p_3101, 1); (void)y_2441; V w_2442 = idx(p_3101, 2); (void)w_2442; return js_mcall(E[0], W[881], M_none, 3, Vs({ N((num(x_2440) * num(E[1]))), N(((num(y_2441) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_2442) * num(E[1]))) }));
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b343(V B_2305, V H_2306, V back_2307) {
V kind_2308 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2305, W[812], &C[1341]), S(W[171]) })); (void)kind_2308;
if ((eq(kind_2308, S(W[369])))) { return UNDEF; }
V c_2309 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2305, W[812], &C[1342]), S(W[171]) })); (void)c_2309;
V z_2310 = b242(get(B_2305, W[812], &C[1343]), S(W[171]), c_2309); (void)z_2310;
V s_2311 = js_call(mix_1648, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_2305, W[812], &C[1344]), W[171], &C[1345]), W[26], &C[1346]) })); (void)s_2311;
V tall_2312 = js_call(mix_1648, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_2305, W[812], &C[1347]), W[171], &C[1348]), W[26], &C[1349]) })); (void)tall_2312;
V band_2313 = ({ auto t_3053 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(B_2305, W[812], &C[1350]), S(W[171]) })); tru(t_3053) ? t_3053 : b240(c_2309, N(0.3f)); }); (void)band_2313;
float y0_2314 = 0.44f; (void)y0_2314;
V Rr_2315 = js_fn(w344, Vs({ s_2311 }), 1); (void)Rr_2315;
V badge_2316 = js_fn(w345, Vs({ H_2306 }), 1); (void)badge_2316;
V peak_2317 = js_fn(w347, Vs({ s_2311, val(y0_2314), H_2306 }), 3); (void)peak_2317;
V brim_2318 = js_fn(w349, Vs({ H_2306 }), 1); (void)brim_2318;
V dome_2319 = js_fn(w350, Vs({ val(y0_2314), s_2311, H_2306, c_2309 }), 4); (void)dome_2319;
int m_2320 = ((eq(kind_2308, S(W[580]))) ? (-1) : 1); (void)m_2320;
bool peakBack_2321 = (((float)(m_2320) * num(idx(get(H_2306, W[830], &C[1354]), 2))) < (-0.05f)); (void)peakBack_2321;
if (((js_retest("ap", kind_2308)) && (js_retest("Baseball|backwards", kind_2308)))) { V p_2356 = b237(c_2309, z_2310, N(0.28f)); (void)p_2356;
if (tru(back_2307)) { if ((peakBack_2321)) { (void)js_call(peak_2317, 2, Vs({ N((float)(m_2320)), p_2356 })); }
return UNDEF; }
(void)js_call(dome_2319, 1, Vs({ N(0.82f) }));
V top_2357 = js_mcall(H_2306, W[881], M_none, 3, Vs({ N((float)(0)), N((y0_2314 + 0.84f)), N((float)(0)) })); (void)top_2357;
V o_2358 = js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(top_2357, 0), idx(top_2357, 1) })); (void)o_2358;
(void)b246(idx(o_2358, 0), idx(o_2358, 1), N((0.07f * num(get(H_2306, W[879], &C[1355])))), p_2356);
if (((m_2320 > 0))) { (void)js_call(badge_2316, 5, Vs({ N((y0_2314 + 0.445f)), N((0.23f * num(s_2311))), N(0.8f), z_2310, c_2309 })); } else { if (((num(idx(get(H_2306, W[830], &C[1356]), 2)) > (float)(0)))) { V q_2359 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[293], M_map, 1, Vs({ js_fn(w351, Vs({ H_2306, val(y0_2314), s_2311 }), 3) })); (void)q_2359;
(void)b245(q_2359, idx(get(get(P_1639, W[672], &C[1357]), W[493], &C[1358]), get(get(get(B_2305, W[812], &C[1359]), W[354], &C[1360]), W[353], &C[1361])), UNDEF); } }
if (!(peakBack_2321)) { (void)js_call(peak_2317, 2, Vs({ N((float)(m_2320)), p_2356 })); }
return UNDEF; }
if (tru(back_2307)) { if (((eq(kind_2308, S(W[590]))) || (eq(kind_2308, S(W[589]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_2308, S(W[581])))) { (void)js_call(dome_2319, 2, Vs({ N((0.88f * num(tall_2312))), N(1.13f) }));
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.1f)), N((1.16f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.22f)), N((1.17f * num(s_2311))) }), 2) }), 2), band_2313);
V q_2363 = js_mcall(H_2306, W[881], M_none, 3, Vs({ N((float)(0)), N((y0_2314 + (0.98f * num(tall_2312)))), N((float)(0)) })); (void)q_2363;
V o_2364 = js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(q_2363, 0), idx(q_2363, 1) })); (void)o_2364;
(void)b246(idx(o_2364, 0), idx(o_2364, 1), N(((0.22f * num(s_2311)) * num(get(H_2306, W[879], &C[1362])))), z_2310); }
if ((eq(kind_2308, S(W[582])))) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.02f)), N((1.62f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.05f)), N((1.62f * num(s_2311))) }), 2) }), 2), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.04f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (1.15f * num(tall_2312)))), N((1.12f * num(s_2311))) }), 2) }), 2), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 + 0.06f)), N((1.05f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.3f)), N((1.06f * num(s_2311))) }), 2) }), 2), z_2310); }
if ((eq(kind_2308, S(W[583])))) { (void)js_call(brim_2318, 3, Vs({ js_fn(w352, Vs({ s_2311 }), 1), js_fn(w353, Vs({ val(y0_2314) }), 1), c_2309 }));
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.08f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (0.6f * num(tall_2312)))), N((0.92f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (0.76f * num(tall_2312)))), N((0.7f * num(s_2311))) }), 2) }), 3), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 + 0.05f)), N((1.08f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.26f)), N((1.03f * num(s_2311))) }), 2) }), 2), band_2313); }
if ((eq(kind_2308, S(W[584])))) { (void)js_call(brim_2318, 3, Vs({ js_fn(w354, Vs({ s_2311 }), 1), js_fn(w355, Vs({ val(y0_2314) }), 1), c_2309 }));
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.06f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (0.62f * num(tall_2312)))), N((0.9f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (0.8f * num(tall_2312)))), N((0.6f * num(s_2311))) }), 2) }), 3), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 + 0.04f)), N((1.07f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.2f)), N((1.03f * num(s_2311))) }), 2) }), 2), band_2313); }
if ((eq(kind_2308, S(W[585])))) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.72f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.06f)), N((1.72f * num(s_2311))) }), 2) }), 2), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.04f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (0.55f * num(tall_2312)))), N((1.02f * num(s_2311))) }), 2) }), 2), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 + 0.07f)), N((1.05f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.28f)), N((1.05f * num(s_2311))) }), 2) }), 2), z_2310); }
if ((eq(kind_2308, S(W[586])))) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 + 0.1f)), N((1.1f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + (0.72f * num(tall_2312)))), N((0.94f * num(s_2311))) }), 2) }), 2), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.2f)), N((1.42f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.16f)), N((1.1f * num(s_2311))) }), 2) }), 2), b237(c_2309, z_2310, N(0.14f))); }
if ((eq(kind_2308, S(W[587])))) { V q_2368 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_2314) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_2314 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_2314 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_2314 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_2314 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_2314 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_2314 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_2314 + 0.02f)) }), 2) }), 8), W[293], M_map, 1, Vs({ js_fn(w356, Vs({ H_2306, s_2311 }), 2) })); (void)q_2368;
(void)b245(b269(q_2368, (float)(4)), c_2309, UNDEF);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.06f)), N((1.07f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.08f)), N((1.07f * num(s_2311))) }), 2) }), 2), band_2313);
V a_2369 = js_mcall(H_2306, W[880], M_none, 2, Vs({ N(0.08f), N((y0_2314 + (0.84f * num(s_2311)))) })); (void)a_2369;
V b_2370 = js_mcall(H_2306, W[880], M_none, 2, Vs({ N(0.14f), N((y0_2314 + (1.f * num(s_2311)))) })); (void)b_2370;
(void)b244(js_arr(Vs({ a_2369, b_2370 }), 2), N((0.09f * num(get(H_2306, W[879], &C[1364])))), c_2309, UNDEF); }
if ((eq(kind_2308, S(W[588])))) { float r_2372 = (0.86f * num(s_2311)); (void)r_2372;
int N_2373 = 10; (void)N_2373;
float lo_2374 = (y0_2314 + 0.22f); (void)lo_2374;
V o_2375 = js_arr(nullptr, 0); (void)o_2375;
{ V l_3055 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3055.t != T_OBJ || l_3055.o->kind != K_ARR) js_bad("for of"); else for (int i_3056 = 0; i_3056 < l_3055.o->n; i_3056++) { V w_2376 = l_3055.o->v[i_3056]; (void)w_2376; { V p_2377 = js_arr(nullptr, 0); (void)p_2377;
{ int i_2380 = 0; (void)i_2380; for (; ((i_2380 <= N_2373)); i_2380++) { float a_2381 = ((((float)(i_2380) / (float)(N_2373)) * PI_1650) + (tru(w_2376) ? (float)(0) : PI_1650)); (void)a_2381;
float aa_2382 = (a_2381 - (PI_1650 / (float)(2))); (void)aa_2382;
(void)js_mcall(p_2377, W[266], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2382) * r_2372)), N(((lo_2374 + (0.32f * num(tall_2312))) + (tru((i_2380 % 2)) ? (0.34f * num(tall_2312)) : (float)(0)))), N((cosf(aa_2382) * r_2372)) }), 3) })); } }
{ int i_2383 = N_2373; (void)i_2383; for (; ((i_2383 >= 0)); i_2383--) { float aa_2384 = (((((float)(i_2383) / (float)(N_2373)) * PI_1650) + (tru(w_2376) ? (float)(0) : PI_1650)) - (PI_1650 / (float)(2))); (void)aa_2384;
(void)js_mcall(p_2377, W[266], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2384) * r_2372)), N(lo_2374), N((cosf(aa_2384) * r_2372)) }), 3) })); } }
V f_2378 = js_mcall(p_2377, W[293], M_map, 1, Vs({ js_fn(w357, Vs({ H_2306 }), 1) })); (void)f_2378;
bool front_2379 = (num(js_mcall(f_2378, W[928], M_reduce, 2, Vs({ js_fn(w358, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_2379;
(void)js_mcall(o_2375, W[266], M_push, 1, Vs({ js_arr(Vs({ B(front_2379), f_2378 }), 2) })); } } }
(void)js_mcall(js_mcall(o_2375, W[929], M_sort, 1, Vs({ js_fn(w359, nullptr, 0) })), W[251], M_forEach, 1, Vs({ js_fn(w360, Vs({ H_2306, c_2309, band_2313 }), 3) }));
{ V l_3062 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_3062.t != T_OBJ || l_3062.o->kind != K_ARR) js_bad("for of"); else for (int i_3063 = 0; i_3063 < l_3062.o->n; i_3063++) { V a_2393 = l_3062.o->v[i_3063]; (void)a_2393; { V q_2394 = js_mcall(H_2306, W[881], M_none, 3, Vs({ N((sinf(num(a_2393)) * r_2372)), N((lo_2374 + 0.16f)), N(((cosf(num(a_2393)) * r_2372) * 1.02f)) })); (void)q_2394;
if (((num(idx(q_2394, 2)) > 0.1f))) { V p_2395 = js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(q_2394, 0), idx(q_2394, 1) })); (void)p_2395;
(void)b246(idx(p_2395, 0), idx(p_2395, 1), N((0.075f * num(get(H_2306, W[879], &C[1366])))), (tru(a_2393) ? S(W[374]) : S(W[485]))); } } } } }
if (((eq(kind_2308, S(W[589]))) || (eq(kind_2308, S(W[590]))))) { bool wz_2396 = eq(kind_2308, S(W[590])); (void)wz_2396;
float h_2397 = (((wz_2396) ? 1.75f : 1.15f) * num(tall_2312)); (void)h_2397;
float r_2398 = ((wz_2396) ? 1.06f : 0.66f); (void)r_2398;
float lo_2399 = ((wz_2396) ? y0_2314 : 0.78f); (void)lo_2399;
if ((wz_2396)) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.04f)), N((1.7f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.03f)), N((1.7f * num(s_2311))) }), 2) }), 2), c_2309); }
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(lo_2399), N((r_2398 * num(s_2311))) }), 2), js_arr(Vs({ N((lo_2399 + (h_2397 * 0.5f))), N(((r_2398 * num(s_2311)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_2399 + h_2397)), N(0.03f) }), 2) }), 3), c_2309);
if ((wz_2396)) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((lo_2399 + 0.04f)), N((1.06f * num(s_2311))) }), 2), js_arr(Vs({ N((lo_2399 + 0.24f)), N((0.95f * num(s_2311))) }), 2) }), 2), z_2310); }
{ V l_3065 = ((wz_2396) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_3065.t != T_OBJ || l_3065.o->kind != K_ARR) js_bad("for of"); else for (int i_3066 = 0; i_3066 < l_3065.o->n; i_3066++) { V t_3067 = l_3065.o->v[i_3066]; V x_2400 = idx(t_3067, 0); (void)x_2400; V y_2401 = idx(t_3067, 1); (void)y_2401; { (void)b259(H_2306, N((num(x_2400) * r_2398)), N((lo_2399 + ((num(y_2401) * h_2397) * 0.75f))), 0.1f, js_fn(w362, Vs({ val(wz_2396), z_2310 }), 2), N(0.55f)); } } }
if (!(wz_2396)) { V q_2402 = js_mcall(H_2306, W[881], M_none, 3, Vs({ N((float)(0)), N((lo_2399 + h_2397)), N((float)(0)) })); (void)q_2402;
V o_2403 = js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(q_2402, 0), idx(q_2402, 1) })); (void)o_2403;
(void)b246(idx(o_2403, 0), idx(o_2403, 1), N((0.16f * num(get(H_2306, W[879], &C[1368])))), z_2310); } }
if ((eq(kind_2308, S(W[591])))) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_2311), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_2311)))), N((0.97f * powr(num(s_2311), 0.3f))) }), 2) }), 2), c_2309); }
if ((eq(kind_2308, S(W[592])))) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.02f)), N((1.34f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.06f)), N((1.3f * num(s_2311))) }), 2) }), 2), c_2309);
(void)js_call(dome_2319, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_3068 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_3068.t != T_OBJ || l_3068.o->kind != K_ARR) js_bad("for of"); else for (int i_3069 = 0; i_3069 < l_3068.o->n; i_3069++) { V x_2404 = l_3068.o->v[i_3069]; (void)x_2404; { if (((num(idx(get(H_2306, W[830], &C[1369]), 2)) > 0.1f))) { (void)({ auto a_3071 = js_arr(Vs({ js_mcall(H_2306, W[882], M_none, 3, Vs({ x_2404, N((y0_2314 + 0.2f)), N(1.05f) })), js_mcall(H_2306, W[882], M_none, 3, Vs({ N((num(x_2404) * 0.9f)), N(((y0_2314 + 0.86f) - (fabsf(num(x_2404)) * 0.3f))), N(0.45f) })) }), 2); auto a_3072 = N((0.12f * num(get(H_2306, W[879], &C[1370])))); auto a_3073 = b237(c_2309, z_2310, N(0.25f)); auto a_3074 = UNDEF; b244(a_3071, a_3072, a_3073, a_3074); }); } } } } }
if ((eq(kind_2308, S(W[594])))) { (void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 + 0.28f)), N((1.06f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.52f)), N(((1.38f * num(s_2311)) * (0.8f + (0.2f * num(tall_2312))))) }), 2), js_arr(Vs({ N((y0_2314 + 0.7f)), N((1.2f * num(s_2311))) }), 2) }), 3), c_2309);
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.08f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.3f)), N((1.08f * num(s_2311))) }), 2) }), 2), band_2313);
(void)js_call(badge_2316, 4, Vs({ N((y0_2314 + 0.5f)), N((0.17f * num(s_2311))), N(1.1f), z_2310 }));
if (!(peakBack_2321)) { (void)js_call(peak_2317, 2, Vs({ N((float)(1)), DARK_1653 })); } }
if ((eq(kind_2308, S(W[595])))) { { V l_3075 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3075.t != T_OBJ || l_3075.o->kind != K_ARR) js_bad("for of"); else for (int i_3076 = 0; i_3076 < l_3075.o->n; i_3076++) { V m_2405 = l_3075.o->v[i_3076]; (void)m_2405; { V q_2406 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_2312)))), N((-0.1f)) }), 3) }), 3), W[293], M_map, 1, Vs({ js_fn(w363, Vs({ H_2306, m_2405 }), 2) })); (void)q_2406;
(void)b244(q_2406, N(((0.36f * num(s_2311)) * num(get(H_2306, W[879], &C[1371])))), c_2309, UNDEF);
if (((num(idx(get(H_2306, W[830], &C[1372]), 2)) > (float)(0)))) { (void)b244(js_arr(Vs({ idx(q_2406, 1), idx(q_2406, 2) }), 2), N(((0.15f * num(s_2311)) * num(get(H_2306, W[879], &C[1373])))), (((eq(z_2310, DARK_1653)) || (eq(z_2310, PALE_1655))) ? S(W[490]) : z_2310), UNDEF); } } } } }
if ((eq(kind_2308, S(W[596])))) { { int i_2409 = 0; (void)i_2409; for (; ((i_2409 < 12)); i_2409++) { float a_2410 = (((float)(i_2409) / (float)(12)) * TAU_1651); (void)a_2410;
V q_2411 = js_mcall(H_2306, W[881], M_none, 3, Vs({ N((sinf(a_2410) * 0.92f)), N(0.55f), N((cosf(a_2410) * 0.92f)) })); (void)q_2411;
if (((num(idx(q_2411, 2)) < (-0.1f)))) { continue; }
V o_2412 = js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(q_2411, 0), idx(q_2411, 1) })); (void)o_2412;
float k_2413 = (((tru((i_2409 % 2)) ? 0.2f : 0.15f) * num(s_2311)) * num(get(H_2306, W[879], &C[1374]))); (void)k_2413;
V col_2414 = (tru((i_2409 % 2)) ? c_2309 : b237(c_2309, PALE_1655, N(0.55f))); (void)col_2414;
{ int j_2415 = 0; (void)j_2415; for (; ((j_2415 < 5)); j_2415++) { (void)b246(js_add(idx(o_2412, 0), ((cosf(((float)(j_2415) * 1.257f)) * k_2413) * 0.7f)), js_add(idx(o_2412, 1), ((sinf(((float)(j_2415) * 1.257f)) * k_2413) * 0.7f)), N((k_2413 * 0.55f)), col_2414); } }
(void)b246(idx(o_2412, 0), idx(o_2412, 1), N((k_2413 * 0.45f)), ((eq(z_2310, DARK_1653)) ? S(W[488]) : z_2310)); } } }
if ((eq(kind_2308, S(W[597])))) { (void)js_call(dome_2319, 1, Vs({ N(0.8f) }));
(void)js_call(peak_2317, 2, Vs({ N((float)(1)), z_2310 }));
float a_2416 = ((num(({ auto t_3078 = get(B_2305, W[249], &C[1375]); tru(t_3078) ? t_3078 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_3079 = idx(idx(get(B_2305, W[809], &C[1376]), get(I_1641, W[849], &C[1377])), 1); tru(t_3079) ? t_3079 : N((float)(0)); })) * (float)(3))); (void)a_2416;
V t_2417 = js_arr(Vs({ N(((cosf(a_2416) * 0.62f) * num(s_2311))), N((y0_2314 + 1.02f)), N(((sinf(a_2416) * 0.62f) * num(s_2311))) }), 3); (void)t_2417;
V n_2418 = js_mcall(H_2306, W[882], M_none, 3, Vs({ N((float)(0)), N((y0_2314 + 0.8f)), N((float)(0)) })); (void)n_2418;
V k_2419 = js_mcall(H_2306, W[882], M_none, 3, Vs({ N((float)(0)), N((y0_2314 + 1.02f)), N((float)(0)) })); (void)k_2419;
(void)b244(js_arr(Vs({ n_2418, k_2419 }), 2), N((0.07f * num(get(H_2306, W[879], &C[1378])))), DARK_1653, UNDEF);
(void)b244(js_arr(Vs({ js_mcall(H_2306, W[882], M_none, 3, Vs({ N((-num(idx(t_2417, 0)))), idx(t_2417, 1), N((-num(idx(t_2417, 2)))) })), ({ V t_3080 = H_2306; V t_3081 = ({ V t_3082 = js_arr(nullptr, 0); js_push_all(t_3082, t_2417); t_3082; }); js_mcall(t_3080, W[882], M_none, t_3081.o->n, t_3081.o->v); }) }), 2), N((0.15f * num(get(H_2306, W[879], &C[1379])))), z_2310, UNDEF); }
if ((eq(kind_2308, S(W[598])))) { V o_2420 = js_arr(nullptr, 0); (void)o_2420;
{ int i_2421 = 0; (void)i_2421; for (; ((i_2421 < 28)); i_2421++) { float a_2422 = (((float)(i_2421) / (float)(28)) * TAU_1651); (void)a_2422;
(void)js_mcall(o_2420, W[266], M_push, 1, Vs({ js_mcall(H_2306, W[882], M_none, 3, Vs({ N(((sinf(a_2422) * 0.8f) * num(s_2311))), N(((1.45f + (0.06f * sinf((num(({ auto t_3083 = get(B_2305, W[249], &C[1380]); tru(t_3083) ? t_3083 : N((float)(0)); })) * (float)(3))))) + (cosf(a_2422) * 0.16f))), N(((cosf(a_2422) * 0.8f) * num(s_2311))) })) })); } }
(void)b244(o_2420, N((0.13f * num(get(H_2306, W[879], &C[1381])))), c_2309, N((float)(1))); }
if ((eq(kind_2308, S(W[599])))) { float h_2423 = (1.05f * num(tall_2312)); (void)h_2423;
float sw_2424 = (mx((-0.7f), mn(0.7f, (tru(get(B_2305, W[340], &C[1382])) ? ((-num(idx(idx(get(B_2305, W[340], &C[1383]), get(I_1641, W[849], &C[1384])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_2424;
V o_2425 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_2311))), N((y0_2314 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_2311))), N((y0_2314 + (0.62f * h_2423))) }), 2), js_arr(Vs({ N((sw_2424 * 0.5f)), N((y0_2314 + (h_2423 * 1.1f))) }), 2), js_arr(Vs({ N((sw_2424 * 1.6f)), N((y0_2314 + (h_2423 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_2311))), N((y0_2314 + (0.5f * h_2423))) }), 2), js_arr(Vs({ N((1.08f * num(s_2311))), N((y0_2314 + 0.1f)) }), 2) }), 6), W[293], M_map, 1, Vs({ js_fn(w364, Vs({ H_2306 }), 1) })); (void)o_2425;
(void)b245(b269(o_2425, (float)(4)), c_2309, N((0.06f * num(get(H_2306, W[879], &C[1385])))));
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.08f)), N((1.14f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.2f)), N((1.14f * num(s_2311))) }), 2) }), 2), ((eq(z_2310, DARK_1653)) ? PALE_1655 : z_2310));
V p_2426 = js_mcall(H_2306, W[880], M_none, 2, Vs({ N((sw_2424 * 1.7f)), N((y0_2314 + (h_2423 * 0.62f))) })); (void)p_2426;
(void)b246(idx(p_2426, 0), idx(p_2426, 1), N(((0.2f * num(s_2311)) * num(get(H_2306, W[879], &C[1386])))), ((eq(z_2310, DARK_1653)) ? PALE_1655 : z_2310)); }
if ((eq(kind_2308, S(W[600])))) { { V l_3087 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3087.t != T_OBJ || l_3087.o->kind != K_ARR) js_bad("for of"); else for (int i_3088 = 0; i_3088 < l_3087.o->n; i_3088++) { V m_2428 = l_3087.o->v[i_3088]; (void)m_2428; { V q_2429 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_2314 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_2314 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_2314 + 0.6f) + (0.45f * num(tall_2312)))), N((float)(0)) }), 3) }), 3), W[293], M_map, 1, Vs({ js_fn(w365, Vs({ H_2306, m_2428, s_2311 }), 3) })); (void)q_2429;
V e_2430 = ({ auto a_3093 = ({ V t_3090 = js_arr(nullptr, 0); js_push_all(t_3090, js_mcall(idx(q_2429, 0), W[298], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3090, N((float)(0))); t_3090; }); auto a_3094 = ({ V t_3091 = js_arr(nullptr, 0); js_push_all(t_3091, js_mcall(idx(q_2429, 1), W[298], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3091, N((float)(0))); t_3091; }); auto a_3095 = ({ V t_3092 = js_arr(nullptr, 0); js_push_all(t_3092, js_mcall(idx(q_2429, 2), W[298], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3092, N((float)(0))); t_3092; }); auto a_3096 = (float)(8); auto a_3097 = 0.6f; b249(a_3093, a_3094, a_3095, a_3096, a_3097); }); (void)e_2430;
{ int i_2432 = 1; (void)i_2432; for (; (((float)(i_2432) < js_len(e_2430))); i_2432++) { (void)b244(js_arr(Vs({ idx(e_2430, (i_2432 - 1)), idx(e_2430, i_2432) }), 2), N(((0.34f * num(get(H_2306, W[879], &C[1387]))) * ((float)(1) - (((float)(i_2432) / js_len(e_2430)) * 0.75f)))), ((eq(z_2310, DARK_1653)) ? PALE_1655 : z_2310), UNDEF); } } } } }
(void)js_call(dome_2319, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N((y0_2314 - 0.03f)), N((1.13f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.16f)), N((1.13f * num(s_2311))) }), 2) }), 2), b240(c_2309, N(0.3f))); }
if ((eq(kind_2308, S(W[601])))) { (void)js_call(dome_2319, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b260(H_2306, js_fn(w366, nullptr, 0), (1.17f * powr(num(s_2311), 0.5f)), c_2309, UNDEF);
{ V l_3098 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_3098.t != T_OBJ || l_3098.o->kind != K_ARR) js_bad("for of"); else for (int i_3099 = 0; i_3099 < l_3098.o->n; i_3099++) { V x_2434 = l_3098.o->v[i_3099]; (void)x_2434; { V o_2435 = js_arr(nullptr, 0); (void)o_2435;
{ int i_2436 = 0; (void)i_2436; for (; ((i_2436 <= 10)); i_2436++) { V a_2437 = js_call(mix_1648, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_2436) / (float)(10))) })); (void)a_2437;
V q_2438 = js_mcall(H_2306, W[881], M_none, 3, Vs({ x_2434, N((cosf(num(a_2437)) * 1.22f)), N((sinf(num(a_2437)) * 1.22f)) })); (void)q_2438;
if (((num(idx(q_2438, 2)) > (float)(0)))) { (void)js_mcall(o_2435, W[266], M_push, 1, Vs({ js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(q_2438, 0), idx(q_2438, 1) })) })); } } }
(void)b244(o_2435, N((0.1f * num(get(H_2306, W[879], &C[1388])))), z_2310, UNDEF); } } } }
if ((eq(kind_2308, S(W[593])))) { V q_2439 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[293], M_map, 1, Vs({ js_fn(w367, Vs({ H_2306, s_2311, tall_2312 }), 3) })); (void)q_2439;
{ V l_3102 = q_2439; if (l_3102.t != T_OBJ || l_3102.o->kind != K_ARR) js_bad("for of"); else for (int i_3103 = 0; i_3103 < l_3102.o->n; i_3103++) { V t_2443 = l_3102.o->v[i_3103]; (void)t_2443; { V o_2444 = js_mcall(H_2306, W[880], M_none, 2, Vs({ idx(t_2443, 0), idx(t_2443, 1) })); (void)o_2444;
(void)b246(idx(o_2444, 0), idx(o_2444, 1), N(((0.56f * num(s_2311)) * num(get(H_2306, W[879], &C[1389])))), c_2309); } } }
(void)b265(H_2306, js_arr(Vs({ js_arr(Vs({ N(y0_2314), N((1.02f * num(s_2311))) }), 2), js_arr(Vs({ N((y0_2314 + 0.55f)), N((1.05f * num(s_2311))) }), 2) }), 2), b237(c_2309, z_2310, N(0.1f))); }
return UNDEF;
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b369(V *E, float v_2460) {
return (v_2460 * num(get(E[0], W[807], &C[1399])));
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b370(V *E, V v_2461) {
return js_call(add_1642, 3, Vs({ idx(E[0], get(I_1641, W[847], &C[1400])), js_call(sub_1643, 2, Vs({ idx(E[0], get(I_1641, W[848], &C[1401])), idx(E[0], get(I_1641, W[847], &C[1402])) })), v_2461 }));
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b371(V *E, V v_2462) {
V k_2463 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_2463;
V x_2464 = js_call(cl_1649, 3, Vs({ v_2462, N((float)(0)), N((float)(1)) })); (void)x_2464;
int i_2465 = 0; (void)i_2465;
while ((((i_2465 < 2)) && ((num(idx(k_2463, (i_2465 + 1))) < num(x_2464))))) { (void)i_2465++; }
float t_2466 = ((num(x_2464) - num(idx(k_2463, i_2465))) / (num(idx(k_2463, (i_2465 + 1))) - num(idx(k_2463, i_2465)))); (void)t_2466;
return js_call(mix_1648, 3, Vs({ idx(E[0], i_2465), idx(E[0], (i_2465 + 1)), N(((t_2466 * t_2466) * ((float)(3) - ((float)(2) * t_2466)))) }));
return UNDEF;
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b372(V *E, float v_2467) {
return js_call(unit_1645, 2, Vs({ js_call(add_1642, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_2467)), N((num(idx(E[0], 1)) * v_2467)), N((num(idx(E[0], 2)) * v_2467)) }), 3), E[1], N(((float)(1) - v_2467)) })), E[0] }));
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b373(V *E, V v_2468, V a_2469, V more_2470) {
if (more_2470.t == T_UNDEF) more_2470 = N((float)(0)); V R_2471 = js_call(E[0], 1, Vs({ js_call(cl_1649, 1, Vs({ v_2468 })) })); (void)R_2471;
V w_2472 = js_add(js_call(E[1], 1, Vs({ v_2468 })), more_2470); (void)w_2472;
float x_2473 = (sinf(num(a_2469)) * num(w_2472)); (void)x_2473;
float z_2474 = ((cosf(num(a_2469)) * num(w_2472)) * num(E[2])); (void)z_2474;
V c_2475 = js_call(E[3], 1, Vs({ v_2468 })); (void)c_2475;
return js_arr(Vs({ js_add(js_add(idx(c_2475, 0), (num(idx(R_2471, 0)) * x_2473)), (((num(idx(R_2471, 1)) * num(idx(E[4], 2))) - (num(idx(R_2471, 2)) * num(idx(E[4], 1)))) * z_2474)), js_add(js_add(idx(c_2475, 1), (num(idx(R_2471, 1)) * x_2473)), (((num(idx(R_2471, 2)) * num(idx(E[4], 0))) - (num(idx(R_2471, 0)) * num(idx(E[4], 2)))) * z_2474)), js_add(js_add(idx(c_2475, 2), (num(idx(R_2471, 2)) * x_2473)), (((num(idx(R_2471, 0)) * num(idx(E[4], 1))) - (num(idx(R_2471, 1)) * num(idx(E[4], 0)))) * z_2474)) }), 3);
return UNDEF;
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ring, avatar-draw.js:247 */
static V b374(V *E, V v_2476, float n_2477, V more_2478) {
V R_2479 = js_call(E[0], 1, Vs({ js_call(cl_1649, 1, Vs({ v_2476 })) })); (void)R_2479;
V w_2480 = js_add(js_call(E[1], 1, Vs({ v_2476 })), more_2478); (void)w_2480;
V c_2481 = js_call(E[2], 1, Vs({ v_2476 })); (void)c_2481;
float Zx_2482 = ((num(idx(R_2479, 1)) * num(idx(E[3], 2))) - (num(idx(R_2479, 2)) * num(idx(E[3], 1)))); (void)Zx_2482;
float Zy_2483 = ((num(idx(R_2479, 2)) * num(idx(E[3], 0))) - (num(idx(R_2479, 0)) * num(idx(E[3], 2)))); (void)Zy_2483;
float Zz_2484 = ((num(idx(R_2479, 0)) * num(idx(E[3], 1))) - (num(idx(R_2479, 1)) * num(idx(E[3], 0)))); (void)Zz_2484;
V l_2485 = js_arr(nullptr, 0); (void)l_2485;
{ int k_2486 = 0; (void)k_2486; for (; (((float)(k_2486) < n_2477)); k_2486++) { float a_2487 = (((float)(k_2486) / n_2477) * TAU_1651); (void)a_2487;
float x_2488 = (sinf(a_2487) * num(w_2480)); (void)x_2488;
float z_2489 = ((cosf(a_2487) * num(w_2480)) * num(E[4])); (void)z_2489;
(void)js_mcall(l_2485, W[266], M_push, 1, Vs({ js_arr(Vs({ js_add(ox_1665, (num(js_add(js_add(idx(c_2481, 0), (num(idx(R_2479, 0)) * x_2488)), (Zx_2482 * z_2489))) * num(S_1664))), N((num(oy_1666) - ((num(js_add(js_add(idx(c_2481, 1), (num(idx(R_2479, 1)) * x_2488)), (Zy_2483 * z_2489))) - (num(js_add(js_add(idx(c_2481, 2), (num(idx(R_2479, 2)) * x_2488)), (Zz_2484 * z_2489))) * 0.16f)) * num(S_1664)))) }), 2) })); } }
return l_2485;
return UNDEF;
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b368(V B_2445) {
V F_2446 = js_mcall(B_2445, W[846], M_none, 0, nullptr); (void)F_2446;
V D_2447 = get(B_2445, W[813], &C[1390]); (void)D_2447;
V q_2448 = get(B_2445, W[809], &C[1391]); (void)q_2448;
V r_2449 = get(get(F_2446, W[603], &C[1392]), W[105], &C[1393]); (void)r_2449;
V f_2450 = get(get(F_2446, W[603], &C[1394]), W[830], &C[1395]); (void)f_2450;
V u_2451 = get(get(F_2446, W[603], &C[1396]), W[828], &C[1397]); (void)u_2451;
V H_2452 = js_mcall(get(D_2447, W[191], &C[1398]), W[293], M_map, 1, Vs({ js_fn(w369, Vs({ D_2447 }), 1) })); (void)H_2452;
float deep_2453 = 0.62f; (void)deep_2453;
V C_2454 = js_fn(w370, Vs({ q_2448 }), 1); (void)C_2454;
V half_2455 = js_fn(w371, Vs({ H_2452 }), 1); (void)half_2455;
V hr_2456 = get(get(F_2446, W[805], &C[1403]), W[105], &C[1404]); (void)hr_2456;
V turn_2457 = js_fn(w372, Vs({ r_2449, hr_2456 }), 2); (void)turn_2457;
V skin_2458 = js_fn(w373, Vs({ turn_2457, half_2455, val(deep_2453), C_2454, u_2451 }), 5); (void)skin_2458;
V ring_2459 = js_fn(w374, Vs({ turn_2457, half_2455, C_2454, u_2451, val(deep_2453) }), 5); (void)ring_2459;
return js_objlit(KT[281], Vs({ F_2446, D_2447, C_2454, half_2455, skin_2458, ring_2459, f_2450, B((num(idx(f_2450, 2)) > 0.06f)), N(fabsf(num(idx(f_2450, 0)))) }), 9);
return UNDEF;
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:251 */
static float b377(V a_2494, V b_2495) {
return ({ auto t_3105 = (num(idx(a_2494, 0)) - num(idx(b_2495, 0))); tru(t_3105) ? t_3105 : (num(idx(a_2494, 1)) - num(idx(b_2495, 1))); });
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:251 */
static float b378(V o_2496, V a_2497, V b_2498) {
return (((num(idx(a_2497, 0)) - num(idx(o_2496, 0))) * (num(idx(b_2498, 1)) - num(idx(o_2496, 1)))) - ((num(idx(a_2497, 1)) - num(idx(o_2496, 1))) * (num(idx(b_2498, 0)) - num(idx(o_2496, 0)))));
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:251 */
static V b376(V p_2491) {
p_2491 = js_mcall(js_mcall(p_2491, W[298], M_slice, 0, nullptr), W[929], M_sort, 1, Vs({ js_fn(w377, nullptr, 0) }));
V c_2492 = js_fn(w378, nullptr, 0); (void)c_2492;
V h_2493 = js_arr(nullptr, 0); (void)h_2493;
{ V l_3106 = js_arr(Vs({ p_2491, js_mcall(js_mcall(p_2491, W[298], M_slice, 0, nullptr), W[295], M_reverse, 0, nullptr) }), 2); if (l_3106.t != T_OBJ || l_3106.o->kind != K_ARR) js_bad("for of"); else for (int i_3107 = 0; i_3107 < l_3106.o->n; i_3107++) { V l_2499 = l_3106.o->v[i_3107]; (void)l_2499; { float s_2500 = js_len(h_2493); (void)s_2500;
{ V l_3109 = l_2499; if (l_3109.t != T_OBJ || l_3109.o->kind != K_ARR) js_bad("for of"); else for (int i_3110 = 0; i_3110 < l_3109.o->n; i_3110++) { V q_2501 = l_3109.o->v[i_3110]; (void)q_2501; { while ((((js_len(h_2493) > (s_2500 + (float)(1)))) && ((num(js_call(c_2492, 3, Vs({ idx(h_2493, (js_len(h_2493) - (float)(2))), idx(h_2493, (js_len(h_2493) - (float)(1))), q_2501 }))) <= (float)(0))))) { (void)js_mcall(h_2493, W[932], M_pop, 0, nullptr); }
(void)js_mcall(h_2493, W[266], M_push, 1, Vs({ q_2501 })); } } }
(void)js_mcall(h_2493, W[932], M_pop, 0, nullptr); } } }
return h_2493;
return UNDEF;
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:253 */
static V b380(V *E, V v_2513) {
return js_mcall(E[0], W[141], M_none, 3, Vs({ v_2513, N((float)(12)), N((num(E[1]) - (num(E[2]) / (float)(2)))) }));
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:252 */
static V b379(V T_2502, V v0_2503, V v1_2504, float more_2505, V c_2506, float round_2507) {
V a_2508 = b243(js_mcall(T_2502, W[931], M_none, 1, Vs({ v0_2503 }))); (void)a_2508;
V b_2509 = b243(js_mcall(T_2502, W[931], M_none, 1, Vs({ v1_2504 }))); (void)b_2509;
float d_2510 = hyp((num(idx(b_2509, 0)) - num(idx(a_2508, 0))), (num(idx(b_2509, 1)) - num(idx(a_2508, 1)))); (void)d_2510;
V rim_2511 = js_fn(w380, Vs({ T_2502, val(more_2505), val(round_2507) }), 3); (void)rim_2511;
if (((d_2510 > (((0.55f * fabsf((num(v1_2504) - num(v0_2503)))) * num(get(get(T_2502, W[813], &C[1405]), W[802], &C[1406]))) * num(S_1664))))) { V n_2514 = js_arr(Vs({ N(((-(num(idx(b_2509, 1)) - num(idx(a_2508, 1)))) / d_2510)), N(((num(idx(b_2509, 0)) - num(idx(a_2508, 0))) / d_2510)) }), 2); (void)n_2514;
V l_2515 = js_arr(nullptr, 0); (void)l_2515;
V r_2516 = js_arr(nullptr, 0); (void)r_2516;
float M_2517 = mx((float)(2), rnd(((num(v1_2504) - num(v0_2503)) * (float)(12)))); (void)M_2517;
{ int i_2518 = 0; (void)i_2518; for (; (((float)(i_2518) <= M_2517)); i_2518++) { V p_2519 = js_call(rim_2511, 1, Vs({ js_call(mix_1648, 3, Vs({ v0_2503, v1_2504, N(((float)(i_2518) / M_2517)) })) })); (void)p_2519;
V lo_2520 = idx(p_2519, 0); (void)lo_2520;
V hi_2521 = idx(p_2519, 0); (void)hi_2521;
float least_2522 = 1000000000.f; (void)least_2522;
float most_2523 = (-1000000000.f); (void)most_2523;
{ V l_3112 = p_2519; if (l_3112.t != T_OBJ || l_3112.o->kind != K_ARR) js_bad("for of"); else for (int i_3113 = 0; i_3113 < l_3112.o->n; i_3113++) { V q_2524 = l_3112.o->v[i_3113]; (void)q_2524; { float k_2525 = ((num(idx(q_2524, 0)) * num(idx(n_2514, 0))) + (num(idx(q_2524, 1)) * num(idx(n_2514, 1)))); (void)k_2525;
if (((k_2525 < least_2522))) { least_2522 = k_2525;
lo_2520 = q_2524; }
if (((k_2525 > most_2523))) { most_2523 = k_2525;
hi_2521 = q_2524; } } } }
(void)js_mcall(l_2515, W[266], M_push, 1, Vs({ lo_2520 }));
(void)js_mcall(r_2516, W[266], M_push, 1, Vs({ hi_2521 })); } }
(void)b245(js_mcall(l_2515, W[294], M_concat, 1, Vs({ js_mcall(r_2516, W[295], M_reverse, 0, nullptr) })), c_2506, N((round_2507 * num(S_1664))));
(void)b245(b376(js_call(rim_2511, 1, Vs({ v0_2503 }))), c_2506, N((round_2507 * num(S_1664))));
(void)b245(b376(js_call(rim_2511, 1, Vs({ v1_2504 }))), c_2506, N((round_2507 * num(S_1664))));
return UNDEF; }
V p_2512 = js_arr(nullptr, 0); (void)p_2512;
{ int i_2526 = 0; (void)i_2526; for (; ((i_2526 <= 6)); i_2526++) { (void)js_mcall(p_2512, W[266], M_push, 1, Vs({ js_mcall(T_2502, W[141], M_none, 3, Vs({ js_call(mix_1648, 3, Vs({ v0_2503, v1_2504, N(((float)(i_2526) / (float)(6))) })), N((float)(8)), N((more_2505 - (round_2507 / (float)(2)))) })) })); } }
{ int i_2527 = 0; (void)i_2527; for (; ((i_2527 < 6)); i_2527++) { (void)b245(b376(js_mcall(idx(p_2512, i_2527), W[294], M_concat, 1, Vs({ idx(p_2512, (i_2527 + 1)) }))), c_2506, N((round_2507 * num(S_1664)))); } }
return UNDEF;
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:267 */
static V b382(V *E, V c_2538) {
return (tru(E[0]) ? b240(c_2538, N(0.12f)) : c_2538);
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:277 */
static V b387(V *E, V c_2585) {
return (tru(E[0]) ? b240(c_2585, N(0.12f)) : c_2585);
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b253(V *E, V v_1809, V j_1810) {
return js_call(mix_1648, 3, Vs({ v_1809, idx(idx(E[0], (num(E[1]) + (float)(1))), j_1810), N(num(E[2])) }));
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b252(V *E, float t_1806) {
float i_1807 = mn((num(E[0]) - (float)(1)), floorf((t_1806 * num(E[0])))); (void)i_1807;
float k_1808 = ((t_1806 * num(E[0])) - i_1807); (void)k_1808;
(void)js_mcall(E[1], W[266], M_push, 1, Vs({ js_mcall(idx(E[2], i_1807), W[293], M_map, 1, Vs({ js_fn(w253, Vs({ E[2], val(i_1807), val(k_1808) }), 3) })) }));
return UNDEF;
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b251(V p_1800, V a_1801, V b_1802) {
float n_1803 = (js_len(p_1800) - (float)(1)); (void)n_1803;
V o_1804 = js_arr(nullptr, 0); (void)o_1804;
V put_1805 = js_fn(w252, Vs({ val(n_1803), o_1804, p_1800 }), 3); (void)put_1805;
(void)js_call(put_1805, 1, Vs({ a_1801 }));
{ int i_1811 = 0; (void)i_1811; for (; (((float)(i_1811) <= n_1803)); i_1811++) { if ((((((float)(i_1811) / n_1803) > num(a_1801))) && ((((float)(i_1811) / n_1803) < num(b_1802))))) { (void)js_mcall(o_1804, W[266], M_push, 1, Vs({ idx(p_1800, i_1811) })); } } }
(void)js_call(put_1805, 1, Vs({ b_1802 }));
return o_1804;
return UNDEF;
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:280 */
static V b388(V p_2590) {
return b243(js_call(add_1642, 3, Vs({ p_2590, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:277 */
static V b386(V *E, V b_2573) {
V k_2574 = idx(SHOE_1719, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2573, W[812], &C[1433]), S(W[382]) }))); (void)k_2574;
V s_2575 = js_call(mix_1648, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_2573, W[812], &C[1434]), W[382], &C[1435]), W[26], &C[1436]) })); (void)s_2575;
V dim_2576 = js_fn(w387, Vs({ E[0] }), 1); (void)dim_2576;
V c_2577 = js_call(dim_2576, 1, Vs({ js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2573, W[812], &C[1437]), S(W[382]) })) })); (void)c_2577;
V low_2578 = js_call(add_1642, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_2578;
float len_2579 = (((tru(get(k_2574, W[40], &C[1438])) ? 1.35f : 0.62f) * num(s_2575)) * (tru(get(k_2574, W[38], &C[1439])) ? 1.08f : (float)(1))); (void)len_2579;
float w_2580 = (((tru(get(k_2574, W[933], &C[1440])) ? 0.4f : (tru(get(k_2574, W[38], &C[1441])) ? 0.38f : (tru(get(k_2574, W[903], &C[1442])) ? 0.58f : 0.5f))) * num(js_call(mix_1648, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_2573, W[812], &C[1443]), W[382], &C[1444]), W[26], &C[1445]) })))) * num(S_1664)); (void)w_2580;
float lift_2581 = (tru(get(k_2574, W[934], &C[1446])) ? 0.16f : (float)(0)); (void)lift_2581;
V heel_2582 = js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_2581)) })); (void)heel_2582;
V toe_2583 = js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N(len_2579) })); (void)toe_2583;
if (tru(E[4])) { if (((num(get(k_2574, W[935], &C[1447])) > 0.5f))) { V p_2586 = js_mcall(b251(b249(idx(E[5], js_add(get(I_1641, W[856], &C[1448]), E[6])), idx(E[5], js_add(get(I_1641, W[858], &C[1449]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2574, W[935], &C[1450])) * 0.5f))), N((float)(1))), W[293], M_map, 1, Vs({ at_1667 })); (void)p_2586;
set(g_1663, W[258], S(W[277]), &C[1451]);
(void)b244(p_2586, N(((0.6f * num(get(E[7], W[808], &C[1452]))) * num(S_1664))), c_2577, UNDEF);
set(g_1663, W[258], S(W[256]), &C[1453]);
(void)({ auto a_3119 = js_mcall(p_2586, W[298], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3120 = N((0.2f * num(S_1664))); auto a_3121 = js_call(dim_2576, 1, Vs({ b240(js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2573, W[812], &C[1454]), S(W[382]) })), N(0.22f)) })); auto a_3122 = UNDEF; b244(a_3119, a_3120, a_3121, a_3122); }); }
return UNDEF; }
if (tru(get(k_2574, W[936], &C[1455]))) { { V l_3123 = js_arr(Vs({ N((-0.12f)), N((len_2579 - 0.02f)) }), 2); if (l_3123.t != T_OBJ || l_3123.o->kind != K_ARR) js_bad("for of"); else for (int i_3124 = 0; i_3124 < l_3123.o->n; i_3124++) { V t_2587 = l_3123.o->v[i_3124]; (void)t_2587; { V p_2588 = b243(js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], t_2587 })), E[2], N(0.3f) }))); (void)p_2588;
(void)b246(idx(p_2588, 0), idx(p_2588, 1), N((0.13f * num(S_1664))), js_call(dim_2576, 1, Vs({ DARK_1653 }))); } } } }
if (tru(get(k_2574, W[934], &C[1456]))) { (void)b244(js_arr(Vs({ b243(js_call(add_1642, 3, Vs({ heel_2582, E[3].o->v[0], N((-0.02f)) }))), b243(js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ heel_2582, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_1664))), c_2577, UNDEF); }
if (tru(get(k_2574, W[937], &C[1457]))) { V sh_2589 = js_fn(w388, nullptr, 0); (void)sh_2589;
(void)({ auto a_3126 = js_arr(Vs({ js_call(sh_2589, 1, Vs({ heel_2582 })), js_call(sh_2589, 1, Vs({ toe_2583 })) }), 2); auto a_3127 = N(w_2580); auto a_3128 = js_call(dim_2576, 1, Vs({ (tru(get(k_2574, W[938], &C[1458])) ? S(W[483]) : PALE_1655) })); auto a_3129 = UNDEF; b244(a_3126, a_3127, a_3128, a_3129); }); }
if ((tru(get(k_2574, W[935], &C[1459])) && ((num(get(k_2574, W[935], &C[1460])) < 0.5f)))) { (void)b244(js_mcall(b251(b249(idx(E[5], js_add(get(I_1641, W[856], &C[1461]), E[6])), idx(E[5], js_add(get(I_1641, W[858], &C[1462]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2574, W[935], &C[1463])) * 0.5f))), N((float)(1))), W[293], M_map, 1, Vs({ at_1667 })), N(((0.56f * num(get(E[7], W[808], &C[1464]))) * num(S_1664))), c_2577, UNDEF); }
V body_2584 = (tru(get(k_2574, W[933], &C[1465])) ? js_call(dim_2576, 1, Vs({ E[8] })) : c_2577); (void)body_2584;
(void)b244(js_arr(Vs({ b243(heel_2582), b243(js_call(add_1642, 3, Vs({ heel_2582, E[3].o->v[0], N((len_2579 * 0.5f)) }))), b243(toe_2583) }), 3), N(w_2580), body_2584, UNDEF);
if ((tru(get(k_2574, W[38], &C[1466])) && !tru(get(k_2574, W[933], &C[1467])))) { (void)b244(js_arr(Vs({ b243(js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N((len_2579 * 0.7f)) }))), b243(js_call(add_1642, 3, Vs({ toe_2583, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_2580 * 0.62f)), body_2584, UNDEF); }
if (tru(get(k_2574, W[939], &C[1468]))) { V p_2591 = js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N((len_2579 * 0.55f)) })); (void)p_2591;
(void)b244(js_arr(Vs({ b243(js_call(add_1642, 3, Vs({ p_2591, E[2], N((-0.2f)) }))), b243(js_call(add_1642, 3, Vs({ p_2591, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_1664))), c_2577, UNDEF);
(void)b244(js_arr(Vs({ b243(js_call(add_1642, 3, Vs({ heel_2582, E[2], N((-0.2f)) }))), b243(js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_1664))), c_2577, UNDEF); }
if (tru(get(k_2574, W[940], &C[1469]))) { { V l_3130 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_3130.t != T_OBJ || l_3130.o->kind != K_ARR) js_bad("for of"); else for (int i_3131 = 0; i_3131 < l_3130.o->n; i_3131++) { V t_2592 = l_3130.o->v[i_3131]; (void)t_2592; { V p_2593 = js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N((len_2579 * num(t_2592))) })), E[2], N((((-w_2580) / num(S_1664)) * 0.3f)) })); (void)p_2593;
V e_2594 = js_call(add_1642, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[105], &C[1470]), N(0.1f) })); (void)e_2594;
(void)({ auto a_3133 = js_arr(Vs({ b243(js_call(sub_1643, 2, Vs({ p_2593, e_2594 }))), b243(js_call(add_1642, 2, Vs({ p_2593, e_2594 }))) }), 2); auto a_3134 = N((0.06f * num(S_1664))); auto a_3135 = js_call(dim_2576, 1, Vs({ b242(get(b_2573, W[812], &C[1471]), S(W[382]), js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2573, W[812], &C[1472]), S(W[382]) }))) })); auto a_3136 = UNDEF; b244(a_3133, a_3134, a_3135, a_3136); }); } } } }
if (tru(get(k_2574, W[40], &C[1473]))) { V p_2595 = b243(toe_2583); (void)p_2595;
(void)b246(idx(p_2595, 0), idx(p_2595, 1), N((w_2580 * 0.85f)), c_2577); }
if (tru(get(k_2574, W[941], &C[1474]))) { { V l_3137 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3137.t != T_OBJ || l_3137.o->kind != K_ARR) js_bad("for of"); else for (int i_3138 = 0; i_3138 < l_3137.o->n; i_3138++) { V t_2597 = l_3137.o->v[i_3138]; (void)t_2597; { V p_2598 = js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N((len_2579 * 0.55f)) })), get(E[9], W[105], &C[1475]), N((num(t_2597) * 0.1f)) })); (void)p_2598;
(void)b244(js_arr(Vs({ b243(p_2598), b243(js_call(add_1642, 3, Vs({ js_call(add_1642, 2, Vs({ p_2598, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[105], &C[1476]), N((num(t_2597) * 0.06f)) }))) }), 2), N((0.13f * num(S_1664))), c_2577, UNDEF); } } }
V n_2596 = b243(js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N((len_2579 * 1.25f)) }))); (void)n_2596;
(void)b246(idx(n_2596, 0), idx(n_2596, 1), N((0.06f * num(S_1664))), js_call(dim_2576, 1, Vs({ b242(get(b_2573, W[812], &C[1477]), S(W[382]), js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2573, W[812], &C[1478]), S(W[382]) }))) }))); }
if (tru(get(k_2574, W[942], &C[1479]))) { V p_2599 = b243(js_call(add_1642, 3, Vs({ low_2578, E[3].o->v[0], N(0.06f) }))); (void)p_2599;
(void)b246(idx(p_2599, 0), N((num(idx(p_2599, 1)) - (0.06f * num(S_1664)))), N((0.27f * num(S_1664))), js_call(dim_2576, 1, Vs({ PALE_1655 }))); }
return UNDEF;
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:275 */
static V b385(V B_2558, V m_2559, V L_2560, V far_2561, V over_2562) {
V q_2563 = get(B_2558, W[809], &C[1418]); (void)q_2563;
V D_2564 = get(B_2558, W[813], &C[1419]); (void)D_2564;
V F_2565 = get(js_mcall(B_2558, W[846], M_none, 0, nullptr), W[805], &C[1420]); (void)F_2565;
V a_2566 = idx(q_2563, js_add(get(I_1641, W[860], &C[1421]), m_2559)); (void)a_2566;
V sh_2567 = js_call(unit_1645, 1, Vs({ js_call(sub_1643, 2, Vs({ a_2566, idx(q_2563, js_add(get(I_1641, W[858], &C[1422]), m_2559)) })) })); (void)sh_2567;
int o_2568 = (tru(m_2559) ? 1 : (-1)); (void)o_2568;
Obj *v_2569 = box(js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2565, W[830], &C[1423]), N((float)(1)) })), get(F_2565, W[105], &C[1424]), N(((float)(o_2568) * 0.62f)) })));
bset(v_2569, js_call(add_1642, 3, Vs({ v_2569->v[0], get(F_2565, W[828], &C[1425]), N(0.38f) })));
bset(v_2569, js_call(add_1642, 3, Vs({ v_2569->v[0], sh_2567, N((-num(js_call(dot_1644, 2, Vs({ v_2569->v[0], sh_2567 }))))) })));
float flat_2570 = (num(js_call(cl_1649, 1, Vs({ N(((float)(1) - ((num(idx(a_2566, 1)) - num(get(D_2564, W[806], &C[1426]))) / 0.5f))) }))) * num(js_call(cl_1649, 1, Vs({ N(((num(idx(get(F_2565, W[828], &C[1427]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_2570;
bset(v_2569, js_call(unit_1645, 2, Vs({ v_2569->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_2569, js_call(unit_1645, 2, Vs({ js_arr(Vs({ idx(v_2569->v[0], 0), N((num(idx(v_2569->v[0], 1)) * ((float)(1) - flat_2570))), idx(v_2569->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_2571 = js_call(unit_1645, 2, Vs({ js_call(add_1642, 3, Vs({ sh_2567, v_2569->v[0], N((-num(js_call(dot_1644, 2, Vs({ sh_2567, v_2569->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_2571;
V skin_2572 = idx(get(get(P_1639, W[672], &C[1428]), W[493], &C[1429]), get(get(get(B_2558, W[812], &C[1430]), W[354], &C[1431]), W[353], &C[1432])); (void)skin_2572;
(void)js_call(L_2560, 2, Vs({ S(W[382]), js_fn(w386, Vs({ far_2561, a_2566, dn_2571, O(v_2569), over_2562, q_2563, m_2559, D_2564, skin_2572, F_2565 }), 10) }));
return UNDEF;
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:271 */
static V b384(V *E, V v_2554) {
return js_arr(Vs({ js_add(idx(v_2554, 0), num(E[0])), idx(v_2554, 1) }), 2);
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:269 */
static V b383(V *E, V b_2539) {
V kind_2540 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2539, W[812], &C[1480]), S(W[379]) })); (void)kind_2540;
V t_3140 = idx(PANTS_1720, kind_2540); V l_2541 = idx(t_3140, 0); (void)l_2541; V fat_2542 = idx(t_3140, 1); (void)fat_2542; V more_2543 = idx(t_3140, 2); (void)more_2543;
V c_2544 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2539, W[812], &C[1481]), S(W[379]) })); (void)c_2544;
V A_2545 = get(get(b_2539, W[812], &C[1482]), W[379], &C[1483]); (void)A_2545;
if (!tru(l_2541)) { return UNDEF; }
V e_2546 = js_call(cl_1649, 3, Vs({ N((num(l_2541) * num(((eq(kind_2540, S(W[433]))) ? js_call(mix_1648, 3, Vs({ N(0.5f), N(1.7f), get(A_2545, W[29], &C[1484]) })) : js_call(mix_1648, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_2545, W[29], &C[1485])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_2546;
float W_2547 = (num(E[0]) + (((num(fat_2542) * num(js_call(mix_1648, 3, Vs({ N(0.3f), N(1.9f), get(A_2545, W[26], &C[1486]) })))) + 0.05f) * num(S_1664))); (void)W_2547;
V t_2548 = js_mcall(b251(E[1], N((float)(0)), e_2546), W[293], M_map, 1, Vs({ at_1667 })); (void)t_2548;
set(g_1663, W[258], S(W[277]), &C[1487]);
(void)b244(t_2548, N(W_2547), js_call(E[2], 1, Vs({ c_2544 })), UNDEF);
set(g_1663, W[258], S(W[256]), &C[1488]);
(void)b246(idx(idx(t_2548, 0), 0), idx(idx(t_2548, 0), 1), N((W_2547 / (float)(2))), js_call(E[2], 1, Vs({ c_2544 })));
if ((eq(more_2543, S(W[943])))) { V k_2549 = js_mcall(b251(E[1], N((num(e_2546) * 0.55f)), e_2546), W[293], M_map, 1, Vs({ at_1667 })); (void)k_2549;
{ int i_2550 = 1; (void)i_2550; for (; (((float)(i_2550) < js_len(k_2549))); i_2550++) { set(g_1663, W[258], ((((float)(i_2550) == (js_len(k_2549) - (float)(1)))) ? S(W[277]) : S(W[256])), &C[1489]);
(void)b244(js_arr(Vs({ idx(k_2549, (i_2550 - 1)), idx(k_2549, i_2550) }), 2), N((W_2547 * ((float)(1) + (0.75f * powr(((float)(i_2550) / (js_len(k_2549) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_2544 })), UNDEF); } }
set(g_1663, W[258], S(W[256]), &C[1490]); }
if ((eq(more_2543, S(W[944])))) { set(g_1663, W[258], S(W[277]), &C[1491]);
(void)({ auto a_3141 = js_mcall(b251(E[1], N((num(e_2546) - 0.06f)), e_2546), W[293], M_map, 1, Vs({ at_1667 })); auto a_3142 = N((W_2547 * 0.9f)); auto a_3143 = js_call(E[2], 1, Vs({ b240(c_2544, N(0.28f)) })); auto a_3144 = UNDEF; b244(a_3141, a_3142, a_3143, a_3144); });
set(g_1663, W[258], S(W[256]), &C[1492]); }
if ((eq(more_2543, S(W[945])))) { V s_2551 = get(js_mcall(E[3], W[846], M_none, 0, nullptr), W[805], &C[1493]); (void)s_2551;
int o_2552 = (tru(E[4]) ? 1 : (-1)); (void)o_2552;
float k_2553 = (((fabsf(num(idx(get(s_2551, W[105], &C[1494]), 2))) < 0.75f)) ? (((float)((o_2552 * (((num(idx(get(s_2551, W[105], &C[1495]), 0)) > (float)(0))) ? 1 : (-1)))) * W_2547) * 0.33f) : (float)(0)); (void)k_2553;
(void)({ auto a_3145 = js_mcall(js_mcall(b251(E[1], N(0.06f), e_2546), W[293], M_map, 1, Vs({ at_1667 })), W[293], M_map, 1, Vs({ js_fn(w384, Vs({ val(k_2553) }), 1) })); auto a_3146 = N((0.09f * num(S_1664))); auto a_3147 = js_call(E[2], 1, Vs({ b242(get(b_2539, W[812], &C[1496]), S(W[379]), c_2544) })); auto a_3148 = UNDEF; b244(a_3145, a_3146, a_3147, a_3148); }); }
if ((eq(more_2543, S(W[946])))) { V k_2555 = js_mcall(b251(E[1], N(0.34f), N(0.5f)), W[293], M_map, 1, Vs({ at_1667 })); (void)k_2555;
set(g_1663, W[258], S(W[277]), &C[1497]);
(void)b244(k_2555, N((W_2547 * 1.16f)), js_call(E[2], 1, Vs({ b240(c_2544, N(0.16f)) })), UNDEF);
(void)({ auto a_3150 = js_mcall(k_2555, W[298], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3151 = N((W_2547 * 1.18f)); auto a_3152 = js_call(E[2], 1, Vs({ ({ auto t_3149 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(b_2539, W[812], &C[1498]), S(W[379]) })); tru(t_3149) ? t_3149 : b240(c_2544, N(0.32f)); }) })); auto a_3153 = UNDEF; b244(a_3150, a_3151, a_3152, a_3153); });
set(g_1663, W[258], S(W[256]), &C[1499]); }
if ((eq(more_2543, S(W[947])))) { set(g_1663, W[258], S(W[277]), &C[1500]);
{ V l_3154 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_3154.t != T_OBJ || l_3154.o->kind != K_ARR) js_bad("for of"); else for (int i_3155 = 0; i_3155 < l_3154.o->n; i_3155++) { V v_2556 = l_3154.o->v[i_3155]; (void)v_2556; { (void)({ auto a_3157 = js_mcall(b251(E[1], v_2556, js_add(v_2556, 0.03f)), W[293], M_map, 1, Vs({ at_1667 })); auto a_3158 = N((W_2547 * 0.72f)); auto a_3159 = js_call(E[2], 1, Vs({ E[5] })); auto a_3160 = UNDEF; b244(a_3157, a_3158, a_3159, a_3160); }); } } }
set(g_1663, W[258], S(W[256]), &C[1501]); }
if ((eq(more_2543, S(W[948])))) { set(g_1663, W[258], S(W[277]), &C[1502]);
{ float v_2557 = 0.1f; (void)v_2557; for (; ((v_2557 < num(e_2546))); ({ auto t_3161 = (v_2557 + 0.14f); v_2557 = t_3161; t_3161; })) { (void)({ auto a_3163 = js_mcall(b251(E[1], N(v_2557), N((v_2557 + 0.03f))), W[293], M_map, 1, Vs({ at_1667 })); auto a_3164 = N(W_2547); auto a_3165 = js_call(E[2], 1, Vs({ ({ auto t_3162 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(b_2539, W[812], &C[1503]), S(W[379]) })); tru(t_3162) ? t_3162 : b240(c_2544, N(0.3f)); }) })); auto a_3166 = UNDEF; b244(a_3163, a_3164, a_3165, a_3166); }); } }
set(g_1663, W[258], S(W[256]), &C[1504]);
(void)({ auto a_3168 = js_mcall(b251(E[1], N(0.03f), N((num(e_2546) - 0.01f))), W[293], M_map, 1, Vs({ at_1667 })); auto a_3169 = N((0.07f * num(S_1664))); auto a_3170 = js_call(E[2], 1, Vs({ ({ auto t_3167 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(b_2539, W[812], &C[1505]), S(W[379]) })); tru(t_3167) ? t_3167 : b240(c_2544, N(0.3f)); }) })); auto a_3171 = UNDEF; b244(a_3168, a_3169, a_3170, a_3171); }); }
return UNDEF;
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:266 */
static V b381(V B_2528, V m_2529, V L_2530, V far_2531) {
V q_2532 = get(B_2528, W[809], &C[1407]); (void)q_2532;
V D_2533 = get(B_2528, W[813], &C[1408]); (void)D_2533;
V skin_2534 = idx(get(get(P_1639, W[672], &C[1409]), W[493], &C[1410]), get(get(get(B_2528, W[812], &C[1411]), W[354], &C[1412]), W[353], &C[1413])); (void)skin_2534;
V p_2535 = b249(idx(q_2532, js_add(get(I_1641, W[856], &C[1414]), m_2529)), idx(q_2532, js_add(get(I_1641, W[858], &C[1415]), m_2529)), idx(q_2532, js_add(get(I_1641, W[860], &C[1416]), m_2529)), (float)(12), 0.55f); (void)p_2535;
float w_2536 = ((0.44f * num(get(D_2533, W[808], &C[1417]))) * num(S_1664)); (void)w_2536;
V dim_2537 = js_fn(w382, Vs({ far_2531 }), 1); (void)dim_2537;
(void)({ auto a_3115 = js_mcall(p_2535, W[293], M_map, 1, Vs({ at_1667 })); auto a_3116 = N(w_2536); auto a_3117 = js_call(dim_2537, 1, Vs({ skin_2534 })); auto a_3118 = UNDEF; b244(a_3115, a_3116, a_3117, a_3118); });
(void)b385(B_2528, m_2529, L_2530, far_2531, N((float)(0)));
(void)js_call(L_2530, 2, Vs({ S(W[379]), js_fn(w383, Vs({ val(w_2536), p_2535, dim_2537, B_2528, m_2529, skin_2534 }), 6) }));
(void)b385(B_2528, m_2529, L_2530, far_2531, N((float)(1)));
return UNDEF;
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:292 */
static V b390(V *E, V x0_2625, V y0_2626, V x1_2627, V y1_2628, V w_2629, V col_2630) {
if (w_2629.t == T_UNDEF) w_2629 = N(0.52f); if (col_2630.t == T_UNDEF) col_2630 = E[0]; return b299(col_2630, w_2629, js_arr(Vs({ x0_2625, y0_2626, x1_2627, y1_2628 }), 4));
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:292 */
static V b391(V *E, V x_2631, V w_2632, V col_2633) {
return js_call(E[0], 6, Vs({ x_2631, N((-num(w_2632))), x_2631, w_2632, N(0.5f), col_2633 }));
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:286 */
static V b389(V B_2600, V m_2601, V far_2602) {
V q_2603 = get(B_2600, W[809], &C[1506]); (void)q_2603;
V F_2604 = get(js_mcall(B_2600, W[846], M_none, 0, nullptr), W[603], &C[1507]); (void)F_2604;
V h_2605 = idx(q_2603, js_add(get(I_1641, W[854], &C[1508]), m_2601)); (void)h_2605;
V e_2606 = js_call(unit_1645, 1, Vs({ js_call(sub_1643, 2, Vs({ h_2605, idx(q_2603, js_add(get(I_1641, W[852], &C[1509]), m_2601)) })) })); (void)e_2606;
V a_2607 = b243(h_2605); (void)a_2607;
V b_2608 = b243(js_call(add_1642, 3, Vs({ h_2605, e_2606, N(0.5f) }))); (void)b_2608;
V th_2609 = js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2604, W[830], &C[1510]), N(0.5f) })), get(F_2604, W[105], &C[1511]), N((tru(m_2601) ? (-0.5f) : 0.5f)) })); (void)th_2609;
V t_2610 = js_call(unit_1645, 1, Vs({ js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ th_2609, e_2606, N((-num(js_call(dot_1644, 2, Vs({ th_2609, e_2606 }))))) })), get(F_2604, W[828], &C[1512]), N(1.1f) })) })); (void)t_2610;
V n_2611 = b243(js_call(add_1642, 3, Vs({ h_2605, t_2610, N(0.5f) }))); (void)n_2611;
V kind_2612 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2600, W[812], &C[1513]), S(W[387]) })); (void)kind_2612;
if (((tru(m_2601) && tru(get(get(get(B_2600, W[812], &C[1514]), W[386], &C[1515]), W[352], &C[1516]))) && tru(idx(GRIP_1723, kind_2612)))) { kind_2612 = S(W[628]); }
V own_2613 = js_mcall(P_1639, W[245], M_none, 1, Vs({ get(B_2600, W[812], &C[1517]) })); (void)own_2613;
V c_2614 = b240(own_2613, N((tru(far_2602) ? 0.16f : 0.06f))); (void)c_2614;
V ink_2615 = b240(c_2614, N(0.34f)); (void)ink_2615;
float k_2616 = ((((0.27f * num(get(get(B_2600, W[813], &C[1518]), W[808], &C[1519]))) * num(b279(num(get(get(get(B_2600, W[812], &C[1520]), W[387], &C[1521]), W[26], &C[1522]))))) * ((float)(1) + (num(idx(h_2605, 2)) * 0.05f))) * num(S_1664)); (void)k_2616;
if ((eq(kind_2612, S(W[388])))) { (void)b246(idx(a_2607, 0), idx(a_2607, 1), N(k_2616), c_2614);
V p_2624 = js_call(unit_1645, 1, Vs({ js_call(add_1642, 3, Vs({ t_2610, e_2606, N(0.55f) })) })); (void)p_2624;
(void)b244(js_arr(Vs({ a_2607, b243(js_call(add_1642, 3, Vs({ h_2605, p_2624, N(((0.3f * num(get(get(B_2600, W[813], &C[1523]), W[808], &C[1524]))) * num(b279(num(get(get(get(B_2600, W[812], &C[1525]), W[387], &C[1526]), W[26], &C[1527])))))) }))) }), 2), N(((0.15f / 0.27f) * k_2616)), c_2614, UNDEF);
return UNDEF; }
float X_2617 = (num(idx(b_2608, 0)) - num(idx(a_2607, 0))); (void)X_2617;
float Y1_2618 = (num(idx(b_2608, 1)) - num(idx(a_2607, 1))); (void)Y1_2618;
float long_2619 = (hyp(X_2617, Y1_2618) / (0.5f * num(S_1664))); (void)long_2619;
float side_2620 = (((X_2617 * (num(idx(n_2611, 1)) - num(idx(a_2607, 1)))) - (Y1_2618 * (num(idx(n_2611, 0)) - num(idx(a_2607, 0))))) / (num(S_1664) * num(S_1664))); (void)side_2620;
V keep_2621 = ({ auto t_3172 = ({ auto t_3173 = get(B_2600, W[949], &C[1528]); tru(t_3173) ? t_3173 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_2600, W[949], t_3172, &C[1529]); t_3172; }); (void)keep_2621;
if (((fabsf(side_2620) > 0.02f))) { setidx(keep_2621, m_2601, val((((side_2620 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(a_2607, 0), idx(a_2607, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N(atan2f(Y1_2618, X_2617)) }));
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N(((k_2616 * 1.32f) * num(js_call(mix_1648, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_1649, 1, Vs({ N(long_2619) })) }))))), N(((k_2616 * 1.32f) * num(idx(keep_2621, m_2601)))) }));
V f_2622 = js_fn(w390, Vs({ c_2614 }), 1); (void)f_2622;
V cuff_2623 = js_fn(w391, Vs({ f_2622 }), 1); (void)cuff_2623;
if ((eq(kind_2612, S(W[436])))) { (void)b246(N((float)(0)), N(0.12f), N(1.08f), c_2614);
(void)js_call(f_2622, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_2622, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b299(ink_2615, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b299(ink_2615, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b299(ink_2615, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_2612, S(W[628])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[284], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_1663, W[260], c_2614, &C[1530]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_call(f_2622, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_3174 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_3174.t != T_OBJ || l_3174.o->kind != K_ARR) js_bad("for of"); else for (int i_3175 = 0; i_3175 < l_3174.o->n; i_3175++) { V y_2634 = l_3174.o->v[i_3175]; (void)y_2634; { (void)b299(ink_2615, N(0.13f), js_arr(Vs({ N(0.62f), y_2634, N(1.02f), y_2634 }), 4)); } } }
(void)b299(ink_2615, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_2612, S(W[627])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.95f), c_2614);
{ V l_3177 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_3177.t != T_OBJ || l_3177.o->kind != K_ARR) js_bad("for of"); else for (int i_3178 = 0; i_3178 < l_3177.o->n; i_3178++) { V t_3179 = l_3177.o->v[i_3178]; V x_2635 = idx(t_3179, 0); (void)x_2635; V y_2636 = idx(t_3179, 1); (void)y_2636; { (void)js_call(f_2622, 5, Vs({ N(0.3f), N((num(y_2636) * 0.55f)), x_2635, y_2636, N(0.5f) })); } } }
(void)js_call(f_2622, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_2612, S(W[365])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.9f), c_2614);
{ V l_3180 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_3180.t != T_OBJ || l_3180.o->kind != K_ARR) js_bad("for of"); else for (int i_3181 = 0; i_3181 < l_3180.o->n; i_3181++) { V t_3182 = l_3180.o->v[i_3181]; V x_2637 = idx(t_3182, 0); (void)x_2637; V y_2638 = idx(t_3182, 1); (void)y_2638; { (void)js_call(f_2622, 5, Vs({ N(0.1f), N((num(y_2638) * 0.8f)), x_2637, y_2638, N(0.62f) })); } } }
(void)js_call(f_2622, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b299(ink_2615, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b299(ink_2615, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_2612, S(W[629])))) { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[284], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_1663, W[260], c_2614, &C[1531]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_call(f_2622, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_3183 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_3183.t != T_OBJ || l_3183.o->kind != K_ARR) js_bad("for of"); else for (int i_3184 = 0; i_3184 < l_3183.o->n; i_3184++) { V y_2639 = l_3183.o->v[i_3184]; (void)y_2639; { (void)b299(ink_2615, N(0.13f), js_arr(Vs({ N(0.45f), y_2639, N(0.95f), y_2639 }), 4)); } } } }
if (((eq(kind_2612, S(W[630]))) || (eq(kind_2612, S(W[600]))))) { (void)b246(N((float)(0)), N(0.05f), N((float)(1)), c_2614);
bool p_2640 = eq(kind_2612, S(W[630])); (void)p_2640;
(void)js_call(f_2622, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_2640) ? 2.1f : 2.f)), N(((p_2640) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_2622, 5, Vs({ N(0.2f), N(((p_2640) ? 0.05f : 0.55f)), N(((p_2640) ? 2.2f : 1.8f)), N(((p_2640) ? 0.15f : 0.75f)), N(((p_2640) ? 0.5f : 0.46f)) }));
(void)js_call(f_2622, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_2640) ? 0.85f : 0.55f)), N(((p_2640) ? 0.5f : (-0.02f))), N(0.48f), b240(c_2614, N(0.08f)) }));
if ((p_2640)) { (void)b299(ink_2615, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_3186 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_3186.t != T_OBJ || l_3186.o->kind != K_ARR) js_bad("for of"); else for (int i_3187 = 0; i_3187 < l_3186.o->n; i_3187++) { V y_2641 = l_3186.o->v[i_3187]; (void)y_2641; { (void)b299(ink_2615, N(0.13f), js_arr(Vs({ N(0.7f), y_2641, N((float)(1)), y_2641 }), 4)); } } } } }
if ((eq(kind_2612, S(W[495])))) { (void)b247(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_2614);
(void)js_call(f_2622, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_2623, 3, Vs({ N((-0.95f)), N(0.72f), b240(c_2614, N(0.28f)) })); }
if ((eq(kind_2612, S(W[496])))) { (void)b246(N(0.05f), N((float)(0)), N(1.f), c_2614);
{ V l_3189 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_3189.t != T_OBJ || l_3189.o->kind != K_ARR) js_bad("for of"); else for (int i_3190 = 0; i_3190 < l_3189.o->n; i_3190++) { V y_2642 = l_3189.o->v[i_3190]; (void)y_2642; { (void)js_call(f_2622, 5, Vs({ N(0.3f), y_2642, N((1.6f - (fabsf(num(y_2642)) * 0.4f))), N((num(y_2642) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_2622, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_3192 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_3192.t != T_OBJ || l_3192.o->kind != K_ARR) js_bad("for of"); else for (int i_3193 = 0; i_3193 < l_3192.o->n; i_3193++) { V y_2643 = l_3192.o->v[i_3193]; (void)y_2643; { (void)b299(ink_2615, N(0.11f), js_arr(Vs({ N((-0.35f)), y_2643, N(0.25f), y_2643 }), 4)); } } }
(void)js_call(cuff_2623, 3, Vs({ N((-1.f)), N(0.7f), b240(c_2614, N(0.14f)) })); }
if ((eq(kind_2612, S(W[497])))) { (void)b247(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_2614);
(void)js_call(f_2622, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b240(c_2614, N(0.1f)) }));
(void)b247(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b237(c_2614, PALE_1655, N(0.35f)));
(void)js_call(f_2622, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_1655 })); }
if ((eq(kind_2612, S(W[631])))) { (void)b247(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_2614);
{ V l_3195 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_3195.t != T_OBJ || l_3195.o->kind != K_ARR) js_bad("for of"); else for (int i_3196 = 0; i_3196 < l_3195.o->n; i_3196++) { V y_2645 = l_3195.o->v[i_3196]; (void)y_2645; { (void)b246(N((1.2f - (fabsf(num(y_2645)) * 0.25f))), y_2645, N(0.44f), c_2614); } } }
V pad_2644 = (((b239(own_2613) < 0.3f)) ? S(W[480]) : S(W[950])); (void)pad_2644;
(void)b247(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_2644);
{ V l_3198 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_3198.t != T_OBJ || l_3198.o->kind != K_ARR) js_bad("for of"); else for (int i_3199 = 0; i_3199 < l_3198.o->n; i_3199++) { V y_2646 = l_3198.o->v[i_3199]; (void)y_2646; { (void)b246(N((1.05f - (fabsf(num(y_2646)) * 0.22f))), y_2646, N(0.19f), pad_2644); } } } }
if ((eq(kind_2612, S(W[632])))) { (void)b246(N((float)(0)), N((float)(0)), N((float)(1)), c_2614);
{ V l_3201 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_3201.t != T_OBJ || l_3201.o->kind != K_ARR) js_bad("for of"); else for (int i_3202 = 0; i_3202 < l_3201.o->n; i_3202++) { V y_2647 = l_3201.o->v[i_3202]; (void)y_2647; { float x_2648 = (1.35f - (fabsf(num(y_2647)) * 0.4f)); (void)x_2648;
(void)js_call(f_2622, 5, Vs({ N(0.2f), N((num(y_2647) * 0.7f)), N(x_2648), y_2647, N(0.44f) }));
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N(x_2648), N((num(y_2647) - 0.24f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((x_2648 + 0.75f)), N((num(y_2647) - 0.12f)), N((x_2648 + 0.95f)), js_add(y_2647, 0.28f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((x_2648 + 0.4f)), js_add(y_2647, 0.22f), N(x_2648), js_add(y_2647, 0.24f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], PALE_1655, &C[1532]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } } } }
if ((eq(kind_2612, S(W[498])))) { (void)js_call(f_2622, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b246(N(0.25f), N((float)(0)), N(0.62f), b240(c_2614, N(0.2f)));
{ V l_3204 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3204.t != T_OBJ || l_3204.o->kind != K_ARR) js_bad("for of"); else for (int i_3205 = 0; i_3205 < l_3204.o->n; i_3205++) { V s_2649 = l_3204.o->v[i_3205]; (void)s_2649; { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N(0.3f), N((num(s_2649) * 0.3f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_2649) * 1.35f)), N(1.7f), N((num(s_2649) * 0.5f)) }));
set(g_1663, W[259], val(0.42f), &C[1533]);
set(g_1663, W[261], c_2614, &C[1534]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); } } }
(void)b246(N(0.25f), N((float)(0)), N(0.22f), b241(own_2613)); }
if ((eq(kind_2612, S(W[499])))) { (void)js_call(f_2622, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[483]) }));
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_1650) * 0.62f)), N((PI_1650 * 0.72f)) }));
set(g_1663, W[259], val(0.32f), &C[1535]);
set(g_1663, W[261], c_2614, &C[1536]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); }
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:309 */
static V b393(V *E, V c_2661) {
return b240(c_2661, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:310 */
static V b394(V *E, V b_2662) {
return ({ auto t_3211 = B(eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2662, W[812], &C[1548]), S(W[387]) })), S(W[388]))); tru(t_3211) ? t_3211 : ({ auto t_3212 = E[0]; tru(t_3212) ? get(get(get(b_2662, W[812], &C[1549]), W[386], &C[1550]), W[352], &C[1551]) : t_3212; }); });
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b395(V *E, V b_2663) {
if (tru(js_call(E[0], 1, Vs({ b_2663 })))) { (void)b389(b_2663, E[1], E[2]); }
return UNDEF;
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:250 */
static V b375(V c_2490) {
return (((b239(c_2490) > 0.8f)) ? S(W[450]) : PALE_1655);
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:311 */
static V b396(V *E, V b_2664) {
V s_2665 = idx(SHIRT_1718, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2664, W[812], &C[1552]), S(W[375]) }))); (void)s_2665;
V A_2666 = get(get(b_2664, W[812], &C[1553]), W[375], &C[1554]); (void)A_2666;
if (!tru(get(s_2665, W[31], &C[1555]))) { return UNDEF; }
V l_2667 = js_call(cl_1649, 3, Vs({ N((num(get(s_2665, W[31], &C[1556])) * num((((num(get(s_2665, W[31], &C[1557])) > 0.7f)) ? js_call(mix_1648, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_2666, W[31], &C[1558])) * (float)(2)))) })) : js_call(mix_1648, 3, Vs({ N(0.4f), N(1.9f), get(A_2666, W[31], &C[1559]) })))))), N(0.1f), N(0.97f) })); (void)l_2667;
V c0_2668 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2664, W[812], &C[1560]), S(W[375]) })); (void)c0_2668;
V z1_2669 = b242(get(b_2664, W[812], &C[1561]), S(W[375]), c0_2668); (void)z1_2669;
V c_2670 = (tru(get(s_2665, W[951], &C[1562])) ? b375(c0_2668) : (tru(get(s_2665, W[952], &C[1563])) ? ((eq(z1_2669, DARK_1653)) ? PALE_1655 : z1_2669) : c0_2668)); (void)c_2670;
float W_2671 = (num(E[0]) + (num(js_add(js_add(({ auto t_3213 = get(s_2665, W[903], &C[1564]); tru(t_3213) ? t_3213 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_2666, W[26], &C[1565]))))) * num(S_1664))); (void)W_2671;
V o_2672 = js_mcall(b251(E[1], N((float)(0)), l_2667), W[293], M_map, 1, Vs({ at_1667 })); (void)o_2672;
(void)b244(o_2672, N(W_2671), js_call(E[2], 1, Vs({ c_2670 })), UNDEF);
if (tru(get(s_2665, W[953], &C[1566]))) { set(g_1663, W[258], S(W[277]), &C[1567]);
(void)({ auto a_3214 = js_mcall(b251(E[1], N((num(l_2667) * 0.55f)), l_2667), W[293], M_map, 1, Vs({ at_1667 })); auto a_3215 = N((W_2671 * 1.35f)); auto a_3216 = js_call(E[2], 1, Vs({ c_2670 })); auto a_3217 = UNDEF; b244(a_3214, a_3215, a_3216, a_3217); });
set(g_1663, W[258], S(W[256]), &C[1568]); }
if (tru(get(s_2665, W[954], &C[1569]))) { V q_2673 = RAINBOW_1717; (void)q_2673;
set(g_1663, W[258], S(W[277]), &C[1570]);
{ int i_2674 = 0; (void)i_2674; for (; ((i_2674 < 5)); i_2674++) { (void)({ auto a_3218 = js_mcall(b251(E[1], N(((num(l_2667) * (float)(i_2674)) / (float)(5))), N(((num(l_2667) * (float)((i_2674 + 1))) / (float)(5)))), W[293], M_map, 1, Vs({ at_1667 })); auto a_3219 = N(W_2671); auto a_3220 = js_call(E[2], 1, Vs({ idx(q_2673, i_2674) })); auto a_3221 = UNDEF; b244(a_3218, a_3219, a_3220, a_3221); }); } }
set(g_1663, W[258], S(W[256]), &C[1571]); }
if (tru(get(s_2665, W[955], &C[1572]))) { set(g_1663, W[258], S(W[277]), &C[1573]);
{ float v_2675 = 0.12f; (void)v_2675; for (; ((v_2675 < num(l_2667))); ({ auto t_3222 = (v_2675 + 0.16f); v_2675 = t_3222; t_3222; })) { (void)({ auto a_3224 = js_mcall(b251(E[1], N(v_2675), N((v_2675 + 0.035f))), W[293], M_map, 1, Vs({ at_1667 })); auto a_3225 = N(W_2671); auto a_3226 = js_call(E[2], 1, Vs({ ({ auto t_3223 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(b_2664, W[812], &C[1574]), S(W[375]) })); tru(t_3223) ? t_3223 : b240(c_2670, N(0.3f)); }) })); auto a_3227 = UNDEF; b244(a_3224, a_3225, a_3226, a_3227); }); } }
set(g_1663, W[258], S(W[256]), &C[1575]); }
if (tru(get(s_2665, W[956], &C[1576]))) { { V l_3228 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_3228.t != T_OBJ || l_3228.o->kind != K_ARR) js_bad("for of"); else for (int i_3229 = 0; i_3229 < l_3228.o->n; i_3229++) { V v_2676 = l_3228.o->v[i_3229]; (void)v_2676; { V k_2677 = b243(idx(b251(E[1], N((num(l_2667) * num(v_2676))), N(((num(l_2667) * num(v_2676)) + 0.01f))), 0)); (void)k_2677;
(void)b246(idx(k_2677, 0), idx(k_2677, 1), N((0.09f * num(S_1664))), js_call(E[2], 1, Vs({ z1_2669 }))); } } } }
if (tru(get(s_2665, W[957], &C[1577]))) { { int i_2678 = 1; (void)i_2678; for (; ((i_2678 < 4)); i_2678++) { V z_2679 = js_mcall(b251(E[1], N(((num(l_2667) * (float)(i_2678)) / (float)(4))), N((((num(l_2667) * (float)(i_2678)) / (float)(4)) + 0.05f))), W[293], M_map, 1, Vs({ at_1667 })); (void)z_2679;
set(g_1663, W[258], S(W[277]), &C[1578]);
(void)b244(z_2679, N(W_2671), js_call(E[2], 1, Vs({ z1_2669 })), UNDEF);
set(g_1663, W[258], S(W[256]), &C[1579]); } } }
if (tru(get(s_2665, W[958], &C[1580]))) { (void)({ auto a_3231 = js_mcall(b251(E[1], N((num(l_2667) - 0.05f)), l_2667), W[293], M_map, 1, Vs({ at_1667 })); auto a_3232 = N((W_2671 * 0.95f)); auto a_3233 = js_call(E[2], 1, Vs({ b240(c_2670, N(0.22f)) })); auto a_3234 = UNDEF; b244(a_3231, a_3232, a_3233, a_3234); }); }
if ((tru(get(s_2665, W[959], &C[1581])) && !tru(get(s_2665, W[952], &C[1582])))) { (void)({ auto a_3235 = js_mcall(b251(E[1], l_2667, N(mn((float)(1), num(js_add(l_2667, 0.03f))))), W[293], M_map, 1, Vs({ at_1667 })); auto a_3236 = N((W_2671 * 0.86f)); auto a_3237 = js_call(E[2], 1, Vs({ PALE_1655 })); auto a_3238 = UNDEF; b244(a_3235, a_3236, a_3237, a_3238); }); }
if (tru(get(s_2665, W[960], &C[1583]))) { (void)({ auto a_3239 = js_mcall(b251(E[1], N((num(l_2667) - 0.03f)), l_2667), W[293], M_map, 1, Vs({ at_1667 })); auto a_3240 = N((W_2671 * 0.98f)); auto a_3241 = js_call(E[2], 1, Vs({ z1_2669 })); auto a_3242 = UNDEF; b244(a_3239, a_3240, a_3241, a_3242); }); }
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:314 */
static V b397(V *E, V b_2680) {
if (!tru(js_call(E[0], 1, Vs({ b_2680 })))) { (void)b389(b_2680, E[1], E[2]); }
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:308 */
static V b392(V B_2650, V m_2651, V L_2652, V far_2653) {
V q_2654 = get(B_2650, W[809], &C[1537]); (void)q_2654;
V D_2655 = get(B_2650, W[813], &C[1538]); (void)D_2655;
V skin_2656 = idx(get(get(P_1639, W[672], &C[1539]), W[493], &C[1540]), get(get(get(B_2650, W[812], &C[1541]), W[354], &C[1542]), W[353], &C[1543])); (void)skin_2656;
V p_2657 = b249(idx(q_2654, js_add(get(I_1641, W[850], &C[1544]), m_2651)), idx(q_2654, js_add(get(I_1641, W[852], &C[1545]), m_2651)), idx(q_2654, js_add(get(I_1641, W[854], &C[1546]), m_2651)), (float)(12), 0.7f); (void)p_2657;
float w_2658 = ((0.36f * num(get(D_2655, W[808], &C[1547]))) * num(S_1664)); (void)w_2658;
V dim_2659 = js_fn(w393, Vs({ far_2653 }), 1); (void)dim_2659;
(void)({ auto a_3207 = js_mcall(p_2657, W[293], M_map, 1, Vs({ at_1667 })); auto a_3208 = N(w_2658); auto a_3209 = js_call(dim_2659, 1, Vs({ skin_2656 })); auto a_3210 = UNDEF; b244(a_3207, a_3208, a_3209, a_3210); });
V plain_2660 = js_fn(w394, Vs({ m_2651 }), 1); (void)plain_2660;
(void)js_call(L_2652, 2, Vs({ S(W[387]), js_fn(w395, Vs({ plain_2660, m_2651, far_2653 }), 3) }));
(void)js_call(L_2652, 2, Vs({ S(W[375]), js_fn(w396, Vs({ val(w_2658), p_2657, dim_2659 }), 3) }));
(void)js_call(L_2652, 2, Vs({ S(W[387]), js_fn(w397, Vs({ plain_2660, m_2651, far_2653 }), 3) }));
return UNDEF;
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:319 */
static V b399(V *E, V b_2687) {
if ((tru(get(b_2687, W[817], &C[1598])) && (eq(get(get(b_2687, W[817], &C[1599]), W[182], &C[1600]), S(W[375]))))) { return UNDEF; }
V c_2688 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2687, W[812], &C[1601]), S(W[379]) })); (void)c_2688;
(void)b379(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_2687, W[812], &C[1602]), W[379], &C[1603]), W[26], &C[1604])))), c_2688, 0.3f);
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:322 */
static V b401(V *E, V v_2701, V a_2702, V k_2703) {
if (k_2703.t == T_UNDEF) k_2703 = N((float)(0)); return b243(js_mcall(E[0], W[493], M_none, 3, Vs({ v_2701, a_2702, js_add(E[1], k_2703) })));
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:326 */
static V b402(V *E, V v_2705, float w_2706, V col_2707) {
V p_2708 = js_arr(nullptr, 0); (void)p_2708;
{ int k_2709 = (-5); (void)k_2709; for (; ((k_2709 <= 5)); k_2709++) { float a_2710 = ((((float)(k_2709) / (float)(5)) * PI_1650) / (float)(2)); (void)a_2710;
V F_2711 = get(get(E[0], W[930], &C[1628]), W[603], &C[1629]); (void)F_2711;
(void)js_mcall(p_2708, W[266], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_2705, N((a_2710 - atan2f(num(idx(get(F_2711, W[830], &C[1630]), 0)), num(idx(get(F_2711, W[830], &C[1631]), 2))))) })) })); } }
(void)b244(p_2708, N((w_2706 * num(S_1664))), col_2707, UNDEF);
return UNDEF;
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:326 */
static V b403(V *E, V v_2712, V a_2713) {
V p_2714 = js_mcall(E[0], W[493], M_none, 3, Vs({ v_2712, a_2713, E[1] })); (void)p_2714;
return (((num(idx(js_call(sub_1643, 2, Vs({ p_2714, js_mcall(E[0], W[931], M_none, 1, Vs({ v_2712 })) })), 2)) > 0.06f)) ? b243(p_2714) : NUL_());
return UNDEF;
}
static V w403(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b403(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:327 */
static V b404(V *E, V v_2721) {
return js_call(E[0], 2, Vs({ v_2721, N(num(E[1])) }));
}
static V w404(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b404(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:331 */
static V b405(V *E, float d_2731, V w_2732, V col_2733) {
return b245(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_2732))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2731 * 0.7f))), N(((-num(w_2732)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_2731)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2731 * 0.7f))), N((num(w_2732) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_2732 })) }), 5), col_2733, N((0.05f * num(S_1664))));
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:321 */
static V b400(V *E, V b_2689) {
V s_2690 = idx(SHIRT_1718, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2689, W[812], &C[1607]), S(W[375]) }))); (void)s_2690;
V A_2691 = get(get(b_2689, W[812], &C[1608]), W[375], &C[1609]); (void)A_2691;
V c_2692 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2689, W[812], &C[1610]), S(W[375]) })); (void)c_2692;
V z_2693 = b242(get(b_2689, W[812], &C[1611]), S(W[375]), c_2692); (void)z_2693;
V more_2694 = js_add(js_add(({ auto t_3247 = get(s_2690, W[903], &C[1612]); tru(t_3247) ? t_3247 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_2691, W[26], &C[1613])) - 0.3f))); (void)more_2694;
V base_2695 = (tru(get(s_2690, W[951], &C[1614])) ? b375(c_2692) : c_2692); (void)base_2695;
V front_2696 = get(E[0], W[727], &C[1615]); (void)front_2696;
V on1_2697 = js_fn(w401, Vs({ E[0], more_2694 }), 2); (void)on1_2697;
V sh_2698 = js_mcall(js_arr(Vs({ idx(E[1], get(I_1641, W[850], &C[1616])), idx(E[1], get(I_1641, W[851], &C[1617])) }), 2), W[293], M_map, 1, Vs({ at_1667 })); (void)sh_2698;
if (tru(get(s_2690, W[962], &C[1618]))) { (void)b379(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b379(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b244(sh_2698, N(((0.42f * num(get(E[3], W[808], &C[1619]))) * num(S_1664))), E[2], UNDEF); }
if (tru(get(s_2690, W[963], &C[1620]))) { V p_2704 = b243(js_call(add_1642, 3, Vs({ js_mcall(E[0], W[931], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[830], &C[1621]), N((-0.35f)) }))); (void)p_2704;
(void)b246(idx(p_2704, 0), idx(p_2704, 1), N((0.62f * num(S_1664))), b240(c_2692, N(0.14f))); }
(void)b379(E[0], N((num(get(s_2690, W[214], &C[1622])) - (0.1f * (num(get(A_2691, W[26], &C[1623])) - 0.5f)))), N((tru(get(s_2690, W[962], &C[1624])) ? 0.78f : 0.96f)), num(more_2694), base_2695, 0.22f);
if (!tru(get(s_2690, W[962], &C[1625]))) { (void)b244(js_arr(Vs({ idx(sh_2698, 0), b243(js_mcall(E[0], W[931], M_none, 1, Vs({ N(0.98f) }))), idx(sh_2698, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[808], &C[1626]))), more_2694)) * num(S_1664))), (tru(get(s_2690, W[954], &C[1627])) ? idx(RAINBOW_1717, 0) : base_2695), UNDEF); }
V around_2699 = js_fn(w402, Vs({ E[0], on1_2697 }), 2); (void)around_2699;
V seen_2700 = js_fn(w403, Vs({ E[0], more_2694 }), 2); (void)seen_2700;
if (tru(get(s_2690, W[954], &C[1632]))) { { int i_2715 = 4; (void)i_2715; for (; ((i_2715 >= 0)); i_2715--) { (void)b379(E[0], js_add(get(s_2690, W[214], &C[1633]), 0.02f), js_call(mix_1648, 3, Vs({ get(s_2690, W[214], &C[1634]), N(0.9f), N(((float)((5 - i_2715)) / (float)(5))) })), num(js_add(more_2694, (0.004f * (float)((4 - i_2715))))), idx(RAINBOW_1717, i_2715), 0.06f); } } }
if (tru(get(s_2690, W[955], &C[1635]))) { V col_2716 = ({ auto t_3248 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(b_2689, W[812], &C[1636]), S(W[375]) })); tru(t_3248) ? t_3248 : b240(c_2692, N(0.3f)); }); (void)col_2716;
{ int i_2717 = 0; (void)i_2717; for (; ((i_2717 < 5)); i_2717++) { (void)js_call(around_2699, 3, Vs({ N((0.02f + ((float)(i_2717) * 0.2f))), N(0.07f), col_2716 })); } }
{ int k_2718 = 0; (void)k_2718; for (; ((k_2718 < 10)); k_2718++) { float a_2719 = (((float)(k_2718) / (float)(10)) * TAU_1651); (void)a_2719;
V p_2720 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[293], M_map, 1, Vs({ js_fn(w404, Vs({ seen_2700, val(a_2719) }), 2) })), W[297], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_2720;
if (((js_len(p_2720) > (float)(1)))) { (void)b244(p_2720, N((0.07f * num(S_1664))), col_2716, UNDEF); } } } }
if (tru(get(s_2690, W[956], &C[1637]))) { { int i_2722 = 0; (void)i_2722; for (; ((i_2722 < 4)); i_2722++) { { int k_2723 = 0; (void)k_2723; for (; ((k_2723 < 9)); k_2723++) { V p_2724 = js_call(seen_2700, 2, Vs({ N((0.05f + ((float)(i_2722) * 0.25f))), N(((((float)(k_2723) + ((float)((i_2722 % 2)) / (float)(2))) / (float)(9)) * TAU_1651)) })); (void)p_2724;
if (tru(p_2724)) { (void)b246(idx(p_2724, 0), idx(p_2724, 1), N((0.085f * num(S_1664))), z_2693); } } } } } }
if (tru(get(s_2690, W[962], &C[1638]))) { { V l_3249 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3249.t != T_OBJ || l_3249.o->kind != K_ARR) js_bad("for of"); else for (int i_3250 = 0; i_3250 < l_3249.o->n; i_3250++) { V m_2725 = l_3249.o->v[i_3250]; (void)m_2725; { { V l_3252 = js_arr(Vs({ N((float)(0)), N(PI_1650) }), 2); if (l_3252.t != T_OBJ || l_3252.o->kind != K_ARR) js_bad("for of"); else for (int i_3253 = 0; i_3253 < l_3252.o->n; i_3253++) { V z0_2726 = l_3252.o->v[i_3253]; (void)z0_2726; { V a_2727 = js_add(z0_2726, (num(m_2725) * (tru(z0_2726) ? (-0.6f) : 0.6f))); (void)a_2727;
V F_2728 = js_mcall(E[0], W[493], M_none, 3, Vs({ N(0.74f), a_2727, more_2694 })); (void)F_2728;
V G2_2729 = js_mcall(E[0], W[493], M_none, 3, Vs({ N(1.02f), a_2727, N((-0.12f)) })); (void)G2_2729;
if (((num(idx(js_call(sub_1643, 2, Vs({ F_2728, js_mcall(E[0], W[931], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b244(js_arr(Vs({ b243(F_2728), b243(G2_2729) }), 2), N((0.24f * num(S_1664))), base_2695, UNDEF); } } } } } } } }
if (tru(front_2696)) { V neck_2730 = js_fn(w405, Vs({ on1_2697 }), 1); (void)neck_2730;
if (((((!tru(get(s_2690, W[964], &C[1639])) && !tru(get(s_2690, W[959], &C[1640]))) && !tru(get(s_2690, W[963], &C[1641]))) && !tru(get(s_2690, W[965], &C[1642]))) && !tru(get(s_2690, W[962], &C[1643])))) { (void)js_call(neck_2730, 3, Vs({ N(0.13f), N(0.5f), b240(E[2], N(0.06f)) })); }
if (tru(get(s_2690, W[962], &C[1644]))) { (void)js_call(neck_2730, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_2690, W[965], &C[1645]))) { (void)({ auto a_3255 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_2697, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_3256 = N((0.05f * num(S_1664))); auto a_3257 = b240(c_2692, N(0.2f)); auto a_3258 = UNDEF; b244(a_3255, a_3256, a_3257, a_3258); });
{ V l_3259 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_3259.t != T_OBJ || l_3259.o->kind != K_ARR) js_bad("for of"); else for (int i_3260 = 0; i_3260 < l_3259.o->n; i_3260++) { V v_2734 = l_3259.o->v[i_3260]; (void)v_2734; { V p_2735 = js_call(on1_2697, 2, Vs({ v_2734, N((float)(0)) })); (void)p_2735;
(void)b246(idx(p_2735, 0), idx(p_2735, 1), N((0.055f * num(S_1664))), z_2693); } } } }
if (tru(get(s_2690, W[966], &C[1646]))) { (void)js_call(neck_2730, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_3262 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3262.t != T_OBJ || l_3262.o->kind != K_ARR) js_bad("for of"); else for (int i_3263 = 0; i_3263 < l_3262.o->n; i_3263++) { V m_2736 = l_3262.o->v[i_3263]; (void)m_2736; { (void)({ auto a_3265 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(1.04f), N((num(m_2736) * 0.62f)) })), js_call(on1_2697, 2, Vs({ N(0.8f), N((num(m_2736) * 0.34f)) })), js_call(on1_2697, 2, Vs({ N(0.92f), N((num(m_2736) * 0.04f)) })) }), 3); auto a_3266 = b240(c_2692, N(0.1f)); auto a_3267 = N((0.05f * num(S_1664))); b245(a_3265, a_3266, a_3267); }); } } } }
if (tru(get(s_2690, W[959], &C[1647]))) { (void)b245(js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_2697, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_2697, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_2690, W[952], &C[1648])) && (!eq(z_2693, DARK_1653))) ? z_2693 : PALE_1655), N((0.05f * num(S_1664))));
{ V l_3268 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3268.t != T_OBJ || l_3268.o->kind != K_ARR) js_bad("for of"); else for (int i_3269 = 0; i_3269 < l_3268.o->n; i_3269++) { V m_2737 = l_3268.o->v[i_3269]; (void)m_2737; { (void)({ auto a_3271 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(1.03f), N((num(m_2737) * 0.5f)) })), js_call(on1_2697, 2, Vs({ N(0.42f), N((num(m_2737) * 0.02f)) })), js_call(on1_2697, 2, Vs({ N(0.7f), N((num(m_2737) * 0.75f)) })), js_call(on1_2697, 2, Vs({ N(0.95f), N((num(m_2737) * 0.85f)) })) }), 4); auto a_3272 = b240(c_2692, N(0.22f)); auto a_3273 = N((0.05f * num(S_1664))); b245(a_3271, a_3272, a_3273); }); } } }
{ V l_3274 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_3274.t != T_OBJ || l_3274.o->kind != K_ARR) js_bad("for of"); else for (int i_3275 = 0; i_3275 < l_3274.o->n; i_3275++) { V v_2738 = l_3274.o->v[i_3275]; (void)v_2738; { V p_2739 = js_call(on1_2697, 2, Vs({ v_2738, N(0.06f) })); (void)p_2739;
(void)b246(idx(p_2739, 0), idx(p_2739, 1), N((0.06f * num(S_1664))), z_2693); } } }
(void)({ auto a_3277 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_2697, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_3278 = N((0.045f * num(S_1664))); auto a_3279 = b240(c_2692, N(0.3f)); auto a_3280 = UNDEF; b244(a_3277, a_3278, a_3279, a_3280); }); }
if (tru(get(s_2690, W[964], &C[1649]))) { (void)js_call(neck_2730, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_3281 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_2697, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_2697, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_3282 = N((0.17f * num(S_1664))); auto a_3283 = b240(c_2692, N(0.16f)); auto a_3284 = UNDEF; b244(a_3281, a_3282, a_3283, a_3284); });
(void)({ auto a_3285 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_2697, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_3286 = N((0.17f * num(S_1664))); auto a_3287 = b240(c_2692, N(0.16f)); auto a_3288 = UNDEF; b244(a_3285, a_3286, a_3287, a_3288); }); }
if (tru(get(s_2690, W[963], &C[1650]))) { (void)js_call(neck_2730, 3, Vs({ N(0.12f), N(0.5f), b240(E[2], N(0.06f)) }));
{ V l_3289 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3289.t != T_OBJ || l_3289.o->kind != K_ARR) js_bad("for of"); else for (int i_3290 = 0; i_3290 < l_3289.o->n; i_3290++) { V m_2740 = l_3289.o->v[i_3290]; (void)m_2740; { (void)b244(js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(0.9f), N((num(m_2740) * 0.3f)) })), js_call(on1_2697, 2, Vs({ N(0.66f), N((num(m_2740) * 0.3f)) })) }), 2), N((0.06f * num(S_1664))), z_2693, UNDEF); } } }
(void)({ auto a_3292 = js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_2697, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_2697, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_2697, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_3293 = b240(c_2692, N(0.12f)); auto a_3294 = N((0.08f * num(S_1664))); b245(a_3292, a_3293, a_3294); }); }
if (tru(get(s_2690, W[217], &C[1651]))) { V p_2741 = js_call(on1_2697, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_2741;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(p_2741, 0), idx(p_2741, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[930], &C[1652]), W[603], &C[1653]), W[828], &C[1654]), 0)), num(idx(get(get(get(E[0], W[930], &C[1655]), W[603], &C[1656]), W[828], &C[1657]), 1)))) }));
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ js_call(cl_1649, 3, Vs({ idx(get(get(get(E[0], W[930], &C[1658]), W[603], &C[1659]), W[105], &C[1660]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_2690, W[217], &C[1661]), S(W[967])))) { (void)b301((0.3f * num(S_1664))); } else { (void)b300((0.36f * num(S_1664)), 0.45f); }
set(g_1663, W[260], z_2693, &C[1662]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr); }
if (tru(get(s_2690, W[960], &C[1663]))) { V p_2742 = js_call(on1_2697, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_2742;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
set(g_1663, W[259], val((0.1f * num(S_1664))), &C[1664]);
set(g_1663, W[261], z_2693, &C[1665]);
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[877], M_ellipse, 7, Vs({ idx(p_2742, 0), idx(p_2742, 1), N(((0.27f * num(S_1664)) * mx(0.1f, num(idx(get(get(get(E[0], W[930], &C[1666]), W[603], &C[1667]), W[105], &C[1668]), 0))))), N((0.27f * num(S_1664))), N((float)(0)), N((float)(0)), N(TAU_1651) }));
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr); } }
if (tru(get(s_2690, W[957], &C[1669]))) { { int i_2743 = 0; (void)i_2743; for (; ((i_2743 < 5)); i_2743++) { float v_2744 = (0.02f + ((float)(i_2743) * 0.19f)); (void)v_2744;
V p_2745 = js_arr(nullptr, 0); (void)p_2745;
{ int k_2746 = (-5); (void)k_2746; for (; ((k_2746 <= 5)); k_2746++) { float a_2747 = ((((float)(k_2746) / (float)(5)) * PI_1650) / (float)(2)); (void)a_2747;
V F_2748 = get(get(E[0], W[930], &C[1670]), W[603], &C[1671]); (void)F_2748;
float y_2749 = atan2f(num(idx(get(F_2748, W[830], &C[1672]), 0)), num(idx(get(F_2748, W[830], &C[1673]), 2))); (void)y_2749;
(void)js_mcall(p_2745, W[266], M_push, 1, Vs({ js_call(on1_2697, 2, Vs({ N(v_2744), N((a_2747 - y_2749)) })) })); } }
(void)b244(p_2745, N((0.13f * num(S_1664))), z_2693, UNDEF); } } }
if (tru(get(s_2690, W[958], &C[1674]))) { (void)b379(E[0], N((num(get(s_2690, W[214], &C[1675])) - 0.02f)), js_add(get(s_2690, W[214], &C[1676]), 0.06f), num(more_2694), b240(c_2692, N(0.22f)), 0.2f); }
if (tru(get(s_2690, W[964], &C[1677]))) { (void)b379(E[0], N(0.13f), N(0.2f), num(js_add(more_2694, 0.02f)), DARK_1653, 0.1f);
if (tru(front_2696)) { { V l_3295 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3295.t != T_OBJ || l_3295.o->kind != K_ARR) js_bad("for of"); else for (int i_3296 = 0; i_3296 < l_3295.o->n; i_3296++) { V m_2750 = l_3295.o->v[i_3296]; (void)m_2750; { (void)b244(js_arr(Vs({ js_call(on1_2697, 3, Vs({ N(0.16f), N((num(m_2750) * 0.06f)), N(0.04f) })), js_call(on1_2697, 3, Vs({ N((-0.12f)), N((num(m_2750) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_1664))), DARK_1653, UNDEF); } } } } }
if (tru(get(s_2690, W[304], &C[1678]))) { (void)b379(E[0], N(0.3f), N(0.35f), num(more_2694), b240(c_2692, N(0.22f)), 0.1f); }
if (tru(get(s_2690, W[951], &C[1679]))) { (void)b379(E[0], N((-0.06f)), N(0.3f), num(js_add(more_2694, 0.03f)), c_2692, 0.2f);
{ V l_3298 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3298.t != T_OBJ || l_3298.o->kind != K_ARR) js_bad("for of"); else for (int i_3299 = 0; i_3299 < l_3298.o->n; i_3299++) { V m_2751 = l_3298.o->v[i_3299]; (void)m_2751; { { V l_3301 = js_arr(Vs({ N((float)(0)), N(PI_1650) }), 2); if (l_3301.t != T_OBJ || l_3301.o->kind != K_ARR) js_bad("for of"); else for (int i_3302 = 0; i_3302 < l_3301.o->n; i_3302++) { V z0_2752 = l_3301.o->v[i_3302]; (void)z0_2752; { V a_2753 = js_add(z0_2752, (num((tru(z0_2752) ? N((-num(m_2751))) : m_2751)) * 0.55f)); (void)a_2753;
V p_2754 = js_mcall(E[0], W[493], M_none, 3, Vs({ N(0.72f), a_2753, js_add(more_2694, 0.02f) })); (void)p_2754;
if (((num(idx(js_call(sub_1643, 2, Vs({ p_2754, js_mcall(E[0], W[931], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b244(js_arr(Vs({ b243(p_2754), b243(js_mcall(E[0], W[493], M_none, 3, Vs({ N(1.02f), a_2753, N(0.04f) }))) }), 2), N((0.16f * num(S_1664))), c_2692, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[930], &C[1680]), W[603], &C[1681]), W[830], &C[1682]), 2)) > 0.06f))) { (void)b245(js_arr(Vs({ js_call(on1_2697, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_2697, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_2697, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_2697, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_2692, N((0.08f * num(S_1664))));
{ V l_3304 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3304.t != T_OBJ || l_3304.o->kind != K_ARR) js_bad("for of"); else for (int i_3305 = 0; i_3305 < l_3304.o->n; i_3305++) { V m_2755 = l_3304.o->v[i_3305]; (void)m_2755; { V p_2756 = js_call(on1_2697, 2, Vs({ N(0.72f), N((num(m_2755) * 0.55f)) })); (void)p_2756;
(void)b246(idx(p_2756, 0), idx(p_2756, 1), N((0.065f * num(S_1664))), z_2693); } } } } }
return UNDEF;
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:316 */
static V b398(V B_2681, V L_2682, V T_2683) {
V D_2684 = get(B_2681, W[813], &C[1584]); (void)D_2684;
V skin_2685 = idx(get(get(P_1639, W[672], &C[1585]), W[493], &C[1586]), get(get(get(B_2681, W[812], &C[1587]), W[354], &C[1588]), W[353], &C[1589])); (void)skin_2685;
V q_2686 = get(B_2681, W[809], &C[1590]); (void)q_2686;
if ((((eq(get(B_2681, W[961], &C[1591]), S(W[375]))) || (eq(get(B_2681, W[961], &C[1592]), S(W[379])))) || (tru(get(B_2681, W[822], &C[1593])) && (tru(get(get(B_2681, W[822], &C[1594]), W[375], &C[1595])) || tru(get(get(B_2681, W[822], &C[1596]), W[379], &C[1597])))))) { (void)b379(T_2683, N((float)(0)), N(0.95f), (-0.03f), S(W[901]), 0.16f); }
(void)js_call(L_2682, 2, Vs({ S(W[379]), js_fn(w399, Vs({ T_2683 }), 1) }));
(void)({ auto a_3243 = js_arr(Vs({ b243(js_mcall(T_2683, W[931], M_none, 1, Vs({ N(0.98f) }))), b243(idx(q_2686, get(I_1641, W[849], &C[1605]))) }), 2); auto a_3244 = N(((0.5f * num(get(D_2684, W[808], &C[1606]))) * num(S_1664))); auto a_3245 = b240(skin_2685, N(0.12f)); auto a_3246 = UNDEF; b244(a_3243, a_3244, a_3245, a_3246); });
(void)js_call(L_2682, 2, Vs({ S(W[375]), js_fn(w400, Vs({ T_2683, q_2686, skin_2685, D_2684 }), 4) }));
return UNDEF;
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b407(V s_2765, V p_2766) {
return js_add(s_2765, idx(p_2766, 1));
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b408(V s_2767, V p_2768) {
return js_add(s_2767, idx(p_2768, 1));
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:345 */
static V b406(V B_2757) {
V h_2758 = get(B_2757, W[817], &C[1683]); (void)h_2758;
if (((!tru(h_2758) || !tru(get(h_2758, W[700], &C[1684]))) || !tru(get(h_2758, W[311], &C[1685])))) { return UNDEF; }
V c_2759 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2757, W[812], &C[1686]), get(h_2758, W[182], &C[1687]) })); (void)c_2759;
V top_2760 = js_mcall(get(h_2758, W[311], &C[1688]), W[293], M_map, 1, Vs({ at_1667 })); (void)top_2760;
V bot_2761 = js_mcall(get(h_2758, W[700], &C[1689]), W[293], M_map, 1, Vs({ at_1667 })); (void)bot_2761;
(void)b245(b376(js_mcall(top_2760, W[294], M_concat, 1, Vs({ bot_2761 }))), c_2759, N((0.14f * num(S_1664))));
float inside_2762 = ((num(js_mcall(get(h_2758, W[700], &C[1690]), W[928], M_reduce, 2, Vs({ js_fn(w407, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_2758, W[311], &C[1691]), W[928], M_reduce, 2, Vs({ js_fn(w408, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_2762;
V low_2763 = b376(bot_2761); (void)low_2763;
(void)b245(low_2763, b240(c_2759, N((((inside_2762 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_1664))));
V kind_2764 = ((eq(get(h_2758, W[182], &C[1692]), S(W[379]))) ? js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2757, W[812], &C[1693]), S(W[379]) })) : S(W[437])); (void)kind_2764;
if (((eq(kind_2764, S(W[643]))) || (eq(kind_2764, S(W[644]))))) { V col_2769 = ({ auto t_3307 = js_mcall(P_1639, W[33], M_trim, 2, Vs({ get(B_2757, W[812], &C[1694]), S(W[379]) })); tru(t_3307) ? t_3307 : b240(c_2759, N(0.24f)); }); (void)col_2769;
{ int i_2770 = 0; (void)i_2770; for (; ((i_2770 < 8)); i_2770++) { if ((((num(idx(idx(get(h_2758, W[700], &C[1695]), i_2770), 2)) - num(idx(idx(get(B_2757, W[809], &C[1696]), get(I_1641, W[847], &C[1697])), 2))) > (-0.1f)))) { (void)b244(js_arr(Vs({ idx(top_2760, i_2770), idx(bot_2761, i_2770) }), 2), N((((eq(kind_2764, S(W[643]))) ? 0.08f : 0.05f) * num(S_1664))), col_2769, UNDEF); } } } }
return UNDEF;
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:347 */
static bool b411(V s_2777) {
return (eq(get(s_2777, W[116], &C[1699]), S(W[895])));
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:347 */
static V b410(V B_2773) {
V l_2774 = js_mcall(get(B_2773, W[816], &C[1698]), W[297], M_filter, 1, Vs({ js_fn(w411, nullptr, 0) })); (void)l_2774;
if (!tru(js_len(l_2774))) { return UNDEF; }
V c_2775 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2773, W[812], &C[1700]), S(W[197]) })); (void)c_2775;
V n_2776 = get(idx(l_2774, 0), W[339], &C[1701]); (void)n_2776;
{ int i_2778 = 0; (void)i_2778; for (; (((float)(i_2778) < (js_len(l_2774) - (float)(1)))); i_2778++) { V a_2779 = js_mcall(get(idx(l_2774, i_2778), W[700], &C[1702]), W[293], M_map, 1, Vs({ at_1667 })); (void)a_2779;
V b_2780 = js_mcall(get(idx(l_2774, (i_2778 + 1)), W[700], &C[1703]), W[293], M_map, 1, Vs({ at_1667 })); (void)b_2780;
{ int k_2781 = 0; (void)k_2781; for (; (((float)(k_2781) < num(n_2776))); k_2781++) { (void)b245(js_arr(Vs({ idx(a_2779, k_2781), idx(b_2780, k_2781), idx(b_2780, (k_2781 + 1)), idx(a_2779, (k_2781 + 1)) }), 4), (tru((i_2778 % 2)) ? b240(c_2775, N(0.07f)) : c_2775), N((0.06f * num(S_1664)))); } } } }
return UNDEF;
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:346 */
static V b409(V b_2771, V i_2772) {
return idx(get(b_2771, W[809], &C[1707]), i_2772);
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:351 */
static V b414(V *E, V v_2796) {
return js_mcall(E[0], W[493], M_none, 3, Vs({ v_2796, N((float)(0)), E[1] }));
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:351 */
static V b415(V *E, V v_2797, V fn_2798) {
if (((num(idx(get(E[0], W[830], &C[1719]), 2)) < 0.05f))) { return UNDEF; }
V o_2799 = b243(js_call(E[1], 1, Vs({ v_2797 }))); (void)o_2799;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(o_2799, 0), idx(o_2799, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[828], &C[1720]), 0)), num(idx(get(E[0], W[828], &C[1721]), 1)))) }));
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N(((num(S_1664) * num(E[2])) * num(js_call(cl_1649, 3, Vs({ idx(get(E[0], W[105], &C[1722]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_1664) * num(E[2]))) }));
(void)js_call(fn_2798, 0, nullptr);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:352 */
static V b416(V *E) {
{ V l_3311 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3311.t != T_OBJ || l_3311.o->kind != K_ARR) js_bad("for of"); else for (int i_3312 = 0; i_3312 < l_3311.o->n; i_3312++) { V m_2800 = l_3311.o->v[i_3312]; (void)m_2800; { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((num(m_2800) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N((num(m_2800) * 0.3f)), N((-0.28f)), N((num(m_2800) * 0.56f)), N((-0.36f)), N((num(m_2800) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((num(m_2800) * 0.5f)), N(0.02f), N((num(m_2800) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N((num(m_2800) * 0.56f)), N(0.38f), N((num(m_2800) * 0.3f)), N(0.28f), N((num(m_2800) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], E[0], &C[1723]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); } } }
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[284], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_1663, W[260], b240(E[0], N(0.3f)), &C[1724]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E)); }
/* a function, avatar-draw.js:353 */
static V b417(V *E) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], E[0], &C[1725]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], b240(E[0], N(0.25f)), &C[1726]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E)); }
/* loop, avatar-draw.js:354 */
static V b418(V *E, V v0_2801, V v1_2802, float n_2803, float w_2804, V col_2805) {
V o_2806 = js_arr(nullptr, 0); (void)o_2806;
{ int i_2807 = 0; (void)i_2807; for (; (((float)(i_2807) <= n_2803)); i_2807++) { V a_2808 = js_call(mix_1648, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2807) / n_2803)) })); (void)a_2808;
V v_2809 = js_call(mix_1648, 3, Vs({ v0_2801, v1_2802, N(cosf(((num(a_2808) * PI_1650) / (float)(3)))) })); (void)v_2809;
V q_2810 = js_mcall(E[0], W[493], M_none, 3, Vs({ v_2809, N((num(a_2808) * 0.8f)), E[1] })); (void)q_2810;
if (((num(idx(js_call(sub_1643, 2, Vs({ q_2810, js_mcall(E[0], W[931], M_none, 1, Vs({ v_2809 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_2806, W[266], M_push, 1, Vs({ b243(q_2810) })); } } }
(void)b244(o_2806, N((w_2804 * num(S_1664))), col_2805, UNDEF);
return UNDEF;
}
static V w418(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b418(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:355 */
static V b419(V *E) {
(void)b246(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[622]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[622]))) ? S(W[920]) : E[1]));
if ((eq(E[0], S(W[622])))) { (void)b300(0.14f, 0.45f);
set(g_1663, W[260], S(W[968]), &C[1727]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr); }
return UNDEF;
}
static V w419(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b419(E)); }
/* a function, avatar-draw.js:357 */
static V b420(V *E, V q_2818, float i_2819) {
if (((eq(get(q_2818, W[182], &C[1729]), S(W[197]))) && ((num(idx(get(get(get(E[0], W[930], &C[1730]), W[603], &C[1731]), W[830], &C[1732]), 2)) > (-0.2f))))) { (void)b283(q_2818, b240(E[1], N((tru(fmodf(i_2819, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w420(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b420(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:358 */
static V b421(V *E) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], E[0], &C[1735]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
{ V l_3314 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_3314.t != T_OBJ || l_3314.o->kind != K_ARR) js_bad("for of"); else for (int i_3315 = 0; i_3315 < l_3314.o->n; i_3315++) { V t_3316 = l_3314.o->v[i_3315]; V x_2820 = idx(t_3316, 0); (void)x_2820; V y_2821 = idx(t_3316, 1); (void)y_2821; { (void)b246(x_2820, y_2821, N(0.05f), b241(E[0])); } } }
return UNDEF;
}
static V w421(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b421(E)); }
/* a function, avatar-draw.js:349 */
static V b413(V *E, V b_2785) {
if ((eq(js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2785, W[812], &C[1704]), S(W[197]) })), S(W[624])))) { if (tru(get(E[0], W[727], &C[1705]))) { V c_2794 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2785, W[812], &C[1706]), S(W[197]) })); (void)c_2794;
V l_2795 = js_mcall(js_arr(Vs({ b409(b_2785, get(I_1641, W[850], &C[1708])), js_mcall(E[0], W[931], M_none, 1, Vs({ N(0.94f) })), b409(b_2785, get(I_1641, W[851], &C[1709])) }), 3), W[293], M_map, 1, Vs({ at_1667 })); (void)l_2795;
(void)b244(b249(({ V t_3308 = js_arr(nullptr, 0); js_push_all(t_3308, idx(l_2795, 0)); js_push(t_3308, N((float)(0))); t_3308; }), js_arr(Vs({ idx(idx(l_2795, 1), 0), js_add(idx(idx(l_2795, 1), 1), (0.12f * num(S_1664))), N((float)(0)) }), 3), ({ V t_3309 = js_arr(nullptr, 0); js_push_all(t_3309, idx(l_2795, 2)); js_push(t_3309, N((float)(0))); t_3309; }), (float)(8), 0.4f), N((0.16f * num(S_1664))), c_2794, UNDEF);
(void)b246(idx(idx(l_2795, 1), 0), js_add(idx(idx(l_2795, 1), 1), (0.06f * num(S_1664))), N((0.12f * num(S_1664))), S(W[920])); }
return UNDEF; }
V kind_2786 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2785, W[812], &C[1710]), S(W[197]) })); (void)kind_2786;
V c_2787 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(b_2785, W[812], &C[1711]), S(W[197]) })); (void)c_2787;
V s_2788 = b279(num(get(get(get(b_2785, W[812], &C[1712]), W[197], &C[1713]), W[26], &C[1714]))); (void)s_2788;
V F_2789 = get(get(E[0], W[930], &C[1715]), W[603], &C[1716]); (void)F_2789;
if ((eq(kind_2786, S(W[369])))) { return UNDEF; }
V fat_2790 = js_add(({ auto t_3310 = get(idx(SHIRT_1718, js_mcall(P_1639, W[25], M_none, 2, Vs({ get(b_2785, W[812], &C[1717]), S(W[375]) }))), W[903], &C[1718]); tru(t_3310) ? t_3310 : N((float)(0)); }), 0.06f); (void)fat_2790;
V p_2791 = js_fn(w414, Vs({ E[0], fat_2790 }), 2); (void)p_2791;
V flat_2792 = js_fn(w415, Vs({ F_2789, p_2791, s_2788 }), 3); (void)flat_2792;
if ((eq(kind_2786, S(W[378])))) { (void)js_call(flat_2792, 2, Vs({ N(0.93f), js_fn(w416, Vs({ c_2787 }), 1) })); }
if ((eq(kind_2786, S(W[619])))) { (void)js_call(flat_2792, 2, Vs({ N(0.93f), js_fn(w417, Vs({ c_2787 }), 1) })); }
V loop_2793 = js_fn(w418, Vs({ E[0], fat_2790 }), 2); (void)loop_2793;
if (((eq(kind_2786, S(W[621]))) || (eq(kind_2786, S(W[622]))))) { (void)js_call(loop_2793, 5, Vs({ N(1.04f), N(((eq(kind_2786, S(W[622]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_2786, S(W[622]))) ? 0.1f : 0.06f)), ((eq(kind_2786, S(W[622]))) ? c_2787 : S(W[920])) }));
(void)js_call(flat_2792, 2, Vs({ N(((eq(kind_2786, S(W[622]))) ? 0.48f : 0.74f)), js_fn(w419, Vs({ kind_2786, c_2787 }), 2) })); }
if (((eq(kind_2786, S(W[596]))) || (eq(kind_2786, S(W[625]))))) { { int i_2811 = 0; (void)i_2811; for (; ((i_2811 < 13)); i_2811++) { V a_2812 = js_call(mix_1648, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_2811) / (float)(12))) })); (void)a_2812;
V q_2813 = js_mcall(E[0], W[493], M_none, 3, Vs({ js_call(mix_1648, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_2812) / 1.7f) * PI_1650) / (float)(2))), 0.8f)) })), N((num(a_2812) * 0.75f)), fat_2790 })); (void)q_2813;
V o_2814 = b243(q_2813); (void)o_2814;
if (((num(idx(js_call(sub_1643, 2, Vs({ q_2813, js_mcall(E[0], W[931], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_2786, S(W[625])))) { (void)b246(idx(o_2814, 0), idx(o_2814, 1), N(((0.085f * num(s_2788)) * num(S_1664))), c_2787); } else { float k_2815 = ((0.13f * num(s_2788)) * num(S_1664)); (void)k_2815;
{ int j_2816 = 0; (void)j_2816; for (; ((j_2816 < 5)); j_2816++) { (void)b246(js_add(idx(o_2814, 0), ((cosf(((float)(j_2816) * 1.257f)) * k_2815) * 0.75f)), js_add(idx(o_2814, 1), ((sinf(((float)(j_2816) * 1.257f)) * k_2815) * 0.75f)), N((k_2815 * 0.6f)), (tru((i_2811 % 2)) ? c_2787 : b237(c_2787, PALE_1655, N(0.5f)))); } }
(void)b246(idx(o_2814, 0), idx(o_2814, 1), N((k_2815 * 0.5f)), S(W[488])); } } } }
if ((eq(kind_2786, S(W[620])))) { (void)js_mcall(get(b_2785, W[816], &C[1728]), W[251], M_forEach, 1, Vs({ js_fn(w420, Vs({ E[0], c_2787 }), 2) }));
V y_2817 = b243(js_mcall(E[0], W[931], M_none, 1, Vs({ N(1.f) }))); (void)y_2817;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(y_2817, 0), idx(y_2817, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_2789, W[828], &C[1733]), 0)), num(idx(get(F_2789, W[828], &C[1734]), 1)))) }));
(void)b247(N((float)(0)), N(((-0.06f) * num(S_1664))), N(((0.6f * powr(num(s_2788), 0.5f)) * num(S_1664))), N(((0.27f * powr(num(s_2788), 0.5f)) * num(S_1664))), N((float)(0)), c_2787);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr); }
if ((eq(kind_2786, S(W[623])))) { (void)js_call(flat_2792, 2, Vs({ N(0.94f), js_fn(w421, Vs({ c_2787 }), 1) })); }
return UNDEF;
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:348 */
static V b412(V B_2782, V L_2783, V T_2784) {
(void)js_call(L_2783, 2, Vs({ S(W[197]), js_fn(w413, Vs({ T_2784 }), 1) }));
return UNDEF;
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:363 */
static V b423(V *E, float k_2836) {
return b243(js_call(add_1642, 3, Vs({ E[0], E[1], N((k_2836 * num(E[2]))) })));
}
static V w423(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b423(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:363 */
static V b424(V *E, V k_2837, V fn_2838) {
V o_2839 = js_call(E[0], 1, Vs({ k_2837 })); (void)o_2839;
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(o_2839, 0), idx(o_2839, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_1663, W[326], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_2838, 0, nullptr);
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w424(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b424(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static bool b425(V v_2844) {
return (eq(get(v_2844, W[182], &C[1747]), S(W[386])));
}
static V w425(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b425((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:365 */
static V b426(V *E) {
(void)b300(0.34f, 0.45f);
set(g_1663, W[260], E[0], &C[1751]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w426(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b426(E)); }
/* a function, avatar-draw.js:366 */
static V b427(V *E) {
{ int i_2847 = 0; (void)i_2847; for (; ((i_2847 < 6)); i_2847++) { (void)b246(N((cosf(((float)(i_2847) * 1.047f)) * 0.22f)), N((sinf(((float)(i_2847) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b246(N((float)(0)), N((float)(0)), N(0.15f), S(W[488]));
return UNDEF;
}
static V w427(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b427(E)); }
/* a function, avatar-draw.js:366 */
static V b428(V *E) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], S(W[969]), &C[1752]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)b246(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b246(N((float)(0)), N((-0.72f)), N(0.2f), b237(E[0], PALE_1655, N(0.55f)));
return UNDEF;
}
static V w428(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b428(E)); }
/* a function, avatar-draw.js:367 */
static V b429(V *E) {
float w_2848 = (sinf((num(({ auto t_3317 = get(E[0], W[249], &C[1753]); tru(t_3317) ? t_3317 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_2848;
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_2848)), N(0.7f), N((0.16f - w_2848)), N(1.1f), N(w_2848) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_2848)) }));
(void)js_mcall(g_1663, W[321], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_2848)), N(0.4f), N((0.52f + w_2848)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], E[1], &C[1754]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
return UNDEF;
}
static V w429(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b429(E)); }
/* a function, avatar-draw.js:368 */
static V b430(V *E) {
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[254], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_1650), N(TAU_1651) }));
{ int i_2849 = 0; (void)i_2849; for (; ((i_2849 < 4)); i_2849++) { (void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_2849) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_2849) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], E[0], &C[1755]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
{ V l_3318 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_3318.t != T_OBJ || l_3318.o->kind != K_ARR) js_bad("for of"); else for (int i_3319 = 0; i_3319 < l_3318.o->n; i_3319++) { V x_2850 = l_3318.o->v[i_3319]; (void)x_2850; { (void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_1663, W[279], M_quadraticCurveTo, 4, Vs({ N((num(x_2850) * 1.9f)), N((-0.3f)), N((num(x_2850) * (float)(2))), N(0.52f) }));
set(g_1663, W[259], val(0.04f), &C[1756]);
set(g_1663, W[261], b240(E[0], N(0.25f)), &C[1757]);
(void)js_mcall(g_1663, W[263], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w430(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b430(E)); }
/* hold, avatar-draw.js:362 */
static V b422(V B_2822) {
V kind_2823 = js_mcall(P_1639, W[25], M_none, 2, Vs({ get(B_2822, W[812], &C[1736]), S(W[386]) })); (void)kind_2823;
if ((eq(kind_2823, S(W[369])))) { return UNDEF; }
V c_2824 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2822, W[812], &C[1737]), S(W[386]) })); (void)c_2824;
float s_2825 = (1.25f * num(b279(num(get(get(get(B_2822, W[812], &C[1738]), W[386], &C[1739]), W[26], &C[1740]))))); (void)s_2825;
V q_2826 = get(B_2822, W[809], &C[1741]); (void)q_2826;
V F_2827 = get(js_mcall(B_2822, W[846], M_none, 0, nullptr), W[603], &C[1742]); (void)F_2827;
V h_2828 = idx(q_2826, get(I_1641, W[855], &C[1743])); (void)h_2828;
V e_2829 = js_call(unit_1645, 1, Vs({ js_call(sub_1643, 2, Vs({ h_2828, idx(q_2826, get(I_1641, W[853], &C[1744])) })) })); (void)e_2829;
V up_2830 = js_call(unit_1645, 1, Vs({ js_call(add_1642, 3, Vs({ js_call(add_1642, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2827, W[828], &C[1745]), N(0.9f) })), e_2829, N(0.35f) })) })); (void)up_2830;
V P1_2831 = js_fn(w423, Vs({ h_2828, up_2830, val(s_2825) }), 3); (void)P1_2831;
V a_2832 = js_call(P1_2831, 1, Vs({ N((float)(0)) })); (void)a_2832;
float z_2833 = atan2f((num(idx(js_call(P1_2831, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_2832, 0))), (num(idx(a_2832, 1)) - num(idx(js_call(P1_2831, 1, Vs({ N((float)(1)) })), 1)))); (void)z_2833;
float K_2834 = (num(S_1664) * s_2825); (void)K_2834;
V turned_2835 = js_fn(w424, Vs({ P1_2831, val(z_2833), val(K_2834) }), 3); (void)turned_2835;
if ((eq(kind_2823, S(W[659])))) { V t_2840 = js_mcall(get(B_2822, W[816], &C[1746]), W[355], M_find, 1, Vs({ js_fn(w425, nullptr, 0) })); (void)t_2840;
if ((!tru(t_2840) || !tru(get(t_2840, W[700], &C[1748])))) { return UNDEF; }
V p_2841 = js_mcall(get(t_2840, W[700], &C[1749]), W[293], M_map, 1, Vs({ at_1667 })); (void)p_2841;
V o_2842 = idx(p_2841, (js_len(p_2841) - (float)(1))); (void)o_2842;
V d_2843 = idx(p_2841, (js_len(p_2841) - (float)(2))); (void)d_2843;
(void)b244(p_2841, N((0.045f * num(S_1664))), DARK_1653, UNDEF);
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ idx(o_2842, 0), idx(o_2842, 1) }));
(void)js_mcall(g_1663, W[325], M_rotate, 1, Vs({ N(atan2f((num(idx(o_2842, 0)) - num(idx(d_2843, 0))), (num(idx(d_2843, 1)) - num(idx(o_2842, 1))))) }));
(void)b247(N((float)(0)), N(((-0.75f) * K_2834)), N((0.68f * K_2834)), N((0.82f * K_2834)), N((float)(0)), c_2824);
(void)js_mcall(g_1663, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_1663, W[253], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_2834)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N(((-0.12f) * K_2834)), N((0.12f * K_2834)) }));
(void)js_mcall(g_1663, W[268], M_lineTo, 2, Vs({ N((0.12f * K_2834)), N((0.12f * K_2834)) }));
(void)js_mcall(g_1663, W[262], M_closePath, 0, nullptr);
set(g_1663, W[260], c_2824, &C[1750]);
(void)js_mcall(g_1663, W[178], M_fill, 0, nullptr);
(void)b247(N(((-0.26f) * K_2834)), N(((-1.02f) * K_2834)), N((0.11f * K_2834)), N((0.2f * K_2834)), N(0.5f), b237(c_2824, PALE_1655, N(0.6f)));
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_2823, S(W[660])))) { (void)b244(js_arr(Vs({ js_call(P1_2831, 1, Vs({ N((-0.15f)) })), js_call(P1_2831, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_2834)), DARK_1653, UNDEF);
V o_2845 = js_call(P1_2831, 1, Vs({ N(0.8f) })); (void)o_2845;
(void)b246(idx(o_2845, 0), idx(o_2845, 1), N((0.23f * K_2834)), c_2824); }
if ((eq(kind_2823, S(W[663])))) { (void)b244(js_arr(Vs({ js_call(P1_2831, 1, Vs({ N((-0.2f)) })), js_call(P1_2831, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_2834)), DARK_1653, UNDEF);
(void)js_call(turned_2835, 2, Vs({ N(1.15f), js_fn(w426, Vs({ c_2824 }), 1) })); }
if ((eq(kind_2823, S(W[662])))) { V o_2846 = js_call(P1_2831, 1, Vs({ N(0.5f) })); (void)o_2846;
(void)b246(idx(o_2846, 0), idx(o_2846, 1), N((0.38f * K_2834)), c_2824);
(void)b246(N((num(idx(o_2846, 0)) - (0.12f * K_2834))), N((num(idx(o_2846, 1)) - (0.13f * K_2834))), N((0.09f * K_2834)), b237(c_2824, PALE_1655, N(0.6f))); }
if ((eq(kind_2823, S(W[661])))) { (void)b244(js_arr(Vs({ js_call(P1_2831, 1, Vs({ N((-0.35f)) })), js_call(P1_2831, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_2834)), S(W[486]), UNDEF);
(void)js_call(turned_2835, 2, Vs({ N(0.9f), js_fn(w427, Vs({ c_2824 }), 1) })); }
if ((eq(kind_2823, S(W[666])))) { (void)js_call(turned_2835, 2, Vs({ N(0.42f), js_fn(w428, Vs({ c_2824 }), 1) })); }
if ((eq(kind_2823, S(W[664])))) { (void)b244(js_arr(Vs({ js_call(P1_2831, 1, Vs({ N((-0.3f)) })), js_call(P1_2831, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_2834)), DARK_1653, UNDEF);
(void)js_call(turned_2835, 2, Vs({ N(1.68f), js_fn(w429, Vs({ B_2822, c_2824 }), 2) })); }
if ((eq(kind_2823, S(W[665])))) { (void)b244(js_arr(Vs({ js_call(P1_2831, 1, Vs({ N((-0.25f)) })), js_call(P1_2831, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_2834)), DARK_1653, UNDEF);
(void)js_call(turned_2835, 2, Vs({ N(1.75f), js_fn(w430, Vs({ c_2824 }), 1) })); }
return UNDEF;
}
static V w422(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b422((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:375 */
static V b432(V *E, V part_2874, V fn_2875) {
if ((tru(get(E[0], W[822], &C[1774])) && tru(idx(get(E[0], W[822], &C[1775]), part_2874)))) { return UNDEF; }
if ((!tru(E[1]) || (!eq(get(E[2], W[182], &C[1776]), part_2874)))) { return js_call(fn_2875, 1, Vs({ E[0] })); }
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ N((float)(0)), get(E[2], W[972], &C[1777]) }));
(void)js_call(fn_2875, 1, Vs({ E[0] }));
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
(void)js_mcall(g_1663, W[324], M_translate, 2, Vs({ N((float)(0)), N((num(get(E[2], W[972], &C[1778])) - (sgn(num(({ auto t_3323 = get(E[2], W[972], &C[1779]); tru(t_3323) ? t_3323 : N((float)(1)); }))) * num(get(E[2], W[211], &C[1780]))))) }));
(void)js_call(fn_2875, 1, Vs({ get(E[2], W[971], &C[1781]) }));
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w432(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b432(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:376 */
static bool b433(V *E, V m_2876) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1641, W[854], &C[1788]), m_2876)), 2), idx(idx(E[0], js_add(get(I_1641, W[852], &C[1789]), m_2876)), 2))) / (float)(2)) > (num(js_call(mix_1648, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w433(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b433(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:376 */
static bool b434(V *E, V m_2877) {
return ((num(idx(idx(E[0], js_add(get(I_1641, W[854], &C[1790]), m_2877)), 2)) > num(js_add(idx(idx(E[0], get(I_1641, W[849], &C[1791])), 2), (0.35f * num(get(get(E[1], W[813], &C[1792]), W[507], &C[1793])))))));
}
static V w434(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b434(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:376 */
static bool b435(V *E, V m_2878) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1641, W[858], &C[1794]), m_2878)), 2), idx(idx(E[0], js_add(get(I_1641, W[860], &C[1795]), m_2878)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w435(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b435(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b298(V *E, V s_2107, float i_2108) {
if (((eq(get(s_2107, W[182], &C[1807]), S(W[172]))) && (eq(B((!!tru(get(s_2107, W[727], &C[1808])))), E[0])))) { (void)b283(s_2107, (((eq(get(s_2107, W[116], &C[1809]), S(W[893]))) && tru(fmodf(i_2108, (float)(2)))) ? b240(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b297(V B_2104, V front_2105) {
V c_2106 = js_mcall(P_1639, W[32], M_none, 2, Vs({ get(B_2104, W[812], &C[1805]), S(W[172]) })); (void)c_2106;
(void)js_mcall(get(B_2104, W[816], &C[1806]), W[251], M_forEach, 1, Vs({ js_fn(w298, Vs({ front_2105, c_2106 }), 2) }));
return UNDEF;
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b437(V b_2881) {
(void)b297(b_2881, B(false));
return UNDEF;
}
static V w437(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b437((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:378 */
static V b436(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[172]), js_fn(w437, nullptr, 0) }));
return UNDEF;
}
static V w436(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b436(E)); }
/* a function, avatar-draw.js:378 */
static V b440(V *E, V s_2883) {
if ((eq(get(s_2883, W[182], &C[1811]), S(W[371])))) { (void)b283(s_2883, js_mcall(P_1639, W[32], M_none, 2, Vs({ get(E[0], W[812], &C[1812]), S(W[371]) }))); }
return UNDEF;
}
static V w440(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b440(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b439(V b_2882) {
return js_mcall(get(b_2882, W[816], &C[1810]), W[251], M_forEach, 1, Vs({ js_fn(w440, Vs({ b_2882 }), 1) }));
}
static V w439(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b439((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:378 */
static V b438(V *E) {
return js_call(E[0], 2, Vs({ S(W[371]), js_fn(w439, nullptr, 0) }));
}
static V w438(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b438(E)); }
/* a function, avatar-draw.js:380 */
static V b442(V *E, V b_2885) {
return b343(b_2885, E[0], B(true));
}
static V w442(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b442(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b443(V *E, V b_2886) {
return b288(b_2886, E[0], B(true));
}
static V w443(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b443(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b444(V *E, V b_2887) {
return b337(b_2887, E[0], B(true));
}
static V w444(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b444(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b445(V *E, V b_2889) {
return b317(b_2889, E[0], num(E[1]), B(false));
}
static V w445(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b445(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b446(V *E, V b_2892) {
return b288(b_2892, E[0], B(false));
}
static V w446(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b446(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b447(V *E, V b_2894) {
return b317(b_2894, E[0], num(E[1]), B(true));
}
static V w447(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b447(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b448(V *E, V b_2895) {
return b318(b_2895, E[0]);
}
static V w448(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b448(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b449(V b_2896) {
return b297(b_2896, B(true));
}
static V w449(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b449((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b450(V b_2897) {

return UNDEF;
}
static V w450(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b450((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b451(V *E, V b_2898) {
return b337(b_2898, E[0], B(false));
}
static V w451(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b451(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b452(V *E, V b_2899) {
return b343(b_2899, E[0], B(false));
}
static V w452(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b452(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:379 */
static V b441(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[171]), js_fn(w442, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[172]), js_fn(w443, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[371]), js_fn(w444, Vs({ E[1] }), 1) }));
{ V l_3324 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3324.t != T_OBJ || l_3324.o->kind != K_ARR) js_bad("for of"); else for (int i_3325 = 0; i_3325 < l_3324.o->n; i_3325++) { V m_2888 = l_3324.o->v[i_3325]; (void)m_2888; { (void)js_call(E[0], 2, Vs({ S(W[173]), js_fn(w445, Vs({ E[1], m_2888 }), 2) })); } } }
V o_2884 = js_arr(nullptr, 0); (void)o_2884;
{ int i_2890 = 0; (void)i_2890; for (; ((i_2890 < 40)); i_2890++) { float a_2891 = (((float)(i_2890) / (float)(40)) * TAU_1651); (void)a_2891;
(void)js_mcall(o_2884, W[266], M_push, 1, Vs({ js_mcall(E[1], W[880], M_none, 2, Vs({ N(cosf(a_2891)), N(sinf(a_2891)) })) })); } }
(void)b245(o_2884, idx(get(get(P_1639, W[672], &C[1813]), W[493], &C[1814]), get(get(get(E[2], W[812], &C[1815]), W[354], &C[1816]), W[353], &C[1817])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[830], &C[1818]), 2)) > (-0.45f))))) { (void)b326(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[172]), js_fn(w446, Vs({ E[1] }), 1) }));
{ V l_3327 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3327.t != T_OBJ || l_3327.o->kind != K_ARR) js_bad("for of"); else for (int i_3328 = 0; i_3328 < l_3327.o->n; i_3328++) { V m_2893 = l_3327.o->v[i_3328]; (void)m_2893; { (void)js_call(E[0], 2, Vs({ S(W[173]), js_fn(w447, Vs({ E[1], m_2893 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[370]), js_fn(w448, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[172]), js_fn(w449, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[171]), js_fn(w450, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[371]), js_fn(w451, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[171]), js_fn(w452, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w441(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b441(E)); }
/* a function, avatar-draw.js:386 */
static V b453(V b_2902) {
if ((tru(get(b_2902, W[817], &C[1829])) && (eq(get(get(b_2902, W[817], &C[1830]), W[182], &C[1831]), S(W[375]))))) { (void)b406(b_2902); }
return UNDEF;
}
static V w453(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b453((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:386 */
static V b454(V b_2903) {
if ((tru(get(b_2903, W[817], &C[1832])) && (eq(get(get(b_2903, W[817], &C[1833]), W[182], &C[1834]), S(W[379]))))) { (void)b406(b_2903); }
return UNDEF;
}
static V w454(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b454((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:373 */
static V b431(V ctx_2851, V B_2852, V cam_2853, V slide_2854) {
g_1663 = ctx_2851;
S_1664 = get(cam_2853, W[970], &C[1758]);
ox_1665 = get(cam_2853, W[216], &C[1759]);
oy_1666 = get(cam_2853, W[92], &C[1760]);
(void)js_mcall(g_1663, W[255], M_save, 0, nullptr);
set(g_1663, W[258], ({ auto t_3321 = S(W[256]); set(g_1663, W[257], t_3321, &C[1761]); t_3321; }), &C[1762]);
V q_2855 = get(B_2852, W[809], &C[1763]); (void)q_2855;
V two_2856 = ({ auto t_3322 = slide_2854; tru(t_3322) ? get(slide_2854, W[971], &C[1764]) : t_3322; }); (void)two_2856;
set(B_2852, W[507], b254(B_2852), &C[1765]);
if (tru(two_2856)) { set(get(slide_2854, W[971], &C[1767]), W[809], get(B_2852, W[809], &C[1766]), &C[1768]);
set(get(slide_2854, W[971], &C[1770]), W[507], get(B_2852, W[507], &C[1769]), &C[1771]); }
set(B_2852, W[961], (tru(two_2856) ? get(slide_2854, W[182], &C[1772]) : NUL_()), &C[1773]);
V L_2857 = js_fn(w432, Vs({ B_2852, two_2856, slide_2854 }), 3); (void)L_2857;
V H_2858 = get(B_2852, W[507], &C[1782]); (void)H_2858;
V T_2859 = b368(B_2852); (void)T_2859;
V F_2860 = get(T_2859, W[930], &C[1783]); (void)F_2860;
bool facing_2861 = (num(idx(get(get(F_2860, W[507], &C[1784]), W[830], &C[1785]), 2)) >= (-0.08f)); (void)facing_2861;
V chestZ_2862 = idx(idx(q_2855, get(I_1641, W[848], &C[1786])), 2); (void)chestZ_2862;
V hipZ_2863 = idx(idx(q_2855, get(I_1641, W[847], &C[1787])), 2); (void)hipZ_2863;
V front_2864 = js_fn(w433, Vs({ q_2855, chestZ_2862, hipZ_2863 }), 3); (void)front_2864;
V high_2865 = js_fn(w434, Vs({ q_2855, B_2852 }), 2); (void)high_2865;
V fore_2866 = js_fn(w435, Vs({ q_2855, hipZ_2863 }), 2); (void)fore_2866;
if ((!eq(get(cam_2853, W[66], &C[1796]), N((float)(0))))) { V x_2879 = js_add(ox_1665, ((num(js_add(idx(idx(q_2855, get(I_1641, W[847], &C[1797])), 0), (num(js_add(idx(idx(q_2855, get(I_1641, W[860], &C[1798])), 0), idx(idx(q_2855, get(I_1641, W[861], &C[1799])), 0))) / (float)(2)))) / (float)(2)) * num(S_1664))); (void)x_2879;
V h_2880 = js_call(cl_1649, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_2855, get(I_1641, W[860], &C[1800])), 1)), num(idx(idx(q_2855, get(I_1641, W[861], &C[1801])), 1))), num(idx(idx(q_2855, get(I_1641, W[847], &C[1802])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2880;
set(g_1663, W[275], val(0.16f), &C[1803]);
(void)b247(x_2879, js_add(oy_1666, (0.06f * num(S_1664))), N(((1.7f * num(h_2880)) * num(S_1664))), N(((0.34f * num(h_2880)) * num(S_1664))), N((float)(0)), DARK_1653);
set(g_1663, W[275], val(1), &C[1804]); }
V hangBack_2867 = js_fn(w436, Vs({ L_2857 }), 1); (void)hangBack_2867;
V wires_2868 = js_fn(w438, Vs({ L_2857 }), 1); (void)wires_2868;
V head_2869 = js_fn(w441, Vs({ L_2857, H_2858, B_2852, val(facing_2861) }), 4); (void)head_2869;
bool body0_2870 = (num(idx(get(get(F_2860, W[603], &C[1819]), W[830], &C[1820]), 2)) >= (float)(0)); (void)body0_2870;
if ((body0_2870)) { (void)js_call(L_2857, 2, Vs({ S(W[197]), cape_1729 })); }
if ((facing_2861)) { (void)js_call(hangBack_2867, 0, nullptr); }
bool low_2871 = (num(idx(idx(q_2855, get(I_1641, W[849], &C[1821])), 2)) < (num(chestZ_2862) - 0.5f)); (void)low_2871;
V order_2872 = (((num(js_add(idx(idx(q_2855, get(I_1641, W[858], &C[1822])), 2), idx(idx(q_2855, get(I_1641, W[860], &C[1823])), 2))) < num(js_add(idx(idx(q_2855, get(I_1641, W[859], &C[1824])), 2), idx(idx(q_2855, get(I_1641, W[861], &C[1825])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2872;
if ((low_2871)) { (void)js_call(head_2869, 0, nullptr); }
{ V l_3330 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3330.t != T_OBJ || l_3330.o->kind != K_ARR) js_bad("for of"); else for (int i_3331 = 0; i_3331 < l_3330.o->n; i_3331++) { V m_2900 = l_3330.o->v[i_3331]; (void)m_2900; { if (!tru(js_call(front_2864, 1, Vs({ m_2900 })))) { if (tru(m_2900)) { (void)js_call(L_2857, 2, Vs({ S(W[386]), hold_1731 })); }
(void)b392(B_2852, m_2900, L_2857, B(true)); } } } }
V farLeg_2873 = (((fabsf(num(idx(get(get(F_2860, W[805], &C[1826]), W[105], &C[1827]), 0))) < 0.8f)) ? idx(order_2872, 0) : N((float)((-1)))); (void)farLeg_2873;
{ V l_3333 = order_2872; if (l_3333.t != T_OBJ || l_3333.o->kind != K_ARR) js_bad("for of"); else for (int i_3334 = 0; i_3334 < l_3333.o->n; i_3334++) { V m_2901 = l_3333.o->v[i_3334]; (void)m_2901; { if (!tru(js_call(fore_2866, 1, Vs({ m_2901 })))) { (void)b381(B_2852, m_2901, L_2857, B(eq(m_2901, farLeg_2873))); } } } }
if ((!eq(idx(idx(q_2855, get(I_1641, W[847], &C[1828])), 1), UNDEF))) { (void)js_call(L_2857, 2, Vs({ S(W[375]), js_fn(w453, nullptr, 0) })); }
(void)js_call(L_2857, 2, Vs({ S(W[379]), js_fn(w454, nullptr, 0) }));
(void)b398(B_2852, L_2857, T_2859);
{ V l_3336 = order_2872; if (l_3336.t != T_OBJ || l_3336.o->kind != K_ARR) js_bad("for of"); else for (int i_3337 = 0; i_3337 < l_3336.o->n; i_3337++) { V m_2904 = l_3336.o->v[i_3337]; (void)m_2904; { if (tru(js_call(fore_2866, 1, Vs({ m_2904 })))) { (void)b381(B_2852, m_2904, L_2857, B(eq(m_2904, farLeg_2873))); } } } }
(void)b412(B_2852, L_2857, T_2859);
(void)js_call(wires_2868, 0, nullptr);
if (!(body0_2870)) { (void)js_call(L_2857, 2, Vs({ S(W[197]), cape_1729 })); }
{ V l_3339 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3339.t != T_OBJ || l_3339.o->kind != K_ARR) js_bad("for of"); else for (int i_3340 = 0; i_3340 < l_3339.o->n; i_3340++) { V m_2905 = l_3339.o->v[i_3340]; (void)m_2905; { if ((tru(js_call(front_2864, 1, Vs({ m_2905 }))) && !tru(js_call(high_2865, 1, Vs({ m_2905 }))))) { if (tru(m_2905)) { (void)js_call(L_2857, 2, Vs({ S(W[386]), hold_1731 })); }
(void)b392(B_2852, m_2905, L_2857, B(false)); } } } }
if (!(low_2871)) { (void)js_call(head_2869, 0, nullptr); }
if (!(facing_2861)) { (void)js_call(hangBack_2867, 0, nullptr); }
{ V l_3342 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3342.t != T_OBJ || l_3342.o->kind != K_ARR) js_bad("for of"); else for (int i_3343 = 0; i_3343 < l_3342.o->n; i_3343++) { V m_2906 = l_3342.o->v[i_3343]; (void)m_2906; { if ((tru(js_call(front_2864, 1, Vs({ m_2906 }))) && tru(js_call(high_2865, 1, Vs({ m_2906 }))))) { if (tru(m_2906)) { (void)js_call(L_2857, 2, Vs({ S(W[386]), hold_1731 })); }
(void)b392(B_2852, m_2906, L_2857, B(false)); } } } }
(void)js_mcall(g_1663, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w431(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b431((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:390 */
static V b455(V B_2907, V view_2908, float R_2909, float cx_2910, V cy_2911, float follow_2912) {
V D_2913 = get(B_2907, W[813], &C[1835]); (void)D_2913;
V q_2914 = get(B_2907, W[809], &C[1836]); (void)q_2914;
V all_2915 = js_mcall(Y_1640, W[867], M_none, 1, Vs({ D_2913 })); (void)all_2915;
V t_3345 = view_2908; V what_2916 = idx(t_3345, 0); (void)what_2916; V r_2917 = idx(t_3345, 1); (void)r_2917;
V k_2918 = get(D_2913, W[507], &C[1837]); (void)k_2918;
V y_2919 = UNDEF; (void)y_2919;
V x_2920 = val(0); (void)x_2920;
V S0_2921 = UNDEF; (void)S0_2921;
V hd_2922 = (tru(q_2914) ? idx(q_2914, get(I_1641, W[849], &C[1838])) : js_arr(Vs({ N((float)(0)), N((num(all_2915) - num(k_2918))), N((float)(0)) }), 3)); (void)hd_2922;
if ((eq(what_2916, S(W[501])))) { float h_2923 = (mx(6.4f, num(js_call(mix_1648, 3, Vs({ N(7.4f), all_2915, N(0.62f) })))) + 0.5f); (void)h_2923;
S0_2921 = val(((((float)(2) * R_2909) * 0.8f) / h_2923));
return js_objlit(KT[282], Vs({ S0_2921, N((cx_2910 - (((num(idx(idx(q_2914, get(I_1641, W[847], &C[1839])), 0)) * 0.35f) * follow_2912) * num(S0_2921)))), js_add(cy_2911, (R_2909 * 0.8f)) }), 3); }
if ((((eq(what_2916, S(W[507]))) || (eq(what_2916, S(W[172])))) || (eq(what_2916, S(W[171]))))) { S0_2921 = val(((R_2909 * 0.72f) / (num(r_2917) * num(k_2918))));
y_2919 = js_add(idx(hd_2922, 1), (((eq(what_2916, S(W[171]))) ? 0.55f : ((eq(what_2916, S(W[172]))) ? 0.18f : (float)(0))) * num(k_2918)));
x_2920 = idx(hd_2922, 0);
V z_2924 = idx(hd_2922, 2); (void)z_2924;
return js_objlit(KT[282], Vs({ S0_2921, N((cx_2910 - (num(x_2920) * num(S0_2921)))), js_add(cy_2911, ((num(y_2919) - (num(z_2924) * 0.16f)) * num(S0_2921))) }), 3); }
if ((eq(what_2916, S(W[387])))) { S0_2921 = val(((R_2909 * 0.7f) / num(r_2917)));
y_2919 = val((num(js_add(idx(idx(q_2914, get(I_1641, W[854], &C[1840])), 1), idx(idx(q_2914, get(I_1641, W[855], &C[1841])), 1))) / (float)(2)));
x_2920 = val((num(js_add(idx(idx(q_2914, get(I_1641, W[854], &C[1842])), 0), idx(idx(q_2914, get(I_1641, W[855], &C[1843])), 0))) / (float)(2)));
return js_objlit(KT[282], Vs({ S0_2921, N((cx_2910 - (num(x_2920) * num(S0_2921)))), js_add(cy_2911, ((num(y_2919) - (num(js_add(idx(idx(q_2914, get(I_1641, W[854], &C[1844])), 2), idx(idx(q_2914, get(I_1641, W[855], &C[1845])), 2))) * 0.08f)) * num(S0_2921))) }), 3); }
if ((eq(what_2916, S(W[603])))) { S0_2921 = val(((R_2909 * 0.64f) / num(r_2917)));
y_2919 = val((num(idx(idx(q_2914, get(I_1641, W[848], &C[1846])), 1)) - 0.55f));
x_2920 = idx(idx(q_2914, get(I_1641, W[848], &C[1847])), 0); }
if ((eq(what_2916, S(W[634])))) { S0_2921 = val(((R_2909 * 0.6f) / ((num(get(D_2913, W[801], &C[1848])) * 0.5f) + 0.55f)));
y_2919 = val(((num(idx(idx(q_2914, get(I_1641, W[847], &C[1849])), 1)) * 0.5f) + 0.2f));
x_2920 = idx(idx(q_2914, get(I_1641, W[847], &C[1850])), 0); }
if ((eq(what_2916, S(W[646])))) { S0_2921 = val(((R_2909 * 0.6f) / num(r_2917)));
y_2919 = val((mn(num(idx(idx(q_2914, get(I_1641, W[860], &C[1851])), 1)), num(idx(idx(q_2914, get(I_1641, W[861], &C[1852])), 1))) + 0.4f));
x_2920 = val((num(js_add(idx(idx(q_2914, get(I_1641, W[860], &C[1853])), 0), idx(idx(q_2914, get(I_1641, W[861], &C[1854])), 0))) / (float)(2))); }
return js_objlit(KT[282], Vs({ S0_2921, N((cx_2910 - (num(x_2920) * num(S0_2921)))), js_add(cy_2911, (num(y_2919) * num(S0_2921))) }), 3);
return UNDEF;
}
static V w455(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b455((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* bez, avatar-draw.js:16 */
static V b248(V a_1773, V b_1774, V c_1775, V d_1776, float n_1777) {
V o_1778 = js_arr(nullptr, 0); (void)o_1778;
{ int i_1779 = 0; (void)i_1779; for (; (((float)(i_1779) <= n_1777)); i_1779++) { float t_1780 = ((float)(i_1779) / n_1777); (void)t_1780;
float u_1781 = ((float)(1) - t_1780); (void)u_1781;
float k0_1782 = ((u_1781 * u_1781) * u_1781); (void)k0_1782;
float k1_1783 = ((((float)(3) * u_1781) * u_1781) * t_1780); (void)k1_1783;
float k2_1784 = ((((float)(3) * u_1781) * t_1780) * t_1780); (void)k2_1784;
float k3_1785 = ((t_1780 * t_1780) * t_1780); (void)k3_1785;
(void)js_mcall(o_1778, W[266], M_push, 1, Vs({ js_arr(Vs({ N(((((k0_1782 * num(idx(a_1773, 0))) + (k1_1783 * num(idx(b_1774, 0)))) + (k2_1784 * num(idx(c_1775, 0)))) + (k3_1785 * num(idx(d_1776, 0))))), N(((((k0_1782 * num(idx(a_1773, 1))) + (k1_1783 * num(idx(b_1774, 1)))) + (k2_1784 * num(idx(c_1775, 1)))) + (k3_1785 * num(idx(d_1776, 1))))) }), 2) })); } }
return o_1778;
return UNDEF;
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b273(V *E, V a_1930) {
return b271(num(a_1930), ({ V t_3360 = js_arr(nullptr, 0); js_push_all(t_3360, E[0]); js_push_all(t_3360, SIDE_1682); t_3360; }));
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b272(V p_3359) {
V front_1929 = p_3359; (void)front_1929; return js_fn(w273, Vs({ front_1929 }), 1);
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b274(V a_1931) {
return ((((num(a_1931) > (-0.45f))) && ((num(a_1931) < 1.1f))) ? b271((1.1f - num(a_1931)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1931 })));
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b275(V a_1932) {
return b271(num(a_1932), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b276(V a_1933) {
return b271(num(a_1933), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b277(V a_1934) {
return b271(num(a_1934), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part107(void) { return js_objlit(KT[301], Vs({ js_objlit(KT[285], Vs({ S(W[912]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[286], Vs({ S(W[912]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[287], Vs({ S(W[912]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[288], Vs({ S(W[71]), N(1.16f) }), 2), js_objlit(KT[289], Vs({ S(W[175]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[290], Vs({ S(W[912]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[291], Vs({ S(W[912]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[292], Vs({ S(W[214]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[293], Vs({ S(W[909]), N((float)(1)) }), 2), js_objlit(KT[288], Vs({ S(W[974]), N(1.13f) }), 2), js_objlit(KT[294], Vs({ S(W[214]), N(1.12f), S(W[885]) }), 3), js_objlit(KT[294], Vs({ S(W[973]), N(1.08f), S(W[40]) }), 3), js_objlit(KT[294], Vs({ S(W[71]), N(1.13f), S(W[890]) }), 3), js_objlit(KT[294], Vs({ S(W[175]), N(1.05f), S(W[889]) }), 3), js_objlit(KT[295], Vs({ S(W[175]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[294], Vs({ S(W[973]), N(1.05f), S(W[891]) }), 3), js_objlit(KT[294], Vs({ S(W[973]), N(1.05f), S(W[892]) }), 3), js_objlit(KT[294], Vs({ S(W[912]), N(1.12f), S(W[893]) }), 3), js_objlit(KT[295], Vs({ S(W[973]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[296], Vs({ S(W[175]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[297], Vs({ S(W[912]), N(1.09f), N((float)(1)), S(W[888]) }), 4), js_objlit(KT[294], Vs({ S(W[71]), N(1.07f), S(W[71]) }), 3), js_objlit(KT[298], Vs({ S(W[175]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[40]) }), 4), js_objlit(KT[299], Vs({ S(W[311]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[300], Vs({ S(W[912]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[294], Vs({ S(W[214]), N(1.1f), S(W[40]) }), 3), js_objlit(KT[294], Vs({ S(W[71]), N(1.12f), S(W[887]) }), 3) }), 28); }
static __attribute__((noinline)) V part108(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24); }
static __attribute__((noinline)) V part109(void) { return js_objlit(KT[319], Vs({ js_objlit(KT[303], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[303], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[304], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[305], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[306], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[307], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[308], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[309], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[310], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[311], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[312], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[313], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[314], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[315], Vs({ N(0.4f), N((-0.1f)), S(W[967]) }), 3), js_objlit(KT[315], Vs({ N(0.93f), N((-0.1f)), S(W[723]) }), 3), js_objlit(KT[316], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[317], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[318], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18); }
static __attribute__((noinline)) V part110(void) { return js_objlit(KT[333], Vs({ js_objlit(KT[320], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[321], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[322], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[322], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[323], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[324], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[325], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[326], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[327], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[328], Vs({ N((float)(1)) }), 1), js_objlit(KT[329], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[330], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[331], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[332], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14); }
static __attribute__((noinline)) V part111(void) { return js_objlit(KT[334], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[944]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[943]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[945]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[946]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[947]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[948]) }), 3) }), 14); }
/* the script avatar-draw.js */
static void s456(void) {
line_1668 = js_fn(w244, nullptr, 0); area_1669 = js_fn(w245, nullptr, 0); ball_1670 = js_fn(w246, nullptr, 0); oval_1671 = js_fn(w247, nullptr, 0); headOf_1675 = js_fn(w254, nullptr, 0); on_1676 = js_fn(w259, nullptr, 0); cap_1677 = js_fn(w260, nullptr, 0); rings_1678 = js_fn(w265, nullptr, 0); hangs_1689 = js_fn(w280, nullptr, 0); strand_1690 = js_fn(w283, nullptr, 0); tufts_1691 = js_fn(w285, nullptr, 0); hairTop_1696 = js_fn(w288, nullptr, 0); eye_1701 = js_fn(w302, nullptr, 0); brow_1702 = js_fn(w303, nullptr, 0); nose_1703 = js_fn(w304, nullptr, 0); mouth_1704 = js_fn(w305, nullptr, 0); beard_1705 = js_fn(w307, nullptr, 0); ear_1706 = js_fn(w317, nullptr, 0); glasses_1707 = js_fn(w318, nullptr, 0); marks_1708 = js_fn(w324, nullptr, 0); face_1709 = js_fn(w326, nullptr, 0); phones_1710 = js_fn(w337, nullptr, 0); hat_1712 = js_fn(w343, nullptr, 0); torsoOf_1713 = js_fn(w368, nullptr, 0); hull_1715 = js_fn(w376, nullptr, 0); trunk_1716 = js_fn(w379, nullptr, 0); leg_1721 = js_fn(w381, nullptr, 0); shoe_1722 = js_fn(w385, nullptr, 0); hands_1724 = js_fn(w389, nullptr, 0); arm_1725 = js_fn(w392, nullptr, 0); body_1726 = js_fn(w398, nullptr, 0); hem_1727 = js_fn(w406, nullptr, 0); cape_1729 = js_fn(w410, nullptr, 0); tie_1730 = js_fn(w412, nullptr, 0); hold_1731 = js_fn(w422, nullptr, 0); draw_1732 = js_fn(w431, nullptr, 0); camera_1733 = js_fn(w455, nullptr, 0); 
P_1639 = get(js_global("window"), W[685], &C[1855]);
Y_1640 = get(js_global("window"), W[876], &C[1856]);
V t_3346 = Y_1640; I_1641 = get(t_3346, W[875], &C[1857]); add_1642 = get(t_3346, W[868], &C[1858]); sub_1643 = get(t_3346, W[869], &C[1859]); dot_1644 = get(t_3346, W[72], &C[1860]); unit_1645 = get(t_3346, W[870], &C[1861]); len_1646 = get(t_3346, W[29], &C[1862]); mid_1647 = get(t_3346, W[871], &C[1863]); mix_1648 = get(t_3346, W[872], &C[1864]); cl_1649 = get(t_3346, W[873], &C[1865]);
PI_1650 = 3.14159265f;
TAU_1651 = ((float)(2) * PI_1650);
HOUSE_1652 = ({ auto t_3356 = get(js_global("window"), W[6], &C[1866]); tru(t_3356) ? t_3356 : js_objlit(nullptr, nullptr, 0); });
DARK_1653 = ({ auto t_3357 = get(HOUSE_1652, W[3], &C[1867]); tru(t_3357) ? t_3357 : S(W[0]); });
LIGHT_1654 = ({ auto t_3358 = get(HOUSE_1652, W[4], &C[1868]); tru(t_3358) ? t_3358 : S(W[1]); });
PALE_1655 = S(W[377]);
rgb_1656 = js_fn(w235, nullptr, 0);
tint_1657 = js_fn(w237, nullptr, 0);
lum_1658 = js_fn(w239, nullptr, 0);
down_1659 = js_fn(w240, nullptr, 0);
other_1660 = js_fn(w241, nullptr, 0);
trim_1661 = js_fn(w242, nullptr, 0);
TALL_1662 = js_objlit(KT[283], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_1664 = val(40);
ox_1665 = val(0);
oy_1666 = val(0);
at_1667 = js_fn(w243, nullptr, 0);




bez_1672 = js_fn(w248, nullptr, 0);
curve_1673 = js_fn(w249, nullptr, 0);
some_1674 = js_fn(w251, nullptr, 0);




smooth_1679 = js_fn(w269, nullptr, 0);
mid2_1680 = js_fn(w270, nullptr, 0);
step_1681 = js_fn(w271, nullptr, 0);
SIDE_1682 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_1683 = js_fn(w272, nullptr, 0);
LINE_1684 = js_objlit(KT[284], Vs({ b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w274, nullptr, 0), js_fn(w275, nullptr, 0), js_fn(w276, nullptr, 0), js_fn(w277, nullptr, 0) }), 8);
HAIR_1685 = part107();
HATS_1686 = js_objlit(KT[302], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_1687 = js_fn(w278, nullptr, 0);
big_1688 = js_fn(w279, nullptr, 0);



BASE_1692 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_1693 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_1694 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_1695 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_1697 = js_fn(w297, nullptr, 0);
seg_1698 = js_fn(w299, nullptr, 0);
star_1699 = js_fn(w300, nullptr, 0);
heart_1700 = js_fn(w301, nullptr, 0);










HOME_1711 = part108();


under_1714 = js_fn(w375, nullptr, 0);


RAINBOW_1717 = js_arr(Vs({ S(W[374]), S(W[489]), S(W[488]), S(W[486]), S(W[381]) }), 5);
SHIRT_1718 = part109();
SHOE_1719 = part110();
PANTS_1720 = part111();


GRIP_1723 = js_objlit(KT[335], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_1728 = js_fn(w409, nullptr, 0);





set(js_global("window"), W[669], js_objlit(KT[336], Vs({ draw_1732, hangs_1689, camera_1733, tint_1657, lum_1658, down_1659, other_1660, DARK_1653, LIGHT_1654, PALE_1655 }), 10), &C[1869]);

}
/* a function, avatar-stage.js:11 */
static V b465(V *E, V B_3394, V dt_3395, V at_3396) {
bset(E[0].o, js_add(E[0].o->v[0], dt_3395));
bset(E[1].o, val((num(E[1].o->v[0]) - num(dt_3395))));
if (((num(E[1].o->v[0]) < (-0.13f)))) { bset(E[1].o, val((1.6f + (js_random() * (float)(3))))); }
set(B_3394, W[926], val((((num(E[1].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1870]);
V to_3397 = ({ auto t_3513 = at_3396; tru(t_3513) ? t_3513 : js_arr(Vs({ N((sinf((num(E[0].o->v[0]) / 1.9f)) * 0.7f)), N((sinf((num(E[0].o->v[0]) / 2.7f)) * 0.3f)) }), 2); }); (void)to_3397;
V was_3398 = ({ auto t_3514 = get(B_3394, W[116], &C[1871]); tru(t_3514) ? t_3514 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3398;
set(B_3394, W[116], js_arr(Vs({ js_call(mix_3366, 3, Vs({ idx(was_3398, 0), idx(to_3397, 0), N(0.12f) })), js_call(mix_3366, 3, Vs({ idx(was_3398, 1), idx(to_3397, 1), N(0.12f) })) }), 2), &C[1872]);
return UNDEF;
}
static V w465(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b465(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* alive, avatar-stage.js:10 */
static V b464() {
Obj *blink_3392 = box(val(2));
Obj *clock_3393 = box(val(0));
return js_objlit(KT[337], Vs({ js_fn(w465, Vs({ O(clock_3393), O(blink_3392) }), 2) }), 1);
return UNDEF;
}
static V w464(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b464()); }
/* less, avatar-stage.js:17 */
static V b466(V av_3399, V on_3400) {
V a_3401 = js_mcall(P_3361, W[680], M_none, 1, Vs({ av_3399 })); (void)a_3401;
V hide_3402 = js_objlit(nullptr, nullptr, 0); (void)hide_3402;
V left_3403 = on_3400; (void)left_3403;
{ V l_3515 = BOXES_3373; if (l_3515.t != T_OBJ || l_3515.o->kind != K_ARR) js_bad("for of"); else for (int i_3516 = 0; i_3516 < l_3515.o->n; i_3516++) { V id_3404 = l_3515.o->v[i_3516]; (void)id_3404; { float yes_3405 = fmodf(num(left_3403), (float)(2)); (void)yes_3405;
left_3403 = val(floorf((num(left_3403) / (float)(2))));
if (tru(yes_3405)) { continue; }
V s_3406 = js_mcall(P_3361, W[13], M_none, 2, Vs({ id_3404, ({ auto t_3518 = idx(NOTHING_3374, id_3404); tru(t_3518) ? t_3518 : S(W[369]); }) })); (void)s_3406;
if (((num(s_3406) >= (float)(0)))) { set(idx(a_3401, id_3404), W[352], s_3406, &C[1873]); } else { setidx(hide_3402, id_3404, val(1)); } } } }
return js_objlit(KT[338], Vs({ a_3401, hide_3402 }), 2);
return UNDEF;
}
static V w466(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b466((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* eyes, avatar-stage.js:28 */
static V b469(V *E, V g_3416, V x_3417, V y_3418, V r_3419, V lx_3420, V ly_3421) {
return js_mcall(E[0], W[299], M_none, 9, Vs({ g_3416, x_3417, y_3418, r_3419, ({ V t_3519 = js_objlit(nullptr, nullptr, 0); js_assign(t_3519, get(E[0], W[317], &C[1874])); js_put(t_3519, W[120], lx_3420); js_put(t_3519, W[121], ly_3421); js_put(t_3519, W[272], get(E[1], W[926], &C[1875])); js_put(t_3519, W[273], get(E[1], W[926], &C[1876])); t_3519; }), js_objlit(nullptr, nullptr, 0), idx(LINES_3378, 0), idx(LINES_3378, 1), PAGE_3377 }));
}
static V w469(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b469(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* him, avatar-stage.js:29 */
static V b470(V *E, V g_3422, V x_3423, V y_3424, float k_3425, V p_3426) {
float e_3427 = ((float)(E_3376) * k_3425); (void)e_3427;
V on_3428 = js_mcall(E[0], W[303], M_none, 0, nullptr); (void)on_3428;
V has_3429 = js_mcall(E[0], W[315], M_none, 0, nullptr); (void)has_3429;
V q_3430 = ({ V t_3520 = js_objlit(nullptr, nullptr, 0); js_assign(t_3520, get(E[0], W[317], &C[1877])); js_assign(t_3520, p_3426); js_put(t_3520, W[272], get(E[1], W[926], &C[1878])); js_put(t_3520, W[273], get(E[1], W[926], &C[1879])); t_3520; }); (void)q_3430;
(void)js_mcall(g_3422, W[255], M_save, 0, nullptr);
(void)js_mcall(g_3422, W[324], M_translate, 2, Vs({ x_3423, js_add(y_3424, ({ auto t_3521 = get(p_3426, W[346], &C[1880]); tru(t_3521) ? t_3521 : N((float)(0)); })) }));
if (tru(get(p_3426, W[345], &C[1881]))) { (void)js_mcall(g_3422, W[325], M_rotate, 1, Vs({ get(p_3426, W[345], &C[1882]) })); }
if (tru(js_len(on_3428))) { (void)js_mcall(E[0], W[305], M_none, 10, Vs({ g_3422, N((float)(0)), N((float)(0)), N(e_3427), on_3428, idx(LINES_3378, 0), idx(LINES_3378, 1), PAGE_3377, has_3429, q_3430 })); }
(void)js_mcall(E[0], W[299], M_none, 9, Vs({ g_3422, N((float)(0)), N((float)(0)), N(e_3427), q_3430, has_3429, idx(LINES_3378, 0), idx(LINES_3378, 1), PAGE_3377 }));
(void)js_mcall(g_3422, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w470(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b470(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:34 */
static V b471(V *E, V dt_3431) {
(void)js_mcall(E[0], W[174], M_none, 3, Vs({ E[1], dt_3431, NUL_() }));
return UNDEF;
}
static V w471(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b471(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:34 */
static V b472(V *E, V g_3432, V r_3433, V eye_3434, V lx_3435, V ly_3436) {
(void)js_call(E[0], 6, Vs({ g_3432, N((float)(0)), N((float)(0)), eye_3434, lx_3435, ly_3436 }));
return UNDEF;
}
static V w472(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b472(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:35 */
static V b473(V *E, V g_3437) {
V on_3438 = js_mcall(E[0], W[303], M_none, 0, nullptr); (void)on_3438;
V has_3439 = js_mcall(E[0], W[315], M_none, 0, nullptr); (void)has_3439;
V a_3440 = js_mcall(E[0], W[212], M_none, 2, Vs({ has_3439, on_3438 })); (void)a_3440;
V b_3441 = js_mcall(E[0], W[306], M_none, 2, Vs({ has_3439, on_3438 })); (void)b_3441;
float k_3442 = mn(mn((float)(1), (((0.8f * (float)(R_3365)) / mx(num(a_3440), num(b_3441))) / (float)(E_3376))), (((1.5f * (float)(R_3365)) / num(js_add(a_3440, b_3441))) / (float)(E_3376))); (void)k_3442;
(void)js_call(E[1], 5, Vs({ g_3437, N((float)(0)), N(((((num(a_3440) - num(b_3441)) / (float)(2)) * (float)(E_3376)) * k_3442)), N(k_3442), js_objlit(KT[340], Vs({ idx(get(E[2], W[116], &C[1883]), 0), idx(get(E[2], W[116], &C[1884]), 1) }), 2) }));
return UNDEF;
}
static V w473(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b473(E, (n > 0 ? A[0] : UNDEF))); }
/* jonemo, avatar-stage.js:27 */
static V b468(V FACE_3411) {
V life_3412 = b464(); (void)life_3412;
V B_3413 = js_objlit(KT[339], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), N((float)(0)) }), 2); (void)B_3413;
V eyes_3414 = js_fn(w469, Vs({ FACE_3411, B_3413 }), 2); (void)eyes_3414;
V him_3415 = js_fn(w470, Vs({ FACE_3411, B_3413 }), 2); (void)him_3415;
return js_objlit(KT[341], Vs({ js_fn(w471, Vs({ life_3412, B_3413 }), 2), js_fn(w472, Vs({ eyes_3414 }), 1), js_fn(w473, Vs({ FACE_3411, him_3415, B_3413 }), 3), him_3415 }), 4);
return UNDEF;
}
static V w468(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b468((n > 0 ? A[0] : UNDEF))); }
/* head, avatar-stage.js:40 */
static V b475(V *E, V g_3447, V x_3448, V y_3449, V r_3450) {
(void)js_mcall(g_3447, W[255], M_save, 0, nullptr);
(void)js_mcall(g_3447, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_3447, W[254], M_arc, 5, Vs({ x_3448, y_3449, r_3450, N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3447, W[274], M_clip, 0, nullptr);
(void)js_mcall(V_3363, W[299], M_none, 4, Vs({ g_3447, E[0], js_mcall(V_3363, W[976], M_none, 5, Vs({ E[0], js_arr(Vs({ S(W[507]), N(1.22f) }), 2), r_3450, x_3448, y_3449 })), NUL_() }));
(void)js_mcall(g_3447, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w475(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b475(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:41 */
static V b476(V *E, V dt_3451) {
(void)js_mcall(E[0], W[174], M_none, 1, Vs({ dt_3451 }));
(void)js_mcall(E[1], W[174], M_none, 3, Vs({ E[0], dt_3451, E[2].o->v[0] }));
return UNDEF;
}
static V w476(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b476(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:41 */
static V b477(V *E, V g_3452, V r_3453, V eye_3454, V lx_3455, V ly_3456) {
bset(E[0].o, js_arr(Vs({ lx_3455, ly_3456 }), 2));
(void)js_call(E[1], 4, Vs({ g_3452, N((float)(0)), N((float)(0)), r_3453 }));
return UNDEF;
}
static V w477(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b477(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:41 */
static V b478(V *E, V g_3457, V x_3458, V y_3459, float k_3460, V p_3461) {
bset(E[0].o, js_arr(Vs({ get(p_3461, W[120], &C[1885]), get(p_3461, W[121], &C[1886]) }), 2));
(void)js_call(E[1], 4, Vs({ g_3457, x_3458, js_add(y_3459, ({ auto t_3522 = get(p_3461, W[346], &C[1887]); tru(t_3522) ? t_3522 : N((float)(0)); })), N((k_3460 * (float)(150))) }));
return UNDEF;
}
static V w478(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b478(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* other, avatar-stage.js:39 */
static V b474(V B_3443) {
V life_3444 = b464(); (void)life_3444;
Obj *at_3445 = box(NUL_());
V head_3446 = js_fn(w475, Vs({ B_3443 }), 1); (void)head_3446;
return js_objlit(KT[342], Vs({ js_fn(w476, Vs({ B_3443, life_3444, O(at_3445) }), 3), js_fn(w477, Vs({ O(at_3445), head_3446 }), 2), js_fn(w478, Vs({ O(at_3445), head_3446 }), 2) }), 3);
return UNDEF;
}
static V w474(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b474((n > 0 ? A[0] : UNDEF))); }
/* any, avatar-stage.js:6 */
static float b459(float n_3388) {
return floorf((js_random() * n_3388));
}
static V w459(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b459((n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-stage.js:8 */
static V b462(V *E) {
return js_objlit(KT[343], Vs({ E[0], b460(E[0]) }), 2);
}
static V w462(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b462(E)); }
/* a function, avatar-stage.js:8 */
static V b461(V *E) {
return js_objlit(KT[343], Vs({ rest_3369, js_fn(w462, Vs({ E[0] }), 1) }), 2);
}
static V w461(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b461(E)); }
/* again, avatar-stage.js:8 */
static V b460(V m_3389) {
return js_fn(w461, Vs({ m_3389 }), 1);
}
static V w460(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b460((n > 0 ? A[0] : UNDEF))); }
/* start, avatar-stage.js:9 */
static V b463(V B_3390, V m_3391) {
(void)js_mcall(B_3390, W[826], M_none, 2, Vs({ m_3391, ((tru(get(m_3391, W[698], &C[1895])) || tru(get(m_3391, W[711], &C[1896]))) ? NUL_() : b460(m_3391)) }));
return UNDEF;
}
static V w463(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b463((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-stage.js:23 */
static int b467(V av_3407) {
int n_3408 = 0; (void)n_3408;
int bit_3409 = 1; (void)bit_3409;
{ V l_3527 = BOXES_3373; if (l_3527.t != T_OBJ || l_3527.o->kind != K_ARR) js_bad("for of"); else for (int i_3528 = 0; i_3528 < l_3527.o->n; i_3528++) { V id_3410 = l_3527.o->v[i_3528]; (void)id_3410; { if ((!eq(get(idx(av_3407, id_3410), W[352], &C[1898]), js_mcall(P_3361, W[13], M_none, 2, Vs({ id_3410, ({ auto t_3530 = idx(NOTHING_3374, id_3410); tru(t_3530) ? t_3530 : S(W[369]); }) }))))) { n_3408 += bit_3409; }
bit_3409 *= 2; } } }
return n_3408;
return 0;
}
static V w467(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b467((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:48 */
static bool b479(V minute_3462, float second_3463) {
return (((eq(minute_3462, N((float)(59)))) && ((second_3463 >= (float)(46)))) || ((eq(minute_3462, N((float)(0)))) && ((second_3463 < (float)(7)))));
}
static V w479(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b479((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* soft, avatar-stage.js:51 */
static float b480(float t_3464) {
t_3464 = mx((float)(0), mn((float)(1), t_3464));
return ((t_3464 * t_3464) * ((float)(3) - ((float)(2) * t_3464)));
return 0;
}
static V w480(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b480((n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-stage.js:54 */
static V b484(V *E, V av_3492) {
bset(E[0].o, av_3492);
V l_3493 = b466(av_3492, get(E[1], W[192], &C[1901])); (void)l_3493;
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[825], M_none, 1, Vs({ get(l_3493, W[812], &C[1902]) })); } else { bset(E[2].o, js_mcall(Y_3362, W[863], M_none, 1, Vs({ get(l_3493, W[812], &C[1903]) }))); }
set(E[2].o->v[0], W[822], get(l_3493, W[822], &C[1904]), &C[1905]);
return UNDEF;
}
static V w484(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b484(E, (n > 0 ? A[0] : UNDEF))); }
/* next, avatar-stage.js:56 */
static V b486(V *E) {
float k_3495 = fmodf(num(E[0].o->v[0]), (float)(4)); (void)k_3495;
V l_3496 = (tru(k_3495) ? E[1].o->v[0] : E[2].o->v[0]); (void)l_3496;
(void)({ float t_3532 = num(E[0].o->v[0]); bset(E[0].o, val((t_3532 + 1))); t_3532; });
if (((k_3495 == (float)(3)))) { bset(E[3].o, val(1));
bset(E[4].o, val(0));
(void)js_mcall(E[5].o->v[0], W[826], M_none, 1, Vs({ idle_3368 }));
return UNDEF; }
bset(E[6].o, val((((k_3495 == (float)(1))) ? 6 : 8)));
(void)b463(E[5].o->v[0], (((k_3495 == (float)(1))) ? js_mcall(M_3364, W[796], M_none, 1, Vs({ S(W[748]) })) : idx(l_3496, b459(js_len(l_3496)))));
return UNDEF;
}
static V w486(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b486(E)); }
/* tell, avatar-stage.js:59 */
static V b487(V *E) {
(void)({ float t_3533 = num(E[0].o->v[0]); bset(E[0].o, val((t_3533 + 1))); t_3533; });
V near_3497 = js_call(HOUR_NEAR_3383, 2, Vs({ js_mcall(E[1], W[348], M_none, 0, nullptr), js_mcall(E[1], W[349], M_none, 0, nullptr) })); (void)near_3497;
float face_3498 = ((tru(near_3497) && tru(E[2].o->v[0])) ? (float)(4) : mn((((num(get(E[1], W[988], &C[1906])) > (float)(5))) ? fmodf(num(E[0].o->v[0]), (float)(5)) : (num(get(E[1], W[988], &C[1907])) - (float)(1))), (float)((tru(E[2].o->v[0]) ? 4 : 3)))); (void)face_3498;
bset(E[3].o, js_mcall(js_global("window"), W[351], M_none, 1, Vs({ js_objlit(KT[346], Vs({ N(face_3498), get(E[1], W[331], &C[1908]), get(E[1], W[332], &C[1909]), get(E[1], W[191], &C[1910]), get(E[1], W[347], &C[1911]), get(E[1], W[348], &C[1912]), get(E[1], W[349], &C[1913]), E[2].o->v[0] }), 8) })));
bset(E[4].o, val(0));
bset(E[5].o, val((face_3498 == (float)(4))));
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
static bool b482(V m_3490) {
return ((eq(get(m_3490, W[696], &C[1915]), S(W[695]))) && (!eq(get(m_3490, W[356], &C[1916]), S(W[748]))));
}
static V w482(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b482((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:53 */
static bool b483(V m_3491) {
return (eq(get(m_3491, W[696], &C[1918]), S(W[722])));
}
static V w483(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b483((n > 0 ? A[0] : UNDEF))); }
/* him, avatar-stage.js:55 */
static V b485(V *E, V g_3494) {
(void)js_mcall(g_3494, W[255], M_save, 0, nullptr);
(void)js_mcall(g_3494, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_3494, W[254], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(HEAD_3384), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3494, W[274], M_clip, 0, nullptr);
(void)js_mcall(V_3363, W[299], M_none, 4, Vs({ g_3494, E[0].o->v[0], js_mcall(V_3363, W[976], M_none, 5, Vs({ E[0].o->v[0], VIEW_3385, N(HEAD_3384), N((float)(0)), N((float)(0)) })), NUL_() }));
(void)js_mcall(g_3494, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w485(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b485(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:68 */
static V b489(V *E, V dt_3499) {
dt_3499 = val(mn(0.05f, num(dt_3499)));
if ((tru(E[0]))) { bset(E[1].o, js_add(E[1].o->v[0], dt_3499));
bset(E[2].o, val(mn((float)(1), num(js_add(E[2].o->v[0], (num(dt_3499) / OPENS_S_3382))))));
if (((num(E[2].o->v[0]) >= (float)(1)))) { bset(E[3].o, NUL_()); }
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[174], M_none, 1, Vs({ dt_3499 })); }
if (!tru(E[5].o->v[0])) { return UNDEF; }
V hour_3502 = js_call(HOUR_NEAR_3383, 2, Vs({ js_mcall(E[6], W[348], M_none, 0, nullptr), js_mcall(E[6], W[349], M_none, 0, nullptr) })); (void)hour_3502;
if ((!tru(E[3].o->v[0]) && tru((tru(hour_3502) ? ({ auto t_3534 = E[4].o->v[0]; tru(t_3534) ? B((!tru(E[7].o->v[0]))) : t_3534; }) : ({ auto t_3535 = B((num(E[1].o->v[0]) > (float)(FACE_S_3381))); tru(t_3535) ? ({ auto t_3536 = B((num(get(E[6], W[988], &C[1930])) > (float)(5))); tru(t_3536) ? t_3536 : ({ auto t_3537 = E[7].o->v[0]; tru(t_3537) ? B(!eq(get(E[6], W[988], &C[1931]), N((float)(5)))) : t_3537; }); }) : t_3535; }))))) { (void)js_call(E[8].o->v[0], 0, nullptr); }
(void)js_mcall(E[5].o->v[0], W[174], M_none, 1, Vs({ dt_3499 }));
if (tru(E[3].o->v[0])) { (void)js_mcall(E[3].o->v[0], W[174], M_none, 1, Vs({ dt_3499 })); }
return UNDEF; }
if ((eq(E[9].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[6], W[990], &C[1932]), W[174], M_none, 1, Vs({ dt_3499 }));
float n_3503 = mn((float)(1), (num(dt_3499) * (float)(12))); (void)n_3503;
V was_3504 = ({ auto t_3538 = get(E[10].o->v[0], W[116], &C[1933]); tru(t_3538) ? t_3538 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3504;
set(E[10].o->v[0], W[116], js_arr(Vs({ js_call(mix_3366, 3, Vs({ idx(was_3504, 0), js_mcall(get(E[6], W[990], &C[1934]), W[828], M_none, 0, nullptr), N(n_3503) })), js_call(mix_3366, 3, Vs({ idx(was_3504, 1), js_mcall(get(E[6], W[990], &C[1935]), W[340], M_none, 0, nullptr), N(n_3503) })) }), 2), &C[1936]);
set(E[10].o->v[0], W[926], val((((num(js_mcall(get(E[6], W[990], &C[1937]), W[991], M_none, 0, nullptr)) < 0.24f)) ? 1 : 0)), &C[1938]);
if (!tru(js_mcall(get(E[6], W[990], &C[1939]), W[296], M_none, 0, nullptr))) { bset(E[9].o, val(3));
bset(E[11].o, val(0)); }
return UNDEF; }
if (tru(E[9].o->v[0])) { bset(E[11].o, js_add(E[11].o->v[0], dt_3499));
float p_3505 = b480((num(E[11].o->v[0]) / TRIP_S_3386)); (void)p_3505;
bset(E[12].o, val(((eq(E[9].o->v[0], N((float)(1)))) ? p_3505 : ((float)(1) - p_3505))));
if (((num(E[11].o->v[0]) > (TRIP_S_3386 + 0.3f)))) { if ((eq(E[9].o->v[0], N((float)(1))))) { bset(E[9].o, val(2));
set(E[10].o->v[0], W[926], val(0), &C[1940]);
(void)js_mcall(get(E[6], W[990], &C[1941]), W[224], M_none, 1, Vs({ E[13] }));
return UNDEF; }
bset(E[9].o, val(0));
bset(E[14].o, val(0.5f)); } } else { bset(E[14].o, val((num(E[14].o->v[0]) - num(dt_3499))));
if (((num(E[14].o->v[0]) < (float)(0)))) { (void)js_call(E[15].o->v[0], 0, nullptr); } }
(void)js_mcall(E[10].o->v[0], W[174], M_none, 1, Vs({ dt_3499 }));
(void)js_mcall(E[16], W[174], M_none, 3, Vs({ E[10].o->v[0], dt_3499, NUL_() }));
V to_3500 = ((eq(E[9].o->v[0], N((float)(1)))) ? js_mcall(V_3363, W[976], M_none, 5, Vs({ E[10].o->v[0], VIEW_3385, N(HEAD_3384), N((float)(R_3365)), N((float)(R_3365)) })) : js_mcall(V_3363, W[976], M_none, 6, Vs({ E[10].o->v[0], js_arr(Vs({ S(W[501]) }), 1), N((0.86f * (float)(R_3365))), N((float)(R_3365)), N((0.95f * (float)(R_3365))), N((float)(1)) }))); (void)to_3500;
float k_3501 = mn((float)(1), (num(dt_3499) * (float)(5))); (void)k_3501;
if (!tru(E[17].o->v[0])) { bset(E[17].o, ({ V t_3539 = js_objlit(nullptr, nullptr, 0); js_assign(t_3539, to_3500); t_3539; })); } else { set(E[17].o->v[0], W[970], js_call(mix_3366, 3, Vs({ get(E[17].o->v[0], W[970], &C[1942]), get(to_3500, W[970], &C[1943]), N(k_3501) })), &C[1944]);
set(E[17].o->v[0], W[216], js_call(mix_3366, 3, Vs({ get(E[17].o->v[0], W[216], &C[1945]), get(to_3500, W[216], &C[1946]), N(k_3501) })), &C[1947]);
set(E[17].o->v[0], W[92], js_call(mix_3366, 3, Vs({ get(E[17].o->v[0], W[92], &C[1948]), get(to_3500, W[92], &C[1949]), N(k_3501) })), &C[1950]); }
return UNDEF;
}
static V w489(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b489(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:79 */
static V b490(V *E, V parts_3506) {
if ((eq(get(E[0], W[192], &C[1951]), parts_3506))) { return UNDEF; }
set(E[0], W[192], parts_3506, &C[1952]);
if (tru(E[1].o->v[0])) { (void)js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] })); }
return UNDEF;
}
static V w490(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b490(E, (n > 0 ? A[0] : UNDEF))); }
/* it, avatar-stage.js:81 */
static V b492(V *E, V f_3512) {
(void)js_mcall(E[0], W[255], M_save, 0, nullptr);
(void)js_mcall(E[0], W[324], M_translate, 2, Vs({ js_add((float)(R_3365), E[1]), js_add((float)(R_3365), E[2]) }));
(void)js_mcall(E[0], W[326], M_scale, 2, Vs({ E[3], E[3] }));
(void)js_call(f_3512, 0, nullptr);
(void)js_mcall(E[0], W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w492(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b492(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:82 */
static V b493(V *E) {
if ((eq(E[0].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[1], W[990], &C[1955]), W[350], M_none, 2, Vs({ E[2], E[3] })); } else { if (((num(E[4].o->v[0]) > (float)(0)))) { (void)js_mcall(E[2], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2], W[254], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), js_call(mix_3366, 3, Vs({ N((1.5f * (float)(R_3365))), N(HEAD_3384), E[4].o->v[0] })), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2], W[274], M_clip, 0, nullptr); }
(void)js_mcall(E[2], W[324], M_translate, 2, Vs({ N((float)((-R_3365))), N((float)((-R_3365))) }));
(void)js_mcall(V_3363, W[299], M_none, 4, Vs({ E[2], E[5].o->v[0], E[6].o->v[0], NUL_() })); }
return UNDEF;
}
static V w493(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b493(E)); }
/* a function, avatar-stage.js:83 */
static V b494(V *E) {
return js_mcall(E[0].o->v[0], W[350], M_none, 1, Vs({ E[1] }));
}
static V w494(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b494(E)); }
/* a function, avatar-stage.js:83 */
static V b495(V *E) {
return js_mcall(E[0].o->v[0], W[350], M_none, 1, Vs({ E[1] }));
}
static V w495(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b495(E)); }
/* a function, avatar-stage.js:83 */
static V b496(V *E) {
return js_mcall(E[0].o->v[0], W[982], M_none, 1, Vs({ E[1] }));
}
static V w496(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b496(E)); }
/* a function, avatar-stage.js:80 */
static V b491(V *E, V g_3507, V x_3508, V y_3509, V k_3510) {
(void)js_mcall(g_3507, W[255], M_save, 0, nullptr);
(void)js_mcall(g_3507, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_3507, W[254], M_arc, 5, Vs({ N((float)(R_3365)), N((float)(R_3365)), N((float)(R_3365)), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3507, W[274], M_clip, 0, nullptr);
set(g_3507, W[260], ((tru(E[0])) ? PAGE_3377 : get(V_3363, W[980], &C[1953])), &C[1954]);
(void)js_mcall(g_3507, W[276], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3365))), N((float)((2 * R_3365))) }));
V it_3511 = js_fn(w492, Vs({ g_3507, x_3508, y_3509, k_3510 }), 4); (void)it_3511;
if (!(tru(E[0]))) { if (tru(E[1].o->v[0])) { (void)js_call(it_3511, 1, Vs({ js_fn(w493, Vs({ O(E[2].o), E[3], g_3507, E[4], O(E[5].o), O(E[6].o), O(E[1].o) }), 7) })); }
(void)js_mcall(g_3507, W[264], M_restore, 0, nullptr);
return UNDEF; }
if (tru(E[7].o->v[0])) { (void)js_call(it_3511, 1, Vs({ js_fn(w494, Vs({ O(E[7].o), g_3507 }), 2) }));
(void)js_mcall(g_3507, W[252], M_beginPath, 0, nullptr);
(void)js_mcall(g_3507, W[254], M_arc, 5, Vs({ N((float)(R_3365)), N((float)(R_3365)), N(mx((float)(1), ((((float)(R_3365) * num(E[8].o->v[0])) * num(E[8].o->v[0])) * ((float)(3) - ((float)(2) * num(E[8].o->v[0])))))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3507, W[274], M_clip, 0, nullptr);
set(g_3507, W[260], PAGE_3377, &C[1956]);
(void)js_mcall(g_3507, W[276], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3365))), N((float)((2 * R_3365))) })); }
if (tru(E[9].o->v[0])) { (void)js_call(it_3511, 1, Vs({ js_fn(w495, Vs({ O(E[9].o), g_3507 }), 2) })); } else { if (tru(E[10].o->v[0])) { (void)js_call(it_3511, 1, Vs({ js_fn(w496, Vs({ O(E[10].o), g_3507 }), 2) })); } }
if (tru(get(E[3], W[992], &C[1957]))) { (void)js_mcall(E[3], W[992], M_none, 1, Vs({ g_3507 })); }
(void)js_mcall(g_3507, W[264], M_restore, 0, nullptr);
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
(void)js_mcall(get(E[0], W[990], &C[1958]), W[993], M_none, 0, nullptr);
return UNDEF;
}
static V w498(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b498(E)); }
/* a function, avatar-stage.js:52 */
static V b481(V opt_3465) {
Obj *B_3466 = box(UNDEF); Obj *turn_3468 = box(UNDEF); Obj *left_3469 = box(UNDEF); Obj *clock_3470 = box(UNDEF); Obj *stands_3471 = box(UNDEF); Obj *held_3472 = box(UNDEF); Obj *was_3473 = box(UNDEF); Obj *over_3474 = box(UNDEF); Obj *juggled_3475 = box(UNDEF); Obj *no_3476 = box(UNDEF); Obj *trip_3477 = box(UNDEF); Obj *tt_3478 = box(UNDEF); Obj *DANCES_3481 = box(UNDEF); Obj *JUMPS_3482 = box(UNDEF); Obj *whole_3483 = box(UNDEF); Obj *put_3484 = box(UNDEF); Obj *next_3486 = box(UNDEF); Obj *tell_3487 = box(UNDEF); Obj *change_3488 = box(UNDEF); bset(put_3484, js_fn(w484, Vs({ O(whole_3483), opt_3465, O(B_3466) }), 3)); bset(next_3486, js_fn(w486, Vs({ O(turn_3468), O(JUMPS_3482), O(DANCES_3481), O(trip_3477), O(tt_3478), O(B_3466), O(left_3469) }), 7)); bset(tell_3487, js_fn(w487, Vs({ O(no_3476), opt_3465, O(stands_3471), O(clock_3470), O(held_3472), O(juggled_3475) }), 6)); bset(change_3488, js_fn(w488, Vs({ O(was_3473), O(clock_3470), O(tell_3487), O(over_3474) }), 4)); bset(B_3466, NUL_());
Obj *cam_3467 = box(NUL_());
bset(turn_3468, val(0));
bset(left_3469, val(1.2f));
bset(clock_3470, NUL_());
bset(stands_3471, NUL_());
bset(held_3472, val(0));
bset(was_3473, NUL_());
bset(over_3474, val(1));
bset(juggled_3475, val(false));
bset(no_3476, val(b459((float)(5))));
bset(trip_3477, val(0));
bset(tt_3478, val(0));
Obj *close_3479 = box(val(0));
V life_3480 = b464(); (void)life_3480;
bset(DANCES_3481, js_mcall(get(M_3364, W[795], &C[1914]), W[297], M_filter, 1, Vs({ js_fn(w482, nullptr, 0) })));
bset(JUMPS_3482, js_mcall(get(M_3364, W[795], &C[1917]), W[297], M_filter, 1, Vs({ js_fn(w483, nullptr, 0) })));
bset(whole_3483, NUL_());

V him_3485 = js_fn(w485, Vs({ O(B_3466) }), 1); (void)him_3485;



if (((num(get(opt_3465, W[42], &C[1919])) > (float)(0)))) { (void)js_call(put_3484->v[0], 1, Vs({ ((eq(get(opt_3465, W[42], &C[1920]), N((float)(2)))) ? js_mcall(P_3361, W[46], M_none, 1, Vs({ N(((float)(1) + b459((float)(999999)))) })) : get(opt_3465, W[54], &C[1921])) }));
(void)js_mcall(B_3466->v[0], W[826], M_none, 1, Vs({ idle_3368 }));
(void)js_mcall(B_3466->v[0], W[174], M_none, 1, Vs({ N(0.05f) })); }
if ((((num(get(opt_3465, W[42], &C[1922])) >= (float)(0))) && (tru(get(opt_3465, W[988], &C[1923])) || !tru(get(opt_3465, W[42], &C[1924]))))) { bset(stands_3471, (tru(get(opt_3465, W[42], &C[1925])) ? b474(B_3466->v[0]) : b468(get(opt_3465, W[989], &C[1926])))); }
if (tru(get(opt_3465, W[988], &C[1927]))) { (void)js_call(tell_3487->v[0], 0, nullptr); }
bool dark_3489 = (((num(get(opt_3465, W[42], &C[1928])) <= (float)(0))) || !!tru(get(opt_3465, W[988], &C[1929]))); (void)dark_3489;
return js_objlit(KT[347], Vs({ js_fn(w489, Vs({ val(dark_3489), O(held_3472), O(over_3474), O(was_3473), O(stands_3471), O(clock_3470), opt_3465, O(juggled_3475), O(change_3488), O(trip_3477), O(B_3466), O(tt_3478), O(close_3479), him_3485, O(left_3469), O(next_3486), life_3480, O(cam_3467) }), 18), js_fn(w490, Vs({ opt_3465, O(B_3466), O(put_3484), O(whole_3483) }), 4), js_fn(w491, Vs({ val(dark_3489), O(cam_3467), O(trip_3477), opt_3465, him_3485, O(close_3479), O(B_3466), O(was_3473), O(over_3474), O(clock_3470), O(stands_3471) }), 11), js_fn(w497, Vs({ val(dark_3489) }), 1), js_fn(w498, Vs({ opt_3465 }), 1) }), 5);
return UNDEF;
}
static V w481(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b481((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-stage.js */
static void s499(void) {
alive_3372 = js_fn(w464, nullptr, 0); less_3375 = js_fn(w466, nullptr, 0); jonemo_3379 = js_fn(w468, nullptr, 0); other_3380 = js_fn(w474, nullptr, 0); 
P_3361 = get(js_global("window"), W[685], &C[1888]);
Y_3362 = get(js_global("window"), W[876], &C[1889]);
V_3363 = get(js_global("window"), W[669], &C[1890]);
M_3364 = get(js_global("window"), W[799], &C[1891]);
R_3365 = 180;
V t_3523 = Y_3362; mix_3366 = get(t_3523, W[872], &C[1892]);
any_3367 = js_fn(w459, nullptr, 0);
idle_3368 = js_mcall(M_3364, W[796], M_none, 1, Vs({ S(W[701]) }));
rest_3369 = ({ V t_3525 = js_objlit(nullptr, nullptr, 0); js_assign(t_3525, idle_3368); js_put(t_3525, W[698], N((float)(0))); js_put(t_3525, W[697], js_arr(Vs({ idx(get(idle_3368, W[697], &C[1893]), 0), ({ V t_3526 = js_objlit(nullptr, nullptr, 0); js_assign(t_3526, idx(get(idle_3368, W[697], &C[1894]), 1)); js_put(t_3526, W[249], N(0.5f)); t_3526; }) }), 2)); t_3525; });
again_3370 = js_fn(w460, nullptr, 0);
start_3371 = js_fn(w463, nullptr, 0);

set(js_global("window"), W[985], js_objlit(KT[344], Vs({ start_3371, alive_3372 }), 2), &C[1897]);
BOXES_3373 = js_arr(Vs({ S(W[172]), S(W[364]), S(W[91]), S(W[90]), S(W[368]), S(W[384]), S(W[173]), S(W[370]), S(W[371]), S(W[171]), S(W[375]), S(W[197]), S(W[387]), S(W[379]), S(W[382]), S(W[386]) }), 16);
NOTHING_3374 = js_objlit(KT[345], Vs({ S(W[417]), S(W[653]) }), 2);

set(js_global("window"), W[986], js_fn(w467, nullptr, 0), &C[1899]);
E_3376 = 30;
PAGE_3377 = S(W[327]);
LINES_3378 = js_arr(Vs({ S(W[328]), PAGE_3377 }), 2);


FACE_S_3381 = 60;
OPENS_S_3382 = 0.7f;
HOUR_NEAR_3383 = ({ auto t_3531 = js_fn(w479, nullptr, 0); set(js_global("window"), W[987], t_3531, &C[1900]); t_3531; });
HEAD_3384 = (0.8f * (float)(R_3365));
VIEW_3385 = js_arr(Vs({ S(W[507]), N(1.25f) }), 2);
TRIP_S_3386 = 1.4f;
soft_3387 = js_fn(w480, nullptr, 0);
set(js_global("window"), W[994], js_fn(w481, nullptr, 0), &C[1959]);

}
/* beside, avatar-round.js:17 */
static V b511(V *E, V way_3631) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1960]), S(W[42])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[812], &C[1961])); }
return (((num(js_add(E[1].o->v[0], way_3631)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_3631) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1962]), S(W[45])))) { return get(E[3].o->v[0], W[812], &C[1963]); }
float n_3632 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[357], &C[1964])); (void)n_3632;
return js_mcall(E[6].o->v[0], W[681], M_none, 4, Vs({ get(E[3].o->v[0], W[812], &C[1965]), get(js_call(E[5].o->v[0], 0, nullptr), W[356], &C[1966]), S(W[25]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[812], &C[1967]), get(js_call(E[5].o->v[0], 0, nullptr), W[356], &C[1968])), W[352], &C[1969]), way_3631), n_3632)), n_3632)) }));
return UNDEF;
}
static V w511(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b511(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b512(V *E, V av_3633) {
(void)js_mcall(E[0].o->v[0], W[825], M_none, 1, Vs({ av_3633 }));
return UNDEF;
}
static V w512(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b512(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b513(V *E, V way_3634) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1970]), S(W[45])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_3634) }));
return UNDEF; }
V av_3635 = js_call(E[3].o->v[0], 1, Vs({ way_3634 })); (void)av_3635;
if (!tru(av_3635)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1971]), S(W[42])))) { bset(E[4].o, js_add(E[4].o->v[0], way_3634)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_3635 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w513(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b513(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b514(V *E, V i_3636) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_3636 })));
V m_3637 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_3637;
(void)js_call(E[3].o->v[0], 1, Vs({ m_3637 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w514(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b514(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b516(V *E, V i_3639, V a_3640) {
V was_3641 = get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1972]); (void)was_3641;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_3639, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_3640) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[49], &C[1973]), W[292], M_includes, 1, Vs({ a_3640 })))) ? a_3640 : S(W[25])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, NUL_());
bset(E[8].o, NUL_());
bset(E[9].o, val(0));
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1974]), S(W[45])))) { if ((!eq(was_3641, S(W[45])))) { (void)js_call(E[10].o->v[0], 1, Vs({ js_call(E[11].o->v[0], 1, Vs({ E[12].o->v[0] })) })); } } else { if ((eq(was_3641, S(W[45])))) { (void)js_mcall(E[13].o->v[0], W[826], M_none, 1, Vs({ E[14].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[1975]), S(W[42])))) { bset(E[15].o, js_arr(Vs({ get(E[13].o->v[0], W[812], &C[1976]) }), 1));
bset(E[16].o, val(0)); }
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w516(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b516(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b518(V p_3643) {
return (eq(get(p_3643, W[356], &C[1978]), S(W[242])));
}
static V w518(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b518((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b519(V *E) {
return js_objlit(KT[348], Vs({ E[0].o->v[0] }), 1);
}
static V w519(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b519(E)); }
/* anyone, avatar-round.js:31 */
static V b517(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_3642 = js_mcall(E[1].o->v[0], W[46], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_3642;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[671], &C[1977]), W[995], M_findIndex, 1, Vs({ js_fn(w518, nullptr, 0) }))));
bset(E[3].o, S(W[25]));
bset(E[4].o, E[2].o->v[0]);
bset(E[5].o, val(0));
bset(E[6].o, NUL_());
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_3642 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_3642 }));
bset(E[11].o, get(E[12].o->v[0], W[85], &C[1979]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[826], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[796], M_none, 1, Vs({ S(W[119]) })), js_fn(w519, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w517(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b517(E)); }
/* to, avatar-round.js:37 */
static V b520(V *E, V i_3644) {
bset(E[0].o, js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(i_3644))), N((float)(0)), E[2].o->v[0] })));
return UNDEF;
}
static V w520(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b520(E, (n > 0 ? A[0] : UNDEF))); }
/* roll, avatar-round.js:38 */
static V b521(V *E, V p_3645) {
bset(E[0].o, p_3645);
V i_3646 = js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(p_3645))), N((float)(0)), E[2].o->v[0] })); (void)i_3646;
if ((!eq(i_3646, E[3].o->v[0]))) { (void)js_call(E[4].o->v[0], 1, Vs({ i_3646 })); }
return UNDEF;
}
static V w521(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b521(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:39 */
static float b523(V *E, V s_3648) {
return (num(get(js_mcall(E[0].o->v[0], W[282], M_measureText, 1, Vs({ get(s_3648, W[503], &C[1982]) })), W[283], &C[1983])) / num(E[1]));
}
static V w523(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b523(E, (n > 0 ? A[0] : UNDEF))); }
/* widths, avatar-round.js:39 */
static V b522(V *E) {
float px_3647 = (num(get(E[0].o->v[0], W[58], &C[1980])) * num(E[1].o->v[0])); (void)px_3647;
set(E[2].o->v[0], W[281], js_add(js_add(js_add(S(W[996]), px_3647), S(W[997])), E[3].o->v[0]), &C[1981]);
bset(E[4].o, js_mcall(E[5].o->v[0], W[293], M_map, 1, Vs({ js_fn(w523, Vs({ O(E[2].o), val(px_3647) }), 2) })));
return UNDEF;
}
static V w522(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b522(E)); }
/* settle, avatar-round.js:46 */
static V b531(V *E) {
if (tru(E[0].o->v[0])) { V w_3651 = get(E[0].o->v[0], W[831], &C[1984]); (void)w_3651;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_3651)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_3651 })); } }
return UNDEF;
}
static V w531(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b531(E)); }
/* press, avatar-round.js:47 */
static V b532(V *E, V p_3652) {
V from_3653 = ((eq(E[0].o->v[0], NUL_())) ? E[1].o->v[0] : E[0].o->v[0]); (void)from_3653;
(void)js_call(E[2].o->v[0], 0, nullptr);
bset(E[3].o, val(0));
bset(E[0].o, NUL_());
bset(E[4].o, js_objlit(KT[349], Vs({ p_3652, p_3652, E[5].o->v[0], E[6].o->v[0], from_3653, NUL_(), js_arr(Vs({ ({ V t_3801 = js_arr(nullptr, 0); js_push(t_3801, E[5].o->v[0]); js_push_all(t_3801, p_3652); t_3801; }) }), 1), (((tru(js_call(E[7].o->v[0], 0, nullptr)) && (!eq(E[8].o->v[0], S(W[25])))) && !tru(js_call(E[9].o->v[0], 0, nullptr))) ? idx(idx(get(E[10].o->v[0], W[812], &C[1985]), get(js_call(E[11].o->v[0], 0, nullptr), W[356], &C[1986])), E[8].o->v[0]) : N((float)(0))), ((tru(js_call(E[7].o->v[0], 0, nullptr)) && tru(js_call(E[9].o->v[0], 0, nullptr))) ? idx(idx(get(E[10].o->v[0], W[812], &C[1987]), get(js_call(E[11].o->v[0], 0, nullptr), W[356], &C[1988])), js_call(E[12].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 10));
(void)js_call(E[13].o->v[0], 1, Vs({ p_3652 }));
return UNDEF;
}
static V w532(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b532(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:48 */
static V b533(V *E, V p_3654) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_3654 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_3655 = E[1].o->v[0]; (void)d_3655;
float dx_3656 = (num(idx(p_3654, 0)) - num(idx(get(d_3655, W[700], &C[1989]), 0))); (void)dx_3656;
float dy_3657 = (num(idx(p_3654, 1)) - num(idx(get(d_3655, W[700], &C[1990]), 1))); (void)dy_3657;
set(d_3655, W[998], p_3654, &C[1991]);
(void)js_mcall(get(d_3655, W[1001], &C[1992]), W[266], M_push, 1, Vs({ ({ V t_3802 = js_arr(nullptr, 0); js_push(t_3802, E[2].o->v[0]); js_push_all(t_3802, p_3654); t_3802; }) }));
if (((js_len(get(d_3655, W[1001], &C[1993])) > (float)(6)))) { (void)js_mcall(get(d_3655, W[1001], &C[1994]), W[1004], M_shift, 0, nullptr); }
if (tru(get(d_3655, W[814], &C[1995]))) { (void)js_mcall(E[3].o->v[0], W[838], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_3654 })) }));
return UNDEF; }
if (!tru(get(d_3655, W[1000], &C[1996]))) { if (((hyp(dx_3656, dy_3657) < (float)(9)))) { return UNDEF; }
set(d_3655, W[1000], (((fabsf(dx_3656) > fabsf(dy_3657))) ? S(W[216]) : S(W[92])), &C[1997]);
if (((eq(get(d_3655, W[1000], &C[1998]), S(W[92]))) && (!eq(E[5].o->v[0], get(d_3655, W[5], &C[1999]))))) { (void)js_call(E[6].o->v[0], 1, Vs({ get(d_3655, W[5], &C[2000]) })); } }
if ((eq(get(d_3655, W[1000], &C[2001]), S(W[216])))) { V u_3658 = js_call(E[7].o->v[0], 3, Vs({ N((dx_3656 / (((float)(2) * num(E[8].o->v[0])) * num(E[9].o->v[0])))), N((float)((-1))), N((float)(1)) })); (void)u_3658;
float n_3659 = ((num(get(d_3655, W[5], &C[2002])) - num(u_3658)) + ((num(get(d_3655, W[999], &C[2003])) - num(get(d_3655, W[5], &C[2004]))) * ((float)(1) - fabsf(num(u_3658))))); (void)n_3659;
(void)js_call(E[6].o->v[0], 1, Vs({ (((n_3659 < (float)(0))) ? N((n_3659 * 0.3f)) : (((n_3659 > num(E[10].o->v[0]))) ? js_add(E[10].o->v[0], ((n_3659 - num(E[10].o->v[0])) * 0.3f)) : N(n_3659))) }));
return UNDEF; }
{ if ((eq(E[11].o->v[0], S(W[25])))) { int w_3660 = (((dy_3657 < (float)(0))) ? 1 : (-1)); (void)w_3660;
V ok_3661 = js_call(E[12].o->v[0], 1, Vs({ N((float)(w_3660)) })); (void)ok_3661;
bset(E[13].o, val((tru(ok_3661) ? dy_3657 : (dy_3657 * 0.25f))));
if (((((!eq(get(js_call(E[14].o->v[0], 0, nullptr), W[356], &C[2005]), S(W[45]))) && tru(ok_3661)) && !tru(js_call(E[15].o->v[0], 0, nullptr))) && (!tru(E[16].o->v[0]) || (!eq(get(E[16].o->v[0], W[98], &C[2006]), N((float)(w_3660))))))) { bset(E[16].o, js_objlit(KT[350], Vs({ N((float)(w_3660)), js_mcall(E[17].o->v[0], W[864], M_none, 2, Vs({ E[3].o->v[0], ok_3661 })) }), 2)); }
if (((tru(js_call(E[15].o->v[0], 0, nullptr)) && tru(ok_3661)) && (!tru(E[16].o->v[0]) || (!eq(get(E[16].o->v[0], W[98], &C[2007]), N((float)(w_3660))))))) { bset(E[16].o, js_objlit(KT[350], Vs({ N((float)(w_3660)), js_mcall(E[17].o->v[0], W[864], M_none, 2, Vs({ E[3].o->v[0], ok_3661 })) }), 2)); }
if (!tru(ok_3661)) { bset(E[16].o, NUL_()); } } else { if (tru(js_call(E[18].o->v[0], 0, nullptr))) { float n_3662 = js_len(js_call(E[19].o->v[0], 0, nullptr)); (void)n_3662;
V f_3663 = js_call(E[7].o->v[0], 3, Vs({ N((num(get(d_3655, W[1003], &C[2008])) - (dy_3657 / num(E[20].o->v[0])))), N((float)(0)), N((n_3662 - (float)(1))) })); (void)f_3663;
float i_3664 = rnd(num(f_3663)); (void)i_3664;
bset(E[21].o, val((num(f_3663) - i_3664)));
if ((!eq(N(i_3664), idx(idx(get(E[3].o->v[0], W[812], &C[2009]), get(js_call(E[22].o->v[0], 0, nullptr), W[356], &C[2010])), js_call(E[23].o->v[0], 0, nullptr))))) { (void)js_call(E[24].o->v[0], 1, Vs({ js_mcall(E[25].o->v[0], W[681], M_none, 4, Vs({ get(E[3].o->v[0], W[812], &C[2011]), get(js_call(E[22].o->v[0], 0, nullptr), W[356], &C[2012]), E[11].o->v[0], N(i_3664) })) }));
(void)js_call(E[26].o->v[0], 0, nullptr); } } else { V v_3665 = js_call(E[7].o->v[0], 1, Vs({ N((num(get(d_3655, W[1002], &C[2013])) - (dy_3657 / num(E[27].o->v[0])))) })); (void)v_3665;
(void)js_call(E[24].o->v[0], 1, Vs({ js_mcall(E[25].o->v[0], W[681], M_none, 4, Vs({ get(E[3].o->v[0], W[812], &C[2014]), get(js_call(E[22].o->v[0], 0, nullptr), W[356], &C[2015]), E[11].o->v[0], N((rnd((num(v_3665) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[26].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w533(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b533(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:56 */
static V b534(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
if ((eq(get(js_call(E[1].o->v[0], 0, nullptr), W[356], &C[2016]), S(W[45])))) { bset(E[2].o, val(0)); }
V d_3666 = E[0].o->v[0]; (void)d_3666;
V p_3667 = get(d_3666, W[998], &C[2017]); (void)p_3667;
V a_3668 = idx(get(d_3666, W[1001], &C[2018]), 0); (void)a_3668;
V z_3669 = idx(get(d_3666, W[1001], &C[2019]), (js_len(get(d_3666, W[1001], &C[2020])) - (float)(1))); (void)z_3669;
float dt_3670 = mx((float)(16), (num(idx(z_3669, 0)) - num(idx(a_3668, 0)))); (void)dt_3670;
float vx_3671 = ((num(idx(z_3669, 1)) - num(idx(a_3668, 1))) / dt_3670); (void)vx_3671;
float vy_3672 = ((num(idx(z_3669, 2)) - num(idx(a_3668, 2))) / dt_3670); (void)vy_3672;
float dx_3673 = (num(idx(p_3667, 0)) - num(idx(get(d_3666, W[700], &C[2021]), 0))); (void)dx_3673;
float dy_3674 = (num(idx(p_3667, 1)) - num(idx(get(d_3666, W[700], &C[2022]), 1))); (void)dy_3674;
bset(E[0].o, NUL_());
if (tru(get(d_3666, W[814], &C[2023]))) { { V l_3803 = get(E[3].o->v[0], W[340], &C[2024]); if (l_3803.t != T_OBJ || l_3803.o->kind != K_ARR) js_bad("for of"); else for (int i_3804 = 0; i_3804 < l_3803.o->n; i_3804++) { V v_3677 = l_3803.o->v[i_3804]; (void)v_3677; { ({ V t_3806 = v_3677; auto t_3807 = 0; auto t_3808 = js_add(idx(t_3806, t_3807), (num(js_call(E[4].o->v[0], 3, Vs({ N(((vx_3671 * (float)(1000)) / num(get(E[5].o->v[0], W[970], &C[2025])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_3806, t_3807, t_3808); (void)0; });
({ V t_3809 = v_3677; auto t_3810 = 1; auto t_3811 = js_add(idx(t_3809, t_3810), (num(js_call(E[4].o->v[0], 3, Vs({ N((((-vy_3672) * (float)(1000)) / num(get(E[5].o->v[0], W[970], &C[2026])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_3809, t_3810, t_3811); (void)0; }); } } }
(void)js_mcall(E[3].o->v[0], W[839], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_3666, W[1000], &C[2027]))) { if ((!eq(E[6].o->v[0], get(d_3666, W[5], &C[2028])))) { bset(E[7].o, get(d_3666, W[5], &C[2029])); }
return js_call(E[8].o->v[0], 1, Vs({ p_3667 })); }
if ((eq(get(d_3666, W[1000], &C[2030]), S(W[216])))) { bool yes_3678 = ((((fabsf(dx_3673) > (num(E[9].o->v[0]) * num(E[10].o->v[0])))) || ((fabsf(vx_3671) > num(E[11].o->v[0])))) && ((sgn(({ auto t_3812 = vx_3671; tru(t_3812) ? t_3812 : dx_3673; })) == sgn(dx_3673)))); (void)yes_3678;
(void)js_call(E[12].o->v[0], 1, Vs({ N((num(get(d_3666, W[5], &C[2031])) - ((yes_3678) ? sgn(dx_3673) : (float)(0)))) }));
return UNDEF; }
if ((!eq(E[13].o->v[0], S(W[25])))) { bset(E[14].o, val(0));
return UNDEF; }
int w_3675 = (((num(E[15].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_3675;
V yes_3676 = ({ auto t_3813 = B(((((fabsf(dy_3674) > (num(E[9].o->v[0]) * num(E[10].o->v[0])))) || ((fabsf(vy_3672) > num(E[11].o->v[0])))) && ((sgn(({ auto t_3814 = vy_3672; tru(t_3814) ? t_3814 : dy_3674; })) == sgn(dy_3674))))); tru(t_3813) ? js_call(E[16].o->v[0], 1, Vs({ N((float)(w_3675)) })) : t_3813; }); (void)yes_3676;
bset(E[17].o, js_objlit(KT[351], Vs({ N((float)((tru(yes_3676) ? w_3675 : 0))), N((tru(yes_3676) ? ((float)((-w_3675)) * num(js_call(E[18].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w534(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b534(E)); }
/* a function, avatar-round.js:72 */
static V b537(V *E) {
return js_objlit(KT[348], Vs({ E[0].o->v[0] }), 1);
}
static V w537(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b537(E)); }
/* tap, avatar-round.js:63 */
static V b536(V *E, V p_3681) {
if ((((fabsf((num(idx(p_3681, 0)) - (num(idx(get(E[0].o->v[0], W[46], &C[2032]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[77], &C[2033])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_3681, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[46], &C[2034]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[77], &C[2035])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
if (((tru(get(E[3].o->v[0], W[47], &C[2036])) && ((fabsf((num(idx(p_3681, 0)) - (num(idx(get(E[0].o->v[0], W[47], &C[2037]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[81], &C[2038])) * num(E[1].o->v[0]))))) && ((fabsf((num(idx(p_3681, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[47], &C[2039]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[81], &C[2040])) * num(E[1].o->v[0])))))) { if (!tru(js_mcall(E[3].o->v[0], W[48], M_none, 0, nullptr))) { (void)js_mcall(E[3].o->v[0], W[47], M_none, 0, nullptr); }
bset(E[4].o, get(E[0].o->v[0], W[82], &C[2041]));
return UNDEF; }
{ V l_3815 = E[5].o->v[0]; if (l_3815.t != T_OBJ || l_3815.o->kind != K_ARR) js_bad("for of"); else for (int i_3816 = 0; i_3816 < l_3815.o->n; i_3816++) { V w_3683 = l_3815.o->v[i_3816]; (void)w_3683; { if ((((fabsf((num(idx(p_3681, 0)) - num(get(w_3683, W[216], &C[2042])))) < ((num(get(w_3683, W[98], &C[2043])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_3681, 1)) - num(get(w_3683, W[92], &C[2044])))) < (float)(22))))) { bset(E[6].o, get(w_3683, W[878], &C[2045]));
bset(E[7].o, val(0));
(void)js_call(E[8].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((hyp(num(idx(p_3681, 0)), (num(idx(p_3681, 1)) - (num(get(E[0].o->v[0], W[65], &C[2046])) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[64], &C[2047])) * num(E[1].o->v[0]))))) { if (tru(E[9].o->v[0])) { V x_3684 = idx(p_3681, 0); (void)x_3684;
V i_3685 = E[10].o->v[0]; (void)i_3685;
while ((((num(x_3684) > ((((num(idx(E[9].o->v[0], i_3685)) / (float)(2)) * num(get(E[0].o->v[0], W[58], &C[2048]))) + (num(get(E[0].o->v[0], W[61], &C[2049])) / (float)(2))) * num(E[1].o->v[0])))) && ((num(i_3685) < num(E[11].o->v[0]))))) { x_3684 = val((num(x_3684) - num(js_call(E[12].o->v[0], 1, Vs({ i_3685 })))));
(void)({ float t_3818 = num(i_3685); i_3685 = val((t_3818 + 1)); t_3818; }); }
while ((((num(x_3684) < ((-(((num(idx(E[9].o->v[0], i_3685)) / (float)(2)) * num(get(E[0].o->v[0], W[58], &C[2050]))) + (num(get(E[0].o->v[0], W[61], &C[2051])) / (float)(2)))) * num(E[1].o->v[0])))) && ((num(i_3685) > (float)(0))))) { (void)({ float t_3819 = num(i_3685); i_3685 = val((t_3819 + -1)); t_3819; });
x_3684 = js_add(x_3684, js_call(E[12].o->v[0], 1, Vs({ i_3685 }))); }
(void)js_call(E[13].o->v[0], 1, Vs({ i_3685 })); }
return UNDEF; }
if (((((tru(js_call(E[14].o->v[0], 0, nullptr)) && (!eq(E[6].o->v[0], S(W[25])))) && ((fabsf((num(idx(p_3681, 0)) - (num(get(E[0].o->v[0], W[70], &C[2052])) * num(E[1].o->v[0])))) < (0.16f * num(E[1].o->v[0]))))) && ((num(idx(p_3681, 1)) > ((num(idx(get(E[0].o->v[0], W[71], &C[2053]), 0)) - 0.12f) * num(E[1].o->v[0]))))) && ((num(idx(p_3681, 1)) < (num(js_add(idx(get(E[0].o->v[0], W[71], &C[2054]), 1), 0.12f)) * num(E[1].o->v[0])))))) { if (!tru(js_call(E[15].o->v[0], 0, nullptr))) { (void)js_call(E[16].o->v[0], 1, Vs({ js_mcall(E[17].o->v[0], W[681], M_none, 4, Vs({ get(E[18].o->v[0], W[812], &C[2055]), get(js_call(E[19].o->v[0], 0, nullptr), W[356], &C[2056]), E[6].o->v[0], N((rnd((num(js_call(E[20].o->v[0], 1, Vs({ N((((num(idx(get(E[0].o->v[0], W[71], &C[2057]), 1)) * num(E[1].o->v[0])) - num(idx(p_3681, 1))) / num(E[21].o->v[0]))) }))) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[8].o->v[0], 0, nullptr);
return UNDEF; }
V i_3686 = js_add(idx(idx(get(E[18].o->v[0], W[812], &C[2058]), get(js_call(E[19].o->v[0], 0, nullptr), W[356], &C[2059])), js_call(E[22].o->v[0], 0, nullptr)), rnd(((num(idx(p_3681, 1)) - ((num(js_add(idx(get(E[0].o->v[0], W[71], &C[2060]), 0), idx(get(E[0].o->v[0], W[71], &C[2061]), 1))) / (float)(2)) * num(E[1].o->v[0]))) / num(E[23].o->v[0])))); (void)i_3686;
if ((((num(i_3686) >= (float)(0))) && ((num(i_3686) < js_len(js_call(E[24].o->v[0], 0, nullptr)))))) { (void)js_call(E[16].o->v[0], 1, Vs({ js_mcall(E[17].o->v[0], W[681], M_none, 4, Vs({ get(E[18].o->v[0], W[812], &C[2062]), get(js_call(E[19].o->v[0], 0, nullptr), W[356], &C[2063]), E[6].o->v[0], i_3686 })) }));
(void)js_call(E[8].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[25].o->v[0], 0, nullptr), W[356], &C[2064]), S(W[45])))) { (void)js_call(E[26].o->v[0], 1, Vs({ js_call(E[27].o->v[0], 1, Vs({ E[28].o->v[0] })) }));
return UNDEF; }
V m_3682 = idx(js_arr(Vs({ S(W[721]), S(W[119]), S(W[734]) }), 3), floorf((js_random() * (float)(3)))); (void)m_3682;
(void)js_mcall(E[18].o->v[0], W[826], M_none, 2, Vs({ js_mcall(E[29].o->v[0], W[796], M_none, 1, Vs({ m_3682 })), js_fn(w537, Vs({ O(E[30].o) }), 1) }));
return UNDEF;
}
static V w536(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b536(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:74 */
static V b538(V *E, V k_3687) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_3687, S(W[1006]))) || (eq(k_3687, S(W[1007]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(((eq(E[2].o->v[0], NUL_())) ? E[3].o->v[0] : E[2].o->v[0]), (float)(((eq(k_3687, S(W[1007]))) ? 1 : (-1)))) })); }
int w_3688 = ((eq(k_3687, S(W[1008]))) ? 1 : (-1)); (void)w_3688;
if ((eq(E[4].o->v[0], S(W[25])))) { V ok_3689 = js_call(E[5].o->v[0], 1, Vs({ N((float)(w_3688)) })); (void)ok_3689;
if (!tru(ok_3689)) { return UNDEF; }
if ((eq(get(js_call(E[6].o->v[0], 0, nullptr), W[356], &C[2065]), S(W[45])))) { return js_call(E[7].o->v[0], 1, Vs({ N((float)(w_3688)) })); }
bset(E[8].o, js_objlit(KT[350], Vs({ N((float)(w_3688)), js_mcall(E[9].o->v[0], W[864], M_none, 2, Vs({ E[10].o->v[0], ok_3689 })) }), 2));
bset(E[11].o, val((-w_3688)));
bset(E[12].o, js_objlit(KT[351], Vs({ N((float)(w_3688)), N(((float)((-w_3688)) * num(js_call(E[13].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[14].o->v[0], 0, nullptr))) { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[681], M_none, 4, Vs({ get(E[10].o->v[0], W[812], &C[2066]), get(js_call(E[17].o->v[0], 0, nullptr), W[356], &C[2067]), E[4].o->v[0], js_call(E[18].o->v[0], 3, Vs({ js_add(idx(idx(get(E[10].o->v[0], W[812], &C[2068]), get(js_call(E[17].o->v[0], 0, nullptr), W[356], &C[2069])), js_call(E[19].o->v[0], 0, nullptr)), (float)(w_3688)), N((float)(0)), N((js_len(js_call(E[20].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[681], M_none, 4, Vs({ get(E[10].o->v[0], W[812], &C[2070]), get(js_call(E[17].o->v[0], 0, nullptr), W[356], &C[2071]), E[4].o->v[0], js_call(E[18].o->v[0], 1, Vs({ N((num(idx(idx(get(E[10].o->v[0], W[812], &C[2072]), get(js_call(E[17].o->v[0], 0, nullptr), W[356], &C[2073])), E[4].o->v[0])) - ((float)(w_3688) * 0.06f))) })) })) })); } }
(void)js_call(E[21].o->v[0], 0, nullptr);
return UNDEF;
}
static V w538(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b538(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:77 */
static V b539(V *E, V t_3690, V x_3691, V y_3692, V px_3693, V weight_3694, V c_3695, V a_3696) {
if (a_3696.t == T_UNDEF) a_3696 = N((float)(1)); set(E[0].o->v[0], W[275], a_3696, &C[2074]);
set(E[0].o->v[0], W[281], js_add(js_add(js_add(js_add(weight_3694, S(W[1009])), px_3693), S(W[997])), E[1].o->v[0]), &C[2075]);
set(E[0].o->v[0], W[285], S(W[291]), &C[2076]);
set(E[0].o->v[0], W[287], S(W[286]), &C[2077]);
set(E[0].o->v[0], W[260], c_3695, &C[2078]);
(void)js_mcall(E[0].o->v[0], W[288], M_fillText, 3, Vs({ t_3690, x_3691, y_3692 }));
set(E[0].o->v[0], W[275], val(1), &C[2079]);
return UNDEF;
}
static V w539(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b539(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:79 */
static V b542(V *E) {
V held_3700 = ({ auto t_3820 = ({ auto t_3821 = E[0].o->v[0]; tru(t_3821) ? get(E[0].o->v[0], W[814], &C[2080]) : t_3821; }); tru(t_3820) ? t_3820 : get(E[1].o->v[0], W[720], &C[2081]); }); (void)held_3700;
V all_3701 = ({ auto t_3822 = ({ auto t_3823 = held_3700; tru(t_3823) ? t_3823 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_3822) ? t_3822 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[504], &C[2082]), 0), S(W[501]))); }); (void)all_3701;
if (tru(all_3701)) { V tools_3703 = ({ auto t_3824 = ({ auto t_3825 = js_call(E[4].o->v[0], 0, nullptr); tru(t_3825) ? B((!tru(held_3700))) : t_3825; }); tru(t_3824) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_3824; }); (void)tools_3703;
bool who_3704 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[356], &C[2083]), S(W[42]))) && !tru(held_3700)); (void)who_3704;
float r_3705 = ((tru(tools_3703) ? 0.64f : ((who_3704) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_3705;
return js_mcall(E[6].o->v[0], W[976], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[501]) }), 1), N(r_3705), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_3703) ? (-0.03f) : ((who_3704) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_3700) ? 0 : 1))) })); }
V c_3702 = js_mcall(E[6].o->v[0], W[976], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[504], &C[2084]), E[5].o->v[0], E[5].o->v[0], N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_3702;
if ((!eq(E[7].o->v[0], S(W[25])))) { ({ V t_3826 = c_3702;  auto t_3828 = (num(get(t_3826, W[92], &C[2085])) - (0.1f * num(E[5].o->v[0]))); set(t_3826, W[92], val(t_3828), &C[2085]); (void)0; }); }
return c_3702;
return UNDEF;
}
static V w542(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b542(E)); }
/* step, avatar-round.js:83 */
static V b543(V *E, V dt_3706) {
set(E[0].o->v[0], W[845], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[356], &C[2086]), S(W[387]))), &C[2087]);
dt_3706 = val(mn(0.05f, num(dt_3706)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_3706) * (float)(1000))));
bset(E[3].o, js_add(E[3].o->v[0], dt_3706));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_3706)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - num(dt_3706)))));
bset(E[6].o, val(mx((float)(0), (num(E[6].o->v[0]) - (num(dt_3706) * 1.6f)))));
if (((((tru(E[7].o->v[0]) && !tru(get(E[7].o->v[0], W[1000], &C[2088]))) && !tru(get(E[7].o->v[0], W[814], &C[2089]))) && (((num(E[2].o->v[0]) - num(get(E[7].o->v[0], W[249], &C[2090]))) > num(get(E[8].o->v[0], W[73], &C[2091]))))) && ((num(idx(get(E[7].o->v[0], W[700], &C[2092]), 1)) < (num(get(E[8].o->v[0], W[74], &C[2093])) * num(E[9].o->v[0])))))) { set(E[7].o->v[0], W[814], val(true), &C[2094]);
if ((!eq(E[10].o->v[0], get(E[7].o->v[0], W[5], &C[2095])))) { bset(E[11].o, get(E[7].o->v[0], W[5], &C[2096])); }
(void)js_mcall(E[0].o->v[0], W[837], M_none, 1, Vs({ js_call(E[12].o->v[0], 1, Vs({ get(E[7].o->v[0], W[998], &C[2097]) })) }));
(void)js_mcall(E[0].o->v[0], W[838], M_none, 1, Vs({ js_call(E[12].o->v[0], 1, Vs({ get(E[7].o->v[0], W[998], &C[2098]) })) }));
if (tru(get(js_global("navigator"), W[1010], &C[2099]))) { { (void)js_mcall(js_global("navigator"), W[1010], M_none, 1, Vs({ N((float)(8)) })); } } }
if ((!eq(E[11].o->v[0], NUL_()))) { V n_3710 = js_add(js_add(E[10].o->v[0], ((num(E[11].o->v[0]) - num(E[10].o->v[0])) * mn((float)(1), (num(dt_3706) * (float)(11))))), (sgn((num(E[11].o->v[0]) - num(E[10].o->v[0]))) * mn(fabsf((num(E[11].o->v[0]) - num(E[10].o->v[0]))), (num(dt_3706) * 0.6f)))); (void)n_3710;
if (((fabsf((num(E[11].o->v[0]) - num(n_3710))) < 0.01f))) { V i_3711 = E[11].o->v[0]; (void)i_3711;
bset(E[11].o, NUL_());
(void)js_call(E[13].o->v[0], 1, Vs({ i_3711 })); } else { (void)js_call(E[13].o->v[0], 1, Vs({ n_3710 })); } }
if (tru(E[14].o->v[0])) { bset(E[15].o, js_add(E[15].o->v[0], (((num(get(E[14].o->v[0], W[1005], &C[2100])) - num(E[15].o->v[0])) * mn((float)(1), (num(dt_3706) * (float)(15)))) + (sgn((num(get(E[14].o->v[0], W[1005], &C[2101])) - num(E[15].o->v[0]))) * mn(fabsf((num(get(E[14].o->v[0], W[1005], &C[2102])) - num(E[15].o->v[0]))), (num(dt_3706) * (float)(260)))))));
if (((fabsf((num(get(E[14].o->v[0], W[1005], &C[2103])) - num(E[15].o->v[0]))) < (float)(3)))) { (void)js_call(E[16].o->v[0], 0, nullptr); } }
bool still_3707 = ((!!tru(E[14].o->v[0]) || (!eq(E[11].o->v[0], NUL_()))) || !!(((tru(E[7].o->v[0]) && !tru(get(E[7].o->v[0], W[814], &C[2104]))) && tru(get(E[7].o->v[0], W[1000], &C[2105]))) && ((eq(get(E[7].o->v[0], W[1000], &C[2106]), S(W[216]))) || (eq(E[17].o->v[0], S(W[25])))))); (void)still_3707;
if (!(still_3707)) { (void)js_mcall(E[0].o->v[0], W[174], M_none, 1, Vs({ dt_3706 })); }
if ((tru(E[18].o->v[0]) && (!(still_3707) || !tru(get(E[18].o->v[0], W[1011], &C[2107]))))) { (void)js_mcall(get(E[18].o->v[0], W[971], &C[2108]), W[174], M_none, 0, nullptr);
set(E[18].o->v[0], W[1011], val(true), &C[2109]); }
(void)js_mcall(E[19].o->v[0], W[174], M_none, 3, Vs({ E[0].o->v[0], dt_3706, (tru(E[7].o->v[0]) ? E[20].o->v[0] : NUL_()) }));
if (tru(E[18].o->v[0])) { set(get(E[18].o->v[0], W[971], &C[2111]), W[926], get(E[0].o->v[0], W[926], &C[2110]), &C[2112]);
set(get(E[18].o->v[0], W[971], &C[2114]), W[116], get(E[0].o->v[0], W[116], &C[2113]), &C[2115]);
set(get(E[18].o->v[0], W[971], &C[2117]), W[242], get(E[0].o->v[0], W[242], &C[2116]), &C[2118]); }
if (((still_3707) && tru(E[21].o->v[0]))) { return UNDEF; }
V to_3708 = js_call(E[22].o->v[0], 0, nullptr); (void)to_3708;
float k_3709 = mn((float)(1), (num(dt_3706) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[8].o->v[0], W[85], &C[2119]), 1.5f))))) || (!eq(idx(E[23].o->v[0], 0), get(E[0].o->v[0], W[812], &C[2120])))) ? 9 : 4)))); (void)k_3709;
if (!tru(E[21].o->v[0])) { bset(E[21].o, ({ V t_3829 = js_objlit(nullptr, nullptr, 0); js_assign(t_3829, to_3708); t_3829; })); } else { set(E[21].o->v[0], W[970], val(expf(num(js_call(E[24].o->v[0], 3, Vs({ N(logf(num(get(E[21].o->v[0], W[970], &C[2121])))), N(logf(num(get(to_3708, W[970], &C[2122])))), N(k_3709) }))))), &C[2123]);
set(E[21].o->v[0], W[216], js_call(E[24].o->v[0], 3, Vs({ get(E[21].o->v[0], W[216], &C[2124]), get(to_3708, W[216], &C[2125]), N(k_3709) })), &C[2126]);
set(E[21].o->v[0], W[92], js_call(E[24].o->v[0], 3, Vs({ get(E[21].o->v[0], W[92], &C[2127]), get(to_3708, W[92], &C[2128]), N(k_3709) })), &C[2129]); }
return UNDEF;
}
static V w543(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b543(E, (n > 0 ? A[0] : UNDEF))); }
/* ring, avatar-round.js:99 */
static V b545(V *E, V r_3733, V w_3734, V c_3735) {
(void)js_mcall(E[0].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[0].o->v[0], W[254], M_arc, 5, Vs({ E[1].o->v[0], E[2], r_3733, N(0.3f), N((3.14159265f - 0.3f)) }));
set(E[0].o->v[0], W[259], w_3734, &C[2140]);
set(E[0].o->v[0], W[261], c_3735, &C[2141]);
(void)js_mcall(E[0].o->v[0], W[263], M_stroke, 0, nullptr);
return UNDEF;
}
static V w545(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b545(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sq, avatar-round.js:99 */
static float b546(float v_3736) {
return (v_3736 * v_3736);
}
static V w546(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b546((n > 0 ? num(A[0]) : NAN))); }
/* half, avatar-round.js:103 */
static float b547(V *E, V i_3739, V big_3740) {
return (((num(idx(E[0].o->v[0], i_3739)) * num(js_call(E[1].o->v[0], 3, Vs({ get(E[2].o->v[0], W[59], &C[2149]), get(E[2].o->v[0], W[58], &C[2150]), big_3740 })))) / (float)(2)) * num(E[3].o->v[0]));
}
static V w547(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b547(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, avatar-round.js:103 */
static V b548(V *E, float i_3741) {
return js_call(E[0].o->v[0], 1, Vs({ N(((float)(1) - fabsf((i_3741 - num(E[1].o->v[0]))))) }));
}
static V w548(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b548(E, (n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-round.js:103 */
static V b549(V *E, V i_3742, V x_3743) {
return js_call(E[0].o->v[0], 7, Vs({ get(idx(E[1].o->v[0], i_3742), W[503], &C[2151]), js_add(E[2].o->v[0], x_3743), js_add(js_add(E[2].o->v[0], (num(get(E[3].o->v[0], W[57], &C[2152])) * num(E[2].o->v[0]))), num(E[4])), N((num(js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[59], &C[2153]), get(E[3].o->v[0], W[58], &C[2154]), js_call(E[6], 1, Vs({ i_3742 })) }))) * num(E[2].o->v[0]))), N((float)(600)), E[7].o->v[0], js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[60], &C[2155]), N((float)(1)), js_call(E[6], 1, Vs({ i_3742 })) })) }));
}
static V w549(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b549(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:110 */
static V b550(V *E, V n_3771) {
return js_objlit(KT[353], Vs({ n_3771, ({ auto t_3834 = ({ auto t_3835 = B(eq(n_3771, S(W[32]))); tru(t_3835) ? get(js_call(E[0].o->v[0], 0, nullptr), W[505], &C[2189]) : t_3835; }); tru(t_3834) ? t_3834 : idx(get(E[1].o->v[0], W[673], &C[2190]), n_3771); }) }), 2);
}
static V w550(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b550(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:110 */
static V b551(V *E, V l_3772) {
return js_add(get(js_mcall(E[0].o->v[0], W[282], M_measureText, 1, Vs({ get(l_3772, W[249], &C[2193]) })), W[283], &C[2194]), (0.12f * num(E[1].o->v[0])));
}
static V w551(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b551(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:110 */
static V b552(V s_3773, V v_3774) {
return js_add(s_3773, v_3774);
}
static V w552(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b552((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:110 */
static V b553(V *E, float v_3775, V i_3776) {
setidx(E[0], i_3776, val((v_3775 * num(E[1]))));
return UNDEF;
}
static V w553(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b553(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:111 */
static V b554(V *E, V l_3777, V i_3778) {
V mid_3779 = js_add(E[0].o->v[0], (num(idx(E[1], i_3778)) / (float)(2))); (void)mid_3779;
bool on_3780 = eq(get(l_3777, W[878], &C[2196]), E[2].o->v[0]); (void)on_3780;
if ((on_3780)) { (void)js_mcall(E[3].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[284], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[68], &C[2197])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3778), N((num(get(E[6].o->v[0], W[68], &C[2198])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[68], &C[2199])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[260], S(W[1016]), &C[2200]);
(void)js_mcall(E[3].o->v[0], W[178], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[284], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[68], &C[2201])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3778), N((num(get(E[6].o->v[0], W[68], &C[2202])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[68], &C[2203])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[260], S(W[1015]), &C[2204]);
(void)js_mcall(E[3].o->v[0], W[178], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_3777, W[249], &C[2205]), js_add(E[4].o->v[0], mid_3779), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_3780) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[266], M_push, 1, Vs({ js_objlit(KT[354], Vs({ get(l_3777, W[878], &C[2206]), mid_3779, N(num(E[5])), idx(E[1], i_3778) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_3778), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w554(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b554(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:93 */
static V b544(V *E, V ctx_3712) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_3712);
(void)js_mcall(E[2].o->v[0], W[255], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[274], M_clip, 0, nullptr);
set(E[2].o->v[0], W[260], E[4].o->v[0], &C[2130]);
(void)js_mcall(E[2].o->v[0], W[276], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
if (!tru(E[5].o->v[0])) { (void)js_call(E[6].o->v[0], 0, nullptr); }
V c_3713 = E[0].o->v[0]; (void)c_3713;
bool moves_3714 = eq(get(js_call(E[7].o->v[0], 0, nullptr), W[356], &C[2131]), S(W[45])); (void)moves_3714;
if (((tru(E[8].o->v[0]) && tru(js_call(E[9].o->v[0], 0, nullptr))) && tru(E[10].o->v[0]))) { (void)js_mcall(E[11].o->v[0], W[299], M_none, 3, Vs({ E[2].o->v[0], E[12].o->v[0], ({ V t_3830 = js_objlit(nullptr, nullptr, 0); js_assign(t_3830, c_3713); js_put(t_3830, W[92], js_add(get(c_3713, W[92], &C[2132]), E[8].o->v[0])); t_3830; }) }));
(void)js_mcall(E[11].o->v[0], W[299], M_none, 3, Vs({ E[2].o->v[0], get(E[10].o->v[0], W[971], &C[2133]), ({ V t_3831 = js_objlit(nullptr, nullptr, 0); js_assign(t_3831, c_3713); js_put(t_3831, W[92], N((num(js_add(get(c_3713, W[92], &C[2134]), E[8].o->v[0])) - (sgn(num(E[8].o->v[0])) * num(js_call(E[13].o->v[0], 0, nullptr)))))); t_3831; }) })); } else { (void)js_mcall(E[11].o->v[0], W[299], M_none, 4, Vs({ E[2].o->v[0], E[12].o->v[0], c_3713, (((tru(E[8].o->v[0]) && tru(E[10].o->v[0])) && !(moves_3714)) ? js_objlit(KT[352], Vs({ get(js_call(E[14].o->v[0], 0, nullptr), W[356], &C[2135]), get(E[10].o->v[0], W[971], &C[2136]), E[8].o->v[0], js_call(E[13].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_3715 = (((num(E[15].o->v[0]) > (float)(0))) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[17].o->v[0], W[85], &C[2137])) - num(E[15].o->v[0])) * (float)(5)))) })) : (((num(E[18].o->v[0]) > (float)(0))) ? N((float)(1)) : (((moves_3714) && !tru(E[19].o->v[0])) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[20].o->v[0]) - num(get(E[17].o->v[0], W[86], &C[2138]))) * 2.5f))) })) : N((float)(1))))); (void)a_3715;
float fade_3716 = (num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[8].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf((num(E[21].o->v[0]) - num(E[22].o->v[0]))) * 2.4f))) })))); (void)fade_3716;
float up_3717 = (((-((float)(1) - num(a_3715))) * 0.36f) * num(E[3].o->v[0])); (void)up_3717;
if (((num(a_3715) > (float)(0)))) { V ay_3718 = js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[65], &C[2139])) * num(E[3].o->v[0]))), up_3717); (void)ay_3718;
V ring_3719 = js_fn(w545, Vs({ O(E[2].o), O(E[3].o), ay_3718 }), 3); (void)ring_3719;
V t_3832 = get(E[17].o->v[0], W[66], &C[2142]); V n_3720 = idx(t_3832, 0); (void)n_3720; V w_3721 = idx(t_3832, 1); (void)w_3721; V inner_3722 = idx(t_3832, 2); (void)inner_3722; V outer_3723 = idx(t_3832, 3); (void)outer_3723;
V sq_3724 = js_fn(w546, nullptr, 0); (void)sq_3724;
set(E[2].o->v[0], W[258], S(W[277]), &C[2143]);
{ int i_3737 = 0; (void)i_3737; for (; (((float)(i_3737) < num(n_3720))); i_3737++) { (void)js_call(ring_3719, 3, Vs({ N(((num(get(E[17].o->v[0], W[64], &C[2144])) * num(E[3].o->v[0])) + (((num(w_3721) * num(E[3].o->v[0])) * ((float)(i_3737) + 0.5f)) / num(n_3720)))), N(((num(w_3721) * num(E[3].o->v[0])) / num(n_3720))), js_add(js_add(S(W[1012]), (num(outer_3723) * num(js_call(sq_3724, 1, Vs({ N(((float)(1) - ((float)(i_3737) / num(n_3720)))) }))))), S(W[1013])) })); } }
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ E[3].o->v[0], ay_3718, N((num(get(E[17].o->v[0], W[64], &C[2145])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[260], E[23].o->v[0], &C[2146]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
{ int i_3738 = 0; (void)i_3738; for (; (((float)(i_3738) < num(n_3720))); i_3738++) { (void)js_call(ring_3719, 3, Vs({ N(((num(get(E[17].o->v[0], W[64], &C[2147])) * num(E[3].o->v[0])) - (((num(w_3721) * num(E[3].o->v[0])) * ((float)(i_3738) + 0.5f)) / num(n_3720)))), N(((num(w_3721) * num(E[3].o->v[0])) / num(n_3720))), js_add(js_add(S(W[1014]), (num(inner_3722) * num(js_call(sq_3724, 1, Vs({ N(((float)(1) - ((float)(i_3738) / num(n_3720)))) }))))), S(W[1013])) })); } }
(void)js_mcall(E[2].o->v[0], W[255], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ E[3].o->v[0], ay_3718, N((num(get(E[17].o->v[0], W[64], &C[2148])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[274], M_clip, 0, nullptr);
V b_3725 = js_call(E[16].o->v[0], 3, Vs({ N(floorf(num(E[21].o->v[0]))), N((float)(0)), N((num(E[24].o->v[0]) - (float)(1))) })); (void)b_3725;
float f_3726 = (num(E[21].o->v[0]) - num(b_3725)); (void)f_3726;
V half_3727 = js_fn(w547, Vs({ O(E[5].o), O(E[25].o), O(E[17].o), O(E[3].o) }), 4); (void)half_3727;
V big_3728 = js_fn(w548, Vs({ O(E[16].o), O(E[21].o) }), 2); (void)big_3728;
V put_3729 = js_fn(w549, Vs({ O(E[26].o), O(E[27].o), O(E[3].o), O(E[17].o), val(up_3717), O(E[25].o), big_3728, O(E[4].o) }), 8); (void)put_3729;
float gap_3730 = (num(get(E[17].o->v[0], W[61], &C[2156])) * num(E[3].o->v[0])); (void)gap_3730;
V d_3731 = js_add(js_add(js_call(half_3727, 2, Vs({ b_3725, js_call(big_3728, 1, Vs({ b_3725 })) })), js_call(half_3727, 2, Vs({ js_add(b_3725, (float)(1)), js_call(big_3728, 1, Vs({ js_add(b_3725, (float)(1)) })) }))), gap_3730); (void)d_3731;
V x_3732 = val(((-f_3726) * num(d_3731))); (void)x_3732;
(void)js_call(put_3729, 2, Vs({ b_3725, x_3732 }));
{ float i_3744 = (num(b_3725) - (float)(1)); (void)i_3744; for (; (((i_3744 >= (float)(0))) && ((num(x_3732) > (-num(E[3].o->v[0]))))); ({ float u_ = i_3744; i_3744 += -1; u_; })) { x_3732 = val((num(x_3732) - num(js_add(js_add(js_call(half_3727, 2, Vs({ N((i_3744 + (float)(1))), js_call(big_3728, 1, Vs({ N((i_3744 + (float)(1))) })) })), js_call(half_3727, 2, Vs({ N(i_3744), js_call(big_3728, 1, Vs({ N(i_3744) })) }))), gap_3730))));
(void)js_call(put_3729, 2, Vs({ N(i_3744), x_3732 })); } }
x_3732 = val((((float)(1) - f_3726) * num(d_3731)));
(void)js_call(put_3729, 2, Vs({ js_add(b_3725, (float)(1)), x_3732 }));
{ V i_3745 = js_add(b_3725, (float)(2)); (void)i_3745; for (; (((num(i_3745) <= num(E[24].o->v[0]))) && ((num(x_3732) < num(E[3].o->v[0])))); ({ float t_3833 = num(i_3745); i_3745 = val((t_3833 + 1)); t_3833; })) { x_3732 = js_add(x_3732, js_add(js_add(js_call(half_3727, 2, Vs({ N((num(i_3745) - (float)(1))), js_call(big_3728, 1, Vs({ N((num(i_3745) - (float)(1))) })) })), js_call(half_3727, 2, Vs({ i_3745, js_call(big_3728, 1, Vs({ i_3745 })) }))), gap_3730));
(void)js_call(put_3729, 2, Vs({ i_3745, x_3732 })); } }
(void)js_mcall(E[2].o->v[0], W[264], M_restore, 0, nullptr);
if (((num(E[18].o->v[0]) > (float)(0)))) { float px_3746 = (num(get(E[17].o->v[0], W[83], &C[2157])) * num(E[3].o->v[0])); (void)px_3746;
set(E[2].o->v[0], W[281], js_add(js_add(js_add(S(W[996]), px_3746), S(W[997])), E[28].o->v[0]), &C[2158]);
(void)js_call(E[26].o->v[0], 7, Vs({ get(E[29].o->v[0], W[48], &C[2159]), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[62], &C[2160])) * num(E[3].o->v[0]))), up_3717), N((px_3746 * mn((float)(1), ((num(get(E[17].o->v[0], W[84], &C[2161])) * num(E[3].o->v[0])) / num(get(js_mcall(E[2].o->v[0], W[282], M_measureText, 1, Vs({ get(E[29].o->v[0], W[48], &C[2162]) })), W[283], &C[2163])))))), N((float)(600)), E[4].o->v[0], N((num(js_call(E[16].o->v[0], 1, Vs({ N((num(E[18].o->v[0]) * (float)(4))) }))) * fade_3716)) })); } else { (void)js_call(E[26].o->v[0], 7, Vs({ js_call(E[30].o->v[0], 0, nullptr), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[62], &C[2164])) * num(E[3].o->v[0]))), up_3717), N((num(get(E[17].o->v[0], W[63], &C[2165])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N(fade_3716) })); } }
if (tru(get(E[31].o->v[0], W[47], &C[2166]))) { V X_3747 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[47], &C[2167]), 0)) * num(E[3].o->v[0]))); (void)X_3747;
V Y_3748 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[47], &C[2168]), 1)) * num(E[3].o->v[0]))); (void)Y_3748;
float q_3749 = (num(get(E[17].o->v[0], W[78], &C[2169])) * num(E[3].o->v[0])); (void)q_3749;
V a_3750 = (tru(js_mcall(E[31].o->v[0], W[48], M_none, 0, nullptr)) ? get(E[17].o->v[0], W[79], &C[2170]) : N((float)(1))); (void)a_3750;
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[284], M_roundRect, 5, Vs({ N((num(X_3747) - (0.17f * num(E[3].o->v[0])))), N((num(Y_3748) - (0.135f * num(E[3].o->v[0])))), N((0.34f * num(E[3].o->v[0]))), N((0.36f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[260], S(W[1015]), &C[2171]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
set(E[2].o->v[0], W[275], a_3750, &C[2172]);
set(E[2].o->v[0], W[261], E[23].o->v[0], &C[2173]);
set(E[2].o->v[0], W[259], val((0.03f * num(E[3].o->v[0]))), &C[2174]);
set(E[2].o->v[0], W[258], S(W[256]), &C[2175]);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[253], M_moveTo, 2, Vs({ N((num(X_3747) - (0.78f * q_3749))), js_add(Y_3748, (0.02f * q_3749)) }));
(void)js_mcall(E[2].o->v[0], W[268], M_lineTo, 2, Vs({ N((num(X_3747) - (0.2f * q_3749))), js_add(Y_3748, (0.6f * q_3749)) }));
(void)js_mcall(E[2].o->v[0], W[268], M_lineTo, 2, Vs({ js_add(X_3747, (0.82f * q_3749)), N((num(Y_3748) - (0.58f * q_3749))) }));
(void)js_mcall(E[2].o->v[0], W[263], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[275], val(1), &C[2176]);
(void)js_call(E[26].o->v[0], 7, Vs({ get(E[29].o->v[0], W[47], &C[2177]), X_3747, js_add(Y_3748, (0.15f * num(E[3].o->v[0]))), N((num(get(E[17].o->v[0], W[80], &C[2178])) * num(E[3].o->v[0]))), N((float)(550)), E[23].o->v[0], a_3750 })); }
{ V X_3751 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[46], &C[2179]), 0)) * num(E[3].o->v[0]))); (void)X_3751;
V Y_3752 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[46], &C[2180]), 1)) * num(E[3].o->v[0]))); (void)Y_3752;
float q_3753 = (num(get(E[17].o->v[0], W[75], &C[2181])) * num(E[3].o->v[0])); (void)q_3753;
float a0_3754 = ((-0.9f) + (6.283f * num(js_call(E[32].o->v[0], 1, Vs({ E[33].o->v[0] }))))); (void)a0_3754;
float a1_3755 = (a0_3754 + 5.1f); (void)a1_3755;
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[284], M_roundRect, 5, Vs({ N((num(X_3751) - (0.16f * num(E[3].o->v[0])))), N((num(Y_3752) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[260], S(W[1015]), &C[2182]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
set(E[2].o->v[0], W[261], E[23].o->v[0], &C[2183]);
set(E[2].o->v[0], W[259], val((0.022f * num(E[3].o->v[0]))), &C[2184]);
set(E[2].o->v[0], W[258], S(W[256]), &C[2185]);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ X_3751, Y_3752, N(q_3753), N(a0_3754), N(a1_3755) }));
(void)js_mcall(E[2].o->v[0], W[263], M_stroke, 0, nullptr);
V ex_3756 = js_add(X_3751, (q_3753 * cosf(a1_3755))); (void)ex_3756;
V ey_3757 = js_add(Y_3752, (q_3753 * sinf(a1_3755))); (void)ey_3757;
float z_3758 = (0.62f * q_3753); (void)z_3758;
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[253], M_moveTo, 2, Vs({ js_add(ex_3756, (z_3758 * cosf((a1_3755 - 2.5f)))), js_add(ey_3757, (z_3758 * sinf((a1_3755 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[268], M_lineTo, 2, Vs({ ex_3756, ey_3757 }));
(void)js_mcall(E[2].o->v[0], W[268], M_lineTo, 2, Vs({ js_add(ex_3756, (z_3758 * cosf((a1_3755 - 0.75f)))), js_add(ey_3757, (z_3758 * sinf((a1_3755 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[263], M_stroke, 0, nullptr);
(void)js_call(E[26].o->v[0], 6, Vs({ get(E[29].o->v[0], W[46], &C[2186]), X_3751, js_add(Y_3752, (0.155f * num(E[3].o->v[0]))), N((num(get(E[17].o->v[0], W[76], &C[2187])) * num(E[3].o->v[0]))), N((float)(550)), E[23].o->v[0] })); }
bset(E[34].o, js_arr(nullptr, 0));
if ((tru(js_call(E[35].o->v[0], 0, nullptr)) && !((num(E[15].o->v[0]) > (float)(0))))) { V list_3759 = js_mcall(get(js_call(E[7].o->v[0], 0, nullptr), W[49], &C[2188]), W[293], M_map, 1, Vs({ js_fn(w550, Vs({ O(E[14].o), O(E[36].o) }), 2) })); (void)list_3759;
float px_3760 = (num(get(E[17].o->v[0], W[69], &C[2191])) * num(E[3].o->v[0])); (void)px_3760;
set(E[2].o->v[0], W[281], js_add(js_add(js_add(S(W[996]), px_3760), S(W[997])), E[28].o->v[0]), &C[2192]);
V w_3761 = js_mcall(list_3759, W[293], M_map, 1, Vs({ js_fn(w551, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_3761;
V sum0_3762 = js_add(js_mcall(w_3761, W[928], M_reduce, 2, Vs({ js_fn(w552, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_3759) - (float)(1)))); (void)sum0_3762;
float fit_3763 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_3762))); (void)fit_3763;
float sum_3764 = (num(sum0_3762) * fit_3763); (void)sum_3764;
(void)js_mcall(w_3761, W[251], M_forEach, 1, Vs({ js_fn(w553, Vs({ w_3761, val(fit_3763) }), 2) }));
Obj *x_3765 = box(val(((-sum_3764) / (float)(2))));
float y_3766 = (num(get(E[17].o->v[0], W[67], &C[2195])) * num(E[3].o->v[0])); (void)y_3766;
(void)js_mcall(list_3759, W[251], M_forEach, 1, Vs({ js_fn(w554, Vs({ O(x_3765), w_3761, O(E[37].o), O(E[2].o), O(E[3].o), val(y_3766), O(E[17].o), O(E[26].o), val(px_3760), val(fit_3763), O(E[4].o), O(E[23].o), O(E[34].o) }), 13) }));
V X_3767 = js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[70], &C[2207])) * num(E[3].o->v[0]))); (void)X_3767;
V y0_3768 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[71], &C[2208]), 0)) * num(E[3].o->v[0]))); (void)y0_3768;
V y1_3769 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[71], &C[2209]), 1)) * num(E[3].o->v[0]))); (void)y1_3769;
float px1_3770 = (0.066f * num(E[3].o->v[0])); (void)px1_3770;
if (tru(js_call(E[38].o->v[0], 0, nullptr))) { V C_3781 = js_call(E[39].o->v[0], 0, nullptr); (void)C_3781;
V n_3782 = js_add(idx(idx(get(E[12].o->v[0], W[812], &C[2210]), get(js_call(E[14].o->v[0], 0, nullptr), W[356], &C[2211])), js_call(E[40].o->v[0], 0, nullptr)), E[41].o->v[0]); (void)n_3782;
float y_3783 = (num(js_add(y0_3768, y1_3769)) / (float)(2)); (void)y_3783;
{ int i_3784 = 0; (void)i_3784; for (; (((float)(i_3784) < js_len(C_3781))); i_3784++) { float d_3785 = (((float)(i_3784) - num(n_3782)) * num(E[42].o->v[0])); (void)d_3785;
float most_3786 = (num(js_add(((num(idx(get(E[17].o->v[0], W[71], &C[2212]), 1)) - num(idx(get(E[17].o->v[0], W[71], &C[2213]), 0))) / (float)(2)), get(E[17].o->v[0], W[50], &C[2214]))) / num(get(E[17].o->v[0], W[72], &C[2215]))); (void)most_3786;
if (((fabsf(((float)(i_3784) - num(n_3782))) > most_3786))) { continue; }
float k_3787 = expf(((-powr(((float)(i_3784) - num(n_3782)), (float)(2))) * 1.2f)); (void)k_3787;
float r_3788 = ((0.066f + (0.04f * k_3787)) * num(E[3].o->v[0])); (void)r_3788;
set(E[2].o->v[0], W[275], js_call(E[16].o->v[0], 1, Vs({ N((most_3786 - fabsf(((float)(i_3784) - num(n_3782))))) })), &C[2216]);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ X_3767, N((y_3783 + d_3785)), N((r_3788 + (0.014f * num(E[3].o->v[0])))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[260], E[4].o->v[0], &C[2217]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ X_3767, N((y_3783 + d_3785)), N(r_3788), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[260], ({ auto t_3836 = idx(C_3781, i_3784); tru(t_3836) ? t_3836 : js_mcall(E[36].o->v[0], W[677], M_none, 3, Vs({ get(E[12].o->v[0], W[812], &C[2218]), get(js_call(E[14].o->v[0], 0, nullptr), W[356], &C[2219]), E[37].o->v[0] })); }), &C[2220]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
set(E[2].o->v[0], W[275], val(1), &C[2221]); } } } else { if ((!eq(E[37].o->v[0], S(W[25])))) { V v_3789 = idx(idx(get(E[12].o->v[0], W[812], &C[2222]), get(js_call(E[14].o->v[0], 0, nullptr), W[356], &C[2223])), E[37].o->v[0]); (void)v_3789;
V t_3837 = idx(get(E[36].o->v[0], W[674], &C[2224]), E[37].o->v[0]); V e0_3790 = idx(t_3837, 0); (void)e0_3790; V e1_3791 = idx(t_3837, 1); (void)e1_3791;
float y_3792 = (num(y1_3769) - ((num(y1_3769) - num(y0_3768)) * num(v_3789))); (void)y_3792;
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[284], M_roundRect, 5, Vs({ N((num(X_3767) - (0.13f * num(E[3].o->v[0])))), N((num(y0_3768) - (num(get(E[17].o->v[0], W[50], &C[2225])) * num(E[3].o->v[0])))), N((0.26f * num(E[3].o->v[0]))), N(((num(y1_3769) - num(y0_3768)) + (((float)(2) * num(get(E[17].o->v[0], W[50], &C[2226]))) * num(E[3].o->v[0])))), N((0.12f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[260], S(W[1017]), &C[2227]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
set(E[2].o->v[0], W[258], S(W[256]), &C[2228]);
set(E[2].o->v[0], W[259], val((0.028f * num(E[3].o->v[0]))), &C[2229]);
set(E[2].o->v[0], W[261], S(W[1018]), &C[2230]);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[253], M_moveTo, 2, Vs({ X_3767, y0_3768 }));
(void)js_mcall(E[2].o->v[0], W[268], M_lineTo, 2, Vs({ X_3767, y1_3769 }));
(void)js_mcall(E[2].o->v[0], W[263], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[261], E[23].o->v[0], &C[2231]);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[253], M_moveTo, 2, Vs({ X_3767, y1_3769 }));
(void)js_mcall(E[2].o->v[0], W[268], M_lineTo, 2, Vs({ X_3767, N(y_3792) }));
(void)js_mcall(E[2].o->v[0], W[263], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ X_3767, N(y_3792), N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[260], E[23].o->v[0], &C[2232]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
(void)js_call(E[26].o->v[0], 6, Vs({ e1_3791, X_3767, N((num(y0_3768) - (0.125f * num(E[3].o->v[0])))), N(px1_3770), N((float)(500)), E[23].o->v[0] }));
(void)js_call(E[26].o->v[0], 6, Vs({ e0_3790, X_3767, js_add(y1_3769, (0.125f * num(E[3].o->v[0]))), N(px1_3770), N((float)(500)), E[23].o->v[0] })); } } }
if ((!eq(get(E[31].o->v[0], W[312], &C[2233]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[252], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[254], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[260], E[23].o->v[0], &C[2234]);
(void)js_mcall(E[2].o->v[0], W[178], M_fill, 0, nullptr);
(void)js_call(E[26].o->v[0], 6, Vs({ ({ auto t_3838 = get(E[31].o->v[0], W[254], &C[2235]); tru(t_3838) ? t_3838 : S(W[1019]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w544(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b544(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b503(V *E, V m_3627) {
return (eq(get(m_3627, W[696], &C[2251]), E[0]));
}
static V w503(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b503(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b502(V *E, V n_3626) {
return js_mcall(get(E[0].o->v[0], W[795], &C[2250]), W[297], M_filter, 1, Vs({ js_fn(w503, Vs({ n_3626 }), 1) }));
}
static V w502(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b502(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b504(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w504(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b504(E)); }
/* part, avatar-round.js:11 */
static V b505(V *E) {
return idx(get(E[0].o->v[0], W[671], &C[2256]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w505(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b505(E)); }
/* isPart, avatar-round.js:11 */
static bool b506(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[671], &C[2257])))));
}
static V w506(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b506(E)); }
/* tell, avatar-round.js:11 */
static V b507(V *E) {
return ({ auto t_3848 = get(E[0].o->v[0], W[681], &C[2258]); tru(t_3848) ? js_mcall(E[0].o->v[0], W[681], M_none, 1, Vs({ E[1].o->v[0] })) : t_3848; });
}
static V w507(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b507(E)); }
/* moveOf, avatar-round.js:15 */
static V b508(V *E, float i_3628) {
return (((i_3628 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[797], M_none, 1, Vs({ N(((i_3628 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_3628 + js_len(E[0])), js_len(E[0]))));
}
static V w508(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b508(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b509(V *E, float i_3629) {
return (((i_3629 < (float)(0))) ? (i_3629 + js_len(E[0])) : i_3629);
}
static V w509(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b509(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b510(V *E, float i_3630) {
while (((js_len(E[0].o->v[0]) <= i_3630))) { (void)js_mcall(E[0].o->v[0], W[266], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[46], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_3630);
return UNDEF;
}
static V w510(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b510(E, (n > 0 ? num(A[0]) : NAN))); }
/* start, avatar-round.js:26 */
static V b515(V *E, V m_3638) {
(void)js_mcall(get(js_global("window"), W[985], &C[2259]), W[983], M_none, 2, Vs({ E[0].o->v[0], m_3638 }));
return UNDEF;
}
static V w515(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b515(E, (n > 0 ? A[0] : UNDEF))); }
/* next_, avatar-round.js:40 */
static float b524(V *E, V i_3649) {
return (num(js_add((((num(js_add(idx(E[0].o->v[0], i_3649), idx(E[0].o->v[0], js_add(i_3649, (float)(1))))) / (float)(2)) * num(js_add(get(E[1].o->v[0], W[58], &C[2260]), get(E[1].o->v[0], W[59], &C[2261])))) / (float)(2)), get(E[1].o->v[0], W[61], &C[2262]))) * num(E[2].o->v[0]));
}
static V w524(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b524(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:44 */
static V b525(V *E, V p_3650) {
return js_arr(Vs({ N(((num(js_add(idx(p_3650, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[216], &C[2263]))) / num(get(E[1].o->v[0], W[970], &C[2264])))), N((((num(get(E[1].o->v[0], W[92], &C[2265])) - num(idx(p_3650, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[970], &C[2266])))) }), 2);
}
static V w525(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b525(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:45 */
static V b526(V *E) {
return idx(js_objlit(KT[356], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[2267]));
}
static V w526(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b526(E)); }
/* WIDE, avatar-round.js:45 */
static float b527(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w527(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b527(E)); }
/* colors, avatar-round.js:45 */
static V b528(V *E) {
return js_mcall(E[0].o->v[0], W[676], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w528(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b528(E)); }
/* isColor, avatar-round.js:45 */
static bool b529(V *E) {
return ((eq(E[0].o->v[0], S(W[32]))) || (eq(E[0].o->v[0], S(W[33]))));
}
static V w529(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b529(E)); }
/* cKey, avatar-round.js:45 */
static V b530(V *E) {
return ((eq(E[0].o->v[0], S(W[33]))) ? S(W[249]) : S(W[353]));
}
static V w530(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b530(E)); }
/* aim, avatar-round.js:62 */
static V b535(V *E, V p_3679) {
float n_3680 = ({ auto t_3849 = ({ V t_3850 = ({ V t_3851 = js_arr(nullptr, 0); js_push_all(t_3851, p_3679); t_3851; }); js_hypot(t_3850.o->n, t_3850.o->v); }); tru(t_3849) ? t_3849 : (float)(1); }); (void)n_3680;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_3679, 0)) / mx(n_3680, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_3679, 1)) / mx(n_3680, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w535(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b535(E, (n > 0 ? A[0] : UNDEF))); }
/* nth, avatar-round.js:78 */
static V b540(V *E, V t_3697, V i_3698, V n_3699) {
return js_add(js_add(js_add(js_add(js_add(js_add(t_3697, S(W[1021])), js_add(i_3698, (float)(1))), S(W[1009])), get(E[0].o->v[0], W[13], &C[2271])), S(W[1009])), n_3699);
}
static V w540(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b540(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* name, avatar-round.js:78 */
static V b541(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[2272]), S(W[42]))) ? (tru(E[1].o->v[0]) ? get(E[2].o->v[0], W[42], &C[2273]) : get(E[2].o->v[0], W[43], &C[2274])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[2275]), S(W[45]))) ? (((num(E[3].o->v[0]) < js_len(E[4]))) ? js_call(E[5], 3, Vs({ get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[503], &C[2276]), E[3].o->v[0], N(js_len(E[4])) })) : get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[503], &C[2277])) : js_call(E[5], 3, Vs({ idx(get(js_call(E[7].o->v[0], 0, nullptr), W[357], &C[2278]), get(idx(get(E[8].o->v[0], W[812], &C[2279]), get(js_call(E[7].o->v[0], 0, nullptr), W[356], &C[2280])), W[352], &C[2281])), get(idx(get(E[8].o->v[0], W[812], &C[2282]), get(js_call(E[7].o->v[0], 0, nullptr), W[356], &C[2283])), W[352], &C[2284]), N(js_len(get(js_call(E[7].o->v[0], 0, nullptr), W[357], &C[2285]))) }))));
}
static V w541(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b541(E)); }
/* a function, avatar-round.js:119 */
static V b555(V *E) {
return get(E[0].o->v[0], W[812], &C[2286]);
return UNDEF;
}
static V w555(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b555(E)); }
/* a function, avatar-round.js:119 */
static V b556(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[356], &C[2287]);
return UNDEF;
}
static V w556(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b556(E)); }
/* a function, avatar-round.js:119 */
static V b557(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w557(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b557(E)); }
/* a function, avatar-round.js:119 */
static V b558(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[356], &C[2288]);
return UNDEF;
}
static V w558(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b558(E)); }
/* a function, avatar-round.js:120 */
static V b559(V *E, V av_3793) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_3793 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[356], &C[2289]), S(W[42])))) { bset(E[3].o, js_arr(Vs({ av_3793 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w559(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b559(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:120 */
static bool b561(V *E, V s_3796) {
return (eq(get(s_3796, W[356], &C[2290]), E[0]));
}
static V w561(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b561(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:120 */
static V b560(V *E, V id_3794, V a_3795) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, NUL_());
bset(E[2].o, js_mcall(E[3].o->v[0], W[995], M_findIndex, 1, Vs({ js_fn(w561, Vs({ id_3794 }), 1) })));
(void)js_call(E[4].o->v[0], 2, Vs({ E[2].o->v[0], a_3795 }));
return UNDEF;
}
static V w560(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b560(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:121 */
static bool b563(V *E, V m_3798) {
return (eq(get(m_3798, W[356], &C[2292]), E[0]));
}
static V w563(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b563(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:121 */
static V b562(V *E, V id_3797) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[356], &C[2291]), S(W[45])))) { bset(E[2].o, val(({ auto t_3853 = (js_len(E[4].o->v[0]) - (float)(1)); bset(E[3].o, val(t_3853)); t_3853; })));
bset(E[5].o, NUL_());
bset(E[6].o, S(W[25])); }
(void)js_call(E[7].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_3797)), S(W[693]))) ? N((num(js_add(js_len(E[8]), id_3797)) - (float)(1))) : js_mcall(E[8], W[995], M_findIndex, 1, Vs({ js_fn(w563, Vs({ id_3797 }), 1) }))) }));
return UNDEF;
}
static V w562(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b562(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:121 */
static V b564(V *E, V v_3799) {
set(E[0].o->v[0], W[143], v_3799, &C[2293]);
return UNDEF;
}
static V w564(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b564(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:121 */
static V b565(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[503], &C[2294]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w565(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b565(E)); }
/* a function, avatar-round.js:5 */
static V b501(V p_3800) {
Obj *opt_3540 = box(p_3800); Obj *P_3541 = box(UNDEF); Obj *Y_3542 = box(UNDEF); Obj *V_3543 = box(UNDEF); Obj *M_3544 = box(UNDEF); Obj *cl_3545 = box(UNDEF); Obj *mix_3546 = box(UNDEF); Obj *soft_3547 = box(UNDEF); Obj *LIGHT_3548 = box(UNDEF); Obj *DARK_3549 = box(UNDEF); Obj *FACE_3550 = box(UNDEF); Obj *T_3551 = box(UNDEF); Obj *L_3552 = box(UNDEF); Obj *STOPS_3553 = box(UNDEF); Obj *g_3556 = box(UNDEF); Obj *B_3557 = box(UNDEF); Obj *R_3558 = box(UNDEF); Obj *at_3559 = box(UNDEF); Obj *attr_3560 = box(UNDEF); Obj *cam_3561 = box(UNDEF); Obj *down_3562 = box(UNDEF); Obj *slide_3563 = box(UNDEF); Obj *goal_3564 = box(UNDEF); Obj *tw_3565 = box(UNDEF); Obj *shown_3566 = box(UNDEF); Obj *moveNo_3567 = box(UNDEF); Obj *people_3568 = box(UNDEF); Obj *who_3569 = box(UNDEF); Obj *strip_3571 = box(UNDEF); Obj *words_3572 = box(UNDEF); Obj *row_3573 = box(UNDEF); Obj *wide_3574 = box(UNDEF); Obj *run_3575 = box(UNDEF); Obj *look_3576 = box(UNDEF); Obj *clock_3577 = box(UNDEF); Obj *meet_3578 = box(UNDEF); Obj *turn_3579 = box(UNDEF); Obj *said_3580 = box(UNDEF); Obj *life_3581 = box(UNDEF); Obj *idle_3582 = box(UNDEF); Obj *stop_3583 = box(UNDEF); Obj *part_3584 = box(UNDEF); Obj *isPart_3585 = box(UNDEF); Obj *tell_3586 = box(UNDEF); Obj *moveOf_3587 = box(UNDEF); Obj *fix_3588 = box(UNDEF); Obj *person_3589 = box(UNDEF); Obj *beside_3590 = box(UNDEF); Obj *wear_3591 = box(UNDEF); Obj *take_3592 = box(UNDEF); Obj *play_3593 = box(UNDEF); Obj *start_3594 = box(UNDEF); Obj *go_3595 = box(UNDEF); Obj *anyone_3596 = box(UNDEF); Obj *last__3597 = box(UNDEF); Obj *to_3598 = box(UNDEF); Obj *roll_3599 = box(UNDEF); Obj *widths_3600 = box(UNDEF); Obj *next__3601 = box(UNDEF); Obj *GOES_3602 = box(UNDEF); Obj *FLICK_3603 = box(UNDEF); Obj *toBody_3604 = box(UNDEF); Obj *whole_3605 = box(UNDEF); Obj *WIDE_3606 = box(UNDEF); Obj *LONG_3607 = box(UNDEF); Obj *STEP_3608 = box(UNDEF); Obj *colors_3609 = box(UNDEF); Obj *isColor_3610 = box(UNDEF); Obj *cKey_3611 = box(UNDEF); Obj *settle_3612 = box(UNDEF); Obj *aim_3616 = box(UNDEF); Obj *tap_3617 = box(UNDEF); Obj *text_3619 = box(UNDEF); Obj *name_3621 = box(UNDEF); Obj *where_3622 = box(UNDEF); Obj *step_3623 = box(UNDEF); Obj *api_3625 = box(UNDEF); bset(beside_3590, js_fn(w511, Vs({ O(stop_3583), O(who_3569), O(people_3568), O(B_3557), O(person_3589), O(part_3584), O(P_3541) }), 7)); bset(wear_3591, js_fn(w512, Vs({ O(B_3557) }), 1)); bset(take_3592, js_fn(w513, Vs({ O(stop_3583), O(play_3593), O(moveNo_3567), O(beside_3590), O(who_3569), O(wear_3591), O(shown_3566), O(tell_3586) }), 8)); bset(play_3593, js_fn(w514, Vs({ O(moveNo_3567), O(fix_3588), O(moveOf_3587), O(start_3594), O(shown_3566), O(tell_3586) }), 6)); bset(go_3595, js_fn(w516, Vs({ O(stop_3583), O(at_3559), O(cl_3545), O(STOPS_3553), O(attr_3560), O(shown_3566), O(slide_3563), O(goal_3564), O(tw_3565), O(said_3580), O(start_3594), O(moveOf_3587), O(moveNo_3567), O(B_3557), O(idle_3582), O(people_3568), O(who_3569), O(tell_3586) }), 18)); bset(anyone_3596, js_fn(w517, Vs({ O(settle_3612), O(P_3541), O(at_3559), O(attr_3560), O(run_3575), O(slide_3563), O(tw_3565), O(shown_3566), O(people_3568), O(who_3569), O(wear_3591), O(meet_3578), O(L_3552), O(turn_3579), O(B_3557), O(M_3544), O(idle_3582), O(tell_3586) }), 18)); bset(to_3598, js_fn(w520, Vs({ O(run_3575), O(cl_3545), O(last__3597) }), 3)); bset(roll_3599, js_fn(w521, Vs({ O(row_3573), O(cl_3545), O(last__3597), O(at_3559), O(go_3595) }), 5)); bset(widths_3600, js_fn(w522, Vs({ O(L_3552), O(R_3558), O(g_3556), O(FACE_3550), O(wide_3574), O(STOPS_3553) }), 6)); bset(settle_3612, js_fn(w531, Vs({ O(goal_3564), O(slide_3563), O(tw_3565), O(take_3592) }), 4)); V press_3613 = js_fn(w532, Vs({ O(run_3575), O(at_3559), O(settle_3612), O(meet_3578), O(down_3562), O(clock_3577), O(row_3573), O(isPart_3585), O(attr_3560), O(isColor_3610), O(B_3557), O(part_3584), O(cKey_3611), O(aim_3616) }), 14); (void)press_3613; V drag_3614 = js_fn(w533, Vs({ O(aim_3616), O(down_3562), O(clock_3577), O(B_3557), O(toBody_3604), O(row_3573), O(roll_3599), O(cl_3545), O(GOES_3602), O(R_3558), O(last__3597), O(attr_3560), O(beside_3590), O(slide_3563), O(stop_3583), O(whole_3605), O(tw_3565), O(Y_3542), O(isColor_3610), O(colors_3609), O(STEP_3608), O(strip_3571), O(part_3584), O(cKey_3611), O(wear_3591), O(P_3541), O(tell_3586), O(LONG_3607) }), 28); (void)drag_3614; V end_3615 = js_fn(w534, Vs({ O(down_3562), O(stop_3583), O(shown_3566), O(B_3557), O(cl_3545), O(cam_3561), O(row_3573), O(run_3575), O(tap_3617), O(GOES_3602), O(R_3558), O(FLICK_3603), O(to_3598), O(attr_3560), O(strip_3571), O(slide_3563), O(beside_3590), O(goal_3564), O(WIDE_3606) }), 19); (void)end_3615; bset(tap_3617, js_fn(w536, Vs({ O(L_3552), O(R_3558), O(anyone_3596), O(opt_3540), O(said_3580), O(words_3572), O(attr_3560), O(shown_3566), O(tell_3586), O(wide_3574), O(at_3559), O(last__3597), O(next__3601), O(to_3598), O(isPart_3585), O(isColor_3610), O(wear_3591), O(P_3541), O(B_3557), O(part_3584), O(cl_3545), O(LONG_3607), O(cKey_3611), O(STEP_3608), O(colors_3609), O(stop_3583), O(start_3594), O(moveOf_3587), O(moveNo_3567), O(M_3544), O(idle_3582) }), 31)); V key_3618 = js_fn(w538, Vs({ O(settle_3612), O(to_3598), O(run_3575), O(at_3559), O(attr_3560), O(beside_3590), O(stop_3583), O(take_3592), O(tw_3565), O(Y_3542), O(B_3557), O(slide_3563), O(goal_3564), O(WIDE_3606), O(isColor_3610), O(wear_3591), O(P_3541), O(part_3584), O(cl_3545), O(cKey_3611), O(colors_3609), O(tell_3586) }), 22); (void)key_3618; bset(text_3619, js_fn(w539, Vs({ O(g_3556), O(FACE_3550) }), 2)); bset(where_3622, js_fn(w542, Vs({ O(down_3562), O(B_3557), O(meet_3578), O(stop_3583), O(isPart_3585), O(R_3558), O(V_3543), O(attr_3560) }), 8)); bset(step_3623, js_fn(w543, Vs({ O(B_3557), O(stop_3583), O(clock_3577), O(shown_3566), O(meet_3578), O(said_3580), O(turn_3579), O(down_3562), O(L_3552), O(R_3558), O(row_3573), O(run_3575), O(toBody_3604), O(roll_3599), O(goal_3564), O(slide_3563), O(settle_3612), O(attr_3560), O(tw_3565), O(life_3581), O(look_3576), O(cam_3561), O(where_3622), O(people_3568), O(mix_3546) }), 25)); V paint_3624 = js_fn(w544, Vs({ O(cam_3561), O(step_3623), O(g_3556), O(R_3558), O(LIGHT_3548), O(wide_3574), O(widths_3600), O(stop_3583), O(slide_3563), O(whole_3605), O(tw_3565), O(V_3543), O(B_3557), O(WIDE_3606), O(part_3584), O(meet_3578), O(cl_3545), O(L_3552), O(said_3580), O(down_3562), O(shown_3566), O(row_3573), O(at_3559), O(DARK_3549), O(last__3597), O(mix_3546), O(text_3619), O(STOPS_3553), O(FACE_3550), O(T_3551), O(name_3621), O(opt_3540), O(soft_3547), O(turn_3579), O(words_3572), O(isPart_3585), O(P_3541), O(attr_3560), O(isColor_3610), O(colors_3609), O(cKey_3611), O(strip_3571), O(STEP_3608) }), 43); (void)paint_3624; 
bset(opt_3540, ({ auto t_3839 = opt_3540->v[0]; tru(t_3839) ? t_3839 : js_objlit(nullptr, nullptr, 0); }));
bset(P_3541, get(js_global("window"), W[685], &C[2236]));
bset(Y_3542, get(js_global("window"), W[876], &C[2237]));
bset(V_3543, get(js_global("window"), W[669], &C[2238]));
bset(M_3544, get(js_global("window"), W[799], &C[2239]));
V t_3840 = Y_3542->v[0]; bset(cl_3545, get(t_3840, W[873], &C[2240])); bset(mix_3546, get(t_3840, W[872], &C[2241])); bset(soft_3547, get(t_3840, W[874], &C[2242]));
bset(LIGHT_3548, get(V_3543->v[0], W[980], &C[2243]));
bset(DARK_3549, get(V_3543->v[0], W[979], &C[2244]));
bset(FACE_3550, S(W[1020]));
bset(T_3551, ({ V t_3844 = js_objlit(nullptr, nullptr, 0); js_put(t_3844, W[42], S(W[8])); js_put(t_3844, W[43], S(W[9])); js_put(t_3844, W[44], S(W[10])); js_put(t_3844, W[45], S(W[11])); js_put(t_3844, W[46], S(W[12])); js_put(t_3844, W[13], S(W[13])); js_put(t_3844, W[47], S(W[14])); js_put(t_3844, W[48], S(W[15])); js_assign(t_3844, get(opt_3540->v[0], W[53], &C[2245])); t_3844; }));
bset(L_3552, ({ V t_3845 = js_objlit(nullptr, nullptr, 0); js_put(t_3845, W[57], N((-0.86f))); js_put(t_3845, W[58], N(0.122f)); js_put(t_3845, W[59], N(0.072f)); js_put(t_3845, W[60], N(0.52f)); js_put(t_3845, W[61], N(0.115f)); js_put(t_3845, W[62], N((-0.725f))); js_put(t_3845, W[63], N(0.076f)); js_put(t_3845, W[64], N(1.82f)); js_put(t_3845, W[65], N((-2.455f))); js_put(t_3845, W[66], js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4)); js_put(t_3845, W[67], N(0.595f)); js_put(t_3845, W[68], N(0.146f)); js_put(t_3845, W[69], N(0.074f)); js_put(t_3845, W[70], N((-0.76f))); js_put(t_3845, W[71], js_arr(Vs({ N((-0.06f)), N(0.33f) }), 2)); js_put(t_3845, W[50], N(0.19f)); js_put(t_3845, W[72], N(0.2f)); js_put(t_3845, W[73], N((float)(360))); js_put(t_3845, W[74], N(0.5f)); js_put(t_3845, W[46], js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2)); js_put(t_3845, W[75], N(0.07f)); js_put(t_3845, W[76], N(0.068f)); js_put(t_3845, W[77], N(0.2f)); js_put(t_3845, W[47], js_arr(Vs({ N((-0.74f)), N((-0.43f)) }), 2)); js_put(t_3845, W[78], N(0.1f)); js_put(t_3845, W[79], N(0.35f)); js_put(t_3845, W[80], N(0.068f)); js_put(t_3845, W[81], N(0.2f)); js_put(t_3845, W[82], N(2.6f)); js_put(t_3845, W[83], N(0.07f)); js_put(t_3845, W[84], N(1.06f)); js_put(t_3845, W[85], N(1.8f)); js_put(t_3845, W[86], N((float)(4))); js_assign(t_3845, get(opt_3540->v[0], W[116], &C[2246])); t_3845; }));
bset(STOPS_3553, ({ V t_3846 = js_arr(nullptr, 0); js_push(t_3846, js_objlit(KT[355], Vs({ S(W[42]), get(T_3551->v[0], W[44], &C[2247]), js_arr(Vs({ S(W[501]) }), 1), js_arr(Vs({ S(W[25]) }), 1) }), 4)); js_push_all(t_3846, get(P_3541->v[0], W[671], &C[2248])); js_push(t_3846, js_objlit(KT[355], Vs({ S(W[45]), get(T_3551->v[0], W[45], &C[2249]), js_arr(Vs({ S(W[501]) }), 1), js_arr(Vs({ S(W[25]) }), 1) }), 4)); t_3846; }));
V ORDER_3554 = js_arr(Vs({ S(W[695]), S(W[722]), S(W[741]), S(W[736]), S(W[703]) }), 5); (void)ORDER_3554;
V MOVES_3555 = js_mcall(ORDER_3554, W[438], M_flatMap, 1, Vs({ js_fn(w502, Vs({ O(M_3544) }), 1) })); (void)MOVES_3555;
bset(g_3556, NUL_());
bset(B_3557, js_mcall(Y_3542->v[0], W[863], M_none, 1, Vs({ ({ auto t_3847 = get(opt_3540->v[0], W[54], &C[2252]); tru(t_3847) ? t_3847 : js_mcall(P_3541->v[0], W[678], M_none, 0, nullptr); }) })));
bset(R_3558, val(180));
bset(at_3559, ((eq(get(opt_3540->v[0], W[103], &C[2253]), UNDEF)) ? N((float)(1)) : get(opt_3540->v[0], W[103], &C[2254])));
bset(attr_3560, S(W[25]));
bset(cam_3561, NUL_());
bset(down_3562, NUL_());
bset(slide_3563, val(0));
bset(goal_3564, NUL_());
bset(tw_3565, NUL_());
bset(shown_3566, val(0));
bset(moveNo_3567, val(0));
bset(people_3568, js_arr(Vs({ NUL_() }), 1));
bset(who_3569, val(0));
int last_3570 = 0; (void)last_3570;
bset(strip_3571, val(0));
bset(words_3572, js_arr(nullptr, 0));
bset(row_3573, val(0));
bset(wide_3574, NUL_());
bset(run_3575, NUL_());
bset(look_3576, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_3577, val(0));
bset(meet_3578, val(0));
bset(turn_3579, val(0));
bset(said_3580, val(0));
bset(life_3581, js_mcall(get(js_global("window"), W[985], &C[2255]), W[984], M_none, 0, nullptr));
bset(idle_3582, js_mcall(M_3544->v[0], W[796], M_none, 1, Vs({ S(W[701]) })));
bset(stop_3583, js_fn(w504, Vs({ O(STOPS_3553), O(at_3559) }), 2));
bset(part_3584, js_fn(w505, Vs({ O(P_3541), O(at_3559) }), 2));
bset(isPart_3585, js_fn(w506, Vs({ O(at_3559), O(P_3541) }), 2));
bset(tell_3586, js_fn(w507, Vs({ O(opt_3540), O(api_3625) }), 2));
(void)js_mcall(B_3557->v[0], W[826], M_none, 1, Vs({ idle_3582->v[0] }));
(void)js_mcall(B_3557->v[0], W[174], M_none, 1, Vs({ N(0.05f) }));
bset(row_3573, at_3559->v[0]);
bset(moveOf_3587, js_fn(w508, Vs({ MOVES_3555, O(M_3544) }), 2));
bset(fix_3588, js_fn(w509, Vs({ MOVES_3555 }), 1));
bset(person_3589, js_fn(w510, Vs({ O(people_3568), O(P_3541) }), 2));




bset(start_3594, js_fn(w515, Vs({ O(B_3557) }), 1));


bset(last__3597, val((js_len(STOPS_3553->v[0]) - (float)(1))));



bset(next__3601, js_fn(w524, Vs({ O(wide_3574), O(L_3552), O(R_3558) }), 3));
bset(GOES_3602, val(0.3f));
bset(FLICK_3603, val(0.4f));
bset(toBody_3604, js_fn(w525, Vs({ O(R_3558), O(cam_3561) }), 2));
bset(whole_3605, js_fn(w526, Vs({ O(stop_3583) }), 1));
bset(WIDE_3606, js_fn(w527, Vs({ O(R_3558) }), 1));
bset(LONG_3607, val(((num(idx(get(L_3552->v[0], W[71], &C[2268]), 1)) - num(idx(get(L_3552->v[0], W[71], &C[2269]), 0))) * num(R_3558->v[0]))));
bset(STEP_3608, val((num(get(L_3552->v[0], W[72], &C[2270])) * num(R_3558->v[0]))));
bset(colors_3609, js_fn(w528, Vs({ O(P_3541), O(part_3584), O(attr_3560) }), 3));
bset(isColor_3610, js_fn(w529, Vs({ O(attr_3560) }), 1));
bset(cKey_3611, js_fn(w530, Vs({ O(attr_3560) }), 1));




bset(aim_3616, js_fn(w535, Vs({ O(look_3576), O(R_3558) }), 2));



V nth_3620 = js_fn(w540, Vs({ O(T_3551) }), 1); (void)nth_3620;
bset(name_3621, js_fn(w541, Vs({ O(stop_3583), O(who_3569), O(T_3551), O(moveNo_3567), MOVES_3555, nth_3620, O(moveOf_3587), O(part_3584), O(B_3557) }), 9));



bset(api_3625, ({ V t_3852 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w555, Vs({ O(B_3557) }), 1); g_.t = T_GET; js_put(t_3852, W[54], g_); } { V g_ = js_fn(w556, Vs({ O(stop_3583) }), 1); g_.t = T_GET; js_put(t_3852, W[993], g_); } { V g_ = js_fn(w557, Vs({ O(attr_3560) }), 1); g_.t = T_GET; js_put(t_3852, W[1022], g_); } { V g_ = js_fn(w558, Vs({ O(moveOf_3587), O(moveNo_3567) }), 2); g_.t = T_GET; js_put(t_3852, W[45], g_); } js_put(t_3852, W[1023], MOVES_3555); js_put(t_3852, W[354], B_3557->v[0]); js_put(t_3852, W[825], js_fn(w559, Vs({ O(settle_3612), O(wear_3591), O(stop_3583), O(people_3568), O(tell_3586) }), 5)); js_put(t_3852, W[224], js_fn(w560, Vs({ O(settle_3612), O(run_3575), O(row_3573), O(STOPS_3553), O(go_3595) }), 5)); js_put(t_3852, W[1024], anyone_3596->v[0]); js_put(t_3852, W[826], js_fn(w562, Vs({ O(settle_3612), O(stop_3583), O(at_3559), O(row_3573), O(STOPS_3553), O(run_3575), O(attr_3560), O(play_3593), MOVES_3555 }), 9)); js_put(t_3852, W[143], js_fn(w564, Vs({ O(B_3557) }), 1)); js_put(t_3852, W[1025], press_3613); js_put(t_3852, W[832], drag_3614); js_put(t_3852, W[225], end_3615); js_put(t_3852, W[1026], aim_3616->v[0]); js_put(t_3852, W[1027], key_3618); js_put(t_3852, W[174], step_3623->v[0]); js_put(t_3852, W[350], paint_3624); { V g_ = js_fn(w565, Vs({ O(stop_3583), O(name_3621) }), 2); g_.t = T_GET; js_put(t_3852, W[51], g_); } t_3852; }));
return api_3625->v[0];
return UNDEF;
}
static V w501(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b501((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s566(void) {
set(js_global("window"), W[1028], js_fn(w501, nullptr, 0), &C[2295]);

}
/* kept, circle-avatar.js:6 */
static V b569(V *E) {
{ return js_mcall(get(js_global("window"), W[685], &C[2308]), W[684], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[1030], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w569(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b569(E)); }
/* keep, circle-avatar.js:6 */
static V b570(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[1031], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[685], &C[2309]), W[683], M_none, 1, Vs({ get(E[1].o->v[0], W[54], &C[2310]) })) })); }
return UNDEF;
}
static V w570(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b570(E)); }
/* a function, circle-avatar.js:7 */
static V b572(V *E) {
return js_mcall(E[0], W[48], M_none, 0, nullptr);
}
static V w572(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b572(E)); }
/* a function, circle-avatar.js:7 */
static V b573(V *E) {
(void)js_call(E[0], 0, nullptr);
(void)js_mcall(E[1], W[47], M_none, 0, nullptr);
return UNDEF;
}
static V w573(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b573(E)); }
/* open, circle-avatar.js:7 */
static V b571(V *E) {
return ({ auto t_3904 = E[0].o->v[0]; tru(t_3904) ? t_3904 : ({ auto t_3905 = js_mcall(js_global("window"), W[1028], M_none, 1, Vs({ js_objlit(KT[357], Vs({ ({ auto t_3906 = js_call(E[1], 0, nullptr); tru(t_3906) ? t_3906 : js_mcall(get(js_global("window"), W[685], &C[2311]), W[678], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3], js_fn(w572, Vs({ E[4] }), 1), js_fn(w573, Vs({ E[5], E[4] }), 2) }), 7) })); bset(E[0].o, t_3905); t_3905; }); });
}
static V w571(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b571(E)); }
/* at, circle-avatar.js:7 */
static V b574(V *E, float x_3866, float y_3867) {
V t_3907 = js_mcall(E[0], W[1032], M_none, 0, nullptr); V cx_3868 = get(t_3907, W[1033], &C[2312]); (void)cx_3868; V cy_3869 = get(t_3907, W[1034], &C[2313]); (void)cy_3869; V R_3870 = get(t_3907, W[688], &C[2314]); (void)R_3870;
return js_arr(Vs({ N((((x_3866 - num(cx_3868)) / num(R_3870)) * (float)(180))), N((((y_3867 - num(cy_3869)) / num(R_3870)) * (float)(180))) }), 2);
return UNDEF;
}
static V w574(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b574(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b576(V *E, V x_3871, float cx_3872, float cy_3873, float R_3874) {
(void)js_mcall(x_3871, W[255], M_save, 0, nullptr);
(void)js_mcall(x_3871, W[324], M_translate, 2, Vs({ N((cx_3872 - R_3874)), N((cy_3873 - R_3874)) }));
(void)js_mcall(x_3871, W[326], M_scale, 2, Vs({ N((R_3874 / (float)(180))), N((R_3874 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[350], M_none, 1, Vs({ x_3871 }));
(void)js_mcall(x_3871, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w576(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b576(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b578(V *E, V p_3877, V q_3878) {
return js_mcall(E[0].o->v[0], W[832], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_3877, q_3878 })) }));
}
static V w578(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b578(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b579(V *E) {
(void)js_mcall(E[0].o->v[0], W[225], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w579(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b579(E)); }
/* a function, circle-avatar.js:10 */
static V b577(V *E, V x_3875, V y_3876) {
(void)({ V t_3911 = js_call(E[0], 0, nullptr); js_mcall(t_3911, W[1025], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_3875, y_3876 })) })); });
return js_objlit(KT[358], Vs({ js_fn(w578, Vs({ O(E[2].o), E[1] }), 2), js_fn(w579, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w577(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b577(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b580(V *E, V dt_3879) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[174], M_none, 1, Vs({ dt_3879 }));
return (true);
return 0;
}
static V w580(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b580(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b581(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[225], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w581(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b581(E)); }
/* page, circle-avatar.js:8 */
static V b575(V *E) {
return js_objlit(KT[359], Vs({ B(true), S(W[437]), B(true), js_arr(nullptr, 0), js_fn(w576, Vs({ E[0] }), 1), js_fn(w577, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w580, Vs({ E[0] }), 1), js_fn(w581, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w575(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b575(E)); }
/* a function, circle-avatar.js:15 */
static V b583(V *E) {
return js_mcall(E[0], W[1040], M_none, 0, nullptr);
}
static V w583(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b583(E)); }
/* a function, circle-avatar.js:15 */
static bool b584(V *E) {
return ((num(js_mcall(E[0], W[1041], M_none, 0, nullptr)) > (float)(0)));
}
static V w584(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b584(E)); }
/* a function, circle-avatar.js:15 */
static V b585(V *E, V dt_3881) {
return js_mcall(E[0], W[1042], M_none, 1, Vs({ dt_3881 }));
}
static V w585(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b585(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:15 */
static V b586(V *E) {
return js_mcall(E[0], W[1043], M_none, 0, nullptr);
}
static V w586(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b586(E)); }
/* a function, circle-avatar.js:15 */
static V b587(V *E) {
return js_mcall(E[0], W[1044], M_none, 0, nullptr);
}
static V w587(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b587(E)); }
/* a function, circle-avatar.js:15 */
static V b588(V *E) {
return js_mcall(E[0], W[1045], M_none, 0, nullptr);
}
static V w588(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b588(E)); }
/* a function, circle-avatar.js:15 */
static V b589(V *E) {
return js_mcall(E[0], W[1046], M_none, 0, nullptr);
}
static V w589(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b589(E)); }
/* a function, circle-avatar.js:15 */
static V b590(V *E, V g_3882, V him_3883) {
(void)js_mcall(g_3882, W[255], M_save, 0, nullptr);
(void)js_mcall(g_3882, W[324], M_translate, 2, Vs({ js_mcall(E[0], W[1047], M_none, 0, nullptr), js_mcall(E[0], W[1048], M_none, 0, nullptr) }));
(void)js_mcall(g_3882, W[325], M_rotate, 1, Vs({ js_mcall(E[0], W[1049], M_none, 0, nullptr) }));
(void)js_mcall(g_3882, W[326], M_scale, 2, Vs({ js_mcall(E[0], W[1050], M_none, 0, nullptr), js_mcall(E[0], W[1050], M_none, 0, nullptr) }));
(void)js_mcall(g_3882, W[324], M_translate, 2, Vs({ N((float)(0)), N((-num(js_mcall(E[0], W[1051], M_none, 0, nullptr)))) }));
(void)js_call(him_3883, 1, Vs({ g_3882 }));
(void)js_mcall(g_3882, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w590(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b590(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b591(V *E, V him_3884) {
V q_3885 = js_mcall(get(js_global("window"), W[1039], &C[2316]), W[1052], M_none, 2, Vs({ him_3884, get(E[0], W[1053], &C[2317]) })); (void)q_3885;
bset(E[1].o, (tru(q_3885) ? js_mcall(js_global("window"), W[1039], M_none, 2, Vs({ get(q_3885, W[162], &C[2318]), get(q_3885, W[871], &C[2319]) })) : NUL_()));
return UNDEF;
}
static V w591(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b591(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static bool b592(V *E) {
return !!tru(E[0].o->v[0]);
}
static V w592(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b592(E)); }
/* a function, circle-avatar.js:16 */
static V b593(V *E, V dt_3886) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[174], M_none, 1, Vs({ dt_3886 }));
if (tru(get(E[0].o->v[0], W[1054], &C[2320]))) { bset(E[0].o, NUL_()); } }
return UNDEF;
}
static V w593(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b593(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b594(V *E) {
bset(E[0].o, NUL_());
return UNDEF;
}
static V w594(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b594(E)); }
/* a function, circle-avatar.js:16 */
static V b595(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1055], &C[2321]), 0) : N((float)(0)));
}
static V w595(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b595(E)); }
/* a function, circle-avatar.js:16 */
static V b596(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1055], &C[2322]), 1) : N((float)(0)));
}
static V w596(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b596(E)); }
/* a function, circle-avatar.js:16 */
static V b597(V *E) {
return (tru(E[0].o->v[0]) ? get(E[0].o->v[0], W[1056], &C[2323]) : N((float)(9)));
}
static V w597(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b597(E)); }
/* a function, circle-avatar.js:16 */
static V b598(V *E, V g_3887, V him_3888) {
V m_3889 = js_mcall(g_3887, W[1057], M_none, 0, nullptr); (void)m_3889;
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[350], M_none, 4, Vs({ g_3887, N(hyp(num(get(m_3889, W[878], &C[2324])), num(get(m_3889, W[686], &C[2325])))), him_3888, get(E[1], W[1053], &C[2326]) })); } else { (void)js_call(him_3888, 1, Vs({ g_3887 })); }
return UNDEF;
}
static V w598(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b598(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* across, circle-avatar.js:14 */
static V b582(V *E) {
if (!tru(get(js_global("window"), W[1039], &C[2315]))) { return js_objlit(KT[360], Vs({ js_fn(w583, Vs({ E[0] }), 1), js_fn(w584, Vs({ E[0] }), 1), js_fn(w585, Vs({ E[0] }), 1), js_fn(w586, Vs({ E[0] }), 1), js_fn(w587, Vs({ E[0] }), 1), js_fn(w588, Vs({ E[0] }), 1), js_fn(w589, Vs({ E[0] }), 1), js_fn(w590, Vs({ E[0] }), 1) }), 8); }
Obj *b_3880 = box(NUL_());
return js_objlit(KT[360], Vs({ js_fn(w591, Vs({ E[0], O(b_3880) }), 2), js_fn(w592, Vs({ O(b_3880) }), 1), js_fn(w593, Vs({ O(b_3880) }), 1), js_fn(w594, Vs({ O(b_3880) }), 1), js_fn(w595, Vs({ O(b_3880) }), 1), js_fn(w596, Vs({ O(b_3880) }), 1), js_fn(w597, Vs({ O(b_3880) }), 1), js_fn(w598, Vs({ O(b_3880), E[0] }), 2) }), 8);
return UNDEF;
}
static V w582(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b582(E)); }
/* a function, circle-avatar.js:19 */
static V b600(V *E, V q_3895) {
return js_mcall(E[0], W[296], M_none, 1, Vs({ q_3895 }));
}
static V w600(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b600(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:19 */
static bool b601() {
return (false);
}
static V w601(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b601()); }
/* a function, circle-avatar.js:20 */
static V b603(V *E) {
return js_mcall(E[0], W[331], M_none, 0, nullptr);
}
static V w603(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b603(E)); }
/* a function, circle-avatar.js:20 */
static V b604(V *E) {
return js_mcall(E[0], W[332], M_none, 0, nullptr);
}
static V w604(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b604(E)); }
/* a function, circle-avatar.js:20 */
static V b605(V *E) {
return js_mcall(E[0], W[347], M_none, 0, nullptr);
}
static V w605(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b605(E)); }
/* a function, circle-avatar.js:20 */
static V b606(V *E) {
return js_mcall(E[0], W[348], M_none, 0, nullptr);
}
static V w606(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b606(E)); }
/* a function, circle-avatar.js:20 */
static V b607(V *E) {
return js_mcall(E[0], W[349], M_none, 0, nullptr);
}
static V w607(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b607(E)); }
/* make, circle-avatar.js:20 */
static V b602(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[225], M_none, 0, nullptr); }
bset(E[1].o, js_mcall(E[2], W[42], M_none, 0, nullptr));
bset(E[3].o, js_mcall(E[2], W[988], M_none, 0, nullptr));
V own_3896 = ({ auto t_3912 = js_call(E[4], 0, nullptr); tru(t_3912) ? t_3912 : js_mcall(get(js_global("window"), W[685], &C[2327]), W[678], M_none, 0, nullptr); }); (void)own_3896;
(void)js_mcall(E[2], W[315], M_none, 1, Vs({ js_mcall(js_global("window"), W[986], M_none, 1, Vs({ own_3896 })) }));
bset(E[0].o, js_mcall(js_global("window"), W[994], M_none, 1, Vs({ js_objlit(KT[362], Vs({ own_3896, E[1].o->v[0], js_mcall(E[2], W[192], M_none, 0, nullptr), E[3].o->v[0], js_fn(w603, Vs({ E[2] }), 1), js_fn(w604, Vs({ E[2] }), 1), js_mcall(E[2], W[191], M_none, 0, nullptr), js_fn(w605, Vs({ E[2] }), 1), js_fn(w606, Vs({ E[2] }), 1), js_fn(w607, Vs({ E[2] }), 1), E[5], get(E[2], W[992], &C[2328]), js_call(E[6], 0, nullptr) }), 13) })));
return UNDEF;
}
static V w602(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b602(E)); }
/* a function, circle-avatar.js:22 */
static bool b608(V *E, V dt_3897) {
if (((!eq(E[0].o->v[0], js_mcall(E[1], W[42], M_none, 0, nullptr))) || (!eq(E[2].o->v[0], js_mcall(E[1], W[988], M_none, 0, nullptr))))) { (void)js_call(E[3], 0, nullptr); }
(void)js_mcall(E[4].o->v[0], W[880], M_none, 1, Vs({ js_mcall(E[1], W[192], M_none, 0, nullptr) }));
(void)js_mcall(E[4].o->v[0], W[174], M_none, 1, Vs({ dt_3897 }));
return (true);
return 0;
}
static V w608(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b608(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:22 */
static V b609(V *E, V x_3898, float cx_3899, float cy_3900, float R_3901) {
(void)js_mcall(x_3898, W[255], M_save, 0, nullptr);
(void)js_mcall(x_3898, W[324], M_translate, 2, Vs({ N((cx_3899 - R_3901)), N((cy_3900 - R_3901)) }));
(void)js_mcall(x_3898, W[326], M_scale, 2, Vs({ N((R_3901 / (float)(180))), N((R_3901 / (float)(180))) }));
(void)js_mcall(E[0].o->v[0], W[350], M_none, 4, Vs({ x_3898, js_mcall(E[1], W[1058], M_none, 0, nullptr), js_mcall(E[1], W[1059], M_none, 0, nullptr), js_mcall(E[1], W[1060], M_none, 0, nullptr) }));
(void)js_mcall(x_3898, W[264], M_restore, 0, nullptr);
return UNDEF;
}
static V w609(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b609(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:22 */
static V b610() {

return UNDEF;
}
static V w610(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b610()); }
/* a function, circle-avatar.js:22 */
static V b611(V *E) {
return js_mcall(E[0].o->v[0], W[938], M_none, 0, nullptr);
}
static V w611(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b611(E)); }
/* stage, circle-avatar.js:18 */
static V b599(V *E) {
V FACE_3890 = js_mcall(js_global("window"), W[319], M_none, 1, Vs({ js_objlit(KT[361], Vs({ js_fn(w600, Vs({ E[0] }), 1), js_fn(w601, nullptr, 0) }), 2) })); (void)FACE_3890;
Obj *S_3891 = box(NUL_());
Obj *who_3892 = box(val(0));
Obj *clock_3893 = box(val(0));
V make_3894 = js_fn(w602, Vs({ O(S_3891), O(who_3892), E[0], O(clock_3893), E[1], FACE_3890, E[2] }), 7); (void)make_3894;
(void)js_call(make_3894, 0, nullptr);
return js_objlit(KT[363], Vs({ js_fn(w608, Vs({ O(who_3892), E[0], O(clock_3893), make_3894, O(S_3891) }), 5), js_fn(w609, Vs({ O(S_3891), E[0] }), 2), js_fn(w610, nullptr, 0), js_fn(w611, Vs({ O(S_3891) }), 1) }), 4);
return UNDEF;
}
static V w599(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b599(E)); }
/* a function, circle-avatar.js:24 */
static bool b612(V *E) {
return !!tru(js_call(E[0], 0, nullptr));
}
static V w612(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b612(E)); }
/* a function, circle-avatar.js:24 */
static V b613(V *E) {
{ return ({ auto t_3913 = js_mcall(js_global("localStorage"), W[1030], M_getItem, 1, Vs({ E[0] })); tru(t_3913) ? t_3913 : S(W[437]); }); }
return UNDEF;
}
static V w613(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b613(E)); }
/* a function, circle-avatar.js:24 */
static V b614(V *E) {
return js_mcall(js_global("window"), W[986], M_none, 1, Vs({ ({ auto t_3914 = js_call(E[0], 0, nullptr); tru(t_3914) ? t_3914 : js_mcall(get(js_global("window"), W[685], &C[2329]), W[678], M_none, 0, nullptr); }) }));
}
static V w614(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b614(E)); }
/* a function, circle-avatar.js:24 */
static V b615(V *E) {
return E[0].o->v[0];
}
static V w615(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b615(E)); }
/* a function, circle-avatar.js:3 */
static V b568(V api_3854) {

V KEY_3855 = S(W[1029]); (void)KEY_3855;
V T_3856 = get(get(get(get(js_global("window"), W[56], &C[2296]), W[55], &C[2297]), W[54], &C[2298]), W[53], &C[2299]); (void)T_3856;
V L_3857 = get(get(js_global("window"), W[248], &C[2300]), W[54], &C[2301]); (void)L_3857;
Obj *A_3858 = box(NUL_());
(void)({ V t_3902 = get(get(js_global("window"), W[685], &C[2302]), W[673], &C[2303]); js_assign(t_3902, get(T_3856, W[49], &C[2304])); t_3902; });
(void)({ V t_3903 = get(get(js_global("window"), W[685], &C[2305]), W[674], &C[2306]); js_assign(t_3903, get(T_3856, W[50], &C[2307])); t_3903; });
V kept_3859 = js_fn(w569, Vs({ KEY_3855 }), 1); (void)kept_3859;
V keep_3860 = js_fn(w570, Vs({ KEY_3855, O(A_3858) }), 2); (void)keep_3860;
V open_3861 = js_fn(w571, Vs({ O(A_3858), kept_3859, T_3856, L_3857, api_3854, keep_3860 }), 6); (void)open_3861;
V at_3862 = js_fn(w574, Vs({ api_3854 }), 1); (void)at_3862;
V page_3863 = js_fn(w575, Vs({ open_3861, at_3862, O(A_3858), keep_3860 }), 4); (void)page_3863;
V across_3864 = js_fn(w582, Vs({ api_3854 }), 1); (void)across_3864;
V stage_3865 = js_fn(w599, Vs({ api_3854, kept_3859, across_3864 }), 3); (void)stage_3865;
return js_objlit(KT[365], Vs({ js_objlit(KT[364], Vs({ page_3863, stage_3865 }), 2), stage_3865, js_fn(w612, Vs({ kept_3859 }), 1), js_fn(w613, Vs({ KEY_3855 }), 1), js_fn(w614, Vs({ kept_3859 }), 1), js_fn(w615, Vs({ O(A_3858) }), 1) }), 6);
return UNDEF;
}
static V w568(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b568((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s616(void) {
set(js_global("window"), W[1064], js_fn(w568, nullptr, 0), &C[2330]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 366; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s59(); s71(); s112(); s154(); s173(); s232(); s456(); s499(); s566(); s616(); }
extern const JsPart js_avatar = { WS, W, 1065, G, 249, start };
