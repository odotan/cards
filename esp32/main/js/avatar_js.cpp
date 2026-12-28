/* made by tools/js2cpp.mjs from shared/, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "style_y", "style_px", "arc_r", "arc_y", "words_y", "words_h", "words_px", "colors_y", "slider_y", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "whole_s", "SHARED_STYLES", "s", "c", "t", "body", "find", "id", "styles", "indexOf", "pal", "includes", "filter", "map", "Man", "face", "Round", "hair", "Windblown", "eyes", "Rings", "brows", "Soft", "nose", "Button", "mouth", "Smile", "beard", "None", "ears", "glasses", "phones", "Big round", "wear", "#D9483B", "hat", "shirt", "T-shirt", "#F4F6FB", "neck", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "hands", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "In the hand", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "part", "of", "sliders", "palette", "auto", "hand", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "h", "x", "b", "w", "n", "L", "R", "l", "r", "k", "mo", "y", "push", "o", "X", "air", "lin", "up", "off", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "e", "idle", "Stand", "Easy", "wave", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "front", "Front flip", "wheel", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "concat", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "fly", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "half", "thick", "limb", "q", "P", "over", "av", "D", "v", "speed", "held", "was", "fade", "strings", "hem", "left", "ghost", "next", "wild", "limpFor", "bones", "hang", "set", "play", "hangs", "kind", "u", "some", "f", "on", "at", "way", "step", "drag", "stiff", "wide", "top", "waist", "high", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "place", "sizes", "total", "out", "add", "sub", "dot", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "beginPath", "moveTo", "lineTo", "closePath", "lineWidth", "strokeStyle", "stroke", "fillStyle", "fill", "arc", "ellipse", "a", "K", "put", "see", "pt", "away", "save", "translate", "rotate", "scale", "restore", "reverse", "locks", "bob", "lock", "look", "curl", "mullet", "side", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "slice", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "line", "none", "thin", "sides", "plain", "rows", "crop", "tufts", "quiff", "quadraticCurveTo", "bezierCurveTo", "clip", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "fillRect", "#E9C25A", "rgba(200,211,234,.28)", "roundRect", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "forEach", "F", "C", "pop", "bare", "heel", "shaft", "butt", "lineCap", "round", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "low", "gi", "buttons", "collar", "sign", "heart", "dress", "#B98A22", "#D9A15E", "S", "lineJoin", "B", "by", "shade", "globalAlpha", "parted", "bowl", "full", "draw", "camera", "tint", "lum", "down", "DARK", "LIGHT", "PALE", "findIndex", "now", "axis", "trail", "v0", "c0", "shift", "to", "ArrowUp", "ArrowDown", "ArrowRight", " ", "px ", "font", "center", "textAlign", "middle", "textBaseline", "fillText", "vibrate", "rgba(200,211,234,.72)", "600 ", "measureText", "width", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "bottom", "Extras", "Inter, -apple-system, system-ui, sans-serif", "stop", "attr", "MOVES", "go", "anyone", "press", "end", "aim", "key", "paint", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[834];
JS_OUT static const Str *KT_[1574]; JS_OUT static const Str **KT[294];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 22, 23, 24, 25, 26, 27, 28, 29, 30, 6, 23, 24, 25, 26, 27, 28, 7, 39, 40, 41, 42, 43, 44, 45, 3, 46, 47, 48, 1, 49, 1, 50, 18, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 43, 65, 66, 67, 68, 1, 71, 1, 72, 19, 73, 83, 85, 87, 89, 91, 93, 95, 97, 98, 99, 103, 104, 107, 109, 112, 114, 116, 117, 1, 70, 3, 70, 71, 23, 5, 223, 85, 87, 224, 101, 5, 225, 226, 227, 228, 229, 7, 75, 233, 234, 78, 235, 44, 76, 5, 75, 233, 234, 44, 76, 6, 75, 233, 234, 78, 44, 76, 7, 75, 233, 124, 234, 78, 44, 76, 21, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 30, 411, 412, 413, 414, 43, 415, 416, 417, 29, 22, 12, 419, 420, 70, 421, 422, 423, 424, 425, 426, 427, 428, 429, 4, 436, 424, 425, 419, 5, 75, 233, 441, 442, 443, 21, 419, 420, 444, 424, 425, 426, 427, 421, 70, 422, 423, 430, 445, 432, 433, 428, 446, 429, 436, 434, 435, 2, 424, 425, 4, 419, 424, 425, 423, 3, 420, 70, 423, 6, 419, 420, 70, 424, 425, 423, 3, 419, 420, 70, 1, 443, 4, 425, 70, 423, 429, 3, 425, 70, 423, 7, 421, 419, 444, 424, 425, 423, 446, 3, 424, 425, 429, 4, 424, 425, 419, 429, 6, 419, 421, 444, 424, 425, 430, 8, 419, 421, 444, 426, 427, 424, 425, 430, 9, 419, 421, 444, 426, 427, 424, 425, 430, 423, 1, 458, 6, 419, 421, 444, 424, 425, 428, 6, 419, 426, 427, 428, 424, 425, 8, 419, 421, 426, 427, 428, 424, 425, 446, 7, 419, 426, 427, 428, 424, 425, 446, 6, 419, 430, 445, 424, 425, 423, 5, 419, 421, 430, 424, 425, 2, 426, 419, 4, 424, 425, 426, 427, 5, 424, 425, 426, 427, 423, 3, 446, 429, 424, 6, 419, 421, 430, 446, 424, 425, 8, 419, 444, 426, 427, 430, 446, 424, 425, 3, 446, 424, 425, 5, 446, 424, 425, 429, 421, 5, 424, 425, 446, 421, 70, 6, 424, 425, 446, 421, 70, 419, 1, 467, 6, 419, 421, 444, 424, 425, 423, 3, 419, 434, 429, 5, 419, 426, 427, 434, 429, 3, 419, 424, 425, 2, 419, 421, 4, 419, 424, 425, 434, 7, 419, 424, 425, 426, 427, 434, 429, 5, 419, 424, 425, 426, 427, 6, 419, 424, 425, 426, 427, 434, 9, 419, 421, 424, 425, 426, 427, 423, 434, 435, 1, 430, 6, 419, 430, 445, 434, 435, 421, 2, 430, 445, 5, 430, 445, 419, 424, 425, 1, 445, 5, 419, 430, 445, 434, 435, 7, 436, 419, 424, 425, 426, 427, 435, 1, 433, 3, 433, 427, 70, 2, 433, 432, 3, 433, 432, 426, 1, 432, 5, 436, 419, 424, 425, 432, 2, 70, 426, 2, 426, 427, 3, 426, 427, 432, 2, 432, 426, 4, 419, 421, 424, 425, 2, 419, 434, 3, 419, 434, 435, 4, 419, 445, 424, 425, 5, 419, 421, 445, 424, 425, 7, 436, 419, 445, 430, 424, 425, 423, 8, 436, 419, 445, 430, 424, 425, 423, 446, 5, 419, 422, 424, 425, 421, 4, 424, 425, 430, 435, 4, 424, 425, 430, 419, 7, 419, 427, 424, 425, 428, 426, 435, 6, 419, 426, 427, 424, 425, 428, 6, 419, 430, 424, 425, 427, 428, 4, 419, 426, 427, 428, 5, 424, 425, 422, 430, 429, 4, 424, 425, 422, 430, 5, 425, 424, 422, 430, 429, 4, 425, 424, 422, 430, 7, 419, 426, 427, 424, 425, 428, 70, 7, 419, 430, 434, 426, 427, 424, 425, 9, 419, 430, 434, 426, 427, 424, 425, 421, 429, 5, 424, 425, 421, 423, 446, 4, 419, 426, 427, 430, 3, 421, 423, 446, 4, 424, 425, 422, 429, 3, 424, 425, 422, 8, 419, 426, 427, 424, 425, 70, 423, 429, 7, 419, 426, 427, 424, 425, 70, 423, 2, 425, 424, 5, 419, 421, 425, 424, 429, 4, 419, 421, 425, 424, 4, 419, 430, 426, 427, 6, 419, 430, 426, 427, 424, 422, 7, 419, 430, 426, 427, 425, 422, 429, 6, 419, 430, 420, 70, 426, 427, 8, 420, 425, 424, 70, 419, 426, 427, 429, 6, 420, 425, 424, 419, 426, 427, 7, 420, 425, 424, 70, 419, 426, 427, 9, 419, 422, 430, 420, 424, 425, 426, 427, 428, 6, 419, 424, 425, 426, 427, 428, 2, 422, 423, 4, 424, 425, 70, 423, 6, 430, 421, 424, 425, 423, 419, 3, 433, 426, 427, 5, 433, 426, 427, 424, 425, 5, 433, 430, 424, 425, 435, 4, 433, 430, 424, 425, 5, 433, 430, 425, 424, 426, 4, 419, 427, 424, 425, 6, 419, 427, 421, 424, 425, 429, 7, 420, 70, 419, 424, 425, 426, 427, 6, 420, 419, 424, 425, 426, 427, 7, 430, 421, 419, 426, 427, 424, 425, 7, 436, 419, 445, 444, 424, 425, 435, 6, 436, 432, 419, 424, 425, 435, 6, 419, 426, 427, 424, 425, 422, 6, 419, 427, 426, 425, 424, 422, 5, 419, 421, 424, 425, 428, 3, 426, 427, 430, 8, 419, 432, 430, 421, 424, 425, 426, 427, 3, 430, 426, 427, 4, 430, 426, 427, 428, 5, 430, 432, 426, 427, 435, 7, 419, 421, 432, 430, 424, 425, 428, 7, 430, 424, 425, 421, 426, 427, 423, 2, 419, 430, 5, 419, 430, 422, 426, 427, 7, 419, 430, 426, 427, 424, 425, 435, 9, 419, 430, 426, 427, 70, 424, 425, 429, 435, 7, 419, 430, 426, 427, 70, 424, 425, 2, 433, 430, 7, 433, 430, 421, 426, 427, 424, 425, 8, 433, 430, 421, 419, 426, 427, 424, 425, 9, 433, 430, 419, 434, 426, 427, 424, 425, 435, 10, 433, 430, 419, 434, 421, 426, 427, 424, 425, 429, 1, 421, 5, 419, 434, 435, 432, 433, 9, 419, 432, 433, 434, 435, 424, 425, 426, 427, 5, 419, 432, 433, 424, 425, 2, 432, 433, 7, 419, 426, 427, 424, 425, 434, 429, 5, 419, 426, 427, 424, 425, 6, 419, 421, 426, 427, 424, 425, 8, 419, 426, 427, 428, 424, 425, 446, 70, 7, 419, 426, 427, 430, 421, 424, 425, 8, 419, 426, 427, 430, 425, 424, 429, 423, 7, 419, 426, 427, 430, 425, 424, 423, 5, 419, 424, 425, 434, 429, 4, 419, 424, 425, 429, 5, 421, 424, 425, 429, 446, 6, 421, 419, 424, 425, 429, 446, 6, 421, 424, 425, 429, 446, 423, 7, 433, 430, 421, 427, 426, 425, 424, 8, 433, 430, 445, 427, 426, 424, 425, 429, 10, 433, 430, 445, 419, 427, 426, 424, 425, 429, 434, 9, 433, 430, 445, 419, 427, 426, 424, 425, 429, 5, 419, 421, 423, 424, 425, 6, 419, 421, 423, 424, 425, 446, 5, 419, 421, 425, 422, 429, 4, 419, 421, 425, 422, 7, 419, 421, 425, 422, 429, 446, 423, 3, 424, 425, 420, 4, 424, 425, 70, 419, 3, 424, 425, 419, 8, 420, 70, 422, 419, 424, 425, 426, 427, 3, 430, 419, 436, 6, 445, 421, 424, 425, 423, 433, 7, 445, 421, 419, 424, 425, 423, 433, 8, 445, 421, 419, 424, 425, 426, 427, 433, 7, 445, 421, 424, 425, 426, 427, 433, 6, 445, 421, 419, 424, 425, 433, 5, 445, 421, 424, 425, 433, 6, 419, 421, 430, 433, 424, 425, 5, 445, 419, 436, 435, 423, 8, 419, 421, 430, 445, 424, 425, 426, 427, 5, 430, 426, 427, 424, 425, 9, 419, 421, 430, 445, 424, 425, 426, 427, 428, 5, 542, 543, 544, 545, 546, 13, 548, 36, 549, 550, 237, 551, 107, 552, 553, 554, 555, 556, 557, 3, 558, 559, 560, 2, 446, 429, 20, 561, 562, 558, 563, 42, 72, 564, 467, 565, 566, 567, 83, 568, 569, 570, 571, 572, 573, 574, 472, 2, 568, 569, 3, 427, 581, 583, 4, 427, 581, 583, 71, 4, 237, 333, 410, 553, 2, 594, 445, 16, 605, 606, 607, 608, 609, 610, 611, 612, 613, 614, 615, 616, 617, 618, 619, 620, 20, 621, 622, 623, 624, 585, 625, 626, 604, 627, 628, 629, 630, 631, 26, 632, 633, 634, 635, 459, 636, 12, 649, 427, 581, 583, 71, 650, 651, 652, 653, 590, 562, 654, 4, 420, 430, 649, 421, 3, 589, 586, 664, 1, 664, 3, 664, 586, 474, 2, 664, 474, 2, 664, 586, 9, 584, 585, 423, 587, 588, 422, 405, 664, 474, 10, 584, 585, 423, 587, 588, 422, 405, 664, 589, 586, 9, 584, 585, 423, 587, 588, 436, 422, 405, 664, 5, 592, 590, 593, 37, 405, 8, 90, 151, 123, 253, 254, 255, 256, 257, 8, 718, 562, 719, 555, 223, 583, 474, 667, 3, 764, 420, 430, 7, 84, 120, 126, 238, 239, 152, 240, 8, 693, 755, 593, 770, 667, 771, 591, 772, 3, 689, 683, 696, 3, 689, 683, 695, 3, 689, 683, 691, 2, 689, 683, 3, 689, 683, 697, 3, 689, 683, 687, 3, 689, 683, 686, 3, 689, 683, 684, 2, 689, 688, 3, 689, 683, 661, 3, 689, 683, 685, 4, 689, 683, 691, 685, 4, 689, 683, 695, 661, 4, 689, 683, 685, 661, 4, 689, 683, 697, 692, 3, 689, 683, 694, 28, 86, 141, 142, 134, 143, 144, 132, 133, 145, 146, 125, 126, 127, 121, 128, 129, 130, 135, 131, 147, 136, 148, 137, 138, 149, 150, 139, 140, 24, 96, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 2, 28, 755, 4, 28, 755, 757, 758, 4, 28, 755, 750, 683, 4, 28, 755, 754, 683, 3, 28, 755, 753, 3, 28, 755, 748, 3, 28, 755, 761, 5, 28, 755, 756, 683, 744, 4, 28, 755, 749, 683, 4, 28, 755, 751, 683, 3, 28, 755, 742, 3, 28, 755, 747, 3, 28, 755, 759, 4, 28, 755, 750, 743, 5, 28, 755, 746, 758, 757, 3, 28, 755, 745, 18, 105, 334, 335, 162, 336, 337, 338, 161, 339, 340, 341, 342, 244, 343, 344, 345, 346, 347, 2, 728, 731, 3, 728, 731, 723, 3, 728, 729, 723, 3, 35, 728, 729, 2, 35, 722, 4, 721, 730, 728, 729, 4, 723, 727, 731, 728, 2, 683, 733, 1, 721, 4, 35, 723, 728, 729, 2, 35, 37, 2, 35, 730, 2, 683, 732, 14, 113, 377, 165, 378, 379, 164, 380, 381, 382, 383, 384, 385, 386, 387, 14, 110, 365, 239, 366, 163, 367, 368, 369, 370, 371, 372, 373, 374, 346, 6, 166, 357, 359, 360, 330, 90, 10, 773, 579, 774, 775, 776, 777, 400, 778, 779, 780, 1, 42, 8, 445, 782, 72, 783, 784, 785, 786, 565, 2, 422, 766, 2, 586, 788, 4, 405, 766, 767, 590, 2, 649, 72, 4, 649, 420, 430, 422, 4, 75, 233, 234, 44, 2, 42, 600, 2, 39, 73, 5, 49, 585, 808, 48, 664, 2, 42, 436, 8, 81, 46, 828, 829, 820, 595, 830, 831, 2, 50, 832 };
JS_OUT static uint8_t C[1679];
JS_OUT static V G[194];
#define COLORS_1 G[0]
#define GLOVES_2 G[1]
#define STYLE_3 G[2]
#define COLOR_4 G[3]
#define TRIM_5 G[4]
#define PARTS_6 G[5]
#define ATTR_7 G[6]
#define ENDS_8 G[7]
#define part_9 G[8]
#define of_10 G[9]
#define sliders_11 G[10]
#define palette_12 G[11]
#define col_13 G[12]
#define set_14 G[13]
#define MAN_15 G[14]
#define WOMAN_16 G[15]
#define copy_17 G[16]
#define change_18 G[17]
#define dice_19 G[18]
#define random_20 G[19]
#define ABC_21 G[20]
#define list_22 G[21]
#define fields_23 G[22]
#define isSlider_24 G[23]
#define code_25 G[24]
#define read_26 G[25]
#define hand_27 G[26]
#define STAND_132 G[27]
#define q_133 G[28]
#define M_134 G[29]
#define flip_135 G[30]
#define move_136 G[31]
#define both_137 G[32]
#define GUARD_138 G[33]
#define UP_139 G[34]
#define FISTS_140 G[35]
#define LIE_141 G[36]
#define DOWN_142 G[37]
#define LAND_143 G[38]
#define TUCK_144 G[39]
#define WHEEL_145 G[40]
#define HAND_146 G[41]
#define TOE_147 G[42]
#define HORSE_148 G[43]
#define FRONT_149 G[44]
#define RB_150 G[45]
#define G1_151 G[46]
#define CRAB_152 G[47]
#define HEADS_153 G[48]
#define W2_154 G[49]
#define GTR_155 G[50]
#define FLAT_156 G[51]
#define BACK_157 G[52]
#define made_158 G[53]
#define dance_159 G[54]
#define UPS_160 G[55]
#define cl_275 G[56]
#define mix_276 G[57]
#define soft_277 G[58]
#define add_278 G[59]
#define sub_279 G[60]
#define dot_280 G[61]
#define len_281 G[62]
#define unit_282 G[63]
#define cross_283 G[64]
#define mid_284 G[65]
#define HIP_285 G[66]
#define CHEST_286 G[67]
#define HEAD_287 G[68]
#define SL_288 G[69]
#define SR_289 G[70]
#define EL_290 G[71]
#define ER_291 G[72]
#define HL_292 G[73]
#define HR_293 G[74]
#define PL_294 G[75]
#define PR_295 G[76]
#define KL_296 G[77]
#define KR_297 G[78]
#define FL_298 G[79]
#define FR_299 G[80]
#define NOSE_300 G[81]
#define sizes_301 G[82]
#define total_302 G[83]
#define bend_303 G[84]
#define place_304 G[85]
#define rest_305 G[86]
#define heart_306 G[87]
#define between_307 G[88]
#define at_308 G[89]
#define BONES_309 G[90]
#define APART_310 G[91]
#define FIRM_311 G[92]
#define make_312 G[93]
#define tick_313 G[94]
#define frames_314 G[95]
#define out_315 G[96]
#define settle_316 G[97]
#define hangs_317 G[98]
#define twin_318 G[99]
#define still_319 G[100]
#define P_791 G[101]
#define Y_792 G[102]
#define I_793 G[103]
#define add_794 G[104]
#define sub_795 G[105]
#define dot_796 G[106]
#define unit_797 G[107]
#define len_798 G[108]
#define mid_799 G[109]
#define mix_800 G[110]
#define cl_801 G[111]
#define HOUSE_804 G[112]
#define DARK_805 G[113]
#define LIGHT_806 G[114]
#define PALE_807 G[115]
#define rgb_808 G[116]
#define tint_809 G[117]
#define lum_810 G[118]
#define down_811 G[119]
#define other_812 G[120]
#define trim_813 G[121]
#define TALL_814 G[122]
#define g_815 G[123]
#define S_816 G[124]
#define ox_817 G[125]
#define oy_818 G[126]
#define at_819 G[127]
#define line_820 G[128]
#define area_821 G[129]
#define ball_822 G[130]
#define oval_823 G[131]
#define bez_824 G[132]
#define curve_825 G[133]
#define some_826 G[134]
#define headOf_827 G[135]
#define on_828 G[136]
#define cap_829 G[137]
#define rings_830 G[138]
#define smooth_831 G[139]
#define mid2_832 G[140]
#define step_833 G[141]
#define SIDE_834 G[142]
#define edge_835 G[143]
#define LINE_836 G[144]
#define HAIR_837 G[145]
#define HATS_838 G[146]
#define long_839 G[147]
#define big_840 G[148]
#define hangs_841 G[149]
#define strand_842 G[150]
#define tufts_843 G[151]
#define BASE_844 G[152]
#define TIPS_845 G[153]
#define FRONT_846 G[154]
#define DROP_847 G[155]
#define hairTop_848 G[156]
#define locks_849 G[157]
#define seg_850 G[158]
#define star_851 G[159]
#define heart_852 G[160]
#define eye_853 G[161]
#define brow_854 G[162]
#define nose_855 G[163]
#define mouth_856 G[164]
#define beard_857 G[165]
#define ear_858 G[166]
#define glasses_859 G[167]
#define marks_860 G[168]
#define face_861 G[169]
#define phones_862 G[170]
#define HOME_863 G[171]
#define hat_864 G[172]
#define torsoOf_865 G[173]
#define under_866 G[174]
#define hull_867 G[175]
#define trunk_868 G[176]
#define RAINBOW_869 G[177]
#define SHIRT_870 G[178]
#define SHOE_871 G[179]
#define PANTS_872 G[180]
#define leg_873 G[181]
#define shoe_874 G[182]
#define GRIP_875 G[183]
#define hands_876 G[184]
#define arm_877 G[185]
#define body_878 G[186]
#define hem_879 G[187]
#define q0_880 G[188]
#define cape_881 G[189]
#define tie_882 G[190]
#define hold_883 G[191]
#define draw_884 G[192]
#define camera_885 G[193]
static float PI_271;
static float TAU_272;
static int G_273;
static float DT_274;
static float PI_802;
static float TAU_803;
static void s2(void);
static V b16(V a_43);
static V w16(V *E, int n, const V *A);
static bool b6(V *E, V p_29);
static V w6(V *E, int n, const V *A);
static V b5(V id_28);
static V w5(V *E, int n, const V *A);
static V b7(V id_30, V name_31);
static V w7(V *E, int n, const V *A);
static bool b9(V a_33);
static V w9(V *E, int n, const V *A);
static V b8(V p_32);
static V w8(V *E, int n, const V *A);
static V b13(V a_42);
static V w13(V *E, int n, const V *A);
static V b12(V id_38, V style_39, V c_40, V more_41);
static V w12(V *E, int n, const V *A);
static V b11(V pal_36, V hex_37);
static V w11(V *E, int n, const V *A);
static V b14();
static V w14(V *E, int n, const V *A);
static V b15();
static V w15(V *E, int n, const V *A);
static V b17(V av_44, V id_45, V attr_46, V v_47);
static V w17(V *E, int n, const V *A);
static float b19(V *E);
static V w19(V *E, int n, const V *A);
V js_dice(V);
static V b18(float seed_53);
static V w18(V *E, int n, const V *A);
static float b21(V *E, float n_65);
static V w21(V *E, int n, const V *A);
static float b22(V *E, float w_66);
static V w22(V *E, int n, const V *A);
static V b23(V *E, V l_67);
static V w23(V *E, int n, const V *A);
static V b24(V *E, V id_70, V p_121);
static V w24(V *E, int n, const V *A);
static V b25(V *E, V id_72, float chance_73);
static V w25(V *E, int n, const V *A);
static V b20(V seed_56);
static V w20(V *E, int n, const V *A);
static V b28(V *E, V a_76);
static V w28(V *E, int n, const V *A);
static V b27(V p_75);
static V w27(V *E, int n, const V *A);
static V b26(V l_74);
static V w26(V *E, int n, const V *A);
static bool b38(V p_90);
static V w38(V *E, int n, const V *A);
static bool b34(V k_82);
static V w34(V *E, int n, const V *A);
static V b37(V text_86);
static V w37(V *E, int n, const V *A);
static V b10(V p_34, V attr_35);
static V w10(V *E, int n, const V *A);
static bool b29(V p_77);
static V w29(V *E, int n, const V *A);
static bool b30(V p_78);
static V w30(V *E, int n, const V *A);
static V b31(V p_79);
static V w31(V *E, int n, const V *A);
static V b32(V p_80);
static V w32(V *E, int n, const V *A);
static bool b33(V p_81);
static V w33(V *E, int n, const V *A);
static V b36(V *E, V p_129);
static V w36(V *E, int n, const V *A);
static V b35(V av_83);
static V w35(V *E, int n, const V *A);
static V b39(V av_96);
static V w39(V *E, int n, const V *A);
static V b40(V av_97, V id_98, V attr_99);
static V w40(V *E, int n, const V *A);
static V b41(V av_100, V id_101);
static V w41(V *E, int n, const V *A);
static V b42(V av_102, V id_103);
static V w42(V *E, int n, const V *A);
static V b43(V av_104, V id_105);
static V w43(V *E, int n, const V *A);
static void s44(void);
static float b55(V *E, float a_190, float b_191);
static V w55(V *E, int n, const V *A);
static V b56(V *E);
static V w56(V *E, int n, const V *A);
static V b58(V *E, V m_201);
static V w58(V *E, int n, const V *A);
static V b47(V p_213);
static V w47(V *E, int n, const V *A);
static V b57(V *E);
static V w57(V *E, int n, const V *A);
static V b59(V *E, V P_202, V dt_203);
static V w59(V *E, int n, const V *A);
static V b48(V P_162);
static V w48(V *E, int n, const V *A);
static V b60();
static V w60(V *E, int n, const V *A);
static V b54(V seed_179);
static V w54(V *E, int n, const V *A);
static V b50(V p_240);
static V w50(V *E, int n, const V *A);
static V b49(V id_163, V name_164, V group_165, V keys_166, V more_167);
static V w49(V *E, int n, const V *A);
static V b52(V *E, V p_245);
static V w52(V *E, int n, const V *A);
static V b51(V len_170, V keys_171, V on_172);
static V w51(V *E, int n, const V *A);
static V b53(V p_258);
static V w53(V *E, int n, const V *A);
static bool b62(V *E, V m_212);
static V w62(V *E, int n, const V *A);
static V b61(V id_211);
static V w61(V *E, int n, const V *A);
static void s63(void);
static float b67(float a_323, float b_324, float k_325);
static V w67(V *E, int n, const V *A);
static V b76(V av_342);
static V w76(V *E, int n, const V *A);
static V b70(V a_330, V b_331);
static V w70(V *E, int n, const V *A);
static float b72(V a_334);
static V w72(V *E, int n, const V *A);
static V b73(V a_335, V or_336);
static V w73(V *E, int n, const V *A);
static V b69(V a_327, V b_328, float k_329);
static V w69(V *E, int n, const V *A);
static float b71(V a_332, V b_333);
static V w71(V *E, int n, const V *A);
static V b74(V a_338, V b_339);
static V w74(V *E, int n, const V *A);
static V b78(V a_351, V t_352, float l_353, V pole_354);
static V w78(V *E, int n, const V *A);
static float b66(float v_320, float a_321, float b_322);
static V w66(V *E, int n, const V *A);
static V b80(V i_404, V D_405);
static V w80(V *E, int n, const V *A);
static V b79(V P_358, V D_359);
static V w79(V *E, int n, const V *A);
static float b83(V *E, V v_412, V i_413);
static V w83(V *E, int n, const V *A);
static V b82(V a_407, V b_408, V k_409);
static V w82(V *E, int n, const V *A);
static float b68(float k_326);
static V w68(V *E, int n, const V *A);
static float b81(V q_406);
static V w81(V *E, int n, const V *A);
static V b84(V M_414, float t_415, V D_416, V carry_417);
static V w84(V *E, int n, const V *A);
static V b85(V D_435);
static V w85(V *E, int n, const V *A);
static V b86(V D_436);
static V w86(V *E, int n, const V *A);
static V b88(V *E, V a_439);
static V w88(V *E, int n, const V *A);
static V b90(V v_443);
static V w90(V *E, int n, const V *A);
static V b89(V *E, V M_441, V then_442);
static V w89(V *E, int n, const V *A);
static V b92(V *E, V s_447, V i_448);
static V w92(V *E, int n, const V *A);
static bool b93(V s_451);
static V w93(V *E, int n, const V *A);
static V b105(V r_513, V u_514, V or_515);
static V w105(V *E, int n, const V *A);
static V b104(V q_508, V D_509);
static V w104(V *E, int n, const V *A);
static V b106(V F_516, V v_517, float k_518);
static V w106(V *E, int n, const V *A);
static V b109(V a_545);
static V w109(V *E, int n, const V *A);
static V b110(V *E, V i_582);
static V w110(V *E, int n, const V *A);
static V b75(V a_340, V b_341);
static V w75(V *E, int n, const V *A);
static V b108(V B_521);
static V w108(V *E, int n, const V *A);
static V b107(V B_519);
static V w107(V *E, int n, const V *A);
static V b91(V *E);
static V w91(V *E, int n, const V *A);
static V b94(V *E, V p_452);
static V w94(V *E, int n, const V *A);
static V b95(V *E, V p_458);
static V w95(V *E, int n, const V *A);
static V b96(V *E);
static V w96(V *E, int n, const V *A);
static V b100(V *E, V v_475, V i_476);
static V w100(V *E, int n, const V *A);
static V b101(V v_477);
static V w101(V *E, int n, const V *A);
static V b102();
static V w102(V *E, int n, const V *A);
static V b103(V a_478);
static V w103(V *E, int n, const V *A);
static V b99(V B_460);
static V w99(V *E, int n, const V *A);
static V b97(V *E, V dt_459);
static V w97(V *E, int n, const V *A);
static V b98(V *E);
static V w98(V *E, int n, const V *A);
static V b87(V av_437);
static V w87(V *E, int n, const V *A);
static V b112(V *E);
static V w112(V *E, int n, const V *A);
static V b113(V *E);
static V w113(V *E, int n, const V *A);
static V b111(V B_604, V av_605);
static V w111(V *E, int n, const V *A);
static V b115();
static V w115(V *E, int n, const V *A);
static V b114(V av_609, V move_610, float t_611, V show_612);
static V w114(V *E, int n, const V *A);
static V b77(V D_350);
static V w77(V *E, int n, const V *A);
static void s116(void);
static V b128(V p_906, V w_907, V c_908, V close_909);
static V w128(V *E, int n, const V *A);
static V b129(V p_911, V c_912, V round_913);
static V w129(V *E, int n, const V *A);
static V b130(V x_915, V y_916, V r_917, V c_918);
static V w130(V *E, int n, const V *A);
static V b131(V x_919, V y_920, V a_921, V b_922, V turn_923, V c_924);
static V w131(V *E, int n, const V *A);
static V b141(V *E, V v_980);
static V w141(V *E, int n, const V *A);
static V b127(V p_905);
static V w127(V *E, int n, const V *A);
static V b142(V *E, float x_981, float y_982);
static V w142(V *E, int n, const V *A);
static V b143(V *E, float x_983, float y_984, float z_985);
static V w143(V *E, int n, const V *A);
static V b144(V *E, V x_986, V y_987, V z_988);
static V w144(V *E, int n, const V *A);
static V b140(V B_959);
static V w140(V *E, int n, const V *A);
static V b145(V H_991, V x_992, V y_993, float size_994, V fn_995, V z_996);
static V w145(V *E, int n, const V *A);
static V b147(V *E, V q_1026);
static V w147(V *E, int n, const V *A);
static V b148(V q_1028);
static V w148(V *E, int n, const V *A);
static float b149(V *E, float a_1030);
static V w149(V *E, int n, const V *A);
static V b150(V *E, V q_1031);
static V w150(V *E, int n, const V *A);
static V b146(V H_1002, V height_1003, float fat_1004, V c_1005, V under_1006);
static V w146(V *E, int n, const V *A);
static V b152(V *E, V p_2062);
static V w152(V *E, int n, const V *A);
static V b153(V __1044, V i_1045);
static V w153(V *E, int n, const V *A);
static V b154(V *E, V e_1046);
static V w154(V *E, int n, const V *A);
static V b151(V H_1036, V list_1037, V c_1038);
static V w151(V *E, int n, const V *A);
static V b164(float v_1082);
static V w164(V *E, int n, const V *A);
static V b165(float v_1083);
static V w165(V *E, int n, const V *A);
static V b167(V *E, V at_1097, V n_1098, float step_1099, float w_1100, V more_1101);
static V w167(V *E, int n, const V *A);
static V b168(V a_1102, V y_1103, float r_1104);
static V w168(V *E, int n, const V *A);
static V b166(V av_1084, V D_1085);
static V w166(V *E, int n, const V *A);
static float b170(V *E, V j_1143);
static V w170(V *E, int n, const V *A);
static V b120(V *E, V i_887);
static V w120(V *E, int n, const V *A);
static V b119(V h_886);
static V w119(V *E, int n, const V *A);
static V b122(V *E, V v_893, V i_894);
static V w122(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b121(V a_888, V b_889, V k_890);
static V w121(V *E, int n, const V *A);
V js_lum(V);
static float b123(V h_895);
static V w123(V *E, int n, const V *A);
static V b124(V h_899, V k_900);
static V w124(V *E, int n, const V *A);
static V b169(V s_1128, V c_1129);
static V w169(V *E, int n, const V *A);
static float b172(V *E, V j_1163);
static V w172(V *E, int n, const V *A);
static float b173(V *E, V j_1167);
static V w173(V *E, int n, const V *A);
static V b171(V tips_1150, V base_1151, float bend_1152);
static V w171(V *E, int n, const V *A);
static V b175(V *E, V v_1180);
static V w175(V *E, int n, const V *A);
static V b176(V *E, V t_1235);
static V w176(V *E, int n, const V *A);
static V b177(V *E, V t_1236);
static V w177(V *E, int n, const V *A);
static V b178(V *E, V t_1239, V i_1240);
static V w178(V *E, int n, const V *A);
static V b179(V *E, V t_1242);
static V w179(V *E, int n, const V *A);
static V b180(V *E, V t_1243, V i_1244);
static V w180(V *E, int n, const V *A);
static V b181(V *E, V t_1245);
static V w181(V *E, int n, const V *A);
static V b182(V *E, V t_1249);
static V w182(V *E, int n, const V *A);
static V b156(V a_1066, V b_1067);
static V w156(V *E, int n, const V *A);
static V b155(V p_1053, float n_1054);
static V w155(V *E, int n, const V *A);
static V b174(V B_1168, V H_1169, V back_1170);
static V w174(V *E, int n, const V *A);
static V b185(V c_1256, V w_1257, V p_2102);
static V w185(V *E, int n, const V *A);
static V b187(float r_1265);
static V w187(V *E, int n, const V *A);
static V b125(V h_901);
static V w125(V *E, int n, const V *A);
static V b186(float r_1260, float k_1261);
static V w186(V *E, int n, const V *A);
static V b188(V kind_1266, V m_1267, V c_1268, V skin_1269, float shut_1270, V look_1271);
static V w188(V *E, int n, const V *A);
static V b189(V kind_1286, V m_1287, V c_1288);
static V w189(V *E, int n, const V *A);
static V b190(V kind_1290, V c_1291, V dark_1292);
static V w190(V *E, int n, const V *A);
static V b192(V *E, V w_1300, float h_1301, V y_1302, V teeth_1303);
static V w192(V *E, int n, const V *A);
static V b191(V kind_1293, V c_1294, V ink_1295, float open_1296);
static V w191(V *E, int n, const V *A);
static V b157(float a_1068, V l_1069);
static V w157(V *E, int n, const V *A);
static V b195(V *E, V a_1315);
static V w195(V *E, int n, const V *A);
static V b194(V top_1313, V side_1314);
static V w194(V *E, int n, const V *A);
static V b196(V *E);
static V w196(V *E, int n, const V *A);
static V b197(V *E, V t_1319);
static V w197(V *E, int n, const V *A);
static V b198(V *E);
static V w198(V *E, int n, const V *A);
static V b199(V *E);
static V w199(V *E, int n, const V *A);
static V b200(V *E);
static V w200(V *E, int n, const V *A);
static V b201(V *E, V p_2138);
static V w201(V *E, int n, const V *A);
static V b202(V *E, V q_1328);
static V w202(V *E, int n, const V *A);
static V b193(V B_1306, V H_1307, V L_1308);
static V w193(V *E, int n, const V *A);
static V b203(V B_1329, V H_1330, float m_1331, V near_1332);
static V w203(V *E, int n, const V *A);
static V b205(V *E);
static V w205(V *E, int n, const V *A);
static V b206(V *E, V p_2139);
static V w206(V *E, int n, const V *A);
static bool b207(V q_1358);
static V w207(V *E, int n, const V *A);
static V b208(V *E, V q_1359);
static V w208(V *E, int n, const V *A);
static V b209(V *E);
static V w209(V *E, int n, const V *A);
static V b204(V B_1340, V H_1341);
static V w204(V *E, int n, const V *A);
static V b211(V *E);
static V w211(V *E, int n, const V *A);
static V b210(V B_1368, V H_1369, V skin_1370);
static V w210(V *E, int n, const V *A);
static V b213(V *E, V b_1385);
static V w213(V *E, int n, const V *A);
static V b214(V *E, V b_1386);
static V w214(V *E, int n, const V *A);
static V b216(V *E);
static V w216(V *E, int n, const V *A);
static V b215(V *E, V b_1387);
static V w215(V *E, int n, const V *A);
static V b218(V *E);
static V w218(V *E, int n, const V *A);
static V b217(V *E, V b_1389);
static V w217(V *E, int n, const V *A);
static V b220(V *E);
static V w220(V *E, int n, const V *A);
static V b219(V *E, V b_1393);
static V w219(V *E, int n, const V *A);
static V b222(V *E);
static V w222(V *E, int n, const V *A);
static V b221(V *E, V b_1399);
static V w221(V *E, int n, const V *A);
static V b212(V B_1379, V L_1380);
static V w212(V *E, int n, const V *A);
static V b224(V *E, float m_1412, float x_1413, float w_1414, float h_1415, float d_1416, V col_1417, float round_1418);
static V w224(V *E, int n, const V *A);
static V b225(V *E, V p_2179);
static V w225(V *E, int n, const V *A);
static V b226(V *E, V p_2180);
static V w226(V *E, int n, const V *A);
static V b227(V *E, V t_1449);
static V w227(V *E, int n, const V *A);
static V b228(V *E, V t_1451);
static V w228(V *E, int n, const V *A);
static V b223(V B_1401, V H_1402, V back_1403);
static V w223(V *E, int n, const V *A);
static V b126(V av_902, V id_903, V c_904);
static V w126(V *E, int n, const V *A);
static V b230(V *E, float k_1469, V y_1470);
static V w230(V *E, int n, const V *A);
static V b232(V *E);
static V w232(V *E, int n, const V *A);
static V b231(V *E, V y_1471, V r_1472, V z0_1473, V col_1474, V hole_1475);
static V w231(V *E, int n, const V *A);
static V b234(V *E, V p_2189);
static V w234(V *E, int n, const V *A);
static V b233(V *E, float m_1476, V col_1477);
static V w233(V *E, int n, const V *A);
static V b235(V *E, V r_1490, V y_1491, V col_1492, float w_1493);
static V w235(V *E, int n, const V *A);
static V b236(V *E, float h_1498, float r_1499);
static V w236(V *E, int n, const V *A);
static V b237(V *E, V x_1507, V i_1508);
static V w237(V *E, int n, const V *A);
static float b238(V *E);
static V w238(V *E, int n, const V *A);
static float b239(V *E, float a_1512);
static V w239(V *E, int n, const V *A);
static float b240(V *E, float a_1513);
static V w240(V *E, int n, const V *A);
static float b241(V *E, V a_1514);
static V w241(V *E, int n, const V *A);
static V b242(V *E, V t_1518);
static V w242(V *E, int n, const V *A);
static V b243(V *E, V t_1532);
static V w243(V *E, int n, const V *A);
static V b244(V q_1533, V t_1534);
static V w244(V *E, int n, const V *A);
static float b245(V a_1535, V b_1536);
static V w245(V *E, int n, const V *A);
static V b247(V *E, V q_1539);
static V w247(V *E, int n, const V *A);
static V b246(V *E, V p_2196);
static V w246(V *E, int n, const V *A);
static V b248(V *E);
static V w248(V *E, int n, const V *A);
static V b249(V *E, V t_1554);
static V w249(V *E, int n, const V *A);
static V b250(V *E, V t_1574);
static V w250(V *E, int n, const V *A);
static V b251(V *E, V t_1578);
static V w251(V *E, int n, const V *A);
static V b135(V *E, V j_942);
static V w135(V *E, int n, const V *A);
static float b136(V *E, V j_946);
static V w136(V *E, int n, const V *A);
static V b134(V a_935, V e_936, V b_937, float n_938, float k_939);
static V w134(V *E, int n, const V *A);
static V b252(V a_1580);
static V w252(V *E, int n, const V *A);
static V b253(V *E, V p_2236);
static V w253(V *E, int n, const V *A);
static V b229(V B_1452, V H_1453, V back_1454);
static V w229(V *E, int n, const V *A);
static float b255(V *E, float v_1606);
static V w255(V *E, int n, const V *A);
static V b256(V *E, V v_1607);
static V w256(V *E, int n, const V *A);
static V b257(V *E, V v_1608);
static V w257(V *E, int n, const V *A);
static V b258(V *E, float v_1613);
static V w258(V *E, int n, const V *A);
static V b259(V *E, V v_1614, V a_1615, V more_1616);
static V w259(V *E, int n, const V *A);
static V b254(V B_1592);
static V w254(V *E, int n, const V *A);
static float b262(V a_1624, V b_1625);
static V w262(V *E, int n, const V *A);
static float b263(V o_1626, V a_1627, V b_1628);
static V w263(V *E, int n, const V *A);
static V b261(V p_1621);
static V w261(V *E, int n, const V *A);
static V b265(V *E, V v_1644);
static V w265(V *E, int n, const V *A);
static V b264(V T_1632, V v0_1633, V v1_1634, float more_1635, V c_1636, float round_1637);
static V w264(V *E, int n, const V *A);
static V b267(V *E, V c_1673);
static V w267(V *E, int n, const V *A);
static V b272(V *E, V c_1720);
static V w272(V *E, int n, const V *A);
static V b139(V *E, V v_956, V j_957);
static V w139(V *E, int n, const V *A);
static V b138(V *E, float t_953);
static V w138(V *E, int n, const V *A);
static V b137(V p_947, V a_948, V b_949);
static V w137(V *E, int n, const V *A);
static V b273(V p_1725);
static V w273(V *E, int n, const V *A);
static V b271(V *E, V b_1708);
static V w271(V *E, int n, const V *A);
static V b270(V B_1693, V m_1694, V L_1695, V far_1696, V over_1697);
static V w270(V *E, int n, const V *A);
static V b269(V *E, V v_1689);
static V w269(V *E, int n, const V *A);
static V b268(V *E, V b_1674);
static V w268(V *E, int n, const V *A);
static V b266(V B_1663, V m_1664, V L_1665, V far_1666);
static V w266(V *E, int n, const V *A);
static V b275(V *E, V x0_1760, V y0_1761, V x1_1762, V y1_1763, V w_1764, V col_1765);
static V w275(V *E, int n, const V *A);
static V b276(V *E, V x_1766, V w_1767, V col_1768);
static V w276(V *E, int n, const V *A);
static V b274(V B_1735, V m_1736, V far_1737);
static V w274(V *E, int n, const V *A);
static V b278(V *E, V c_1796);
static V w278(V *E, int n, const V *A);
static V b279(V *E, V b_1797);
static V w279(V *E, int n, const V *A);
static V b280(V *E, V b_1798);
static V w280(V *E, int n, const V *A);
static V b260(V c_1620);
static V w260(V *E, int n, const V *A);
static V b281(V *E, V b_1799);
static V w281(V *E, int n, const V *A);
static V b282(V *E, V b_1815);
static V w282(V *E, int n, const V *A);
static V b277(V B_1785, V m_1786, V L_1787, V far_1788);
static V w277(V *E, int n, const V *A);
static V b284(V *E, V b_1822);
static V w284(V *E, int n, const V *A);
static V b286(V *E, V v_1836, V a_1837, V k_1838);
static V w286(V *E, int n, const V *A);
static V b287(V *E, V v_1840, float w_1841, V col_1842);
static V w287(V *E, int n, const V *A);
static V b288(V *E, V v_1847, V a_1848);
static V w288(V *E, int n, const V *A);
static V b289(V *E, V v_1856);
static V w289(V *E, int n, const V *A);
static V b290(V *E, float d_1866, V w_1867, V col_1868);
static V w290(V *E, int n, const V *A);
static V b285(V *E, V b_1824);
static V w285(V *E, int n, const V *A);
static V b283(V B_1816, V L_1817, V T_1818);
static V w283(V *E, int n, const V *A);
static V b292(V s_1900, V p_1901);
static V w292(V *E, int n, const V *A);
static V b293(V s_1902, V p_1903);
static V w293(V *E, int n, const V *A);
static V b291(V B_1892);
static V w291(V *E, int n, const V *A);
static bool b296(V s_1912);
static V w296(V *E, int n, const V *A);
static V b295(V B_1908);
static V w295(V *E, int n, const V *A);
static V b294(V b_1906, V i_1907);
static V w294(V *E, int n, const V *A);
static V b299(V *E, V v_1931);
static V w299(V *E, int n, const V *A);
static V b300(V *E, V v_1932, V fn_1933);
static V w300(V *E, int n, const V *A);
static V b301(V *E);
static V w301(V *E, int n, const V *A);
static V b302(V *E);
static V w302(V *E, int n, const V *A);
static V b303(V *E, V v0_1936, V v1_1937, float n_1938, float w_1939, V col_1940);
static V w303(V *E, int n, const V *A);
static V b304(V *E);
static V w304(V *E, int n, const V *A);
static V b305(V *E, V q_1953, float i_1954);
static V w305(V *E, int n, const V *A);
static V b306(V *E);
static V w306(V *E, int n, const V *A);
static V b298(V *E, V b_1920);
static V w298(V *E, int n, const V *A);
static V b297(V B_1917, V L_1918, V T_1919);
static V w297(V *E, int n, const V *A);
static V b308(V *E, float k_1971);
static V w308(V *E, int n, const V *A);
static V b309(V *E, V k_1972, V fn_1973);
static V w309(V *E, int n, const V *A);
static bool b310(V v_1979);
static V w310(V *E, int n, const V *A);
static V b311(V *E);
static V w311(V *E, int n, const V *A);
static V b312(V *E);
static V w312(V *E, int n, const V *A);
static V b313(V *E);
static V w313(V *E, int n, const V *A);
static V b314(V *E);
static V w314(V *E, int n, const V *A);
static V b315(V *E);
static V w315(V *E, int n, const V *A);
static V b307(V B_1957);
static V w307(V *E, int n, const V *A);
static V b317(V *E, V part_2009, V fn_2010);
static V w317(V *E, int n, const V *A);
static bool b318(V *E, V m_2011);
static V w318(V *E, int n, const V *A);
static bool b319(V *E, V m_2012);
static V w319(V *E, int n, const V *A);
static bool b320(V *E, V m_2013);
static V w320(V *E, int n, const V *A);
static V b184(V *E, V s_1254, float i_1255);
static V w184(V *E, int n, const V *A);
static V b183(V B_1251, V front_1252);
static V w183(V *E, int n, const V *A);
static V b322(V b_2016);
static V w322(V *E, int n, const V *A);
static V b321(V *E);
static V w321(V *E, int n, const V *A);
static V b325(V *E, V s_2018);
static V w325(V *E, int n, const V *A);
static V b324(V b_2017);
static V w324(V *E, int n, const V *A);
static V b323(V *E);
static V w323(V *E, int n, const V *A);
static V b327(V *E, V b_2020);
static V w327(V *E, int n, const V *A);
static V b328(V *E, V b_2021);
static V w328(V *E, int n, const V *A);
static V b329(V *E, V b_2022);
static V w329(V *E, int n, const V *A);
static V b330(V *E, V b_2024);
static V w330(V *E, int n, const V *A);
static V b331(V *E, V b_2027);
static V w331(V *E, int n, const V *A);
static V b332(V *E, V b_2029);
static V w332(V *E, int n, const V *A);
static V b333(V *E, V b_2030);
static V w333(V *E, int n, const V *A);
static V b334(V b_2031);
static V w334(V *E, int n, const V *A);
static V b335(V b_2032);
static V w335(V *E, int n, const V *A);
static V b336(V *E, V b_2033);
static V w336(V *E, int n, const V *A);
static V b337(V *E, V b_2034);
static V w337(V *E, int n, const V *A);
static V b326(V *E);
static V w326(V *E, int n, const V *A);
static V b338(V b_2037);
static V w338(V *E, int n, const V *A);
static V b339(V b_2038);
static V w339(V *E, int n, const V *A);
static V b316(V ctx_1986, V B_1987, V cam_1988, V slide_1989);
static V w316(V *E, int n, const V *A);
static V b340(V B_2042, V view_2043, float R_2044, float cx_2045, V cy_2046, float follow_2047);
static V w340(V *E, int n, const V *A);
static float b133(V *E, V j_934);
static V w133(V *E, int n, const V *A);
static V b132(V a_925, V b_926, V c_927, V d_928, float n_929);
static V w132(V *E, int n, const V *A);
static V b159(V *E, V a_1077);
static V w159(V *E, int n, const V *A);
static V b158(V p_2494);
static V w158(V *E, int n, const V *A);
static V b160(V a_1078);
static V w160(V *E, int n, const V *A);
static V b161(V a_1079);
static V w161(V *E, int n, const V *A);
static V b162(V a_1080);
static V w162(V *E, int n, const V *A);
static V b163(V a_1081);
static V w163(V *E, int n, const V *A);
static void s341(void);
static V b353(V *E, V way_2576);
static V w353(V *E, int n, const V *A);
static V b354(V *E, V av_2578);
static V w354(V *E, int n, const V *A);
static V b355(V *E, V way_2579);
static V w355(V *E, int n, const V *A);
static V b356(V *E, V i_2581);
static V w356(V *E, int n, const V *A);
static V b363(V *E, V i_2585, V a_2586);
static V w363(V *E, int n, const V *A);
static bool b365(V p_2589);
static V w365(V *E, int n, const V *A);
static V b366(V *E);
static V w366(V *E, int n, const V *A);
static V b364(V *E);
static V w364(V *E, int n, const V *A);
static V b373(V *E);
static V w373(V *E, int n, const V *A);
static V b374(V *E, V p_2592);
static V w374(V *E, int n, const V *A);
static V b375(V *E, V p_2593);
static V w375(V *E, int n, const V *A);
static V b376(V *E);
static V w376(V *E, int n, const V *A);
static V b379(V *E);
static V w379(V *E, int n, const V *A);
static V b378(V *E, V p_2617);
static V w378(V *E, int n, const V *A);
static V b380(V *E, V k_2621);
static V w380(V *E, int n, const V *A);
static V b381(V *E, V t_2624, V x_2625, V y_2626, V px_2627, V weight_2628, V c_2629, V a_2630);
static V w381(V *E, int n, const V *A);
static V b383(V *E);
static V w383(V *E, int n, const V *A);
static V b385(V *E, V i_2642);
static V w385(V *E, int n, const V *A);
static V b384(V *E, V dt_2637);
static V w384(V *E, int n, const V *A);
static V b387(V *E, V n_2667);
static V w387(V *E, int n, const V *A);
static V b388(V *E, V l_2668);
static V w388(V *E, int n, const V *A);
static V b389(V s_2669, V v_2670);
static V w389(V *E, int n, const V *A);
static V b390(V *E, float v_2671, V i_2672);
static V w390(V *E, int n, const V *A);
static V b391(V *E, V l_2673, V i_2674);
static V w391(V *E, int n, const V *A);
static V b386(V *E, V ctx_2643);
static V w386(V *E, int n, const V *A);
static bool b345(V *E, V m_2572);
static V w345(V *E, int n, const V *A);
static V b344(V *E, V n_2571);
static V w344(V *E, int n, const V *A);
static V b346(V *E);
static V w346(V *E, int n, const V *A);
static V b347(V *E);
static V w347(V *E, int n, const V *A);
static bool b348(V *E);
static V w348(V *E, int n, const V *A);
static V b349(V *E);
static V w349(V *E, int n, const V *A);
static V b350(V *E, float i_2573);
static V w350(V *E, int n, const V *A);
static float b351(V *E, float i_2574);
static V w351(V *E, int n, const V *A);
static V b352(V *E, float i_2575);
static V w352(V *E, int n, const V *A);
static V b359(V *E);
static V w359(V *E, int n, const V *A);
static V b358(V *E);
static V w358(V *E, int n, const V *A);
static V b357(V *E, V m_2583);
static V w357(V *E, int n, const V *A);
static V b362(V *E);
static V w362(V *E, int n, const V *A);
static V b361(V *E);
static V w361(V *E, int n, const V *A);
static V b360(V *E, V m_2584);
static V w360(V *E, int n, const V *A);
static V b367(V *E, V p_2590);
static V w367(V *E, int n, const V *A);
static V b368(V *E);
static V w368(V *E, int n, const V *A);
static float b369(V *E);
static V w369(V *E, int n, const V *A);
static V b370(V *E);
static V w370(V *E, int n, const V *A);
static bool b371(V *E);
static V w371(V *E, int n, const V *A);
static V b372(V *E);
static V w372(V *E, int n, const V *A);
static V b377(V *E, V p_2615);
static V w377(V *E, int n, const V *A);
static V b382(V *E);
static V w382(V *E, int n, const V *A);
static V b392(V *E);
static V w392(V *E, int n, const V *A);
static V b393(V *E);
static V w393(V *E, int n, const V *A);
static V b394(V *E);
static V w394(V *E, int n, const V *A);
static V b395(V *E);
static V w395(V *E, int n, const V *A);
static V b396(V *E, V av_2689);
static V w396(V *E, int n, const V *A);
static bool b398(V *E, V s_2692);
static V w398(V *E, int n, const V *A);
static V b397(V *E, V id_2690, V a_2691);
static V w397(V *E, int n, const V *A);
static bool b400(V *E, V m_2694);
static V w400(V *E, int n, const V *A);
static V b399(V *E, V id_2693);
static V w399(V *E, int n, const V *A);
static V b401(V *E, V v_2695);
static V w401(V *E, int n, const V *A);
static V b402(V *E);
static V w402(V *E, int n, const V *A);
static V b343(V p_2696);
static V w343(V *E, int n, const V *A);
static void s403(void);
static V b406(V *E);
static V w406(V *E, int n, const V *A);
static V b407(V *E);
static V w407(V *E, int n, const V *A);
static V b408(V *E);
static V w408(V *E, int n, const V *A);
static V b409(V *E, float x_2758, float y_2759);
static V w409(V *E, int n, const V *A);
static V b411(V *E, V x_2763, float cx_2764, float cy_2765, float R_2766);
static V w411(V *E, int n, const V *A);
static V b413(V *E, V p_2769, V q_2770);
static V w413(V *E, int n, const V *A);
static V b414(V *E);
static V w414(V *E, int n, const V *A);
static V b412(V *E, V x_2767, V y_2768);
static V w412(V *E, int n, const V *A);
static bool b415(V *E, V dt_2771);
static V w415(V *E, int n, const V *A);
static V b416(V *E);
static V w416(V *E, int n, const V *A);
static V b410(V *E);
static V w410(V *E, int n, const V *A);
static V b417(V *E);
static V w417(V *E, int n, const V *A);
static V b405(V api_2748);
static V w405(V *E, int n, const V *A);
static void s418(void);
/* the script avatar-shared.js */
static void s2(void) {
set(js_global("window"), W[6], js_objlit(KT[0], Vs({ S(W[0]), S(W[1]), S(W[2]) }), 3), &C[0]);
set(js_global("window"), W[51], js_objlit(KT[6], Vs({ js_objlit(KT[5], Vs({ js_objlit(KT[4], Vs({ S(W[7]), js_arr(nullptr, 0), js_objlit(KT[3], Vs({ S(W[8]), S(W[9]), S(W[10]), S(W[11]), S(W[12]), js_objlit(KT[1], Vs({ S(W[13]), S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]) }), 9), js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[31]), S(W[32]) }), 2), js_arr(Vs({ S(W[33]), S(W[34]) }), 2), js_arr(Vs({ S(W[35]), S(W[36]) }), 2), js_arr(Vs({ S(W[33]), S(W[37]) }), 2), js_arr(Vs({ S(W[38]), S(W[27]) }), 2), js_arr(Vs({ S(W[33]), S(W[37]) }), 2) }), 6) }), 7) }), 3) }), 1) }), 1), &C[1]);
set(js_global("window"), W[69], js_objlit(KT[5], Vs({ js_objlit(KT[7], Vs({ N((-0.87f)), N(0.084f), N((-0.755f)), N(0.076f), N(1.82f), N((-2.49f)), N(0.595f), N(0.146f), N(0.074f), N(0.385f), N(0.395f), N((float)(360)), N(0.5f), js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2), N(0.07f), N(0.068f), N(0.2f), N(1.8f) }), 18) }), 1), &C[2]);

}
/* copy, avatar-parts.js:52 */
static V b16(V a_43) {
return js_copy(a_43);
}
static V w16(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b16((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:42 */
static bool b6(V *E, V p_29) {
return (eq(get(p_29, W[75], &C[7]), E[0]));
}
static V w6(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b6(E, (n > 0 ? A[0] : UNDEF))); }
/* part, avatar-parts.js:42 */
static V b5(V id_28) {
return js_mcall(PARTS_6, W[74], M_find, 1, Vs({ js_fn(w6, Vs({ id_28 }), 1) }));
}
static V w5(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b5((n > 0 ? A[0] : UNDEF))); }
/* of, avatar-parts.js:42 */
static V b7(V id_30, V name_31) {
return js_mcall(get(b5(id_30), W[76], &C[8]), W[77], M_indexOf, 1, Vs({ name_31 }));
}
static V w7(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b7((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:43 */
static bool b9(V a_33) {
return (((!eq(a_33, STYLE_3)) && (!eq(a_33, COLOR_4))) && (!eq(a_33, TRIM_5)));
}
static V w9(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b9((n > 0 ? A[0] : UNDEF))); }
/* sliders, avatar-parts.js:43 */
static V b8(V p_32) {
return js_mcall(get(p_32, W[44], &C[11]), W[80], M_filter, 1, Vs({ js_fn(w9, nullptr, 0) }));
}
static V w8(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b8((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:46 */
static V b13(V a_42) {
return js_arr(Vs({ a_42, N(0.5f) }), 2);
}
static V w13(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b13((n > 0 ? A[0] : UNDEF))); }
/* set, avatar-parts.js:46 */
static V b12(V id_38, V style_39, V c_40, V more_41) {
return ({ V t_107 = js_objlit(nullptr, nullptr, 0); js_put(t_107, W[70], N(mx((float)(0), num(b7(id_38, style_39))))); js_assign(t_107, (tru(get(b5(id_38), W[78], &C[9])) ? js_objlit(KT[8], Vs({ N(mx((float)(0), num(c_40))) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_107, (tru(js_mcall(get(b5(id_38), W[44], &C[10]), W[79], M_includes, 1, Vs({ TRIM_5 }))) ? js_objlit(KT[9], Vs({ N((float)(0)) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_107, js_fromEntries(js_mcall(b8(b5(id_38)), W[81], M_map, 1, Vs({ js_fn(w13, nullptr, 0) })))); js_assign(t_107, more_41); t_107; });
}
static V w12(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b12((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* col, avatar-parts.js:46 */
static V b11(V pal_36, V hex_37) {
return js_mcall(idx(COLORS_1, pal_36), W[77], M_indexOf, 1, Vs({ hex_37 }));
}
static V w11(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b11((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* MAN, avatar-parts.js:47 */
static V b14() {
return js_objlit(KT[10], Vs({ b12(S(W[73]), S(W[82]), N((float)(2)), UNDEF), b12(S(W[83]), S(W[84]), UNDEF, UNDEF), b12(S(W[85]), S(W[86]), N((float)(0)), UNDEF), b12(S(W[87]), S(W[88]), N((float)(0)), UNDEF), b12(S(W[89]), S(W[90]), N((float)(0)), UNDEF), b12(S(W[91]), S(W[92]), UNDEF, UNDEF), b12(S(W[93]), S(W[94]), N((float)(0)), UNDEF), b12(S(W[95]), S(W[96]), N((float)(0)), UNDEF), b12(S(W[97]), S(W[84]), UNDEF, UNDEF), b12(S(W[98]), S(W[96]), N((float)(0)), UNDEF), b12(S(W[99]), S(W[100]), b11(S(W[101]), S(W[102])), UNDEF), b12(S(W[103]), S(W[96]), b11(S(W[101]), S(W[102])), UNDEF), b12(S(W[104]), S(W[105]), b11(S(W[101]), S(W[106])), UNDEF), b12(S(W[107]), S(W[108]), N((float)(0)), UNDEF), b12(S(W[109]), S(W[110]), b11(S(W[101]), S(W[111])), UNDEF), b12(S(W[112]), S(W[113]), b11(S(W[101]), S(W[102])), UNDEF), b12(S(W[114]), S(W[96]), b11(S(W[101]), S(W[115])), UNDEF), b12(S(W[116]), S(W[96]), b11(S(W[101]), S(W[102])), UNDEF), b12(S(W[117]), S(W[118]), N((float)(0)), UNDEF) }), 19);
}
static V w14(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b14()); }
/* WOMAN, avatar-parts.js:51 */
static V b15() {
return ({ V t_106 = js_objlit(nullptr, nullptr, 0); js_assign(t_106, b14()); js_put(t_106, W[73], b12(S(W[73]), S(W[119]), N((float)(2)), UNDEF)); js_put(t_106, W[83], b12(S(W[83]), S(W[120]), UNDEF, UNDEF)); js_put(t_106, W[85], b12(S(W[85]), S(W[121]), N((float)(0)), UNDEF)); js_put(t_106, W[87], b12(S(W[87]), S(W[122]), N((float)(0)), UNDEF)); js_put(t_106, W[89], b12(S(W[89]), S(W[123]), N((float)(0)), UNDEF)); js_put(t_106, W[93], b12(S(W[93]), S(W[94]), N((float)(1)), UNDEF)); t_106; });
}
static V w15(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b15()); }
/* change, avatar-parts.js:53 */
static V b17(V av_44, V id_45, V attr_46, V v_47) {
V a_48 = b16(av_44); (void)a_48;
if ((eq(attr_46, STYLE_3))) { attr_46 = S(W[70]); }
if ((eq(attr_46, COLOR_4))) { attr_46 = S(W[71]); }
if ((eq(attr_46, TRIM_5))) { attr_46 = S(W[72]); }
if ((((eq(id_45, S(W[73]))) && (eq(attr_46, S(W[70])))) && (!eq(v_47, get(get(a_48, W[73], &C[3]), W[70], &C[4]))))) { V was_49 = (tru(get(get(a_48, W[73], &C[5]), W[70], &C[6])) ? b15() : b14()); (void)was_49;
V now_50 = (tru(v_47) ? b15() : b14()); (void)now_50;
{ V l_108 = PARTS_6; if (l_108.t != T_OBJ || l_108.o->kind != K_ARR) js_bad("for of"); else for (int i_109 = 0; i_109 < l_108.o->n; i_109++) { V p_51 = l_108.o->v[i_109]; (void)p_51; { if (((!eq(get(p_51, W[75], &C[12]), S(W[73]))) && (eq(js_json(idx(a_48, get(p_51, W[75], &C[13]))), js_json(idx(was_49, get(p_51, W[75], &C[14]))))))) { setidx(a_48, get(p_51, W[75], &C[16]), idx(now_50, get(p_51, W[75], &C[15]))); } } } } }
if (((eq(id_45, S(W[85]))) && (eq(attr_46, S(W[71]))))) { { V l_111 = js_arr(Vs({ S(W[89]), S(W[95]) }), 2); if (l_111.t != T_OBJ || l_111.o->kind != K_ARR) js_bad("for of"); else for (int i_112 = 0; i_112 < l_111.o->n; i_112++) { V k_52 = l_111.o->v[i_112]; (void)k_52; { if ((eq(get(idx(a_48, k_52), W[71], &C[17]), get(get(a_48, W[85], &C[18]), W[71], &C[19])))) { set(idx(a_48, k_52), W[71], v_47, &C[20]); } } } } }
setidx(idx(a_48, id_45), attr_46, v_47);
return a_48;
return UNDEF;
}
static V w17(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b17((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-parts.js:61 */
static float b19(V *E) {
bset(E[0].o, val((float)((int32_t)num(js_add(E[0].o->v[0], 1831565813.f)) | (int32_t)(float)(0))));
float q_55 = (float)((int32_t)(float)((int32_t)num(E[0].o->v[0]) ^ (int32_t)(float)((uint32_t)(int32_t)num(E[0].o->v[0]) >> (int32_t)(float)(15))) * (int32_t)(float)((int32_t)(float)(1) | (int32_t)num(E[0].o->v[0]))); (void)q_55;
q_55 = (float)((int32_t)(q_55 + (float)((int32_t)(float)((int32_t)q_55 ^ (int32_t)(float)((uint32_t)(int32_t)q_55 >> (int32_t)(float)(7))) * (int32_t)(float)((int32_t)(float)(61) | (int32_t)q_55))) ^ (int32_t)q_55);
return ((float)((uint32_t)(int32_t)(float)((int32_t)q_55 ^ (int32_t)(float)((uint32_t)(int32_t)q_55 >> (int32_t)(float)(14))) >> (int32_t)(float)(0)) / 4294967296.f);
return 0;
}
static V w19(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b19(E)); }
/* dice, avatar-parts.js:61 */
static V b18(float seed_53) {
return js_dice(val(seed_53));
}
static V w18(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b18((n > 0 ? num(A[0]) : NAN))); }
/* any, avatar-parts.js:63 */
static float b21(V *E, float n_65) {
return floorf((num(js_call(E[0], 0, nullptr)) * n_65));
}
static V w21(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b21(E, (n > 0 ? num(A[0]) : NAN))); }
/* near, avatar-parts.js:63 */
static float b22(V *E, float w_66) {
return mx((float)(0), mn((float)(1), (0.5f + ((num(js_add(js_call(E[0], 0, nullptr), js_call(E[0], 0, nullptr))) - (float)(1)) * w_66))));
}
static V w22(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b22(E, (n > 0 && A[0].t != T_UNDEF ? num(A[0]) : 0.3f))); }
/* one, avatar-parts.js:63 */
static V b23(V *E, V l_67) {
return idx(l_67, js_call(E[0], 1, Vs({ N(js_len(l_67)) })));
}
static V w23(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b23(E, (n > 0 ? A[0] : UNDEF))); }
/* pick, avatar-parts.js:65 */
static V b24(V *E, V id_70, V p_121) {
V names_71 = p_121; (void)names_71; set(idx(E[0], id_70), W[70], b7(id_70, js_call(E[1], 1, Vs({ names_71 }))), &C[33]);
return UNDEF;
}
static V w24(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b24(E, (n > 0 ? A[0] : UNDEF), js_arr(n > 1 ? A + 1 : nullptr, n > 1 ? n - 1 : 0))); }
/* none, avatar-parts.js:65 */
static V b25(V *E, V id_72, float chance_73) {
if (((num(js_call(E[0], 0, nullptr)) < chance_73))) { set(idx(E[1], id_72), W[70], b7(id_72, S(W[96])), &C[34]); }
return UNDEF;
}
static V w25(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b25(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* random, avatar-parts.js:62 */
static V b20(V seed_56) {
V d_57 = b18(num(seed_56)); (void)d_57;
V av_58 = js_objlit(nullptr, nullptr, 0); (void)av_58;
V any_59 = js_fn(w21, Vs({ d_57 }), 1); (void)any_59;
V near_60 = js_fn(w22, Vs({ d_57 }), 1); (void)near_60;
V one_61 = js_fn(w23, Vs({ any_59 }), 1); (void)one_61;
bool woman_62 = (num(js_call(d_57, 0, nullptr)) < 0.5f); (void)woman_62;
{ V l_115 = PARTS_6; if (l_115.t != T_OBJ || l_115.o->kind != K_ARR) js_bad("for of"); else for (int i_116 = 0; i_116 < l_115.o->n; i_116++) { V p_68 = l_115.o->v[i_116]; (void)p_68; { if ((eq(get(p_68, W[124], &C[21]), N((float)(2))))) { continue; }
setidx(av_58, get(p_68, W[75], &C[23]), js_objlit(KT[11], Vs({ js_call(any_59, 1, Vs({ N(js_len(get(p_68, W[76], &C[22]))) })) }), 1));
if (tru(get(p_68, W[78], &C[24]))) { set(idx(av_58, get(p_68, W[75], &C[26])), W[71], js_call(any_59, 1, Vs({ N(js_len(idx(COLORS_1, get(p_68, W[78], &C[25])))) })), &C[27]); }
{ V l_118 = b8(p_68); if (l_118.t != T_OBJ || l_118.o->kind != K_ARR) js_bad("for of"); else for (int i_119 = 0; i_119 < l_118.o->n; i_119++) { V a_69 = l_118.o->v[i_119]; (void)a_69; { setidx(idx(av_58, get(p_68, W[75], &C[28])), a_69, js_call(near_60, 1, Vs({ N(0.45f) }))); } } }
if (tru(js_mcall(get(p_68, W[44], &C[29]), W[79], M_includes, 1, Vs({ TRIM_5 })))) { set(idx(av_58, get(p_68, W[75], &C[31])), W[72], (((num(js_call(d_57, 0, nullptr)) < 0.55f)) ? N((float)(0)) : js_add((float)(1), js_call(any_59, 1, Vs({ N(js_len(get(COLORS_1, W[101], &C[30]))) })))), &C[32]); } } } }
V pick_63 = js_fn(w24, Vs({ av_58, one_61 }), 2); (void)pick_63;
V none_64 = js_fn(w25, Vs({ d_57, av_58 }), 2); (void)none_64;
set(get(av_58, W[73], &C[35]), W[70], val(((woman_62) ? 1 : 0)), &C[36]);
set(get(av_58, W[73], &C[37]), W[24], js_call(near_60, 1, Vs({ N(0.5f) })), &C[38]);
set(get(av_58, W[73], &C[39]), W[71], (((num(js_call(d_57, 0, nullptr)) < 0.93f)) ? js_call(any_59, 1, Vs({ N((float)(9)) })) : js_add((float)(9), js_call(any_59, 1, Vs({ N((float)(6)) })))), &C[40]);
if (((num(js_call(d_57, 0, nullptr)) < 0.8f))) { if ((woman_62)) { (void)js_call(pick_63, 18, Vs({ S(W[85]), S(W[125]), S(W[126]), S(W[127]), S(W[121]), S(W[128]), S(W[129]), S(W[130]), S(W[131]), S(W[132]), S(W[133]), S(W[134]), S(W[135]), S(W[136]), S(W[137]), S(W[138]), S(W[139]), S(W[140]) })); } else { (void)js_call(pick_63, 18, Vs({ S(W[85]), S(W[86]), S(W[141]), S(W[142]), S(W[134]), S(W[143]), S(W[144]), S(W[132]), S(W[133]), S(W[145]), S(W[146]), S(W[135]), S(W[147]), S(W[148]), S(W[149]), S(W[150]), S(W[136]), S(W[140]) })); } }
set(get(av_58, W[85], &C[41]), W[71], (((num(js_call(d_57, 0, nullptr)) < 0.8f)) ? js_call(any_59, 1, Vs({ N((float)(12)) })) : js_add((float)(12), js_call(any_59, 1, Vs({ N((float)(5)) })))), &C[42]);
set(get(av_58, W[89], &C[47]), W[71], ({ auto t_122 = get(get(av_58, W[85], &C[43]), W[71], &C[44]); set(get(av_58, W[95], &C[45]), W[71], t_122, &C[46]); t_122; }), &C[48]);
(void)js_call(none_64, 2, Vs({ S(W[89]), N(0.02f) }));
if (((eq(get(get(av_58, W[89], &C[49]), W[70], &C[50]), b7(S(W[89]), S(W[96])))) && ((num(js_call(d_57, 0, nullptr)) < 0.8f)))) { (void)js_call(pick_63, 3, Vs({ S(W[89]), S(W[90]), S(W[151]) })); }
(void)js_call(none_64, 2, Vs({ S(W[95]), N(((woman_62) ? (float)(1) : 0.55f)) }));
if (!(woman_62)) { (void)js_call(pick_63, 4, Vs({ S(W[97]), S(W[84]), S(W[84]), S(W[152]) })); }
if (((eq(get(get(av_58, W[97], &C[51]), W[70], &C[52]), N((float)(1)))) && ((num(js_call(d_57, 0, nullptr)) < 0.7f)))) { set(get(av_58, W[97], &C[53]), W[70], val(0), &C[54]); }
if (((woman_62) && ((num(js_call(d_57, 0, nullptr)) < 0.6f)))) { (void)js_call(pick_63, 5, Vs({ S(W[87]), S(W[122]), S(W[153]), S(W[154]), S(W[155]) })); }
set(get(av_58, W[93], &C[55]), W[71], ((woman_62) ? js_call(any_59, 1, Vs({ N((float)(6)) })) : (((num(js_call(d_57, 0, nullptr)) < 0.85f)) ? N((float)(0)) : js_call(any_59, 1, Vs({ N((float)(4)) })))), &C[56]);
if (((num(js_call(d_57, 0, nullptr)) < 0.6f))) { (void)js_call(pick_63, 5, Vs({ S(W[93]), S(W[94]), S(W[156]), S(W[157]), S(W[158]) })); }
(void)js_call(none_64, 2, Vs({ S(W[91]), N(0.5f) }));
if ((eq(get(get(av_58, W[91], &C[57]), W[70], &C[58]), b7(S(W[91]), S(W[96]))))) { (void)js_call(pick_63, 4, Vs({ S(W[91]), S(W[92]), S(W[159]), S(W[160]) })); }
(void)js_call(none_64, 2, Vs({ S(W[98]), N(0.7f) }));
(void)js_call(none_64, 2, Vs({ S(W[114]), N(0.68f) }));
(void)js_call(none_64, 2, Vs({ S(W[116]), N(0.78f) }));
(void)js_call(none_64, 2, Vs({ S(W[99]), N(0.5f) }));
(void)js_call(none_64, 2, Vs({ S(W[103]), N(0.55f) }));
(void)js_call(none_64, 2, Vs({ S(W[107]), N(0.55f) }));
if (!(woman_62)) { if ((eq(get(get(av_58, W[104], &C[59]), W[70], &C[60]), b7(S(W[104]), S(W[161]))))) { (void)js_call(pick_63, 3, Vs({ S(W[104]), S(W[105]), S(W[162]) })); }
if ((js_retest("kirt|Tutu", idx(get(b5(S(W[109])), W[76], &C[61]), get(get(av_58, W[109], &C[62]), W[70], &C[63]))))) { (void)js_call(pick_63, 3, Vs({ S(W[109]), S(W[110]), S(W[163]) })); }
if ((eq(get(get(av_58, W[112], &C[64]), W[70], &C[65]), b7(S(W[112]), S(W[164]))))) { (void)js_call(pick_63, 3, Vs({ S(W[112]), S(W[113]), S(W[165]) })); } }
set(av_58, W[117], js_objlit(KT[12], Vs({ (((num(js_call(d_57, 0, nullptr)) < 0.5f)) ? b7(S(W[117]), js_call(one_61, 1, Vs({ js_arr(Vs({ S(W[118]), S(W[166]) }), 2) }))) : js_call(any_59, 1, Vs({ N(js_len(get(b5(S(W[117])), W[76], &C[66]))) }))), (((num(js_call(d_57, 0, nullptr)) < 0.8f)) ? N((float)(0)) : js_add((float)(1), js_call(any_59, 1, Vs({ N(js_len(get(COLORS_1, W[101], &C[67]))) })))), js_call(near_60, 1, Vs({ N(0.45f) })) }), 3), &C[68]);
if ((eq(get(get(av_58, W[109], &C[69]), W[71], &C[70]), get(get(av_58, W[104], &C[71]), W[71], &C[72])))) { set(get(av_58, W[109], &C[76]), W[71], val(fmodf(num(js_add(get(get(av_58, W[104], &C[73]), W[71], &C[74]), (float)(3))), js_len(get(COLORS_1, W[101], &C[75])))), &C[77]); }
return av_58;
return UNDEF;
}
static V w20(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b20((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b28(V *E, V a_76) {
return js_arr(Vs({ get(E[0], W[75], &C[81]), a_76 }), 2);
}
static V w28(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b28(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b27(V p_75) {
return ({ V t_124 = js_arr(nullptr, 0); js_push(t_124, js_arr(Vs({ get(p_75, W[75], &C[78]), S(W[70]) }), 2)); js_push_all(t_124, (tru(get(p_75, W[78], &C[79])) ? js_arr(Vs({ js_arr(Vs({ get(p_75, W[75], &C[80]), S(W[71]) }), 2) }), 1) : js_arr(nullptr, 0))); js_push_all(t_124, js_mcall(b8(p_75), W[81], M_map, 1, Vs({ js_fn(w28, Vs({ p_75 }), 1) }))); t_124; });
}
static V w27(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b27((n > 0 ? A[0] : UNDEF))); }
/* list, avatar-parts.js:81 */
static V b26(V l_74) {
return js_mcall(l_74, W[168], M_flatMap, 1, Vs({ js_fn(w27, nullptr, 0) }));
}
static V w26(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b26((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:85 */
static bool b38(V p_90) {
return !tru(get(p_90, W[124], &C[82]));
}
static V w38(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b38((n > 0 ? A[0] : UNDEF))); }
/* isSlider, avatar-parts.js:82 */
static bool b34(V k_82) {
return ((js_len(k_82) > (float)(1)));
}
static V w34(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b34((n > 0 ? A[0] : UNDEF))); }
/* read, avatar-parts.js:84 */
static V b37(V text_86) {
V t_87 = js_mcall(S(js_tostr(({ auto t_123 = text_86; tru(t_123) ? t_123 : S(W[167]); }))), W[30], M_trim, 0, nullptr); (void)t_87;
float least_88 = ((float)(1) + js_len(b26(js_mcall(PARTS_6, W[80], M_filter, 1, Vs({ js_fn(w38, nullptr, 0) }))))); (void)least_88;
if ((((!eq(idx(t_87, 0), S(W[169]))) || ((js_len(t_87) < least_88))) || ((js_len(t_87) > (js_len(fields_23) + (float)(1)))))) { return NUL_(); }
V av_89 = b14(); (void)av_89;
{ int i_91 = 0; (void)i_91; for (; (((float)(i_91) < (js_len(t_87) - (float)(1)))); i_91++) { V t_125 = idx(fields_23, i_91); V id_92 = idx(t_125, 0); (void)id_92; V k_93 = idx(t_125, 1); (void)k_93;
V n_94 = js_mcall(ABC_21, W[77], M_indexOf, 1, Vs({ idx(t_87, (i_91 + 1)) })); (void)n_94;
V p_95 = b5(id_92); (void)p_95;
if (((((((num(n_94) < (float)(0))) || ((eq(k_93, S(W[70]))) && ((num(n_94) >= js_len(get(p_95, W[76], &C[83])))))) || ((eq(k_93, S(W[71]))) && ((num(n_94) >= js_len(idx(COLORS_1, get(p_95, W[78], &C[84]))))))) || ((eq(k_93, S(W[72]))) && ((num(n_94) > js_len(get(COLORS_1, W[101], &C[85])))))) || ((b34(k_93)) && ((num(n_94) > (float)(50)))))) { return NUL_(); }
setidx(idx(av_89, id_92), k_93, ((b34(k_93)) ? N((num(n_94) / (float)(50))) : n_94)); } }
return av_89;
return UNDEF;
}
static V w37(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b37((n > 0 ? A[0] : UNDEF))); }
/* palette, avatar-parts.js:43 */
static V b10(V p_34, V attr_35) {
return ((eq(attr_35, TRIM_5)) ? ({ V t_127 = js_arr(nullptr, 0); js_push(t_127, S(W[167])); js_push_all(t_127, get(COLORS_1, W[101], &C[88])); t_127; }) : idx(COLORS_1, get(p_34, W[78], &C[89])));
}
static V w10(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b10((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b29(V p_77) {
return !tru(get(p_77, W[124], &C[90]));
}
static V w29(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b29((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b30(V p_78) {
return (eq(get(p_78, W[124], &C[91]), N((float)(1))));
}
static V w30(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b30((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b31(V p_79) {
return js_mcall(get(p_79, W[44], &C[92]), W[79], M_includes, 1, Vs({ TRIM_5 }));
}
static V w31(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b31((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b32(V p_80) {
return js_arr(Vs({ get(p_80, W[75], &C[93]), S(W[72]) }), 2);
}
static V w32(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b32((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b33(V p_81) {
return (eq(get(p_81, W[124], &C[94]), N((float)(2))));
}
static V w33(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b33((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:83 */
static V b36(V *E, V p_129) {
V id_84 = idx(p_129, 0); (void)id_84; V k_85 = idx(p_129, 1); (void)k_85; return idx(ABC_21, mx((float)(0), mn((js_len(ABC_21) - (float)(1)), num(((b34(k_85)) ? N(rnd((num(idx(idx(E[0], id_84), k_85)) * (float)(50)))) : idx(idx(E[0], id_84), k_85))))));
}
static V w36(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b36(E, (n > 0 ? A[0] : UNDEF))); }
/* code, avatar-parts.js:83 */
static V b35(V av_83) {
return js_add(S(W[169]), js_mcall(js_mcall(fields_23, W[81], M_map, 1, Vs({ js_fn(w36, Vs({ av_83 }), 1) })), W[398], M_join, 1, Vs({ S(W[167]) })));
}
static V w35(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b35((n > 0 ? A[0] : UNDEF))); }
/* hand, avatar-parts.js:89 */
static V b39(V av_96) {
return ({ auto t_130 = ({ auto t_131 = idx(get(COLORS_1, W[117], &C[95]), get(get(av_96, W[117], &C[96]), W[71], &C[97])); tru(t_131) ? t_131 : idx(GLOVES_2, idx(get(b5(S(W[117])), W[76], &C[98]), get(get(av_96, W[117], &C[99]), W[70], &C[100]))); }); tru(t_130) ? t_130 : idx(get(COLORS_1, W[223], &C[101]), get(get(av_96, W[73], &C[102]), W[71], &C[103])); });
}
static V w39(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b39((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b40(V av_97, V id_98, V attr_99) {
return ((eq(attr_99, TRIM_5)) ? js_mcall(get(js_global("window"), W[399], &C[104]), W[400], M_none, 1, Vs({ idx(idx(COLORS_1, get(b5(id_98), W[78], &C[105])), get(idx(av_97, id_98), W[71], &C[106])) })) : ((eq(id_98, S(W[117]))) ? b39(av_97) : idx(get(COLORS_1, W[223], &C[107]), get(get(av_97, W[73], &C[108]), W[71], &C[109]))));
}
static V w40(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b40((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b41(V av_100, V id_101) {
return (tru(get(idx(av_100, id_101), W[72], &C[110])) ? idx(get(COLORS_1, W[101], &C[111]), (num(get(idx(av_100, id_101), W[72], &C[112])) - (float)(1))) : NUL_());
}
static V w41(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b41((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b42(V av_102, V id_103) {
return idx(idx(COLORS_1, get(b5(id_103), W[78], &C[113])), get(idx(av_102, id_103), W[71], &C[114]));
}
static V w42(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b42((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b43(V av_104, V id_105) {
return idx(get(b5(id_105), W[76], &C[115]), get(idx(av_104, id_105), W[70], &C[116]));
}
static V w43(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b43((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* the script avatar-parts.js */
static void s44(void) {
change_18 = js_fn(w17, nullptr, 0); dice_19 = js_fn(w18, nullptr, 0); random_20 = js_fn(w20, nullptr, 0); read_26 = js_fn(w37, nullptr, 0); 
COLORS_1 = js_objlit(KT[13], Vs({ js_arr(Vs({ S(W[170]), S(W[171]), S(W[172]), S(W[173]), S(W[174]), S(W[175]), S(W[176]), S(W[177]), S(W[178]), S(W[179]), S(W[180]), S(W[181]), S(W[182]), S(W[183]), S(W[0]) }), 15), js_arr(Vs({ S(W[0]), S(W[184]), S(W[185]), S(W[186]), S(W[187]), S(W[188]), S(W[189]), S(W[190]), S(W[191]), S(W[192]), S(W[193]), S(W[194]), S(W[115]), S(W[195]), S(W[196]), S(W[197]), S(W[179]) }), 17), js_arr(Vs({ S(W[0]), S(W[198]), S(W[199]), S(W[200]), S(W[201]), S(W[202]), S(W[203]), S(W[204]), S(W[205]), S(W[206]), S(W[207]), S(W[208]) }), 12), js_arr(Vs({ S(W[167]), S(W[207]), S(W[209]), S(W[210]), S(W[211]), S(W[212]), S(W[195]), S(W[0]) }), 8), js_arr(Vs({ S(W[0]), S(W[179]), S(W[106]), S(W[213]), S(W[214]), S(W[111]), S(W[215]), S(W[197]), S(W[216]), S(W[217]), S(W[218]), S(W[219]), S(W[102]), S(W[211]), S(W[115]), S(W[220]), S(W[195]), S(W[221]), S(W[187]), S(W[222]) }), 20) }), 5);
set(COLORS_1, W[117], ({ V t_126 = js_arr(nullptr, 0); js_push(t_126, S(W[167])); js_push_all(t_126, get(COLORS_1, W[101], &C[86])); t_126; }), &C[87]);
GLOVES_2 = js_objlit(KT[14], Vs({ S(W[102]), S(W[106]), S(W[102]), S(W[214]), S(W[214]) }), 5);
STYLE_3 = S(W[22]);
COLOR_4 = S(W[29]);
TRIM_5 = S(W[30]);
PARTS_6 = js_arr(Vs({ js_objlit(KT[15], Vs({ S(W[73]), S(W[230]), js_arr(Vs({ S(W[231]) }), 1), S(W[223]), S(W[232]), js_arr(Vs({ STYLE_3, S(W[24]), S(W[25]), COLOR_4 }), 4), js_arr(Vs({ S(W[82]), S(W[119]) }), 2) }), 7), js_objlit(KT[16], Vs({ S(W[83]), S(W[236]), js_arr(Vs({ S(W[237]), N(1.75f) }), 2), js_arr(Vs({ STYLE_3, S(W[23]) }), 2), js_arr(Vs({ S(W[84]), S(W[120]), S(W[126]), S(W[238]), S(W[239]), S(W[152]), S(W[240]) }), 7) }), 5), js_objlit(KT[17], Vs({ S(W[85]), S(W[241]), js_arr(Vs({ S(W[85]), N(2.35f) }), 2), S(W[85]), js_arr(Vs({ STYLE_3, S(W[26]), S(W[23]), COLOR_4 }), 4), js_arr(Vs({ S(W[86]), S(W[141]), S(W[142]), S(W[134]), S(W[143]), S(W[144]), S(W[132]), S(W[133]), S(W[145]), S(W[146]), S(W[125]), S(W[126]), S(W[127]), S(W[121]), S(W[128]), S(W[129]), S(W[130]), S(W[135]), S(W[131]), S(W[147]), S(W[136]), S(W[148]), S(W[137]), S(W[138]), S(W[149]), S(W[150]), S(W[139]), S(W[140]) }), 28) }), 6), js_objlit(KT[17], Vs({ S(W[87]), S(W[242]), js_arr(Vs({ S(W[237]), N(1.45f) }), 2), S(W[87]), js_arr(Vs({ STYLE_3, S(W[23]), S(W[27]), COLOR_4 }), 4), js_arr(Vs({ S(W[88]), S(W[84]), S(W[154]), S(W[153]), S(W[122]), S(W[243]), S(W[244]), S(W[245]), S(W[155]), S(W[246]), S(W[247]), S(W[248]), S(W[249]), S(W[250]), S(W[251]) }), 15) }), 6), js_objlit(KT[17], Vs({ S(W[89]), S(W[252]), js_arr(Vs({ S(W[237]), N(1.45f) }), 2), S(W[85]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[90]), S(W[151]), S(W[123]), S(W[253]), S(W[254]), S(W[255]), S(W[256]), S(W[257]), S(W[96]) }), 9) }), 6), js_objlit(KT[16], Vs({ S(W[91]), S(W[258]), js_arr(Vs({ S(W[237]), N(1.45f) }), 2), js_arr(Vs({ STYLE_3, S(W[23]) }), 2), js_arr(Vs({ S(W[92]), S(W[159]), S(W[160]), S(W[126]), S(W[239]), S(W[259]), S(W[260]), S(W[261]), S(W[244]), S(W[96]), S(W[262]), S(W[155]) }), 12) }), 5), js_objlit(KT[17], Vs({ S(W[93]), S(W[263]), js_arr(Vs({ S(W[237]), N(1.45f) }), 2), S(W[224]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[94]), S(W[156]), S(W[157]), S(W[158]), S(W[151]), S(W[264]), S(W[265]), S(W[266]), S(W[267]), S(W[268]), S(W[269]), S(W[270]), S(W[271]), S(W[272]), S(W[273]) }), 15) }), 6), js_objlit(KT[17], Vs({ S(W[95]), S(W[274]), js_arr(Vs({ S(W[237]), N(1.6f) }), 2), S(W[85]), js_arr(Vs({ STYLE_3, S(W[26]), COLOR_4 }), 3), js_arr(Vs({ S(W[96]), S(W[275]), S(W[276]), S(W[277]), S(W[278]), S(W[279]), S(W[280]), S(W[281]), S(W[282]), S(W[283]) }), 10) }), 6), js_objlit(KT[18], Vs({ S(W[114]), S(W[284]), N((float)(1)), js_arr(Vs({ S(W[237]), N(1.45f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[96]), S(W[285]), S(W[286]), S(W[287]), S(W[288]), S(W[289]), S(W[246]), S(W[290]), S(W[291]) }), 9) }), 7), js_objlit(KT[16], Vs({ S(W[97]), S(W[292]), js_arr(Vs({ S(W[237]), N(1.6f) }), 2), js_arr(Vs({ STYLE_3, S(W[23]) }), 2), js_arr(Vs({ S(W[84]), S(W[152]), S(W[293]), S(W[294]) }), 4) }), 5), js_objlit(KT[17], Vs({ S(W[98]), S(W[295]), js_arr(Vs({ S(W[237]), N(1.5f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[96]), S(W[84]), S(W[238]), S(W[296]), S(W[297]), S(W[298]), S(W[299]), S(W[246]), S(W[300]), S(W[248]), S(W[301]), S(W[302]) }), 12) }), 6), js_objlit(KT[17], Vs({ S(W[99]), S(W[303]), js_arr(Vs({ S(W[237]), N(1.9f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[96]), S(W[100]), S(W[238]), S(W[265]), S(W[304]), S(W[305]), S(W[306]), S(W[307]) }), 8) }), 6), js_objlit(KT[17], Vs({ S(W[103]), S(W[308]), js_arr(Vs({ S(W[103]), N(2.45f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4, TRIM_5 }), 4), js_arr(Vs({ S(W[96]), S(W[309]), S(W[310]), S(W[311]), S(W[312]), S(W[313]), S(W[314]), S(W[315]), S(W[316]), S(W[317]), S(W[318]), S(W[319]), S(W[320]), S(W[321]), S(W[322]), S(W[323]), S(W[324]), S(W[325]), S(W[326]), S(W[327]), S(W[328]), S(W[329]), S(W[330]), S(W[331]) }), 24) }), 6), js_objlit(KT[17], Vs({ S(W[104]), S(W[332]), js_arr(Vs({ S(W[333]), N(2.2f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), S(W[28]), COLOR_4, TRIM_5 }), 5), js_arr(Vs({ S(W[105]), S(W[334]), S(W[335]), S(W[162]), S(W[336]), S(W[337]), S(W[338]), S(W[161]), S(W[339]), S(W[340]), S(W[341]), S(W[342]), S(W[244]), S(W[343]), S(W[344]), S(W[345]), S(W[346]), S(W[347]) }), 18) }), 6), js_objlit(KT[17], Vs({ S(W[107]), S(W[348]), js_arr(Vs({ S(W[333]), N(1.6f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[96]), S(W[108]), S(W[349]), S(W[350]), S(W[351]), S(W[352]), S(W[353]), S(W[354]), S(W[326]), S(W[355]) }), 10) }), 6), js_objlit(KT[18], Vs({ S(W[117]), S(W[356]), N((float)(2)), js_arr(Vs({ S(W[117]), N(2.05f) }), 2), S(W[117]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[118]), S(W[166]), S(W[357]), S(W[358]), S(W[359]), S(W[360]), S(W[330]), S(W[90]), S(W[225]), S(W[226]), S(W[227]), S(W[361]), S(W[362]), S(W[228]), S(W[229]) }), 15) }), 7), js_objlit(KT[17], Vs({ S(W[109]), S(W[363]), js_arr(Vs({ S(W[364]), N((float)(2)) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), S(W[26]), COLOR_4, TRIM_5 }), 5), js_arr(Vs({ S(W[110]), S(W[365]), S(W[239]), S(W[366]), S(W[163]), S(W[367]), S(W[368]), S(W[369]), S(W[370]), S(W[371]), S(W[372]), S(W[373]), S(W[374]), S(W[346]) }), 14) }), 6), js_objlit(KT[17], Vs({ S(W[112]), S(W[375]), js_arr(Vs({ S(W[376]), N(1.3f) }), 2), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4, TRIM_5 }), 4), js_arr(Vs({ S(W[113]), S(W[377]), S(W[165]), S(W[378]), S(W[379]), S(W[164]), S(W[380]), S(W[381]), S(W[382]), S(W[383]), S(W[384]), S(W[385]), S(W[386]), S(W[387]) }), 14) }), 6), js_objlit(KT[18], Vs({ S(W[116]), S(W[388]), N((float)(1)), js_arr(Vs({ S(W[231]) }), 1), S(W[101]), js_arr(Vs({ STYLE_3, S(W[23]), COLOR_4 }), 3), js_arr(Vs({ S(W[96]), S(W[389]), S(W[390]), S(W[391]), S(W[392]), S(W[393]), S(W[394]), S(W[395]), S(W[396]) }), 9) }), 7) }), 19);
ATTR_7 = js_objlit(KT[1], Vs({ S(W[13]), S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]) }), 9);
ENDS_8 = js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[31]), S(W[32]) }), 2), js_arr(Vs({ S(W[33]), S(W[34]) }), 2), js_arr(Vs({ S(W[35]), S(W[36]) }), 2), js_arr(Vs({ S(W[33]), S(W[37]) }), 2), js_arr(Vs({ S(W[38]), S(W[27]) }), 2), js_arr(Vs({ S(W[33]), S(W[37]) }), 2) }), 6);
part_9 = js_fn(w5, nullptr, 0);
of_10 = js_fn(w7, nullptr, 0);
sliders_11 = js_fn(w8, nullptr, 0);
palette_12 = js_fn(w10, nullptr, 0);
col_13 = js_fn(w11, nullptr, 0);
set_14 = js_fn(w12, nullptr, 0);
MAN_15 = js_fn(w14, nullptr, 0);
WOMAN_16 = js_fn(w15, nullptr, 0);
copy_17 = js_fn(w16, nullptr, 0);



ABC_21 = S(W[397]);
list_22 = js_fn(w26, nullptr, 0);
fields_23 = ({ V t_128 = js_arr(nullptr, 0); js_push_all(t_128, b26(js_mcall(PARTS_6, W[80], M_filter, 1, Vs({ js_fn(w29, nullptr, 0) })))); js_push_all(t_128, b26(js_mcall(PARTS_6, W[80], M_filter, 1, Vs({ js_fn(w30, nullptr, 0) })))); js_push_all(t_128, js_mcall(js_mcall(PARTS_6, W[80], M_filter, 1, Vs({ js_fn(w31, nullptr, 0) })), W[81], M_map, 1, Vs({ js_fn(w32, nullptr, 0) }))); js_push_all(t_128, b26(js_mcall(PARTS_6, W[80], M_filter, 1, Vs({ js_fn(w33, nullptr, 0) })))); t_128; });
isSlider_24 = js_fn(w34, nullptr, 0);
code_25 = js_fn(w35, nullptr, 0);

hand_27 = js_fn(w39, nullptr, 0);
set(js_global("window"), W[418], js_objlit(KT[19], Vs({ PARTS_6, COLORS_1, ATTR_7, ENDS_8, part_9, of_10, sliders_11, palette_12, js_fn(w40, nullptr, 0), hand_27, js_fn(w41, nullptr, 0), MAN_15, WOMAN_16, copy_17, change_18, random_20, dice_19, code_25, read_26, js_fn(w42, nullptr, 0), js_fn(w43, nullptr, 0) }), 21), &C[117]);

}
/* from, avatar-moves.js:101 */
static float b55(V *E, float a_190, float b_191) {
return (a_190 + ((b_191 - a_190) * num(js_call(E[0], 0, nullptr))));
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:102 */
static V b56(V *E) {
V a_192 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_192;
V l_193 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_193;
V f_194 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_194;
return js_arr(Vs({ N(((cosf(num(a_192)) * num(l_193)) * ((float)(1) - (fabsf(num(f_194)) * 0.3f)))), N((sinf(num(a_192)) * num(l_193))), f_194 }), 3);
return UNDEF;
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E)); }
/* foot, avatar-moves.js:103 */
static V b58(V *E, V m_201) {
return ((eq(N((float)(num(E[0]))), m_201)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b47(V p_213) {
V o_161 = p_213; (void)o_161; return ({ V t_215 = ({ V t_216 = js_arr(nullptr, 0); js_push(t_216, js_objlit(nullptr, nullptr, 0)); js_push(t_216, STAND_132); js_push_all(t_216, o_161); t_216; }); V t_214 = idx(t_215, 0); for (int i_ = 1; i_ < t_215.o->n; i_++) js_assign(t_214, t_215.o->v[i_]); t_214; });
}
static V w47(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b47(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:103 */
static V b57(V *E) {
bool low_195 = (num(js_call(E[0], 0, nullptr)) < 0.3f); (void)low_195;
int up_196 = (((num(js_call(E[0], 0, nullptr)) < 0.45f)) ? 0 : (((num(js_call(E[0], 0, nullptr)) < 0.5f)) ? 1 : 2)); (void)up_196;
V w_197 = js_call(E[1], 2, Vs({ N(0.12f), N(0.34f) })); (void)w_197;
V foot_198 = js_fn(w58, Vs({ val(up_196), E[1], w_197 }), 3); (void)foot_198;
V R_199 = js_call(E[2], 0, nullptr); (void)R_199;
V L_200 = (((num(js_call(E[0], 0, nullptr)) < 0.35f)) ? R_199 : js_call(E[2], 0, nullptr)); (void)L_200;
return b47(js_arr(Vs({ js_objlit(KT[20], Vs({ ((low_195) ? js_call(E[1], 2, Vs({ N(0.62f), N(0.78f) })) : js_call(E[1], 2, Vs({ N(0.86f), N(0.97f) }))), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.1f) })), js_call(E[1], 2, Vs({ N((-0.24f)), N(0.24f) })), js_call(E[1], 2, Vs({ N((-0.12f)), N(0.25f) })), js_call(E[1], 2, Vs({ N((-0.5f)), N(0.5f) })), js_arr(Vs({ js_call(E[1], 2, Vs({ N((-0.15f)), N(0.15f) })), js_call(E[1], 2, Vs({ N((-0.3f)), N(0.3f) })), js_call(E[1], 2, Vs({ N((-0.4f)), N(0.4f) })) }), 3), L_200, R_199, js_call(foot_198, 1, Vs({ N((float)(1)) })), js_call(foot_198, 1, Vs({ N((float)(2)) })), js_call(E[1], 2, Vs({ N((float)(0)), N(1.2f) })), N((((num(js_call(E[0], 0, nullptr)) < 0.3f)) ? 0.4f : (float)(0))) }), 12) }), 1));
return UNDEF;
}
static V w57(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b57(E)); }
/* put, avatar-moves.js:104 */
static V b59(V *E, V P_202, V dt_203) {
P_202 = ({ V t_217 = js_objlit(nullptr, nullptr, 0); js_assign(t_217, P_202); js_put(t_217, W[430], js_add(get(P_202, W[430], &C[119]), E[0].o->v[0])); t_217; });
(void)js_mcall(E[1], W[431], M_push, 1, Vs({ ({ V t_218 = js_objlit(nullptr, nullptr, 0); js_put(t_218, W[72], E[2].o->v[0]); js_assign(t_218, P_202); t_218; }) }));
bset(E[2].o, js_add(E[2].o->v[0], dt_203));
return UNDEF;
}
static V w59(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b59(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* flip, avatar-moves.js:11 */
static V b48(V P_162) {
return ({ V t_219 = js_objlit(nullptr, nullptr, 0); js_assign(t_219, P_162); js_put(t_219, W[424], get(P_162, W[425], &C[120])); js_put(t_219, W[425], get(P_162, W[424], &C[121])); js_put(t_219, W[426], get(P_162, W[427], &C[122])); js_put(t_219, W[427], get(P_162, W[426], &C[123])); js_put(t_219, W[420], N((-num(get(P_162, W[420], &C[124]))))); js_put(t_219, W[70], N((-num(get(P_162, W[70], &C[125]))))); js_put(t_219, W[422], N((-num(get(P_162, W[422], &C[126]))))); js_put(t_219, W[423], js_arr(Vs({ idx(get(P_162, W[423], &C[127]), 0), N((-num(idx(get(P_162, W[423], &C[128]), 1)))), N((-num(idx(get(P_162, W[423], &C[129]), 2)))) }), 3)); js_put(t_219, W[430], N((-num(get(P_162, W[430], &C[130]))))); js_put(t_219, W[432], N((-num(get(P_162, W[432], &C[131]))))); js_put(t_219, W[433], N((-num(get(P_162, W[433], &C[132]))))); t_219; });
}
static V w48(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b48((n > 0 ? A[0] : UNDEF))); }
/* UPS, avatar-moves.js:117 */
static V b60() {
return b47(js_arr(Vs({ UP_139, js_objlit(KT[21], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w60(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b60()); }
/* dance, avatar-moves.js:99 */
static V b54(V seed_179) {
if (tru(idx(made_158, seed_179))) { return idx(made_158, seed_179); }
V d_180 = js_mcall(get(js_global("window"), W[418], &C[118]), W[415], M_none, 1, Vs({ js_add(seed_179, (float)(7)) })); (void)d_180;
V from_181 = js_fn(w55, Vs({ d_180 }), 1); (void)from_181;
V keys_182 = js_arr(nullptr, 0); (void)keys_182;
float B_183 = 0.46f; (void)B_183;
Obj *t_184 = box(val(0));
Obj *turn_185 = box(val(0));
V hand_186 = js_fn(w56, Vs({ from_181 }), 1); (void)hand_186;
V pose_187 = js_fn(w57, Vs({ d_180, from_181, hand_186 }), 3); (void)pose_187;
V put_188 = js_fn(w59, Vs({ O(turn_185), keys_182, O(t_184) }), 3); (void)put_188;
{ int bar_204 = 0; (void)bar_204; for (; ((bar_204 < 8)); bar_204++) { V A_205 = js_call(pose_187, 0, nullptr); (void)A_205;
V C_206 = (((num(js_call(d_180, 0, nullptr)) < 0.6f)) ? b48(A_205) : js_call(pose_187, 0, nullptr)); (void)C_206;
V kind_207 = js_call(d_180, 0, nullptr); (void)kind_207;
if (((num(kind_207) < 0.16f))) { (void)js_call(put_188, 2, Vs({ ({ V t_220 = js_objlit(nullptr, nullptr, 0); js_assign(t_220, A_205); js_put(t_220, W[419], N(0.7f)); js_put(t_220, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_220, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_220; }), N((B_183 * 0.5f)) }));
(void)js_call(put_188, 2, Vs({ ({ V t_221 = js_objlit(nullptr, nullptr, 0); js_assign(t_221, A_205); js_put(t_221, W[419], N((float)(1))); js_put(t_221, W[434], N((float)(1))); t_221; }), N((B_183 * 0.55f)) }));
(void)js_call(put_188, 2, Vs({ ({ V t_222 = js_objlit(nullptr, nullptr, 0); js_assign(t_222, C_206); js_put(t_222, W[434], N((float)(1))); js_put(t_222, W[419], N(0.85f)); js_put(t_222, W[426], js_arr(Vs({ js_call(from_181, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_181, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_222, W[427], js_arr(Vs({ js_call(from_181, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_181, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); t_222; }), N((B_183 * 0.55f)) }));
(void)js_call(put_188, 2, Vs({ ({ V t_223 = js_objlit(nullptr, nullptr, 0); js_assign(t_223, C_206); js_put(t_223, W[419], N(0.9f)); js_put(t_223, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_223, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_223; }), N((B_183 * 0.4f)) }));
(void)js_call(put_188, 2, Vs({ ({ V t_224 = js_objlit(nullptr, nullptr, 0); js_assign(t_224, C_206); js_put(t_224, W[419], N(0.7f)); js_put(t_224, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_224, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_224; }), N(B_183) })); } else { if (((num(kind_207) < 0.32f))) { int m_208 = (((num(js_call(d_180, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_208;
(void)js_call(put_188, 2, Vs({ A_205, N(B_183) }));
(void)js_call(put_188, 2, Vs({ ({ V t_225 = js_objlit(nullptr, nullptr, 0); js_assign(t_225, C_206); js_put(t_225, W[426], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_225, W[427], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); js_put(t_225, W[435], N((float)(1))); t_225; }), N((B_183 * 1.5f)) }));
bset(turn_185, js_add(turn_185->v[0], (float)((m_208 * (((num(js_call(d_180, 0, nullptr)) < 0.4f)) ? 2 : 1)))));
(void)js_call(put_188, 2, Vs({ ({ V t_226 = js_objlit(nullptr, nullptr, 0); js_assign(t_226, C_206); js_put(t_226, W[426], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_226, W[427], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); t_226; }), N((B_183 * 0.5f)) })); } else { if (((num(kind_207) < 0.42f))) { int m_209 = (((num(js_call(d_180, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_209;
(void)js_call(put_188, 2, Vs({ ({ V t_227 = js_objlit(nullptr, nullptr, 0); js_assign(t_227, b60()); js_put(t_227, W[419], N(0.9f)); js_put(t_227, W[435], N((float)(1))); js_put(t_227, W[432], N((0.06f * (float)(m_209)))); t_227; }), N(B_183) }));
(void)js_call(put_188, 2, Vs({ ({ V t_228 = js_objlit(nullptr, nullptr, 0); js_assign(t_228, b60()); js_put(t_228, W[426], js_arr(Vs({ js_call(from_181, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_181, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_181, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_228, W[427], js_arr(Vs({ js_call(from_181, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_181, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_181, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_228, W[432], N((0.5f * (float)(m_209)))); t_228; }), N(B_183) }));
(void)js_call(put_188, 2, Vs({ ({ V t_229 = js_objlit(nullptr, nullptr, 0); js_assign(t_229, b60()); js_put(t_229, W[426], js_arr(Vs({ js_call(from_181, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_181, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_229, W[427], js_arr(Vs({ js_call(from_181, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_181, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_229, W[432], N((0.5f * (float)(m_209)))); t_229; }), N(B_183) }));
(void)js_call(put_188, 2, Vs({ ({ V t_230 = js_objlit(nullptr, nullptr, 0); js_assign(t_230, b60()); js_put(t_230, W[432], N((float)((1 * m_209)))); js_put(t_230, W[426], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_230, W[427], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); t_230; }), N(B_183) }));
set(idx(keys_182, (js_len(keys_182) - (float)(1))), W[437], val(m_209), &C[133]); } else { (void)js_call(put_188, 2, Vs({ A_205, N(B_183) }));
(void)js_call(put_188, 2, Vs({ C_206, N(B_183) }));
if (((num(js_call(d_180, 0, nullptr)) < 0.5f))) { (void)js_call(put_188, 2, Vs({ A_205, N(B_183) }));
(void)js_call(put_188, 2, Vs({ C_206, N(B_183) })); } } } } } }
V over_189 = val(0); (void)over_189;
{ V l_231 = keys_182; if (l_231.t != T_OBJ || l_231.o->kind != K_ARR) js_bad("for of"); else for (int i_232 = 0; i_232 < l_231.o->n; i_232++) { V K_210 = l_231.o->v[i_232]; (void)K_210; { ({ V t_234 = K_210;  auto t_236 = js_add(get(t_234, W[432], &C[134]), over_189); set(t_234, W[432], t_236, &C[134]); (void)0; });
if (tru(get(K_210, W[437], &C[135]))) { over_189 = js_add(over_189, get(K_210, W[437], &C[136])); } } } }
(void)js_mcall(keys_182, W[431], M_push, 1, Vs({ ({ V t_237 = js_objlit(nullptr, nullptr, 0); js_assign(t_237, idx(keys_182, 0)); js_put(t_237, W[72], t_184->v[0]); js_put(t_237, W[430], js_add(get(idx(keys_182, 0), W[430], &C[137]), turn_185->v[0])); js_put(t_237, W[432], js_add(get(idx(keys_182, 0), W[432], &C[138]), over_189)); t_237; }) }));
return ({ auto t_238 = js_objlit(KT[22], Vs({ js_add(S(W[438]), seed_179), js_add(S(W[439]), seed_179), S(W[440]), keys_182, N((float)(1)) }), 5); setidx(made_158, seed_179, t_238); t_238; });
return UNDEF;
}
static V w54(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b54((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:12 */
static V b50(V p_240) {
V t_168 = idx(p_240, 0); (void)t_168; V o_169 = js_slice(p_240, 1); (void)o_169; return ({ V t_241 = js_objlit(nullptr, nullptr, 0); js_put(t_241, W[72], t_168); js_assign(t_241, ({ V t_242 = ({ V t_243 = js_arr(nullptr, 0); js_push_all(t_243, o_169); t_243; }); w47(nullptr, t_242.o->n, t_242.o->v); })); t_241; });
}
static V w50(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b50((n > 0 ? A[0] : UNDEF))); }
/* move, avatar-moves.js:12 */
static V b49(V id_163, V name_164, V group_165, V keys_166, V more_167) {
return js_mcall(M_134, W[431], M_push, 1, Vs({ ({ V t_239 = js_objlit(nullptr, nullptr, 0); js_put(t_239, W[75], id_163); js_put(t_239, W[233], name_164); js_put(t_239, W[441], group_165); js_put(t_239, W[442], js_mcall(keys_166, W[81], M_map, 1, Vs({ js_fn(w50, nullptr, 0) }))); js_put(t_239, W[443], N((float)(0))); js_assign(t_239, more_167); t_239; }) }));
}
static V w49(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b49((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-moves.js:14 */
static V b52(V *E, V p_245) {
V t_173 = idx(p_245, 0); (void)t_173; V o_174 = js_slice(p_245, 1); (void)o_174; V P_175 = b48(({ V t_246 = ({ V t_247 = js_arr(nullptr, 0); js_push_all(t_247, o_174); t_247; }); w47(nullptr, t_246.o->n, t_246.o->v); })); (void)P_175;
{ V l_248 = js_keys(E[0]); for (int i_249 = 0; i_249 < l_248.o->n; i_249++) { V n_176 = l_248.o->v[i_249]; (void)n_176; { ({ V t_250 = P_175; auto t_251 = n_176; auto t_252 = js_add(idx(t_250, t_251), idx(E[0], n_176)); setidx(t_250, t_251, t_252); (void)0; }); } } }
return js_arr(Vs({ js_add(t_173, E[1]), P_175 }), 2);
return UNDEF;
}
static V w52(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b52(E, (n > 0 ? A[0] : UNDEF))); }
/* both, avatar-moves.js:14 */
static V b51(V len_170, V keys_171, V on_172) {
if (on_172.t == T_UNDEF) on_172 = js_objlit(nullptr, nullptr, 0); return ({ V t_244 = js_arr(nullptr, 0); js_push_all(t_244, keys_171); js_push_all(t_244, js_mcall(keys_171, W[81], M_map, 1, Vs({ js_fn(w52, Vs({ on_172, len_170 }), 2) }))); t_244; });
}
static V w51(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b51((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-moves.js:68 */
static V b53(V p_258) {
V t_177 = idx(p_258, 0); (void)t_177; V o_178 = js_slice(p_258, 1); (void)o_178; return ({ V t_259 = js_arr(nullptr, 0); js_push(t_259, t_177); js_push_all(t_259, o_178); js_push(t_259, js_objlit(KT[66], Vs({ N(0.2f) }), 1)); t_259; });
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:118 */
static bool b62(V *E, V m_212) {
return (eq(get(m_212, W[75], &C[139]), E[0]));
}
static V w62(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b62(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:118 */
static V b61(V id_211) {
return ({ auto t_270 = js_mcall(M_134, W[74], M_find, 1, Vs({ js_fn(w62, Vs({ id_211 }), 1) })); tru(t_270) ? t_270 : idx(M_134, 0); });
}
static V w61(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b61((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-moves.js */
static void s63(void) {
dance_159 = js_fn(w54, nullptr, 0); UPS_160 = js_fn(w60, nullptr, 0); 
STAND_132 = js_objlit(KT[23], Vs({ N(0.975f), N((float)(0)), N((float)(0)), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 21);
q_133 = js_fn(w47, nullptr, 0);
M_134 = js_arr(nullptr, 0);
flip_135 = js_fn(w48, nullptr, 0);
move_136 = js_fn(w49, nullptr, 0);
both_137 = js_fn(w51, nullptr, 0);
GUARD_138 = js_objlit(KT[24], Vs({ js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.42f) }), 3) }), 2);
UP_139 = js_objlit(KT[24], Vs({ js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3), js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3) }), 2);
FISTS_140 = js_objlit(KT[24], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3) }), 2);
(void)b49(S(W[447]), S(W[448]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(1.1f), js_objlit(KT[25], Vs({ N(0.955f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.03f), N((float)(0)), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[26], Vs({ N(0.05f), N(0.03f), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 3) }), 2), js_arr(Vs({ N(3.3f), js_objlit(KT[27], Vs({ N(0.955f), N(0.05f), N(0.03f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 6) }), 2), js_arr(Vs({ N(4.4f), js_objlit(KT[26], Vs({ N((-0.05f)), N((-0.03f)), js_arr(Vs({ N((float)(0)), N((-0.06f)), N((-0.15f)) }), 3) }), 3) }), 2), js_arr(Vs({ N(5.5f), js_objlit(KT[28], Vs({ N(0.955f), N((-0.05f)), N((-0.03f)) }), 3) }), 2), js_arr(Vs({ N(6.6f) }), 1) }), 7), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[450]), S(W[451]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), js_objlit(KT[30], Vs({ js_arr(Vs({ N(0.42f), N(0.72f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.12f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.55f), js_objlit(KT[30], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[30], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[31], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[31], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[31], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.8f) }), 1) }), 8), UNDEF);
(void)b49(S(W[452]), S(W[453]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.55f), js_objlit(KT[32], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[32], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.75f) }), 1) }), 4), UNDEF);
(void)b49(S(W[454]), S(W[455]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[33], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2), js_arr(Vs({ N(0.16f), js_objlit(KT[34], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), N(0.95f), N(0.4f) }), 4) }), 2), js_arr(Vs({ N(0.32f), js_objlit(KT[33], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2) }), 3), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[456]), S(W[457]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[35], Vs({ N(0.5f), N(0.5f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), N(0.05f) }), 6) }), 2), js_arr(Vs({ N(1.05f), js_objlit(KT[36], Vs({ N(0.05f), N(0.12f), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[36], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[37], Vs({ N(0.05f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f), js_arr(Vs({ N((float)(0)), N(0.14f), N((-0.3f)) }), 3) }), 9) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[36], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2) }), 6), js_objlit(KT[38], Vs({ js_arr(Vs({ N(2.6f), N((float)(4)) }), 2) }), 1));
(void)b49(S(W[459]), S(W[460]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[39], Vs({ N(0.5f), N(0.4f), N((-0.05f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[40], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[41], Vs({ N(0.06f), N((-0.04f)), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(4.2f), js_objlit(KT[42], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 7) }), 2) }), 5), js_objlit(KT[38], Vs({ js_arr(Vs({ N(2.6f), N(4.2f) }), 2) }), 1));
LIE_141 = js_objlit(KT[43], Vs({ N(0.98f), N(0.23f), N((-0.25f)), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.55f)) }), 3) }), 6);
(void)b49(S(W[461]), S(W[462]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[44], Vs({ N(0.45f), N(0.4f), N(0.12f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 5) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[36], Vs({ N(0.06f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), N(0.2f) }), 8) }), 2), js_arr(Vs({ N(1.6f), LIE_141, js_objlit(KT[45], Vs({ js_arr(Vs({ N(0.16f), N((float)(0)), N(0.1f) }), 3), N(0.8f) }), 2) }), 3), js_arr(Vs({ N(2.4f), LIE_141, js_objlit(KT[46], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3), js_arr(Vs({ N(3.8f), LIE_141, js_objlit(KT[47], Vs({ js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.7f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(5.2f), LIE_141, js_objlit(KT[46], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3) }), 7), js_objlit(KT[38], Vs({ js_arr(Vs({ N(2.4f), N(5.2f) }), 2) }), 1));
(void)b49(S(W[463]), S(W[464]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[48], Vs({ N(0.5f), N(0.8f), js_arr(Vs({ N(0.5f), N(0.8f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[49], Vs({ N(0.45f), N(0.5f), N(0.12f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.4f), js_objlit(KT[50], Vs({ N(0.06f), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(2.1f), LIE_141, js_objlit(KT[51], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.7f), LIE_141, js_objlit(KT[52], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), N(0.35f), N((-0.05f)) }), 5) }), 3), js_arr(Vs({ N(5.3f), LIE_141, js_objlit(KT[51], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3) }), 6), js_objlit(KT[38], Vs({ js_arr(Vs({ N(2.1f), N(5.3f) }), 2) }), 1));
(void)b49(S(W[465]), S(W[466]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[53], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.12f)), N(0.15f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[54], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.25f)), N(0.3f), N(0.9f) }), 6) }), 2) }), 2), js_objlit(KT[55], Vs({ N((float)(1)) }), 1));
DOWN_142 = js_objlit(KT[56], Vs({ N(0.6f), N(0.55f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N((-0.3f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
LAND_143 = js_objlit(KT[56], Vs({ N(0.64f), N(0.45f), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N((-0.25f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
(void)b49(S(W[468]), S(W[469]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_142 }), 2), js_arr(Vs({ N(0.44f), UP_139, js_objlit(KT[57], Vs({ N((float)(1)), N((float)(1)), N(0.6f) }), 3) }), 3), js_arr(Vs({ N(0.78f), UP_139, js_objlit(KT[58], Vs({ N(0.85f), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), N((float)(1)), N(0.6f) }), 5) }), 3), js_arr(Vs({ N(1.12f), js_objlit(KT[59], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.26f), LAND_143 }), 2), js_arr(Vs({ N(1.6f) }), 1) }), 7), UNDEF);
(void)b49(S(W[470]), S(W[471]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.18f), js_objlit(KT[60], Vs({ N(0.82f), N(0.15f) }), 2) }), 2), js_arr(Vs({ N(0.26f), js_objlit(KT[61], Vs({ N(0.98f), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.42f), js_objlit(KT[62], Vs({ N(0.93f), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), N((float)(1)), N(0.5f) }), 7) }), 2), js_arr(Vs({ N(0.56f), js_objlit(KT[63], Vs({ N(0.9f), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[63], Vs({ N(0.8f), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[64], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(1.02f) }), 1) }), 8), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
TUCK_144 = js_objlit(KT[65], Vs({ N(0.52f), N(0.75f), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)), N((float)(1)) }), 9);
(void)b49(S(W[472]), S(W[473]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[66], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_142, js_objlit(KT[66], Vs({ N(0.19f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_139, js_objlit(KT[67], Vs({ N((float)(1)), N(0.2f), N((-0.05f)), N((float)(1)), N((float)(1)), N((-0.15f)) }), 6) }), 3), js_arr(Vs({ N(0.7f), TUCK_144, js_objlit(KT[68], Vs({ N(0.2f), N((-0.36f)) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_144, js_objlit(KT[68], Vs({ N(0.2f), N((-0.76f)) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[69], Vs({ N(0.2f), N((-0.97f)), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_143, js_objlit(KT[68], Vs({ N(0.2f), N((float)((-1))) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_253 = js_objlit(nullptr, nullptr, 0); js_put(t_253, W[430], N(0.1f)); js_put(t_253, W[445], N((float)((-1)))); js_assign(t_253, UP_139); js_put(t_253, W[429], N(0.5f)); t_253; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[70], Vs({ N((float)((-1))) }), 1) }), 2) }), 9), UNDEF);
(void)b49(S(W[474]), S(W[475]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[66], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_142, js_objlit(KT[66], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_139, js_objlit(KT[71], Vs({ N((float)(1)), N(0.2f), N(0.06f), N((float)(1)), N((float)(1)) }), 5) }), 3), js_arr(Vs({ N(0.7f), TUCK_144, js_objlit(KT[68], Vs({ N(0.2f), N(0.36f) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_144, js_objlit(KT[68], Vs({ N(0.2f), N(0.76f) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[69], Vs({ N(0.2f), N(0.98f), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_143, js_objlit(KT[68], Vs({ N(0.2f), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_254 = js_objlit(nullptr, nullptr, 0); js_put(t_254, W[430], N(0.1f)); js_put(t_254, W[445], N((float)(1))); js_assign(t_254, UP_139); js_put(t_254, W[429], N(0.5f)); t_254; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[70], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
WHEEL_145 = js_objlit(KT[72], Vs({ N((float)(1)), N(0.9f), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b49(S(W[476]), S(W[477]), S(W[469]), b51(N(2.1f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[73], Vs({ N((-0.55f)) }), 1) }), 2), js_arr(Vs({ N(0.35f), UP_139, js_objlit(KT[74], Vs({ N((-0.6f)), js_arr(Vs({ N(0.3f), N(0.12f), N((float)(0)) }), 3), N((-0.08f)) }), 3) }), 3), js_arr(Vs({ N(0.55f), WHEEL_145, js_objlit(KT[75], Vs({ N((-0.42f)), N(0.1f) }), 2) }), 3), js_arr(Vs({ N(1.35f), WHEEL_145, js_objlit(KT[75], Vs({ N(0.42f), N(0.9f) }), 2) }), 3), js_arr(Vs({ N(1.6f), UP_139, js_objlit(KT[76], Vs({ N(0.55f), N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.05f), js_objlit(KT[75], Vs({ N(0.55f), N((float)(1)) }), 2) }), 2) }), 6), js_objlit(KT[77], Vs({ N((float)(1)) }), 1)), UNDEF);
HAND_146 = js_objlit(KT[78], Vs({ N((float)(1)), N(0.98f), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), N(0.5f) }), 5);
(void)b49(S(W[410]), S(W[478]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), UP_139, js_objlit(KT[79], Vs({ N(0.1f), js_arr(Vs({ N(0.3f), N(0.1f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.95f), HAND_146, js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.1f), N(0.2f) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.4f), HAND_146, js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.9f), HAND_146, js_objlit(KT[81], Vs({ js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), N(0.51f) }), 3) }), 3), js_arr(Vs({ N(2.4f), HAND_146, js_objlit(KT[81], Vs({ js_arr(Vs({ N(0.05f), N(0.02f), N(0.35f) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N((-0.35f)) }), 3), N(0.49f) }), 3) }), 3), js_arr(Vs({ N(2.9f), HAND_146, js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.5f), UP_139, js_objlit(KT[82], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N((float)(4)), js_objlit(KT[77], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
(void)b49(S(W[479]), S(W[480]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[83], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), UP_139, js_objlit(KT[84], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.55f), js_objlit(KT[62], Vs({ N(0.8f), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), N((float)(1)), N(0.7f) }), 7) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[59], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[83], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(1.24f), UP_139, js_objlit(KT[85], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(1.48f), TUCK_144, js_objlit(KT[70], Vs({ N((-0.35f)) }), 1) }), 3), js_arr(Vs({ N(1.86f), TUCK_144, js_objlit(KT[70], Vs({ N((-0.75f)) }), 1) }), 3), js_arr(Vs({ N(2.1f), js_objlit(KT[86], Vs({ N(0.95f), N((float)((-1))), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.24f), js_objlit(KT[87], Vs({ N(0.7f), N(0.2f), N((float)((-1))), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 5) }), 2) }), 10), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[431]), S(W[481]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[88], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.45f), js_objlit(KT[89], Vs({ N((float)(1)), N(0.97f), N(0.235f), N(0.22f), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 8) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[88], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 3), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[482]), S(W[483]), S(W[484]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), js_objlit(KT[90], Vs({ N(0.88f), N((-0.6f)), js_arr(Vs({ N(0.8f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N(0.7f) }), 3), N(0.1f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[91], Vs({ js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), N(0.25f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(1.7f), js_objlit(KT[91], Vs({ js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), N(2.75f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[92], Vs({ js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), N((float)(3)), N(0.92f) }), 4) }), 2), js_arr(Vs({ N(2.5f), js_objlit(KT[66], Vs({ N((float)(3)) }), 1) }), 2) }), 6), UNDEF);
TOE_147 = js_objlit(KT[93], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), N((float)(2)), js_arr(Vs({ N(0.02f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b49(S(W[485]), S(W[486]), S(W[484]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[94], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.25f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.7f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), TOE_147, js_objlit(KT[66], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(2.3f), TOE_147, js_objlit(KT[66], Vs({ N((float)(4)) }), 1) }), 3), js_arr(Vs({ N(2.7f), js_objlit(KT[95], Vs({ N(0.9f), N((float)(4)), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(3.2f), js_objlit(KT[66], Vs({ N((float)(4)) }), 1) }), 2) }), 6), UNDEF);
HORSE_148 = js_objlit(KT[96], Vs({ N(0.66f), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), N(1.6f) }), 4);
(void)b49(S(W[487]), S(W[488]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FISTS_140 }), 2), js_arr(Vs({ N(0.4f), HORSE_148, FISTS_140 }), 3), js_arr(Vs({ N(0.6f), HORSE_148, js_objlit(KT[97], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.8f), HORSE_148, js_objlit(KT[98], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f) }), 4) }), 3), js_arr(Vs({ N(0.95f), HORSE_148, js_objlit(KT[99], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(1.2f), HORSE_148, js_objlit(KT[100], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)) }), 4) }), 3), js_arr(Vs({ N(1.55f), js_objlit(KT[94], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), N(0.6f) }), 6) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[101], Vs({ N(0.97f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.52f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.36f), N(0.05f) }), 3), N(0.6f), N(0.05f) }), 7) }), 2), js_arr(Vs({ N(2.25f), js_objlit(KT[44], Vs({ N(0.7f), N(0.25f), N(0.18f), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3) }), 5) }), 2), js_arr(Vs({ N(2.37f), js_objlit(KT[102], Vs({ N((float)(1)), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.5f) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.56f), js_objlit(KT[103], Vs({ N(0.85f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.12f), N(0.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.08f), N(0.86f), N(0.8f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N((-0.4f)) }), 3), N((-0.2f)), N(0.8f) }), 9) }), 2), js_arr(Vs({ N(2.9f), ({ V t_255 = js_objlit(nullptr, nullptr, 0); js_put(t_255, W[419], N(0.85f)); js_put(t_255, W[430], N(0.15f)); js_put(t_255, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_put(t_255, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.25f) }), 3)); js_assign(t_255, GUARD_138); t_255; }) }), 2), js_arr(Vs({ N(3.1f), HORSE_148, GUARD_138, js_objlit(KT[66], Vs({ N(0.1f) }), 1) }), 4), js_arr(Vs({ N(3.7f), js_objlit(KT[24], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.2f)), N(0.55f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.2f)), N(0.55f) }), 3) }), 2) }), 2), js_arr(Vs({ N(4.1f), js_objlit(KT[104], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.25f)), N(0.5f) }), 3), N(0.4f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(4.6f) }), 1) }), 16), UNDEF);
FRONT_149 = js_objlit(KT[105], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.36f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((-0.3f)) }), 3), N(0.17f) }), 4);
(void)b49(S(W[490]), S(W[491]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[106], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N(0.85f) }), 1), js_arr(Vs({ N(1.1f), FRONT_149, js_objlit(KT[24], Vs({ js_arr(Vs({ N(0.12f), N((float)(0)), N(0.6f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.35f), FRONT_149, js_objlit(KT[107], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)), N(0.6f) }), 4) }), 3), js_arr(Vs({ N(1.6f), FRONT_149, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)) }), 3) }), 3), js_arr(Vs({ N(1.75f), FRONT_149, js_objlit(KT[107], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f), N(0.6f) }), 4) }), 3), js_arr(Vs({ N((float)(2)), FRONT_149, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f) }), 3) }), 3), js_arr(Vs({ N(2.25f), ({ V t_256 = js_objlit(nullptr, nullptr, 0); js_put(t_256, W[419], N(0.97f)); js_put(t_256, W[426], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_256, W[427], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_256, GUARD_138); js_put(t_256, W[430], N((float)(0))); t_256; }) }), 2), js_arr(Vs({ N(2.42f), js_objlit(KT[109], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.95f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3), N(0.8f) }), 8) }), 2), js_arr(Vs({ N(2.72f), js_objlit(KT[110], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.97f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.95f), ({ V t_257 = js_objlit(nullptr, nullptr, 0); js_put(t_257, W[419], N(0.97f)); js_put(t_257, W[426], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_257, W[427], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_257, GUARD_138); t_257; }) }), 2), js_arr(Vs({ N(3.2f), HORSE_148, js_objlit(KT[111], Vs({ js_arr(Vs({ N(0.2f), N(0.85f), N(0.3f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.4f), HORSE_148, js_objlit(KT[112], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.8f) }), 5) }), 3), js_arr(Vs({ N(3.8f), HORSE_148, js_objlit(KT[113], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(4.2f) }), 1), js_arr(Vs({ N(4.6f), js_objlit(KT[106], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N((float)(5)) }), 1) }), 18), UNDEF);
(void)b49(S(W[492]), S(W[493]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_138, js_objlit(KT[114], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.14f), GUARD_138, js_objlit(KT[115], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N(0.35f) }), 6) }), 3), js_arr(Vs({ N(0.32f), GUARD_138, js_objlit(KT[114], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.46f), GUARD_138, js_objlit(KT[116], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N((-0.5f)), N(0.4f) }), 7) }), 3), js_arr(Vs({ N(0.66f), GUARD_138, js_objlit(KT[117], Vs({ N(0.74f), N(0.1f), N((-0.12f)), N((-0.25f)), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(0.86f), GUARD_138, js_objlit(KT[117], Vs({ N(0.74f), N(0.1f), N(0.12f), N(0.25f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(1.02f), GUARD_138, js_objlit(KT[116], Vs({ N(0.95f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.1f), N(0.8f), N(0.45f) }), 3), N((-0.5f)), N(0.5f) }), 7) }), 3), js_arr(Vs({ N(1.3f), GUARD_138, js_objlit(KT[114], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3) }), 8), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[494]), S(W[495]), S(W[440]), js_mcall(b51(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[118], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[119], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[120], Vs({ N((-0.06f)), js_arr(Vs({ N((-0.45f)), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N((-0.12f)), N(0.94f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[119], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 4), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[118], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[497]), S(W[498]), S(W[440]), js_mcall(b51(N(0.4f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[121], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[122], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[121], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
RB_150 = js_objlit(KT[24], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b49(S(W[499]), S(W[228]), S(W[440]), js_mcall(b51(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_150, js_objlit(KT[123], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_150, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_150, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_150, js_objlit(KT[124], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_150, js_objlit(KT[124], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_150, js_objlit(KT[123], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
G1_151 = js_objlit(KT[125], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b49(S(W[500]), S(W[501]), S(W[440]), b51(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_151, js_objlit(KT[126], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_151, js_objlit(KT[127], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_151, js_objlit(KT[127], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_151, js_objlit(KT[126], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_151, js_objlit(KT[126], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_151, js_objlit(KT[127], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_151, js_objlit(KT[127], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_151, js_objlit(KT[126], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[128], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[129], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[130], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[66], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[502]), S(W[503]), S(W[440]), js_mcall(b51(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[59], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[131], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[59], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[132], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[59], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[504]), S(W[505]), S(W[440]), js_mcall(b51(N(0.5f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[133], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[134], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[133], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[506]), S(W[507]), S(W[440]), js_mcall(js_mcall(b51(N(0.27f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[135], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[135], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[135], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[81], M_map, 1, Vs({ js_fn(w53, nullptr, 0) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
CRAB_152 = js_objlit(KT[136], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_153 = js_objlit(KT[137], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b49(S(W[508]), S(W[509]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[59], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[138], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[59], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[139], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[140], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_152, js_objlit(KT[141], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_152, js_objlit(KT[141], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_152, js_objlit(KT[141], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_152, js_objlit(KT[141], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[142], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_153, js_objlit(KT[143], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_153, js_objlit(KT[144], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_153, js_objlit(KT[143], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_153, js_objlit(KT[145], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_153, js_objlit(KT[145], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[146], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[147], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[147], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[66], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_154 = js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b49(S(W[510]), S(W[511]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_138, js_objlit(KT[148], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_138, js_objlit(KT[149], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[150], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[151], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[152], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_138, js_objlit(KT[114], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_138, js_objlit(KT[148], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b49(S(W[512]), S(W[513]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[153], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[154], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[155], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[156], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[157], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_260 = js_objlit(nullptr, nullptr, 0); js_put(t_260, W[433], N(0.42f)); js_put(t_260, W[430], N(0.2f)); js_put(t_260, W[419], N(0.82f)); js_put(t_260, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_260, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_260, GUARD_138); t_260; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_261 = js_objlit(nullptr, nullptr, 0); js_put(t_261, W[433], N(0.45f)); js_put(t_261, W[430], N(0.2f)); js_put(t_261, W[419], N(0.7f)); js_put(t_261, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_261, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_261, GUARD_138); t_261; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[153], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[153], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b49(S(W[514]), S(W[515]), S(W[489]), js_mcall(b51(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_148, FISTS_140 }), 3), js_arr(Vs({ N(0.2f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_148, js_objlit(KT[107], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_148, FISTS_140 }), 3) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[516]), S(W[517]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_142, js_objlit(KT[158], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_139, js_objlit(KT[159], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[160], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[160], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[161], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_143, js_objlit(KT[162], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_262 = js_objlit(nullptr, nullptr, 0); js_put(t_262, W[432], N((float)(1))); js_put(t_262, W[433], N(0.45f)); js_assign(t_262, UP_139); js_put(t_262, W[429], N(0.5f)); t_262; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[162], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[162], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b49(S(W[518]), S(W[519]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[59], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[61], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[64], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[59], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[59], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[520]), S(W[521]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_142 }), 2), js_arr(Vs({ N(0.42f), UP_139, js_objlit(KT[84], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_139, js_objlit(KT[163], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[164], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_263 = js_objlit(nullptr, nullptr, 0); js_put(t_263, W[419], N(0.04f)); js_put(t_263, W[426], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_263, W[427], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_263, UP_139); js_put(t_263, W[429], N(0.5f)); t_263; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_264 = js_objlit(nullptr, nullptr, 0); js_put(t_264, W[419], N(0.04f)); js_put(t_264, W[426], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_264, W[427], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_264, UP_139); js_put(t_264, W[429], N(0.5f)); t_264; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[165], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b49(S(W[522]), S(W[523]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[40], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[42], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[166], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[166], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5), js_objlit(KT[38], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b49(S(W[524]), S(W[525]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[167], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[168], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[169], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4), js_objlit(KT[38], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b49(S(W[526]), S(W[527]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_265 = js_objlit(nullptr, nullptr, 0); js_put(t_265, W[419], N(0.84f)); js_assign(t_265, W2_154); js_put(t_265, W[424], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_265, W[425], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_265; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[170], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[171], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_266 = js_objlit(nullptr, nullptr, 0); js_put(t_266, W[419], N(0.84f)); js_assign(t_266, W2_154); js_put(t_266, W[424], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_266, W[425], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_266, W[429], N(0.5f)); t_266; }) }), 2) }), 4), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[528]), S(W[157]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[172], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[173], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[172], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[173], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[174], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[172], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[529]), S(W[530]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[154], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[175], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[176], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[177], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[178], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5), js_objlit(KT[55], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[237]), S(W[531]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_154, js_objlit(KT[179], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_154, js_objlit(KT[180], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_154, js_objlit(KT[179], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
GTR_155 = ({ V t_267 = js_objlit(nullptr, nullptr, 0); js_put(t_267, W[424], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_267, W2_154); js_put(t_267, W[427], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_267; });
(void)b49(S(W[532]), S(W[533]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_155, js_objlit(KT[181], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_155, js_objlit(KT[181], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_155, js_objlit(KT[182], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_155, js_objlit(KT[182], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_155, js_objlit(KT[183], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_155, js_objlit(KT[182], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_155, js_objlit(KT[181], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[534]), S(W[535]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[184], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[186], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[184], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[186], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[184], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[536]), S(W[537]), S(W[440]), js_mcall(b51(N(0.9f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[187], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[187], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[187], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[187], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
FLAT_156 = js_objlit(KT[188], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b49(S(W[538]), S(W[539]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_156, js_objlit(KT[189], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_156, js_objlit(KT[190], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_156, js_objlit(KT[191], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_156, js_objlit(KT[192], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_156, js_objlit(KT[189], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_156, js_objlit(KT[193], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_156, js_objlit(KT[191], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_156, js_objlit(KT[194], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_156, js_objlit(KT[189], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[195], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[73], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[73], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_157 = js_objlit(KT[196], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b49(S(W[540]), S(W[541]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[83], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[197], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_157, js_objlit(KT[198], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_157, js_objlit(KT[198], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[199], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[44], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_268 = js_objlit(nullptr, nullptr, 0); js_put(t_268, W[430], N((float)(3))); js_put(t_268, W[424], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_268, W[425], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_268, W[421], N((-0.14f))); js_assign(t_268, W2_154); t_268; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_269 = js_objlit(nullptr, nullptr, 0); js_put(t_269, W[430], N((float)(3))); js_put(t_269, W[424], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_269, W[425], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_269, W[421], N((-0.14f))); js_assign(t_269, W2_154); t_269; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[66], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_158 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[547], js_objlit(KT[200], Vs({ STAND_132, M_134, js_fn(w61, nullptr, 0), dance_159, flip_135 }), 5), &C[140]);

}
/* mix, avatar-body.js:6 */
static float b67(float a_323, float b_324, float k_325) {
return (a_323 + ((b_324 - a_323) * k_325));
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b76(V av_342) {
V b_343 = get(av_342, W[73], &C[141]); (void)b_343;
V tall_344 = get(b_343, W[24], &C[142]); (void)tall_344;
bool woman_345 = eq(get(b_343, W[70], &C[143]), N((float)(1))); (void)woman_345;
float broad_346 = b67(0.72f, 1.34f, num(get(b_343, W[25], &C[144]))); (void)broad_346;
float leg_347 = ((float)(3) * b67(0.5f, 1.42f, num(tall_344))); (void)leg_347;
float torso_348 = ((float)(2) * b67(0.74f, 1.24f, num(tall_344))); (void)torso_348;
float head_349 = b67(1.08f, 1.5f, num(get(get(av_342, W[83], &C[145]), W[23], &C[146]))); (void)head_349;
return js_objlit(KT[201], Vs({ B(woman_345), N(broad_346), N(leg_347), N(torso_348), N(head_349), N(mx((2.62f * b67(0.72f, 1.26f, num(tall_344))), ((head_349 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_345) ? 0.68f : 0.84f) * broad_346)), N((((woman_345) ? 0.4f : 0.34f) * broad_346)), N(0.24f), ((woman_345) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_346), N(b67(0.86f, 1.16f, num(get(b_343, W[25], &C[147])))) }), 13);
return UNDEF;
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b70(V a_330, V b_331) {
return js_arr(Vs({ N((num(idx(a_330, 0)) - num(idx(b_331, 0)))), N((num(idx(a_330, 1)) - num(idx(b_331, 1)))), N((num(idx(a_330, 2)) - num(idx(b_331, 2)))) }), 3);
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b72(V a_334) {
return hyp(num(idx(a_334, 0)), num(idx(a_334, 1)), num(idx(a_334, 2)));
}
static V w72(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b72((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b73(V a_335, V or_336) {
if (or_336.t == T_UNDEF) or_336 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_337 = b72(a_335); (void)l_337;
return (((l_337 < 0.00001f)) ? or_336 : js_arr(Vs({ N((num(idx(a_335, 0)) / l_337)), N((num(idx(a_335, 1)) / l_337)), N((num(idx(a_335, 2)) / l_337)) }), 3));
return UNDEF;
}
static V w73(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b73((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b69(V a_327, V b_328, float k_329) {
return js_arr(Vs({ js_add(idx(a_327, 0), (num(idx(b_328, 0)) * k_329)), js_add(idx(a_327, 1), (num(idx(b_328, 1)) * k_329)), js_add(idx(a_327, 2), (num(idx(b_328, 2)) * k_329)) }), 3);
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b71(V a_332, V b_333) {
return (((num(idx(a_332, 0)) * num(idx(b_333, 0))) + (num(idx(a_332, 1)) * num(idx(b_333, 1)))) + (num(idx(a_332, 2)) * num(idx(b_333, 2))));
}
static V w71(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b71((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b74(V a_338, V b_339) {
return js_arr(Vs({ N(((num(idx(a_338, 1)) * num(idx(b_339, 2))) - (num(idx(a_338, 2)) * num(idx(b_339, 1))))), N(((num(idx(a_338, 2)) * num(idx(b_339, 0))) - (num(idx(a_338, 0)) * num(idx(b_339, 2))))), N(((num(idx(a_338, 0)) * num(idx(b_339, 1))) - (num(idx(a_338, 1)) * num(idx(b_339, 0))))) }), 3);
}
static V w74(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b74((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b78(V a_351, V t_352, float l_353, V pole_354) {
V v_355 = b70(t_352, a_351); (void)v_355;
float d_356 = b72(v_355); (void)d_356;
if (((d_356 > (1.995f * l_353)))) { v_355 = b73(v_355, UNDEF);
t_352 = b69(a_351, v_355, (1.995f * l_353));
d_356 = (1.995f * l_353); }
v_355 = b73(v_355, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_357 = b69(pole_354, v_355, (-b71(pole_354, v_355))); (void)p_357;
p_357 = b73(p_357, b73(b74(v_355, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b69(b69(a_351, v_355, (d_356 / (float)(2))), p_357, sqrtf(mx((float)(0), ((l_353 * l_353) - ((d_356 * d_356) / (float)(4)))))), t_352 }), 2);
return UNDEF;
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b66(float v_320, float a_321, float b_322) {
return (((v_320 < a_321)) ? a_321 : (((v_320 > b_322)) ? b_322 : v_320));
}
static V w66(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b66((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b80(V i_404, V D_405) {
return ((eq(i_404, HEAD_287)) ? N((num(get(D_405, W[237], &C[191])) * 1.02f)) : ((eq(i_404, HIP_285)) ? N(0.42f) : ((eq(i_404, CHEST_286)) ? N(0.5f) : (((eq(i_404, HL_292)) || (eq(i_404, HR_293))) ? N(0.24f) : (((eq(i_404, FL_298)) || (eq(i_404, FR_299))) ? get(D_405, W[554], &C[192]) : N((((eq(i_404, SL_288)) || (eq(i_404, SR_289))) ? 0.32f : 0.2f)))))));
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b79(V P_358, V D_359) {
V hip_360 = js_arr(Vs({ N((num(get(P_358, W[420], &C[148])) * num(get(D_359, W[549], &C[149])))), js_add((num(get(P_358, W[419], &C[150])) * num(get(D_359, W[549], &C[151]))), get(D_359, W[554], &C[152])), N((num(get(P_358, W[444], &C[153])) * num(get(D_359, W[549], &C[154])))) }), 3); (void)hip_360;
float cb_361 = cosf(num(get(P_358, W[421], &C[155]))); (void)cb_361;
float sb_362 = sinf(num(get(P_358, W[421], &C[156]))); (void)sb_362;
float cs_363 = cosf(num(get(P_358, W[70], &C[157]))); (void)cs_363;
float ss_364 = sinf(num(get(P_358, W[70], &C[158]))); (void)ss_364;
V up_365 = js_arr(Vs({ N(ss_364), N((cs_363 * cb_361)), N((cs_363 * sb_362)) }), 3); (void)up_365;
V r_366 = js_arr(Vs({ N(cosf(num(get(P_358, W[422], &C[159])))), N((float)(0)), N((-sinf(num(get(P_358, W[422], &C[160]))))) }), 3); (void)r_366;
r_366 = b73(b69(r_366, up_365, (-b71(r_366, up_365))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_367 = b74(r_366, up_365); (void)f_367;
V chest_368 = b69(hip_360, up_365, num(get(D_359, W[550], &C[161]))); (void)chest_368;
V q_369 = js_newarr(N((float)(16))); (void)q_369;
V t_615 = get(P_358, W[423], &C[162]); V nod_370 = idx(t_615, 0); (void)nod_370; V tilt_371 = idx(t_615, 1); (void)tilt_371; V turn_372 = idx(t_615, 2); (void)turn_372;
V hu_373 = ({ auto a_616 = b69(up_365, f_367, tanf(b66(num(nod_370), (-1.2f), 1.2f))); auto a_617 = r_366; auto a_618 = tanf(b66(num(tilt_371), (-1.2f), 1.2f)); b69(a_616, a_617, a_618); }); (void)hu_373;
hu_373 = b73(hu_373, UNDEF);
V hf_374 = b69(f_367, r_366, tanf(b66(num(turn_372), (-1.3f), 1.3f))); (void)hf_374;
hf_374 = b73(b69(hf_374, hu_373, (-b71(hf_374, hu_373))), f_367);
setidx(q_369, HIP_285, hip_360);
setidx(q_369, CHEST_286, chest_368);
setidx(q_369, HEAD_287, b69(chest_368, hu_373, num(js_add(get(D_359, W[107], &C[163]), get(D_359, W[237], &C[164])))));
setidx(q_369, NOSE_300, b69(idx(q_369, HEAD_287), hf_374, num(get(D_359, W[237], &C[165]))));
{ V l_619 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_619.t != T_OBJ || l_619.o->kind != K_ARR) js_bad("for of"); else for (int i_620 = 0; i_620 < l_619.o->n; i_620++) { V m_387 = l_619.o->v[i_620]; (void)m_387; { int s_388 = (tru(m_387) ? 1 : (-1)); (void)s_388;
V a_389 = (tru(m_387) ? get(P_358, W[425], &C[166]) : get(P_358, W[424], &C[167])); (void)a_389;
V g_390 = (tru(m_387) ? get(P_358, W[427], &C[168]) : get(P_358, W[426], &C[169])); (void)g_390;
V sh_391 = b69(b69(chest_368, up_365, (-0.24f)), r_366, ((float)(s_388) * num(get(D_359, W[552], &C[170])))); (void)sh_391;
V hj_392 = b69(hip_360, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_388) * num(get(D_359, W[553], &C[171])))); (void)hj_392;
V pole_393 = b69(b69(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_367, (-0.7f)), r_366, ((float)(s_388) * 0.7f)); (void)pole_393;
({ V t_622 = pole_393; auto t_623 = 1; auto t_624 = (num(idx(t_622, t_623)) - 0.25f); setidx(t_622, t_623, val(t_624)); (void)0; });
V t_625 = b78(sh_391, b69(b69(b69(sh_391, r_366, (((float)(s_388) * num(idx(a_389, 0))) * num(get(D_359, W[551], &C[172])))), up_365, (num(idx(a_389, 1)) * num(get(D_359, W[551], &C[173])))), f_367, (num(idx(a_389, 2)) * num(get(D_359, W[551], &C[174])))), (num(get(D_359, W[551], &C[175])) / (float)(2)), pole_393); V e_394 = idx(t_625, 0); (void)e_394; V h_395 = idx(t_625, 1); (void)h_395;
V t_626 = b78(hj_392, js_arr(Vs({ N(((float)(s_388) * ((num(idx(g_390, 0)) * num(get(D_359, W[549], &C[176]))) + (float)((((num(idx(g_390, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_390, 1)) * num(get(D_359, W[549], &C[177]))), get(D_359, W[554], &C[178])), N((num(idx(g_390, 2)) * num(get(D_359, W[549], &C[179])))) }), 3), (num(get(D_359, W[549], &C[180])) / (float)(2)), js_arr(Vs({ N(((float)(s_388) * num(js_add(0.22f, get(P_358, W[428], &C[181]))))), N((float)(0)), N((float)(1)) }), 3)); V k_396 = idx(t_626, 0); (void)k_396; V a2_397 = idx(t_626, 1); (void)a2_397;
setidx(q_369, js_add(SL_288, m_387), sh_391);
setidx(q_369, js_add(EL_290, m_387), e_394);
setidx(q_369, js_add(HL_292, m_387), h_395);
setidx(q_369, js_add(PL_294, m_387), hj_392);
setidx(q_369, js_add(KL_296, m_387), k_396);
setidx(q_369, js_add(FL_298, m_387), a2_397); } } }
V c_375 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_359, W[554], &C[182]), (num(get(D_359, W[549], &C[183])) * num(get(P_358, W[419], &C[184])))), (0.3f * num(get(D_359, W[550], &C[185])))), N((float)(0)) }), 3); (void)c_375;
float ap_376 = (num(get(P_358, W[445], &C[186])) * TAU_272); (void)ap_376;
float ao_377 = (num(get(P_358, W[432], &C[187])) * TAU_272); (void)ao_377;
float ay_378 = (num(get(P_358, W[430], &C[188])) * TAU_272); (void)ay_378;
float cp_379 = cosf(ap_376); (void)cp_379;
float sp_380 = sinf(ap_376); (void)sp_380;
float co_381 = cosf(ao_377); (void)co_381;
float so_382 = sinf(ao_377); (void)so_382;
float cy_383 = cosf(ay_378); (void)cy_383;
float sy_384 = sinf(ay_378); (void)sy_384;
float low_385 = 1000000000.f; (void)low_385;
float reach_386 = 1000000000.f; (void)reach_386;
{ int i_398 = 0; (void)i_398; for (; ((i_398 < 16)); i_398++) { V t_627 = idx(q_369, i_398); V x_399 = idx(t_627, 0); (void)x_399; V y_400 = idx(t_627, 1); (void)y_400; V z_401 = idx(t_627, 2); (void)z_401;
y_400 = val((num(y_400) - num(idx(c_375, 1))));
{ auto t_628 = ((num(y_400) * cp_379) - (num(z_401) * sp_380)); auto t_629 = ((num(y_400) * sp_380) + (num(z_401) * cp_379)); y_400 = val(t_628); z_401 = val(t_629); }
{ auto t_630 = ((num(x_399) * co_381) + (num(y_400) * so_382)); auto t_631 = (((-num(x_399)) * so_382) + (num(y_400) * co_381)); x_399 = val(t_630); y_400 = val(t_631); }
{ auto t_632 = ((num(x_399) * cy_383) + (num(z_401) * sy_384)); auto t_633 = (((-num(x_399)) * sy_384) + (num(z_401) * cy_383)); x_399 = val(t_632); z_401 = val(t_633); }
setidx(q_369, i_398, js_arr(Vs({ js_add(x_399, ((num(get(P_358, W[433], &C[189])) * num(get(D_359, W[549], &C[190]))) * 1.2f)), js_add(y_400, idx(c_375, 1)), z_401 }), 3));
if (((((eq(N((float)(i_398)), HL_292)) || (eq(N((float)(i_398)), HR_293))) || (eq(N((float)(i_398)), EL_290))) || (eq(N((float)(i_398)), ER_291)))) { reach_386 = mn(reach_386, (num(idx(idx(q_369, i_398), 1)) - num(b80(N((float)(i_398)), D_359)))); } else { if ((!eq(N((float)(i_398)), NOSE_300))) { low_385 = mn(low_385, (num(idx(idx(q_369, i_398), 1)) - num(b80(N((float)(i_398)), D_359)))); } } } }
low_385 = mn(low_385, b67(low_385, reach_386, num(get(P_358, W[436], &C[193]))));
{ V l_634 = js_arr(Vs({ EL_290, ER_291, HL_292, HR_293 }), 4); if (l_634.t != T_OBJ || l_634.o->kind != K_ARR) js_bad("for of"); else for (int i_635 = 0; i_635 < l_634.o->n; i_635++) { V i_402 = l_634.o->v[i_635]; (void)i_402; { setidx(idx(q_369, i_402), 1, val(mx(num(idx(idx(q_369, i_402), 1)), num(js_add(low_385, b80(i_402, D_359)))))); } } }
{ V l_637 = q_369; if (l_637.t != T_OBJ || l_637.o->kind != K_ARR) js_bad("for of"); else for (int i_638 = 0; i_638 < l_637.o->n; i_638++) { V v_403 = l_637.o->v[i_638]; (void)v_403; { ({ V t_640 = v_403; auto t_641 = 1; auto t_642 = (num(idx(t_640, t_641)) - low_385); setidx(t_640, t_641, val(t_642)); (void)0; }); } } }
return q_369;
return UNDEF;
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b83(V *E, V v_412, V i_413) {
return b67(num(idx(idx(E[0], E[1]), i_413)), num(v_412), num(E[2]));
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b82(V a_407, V b_408, V k_409) {
V o_410 = js_objlit(nullptr, nullptr, 0); (void)o_410;
{ V l_643 = js_keys(b_408); for (int i_644 = 0; i_644 < l_643.o->n; i_644++) { V n_411 = l_643.o->v[i_644]; (void)n_411; { setidx(o_410, n_411, ((eq(S(js_typeof(idx(b_408, n_411))), S(W[438]))) ? N(b67(num(idx(a_407, n_411)), num(idx(b_408, n_411)), num(k_409))) : ((({ V t_645 = idx(b_408, n_411); t_645.t == T_OBJ && t_645.o->kind == K_ARR; })) ? js_mcall(idx(b_408, n_411), W[81], M_map, 1, Vs({ js_fn(w83, Vs({ a_407, n_411, k_409 }), 3) })) : idx(b_408, n_411)))); } } }
return o_410;
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b68(float k_326) {
return ((k_326 * k_326) * ((float)(3) - ((float)(2) * k_326)));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b81(V q_406) {
return (num(js_add(idx(idx(q_406, HIP_285), 1), idx(idx(q_406, CHEST_286), 1))) / (float)(2));
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b84(V M_414, float t_415, V D_416, V carry_417) {
V K_418 = get(M_414, W[442], &C[194]); (void)K_418;
V end_419 = get(idx(K_418, (js_len(K_418) - (float)(1))), W[72], &C[195]); (void)end_419;
int i_420 = 0; (void)i_420;
while (((((float)(i_420) < (js_len(K_418) - (float)(2)))) && ((num(get(idx(K_418, (i_420 + 1)), W[72], &C[196])) <= t_415)))) { (void)i_420++; }
V a_421 = idx(K_418, i_420); (void)a_421;
V b_422 = ({ auto t_646 = idx(K_418, (i_420 + 1)); tru(t_646) ? t_646 : a_421; }); (void)b_422;
float k_423 = b66(((t_415 - num(get(a_421, W[72], &C[197]))) / mx(0.0001f, (num(get(b_422, W[72], &C[198])) - num(get(a_421, W[72], &C[199]))))), (float)(0), (float)(1)); (void)k_423;
V P_424 = b82(a_421, b_422, N((tru(get(a_421, W[435], &C[200])) ? k_423 : b68(k_423)))); (void)P_424;
if ((tru(carry_417) && (eq(get(M_414, W[75], &C[201]), S(W[447]))))) { set(P_424, W[425], js_arr(Vs({ js_add(idx(get(P_424, W[425], &C[202]), 0), 0.24f), js_add(idx(get(P_424, W[425], &C[203]), 1), 0.6f), js_add(idx(get(P_424, W[425], &C[204]), 2), 0.42f) }), 3), &C[205]);
if (((num(carry_417) > (float)(1)))) { set(P_424, W[425], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[206]);
set(P_424, W[424], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[207]); } }
V q_425 = b79(P_424, D_416); (void)q_425;
if (tru(get(a_421, W[434], &C[208]))) { int i0_426 = i_420; (void)i0_426;
int i1_427 = (i_420 + 1); (void)i1_427;
while ((((i0_426 > 0)) && tru(get(idx(K_418, (i0_426 - 1)), W[434], &C[209])))) { (void)i0_426--; }
while (((((float)(i1_427) < (js_len(K_418) - (float)(1)))) && tru(get(idx(K_418, i1_427), W[434], &C[210])))) { (void)i1_427++; }
V t0_428 = get(idx(K_418, i0_426), W[72], &C[211]); (void)t0_428;
V t1_429 = get(idx(K_418, i1_427), W[72], &C[212]); (void)t1_429;
float u_430 = ((t_415 - num(t0_428)) / (num(t1_429) - num(t0_428))); (void)u_430;
float y0_431 = b81(b79(idx(K_418, i0_426), D_416)); (void)y0_431;
float y1_432 = b81(b79(idx(K_418, i1_427), D_416)); (void)y1_432;
float y_433 = ((b67(y0_431, y1_432, u_430) + ((((float)(G_273) / (float)(2)) * (t_415 - num(t0_428))) * (num(t1_429) - t_415))) - b81(q_425)); (void)y_433;
{ V l_647 = q_425; if (l_647.t != T_OBJ || l_647.o->kind != K_ARR) js_bad("for of"); else for (int i_648 = 0; i_648 < l_647.o->n; i_648++) { V v_434 = l_647.o->v[i_648]; (void)v_434; { ({ V t_650 = v_434; auto t_651 = 1; auto t_652 = js_add(idx(t_650, t_651), y_433); setidx(t_650, t_651, t_652); (void)0; }); } } } }
return js_objlit(KT[202], Vs({ q_425, P_424, B((t_415 >= num(end_419))) }), 3);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b85(V D_435) {
return js_arr(Vs({ js_arr(Vs({ HIP_285, CHEST_286, get(D_435, W[550], &C[218]) }), 3), js_arr(Vs({ CHEST_286, HEAD_287, js_add(get(D_435, W[107], &C[219]), get(D_435, W[237], &C[220])) }), 3), js_arr(Vs({ HEAD_287, NOSE_300, get(D_435, W[237], &C[221]) }), 3), js_arr(Vs({ SL_288, SR_289, N(((float)(2) * num(get(D_435, W[552], &C[222])))) }), 3), js_arr(Vs({ CHEST_286, SL_288, N(hyp(0.24f, num(get(D_435, W[552], &C[223])))) }), 3), js_arr(Vs({ CHEST_286, SR_289, N(hyp(0.24f, num(get(D_435, W[552], &C[224])))) }), 3), js_arr(Vs({ PL_294, PR_295, N(((float)(2) * num(get(D_435, W[553], &C[225])))) }), 3), js_arr(Vs({ HIP_285, PL_294, get(D_435, W[553], &C[226]) }), 3), js_arr(Vs({ HIP_285, PR_295, get(D_435, W[553], &C[227]) }), 3), js_arr(Vs({ CHEST_286, PL_294, N(hyp(num(get(D_435, W[550], &C[228])), num(get(D_435, W[553], &C[229])))) }), 3), js_arr(Vs({ CHEST_286, PR_295, N(hyp(num(get(D_435, W[550], &C[230])), num(get(D_435, W[553], &C[231])))) }), 3), js_arr(Vs({ HIP_285, SL_288, N(hyp((num(get(D_435, W[550], &C[232])) - 0.24f), num(get(D_435, W[552], &C[233])))) }), 3), js_arr(Vs({ HIP_285, SR_289, N(hyp((num(get(D_435, W[550], &C[234])) - 0.24f), num(get(D_435, W[552], &C[235])))) }), 3), js_arr(Vs({ SL_288, EL_290, N((num(get(D_435, W[551], &C[236])) / (float)(2))) }), 3), js_arr(Vs({ SR_289, ER_291, N((num(get(D_435, W[551], &C[237])) / (float)(2))) }), 3), js_arr(Vs({ EL_290, HL_292, N((num(get(D_435, W[551], &C[238])) / (float)(2))) }), 3), js_arr(Vs({ ER_291, HR_293, N((num(get(D_435, W[551], &C[239])) / (float)(2))) }), 3), js_arr(Vs({ PL_294, KL_296, N((num(get(D_435, W[549], &C[240])) / (float)(2))) }), 3), js_arr(Vs({ PR_295, KR_297, N((num(get(D_435, W[549], &C[241])) / (float)(2))) }), 3), js_arr(Vs({ KL_296, FL_298, N((num(get(D_435, W[549], &C[242])) / (float)(2))) }), 3), js_arr(Vs({ KR_297, FR_299, N((num(get(D_435, W[549], &C[243])) / (float)(2))) }), 3), js_arr(Vs({ SL_288, HEAD_287, N(hyp(num(js_add(js_add(get(D_435, W[107], &C[244]), get(D_435, W[237], &C[245])), 0.24f)), num(get(D_435, W[552], &C[246])))) }), 3), js_arr(Vs({ SR_289, HEAD_287, N(hyp(num(js_add(js_add(get(D_435, W[107], &C[247]), get(D_435, W[237], &C[248])), 0.24f)), num(get(D_435, W[552], &C[249])))) }), 3), js_arr(Vs({ CHEST_286, NOSE_300, N(hyp(num(js_add(get(D_435, W[107], &C[250]), get(D_435, W[237], &C[251]))), num(get(D_435, W[237], &C[252])))) }), 3) }), 24);
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b86(V D_436) {
return js_arr(Vs({ js_arr(Vs({ HL_292, SL_288, N(0.5f) }), 3), js_arr(Vs({ HR_293, SR_289, N(0.5f) }), 3), js_arr(Vs({ FL_298, PL_294, N((num(get(D_436, W[549], &C[255])) * 0.8f)) }), 3), js_arr(Vs({ FR_299, PR_295, N((num(get(D_436, W[549], &C[256])) * 0.8f)) }), 3), js_arr(Vs({ KL_296, KR_297, N(0.3f) }), 3), js_arr(Vs({ HEAD_287, HIP_285, N(((num(get(D_436, W[550], &C[257])) * 0.9f) + (num(get(D_436, W[237], &C[258])) * 0.5f))) }), 3), js_arr(Vs({ KL_296, CHEST_286, N((num(get(D_436, W[550], &C[259])) * 1.1f)) }), 3), js_arr(Vs({ KR_297, CHEST_286, N((num(get(D_436, W[550], &C[260])) * 1.1f)) }), 3), js_arr(Vs({ HL_292, HEAD_287, js_add(get(D_436, W[237], &C[261]), 0.2f) }), 3), js_arr(Vs({ HR_293, HEAD_287, js_add(get(D_436, W[237], &C[262]), 0.2f) }), 3), js_arr(Vs({ NOSE_300, HIP_285, N((num(get(D_436, W[550], &C[263])) * 0.7f)) }), 3) }), 11);
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b88(V *E, V a_439) {
V D_440 = get(E[0], W[562], &C[213]); (void)D_440;
set(E[0], W[561], a_439, &C[214]);
set(E[0], W[562], b76(a_439), &C[215]);
if ((tru(get(E[0], W[558], &C[216])) && (!eq(js_json(D_440), js_json(get(E[0], W[562], &C[217])))))) { set(E[0], W[575], b85(get(E[0], W[562], &C[253])), &C[254]);
set(E[0], W[27], b86(get(E[0], W[562], &C[264])), &C[265]); }
(void)js_mcall(E[0], W[576], M_none, 0, nullptr);
return UNDEF;
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b90(V v_443) {
return ({ V t_653 = js_arr(nullptr, 0); js_push_all(t_653, v_443); t_653; });
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b89(V *E, V M_441, V then_442) {
set(E[0], W[566], (tru(get(E[0], W[558], &C[267])) ? js_mcall(get(E[0], W[558], &C[268]), W[81], M_map, 1, Vs({ js_fn(w90, nullptr, 0) })) : NUL_()), &C[269]);
set(E[0], W[567], val((tru(get(E[0], W[566], &C[270])) ? 0 : 1)), &C[271]);
set(E[0], W[42], M_441, &C[272]);
set(E[0], W[72], val(0), &C[273]);
set(E[0], W[572], ({ auto t_654 = then_442; tru(t_654) ? t_654 : NUL_(); }), &C[274]);
if ((tru(get(E[0], W[467], &C[275])) && !tru(get(E[0], W[565], &C[276])))) { set(E[0], W[472], ({ auto t_655 = get(E[0], W[472], &C[277]); tru(t_655) ? t_655 : N(0.001f); }), &C[278]); }
return UNDEF;
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b92(V *E, V s_447, V i_448) {
V o_449 = idx(E[0], i_448); (void)o_449;
V keep_450 = ({ auto t_656 = ({ auto t_657 = o_449; tru(t_657) ? B(eq(get(o_449, W[423], &C[286]), get(s_447, W[423], &C[287]))) : t_657; }); tru(t_656) ? B(eq(get(o_449, W[580], &C[288]), get(s_447, W[580], &C[289]))) : t_656; }); (void)keep_450;
return ({ V t_658 = js_objlit(nullptr, nullptr, 0); js_assign(t_658, s_447); js_put(t_658, W[445], (tru(keep_450) ? get(o_449, W[445], &C[290]) : NUL_())); js_put(t_658, W[581], (tru(keep_450) ? get(o_449, W[581], &C[291]) : NUL_())); t_658; });
return UNDEF;
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b93(V s_451) {
return !tru(get(s_451, W[445], &C[301]));
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:104 */
static V b105(V r_513, V u_514, V or_515) {
u_514 = b73(u_514, UNDEF);
r_513 = b73(b69(r_513, u_514, (-b71(r_513, u_514))), or_515);
return js_objlit(KT[206], Vs({ r_513, u_514, b74(r_513, u_514) }), 3);
return UNDEF;
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:103 */
static V b104(V q_508, V D_509) {
V fr_510 = js_fn(w105, nullptr, 0); (void)fr_510;
V hu_511 = b73(b70(idx(q_508, HEAD_287), idx(q_508, CHEST_286)), UNDEF); (void)hu_511;
V hf_512 = b73(({ auto a_662 = b70(idx(q_508, NOSE_300), idx(q_508, HEAD_287)); auto a_663 = hu_511; auto a_664 = (-b71(b70(idx(q_508, NOSE_300), idx(q_508, HEAD_287)), hu_511)); b69(a_662, a_663, a_664); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_512;
return js_objlit(KT[208], Vs({ js_objlit(KT[207], Vs({ b74(hu_511, hf_512), hu_511, hf_512, idx(q_508, HEAD_287) }), 4), ({ V t_665 = js_objlit(nullptr, nullptr, 0); js_assign(t_665, js_call(fr_510, 3, Vs({ b70(idx(q_508, SR_289), idx(q_508, SL_288)), b70(idx(q_508, CHEST_286), idx(q_508, HIP_285)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_665, W[71], idx(q_508, CHEST_286)); t_665; }), ({ V t_666 = js_objlit(nullptr, nullptr, 0); js_assign(t_666, js_call(fr_510, 3, Vs({ b70(idx(q_508, SR_289), idx(q_508, SL_288)), b70(idx(q_508, CHEST_286), idx(q_508, HIP_285)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_666, W[71], idx(q_508, HR_293)); t_666; }), ({ V t_667 = js_objlit(nullptr, nullptr, 0); js_assign(t_667, js_call(fr_510, 3, Vs({ b70(idx(q_508, PR_295), idx(q_508, PL_294)), b70(idx(q_508, CHEST_286), idx(q_508, HIP_285)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_667, W[71], idx(q_508, HIP_285)); t_667; }) }), 4);
return UNDEF;
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* out, avatar-body.js:107 */
static V b106(V F_516, V v_517, float k_518) {
return js_arr(Vs({ js_add(idx(get(F_516, W[71], &C[314]), 0), ((((num(idx(get(F_516, W[427], &C[315]), 0)) * num(idx(v_517, 0))) + (num(idx(get(F_516, W[581], &C[316]), 0)) * num(idx(v_517, 1)))) + (num(idx(get(F_516, W[583], &C[317]), 0)) * num(idx(v_517, 2)))) * k_518)), js_add(idx(get(F_516, W[71], &C[318]), 1), ((((num(idx(get(F_516, W[427], &C[319]), 1)) * num(idx(v_517, 0))) + (num(idx(get(F_516, W[581], &C[320]), 1)) * num(idx(v_517, 1)))) + (num(idx(get(F_516, W[583], &C[321]), 1)) * num(idx(v_517, 2)))) * k_518)), js_add(idx(get(F_516, W[71], &C[322]), 2), ((((num(idx(get(F_516, W[427], &C[323]), 2)) * num(idx(v_517, 0))) + (num(idx(get(F_516, W[581], &C[324]), 2)) * num(idx(v_517, 1)))) + (num(idx(get(F_516, W[583], &C[325]), 2)) * num(idx(v_517, 2)))) * k_518)) }), 3);
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* a function, avatar-body.js:121 */
static V b109(V a_545) {
return ({ V t_686 = js_arr(nullptr, 0); js_push_all(t_686, a_545); t_686; });
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:136 */
static V b110(V *E, V i_582) {
return js_arr(Vs({ idx(get(E[0], W[558], &C[402]), i_582), idx(get(E[0], W[558], &C[403]), js_add(i_582, (float)(2))) }), 2);
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110(E, (n > 0 ? A[0] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b75(V a_340, V b_341) {
return js_arr(Vs({ N((num(js_add(idx(a_340, 0), idx(b_341, 0))) / (float)(2))), N((num(js_add(idx(a_340, 1), idx(b_341, 1))) / (float)(2))), N((num(js_add(idx(a_340, 2), idx(b_341, 2))) / (float)(2))) }), 3);
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hangs, avatar-body.js:111 */
static V b108(V B_521) {
if ((!tru(js_len(get(B_521, W[568], &C[305]))) && !tru(get(B_521, W[569], &C[306])))) { return UNDEF; }
V F_522 = b104(get(B_521, W[558], &C[307]), get(B_521, W[562], &C[308])); (void)F_522;
V D_523 = get(B_521, W[562], &C[309]); (void)D_523;
{ V l_668 = get(B_521, W[568], &C[310]); if (l_668.t != T_OBJ || l_668.o->kind != K_ARR) js_bad("for of"); else for (int i_669 = 0; i_669 < l_668.o->n; i_669++) { V s_525 = l_668.o->v[i_669]; (void)s_525; { V f_526 = idx(F_522, get(s_525, W[584], &C[311])); (void)f_526;
V k_527 = ((eq(get(s_525, W[584], &C[312]), S(W[237]))) ? get(D_523, W[237], &C[313]) : N((float)(1))); (void)k_527;
V root_528 = b106(f_526, get(s_525, W[585], &C[326]), num(k_527)); (void)root_528;
V way_529 = ({ auto t_671 = get(s_525, W[586], &C[327]); tru(t_671) ? t_671 : (tru(get(s_525, W[436], &C[328])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_529;
if (!tru(get(s_525, W[445], &C[329]))) { set(s_525, W[445], js_arr(nullptr, 0), &C[330]);
set(s_525, W[581], js_arr(nullptr, 0), &C[331]);
{ int i_531 = 0; (void)i_531; for (; (((float)(i_531) <= num(get(s_525, W[423], &C[332])))); i_531++) { (void)js_mcall(get(s_525, W[445], &C[333]), W[431], M_push, 1, Vs({ b69(root_528, (tru(way_529) ? b73(b69(b70(b106(f_526, way_529, (float)(1)), get(f_526, W[71], &C[334])), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), (float)(1)), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)), ((float)(i_531) * num(get(s_525, W[587], &C[335])))) }));
(void)js_mcall(get(s_525, W[581], &C[336]), W[431], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_525, W[436], &C[337]))) { V e_532 = idx(get(s_525, W[445], &C[338]), get(s_525, W[423], &C[339])); (void)e_532;
V u_533 = idx(get(s_525, W[581], &C[340]), get(s_525, W[423], &C[341])); (void)u_533;
V was_534 = ({ V t_672 = js_arr(nullptr, 0); js_push_all(t_672, e_532); t_672; }); (void)was_534;
float most_535 = (num(get(s_525, W[423], &C[342])) * num(get(s_525, W[587], &C[343]))); (void)most_535;
({ V t_673 = u_533; auto t_674 = 1; auto t_675 = js_add(idx(t_673, t_674), (((float)(G_273) * num(get(s_525, W[436], &C[344]))) * DT_274)); setidx(t_673, t_674, t_675); (void)0; });
{ int j_539 = 0; (void)j_539; for (; ((j_539 < 3)); j_539++) { ({ V t_676 = u_533; auto t_677 = j_539; auto t_678 = (num(idx(t_676, t_677)) * ((float)(1) - (num(get(s_525, W[588], &C[345])) * DT_274))); setidx(t_676, t_677, val(t_678)); (void)0; });
({ V t_679 = e_532; auto t_680 = j_539; auto t_681 = js_add(idx(t_679, t_680), (num(idx(u_533, j_539)) * DT_274)); setidx(t_679, t_680, t_681); (void)0; }); } }
V d_536 = b70(e_532, root_528); (void)d_536;
float l_537 = ({ auto t_682 = b72(d_536); tru(t_682) ? t_682 : 0.00001f; }); (void)l_537;
if (((l_537 > most_535))) { { int j_540 = 0; (void)j_540; for (; ((j_540 < 3)); j_540++) { setidx(e_532, j_540, js_add(idx(root_528, j_540), ((num(idx(d_536, j_540)) / l_537) * most_535))); } } }
if (((num(idx(e_532, 1)) < (float)(1)))) { setidx(e_532, 1, val(1)); }
{ int j_541 = 0; (void)j_541; for (; ((j_541 < 3)); j_541++) { setidx(u_533, j_541, val(b66(((num(idx(e_532, j_541)) - num(idx(was_534, j_541))) / DT_274), (float)((-14)), (float)(14)))); } }
float slack_538 = (mx((float)(0), (most_535 - l_537)) * 0.5f); (void)slack_538;
setidx(get(s_525, W[445], &C[346]), 0, root_528);
{ int i_542 = 1; (void)i_542; for (; (((float)(i_542) < num(get(s_525, W[423], &C[347])))); i_542++) { float k_543 = ((float)(i_542) / num(get(s_525, W[423], &C[348]))); (void)k_543;
{ int j_544 = 0; (void)j_544; for (; ((j_544 < 3)); j_544++) { setidx(idx(get(s_525, W[445], &C[349]), i_542), j_544, val(b67(num(idx(root_528, j_544)), num(idx(e_532, j_544)), k_543))); } }
({ V t_683 = idx(get(s_525, W[445], &C[350]), i_542); auto t_684 = 1; auto t_685 = (num(idx(t_683, t_684)) - ((((slack_538 * (float)(4)) * k_543) * ((float)(1) - k_543)) * 0.6f)); setidx(t_683, t_684, val(t_685)); (void)0; }); } }
continue; }
V old_530 = js_mcall(get(s_525, W[445], &C[351]), W[81], M_map, 1, Vs({ js_fn(w109, nullptr, 0) })); (void)old_530;
setidx(get(s_525, W[445], &C[352]), 0, root_528);
{ int i_546 = 1; (void)i_546; for (; (((float)(i_546) <= num(get(s_525, W[423], &C[353])))); i_546++) { V a_547 = idx(get(s_525, W[445], &C[354]), i_546); (void)a_547;
V u_548 = idx(get(s_525, W[581], &C[355]), i_546); (void)u_548;
({ V t_687 = u_548; auto t_688 = 1; auto t_689 = (num(idx(t_687, t_688)) - (((float)(G_273) * 0.8f) * DT_274)); setidx(t_687, t_688, val(t_689)); (void)0; });
{ int j_549 = 0; (void)j_549; for (; ((j_549 < 3)); j_549++) { ({ V t_690 = u_548; auto t_691 = j_549; auto t_692 = (num(idx(t_690, t_691)) * ((float)(1) - (num(get(s_525, W[588], &C[356])) * DT_274))); setidx(t_690, t_691, val(t_692)); (void)0; });
({ V t_693 = a_547; auto t_694 = j_549; auto t_695 = js_add(idx(t_693, t_694), (num(idx(u_548, j_549)) * DT_274)); setidx(t_693, t_694, t_695); (void)0; }); } }
if (tru(get(s_525, W[589], &C[357]))) { V w_550 = b70(b106(f_526, get(s_525, W[586], &C[358]), (float)(1)), get(f_526, W[71], &C[359])); (void)w_550;
V aim_551 = ((((float)(i_546) == (float)(1))) ? w_550 : b73(b69(b70(idx(get(s_525, W[445], &C[360]), (i_546 - 1)), idx(get(s_525, W[445], &C[361]), mx((float)(0), (float)((i_546 - 2))))), w_550, 0.3f), UNDEF)); (void)aim_551;
V to_552 = b69(idx(get(s_525, W[445], &C[362]), (i_546 - 1)), b73(aim_551, UNDEF), num(get(s_525, W[587], &C[363]))); (void)to_552;
{ int j_553 = 0; (void)j_553; for (; ((j_553 < 3)); j_553++) { ({ V t_696 = a_547; auto t_697 = j_553; auto t_698 = js_add(idx(t_696, t_697), ((num(idx(to_552, j_553)) - num(idx(a_547, j_553))) * num(get(s_525, W[589], &C[364])))); setidx(t_696, t_697, t_698); (void)0; }); } } } } }
{ int n_554 = 2; (void)n_554; for (; tru(n_554--); ) { { int i_555 = 1; (void)i_555; for (; (((float)(i_555) <= num(get(s_525, W[423], &C[365])))); i_555++) { V a_556 = idx(get(s_525, W[445], &C[366]), i_555); (void)a_556;
V b_557 = idx(get(s_525, W[445], &C[367]), (i_555 - 1)); (void)b_557;
V d_558 = b70(a_556, b_557); (void)d_558;
float e_559 = ({ auto t_699 = b72(d_558); tru(t_699) ? t_699 : 0.00001f; }); (void)e_559;
{ int j_565 = 0; (void)j_565; for (; ((j_565 < 3)); j_565++) { setidx(a_556, j_565, js_add(idx(b_557, j_565), ((num(idx(d_558, j_565)) / e_559) * num(get(s_525, W[587], &C[368]))))); } }
V h_560 = b70(a_556, get(get(F_522, W[237], &C[369]), W[71], &C[370])); (void)h_560;
float r_561 = (num(get(D_523, W[237], &C[371])) * (tru(get(s_525, W[474], &C[372])) ? 0.98f : 1.04f)); (void)r_561;
float l_562 = b72(h_560); (void)l_562;
if (((l_562 < r_561))) { { int j_566 = 0; (void)j_566; for (; ((j_566 < 3)); j_566++) { setidx(a_556, j_566, js_add(idx(get(get(F_522, W[237], &C[373]), W[71], &C[374]), j_566), ((num(idx(h_560, j_566)) / l_562) * r_561))); } } }
V c_563 = b70(a_556, get(get(F_522, W[333], &C[375]), W[71], &C[376])); (void)c_563;
float y_564 = b71(c_563, get(get(F_522, W[333], &C[377]), W[581], &C[378])); (void)y_564;
if ((((y_564 < 0.1f)) && ((y_564 > ((-num(get(D_523, W[550], &C[379]))) - 0.4f))))) { float z_567 = b71(c_563, get(get(F_522, W[333], &C[380]), W[583], &C[381])); (void)z_567;
float x_568 = b71(c_563, get(get(F_522, W[333], &C[382]), W[427], &C[383])); (void)x_568;
V wide_569 = js_add(get(D_523, W[552], &C[384]), 0.15f); (void)wide_569;
float e2_570 = mx((float)(0), ((float)(1) - powr((x_568 / num(wide_569)), (float)(2)))); (void)e2_570;
float deep_571 = ((0.55f * num(get(D_523, W[556], &C[385]))) * sqrtf(e2_570)); (void)deep_571;
V wantFront_572 = get(s_525, W[474], &C[386]); (void)wantFront_572;
if (((tru(wantFront_572) ? ((z_567 < deep_571)) : ((z_567 > (-deep_571)))))) { float g_573 = ((tru(wantFront_572) ? deep_571 : (-deep_571)) - z_567); (void)g_573;
{ int j_574 = 0; (void)j_574; for (; ((j_574 < 3)); j_574++) { ({ V t_700 = a_556; auto t_701 = j_574; auto t_702 = js_add(idx(t_700, t_701), (num(idx(get(get(F_522, W[333], &C[387]), W[583], &C[388]), j_574)) * g_573)); setidx(t_700, t_701, t_702); (void)0; }); } } } }
if (((num(idx(a_556, 1)) < 0.08f))) { setidx(a_556, 1, val(0.08f)); } } } } }
{ int i_575 = 1; (void)i_575; for (; (((float)(i_575) <= num(get(s_525, W[423], &C[389])))); i_575++) { { int j_576 = 0; (void)j_576; for (; ((j_576 < 3)); j_576++) { setidx(idx(get(s_525, W[581], &C[391]), i_575), j_576, val(b66(((num(idx(idx(get(s_525, W[445], &C[390]), i_575), j_576)) - num(idx(idx(old_530, i_575), j_576))) / DT_274), (float)((-40)), (float)(40)))); } } } } } } }
V H_524 = get(B_521, W[569], &C[392]); (void)H_524;
if (tru(H_524)) { V f_577 = get(F_522, W[553], &C[393]); (void)f_577;
int N_578 = 8; (void)N_578;
if (!tru(get(H_524, W[445], &C[394]))) { set(H_524, W[445], js_arr(nullptr, 0), &C[395]);
set(H_524, W[581], js_arr(nullptr, 0), &C[396]);
{ int i_580 = 0; (void)i_580; for (; ((i_580 < N_578)); i_580++) { float a_581 = (((float)(i_580) / (float)(N_578)) * TAU_272); (void)a_581;
(void)js_mcall(get(H_524, W[445], &C[397]), W[431], M_push, 1, Vs({ b106(f_577, js_arr(Vs({ N((cosf(a_581) * num(get(H_524, W[590], &C[398])))), N((-num(get(H_524, W[37], &C[399])))), N((sinf(a_581) * num(get(H_524, W[590], &C[400])))) }), 3), (float)(1)) }));
(void)js_mcall(get(H_524, W[581], &C[401]), W[431], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
V knees_579 = js_mcall(js_arr(Vs({ KL_296, KR_297 }), 2), W[81], M_map, 1, Vs({ js_fn(w110, Vs({ B_521 }), 1) })); (void)knees_579;
set(H_524, W[591], js_arr(nullptr, 0), &C[404]);
{ int i_583 = 0; (void)i_583; for (; ((i_583 < N_578)); i_583++) { float a_584 = (((float)(i_583) / (float)(N_578)) * TAU_272); (void)a_584;
V w_585 = b106(f_577, js_arr(Vs({ N((cosf(a_584) * num(get(H_524, W[592], &C[405])))), get(H_524, W[593], &C[406]), N(((sinf(a_584) * num(get(H_524, W[592], &C[407]))) * 0.8f)) }), 3), (float)(1)); (void)w_585;
V ideal_586 = b106(f_577, js_arr(Vs({ N((cosf(a_584) * num(get(H_524, W[590], &C[408])))), N((-num(get(H_524, W[37], &C[409])))), N(((sinf(a_584) * num(get(H_524, W[590], &C[410]))) * 0.85f)) }), 3), (float)(1)); (void)ideal_586;
V p_587 = idx(get(H_524, W[445], &C[411]), i_583); (void)p_587;
V u_588 = idx(get(H_524, W[581], &C[412]), i_583); (void)u_588;
V old_589 = ({ V t_703 = js_arr(nullptr, 0); js_push_all(t_703, p_587); t_703; }); (void)old_589;
float l_590 = hyp((num(get(H_524, W[590], &C[413])) - num(get(H_524, W[592], &C[414]))), num(js_add(get(H_524, W[37], &C[415]), get(H_524, W[593], &C[416])))); (void)l_590;
(void)js_mcall(get(H_524, W[591], &C[417]), W[431], M_push, 1, Vs({ w_585 }));
({ V t_704 = u_588; auto t_705 = 1; auto t_706 = (num(idx(t_704, t_705)) - (((float)(G_273) * 0.5f) * DT_274)); setidx(t_704, t_705, val(t_706)); (void)0; });
{ int j_594 = 0; (void)j_594; for (; ((j_594 < 3)); j_594++) { ({ V t_707 = u_588; auto t_708 = j_594; auto t_709 = js_add(idx(t_707, t_708), (((num(idx(ideal_586, j_594)) - num(idx(p_587, j_594))) * (float)(110)) * DT_274)); setidx(t_707, t_708, t_709); (void)0; });
({ V t_710 = u_588; auto t_711 = j_594; auto t_712 = (num(idx(t_710, t_711)) * ((float)(1) - ((float)(7) * DT_274))); setidx(t_710, t_711, val(t_712)); (void)0; });
({ V t_713 = p_587; auto t_714 = j_594; auto t_715 = js_add(idx(t_713, t_714), (num(idx(u_588, j_594)) * DT_274)); setidx(t_713, t_714, t_715); (void)0; }); } }
{ V l_716 = knees_579; if (l_716.t != T_OBJ || l_716.o->kind != K_ARR) js_bad("for of"); else for (int i_717 = 0; i_717 < l_716.o->n; i_717++) { V t_718 = l_716.o->v[i_717]; V k_595 = idx(t_718, 0); (void)k_595; V a2_596 = idx(t_718, 1); (void)a2_596; { { V l_719 = js_arr(Vs({ k_595, b75(k_595, a2_596) }), 2); if (l_719.t != T_OBJ || l_719.o->kind != K_ARR) js_bad("for of"); else for (int i_720 = 0; i_720 < l_719.o->n; i_720++) { V z_597 = l_719.o->v[i_720]; (void)z_597; { V d_598 = b70(p_587, z_597); (void)d_598;
float side_599 = b71(d_598, b70(ideal_586, get(f_577, W[71], &C[418]))); (void)side_599;
if (((b72(d_598) < 0.5f))) { V g_600 = b73(d_598, UNDEF); (void)g_600;
{ int j_601 = 0; (void)j_601; for (; ((j_601 < 3)); j_601++) { setidx(p_587, j_601, js_add(idx(z_597, j_601), (num(idx(g_600, j_601)) * 0.5f))); } } } } } } } } }
V d_591 = b70(p_587, w_585); (void)d_591;
float e_592 = ({ auto t_722 = b72(d_591); tru(t_722) ? t_722 : 0.00001f; }); (void)e_592;
float q_593 = b66(e_592, (l_590 * 0.8f), (l_590 * 1.02f)); (void)q_593;
{ int j_602 = 0; (void)j_602; for (; ((j_602 < 3)); j_602++) { setidx(p_587, j_602, js_add(idx(w_585, j_602), ((num(idx(d_591, j_602)) / e_592) * q_593))); } }
if (((num(idx(p_587, 1)) < 0.1f))) { setidx(p_587, 1, val(0.1f)); }
{ int j_603 = 0; (void)j_603; for (; ((j_603 < 3)); j_603++) { setidx(u_588, j_603, val(b66(((num(idx(p_587, j_603)) - num(idx(old_589, j_603))) / DT_274), (float)((-40)), (float)(40)))); } } } } }
return UNDEF;
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108((n > 0 ? A[0] : UNDEF))); }
/* settle, avatar-body.js:109 */
static V b107(V B_519) {
{ int i_520 = 0; (void)i_520; for (; ((i_520 < 60)); i_520++) { (void)b108(B_519); } }
return UNDEF;
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b91(V *E) {
V H_444 = (tru(get(js_global("window"), W[399], &C[280])) ? js_mcall(get(js_global("window"), W[399], &C[281]), W[579], M_none, 2, Vs({ get(E[0], W[561], &C[282]), get(E[0], W[562], &C[283]) })) : js_objlit(KT[205], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_444;
V old_445 = get(E[0], W[568], &C[284]); (void)old_445;
set(E[0], W[568], js_mcall(get(H_444, W[568], &C[285]), W[81], M_map, 1, Vs({ js_fn(w92, Vs({ old_445 }), 1) })), &C[292]);
V h_446 = get(E[0], W[569], &C[293]); (void)h_446;
set(E[0], W[569], (tru(get(H_444, W[569], &C[294])) ? ({ V t_659 = js_objlit(nullptr, nullptr, 0); js_assign(t_659, get(H_444, W[569], &C[295])); js_put(t_659, W[445], ({ auto t_660 = h_446; tru(t_660) ? get(h_446, W[445], &C[296]) : t_660; })); js_put(t_659, W[581], ({ auto t_661 = h_446; tru(t_661) ? get(h_446, W[581], &C[297]) : t_661; })); t_659; }) : NUL_()), &C[298]);
if ((tru(get(E[0], W[558], &C[299])) && (tru(js_mcall(get(E[0], W[568], &C[300]), W[582], M_some, 1, Vs({ js_fn(w93, nullptr, 0) }))) || (tru(get(E[0], W[569], &C[302])) && !tru(get(get(E[0], W[569], &C[303]), W[445], &C[304])))))) { (void)b107(E[0]); }
return UNDEF;
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91(E)); }
/* a function, avatar-body.js:70 */
static V b94(V *E, V p_452) {
V best_453 = val(0); (void)best_453;
float d_454 = 1000000000.f; (void)d_454;
{ V l_723 = js_arr(Vs({ HIP_285, CHEST_286, HEAD_287, HL_292, HR_293, FL_298, FR_299 }), 7); if (l_723.t != T_OBJ || l_723.o->kind != K_ARR) js_bad("for of"); else for (int i_724 = 0; i_724 < l_723.o->n; i_724++) { V i_455 = l_723.o->v[i_724]; (void)i_455; { V v_456 = idx(get(E[0], W[558], &C[424]), i_455); (void)v_456;
float l_457 = hyp((num(idx(v_456, 0)) - num(idx(p_452, 0))), (num(idx(v_456, 1)) - num(idx(p_452, 1)))); (void)l_457;
if (((l_457 < d_454))) { d_454 = l_457;
best_453 = i_455; } } } }
set(E[0], W[565], js_objlit(KT[209], Vs({ best_453, js_arr(Vs({ idx(p_452, 0), N(mx(0.2f, num(idx(p_452, 1)))), idx(idx(get(E[0], W[558], &C[425]), best_453), 2) }), 3) }), 2), &C[426]);
set(E[0], W[467], val(1), &C[427]);
set(E[0], W[472], val(0), &C[428]);
return UNDEF;
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b95(V *E, V p_458) {
if (tru(get(E[0], W[565], &C[430]))) { setidx(get(get(E[0], W[565], &C[431]), W[445], &C[432]), 0, idx(p_458, 0));
setidx(get(get(E[0], W[565], &C[433]), W[445], &C[434]), 1, val(mx(0.2f, num(idx(p_458, 1))))); }
return UNDEF;
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b96(V *E) {
if (tru(get(E[0], W[565], &C[436]))) { set(E[0], W[565], NUL_(), &C[437]);
set(E[0], W[574], val(0), &C[438]); }
return UNDEF;
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E)); }
/* a function, avatar-body.js:82 */
static V b100(V *E, V v_475, V i_476) {
return js_arr(Vs({ N(b67(num(idx(idx(get(E[0], W[566], &C[503]), i_476), 0)), num(idx(v_475, 0)), num(E[1]))), N(b67(num(idx(idx(get(E[0], W[566], &C[504]), i_476), 1)), num(idx(v_475, 1)), num(E[1]))), N(b67(num(idx(idx(get(E[0], W[566], &C[505]), i_476), 2)), num(idx(v_475, 2)), num(E[1]))) }), 3);
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:83 */
static V b101(V v_477) {
return ({ V t_741 = js_arr(nullptr, 0); js_push_all(t_741, v_477); t_741; });
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:83 */
static V b102() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102()); }
/* a function, avatar-body.js:84 */
static V b103(V a_478) {
return ({ V t_743 = js_arr(nullptr, 0); js_push_all(t_743, a_478); t_743; });
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103((n > 0 ? A[0] : UNDEF))); }
/* tick, avatar-body.js:77 */
static V b99(V B_460) {
V D_461 = get(B_460, W[562], &C[444]); (void)D_461;
V M_462 = get(B_460, W[42], &C[445]); (void)M_462;
({ V t_729 = B_460;  auto t_731 = js_add(get(t_729, W[72], &C[446]), (DT_274 * num(get(B_460, W[564], &C[447])))); set(t_729, W[72], t_731, &C[446]); (void)0; });
V t_463 = get(B_460, W[72], &C[448]); (void)t_463;
V end_464 = get(idx(get(M_462, W[442], &C[449]), (js_len(get(M_462, W[442], &C[450])) - (float)(1))), W[72], &C[451]); (void)end_464;
if ((tru(get(M_462, W[458], &C[452])) && ((num(t_463) > num(end_464))))) { t_463 = js_add(idx(get(M_462, W[458], &C[453]), 0), fmodf((num(t_463) - num(idx(get(M_462, W[458], &C[454]), 0))), (num(idx(get(M_462, W[458], &C[455]), 1)) - num(idx(get(M_462, W[458], &C[456]), 0))))); } else { if (tru(get(M_462, W[443], &C[457]))) { if (((num(t_463) > num(end_464)))) { set(B_460, W[72], val(({ auto t_732 = fmodf(num(t_463), num(end_464)); t_463 = val(t_732); t_732; })), &C[458]);
set(B_460, W[598], val(1), &C[459]); } } else { if (((num(t_463) > num(end_464)))) { if ((tru(get(M_462, W[467], &C[460])) && !tru(get(B_460, W[467], &C[461])))) { set(B_460, W[467], val(1), &C[462]);
set(B_460, W[574], val(0), &C[463]);
set(B_460, W[472], val(0), &C[464]); } else { if (!tru(get(B_460, W[467], &C[465]))) { V N_472 = get(B_460, W[572], &C[466]); (void)N_472;
if (tru(N_472)) { V n_473 = ((eq(S(js_typeof(N_472)), S(W[599]))) ? js_call(N_472, 0, nullptr) : N_472); (void)n_473;
set(B_460, W[566], NUL_(), &C[467]);
set(B_460, W[42], ({ auto t_733 = get(n_473, W[42], &C[468]); tru(t_733) ? t_733 : n_473; }), &C[469]);
set(B_460, W[572], (tru(get(n_473, W[42], &C[470])) ? get(n_473, W[600], &C[471]) : NUL_()), &C[472]);
set(B_460, W[72], val(({ auto t_734 = 0; t_463 = val(t_734); t_734; })), &C[473]);
set(B_460, W[567], val(1), &C[474]);
set(B_460, W[602], get(B_460, W[601], &C[475]), &C[476]);
set(B_460, W[567], val(0), &C[477]);
set(B_460, W[566], get(B_460, W[601], &C[478]), &C[479]); } else { t_463 = end_464; } } } } } }
V A_465 = b84(get(B_460, W[42], &C[480]), num(t_463), D_461, N((float)((tru(get(B_460, W[603], &C[481])) ? 2 : (tru(get(get(get(B_460, W[561], &C[482]), W[116], &C[483]), W[70], &C[484])) ? 1 : 0))))); (void)A_465;
V q_466 = get(A_465, W[558], &C[485]); (void)q_466;
({ V t_735 = get(B_460, W[83], &C[491]);  auto t_737 = js_add(get(t_735, W[446], &C[486]), ((num(get(get(A_465, W[559], &C[487]), W[446], &C[488])) - num(get(get(B_460, W[83], &C[489]), W[446], &C[490]))) * 0.12f)); set(t_735, W[446], t_737, &C[486]); (void)0; });
({ V t_738 = get(B_460, W[83], &C[497]);  auto t_740 = js_add(get(t_738, W[429], &C[492]), ((num(get(get(A_465, W[559], &C[493]), W[429], &C[494])) - num(get(get(B_460, W[83], &C[495]), W[429], &C[496]))) * 0.16f)); set(t_738, W[429], t_740, &C[492]); (void)0; });
if ((((num(get(B_460, W[567], &C[498])) < (float)(1))) && tru(get(B_460, W[566], &C[499])))) { set(B_460, W[567], val(mn((float)(1), num(js_add(get(B_460, W[567], &C[500]), (DT_274 / 0.28f))))), &C[501]);
float k_474 = b68(num(get(B_460, W[567], &C[502]))); (void)k_474;
q_466 = js_mcall(q_466, W[81], M_map, 1, Vs({ js_fn(w100, Vs({ B_460, val(k_474) }), 2) })); }
if (!tru(get(B_460, W[558], &C[506]))) { set(B_460, W[558], js_mcall(q_466, W[81], M_map, 1, Vs({ js_fn(w101, nullptr, 0) })), &C[507]);
set(B_460, W[563], js_mcall(q_466, W[81], M_map, 1, Vs({ js_fn(w102, nullptr, 0) })), &C[508]);
(void)b107(B_460); }
V goal_467 = ({ auto t_742 = get(B_460, W[601], &C[509]); tru(t_742) ? t_742 : q_466; }); (void)goal_467;
V p_468 = get(B_460, W[558], &C[510]); (void)p_468;
V v_469 = get(B_460, W[563], &C[511]); (void)v_469;
V old_470 = js_mcall(p_468, W[81], M_map, 1, Vs({ js_fn(w103, nullptr, 0) })); (void)old_470;
float m_471 = (float)(1); (void)m_471;
if (tru(get(B_460, W[467], &C[512]))) { m_471 = (float)(0);
if (!tru(get(B_460, W[565], &C[513]))) { ({ V t_744 = B_460;  auto t_746 = js_add(get(t_744, W[574], &C[514]), DT_274); set(t_744, W[574], t_746, &C[514]); (void)0; });
if ((((num(get(B_460, W[574], &C[515])) > 1.7f)) && !tru(get(B_460, W[472], &C[516])))) { set(B_460, W[472], val(0.001f), &C[517]); } }
if (tru(get(B_460, W[472], &C[518]))) { if (tru(get(get(B_460, W[42], &C[519]), W[467], &C[520]))) { set(B_460, W[42], js_mcall(get(js_global("window"), W[547], &C[521]), W[544], M_none, 1, Vs({ S(W[447]) })), &C[522]);
set(B_460, W[72], val(0), &C[523]); }
({ V t_747 = B_460;  auto t_749 = js_add(get(t_747, W[472], &C[524]), (DT_274 / 1.1f)); set(t_747, W[472], t_749, &C[524]); (void)0; });
m_471 = b68(b66(num(get(B_460, W[472], &C[525])), (float)(0), (float)(1)));
m_471 *= m_471;
if (((num(get(B_460, W[472], &C[526])) >= (float)(1)))) { set(B_460, W[467], val(0), &C[527]);
set(B_460, W[472], val(0), &C[528]);
m_471 = (float)(1); }
({ V t_750 = get(B_460, W[83], &C[530]);  auto t_752 = (num(get(t_750, W[446], &C[529])) * 0.97f); set(t_750, W[446], val(t_752), &C[529]); (void)0; }); } else { ({ V t_753 = get(B_460, W[83], &C[535]);  auto t_755 = js_add(get(t_753, W[446], &C[531]), (((float)((tru(get(B_460, W[565], &C[532])) ? 0 : 1)) - num(get(get(B_460, W[83], &C[533]), W[446], &C[534]))) * 0.05f)); set(t_753, W[446], t_755, &C[531]); (void)0; }); }
if (tru(get(B_460, W[565], &C[536]))) { ({ V t_756 = get(B_460, W[83], &C[540]);  auto t_758 = js_add(get(t_756, W[429], &C[537]), ((0.7f - num(get(get(B_460, W[83], &C[538]), W[429], &C[539]))) * 0.1f)); set(t_756, W[429], t_758, &C[537]); (void)0; }); } }
{ int i_479 = 0; (void)i_479; for (; ((i_479 < 16)); i_479++) { float k_480 = (num(idx(FIRM_311, i_479)) * m_471); (void)k_480;
float c_481 = ((((float)(2) * 0.62f) * sqrtf(k_480)) + (((float)(1) - m_471) * 0.6f)); (void)c_481;
{ int j_482 = 0; (void)j_482; for (; ((j_482 < 3)); j_482++) { float gv_483 = (tru(get(B_460, W[601], &C[541])) ? b66(((num(idx(idx(q_466, i_479), j_482)) - num(idx(idx(goal_467, i_479), j_482))) / DT_274), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_483;
({ V t_759 = idx(v_469, i_479); auto t_760 = j_482; auto t_761 = js_add(idx(t_759, t_760), (((((num(idx(idx(q_466, i_479), j_482)) - num(idx(idx(p_468, i_479), j_482))) * k_480) + ((((gv_483 * 0.85f) * m_471) - num(idx(idx(v_469, i_479), j_482))) * c_481)) - ((((float)(j_482) == (float)(1))) ? ((float)(G_273) * ((float)(1) - m_471)) : (float)(0))) * DT_274)); setidx(t_759, t_760, t_761); (void)0; });
({ V t_762 = idx(p_468, i_479); auto t_763 = j_482; auto t_764 = js_add(idx(t_762, t_763), (num(idx(idx(v_469, i_479), j_482)) * DT_274)); setidx(t_762, t_763, t_764); (void)0; }); } } } }
if (tru(get(B_460, W[565], &C[542]))) { V h_484 = get(B_460, W[565], &C[543]); (void)h_484;
V a_485 = idx(p_468, get(h_484, W[594], &C[544])); (void)a_485;
{ int j_486 = 0; (void)j_486; for (; ((j_486 < 3)); j_486++) { ({ V t_765 = a_485; auto t_766 = j_486; auto t_767 = js_add(idx(t_765, t_766), ((num(idx(get(h_484, W[445], &C[545]), j_486)) - num(idx(a_485, j_486))) * 0.35f)); setidx(t_765, t_766, t_767); (void)0; }); } } }
{ int n_487 = (tru(get(B_460, W[467], &C[546])) ? 8 : 3); (void)n_487; for (; tru(n_487--); ) { { V l_768 = get(B_460, W[575], &C[547]); if (l_768.t != T_OBJ || l_768.o->kind != K_ARR) js_bad("for of"); else for (int i_769 = 0; i_769 < l_768.o->n; i_769++) { V t_770 = l_768.o->v[i_769]; V a_488 = idx(t_770, 0); (void)a_488; V b_489 = idx(t_770, 1); (void)b_489; V l_490 = idx(t_770, 2); (void)l_490; { V d_491 = b70(idx(p_468, b_489), idx(p_468, a_488)); (void)d_491;
float e_492 = ({ auto t_771 = b72(d_491); tru(t_771) ? t_771 : 0.00001f; }); (void)e_492;
float f_493 = (((e_492 - num(l_490)) / e_492) / (float)(2)); (void)f_493;
{ int j_494 = 0; (void)j_494; for (; ((j_494 < 3)); j_494++) { ({ V t_772 = idx(p_468, a_488); auto t_773 = j_494; auto t_774 = js_add(idx(t_772, t_773), (num(idx(d_491, j_494)) * f_493)); setidx(t_772, t_773, t_774); (void)0; });
({ V t_775 = idx(p_468, b_489); auto t_776 = j_494; auto t_777 = (num(idx(t_775, t_776)) - (num(idx(d_491, j_494)) * f_493)); setidx(t_775, t_776, val(t_777)); (void)0; }); } } } } }
if (tru(get(B_460, W[467], &C[548]))) { { V l_778 = get(B_460, W[27], &C[549]); if (l_778.t != T_OBJ || l_778.o->kind != K_ARR) js_bad("for of"); else for (int i_779 = 0; i_779 < l_778.o->n; i_779++) { V t_780 = l_778.o->v[i_779]; V a_495 = idx(t_780, 0); (void)a_495; V b_496 = idx(t_780, 1); (void)b_496; V l_497 = idx(t_780, 2); (void)l_497; { V d_498 = b70(idx(p_468, b_496), idx(p_468, a_495)); (void)d_498;
float e_499 = ({ auto t_781 = b72(d_498); tru(t_781) ? t_781 : 0.00001f; }); (void)e_499;
if (((e_499 < num(l_497)))) { float f_500 = (((e_499 - num(l_497)) / e_499) / (float)(2)); (void)f_500;
{ int j_501 = 0; (void)j_501; for (; ((j_501 < 3)); j_501++) { ({ V t_782 = idx(p_468, a_495); auto t_783 = j_501; auto t_784 = js_add(idx(t_782, t_783), (num(idx(d_498, j_501)) * f_500)); setidx(t_782, t_783, t_784); (void)0; });
({ V t_785 = idx(p_468, b_496); auto t_786 = j_501; auto t_787 = (num(idx(t_785, t_786)) - (num(idx(d_498, j_501)) * f_500)); setidx(t_785, t_786, val(t_787)); (void)0; }); } } } } } } }
{ int i_502 = 0; (void)i_502; for (; ((i_502 < 15)); i_502++) { float r_503 = (num(b80(N((float)(i_502)), D_461)) * (tru(get(B_460, W[467], &C[550])) ? (float)(1) : 0.96f)); (void)r_503;
if (((num(idx(idx(p_468, i_502), 1)) < r_503))) { setidx(idx(p_468, i_502), 1, val(r_503)); } } }
if (tru(get(B_460, W[467], &C[551]))) { { int i_504 = 0; (void)i_504; for (; ((i_504 < 16)); i_504++) { setidx(idx(p_468, i_504), 0, val(b66(num(idx(idx(p_468, i_504), 0)), (-3.4f), 3.4f)));
setidx(idx(p_468, i_504), 2, val(b66(num(idx(idx(p_468, i_504), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_505 = 0; (void)i_505; for (; ((i_505 < 16)); i_505++) { bool down_506 = (num(idx(idx(p_468, i_505), 1)) <= (num(b80(N((float)(i_505)), D_461)) * 1.01f)); (void)down_506;
{ int j_507 = 0; (void)j_507; for (; ((j_507 < 3)); j_507++) { setidx(idx(v_469, i_505), j_507, val((((num(idx(idx(p_468, i_505), j_507)) - num(idx(idx(old_470, i_505), j_507))) / DT_274) * (((tru(get(B_460, W[467], &C[552])) && (down_506)) && (((float)(j_507) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_460, W[601], q_466, &C[553]);
(void)b108(B_460);
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b97(V *E, V dt_459) {
set(E[0], W[570], val(mn(0.05f, num(js_add(get(E[0], W[570], &C[440]), dt_459)))), &C[441]);
while (((num(get(E[0], W[570], &C[442])) >= DT_274))) { ({ V t_726 = E[0];  auto t_728 = (num(get(t_726, W[570], &C[443])) - DT_274); set(t_726, W[570], val(t_728), &C[443]); (void)0; });
(void)b99(E[0]); }
return UNDEF;
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b98(V *E) {
return b104(get(E[0], W[558], &C[555]), get(E[0], W[562], &C[556]));
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E)); }
/* make, avatar-body.js:64 */
static V b87(V av_437) {
V B_438 = js_objlit(KT[204], Vs({ av_437, b76(av_437), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[203], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)) }), 20); (void)B_438;
set(B_438, W[577], js_fn(w88, Vs({ B_438 }), 1), &C[266]);
set(B_438, W[578], js_fn(w89, Vs({ B_438 }), 1), &C[279]);
set(B_438, W[576], js_fn(w91, Vs({ B_438 }), 1), &C[419]);
set(B_438, W[575], b85(get(B_438, W[562], &C[420])), &C[421]);
set(B_438, W[27], b86(get(B_438, W[562], &C[422])), &C[423]);
set(B_438, W[595], js_fn(w94, Vs({ B_438 }), 1), &C[429]);
set(B_438, W[596], js_fn(w95, Vs({ B_438 }), 1), &C[435]);
set(B_438, W[597], js_fn(w96, Vs({ B_438 }), 1), &C[439]);
set(B_438, W[587], js_fn(w97, Vs({ B_438 }), 1), &C[554]);
set(B_438, W[604], js_fn(w98, Vs({ B_438 }), 1), &C[557]);
(void)js_mcall(B_438, W[576], M_none, 0, nullptr);
return B_438;
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:146 */
static V b112(V *E) {
(void)b108(E[0]);
(void)b108(E[0]);
return UNDEF;
}
static V w112(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b112(E)); }
/* a function, avatar-body.js:146 */
static V b113(V *E) {
return b104(get(E[0], W[558], &C[565]), get(E[0], W[562], &C[566]));
}
static V w113(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b113(E)); }
/* twin, avatar-body.js:146 */
static V b111(V B_604, V av_605) {
V T_606 = ({ V t_788 = js_objlit(nullptr, nullptr, 0); js_assign(t_788, B_604); js_put(t_788, W[561], av_605); js_put(t_788, W[562], ({ V t_789 = js_objlit(nullptr, nullptr, 0); js_assign(t_789, get(B_604, W[562], &C[558])); t_789; })); js_put(t_788, W[568], js_arr(nullptr, 0)); js_put(t_788, W[569], NUL_()); t_788; }); (void)T_606;
V H_607 = js_mcall(get(js_global("window"), W[399], &C[559]), W[579], M_none, 2, Vs({ av_605, b76(av_605) })); (void)H_607;
set(T_606, W[568], get(H_607, W[568], &C[560]), &C[561]);
set(T_606, W[569], get(H_607, W[569], &C[562]), &C[563]);
{ int i_608 = 0; (void)i_608; for (; ((i_608 < 50)); i_608++) { (void)b108(T_606); } }
set(T_606, W[587], js_fn(w112, Vs({ T_606 }), 1), &C[564]);
set(T_606, W[604], js_fn(w113, Vs({ B_604 }), 1), &C[567]);
return T_606;
return UNDEF;
}
static V w111(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b111((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:147 */
static V b115() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w115(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b115()); }
/* still, avatar-body.js:147 */
static V b114(V av_609, V move_610, float t_611, V show_612) {
if (move_610.t == T_UNDEF) move_610 = S(W[447]); if (show_612.t == T_UNDEF) show_612 = B(false); V B_613 = b87(av_609); (void)B_613;
set(B_613, W[42], js_mcall(get(js_global("window"), W[547], &C[568]), W[544], M_none, 1, Vs({ move_610 })), &C[569]);
set(B_613, W[558], get(b84(get(B_613, W[42], &C[570]), t_611, get(B_613, W[562], &C[571]), N((float)((tru(show_612) ? 2 : (tru(get(get(av_609, W[116], &C[572]), W[70], &C[573])) ? 1 : 0))))), W[558], &C[574]), &C[575]);
set(B_613, W[563], js_mcall(get(B_613, W[558], &C[576]), W[81], M_map, 1, Vs({ js_fn(w115, nullptr, 0) })), &C[577]);
{ int i_614 = 0; (void)i_614; for (; ((i_614 < 90)); i_614++) { (void)b108(B_613); } }
return B_613;
return UNDEF;
}
static V w114(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b114((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b77(V D_350) {
return js_add(js_add(js_add(js_add(get(D_350, W[554], &C[578]), get(D_350, W[549], &C[579])), get(D_350, W[550], &C[580])), get(D_350, W[107], &C[581])), ((float)(2) * num(get(D_350, W[237], &C[582]))));
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s116(void) {
sizes_301 = js_fn(w76, nullptr, 0); bend_303 = js_fn(w78, nullptr, 0); place_304 = js_fn(w79, nullptr, 0); between_307 = js_fn(w82, nullptr, 0); at_308 = js_fn(w84, nullptr, 0); make_312 = js_fn(w87, nullptr, 0); tick_313 = js_fn(w99, nullptr, 0); frames_314 = js_fn(w104, nullptr, 0); hangs_317 = js_fn(w108, nullptr, 0); twin_318 = js_fn(w111, nullptr, 0); still_319 = js_fn(w114, nullptr, 0); 
PI_271 = 3.14159265f;
TAU_272 = ((float)(2) * PI_271);
G_273 = 36;
DT_274 = ((float)(1) / (float)(120));
cl_275 = js_fn(w66, nullptr, 0);
mix_276 = js_fn(w67, nullptr, 0);
soft_277 = js_fn(w68, nullptr, 0);
add_278 = js_fn(w69, nullptr, 0);
sub_279 = js_fn(w70, nullptr, 0);
dot_280 = js_fn(w71, nullptr, 0);
len_281 = js_fn(w72, nullptr, 0);
unit_282 = js_fn(w73, nullptr, 0);
cross_283 = js_fn(w74, nullptr, 0);
mid_284 = js_fn(w75, nullptr, 0);
V t_790 = js_mcall(js_newarr(N((float)(16))), W[442], M_keys, 0, nullptr); HIP_285 = idx(t_790, 0); CHEST_286 = idx(t_790, 1); HEAD_287 = idx(t_790, 2); SL_288 = idx(t_790, 3); SR_289 = idx(t_790, 4); EL_290 = idx(t_790, 5); ER_291 = idx(t_790, 6); HL_292 = idx(t_790, 7); HR_293 = idx(t_790, 8); PL_294 = idx(t_790, 9); PR_295 = idx(t_790, 10); KL_296 = idx(t_790, 11); KR_297 = idx(t_790, 12); FL_298 = idx(t_790, 13); FR_299 = idx(t_790, 14); NOSE_300 = idx(t_790, 15);

total_302 = js_fn(w77, nullptr, 0);


rest_305 = js_fn(w80, nullptr, 0);
heart_306 = js_fn(w81, nullptr, 0);


BONES_309 = js_fn(w85, nullptr, 0);
APART_310 = js_fn(w86, nullptr, 0);
FIRM_311 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);



out_315 = js_fn(w106, nullptr, 0);
settle_316 = js_fn(w107, nullptr, 0);



set(js_global("window"), W[637], js_objlit(KT[211], Vs({ make_312, twin_318, still_319, place_304, at_308, sizes_301, total_302, frames_314, out_315, add_278, sub_279, dot_280, unit_282, len_281, mid_284, mix_276, cl_275, soft_277, cross_283, js_objlit(KT[210], Vs({ HIP_285, CHEST_286, HEAD_287, SL_288, SR_289, EL_290, ER_291, HL_292, HR_293, PL_294, PR_295, KL_296, KR_297, FL_298, FR_299, NOSE_300 }), 16) }), 20), &C[583]);

}
/* line, avatar-draw.js:12 */
static V b128(V p_906, V w_907, V c_908, V close_909) {
if (((js_len(p_906) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ idx(idx(p_906, 0), 0), idx(idx(p_906, 0), 1) }));
if (((js_len(p_906) == (float)(1)))) { (void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ js_add(idx(idx(p_906, 0), 0), 0.01f), idx(idx(p_906, 0), 1) })); }
{ int i_910 = 1; (void)i_910; for (; (((float)(i_910) < js_len(p_906))); i_910++) { (void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ idx(idx(p_906, i_910), 0), idx(idx(p_906, i_910), 1) })); } }
if (tru(close_909)) { (void)js_mcall(g_815, W[641], M_closePath, 0, nullptr); }
set(g_815, W[642], w_907, &C[584]);
set(g_815, W[643], c_908, &C[585]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr);
return UNDEF;
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b129(V p_911, V c_912, V round_913) {
if (round_913.t == T_UNDEF) round_913 = N((float)(0)); if (((js_len(p_911) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ idx(idx(p_911, 0), 0), idx(idx(p_911, 0), 1) }));
{ int i_914 = 1; (void)i_914; for (; (((float)(i_914) < js_len(p_911))); i_914++) { (void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ idx(idx(p_911, i_914), 0), idx(idx(p_911, i_914), 1) })); } }
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], c_912, &C[586]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
if (tru(round_913)) { set(g_815, W[642], round_913, &C[587]);
set(g_815, W[643], c_912, &C[588]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b130(V x_915, V y_916, V r_917, V c_918) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ x_915, y_916, N(mx((float)(0), num(r_917))), N((float)(0)), N(TAU_803) }));
set(g_815, W[645], c_918, &C[589]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b131(V x_919, V y_920, V a_921, V b_922, V turn_923, V c_924) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[648], M_ellipse, 7, Vs({ x_919, y_920, N(mx((float)(0), num(a_921))), N(mx((float)(0), num(b_922))), turn_923, N((float)(0)), N(TAU_803) }));
set(g_815, W[645], c_924, &C[590]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b141(V *E, V v_980) {
return js_arr(Vs({ N(((num(idx(v_980, 0)) * num(E[0])) - (num(idx(v_980, 1)) * num(E[1])))), N(((num(idx(v_980, 0)) * num(E[1])) + (num(idx(v_980, 1)) * num(E[0])))), idx(v_980, 2) }), 3);
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b127(V p_905) {
return js_arr(Vs({ js_add(ox_817, (num(idx(p_905, 0)) * num(S_816))), N((num(oy_818) - ((num(idx(p_905, 1)) - (num(idx(p_905, 2)) * 0.16f)) * num(S_816)))) }), 2);
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b142(V *E, float x_981, float y_982) {
x_981 *= (num(E[0]) * (((y_982 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_982) * y_982) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_982)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_982 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_981 * num(E[4])) + (y_982 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_981) * num(E[5])) + (y_982 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b143(V *E, float x_983, float y_984, float z_985) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_983) + (num(idx(E[1], 0)) * y_984)) + (num(idx(E[2], 0)) * z_985))), N((((num(idx(E[0], 1)) * x_983) + (num(idx(E[1], 1)) * y_984)) + (num(idx(E[2], 1)) * z_985))), N((((num(idx(E[0], 2)) * x_983) + (num(idx(E[1], 2)) * y_984)) + (num(idx(E[2], 2)) * z_985))) }), 3);
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b144(V *E, V x_986, V y_987, V z_988) {
V q_989 = js_call(E[0], 3, Vs({ x_986, y_987, z_988 })); (void)q_989;
V o_990 = js_call(E[1], 2, Vs({ idx(q_989, 0), idx(q_989, 1) })); (void)o_990;
(void)js_mcall(o_990, W[431], M_push, 1, Vs({ idx(q_989, 2) }));
return o_990;
return UNDEF;
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b140(V B_959) {
V F_960 = get(js_mcall(B_959, W[604], M_none, 0, nullptr), W[237], &C[591]); (void)F_960;
float up_961 = hyp(num(idx(get(F_960, W[581], &C[592]), 0)), num(idx(get(F_960, W[581], &C[593]), 1))); (void)up_961;
int s_962 = ((((num(idx(get(F_960, W[583], &C[594]), 2)) < (float)(0))) && ((up_961 < 0.35f))) ? (-1) : 1); (void)s_962;
float a_963 = (((up_961 > 0.35f)) ? atan2f(num(idx(get(F_960, W[581], &C[595]), 0)), num(idx(get(F_960, W[581], &C[596]), 1))) : atan2f(((-num(idx(get(F_960, W[427], &C[597]), 1))) * (float)(s_962)), (num(idx(get(F_960, W[427], &C[598]), 0)) * (float)(s_962)))); (void)a_963;
float ca_964 = cosf(a_963); (void)ca_964;
float sa_965 = sinf(a_963); (void)sa_965;
V turn_966 = js_fn(w141, Vs({ val(ca_964), val(sa_965) }), 2); (void)turn_966;
V r_967 = js_call(turn_966, 1, Vs({ get(F_960, W[427], &C[599]) })); (void)r_967;
V u_968 = js_call(turn_966, 1, Vs({ get(F_960, W[581], &C[600]) })); (void)u_968;
V f_969 = js_call(turn_966, 1, Vs({ get(F_960, W[583], &C[601]) })); (void)f_969;
V c_970 = b127(get(F_960, W[71], &C[602])); (void)c_970;
float K_971 = (num(S_816) * num(get(get(B_959, W[562], &C[603]), W[237], &C[604]))); (void)K_971;
V t_2060 = idx(TALL_814, js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_959, W[561], &C[605]), S(W[83]) }))); V W_972 = idx(t_2060, 0); (void)W_972; V T_973 = idx(t_2060, 1); (void)T_973; V J_974 = idx(t_2060, 2); (void)J_974;
V wide_975 = js_call(mix_800, 3, Vs({ N((float)(1)), W_972, N(fabsf(num(idx(r_967, 0)))) })); (void)wide_975;
V tall_976 = js_call(mix_800, 3, Vs({ N((float)(1)), T_973, N(mx((float)(0), num(idx(u_968, 1)))) })); (void)tall_976;
V put_977 = js_fn(w142, Vs({ wide_975, J_974, tall_976, c_970, val(ca_964), val(sa_965), val(K_971) }), 7); (void)put_977;
V see_978 = js_fn(w143, Vs({ r_967, u_968, f_969 }), 3); (void)see_978;
V pt_979 = js_fn(w144, Vs({ see_978, put_977 }), 2); (void)pt_979;
return js_objlit(KT[212], Vs({ N(a_963), r_967, u_968, f_969, c_970, N(K_971), put_977, see_978, pt_979, wide_975, get(B_959, W[562], &C[606]), B((num(idx(f_969, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b145(V H_991, V x_992, V y_993, float size_994, V fn_995, V z_996) {
V w_997 = ((eq(z_996, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_992)) * num(x_992))) - ((0.36f * num(y_993)) * num(y_993))))) : z_996); (void)w_997;
V n_998 = idx(js_mcall(H_991, W[652], M_none, 3, Vs({ N((num(x_992) * 0.85f)), N((num(y_993) * 0.5f)), N(0.75f) })), 2); (void)n_998;
if (((num(n_998) < 0.1f))) { return UNDEF; }
V c_999 = js_mcall(H_991, W[653], M_none, 3, Vs({ x_992, y_993, w_997 })); (void)c_999;
V sx_1000 = js_call(cl_801, 3, Vs({ N((num(idx(get(H_991, W[427], &C[607]), 0)) - ((0.45f * num(x_992)) * num(idx(get(H_991, W[583], &C[608]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1000;
V sy_1001 = js_call(cl_801, 3, Vs({ idx(get(H_991, W[581], &C[609]), 1), N(0.25f), N((float)(1)) })); (void)sy_1001;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(c_999, 0), idx(c_999, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ get(H_991, W[649], &C[610]) }));
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ N(((num(sx_1000) * size_994) * num(get(H_991, W[650], &C[611])))), N(((num(sy_1001) * size_994) * num(get(H_991, W[650], &C[612])))) }));
(void)js_call(fn_995, 0, nullptr);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b147(V *E, V q_1026) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ N((num(idx(q_1026, 0)) * 1.01f)), N((num(idx(q_1026, 1)) * 1.01f)) }));
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b148(V q_1028) {
float l_1029 = ({ auto t_2061 = hyp(num(idx(q_1028, 0)), num(idx(q_1028, 1))); tru(t_2061) ? t_2061 : (float)(1); }); (void)l_1029;
return js_arr(Vs({ N((num(idx(q_1028, 0)) / l_1029)), N((num(idx(q_1028, 1)) / l_1029)) }), 2);
return UNDEF;
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b149(V *E, float a_1030) {
a_1030 -= num(E[0]);
while (((a_1030 > PI_802))) { a_1030 -= TAU_803; }
while (((a_1030 <= (-PI_802)))) { a_1030 += TAU_803; }
return a_1030;
return 0;
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b150(V *E, V q_1031) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ N((num(idx(q_1031, 0)) * 1.01f)), N((num(idx(q_1031, 1)) * 1.01f)) }));
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b146(V H_1002, V height_1003, float fat_1004, V c_1005, V under_1006) {
int N_1007 = 48; (void)N_1007;
V p_1008 = js_arr(nullptr, 0); (void)p_1008;
int hid_1009 = 0; (void)hid_1009;
{ int i_1021 = 0; (void)i_1021; for (; ((i_1021 < N_1007)); i_1021++) { float a_1022 = (((float)(i_1021) / (float)(N_1007)) * TAU_803); (void)a_1022;
V y_1023 = js_call(height_1003, 1, Vs({ N((((a_1022 > PI_802)) ? (a_1022 - TAU_803) : a_1022)) })); (void)y_1023;
float k_1024 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1023) * num(y_1023))))); (void)k_1024;
V q_1025 = js_mcall(H_1002, W[652], M_none, 3, Vs({ N((sinf(a_1022) * k_1024)), y_1023, N((cosf(a_1022) * k_1024)) })); (void)q_1025;
if (((fabsf(num(y_1023)) > 0.985f))) { setidx(q_1025, 2, val((-1))); }
(void)js_mcall(p_1008, W[431], M_push, 1, Vs({ q_1025 }));
if (((fabsf(num(idx(q_1025, 2))) < 1e-9f))) { setidx(q_1025, 2, val(0)); }
if (((num(idx(q_1025, 2)) < (float)(0)))) { (void)hid_1009++; } } }
if ((((float)(hid_1009) == (float)(N_1007)))) { return UNDEF; }
if (!tru(hid_1009)) { return b129(js_mcall(p_1008, W[81], M_map, 1, Vs({ js_fn(w147, Vs({ H_1002 }), 1) })), c_1005, UNDEF); }
int i0_1010 = 0; (void)i0_1010;
while (!(((num(idx(idx(p_1008, (((i0_1010 + N_1007) - 1) % N_1007)), 2)) < (float)(0))) && ((num(idx(idx(p_1008, i0_1010), 2)) >= (float)(0))))) { (void)i0_1010++; }
V seen_1011 = js_arr(nullptr, 0); (void)seen_1011;
{ int i_1027 = 0; (void)i_1027; for (; (((i_1027 < N_1007)) && ((num(idx(idx(p_1008, ((i0_1010 + i_1027) % N_1007)), 2)) >= (float)(0)))); i_1027++) { (void)js_mcall(seen_1011, W[431], M_push, 1, Vs({ idx(p_1008, ((i0_1010 + i_1027) % N_1007)) })); } }
V rim_1012 = js_fn(w148, nullptr, 0); (void)rim_1012;
V A_1013 = js_call(rim_1012, 1, Vs({ idx(seen_1011, 0) })); (void)A_1013;
V Z_1014 = js_call(rim_1012, 1, Vs({ idx(seen_1011, (js_len(seen_1011) - (float)(1))) })); (void)Z_1014;
float way_1015 = (tru(under_1006) ? ((-PI_802) / (float)(2)) : (PI_802 / (float)(2))); (void)way_1015;
V a0_1016 = val(atan2f(num(idx(Z_1014, 1)), num(idx(Z_1014, 0)))); (void)a0_1016;
V a1_1017 = val(atan2f(num(idx(A_1013, 1)), num(idx(A_1013, 0)))); (void)a1_1017;
V norm_1018 = js_fn(w149, Vs({ val(way_1015) }), 1); (void)norm_1018;
a0_1016 = js_call(norm_1018, 1, Vs({ a0_1016 }));
a1_1017 = js_call(norm_1018, 1, Vs({ a1_1017 }));
V o_1019 = js_mcall(seen_1011, W[81], M_map, 1, Vs({ js_fn(w150, Vs({ H_1002 }), 1) })); (void)o_1019;
int n_1020 = 26; (void)n_1020;
{ int i_1032 = 0; (void)i_1032; for (; ((i_1032 <= n_1020)); i_1032++) { float t_1033 = ((float)(i_1032) / (float)(n_1020)); (void)t_1033;
V a_1034 = js_add(js_call(mix_800, 3, Vs({ a0_1016, a1_1017, N(t_1033) })), way_1015); (void)a_1034;
float k_1035 = (1.01f + ((fat_1004 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1033)), ((float)(5) * ((float)(1) - t_1033))))); (void)k_1035;
(void)js_mcall(o_1019, W[431], M_push, 1, Vs({ js_mcall(H_1002, W[651], M_none, 2, Vs({ N((cosf(num(a_1034)) * k_1035)), N((sinf(num(a_1034)) * k_1035)) })) })); } }
(void)b129(o_1019, c_1005, UNDEF);
return UNDEF;
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b152(V *E, V p_2062) {
V y_1042 = idx(p_2062, 0); (void)y_1042; V r_1043 = idx(p_2062, 1); (void)r_1043; return js_objlit(KT[213], Vs({ N((float)(0)), N((num(idx(get(E[0], W[581], &C[613]), 1)) * num(y_1042))), r_1043, N((num(r_1043) * fabsf(num(idx(get(E[0], W[581], &C[614]), 2))))) }), 4);
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b153(V __1044, V i_1045) {
return i_1045;
}
static V w153(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b153((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b154(V *E, V e_1046) {
V o_1047 = js_arr(nullptr, 0); (void)o_1047;
{ int i_1048 = 0; (void)i_1048; for (; ((i_1048 < 24)); i_1048++) { float a_1049 = (((float)(i_1048) / (float)(24)) * TAU_803); (void)a_1049;
(void)js_mcall(o_1047, W[431], M_push, 1, Vs({ js_mcall(E[0], W[651], M_none, 2, Vs({ js_add(get(e_1046, W[420], &C[616]), (cosf(a_1049) * num(get(e_1046, W[649], &C[617])))), N((mx((-0.4f), num(get(e_1046, W[430], &C[618]))) + (sinf(a_1049) * num(get(e_1046, W[421], &C[619]))))) })) })); } }
return o_1047;
return UNDEF;
}
static V w154(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b154(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b151(V H_1036, V list_1037, V c_1038) {
V E_1039 = js_mcall(list_1037, W[81], M_map, 1, Vs({ js_fn(w152, Vs({ H_1036 }), 1) })); (void)E_1039;
V order_1040 = js_mcall(E_1039, W[81], M_map, 1, Vs({ js_fn(w153, nullptr, 0) })); (void)order_1040;
if (((num(idx(get(H_1036, W[581], &C[615]), 2)) < (float)(0)))) { (void)js_mcall(order_1040, W[660], M_reverse, 0, nullptr); }
V el_1041 = js_fn(w154, Vs({ H_1036 }), 1); (void)el_1041;
{ int j_1050 = 0; (void)j_1050; for (; (((float)(j_1050) < js_len(order_1040))); j_1050++) { V e_1051 = idx(E_1039, idx(order_1040, j_1050)); (void)e_1051;
(void)b129(js_call(el_1041, 1, Vs({ e_1051 })), c_1038, N((float)(1)));
if (tru(j_1050)) { V d_1052 = idx(E_1039, idx(order_1040, (j_1050 - 1))); (void)d_1052;
(void)b129(js_arr(Vs({ js_mcall(H_1036, W[651], M_none, 2, Vs({ N((-num(get(d_1052, W[649], &C[620])))), get(d_1052, W[430], &C[621]) })), js_mcall(H_1036, W[651], M_none, 2, Vs({ get(d_1052, W[649], &C[622]), get(d_1052, W[430], &C[623]) })), js_mcall(H_1036, W[651], M_none, 2, Vs({ get(e_1051, W[649], &C[624]), get(e_1051, W[430], &C[625]) })), js_mcall(H_1036, W[651], M_none, 2, Vs({ N((-num(get(e_1051, W[649], &C[626])))), get(e_1051, W[430], &C[627]) })) }), 4), c_1038, N((float)(1))); } } }
return UNDEF;
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b164(float v_1082) {
return (((v_1082 < 0.5f)) ? js_call(mix_800, 3, Vs({ N(0.45f), N((float)(1)), N((v_1082 * (float)(2))) })) : js_call(mix_800, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1082 * (float)(2)) - (float)(1))) })));
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b165(float v_1083) {
return (((v_1083 < 0.5f)) ? js_call(mix_800, 3, Vs({ N(0.6f), N((float)(1)), N((v_1083 * (float)(2))) })) : js_call(mix_800, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1083 * (float)(2)) - (float)(1))) })));
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b167(V *E, V at_1097, V n_1098, float step_1099, float w_1100, V more_1101) {
return js_mcall(E[0], W[431], M_push, 1, Vs({ ({ V t_2063 = js_objlit(nullptr, nullptr, 0); js_put(t_2063, W[584], S(W[237])); js_put(t_2063, W[585], at_1097); js_put(t_2063, W[423], n_1098); js_put(t_2063, W[587], N((step_1099 * num(E[1])))); js_put(t_2063, W[588], N(2.4f)); js_put(t_2063, W[422], N((w_1100 * num(E[1])))); js_put(t_2063, W[405], S(W[85])); js_assign(t_2063, more_1101); t_2063; }) }));
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b168(V a_1102, V y_1103, float r_1104) {
if (y_1103.t == T_UNDEF) y_1103 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1102)) * r_1104)), y_1103, N((cosf(num(a_1102)) * r_1104)) }), 3);
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b166(V av_1084, V D_1085) {
V strings_1086 = js_arr(nullptr, 0); (void)strings_1086;
V h_1087 = idx(HAIR_837, js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[85]) }))); (void)h_1087;
V L_1088 = b164(num(get(get(av_1084, W[85], &C[628]), W[26], &C[629]))); (void)L_1088;
V W_1089 = b165(num(get(get(av_1084, W[85], &C[630]), W[23], &C[631]))); (void)W_1089;
V T_1090 = get(D_1085, W[237], &C[632]); (void)T_1090;
V lock_1091 = js_fn(w167, Vs({ strings_1086, T_1090 }), 2); (void)lock_1091;
V around_1092 = js_fn(w168, nullptr, 0); (void)around_1092;
if ((eq(get(h_1087, W[661], &C[633]), S(W[662])))) { { int i_1105 = 0; (void)i_1105; for (; ((i_1105 < 9)); i_1105++) { V a_1106 = js_call(mix_800, 3, Vs({ N(1.25f), N((TAU_803 - 1.25f)), N(((float)(i_1105) / (float)(8))) })); (void)a_1106;
(void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 2, Vs({ a_1106, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1088))), N((0.52f * num(W_1089))), js_objlit(KT[214], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1106)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1106)) * 0.25f)) }), 3), S(W[663]) }), 3) })); } } }
if ((eq(get(h_1087, W[661], &C[634]), S(W[665])))) { { int i_1107 = 0; (void)i_1107; for (; ((i_1107 < 9)); i_1107++) { V a_1108 = js_call(mix_800, 3, Vs({ N(1.3f), N((TAU_803 - 1.3f)), N(((float)(i_1107) / (float)(8))) })); (void)a_1108;
(void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 2, Vs({ a_1108, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1088))), N((0.46f * num(W_1089))), js_objlit(KT[215], Vs({ S(W[450]) }), 1) })); } } }
if ((eq(get(h_1087, W[661], &C[635]), S(W[666])))) { { int i_1109 = 0; (void)i_1109; for (; ((i_1109 < 6)); i_1109++) { V a_1110 = js_call(mix_800, 3, Vs({ N(2.1f), N((TAU_803 - 2.1f)), N(((float)(i_1109) / (float)(5))) })); (void)a_1110;
(void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 2, Vs({ a_1110, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1088))), N((0.46f * num(W_1089))), js_objlit(KT[215], Vs({ S(W[663]) }), 1) })); } } }
if ((eq(get(h_1087, W[661], &C[636]), S(W[667])))) { (void)js_call(lock_1091, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1088))), N((0.46f * num(W_1089))), js_objlit(KT[216], Vs({ S(W[668]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1087, W[661], &C[637]), S(W[37]))) || (eq(get(h_1087, W[661], &C[638]), S(W[669]))))) { bool wave_1111 = eq(get(h_1087, W[661], &C[639]), S(W[669])); (void)wave_1111;
{ int i_1112 = 0; (void)i_1112; for (; ((i_1112 < 7)); i_1112++) { V a_1113 = js_call(mix_800, 3, Vs({ N(1.75f), N((TAU_803 - 1.75f)), N(((float)(i_1112) / (float)(6))) })); (void)a_1113;
(void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 2, Vs({ a_1113, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1088))), N((0.56f * num(W_1089))), js_objlit(KT[215], Vs({ ((wave_1111) ? S(W[450]) : S(W[663])) }), 1) })); } }
{ V l_2064 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2064.t != T_OBJ || l_2064.o->kind != K_ARR) js_bad("for of"); else for (int i_2065 = 0; i_2065 < l_2064.o->n; i_2065++) { V m_1114 = l_2064.o->v[i_2065]; (void)m_1114; { (void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 3, Vs({ N((num(m_1114) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1088))), N((0.36f * num(W_1089))), js_objlit(KT[217], Vs({ ((wave_1111) ? S(W[450]) : S(W[663])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1087, W[661], &C[640]), S(W[668])))) { (void)js_call(lock_1091, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1088))), N((0.52f * num(W_1089))), js_objlit(KT[218], Vs({ S(W[668]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1087, W[661], &C[641]), S(W[670])))) { { V l_2067 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2067.t != T_OBJ || l_2067.o->kind != K_ARR) js_bad("for of"); else for (int i_2068 = 0; i_2068 < l_2067.o->n; i_2068++) { V m_1115 = l_2067.o->v[i_2068]; (void)m_1115; { (void)js_call(lock_1091, 5, Vs({ js_arr(Vs({ N((num(m_1115) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1088))), N((0.46f * num(W_1089))), js_objlit(KT[218], Vs({ S(W[668]), js_arr(Vs({ m_1115, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1087, W[661], &C[642]), S(W[671])))) { { V l_2070 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2070.t != T_OBJ || l_2070.o->kind != K_ARR) js_bad("for of"); else for (int i_2071 = 0; i_2071 < l_2070.o->n; i_2071++) { V m_1116 = l_2070.o->v[i_2071]; (void)m_1116; { (void)js_call(lock_1091, 5, Vs({ js_arr(Vs({ N((num(m_1116) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1088))), N((0.34f * num(W_1089))), js_objlit(KT[217], Vs({ S(W[671]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1087, W[661], &C[643]), S(W[672])))) { { int i_1117 = 0; (void)i_1117; for (; ((i_1117 < 13)); i_1117++) { V a_1118 = js_call(mix_800, 3, Vs({ N(1.62f), N((TAU_803 - 1.62f)), N(((float)(i_1117) / (float)(12))) })); (void)a_1118;
(void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 2, Vs({ a_1118, N((0.02f - (0.25f * (float)((i_1117 % 2))))) })), N((float)(4)), N((0.42f * num(L_1088))), N((0.2f * num(W_1089))), js_objlit(KT[215], Vs({ S(W[672]) }), 1) })); } }
{ V l_2073 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2073.t != T_OBJ || l_2073.o->kind != K_ARR) js_bad("for of"); else for (int i_2074 = 0; i_2074 < l_2073.o->n; i_2074++) { V m_1119 = l_2073.o->v[i_2074]; (void)m_1119; { { V l_2076 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2076.t != T_OBJ || l_2076.o->kind != K_ARR) js_bad("for of"); else for (int i_2077 = 0; i_2077 < l_2076.o->n; i_2077++) { V t_2078 = l_2076.o->v[i_2077]; V a_1120 = idx(t_2078, 0); (void)a_1120; V l_1121 = idx(t_2078, 1); (void)l_1121; { (void)js_call(lock_1091, 5, Vs({ js_call(around_1092, 3, Vs({ N((num(m_1119) * num(a_1120))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1121) * num(L_1088))), N((0.19f * num(W_1089))), js_objlit(KT[217], Vs({ S(W[672]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[107]) })), S(W[350])))) { { V l_2079 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2079.t != T_OBJ || l_2079.o->kind != K_ARR) js_bad("for of"); else for (int i_2080 = 0; i_2080 < l_2079.o->n; i_2080++) { V m_1122 = l_2079.o->v[i_2080]; (void)m_1122; { (void)js_mcall(strings_1086, W[431], M_push, 1, Vs({ js_objlit(KT[219], Vs({ S(W[333]), js_arr(Vs({ N((0.3f + (num(m_1122) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1085, W[556], &C[644])))) }), 3), N((float)(4)), N((0.36f * num(b165(num(get(get(av_1084, W[107], &C[645]), W[23], &C[646])))))), N(2.2f), N((0.36f * num(b165(num(get(get(av_1084, W[107], &C[647]), W[23], &C[648])))))), S(W[107]), S(W[673]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[107]) })), S(W[354])))) { { int i_1123 = 0; (void)i_1123; for (; ((i_1123 < 6)); i_1123++) { V x_1124 = js_call(mix_800, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1123) / (float)(5))) })); (void)x_1124;
(void)js_mcall(strings_1086, W[431], M_push, 1, Vs({ js_objlit(KT[220], Vs({ S(W[333]), js_arr(Vs({ N(((num(x_1124) * num(get(D_1085, W[552], &C[649]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1085, W[556], &C[650])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1085, W[550], &C[651]), get(D_1085, W[549], &C[652])))) * num(js_call(mix_800, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1084, W[107], &C[653]), W[23], &C[654]) }))))), N(3.2f), N(0.2f), S(W[107]), S(W[674]), N(0.05f), js_arr(Vs({ N((num(x_1124) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[116]) })), S(W[389])))) { (void)js_mcall(strings_1086, W[431], M_push, 1, Vs({ js_objlit(KT[221], Vs({ S(W[410]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[116]), S(W[675]) }), 9) })); }
if ((eq(js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[99]) })), S(W[305])))) { { V l_2082 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2082.t != T_OBJ || l_2082.o->kind != K_ARR) js_bad("for of"); else for (int i_2083 = 0; i_2083 < l_2082.o->n; i_2083++) { V m_1125 = l_2082.o->v[i_2083]; (void)m_1125; { (void)js_mcall(strings_1086, W[431], M_push, 1, Vs({ js_objlit(KT[219], Vs({ S(W[237]), js_arr(Vs({ N((num(m_1125) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[99]), S(W[675]), N((float)(1)) }), 9) })); } } } }
V pants_1093 = js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[109]) })); (void)pants_1093;
bool dress_1094 = eq(js_mcall(P_791, W[22], M_none, 2, Vs({ av_1084, S(W[104]) })), S(W[161])); (void)dress_1094;
bool skirt_1095 = js_retest("kirt|Kilt|Tutu", pants_1093); (void)skirt_1095;
V hem_1096 = NUL_(); (void)hem_1096;
if (((dress_1094) || (skirt_1095))) { V s_1126 = ((dress_1094) ? get(av_1084, W[104], &C[655]) : get(av_1084, W[109], &C[656])); (void)s_1126;
V l_1127 = ((dress_1094) ? js_call(mix_800, 3, Vs({ N(0.3f), N(0.62f), get(s_1126, W[23], &C[657]) })) : ((eq(pants_1093, S(W[369]))) ? js_call(mix_800, 3, Vs({ N(0.6f), N(0.95f), get(s_1126, W[26], &C[658]) })) : ((eq(pants_1093, S(W[374]))) ? js_call(mix_800, 3, Vs({ N(0.12f), N(0.3f), get(s_1126, W[26], &C[659]) })) : ((eq(pants_1093, S(W[373]))) ? js_call(mix_800, 3, Vs({ N(0.3f), N(0.6f), get(s_1126, W[26], &C[660]) })) : js_call(mix_800, 3, Vs({ N(0.22f), N(0.55f), get(s_1126, W[26], &C[661]) })))))); (void)l_1127;
hem_1096 = js_objlit(KT[222], Vs({ N(((num(idx(get(D_1085, W[555], &C[662]), 0)) * num(get(D_1085, W[556], &C[663]))) * 0.9f)), N((((num(idx(get(D_1085, W[555], &C[664]), 0)) * num(get(D_1085, W[556], &C[665]))) * ((dress_1094) ? 1.5f : (((eq(pants_1093, S(W[374]))) ? 1.9f : ((eq(pants_1093, S(W[373]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1126, W[23], &C[666])))))) + 0.15f)), N(((dress_1094) ? 0.55f : 0.4f)), N((num(l_1127) * num(get(D_1085, W[549], &C[667])))), ((dress_1094) ? S(W[104]) : S(W[109])) }), 5); }
return js_objlit(KT[205], Vs({ strings_1086, hem_1096 }), 2);
return UNDEF;
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b170(V *E, V j_1143) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1143))) + ((num(idx(E[1], j_1143)) - num(idx(E[2], j_1143))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1143))) - ((float)(5) * num(idx(E[0], j_1143)))) + ((float)(4) * num(idx(E[1], j_1143)))) - num(idx(E[4], j_1143))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1143))) - num(idx(E[2], j_1143))) - ((float)(3) * num(idx(E[1], j_1143)))), idx(E[4], j_1143))) * num(E[6]))));
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b120(V *E, V i_887) {
return N(js_parseint(js_mcall(E[0], W[676], M_slice, 2, Vs({ i_887, js_add(i_887, (float)(2)) })), (float)(16)));
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b119(V h_886) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[81], M_map, 1, Vs({ js_fn(w120, Vs({ h_886 }), 1) }));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b122(V *E, V v_893, V i_894) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_800, 3, Vs({ v_893, idx(E[0], i_894), E[1] }))))), W[678], M_toString, 1, Vs({ N((float)(16)) })), W[679], M_padStart, 2, Vs({ N((float)(2)), S(W[680]) }));
}
static V w122(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b122(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b121(V a_888, V b_889, V k_890) {
return js_tint(val(a_888), val(b_889), val(k_890));
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b123(V h_895) {
return num(js_lum(val(h_895)));
}
static V w123(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b123((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b124(V h_899, V k_900) {
if (k_900.t == T_UNDEF) k_900 = N(0.14f); return b121(h_899, (((b123(h_899) < 0.16f)) ? S(W[681]) : S(W[682])), k_900);
}
static V w124(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b124((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b169(V s_1128, V c_1129) {
V p_1130 = js_mcall(get(s_1128, W[445], &C[668]), W[81], M_map, 1, Vs({ at_819 })); (void)p_1130;
float n_1131 = js_len(p_1130); (void)n_1131;
float w_1132 = (num(get(s_1128, W[422], &C[669])) * num(S_816)); (void)w_1132;
if (((n_1131 < (float)(2)))) { return UNDEF; }
V q_1133 = js_arr(nullptr, 0); (void)q_1133;
{ int i_1134 = 0; (void)i_1134; for (; (((float)(i_1134) < (n_1131 - (float)(1)))); i_1134++) { V a_1135 = idx(p_1130, mx((float)(0), (float)((i_1134 - 1)))); (void)a_1135;
V b_1136 = idx(p_1130, i_1134); (void)b_1136;
V d_1137 = idx(p_1130, (i_1134 + 1)); (void)d_1137;
V e_1138 = idx(p_1130, mn((n_1131 - (float)(1)), (float)((i_1134 + 2)))); (void)e_1138;
{ int k_1139 = 0; (void)k_1139; for (; ((k_1139 < 4)); k_1139++) { float t_1140 = ((float)(k_1139) / (float)(4)); (void)t_1140;
float u_1141 = (t_1140 * t_1140); (void)u_1141;
float v_1142 = (u_1141 * t_1140); (void)v_1142;
(void)js_mcall(q_1133, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w170, Vs({ b_1136, d_1137, a_1135, val(t_1140), e_1138, val(u_1141), val(v_1142) }), 7) })) })); } } } }
(void)js_mcall(q_1133, W[431], M_push, 1, Vs({ idx(p_1130, (n_1131 - (float)(1))) }));
if ((eq(get(s_1128, W[664], &C[670]), S(W[450])))) { { int i_1144 = 1; (void)i_1144; for (; (((float)(i_1144) < js_len(q_1133))); i_1144++) { V d_1145 = js_arr(Vs({ N((num(idx(idx(q_1133, i_1144), 0)) - num(idx(idx(q_1133, (i_1144 - 1)), 0)))), N((num(idx(idx(q_1133, i_1144), 1)) - num(idx(idx(q_1133, (i_1144 - 1)), 1)))) }), 2); (void)d_1145;
float l_1146 = ({ auto t_2085 = ({ V t_2086 = ({ V t_2087 = js_arr(nullptr, 0); js_push_all(t_2087, d_1145); t_2087; }); js_hypot(t_2086.o->n, t_2086.o->v); }); tru(t_2085) ? t_2085 : (float)(1); }); (void)l_1146;
float k_1147 = ((sinf(((float)(i_1144) * 1.05f)) * w_1132) * 0.3f); (void)k_1147;
setidx(q_1133, i_1144, js_arr(Vs({ N((num(idx(idx(q_1133, i_1144), 0)) - ((num(idx(d_1145, 1)) / l_1146) * k_1147))), js_add(idx(idx(q_1133, i_1144), 1), ((num(idx(d_1145, 0)) / l_1146) * k_1147)) }), 2)); } } }
if ((eq(get(s_1128, W[664], &C[671]), S(W[668])))) { { int i_1148 = 1; (void)i_1148; for (; (((float)(i_1148) < js_len(q_1133))); i_1148++) { (void)b128(js_arr(Vs({ idx(q_1133, (i_1148 - 1)), idx(q_1133, i_1148) }), 2), N(((w_1132 * (0.55f + (0.9f * sinf((PI_802 * mn((float)(1), ((((float)(i_1148) / js_len(q_1133)) * 0.78f) + 0.12f))))))) * ((((float)(i_1148) > (js_len(q_1133) - (float)(5)))) ? 0.72f : (float)(1)))), c_1129, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1128, W[664], &C[672]), S(W[671])))) { { int i_1149 = 0; (void)i_1149; for (; (((float)(i_1149) < js_len(q_1133))); ({ auto t_2088 = (i_1149 + 2); i_1149 = t_2088; t_2088; })) { (void)b130(idx(idx(q_1133, i_1149), 0), idx(idx(q_1133, i_1149), 1), N((w_1132 * 0.56f)), (tru((i_1149 % 4)) ? c_1129 : b124(c_1129, N(0.12f)))); } }
(void)b130(idx(idx(p_1130, (n_1131 - (float)(1))), 0), idx(idx(p_1130, (n_1131 - (float)(1))), 1), N((w_1132 * 0.36f)), b124(c_1129, N(0.3f)));
return UNDEF; }
(void)b128(q_1133, N(w_1132), c_1129, UNDEF);
return UNDEF;
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b172(V *E, V j_1163) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1163))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1163)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1163))));
}
static V w172(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b172(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b173(V *E, V j_1167) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1167))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1167)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1167))));
}
static V w173(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b173(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b171(V tips_1150, V base_1151, float bend_1152) {
V o_1153 = js_arr(nullptr, 0); (void)o_1153;
{ int i_1154 = 0; (void)i_1154; for (; (((float)(i_1154) < js_len(tips_1150))); i_1154++) { V t_1155 = idx(tips_1150, i_1154); (void)t_1155;
V a_1156 = idx(base_1151, i_1154); (void)a_1156;
V b_1157 = idx(base_1151, (i_1154 + 1)); (void)b_1157;
V m_1158 = js_arr(Vs({ N(((num(js_add(idx(a_1156, 0), idx(t_1155, 0))) / (float)(2)) + ((bend_1152 * (num(idx(t_1155, 1)) - num(idx(a_1156, 1)))) * 0.25f))), N(((num(js_add(idx(a_1156, 1), idx(t_1155, 1))) / (float)(2)) - ((bend_1152 * (num(idx(t_1155, 0)) - num(idx(a_1156, 0)))) * 0.25f))) }), 2); (void)m_1158;
V n_1159 = js_arr(Vs({ N(((num(js_add(idx(b_1157, 0), idx(t_1155, 0))) / (float)(2)) + ((bend_1152 * (num(idx(t_1155, 1)) - num(idx(b_1157, 1)))) * 0.3f))), N(((num(js_add(idx(b_1157, 1), idx(t_1155, 1))) / (float)(2)) - ((bend_1152 * (num(idx(t_1155, 0)) - num(idx(b_1157, 0)))) * 0.3f))) }), 2); (void)n_1159;
{ int k_1160 = 0; (void)k_1160; for (; ((k_1160 <= 6)); k_1160++) { float s_1161 = ((float)(k_1160) / (float)(6)); (void)s_1161;
float u_1162 = ((float)(1) - s_1161); (void)u_1162;
(void)js_mcall(o_1153, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w172, Vs({ val(u_1162), a_1156, val(s_1161), m_1158, t_1155 }), 5) })) })); } }
{ int k_1164 = 1; (void)k_1164; for (; ((k_1164 <= 6)); k_1164++) { float s_1165 = ((float)(k_1164) / (float)(6)); (void)s_1165;
float u_1166 = ((float)(1) - s_1165); (void)u_1166;
(void)js_mcall(o_1153, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w173, Vs({ val(u_1166), t_1155, val(s_1165), n_1159, b_1157 }), 5) })) })); } } } }
return o_1153;
return UNDEF;
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b175(V *E, V v_1180) {
return ((tru(E[0])) ? N(mn(num(v_1180), 0.5f)) : v_1180);
}
static V w175(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b175(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b176(V *E, V t_1235) {
return js_arr(Vs({ N((num(idx(t_1235, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_1235, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w176(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b176(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b177(V *E, V t_1236) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ N(((num(idx(t_1236, 0)) * num(E[1])) / 1.1f)), idx(t_1236, 1) }));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b178(V *E, V t_1239, V i_1240) {
V b_1241 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_844, i_1240), 0), idx(idx(BASE_844, js_add(i_1240, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_844, i_1240), 1), idx(idx(BASE_844, js_add(i_1240, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_1241;
return js_arr(Vs({ js_add(idx(b_1241, 0), ((num(idx(t_1239, 0)) - num(idx(b_1241, 0))) * num(E[0]))), js_add(idx(b_1241, 1), ((num(idx(t_1239, 1)) - num(idx(b_1241, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b179(V *E, V t_1242) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ N((((num(idx(t_1242, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_1242, 1)) * num(E[2])) / 1.02f)) }));
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b180(V *E, V t_1243, V i_1244) {
return js_arr(Vs({ idx(t_1243, 0), js_call(mix_800, 3, Vs({ idx(idx(FRONT_846, i_1244), 1), idx(t_1243, 1), js_call(cl_801, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b181(V *E, V t_1245) {
V q_1246 = js_mcall(E[0], W[652], M_none, 3, Vs({ idx(t_1245, 0), idx(t_1245, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_1245, 0)) * num(idx(t_1245, 0)))) - (num(idx(t_1245, 1)) * num(idx(t_1245, 1))))))) })); (void)q_1246;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1246, 0), idx(q_1246, 1) }));
return UNDEF;
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b182(V *E, V t_1249) {
V q_1250 = js_mcall(E[0], W[652], M_none, 3, Vs({ idx(t_1249, 0), idx(t_1249, 1), idx(t_1249, 2) })); (void)q_1250;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1250, 0), idx(q_1250, 1) }));
return UNDEF;
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b156(V a_1066, V b_1067) {
return js_arr(Vs({ N((num(js_add(idx(a_1066, 0), idx(b_1067, 0))) / (float)(2))), N((num(js_add(idx(a_1066, 1), idx(b_1067, 1))) / (float)(2))) }), 2);
}
static V w156(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b156((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b155(V p_1053, float n_1054) {
V o_1055 = js_arr(nullptr, 0); (void)o_1055;
float N_1056 = js_len(p_1053); (void)N_1056;
{ int i_1057 = 0; (void)i_1057; for (; (((float)(i_1057) < N_1056)); i_1057++) { V a_1058 = idx(p_1053, fmodf((((float)(i_1057) + N_1056) - (float)(1)), N_1056)); (void)a_1058;
V b_1059 = idx(p_1053, i_1057); (void)b_1059;
V c_1060 = idx(p_1053, fmodf((float)((i_1057 + 1)), N_1056)); (void)c_1060;
V m_1061 = b156(a_1058, b_1059); (void)m_1061;
V e_1062 = b156(b_1059, c_1060); (void)e_1062;
{ int k_1063 = 0; (void)k_1063; for (; (((float)(k_1063) < n_1054)); k_1063++) { float t_1064 = ((float)(k_1063) / n_1054); (void)t_1064;
float u_1065 = ((float)(1) - t_1064); (void)u_1065;
(void)js_mcall(o_1055, W[431], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1065 * u_1065) * num(idx(m_1061, 0))) + ((((float)(2) * u_1065) * t_1064) * num(idx(b_1059, 0)))) + ((t_1064 * t_1064) * num(idx(e_1062, 0))))), N(((((u_1065 * u_1065) * num(idx(m_1061, 1))) + ((((float)(2) * u_1065) * t_1064) * num(idx(b_1059, 1)))) + ((t_1064 * t_1064) * num(idx(e_1062, 1))))) }), 2) })); } } } }
return o_1055;
return UNDEF;
}
static V w155(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b155((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b174(V B_1168, V H_1169, V back_1170) {
V h_1171 = idx(HAIR_837, js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1168, W[561], &C[673]), S(W[85]) }))); (void)h_1171;
V c_1172 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1168, W[561], &C[674]), S(W[85]) })); (void)c_1172;
V hat_1173 = idx(HATS_838, js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1168, W[561], &C[675]), S(W[103]) }))); (void)hat_1173;
V L_1174 = b164(num(get(get(get(B_1168, W[561], &C[676]), W[85], &C[677]), W[26], &C[678]))); (void)L_1174;
V W_1175 = b165(num(get(get(get(B_1168, W[561], &C[679]), W[85], &C[680]), W[23], &C[681]))); (void)W_1175;
bool low_1176 = eq(hat_1173, N((float)(1))); (void)low_1176;
float fat_1177 = ((float)(1) + ((num(({ auto t_2090 = get(h_1171, W[683], &C[682]); tru(t_2090) ? t_2090 : N((float)(1)); })) - (float)(1)) * num(W_1175))); (void)fat_1177;
V F_1178 = js_fn(w175, Vs({ val(low_1176) }), 1); (void)F_1178;
bool front_1179 = (num(idx(get(H_1169, W[583], &C[683]), 2)) >= (float)(0)); (void)front_1179;
if (tru(get(h_1171, W[684], &C[684]))) { float R_1181 = ((1.18f + (0.42f * num(L_1174))) * ((low_1176) ? 0.92f : (float)(1))); (void)R_1181;
V q_1182 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((float)(0)), N(((low_1176) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_1182;
V o_1183 = js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(q_1182, 0), idx(q_1182, 1) })); (void)o_1183;
if ((eq(back_1170, B(front_1179)))) { (void)b130(idx(o_1183, 0), idx(o_1183, 1), N(((R_1181 * (0.8f + (0.2f * num(W_1175)))) * num(get(H_1169, W[650], &C[685])))), c_1172); } }
{ V l_2091 = ({ auto t_2094 = get(h_1171, W[685], &C[686]); tru(t_2094) ? t_2094 : js_arr(nullptr, 0); }); if (l_2091.t != T_OBJ || l_2091.o->kind != K_ARR) js_bad("for of"); else for (int i_2092 = 0; i_2092 < l_2091.o->n; i_2092++) { V t_2093 = l_2091.o->v[i_2092]; V x_1184 = idx(t_2093, 0); (void)x_1184; V y_1185 = idx(t_2093, 1); (void)y_1185; V z_1186 = idx(t_2093, 2); (void)z_1186; V r_1187 = idx(t_2093, 3); (void)r_1187; { if (((low_1176) && ((num(y_1185) > 0.5f)))) { continue; }
float k_1188 = (num(r_1187) * num(W_1175)); (void)k_1188;
V q_1189 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((num(x_1184) * ((float)(1) + (0.25f * (num(W_1175) - (float)(1)))))), js_add(y_1185, ((num(W_1175) - (float)(1)) * 0.3f)), z_1186 })); (void)q_1189;
V o_1190 = js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(q_1189, 0), idx(q_1189, 1) })); (void)o_1190;
if ((eq(B((num(idx(q_1189, 2)) < (float)(0))), back_1170))) { (void)b130(idx(o_1190, 0), idx(o_1190, 1), N((k_1188 * num(get(H_1169, W[650], &C[687])))), b124(c_1172, N(0.06f))); } } } }
if (tru(get(h_1171, W[686], &C[688]))) { float R_1191 = (0.27f * num(W_1175)); (void)R_1191;
float far_1192 = ((float)(1) + (0.1f * num(L_1174))); (void)far_1192;
{ int k_1193 = 0; (void)k_1193; for (; ((k_1193 < 3)); k_1193++) { V y_1194 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_1193); (void)y_1194;
V n_1195 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_1193); (void)n_1195;
if (((low_1176) && tru(k_1193))) { break; }
{ int i_1196 = 0; (void)i_1196; for (; (((float)(i_1196) < num(n_1195))); i_1196++) { float a_1197 = ((((float)(i_1196) / num(n_1195)) * TAU_803) + ((float)(k_1193) * 0.3f)); (void)a_1197;
float r_1198 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_1194) * num(y_1194))))) * far_1192) + ((((float)(k_1193) == (float)(1))) ? 0.1f : (float)(0))); (void)r_1198;
float lower_1199 = ((((fabsf((((a_1197 > PI_802)) ? (a_1197 - TAU_803) : a_1197)) > 1.2f)) && (((float)(k_1193) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_1199;
V q_1200 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((sinf(a_1197) * (r_1198 + (lower_1199 * 0.4f)))), N(((num(y_1194) - lower_1199) + ((((float)(k_1193) == (float)(2))) ? (0.12f * num(L_1174)) : (float)(0)))), N((cosf(a_1197) * (r_1198 + (lower_1199 * 0.4f)))) })); (void)q_1200;
if ((eq(B((num(idx(q_1200, 2)) < (float)(0))), back_1170))) { V o_1201 = js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(q_1200, 0), idx(q_1200, 1) })); (void)o_1201;
(void)b130(idx(o_1201, 0), idx(o_1201, 1), N((((R_1191 * ((((float)(k_1193) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_800, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_1168, W[561], &C[689]), W[85], &C[690]), W[26], &C[691]) })))) * num(get(H_1169, W[650], &C[692])))), c_1172); } } } } } }
if ((tru(get(h_1171, W[687], &C[693])) && !(low_1176))) { float d_1202 = ((num(L_1174) * 0.5f) * (0.7f + (0.3f * num(W_1175)))); (void)d_1202;
{ V l_2095 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2095.t != T_OBJ || l_2095.o->kind != K_ARR) js_bad("for of"); else for (int i_2096 = 0; i_2096 < l_2095.o->n; i_2096++) { V t_2097 = l_2095.o->v[i_2096]; V y_1203 = idx(t_2097, 0); (void)y_1203; V n_1204 = idx(t_2097, 1); (void)n_1204; { { int i_1205 = 0; (void)i_1205; for (; (((float)(i_1205) < num(n_1204))); i_1205++) { V a_1206 = js_add((((float)(i_1205) / num(n_1204)) * TAU_803), y_1203); (void)a_1206;
float k_1207 = sqrtf(((float)(1) - (num(y_1203) * num(y_1203)))); (void)k_1207;
float ff_1208 = (cosf(num(a_1206)) * k_1207); (void)ff_1208;
V q_1209 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((sinf(num(a_1206)) * k_1207)), y_1203, N(ff_1208) })); (void)q_1209;
if (((!eq(B((num(idx(q_1209, 2)) < (float)(0))), back_1170)) || (((num(y_1203) < 0.5f)) && ((ff_1208 > 0.3f))))) { continue; }
float t_1210 = ((float)(1) + d_1202); (void)t_1210;
V tip_1211 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N(((sinf(num(a_1206)) * k_1207) * t_1210)), N(((num(y_1203) * t_1210) + (0.1f * d_1202))), N((ff_1208 * t_1210)) })); (void)tip_1211;
V p_1212 = js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(tip_1211, 0), idx(tip_1211, 1) })); (void)p_1212;
V m_1213 = js_mcall(H_1169, W[651], M_none, 2, Vs({ N((num(idx(q_1209, 0)) * 0.96f)), N((num(idx(q_1209, 1)) * 0.96f)) })); (void)m_1213;
V v_1214 = js_arr(Vs({ N((num(idx(p_1212, 0)) - num(idx(m_1213, 0)))), N((num(idx(p_1212, 1)) - num(idx(m_1213, 1)))) }), 2); (void)v_1214;
float l_1215 = ({ auto t_2098 = ({ V t_2099 = ({ V t_2100 = js_arr(nullptr, 0); js_push_all(t_2100, v_1214); t_2100; }); js_hypot(t_2099.o->n, t_2099.o->v); }); tru(t_2098) ? t_2098 : (float)(1); }); (void)l_1215;
float w_1216 = ((0.24f * num(W_1175)) * num(get(H_1169, W[650], &C[694]))); (void)w_1216;
V e_1217 = js_arr(Vs({ N((((-num(idx(v_1214, 1))) / l_1215) * w_1216)), N(((num(idx(v_1214, 0)) / l_1215) * w_1216)) }), 2); (void)e_1217;
(void)b129(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_1213, 0), idx(e_1217, 0)), js_add(idx(m_1213, 1), idx(e_1217, 1)) }), 2), p_1212, js_arr(Vs({ N((num(idx(m_1213, 0)) - num(idx(e_1217, 0)))), N((num(idx(m_1213, 1)) - num(idx(e_1217, 1)))) }), 2) }), 3), c_1172, N((0.06f * num(get(H_1169, W[650], &C[695]))))); } } } } } }
if ((tru(get(h_1171, W[688], &C[696])) && !(low_1176))) { V o_1218 = js_arr(nullptr, 0); (void)o_1218;
{ int i_1219 = 0; (void)i_1219; for (; ((i_1219 <= 10)); i_1219++) { V a_1220 = js_call(mix_800, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_1219) / (float)(10))) })); (void)a_1220;
float y_1221 = cosf(num(a_1220)); (void)y_1221;
float z_1222 = (-sinf(num(a_1220))); (void)z_1222;
float t_1223 = ((float)(1) + ((0.55f * num(L_1174)) * (0.75f + (0.25f * (float)((i_1219 % 2)))))); (void)t_1223;
V q_1224 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((float)(0)), N((y_1221 * 0.97f)), N((z_1222 * 0.97f)) })); (void)q_1224;
V s_1225 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((float)(0)), N((y_1221 * t_1223)), N((z_1222 * t_1223)) })); (void)s_1225;
(void)js_mcall(o_1218, W[431], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(q_1224, 0), idx(q_1224, 1) })), js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(s_1225, 0), idx(s_1225, 1) })), idx(q_1224, 2) }), 3) })); } }
{ int i_1226 = 0; (void)i_1226; for (; (((float)(i_1226) < js_len(o_1218))); i_1226++) { if ((eq(B((num(idx(idx(o_1218, i_1226), 2)) < (float)(0))), back_1170))) { (void)b128(js_arr(Vs({ idx(idx(o_1218, i_1226), 0), idx(idx(o_1218, i_1226), 1) }), 2), N(((0.27f * num(W_1175)) * num(get(H_1169, W[650], &C[697])))), c_1172, UNDEF); } } }
if (!tru(back_1170)) { { int i_1227 = 1; (void)i_1227; for (; (((float)(i_1227) < js_len(o_1218))); i_1227++) { if ((((num(idx(idx(o_1218, i_1227), 2)) >= (-0.1f))) && ((num(idx(idx(o_1218, (i_1227 - 1)), 2)) >= (-0.1f))))) { (void)b128(js_arr(Vs({ idx(idx(o_1218, (i_1227 - 1)), 0), idx(idx(o_1218, i_1227), 0) }), 2), N(((0.3f * num(W_1175)) * num(get(H_1169, W[650], &C[698])))), c_1172, UNDEF); } } } } }
if (tru(back_1170)) { return UNDEF; }
if ((tru(get(h_1171, W[689], &C[699])) && (!eq(get(h_1171, W[689], &C[700]), S(W[690]))))) { (void)b146(H_1169, idx(LINE_836, get(h_1171, W[689], &C[701])), fat_1177, (tru(get(h_1171, W[691], &C[702])) ? b121(({ auto t_2101 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1168, W[561], &C[703]), S(W[73]) })); tru(t_2101) ? c_1172 : t_2101; }), idx(get(get(P_791, W[402], &C[704]), W[223], &C[705]), get(get(get(B_1168, W[561], &C[706]), W[73], &C[707]), W[71], &C[708])), N(0.35f)) : c_1172), UNDEF); }
if (tru(get(h_1171, W[692], &C[709]))) { (void)b146(H_1169, get(LINE_836, W[693], &C[710]), 1.015f, b121(c_1172, idx(get(get(P_791, W[402], &C[711]), W[223], &C[712]), get(get(get(B_1168, W[561], &C[713]), W[73], &C[714]), W[71], &C[715])), N(0.55f)), UNDEF);
(void)b146(H_1169, get(LINE_836, W[591], &C[716]), fat_1177, c_1172, UNDEF); }
if (tru(get(h_1171, W[694], &C[717]))) { { int k_1228 = (-4); (void)k_1228; for (; ((k_1228 <= 4)); k_1228++) { V o_1229 = js_arr(nullptr, 0); (void)o_1229;
{ int i_1230 = 0; (void)i_1230; for (; ((i_1230 <= 10)); i_1230++) { V a_1231 = js_call(mix_800, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_1230) / (float)(10))) })); (void)a_1231;
float x_1232 = ((float)(k_1228) * 0.2f); (void)x_1232;
float e_1233 = sqrtf(mx((float)(0), ((float)(1) - (x_1232 * x_1232)))); (void)e_1233;
V q_1234 = js_mcall(H_1169, W[652], M_none, 3, Vs({ N((x_1232 * 1.02f)), N(((cosf(num(a_1231)) * e_1233) * 1.03f)), N(((sinf(num(a_1231)) * e_1233) * 1.03f)) })); (void)q_1234;
if (((num(idx(q_1234, 2)) > (float)(0)))) { (void)js_mcall(o_1229, W[431], M_push, 1, Vs({ js_mcall(H_1169, W[651], M_none, 2, Vs({ idx(q_1234, 0), idx(q_1234, 1) })) })); } } }
(void)b128(o_1229, N(((0.05f * num(W_1175)) * num(get(H_1169, W[650], &C[718])))), b121(c_1172, idx(get(get(P_791, W[402], &C[719]), W[223], &C[720]), get(get(get(B_1168, W[561], &C[721]), W[73], &C[722]), W[71], &C[723])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_1171, W[695], &C[724])) && !(low_1176))) { (void)b129(js_mcall(b171(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[81], M_map, 1, Vs({ js_fn(w176, Vs({ L_1174 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[81], M_map, 1, Vs({ js_fn(w177, Vs({ H_1169, val(fat_1177) }), 2) })), c_1172, UNDEF); }
if (tru(get(h_1171, W[696], &C[725]))) { int m_1237 = (tru(get(H_1169, W[654], &C[726])) ? (-1) : 1); (void)m_1237;
if (!(low_1176)) { V T_1238 = js_mcall(TIPS_845, W[81], M_map, 1, Vs({ js_fn(w178, Vs({ L_1174 }), 1) })); (void)T_1238;
(void)b129(js_mcall(js_mcall(b171(T_1238, BASE_844, (float)((-1))), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[81], M_map, 1, Vs({ js_fn(w179, Vs({ H_1169, val(m_1237), val(fat_1177) }), 3) })), c_1172, UNDEF); }
if (((num(idx(get(H_1169, W[583], &C[727]), 2)) > 0.1f))) { (void)b129(js_mcall(js_mcall(b171(js_mcall(DROP_847, W[81], M_map, 1, Vs({ js_fn(w180, Vs({ L_1174 }), 1) })), FRONT_846, (-0.6f)), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[81], M_map, 1, Vs({ js_fn(w181, Vs({ H_1169 }), 1) })), c_1172, UNDEF); } }
if (((tru(get(h_1171, W[697], &C[728])) && !(low_1176)) && ((num(idx(get(H_1169, W[583], &C[729]), 2)) > (-0.4f))))) { float k_1247 = (num(L_1174) * 0.9f); (void)k_1247;
V o_1248 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_1247))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_1247))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_1247))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[81], M_map, 1, Vs({ js_fn(w182, Vs({ H_1169 }), 1) })); (void)o_1248;
(void)b129(b155(o_1248, (float)(4)), c_1172, UNDEF); }
return UNDEF;
}
static V w174(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b174((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b185(V c_1256, V w_1257, V p_2102) {
V p_1258 = p_2102; (void)p_1258; (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ idx(p_1258, 0), idx(p_1258, 1) }));
if (((js_len(p_1258) == (float)(6)))) { (void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ idx(p_1258, 2), idx(p_1258, 3), idx(p_1258, 4), idx(p_1258, 5) })); } else { if (((js_len(p_1258) == (float)(8)))) { (void)({ V t_2103 = g_815; V t_2104 = ({ V t_2105 = js_arr(nullptr, 0); js_push_all(t_2105, js_mcall(p_1258, W[676], M_slice, 1, Vs({ N((float)(2)) }))); t_2105; }); js_mcall(t_2103, W[699], M_bezierCurveTo, t_2104.o->n, t_2104.o->v); }); } else { { int i_1259 = 2; (void)i_1259; for (; (((float)(i_1259) < js_len(p_1258))); ({ auto t_2106 = (i_1259 + 2); i_1259 = t_2106; t_2106; })) { (void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ idx(p_1258, i_1259), idx(p_1258, (i_1259 + 1)) })); } } } }
set(g_815, W[642], w_1257, &C[730]);
set(g_815, W[643], c_1256, &C[731]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr);
return UNDEF;
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b187(float r_1265) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)(0)), N((r_1265 * 0.9f)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N(((-r_1265) * 1.5f)), N(((-r_1265) * 0.1f)), N(((-r_1265) * 0.8f)), N(((-r_1265) * 1.15f)), N((float)(0)), N(((-r_1265) * 0.42f)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N((r_1265 * 0.8f)), N(((-r_1265) * 1.15f)), N((r_1265 * 1.5f)), N(((-r_1265) * 0.1f)), N((float)(0)), N((r_1265 * 0.9f)) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
return UNDEF;
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b125(V h_901) {
return (((b123(h_901) < 0.45f)) ? PALE_807 : DARK_805);
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b186(float r_1260, float k_1261) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
{ int i_1262 = 0; (void)i_1262; for (; ((i_1262 < 10)); i_1262++) { float a_1263 = ((((float)(i_1262) / (float)(10)) * TAU_803) - (PI_802 / (float)(2))); (void)a_1263;
float q_1264 = (tru((i_1262 % 2)) ? (r_1260 * k_1261) : r_1260); (void)q_1264;
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((cosf(a_1263) * q_1264)), N((sinf(a_1263) * q_1264)) })); } }
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
return UNDEF;
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b188(V kind_1266, V m_1267, V c_1268, V skin_1269, float shut_1270, V look_1271) {
V lid_1272 = b124(skin_1269, N(0.5f)); (void)lid_1272;
V ink_1273 = (((b123(skin_1269) < 0.3f)) ? PALE_807 : DARK_805); (void)ink_1273;
if ((eq(kind_1266, S(W[247])))) { if (((num(m_1267) > (float)(0)))) { shut_1270 = (float)(1); }
kind_1266 = S(W[84]); }
if ((eq(kind_1266, S(W[245])))) { (void)b185(ink_1273, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_1270 > 0.75f))) { (void)b185(ink_1273, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_1270 * 0.9f))) }));
V x_1274 = val((num(idx(look_1271, 0)) * 0.28f)); (void)x_1274; V y_1275 = val((num(idx(look_1271, 1)) * 0.28f)); (void)y_1275;
if ((eq(kind_1266, S(W[88])))) { if (((fabsf((b123(c_1268) - b123(skin_1269))) < 0.22f))) { (void)b130(N((float)(0)), N((float)(0)), N(1.16f), (((b123(c_1268) < 0.5f)) ? PALE_807 : DARK_805)); }
(void)b130(N((float)(0)), N((float)(0)), N((float)(1)), c_1268);
(void)b130(x_1274, y_1275, N(0.44f), (((b123(c_1268) < 0.6f)) ? PALE_807 : DARK_805)); } else { if ((eq(kind_1266, S(W[244])))) { if (((fabsf((b123(c_1268) - b123(skin_1269))) < 0.15f))) { (void)b130(N((float)(0)), N((float)(0)), N(0.72f), PALE_807); }
(void)b130(x_1274, y_1275, N(0.55f), c_1268); } else { if ((eq(kind_1266, S(W[248])))) { (void)b187(1.25f);
set(g_815, W[645], c_1268, &C[732]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } else { if ((eq(kind_1266, S(W[249])))) { (void)b130(N((float)(0)), N((float)(0)), N((float)(1)), PALE_807);
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
{ int i_1276 = 0; (void)i_1276; for (; ((i_1276 <= 40)); i_1276++) { float a_1277 = ((((float)(i_1276) / (float)(40)) * 4.6f) * PI_802); (void)a_1277;
float q_1278 = ((0.85f * (float)(i_1276)) / (float)(40)); (void)q_1278;
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((cosf(a_1277) * q_1278)), N((sinf(a_1277) * q_1278)) })); } }
set(g_815, W[642], val(0.17f), &C[733]);
set(g_815, W[643], c_1268, &C[734]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); } else { if ((eq(kind_1266, S(W[250])))) { (void)b130(N((float)(0)), N((float)(0)), N((float)(1)), c_1268);
{ V l_2107 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2107.t != T_OBJ || l_2107.o->kind != K_ARR) js_bad("for of"); else for (int i_2108 = 0; i_2108 < l_2107.o->n; i_2108++) { V t_2109 = l_2107.o->v[i_2108]; V a_1279 = idx(t_2109, 0); (void)a_1279; V b_1280 = idx(t_2109, 1); (void)b_1280; { (void)b130(a_1279, b_1280, N(0.16f), b125(c_1268)); } } } } else { if ((eq(kind_1266, S(W[246])))) { (void)b186(1.3f, 0.45f);
set(g_815, W[642], val(0.2f), &C[735]);
set(g_815, W[645], ({ auto t_2110 = c_1268; set(g_815, W[643], t_2110, &C[736]); t_2110; }), &C[737]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); } else { bool almond_1281 = ((eq(kind_1266, S(W[153]))) || (eq(kind_1266, S(W[155])))); (void)almond_1281;
float R_1282 = ((eq(kind_1266, S(W[154]))) ? 1.28f : (float)(1)); (void)R_1282;
if ((almond_1281)) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_1267) * 0.22f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_1267)) * 0.22f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_1267) * 0.22f)) }));
set(g_815, W[645], PALE_807, &C[738]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[700], M_clip, 0, nullptr); } else { (void)b130(N((float)(0)), N((float)(0)), N(R_1282), PALE_807); }
if ((eq(kind_1266, S(W[155])))) { (void)b130(x_1274, y_1275, N(0.8f), c_1268);
(void)b131(x_1274, y_1275, N(0.2f), N(0.66f), N((float)(0)), DARK_805); } else { (void)b130(x_1274, y_1275, N(((eq(kind_1266, S(W[154]))) ? 0.92f : 0.62f)), c_1268);
(void)b130(x_1274, y_1275, N(((eq(kind_1266, S(W[154]))) ? 0.5f : 0.32f)), (((b123(c_1268) < 0.2f)) ? S(W[701]) : DARK_805));
(void)b130(N((num(x_1274) - (0.22f * R_1282))), N((num(y_1275) - (0.26f * R_1282))), N((0.17f * R_1282)), PALE_807); } } } } } } }
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
if ((eq(kind_1266, S(W[122])))) { { V l_2111 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2111.t != T_OBJ || l_2111.o->kind != K_ARR) js_bad("for of"); else for (int i_2112 = 0; i_2112 < l_2111.o->n; i_2112++) { V t_2113 = l_2111.o->v[i_2112]; V a_1283 = idx(t_2113, 0); (void)a_1283; V l_1284 = idx(t_2113, 1); (void)l_1284; { V q_1285 = (((num(m_1267) > (float)(0))) ? a_1283 : N((PI_802 - num(a_1283)))); (void)q_1285;
(void)b185(ink_1273, N(0.17f), js_arr(Vs({ N((cosf(num(q_1285)) * 1.02f)), N((sinf(num(q_1285)) * 1.02f)), N((cosf(num(q_1285)) * num(js_add(1.02f, l_1284)))), N(((sinf(num(q_1285)) * num(js_add(1.02f, l_1284))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_1266, S(W[153]))) || (eq(kind_1266, S(W[122]))))) { (void)b185(ink_1273, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_1266, S(W[153]))) ? (num(m_1267) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_1266, S(W[153]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_1266, S(W[153]))) ? ((-num(m_1267)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_1266, S(W[251])))) { (void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ m_1267, N((float)(1)) }));
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], skin_1269, &C[739]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)b185(ink_1273, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr); }
if ((eq(kind_1266, S(W[243])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_802), N(TAU_803) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], b124(skin_1269, N(0.16f)), &C[740]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)b185(lid_1272, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b189(V kind_1286, V m_1287, V c_1288) {
V b_1289 = idx(js_objlit(KT[223], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_1286); (void)b_1289;
if (!tru(b_1289)) { return UNDEF; }
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ m_1287, N((float)(1)) }));
if ((eq(kind_1286, S(W[90])))) { (void)b185(c_1288, idx(b_1289, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b185(c_1288, idx(b_1289, 0), js_arr(Vs({ N(((eq(kind_1286, S(W[257]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_1289, 2), ((eq(kind_1286, S(W[257]))) ? 0.06f : (float)(0))), idx(b_1289, 3), idx(b_1289, 4), idx(b_1289, 5), idx(b_1289, 6) }), 6)); }
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b190(V kind_1290, V c_1291, V dark_1292) {
if ((eq(kind_1290, S(W[92])))) { (void)b130(N((float)(0)), N((float)(0)), N(0.09f), c_1291); }
if ((eq(kind_1290, S(W[159])))) { (void)b185(c_1291, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_1290, S(W[160])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], ({ auto t_2114 = c_1291; set(g_815, W[643], t_2114, &C[741]); t_2114; }), &C[742]);
set(g_815, W[642], val(0.06f), &C[743]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
if ((eq(kind_1290, S(W[126])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_815, W[645], c_1291, &C[744]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); }
if ((eq(kind_1290, S(W[239])))) { (void)b131(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_1291);
(void)b130(N((-0.1f)), N(0.06f), N(0.035f), dark_1292);
(void)b130(N(0.1f), N(0.06f), N(0.035f), dark_1292); }
if ((eq(kind_1290, S(W[262])))) { (void)b130(N((float)(0)), N((float)(0)), N(0.2f), S(W[102]));
(void)b130(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[210])); }
if ((eq(kind_1290, S(W[155])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], ({ auto t_2115 = S(W[702]); set(g_815, W[643], t_2115, &C[745]); t_2115; }), &C[746]);
set(g_815, W[642], val(0.05f), &C[747]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr);
(void)b185(dark_1292, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_1290, S(W[259])))) { (void)b130(N((float)(0)), N(0.02f), N(0.21f), c_1291); }
if ((eq(kind_1290, S(W[260])))) { (void)b185(c_1291, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_1290, S(W[261])))) { (void)b185(c_1291, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b130(N((-0.06f)), N(0.06f), N(0.03f), dark_1292);
(void)b130(N(0.06f), N(0.06f), N(0.03f), dark_1292); }
if ((eq(kind_1290, S(W[244])))) { (void)b130(N((-0.07f)), N(0.04f), N(0.038f), c_1291);
(void)b130(N(0.07f), N(0.04f), N(0.038f), c_1291); }
return UNDEF;
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b192(V *E, V w_1300, float h_1301, V y_1302, V teeth_1303) {
if (y_1302.t == T_UNDEF) y_1302 = N((float)(0)); (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-num(w_1300))), y_1302 }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_1302) - (h_1301 * 0.25f))), w_1300, y_1302 }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ w_1300, js_add(y_1302, (h_1301 * 1.25f)), N((-num(w_1300))), js_add(y_1302, (h_1301 * 1.25f)), N((-num(w_1300))), y_1302 }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], E[0], &C[748]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[700], M_clip, 0, nullptr);
(void)b131(N((float)(0)), js_add(y_1302, (h_1301 * 1.02f)), N((num(w_1300) * 0.6f)), N((h_1301 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_1303)) { set(g_815, W[645], PALE_807, &C[749]);
(void)js_mcall(g_815, W[705], M_fillRect, 4, Vs({ N((-num(w_1300))), N((num(y_1302) - (h_1301 * 0.3f))), N(((float)(2) * num(w_1300))), N((h_1301 * 0.46f)) })); }
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_815, W[642], val(0.14f), &C[750]);
set(g_815, W[643], E[2], &C[751]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b191(V kind_1293, V c_1294, V ink_1295, float open_1296) {
V IN_1297 = S(W[703]); (void)IN_1297;
V TONGUE_1298 = S(W[704]); (void)TONGUE_1298;
V hole_1299 = js_fn(w192, Vs({ IN_1297, TONGUE_1298, c_1294, ink_1295 }), 4); (void)hole_1299;
if ((((open_1296 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[157]), S(W[267]), S(W[156]), S(W[266]) }), 4), W[79], M_includes, 1, Vs({ kind_1293 }))))) { (void)js_call(hole_1299, 3, Vs({ N((0.55f + (0.25f * open_1296))), N((0.5f + open_1296)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_1293, S(W[94])))) { (void)b185(c_1294, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_1293, S(W[158])))) { (void)b185(c_1294, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_1293, S(W[151])))) { (void)b185(c_1294, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_1293, S(W[268])))) { (void)b185(c_1294, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_1293, S(W[265])))) { (void)b185(c_1294, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_1293, S(W[270])))) { (void)b130(N((float)(0)), N(0.05f), N(0.26f), c_1294);
(void)b130(N((float)(0)), N(0.05f), N(0.11f), IN_1297); }
if ((eq(kind_1293, S(W[271])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_815, W[642], val(0.17f), &C[752]);
set(g_815, W[643], c_1294, &C[753]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
if (((eq(kind_1293, S(W[272]))) || (eq(kind_1293, S(W[273]))))) { set(g_815, W[645], PALE_807, &C[754]);
if ((eq(kind_1293, S(W[272])))) { (void)js_mcall(g_815, W[705], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_815, W[705], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2116 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2116.t != T_OBJ || l_2116.o->kind != K_ARR) js_bad("for of"); else for (int i_2117 = 0; i_2117 < l_2116.o->n; i_2117++) { V m_1304 = l_2116.o->v[i_2117]; (void)m_1304; { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((num(m_1304) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((num(m_1304) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((num(m_1304) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } } } }
(void)b185(c_1294, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_1293, S(W[273]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_1293, S(W[157])))) { (void)js_call(hole_1299, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_1296))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_1293, S(W[267])))) { (void)b131(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_1296))), N((float)(0)), IN_1297);
(void)b131(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_1298); }
if (((eq(kind_1293, S(W[156]))) || (eq(kind_1293, S(W[269]))))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], PALE_807, &C[755]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
if ((eq(kind_1293, S(W[269])))) { (void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[700], M_clip, 0, nullptr);
set(g_815, W[645], IN_1297, &C[756]);
(void)js_mcall(g_815, W[705], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr); }
set(g_815, W[642], val(0.13f), &C[757]);
set(g_815, W[643], c_1294, &C[758]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
if ((eq(kind_1293, S(W[264])))) { V q_1305 = ((eq(c_1294, ink_1295)) ? b121(c_1294, S(W[209]), N(0.45f)) : c_1294); (void)q_1305;
set(g_815, W[645], q_1305, &C[759]);
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)b185(b124(q_1305, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_1293, S(W[266])))) { (void)b185(c_1294, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_815, W[645], TONGUE_1298, &C[760]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); }
return UNDEF;
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b157(float a_1068, V l_1069) {
a_1068 = fabsf(a_1068);
{ int i_1070 = 1; (void)i_1070; for (; (((float)(i_1070) < js_len(l_1069))); i_1070++) { if (((a_1068 <= num(idx(idx(l_1069, i_1070), 0))))) { V t_2119 = idx(l_1069, (i_1070 - 1)); V x0_1071 = idx(t_2119, 0); (void)x0_1071; V y0_1072 = idx(t_2119, 1); (void)y0_1072;
V t_2120 = idx(l_1069, i_1070); V x1_1073 = idx(t_2120, 0); (void)x1_1073; V y1_1074 = idx(t_2120, 1); (void)y1_1074;
float k_1075 = ((a_1068 - num(x0_1071)) / (num(x1_1073) - num(x0_1071))); (void)k_1075;
return js_call(mix_800, 3, Vs({ y0_1072, y1_1074, N(((k_1075 * k_1075) * ((float)(3) - ((float)(2) * k_1075)))) })); } } }
return idx(idx(l_1069, (js_len(l_1069) - (float)(1))), 1);
return UNDEF;
}
static V w157(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b157((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b195(V *E, V a_1315) {
return b157(num(a_1315), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b194(V top_1313, V side_1314) {
return js_fn(w195, Vs({ top_1313, side_1314 }), 2);
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b196(V *E) {
return b131(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196(E)); }
/* a function, avatar-draw.js:164 */
static V b197(V *E, V t_1319) {
V q_1320 = ({ V t_2126 = E[0]; V t_2127 = ({ V t_2128 = js_arr(nullptr, 0); js_push_all(t_2128, t_1319); t_2128; }); js_mcall(t_2126, W[652], M_none, t_2127.o->n, t_2127.o->v); }); (void)q_1320;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1320, 0), idx(q_1320, 1) }));
return UNDEF;
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b198(V *E) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_815, W[645], E[1], &C[772]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198(E)); }
/* a function, avatar-draw.js:166 */
static V b199(V *E) {
{ V l_2129 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2129.t != T_OBJ || l_2129.o->kind != K_ARR) js_bad("for of"); else for (int i_2130 = 0; i_2130 < l_2129.o->n; i_2130++) { V m_1321 = l_2129.o->v[i_2130]; (void)m_1321; { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((num(m_1321) * 0.24f)), N((-0.16f)), N(((num(m_1321) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((num(m_1321) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_815, W[645], E[1], &C[773]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199(E)); }
/* a function, avatar-draw.js:167 */
static V b200(V *E) {
{ V l_2132 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2132.t != T_OBJ || l_2132.o->kind != K_ARR) js_bad("for of"); else for (int i_2133 = 0; i_2133 < l_2132.o->n; i_2133++) { V m_1322 = l_2132.o->v[i_2133]; (void)m_1322; { (void)b185(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_1322) * 0.2f)), N(0.1f), N(((num(m_1322) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_1322) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200(E)); }
/* a function, avatar-draw.js:168 */
static V b201(V *E, V p_2138) {
V x_1325 = idx(p_2138, 0); (void)x_1325; V y_1326 = idx(p_2138, 1); (void)y_1326; V q_1327 = js_mcall(E[0], W[652], M_none, 3, Vs({ N(((num(E[1]) * num(x_1325)) * sqrtf(((float)(1) - ((num(y_1326) * num(y_1326)) * 0.8f))))), y_1326, N((((num(x_1325) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_1327;
return q_1327;
return UNDEF;
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b202(V *E, V q_1328) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1328, 0), idx(q_1328, 1) }));
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b193(V B_1306, V H_1307, V L_1308) {
V kind_1309 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1306, W[561], &C[761]), S(W[95]) })); (void)kind_1309;
V c_1310 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1306, W[561], &C[762]), S(W[95]) })); (void)c_1310;
V l_1311 = b164(num(get(get(get(B_1306, W[561], &C[763]), W[95], &C[764]), W[26], &C[765]))); (void)l_1311;
if ((eq(kind_1309, S(W[96])))) { return UNDEF; }
V chin_1312 = js_fn(w194, nullptr, 0); (void)chin_1312;
if ((eq(kind_1309, S(W[275])))) { (void)({ auto a_2121 = H_1307; auto a_2122 = js_call(chin_1312, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2123 = 1.005f; auto a_2124 = b121(c_1310, idx(get(get(P_791, W[402], &C[766]), W[223], &C[767]), get(get(get(B_1306, W[561], &C[768]), W[73], &C[769]), W[71], &C[770])), N(0.68f)); auto a_2125 = N((float)(1)); b146(a_2121, a_2122, a_2123, a_2124, a_2125); }); }
if ((eq(kind_1309, S(W[282])))) { (void)b146(H_1307, js_call(chin_1312, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_1311))), c_1310, N((float)(1))); }
if ((eq(kind_1309, S(W[283])))) { (void)b145(H_1307, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w196, Vs({ l_1311, c_1310 }), 2), UNDEF); }
if (((eq(kind_1309, S(W[279]))) || (eq(kind_1309, S(W[280]))))) { (void)b146(H_1307, js_call(chin_1312, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_1311))), c_1310, N((float)(1)));
if (((eq(kind_1309, S(W[280]))) && ((num(idx(get(H_1307, W[583], &C[771]), 2)) > (-0.2f))))) { float w_1316 = 0.62f; (void)w_1316;
float d_1317 = ((0.75f * num(l_1311)) + 0.1f); (void)d_1317;
V o_1318 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_1316)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_1316), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_1316 * 0.8f)), N(((float)((-1)) - (d_1317 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_1317)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_1316) * 0.8f)), N(((float)((-1)) - (d_1317 * 0.5f))), N(0.85f) }), 3) }), 5), W[81], M_map, 1, Vs({ js_fn(w197, Vs({ H_1307 }), 1) })); (void)o_1318;
(void)b129(b155(o_1318, (float)(4)), c_1310, UNDEF); } }
if ((eq(kind_1309, S(W[278])))) { (void)b145(H_1307, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w198, Vs({ l_1311, c_1310 }), 2), UNDEF); }
if ((((eq(kind_1309, S(W[276]))) || (eq(kind_1309, S(W[279])))) || (eq(kind_1309, S(W[280]))))) { (void)b145(H_1307, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w199, Vs({ l_1311, c_1310 }), 2), UNDEF); }
if ((eq(kind_1309, S(W[277])))) { (void)b145(H_1307, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w200, Vs({ c_1310, l_1311 }), 2), UNDEF); }
if ((eq(kind_1309, S(W[281])))) { { V l_2135 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2135.t != T_OBJ || l_2135.o->kind != K_ARR) js_bad("for of"); else for (int i_2136 = 0; i_2136 < l_2135.o->n; i_2136++) { V m_1323 = l_2135.o->v[i_2136]; (void)m_1323; { V o_1324 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_1311)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_1311)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[81], M_map, 1, Vs({ js_fn(w201, Vs({ H_1307, m_1323 }), 2) })); (void)o_1324;
if (((num(idx(idx(o_1324, 0), 2)) > (-0.25f)))) { (void)b129(js_mcall(o_1324, W[81], M_map, 1, Vs({ js_fn(w202, Vs({ H_1307 }), 1) })), c_1310, N((0.05f * num(get(H_1307, W[650], &C[774]))))); } } } } }
return UNDEF;
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b203(V B_1329, V H_1330, float m_1331, V near_1332) {
V q_1333 = js_mcall(H_1330, W[652], M_none, 3, Vs({ N((m_1331 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_1333;
V kind_1334 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1329, W[561], &C[775]), S(W[97]) })); (void)kind_1334;
if ((!eq(B((num(idx(q_1333, 2)) >= 0.15f)), near_1332))) { return UNDEF; }
float s_1335 = (num(b165(num(get(get(get(B_1329, W[561], &C[776]), W[97], &C[777]), W[23], &C[778])))) * 0.22f); (void)s_1335;
V c_1336 = b124(idx(get(get(P_791, W[402], &C[779]), W[223], &C[780]), get(get(get(B_1329, W[561], &C[781]), W[73], &C[782]), W[71], &C[783])), N((tru(near_1332) ? 0.1f : 0.05f))); (void)c_1336;
V o_1337 = js_mcall(H_1330, W[651], M_none, 2, Vs({ idx(q_1333, 0), idx(q_1333, 1) })); (void)o_1337;
V w_1338 = js_call(mix_800, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_1330, W[583], &C[784]), 0)))) })); (void)w_1338;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(o_1337, 0), idx(o_1337, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ get(H_1330, W[649], &C[785]) }));
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ N((s_1335 * num(get(H_1330, W[650], &C[786])))), N((s_1335 * num(get(H_1330, W[650], &C[787])))) }));
if ((eq(kind_1334, S(W[152])))) { int d_1339 = (((num(idx(q_1333, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_1339;
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N(((float)((-d_1339)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(((float)(d_1339) * 1.2f)), N(0.6f), N(((float)(d_1339) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(((float)(d_1339) * 0.1f)), N((-1.1f)), N(((float)((-d_1339)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], c_1336, &C[788]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } else { (void)b131(N((float)(0)), N((float)(0)), w_1338, N(1.12f), N((float)(0)), c_1336); }
if (tru(near_1332)) { (void)b131(N((float)(0)), N((float)(0)), N((num(w_1338) * 0.5f)), N(0.6f), N((float)(0)), b124(c_1336, N(0.18f))); }
if ((eq(kind_1334, S(W[293])))) { (void)b130(N((float)(0)), N(1.25f), N(0.34f), S(W[706])); }
if ((eq(kind_1334, S(W[294])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_803) }));
set(g_815, W[642], val(0.24f), &C[789]);
set(g_815, W[643], S(W[706]), &C[790]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b205(V *E) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_815, W[645], E[0], &C[799]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E)); }
/* a function, avatar-draw.js:175 */
static V b206(V *E, V p_2139) {
V a_1356 = idx(p_2139, 0); (void)a_1356; V y_1357 = idx(p_2139, 1); (void)y_1357; return js_mcall(E[0], W[652], M_none, 3, Vs({ N((sinf(num(a_1356)) * 1.04f)), y_1357, N((cosf(num(a_1356)) * 1.04f)) }));
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b207(V q_1358) {
return ((num(idx(q_1358, 2)) > (-0.05f)));
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b208(V *E, V q_1359) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1359, 0), idx(q_1359, 1) }));
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b209(V *E) {
bool dark_1361 = (((eq(E[0], S(W[296]))) || (eq(E[0], S(W[246])))) || (eq(E[0], S(W[248])))); (void)dark_1361;
if ((eq(E[0], S(W[238])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[708], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[297])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[298])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_802) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[296])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[246])))) { (void)b186(1.35f, 0.55f); } else { if ((eq(E[0], S(W[248])))) { (void)b187(1.25f); } else { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_803) })); } } } } } }
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], ((dark_1361) ? E[2] : E[3]), &C[804]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
set(g_815, W[642], val(0.17f), &C[805]);
set(g_815, W[643], E[2], &C[806]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr);
if ((dark_1361)) { (void)b185(S(W[709]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209(E)); }
/* glasses, avatar-draw.js:173 */
static V b204(V B_1340, V H_1341) {
V kind_1342 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1340, W[561], &C[791]), S(W[98]) })); (void)kind_1342;
if ((eq(kind_1342, S(W[96])))) { return UNDEF; }
V c_1343 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1340, W[561], &C[792]), S(W[98]) })); (void)c_1343;
V s_1344 = js_call(mix_800, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_1340, W[561], &C[793]), W[98], &C[794]), W[23], &C[795]) })); (void)s_1344;
float X_1345 = (0.4f * num(js_call(mix_800, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_1340, W[561], &C[796]), W[87], &C[797]), W[27], &C[798]) })))); (void)X_1345;
V glass_1346 = S(W[707]); (void)glass_1346;
if ((eq(kind_1342, S(W[302])))) { (void)b145(H_1341, N((-X_1345)), N(0.06f), (0.4f * num(s_1344)), js_fn(w205, Vs({ c_1343 }), 1), UNDEF);
V o_1347 = js_arr(nullptr, 0); (void)o_1347;
{ int i_1348 = 0; (void)i_1348; for (; ((i_1348 <= 14)); i_1348++) { V a_1349 = js_call(mix_800, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_1348) / (float)(14))) })); (void)a_1349;
V q_1350 = js_mcall(H_1341, W[652], M_none, 3, Vs({ N((sinf(num(a_1349)) * 1.02f)), N((0.22f + ((0.22f * num(a_1349)) / 1.5f))), N((cosf(num(a_1349)) * 1.f)) })); (void)q_1350;
if (((num(idx(q_1350, 2)) > (float)(0)))) { (void)js_mcall(o_1347, W[431], M_push, 1, Vs({ js_mcall(H_1341, W[651], M_none, 2, Vs({ idx(q_1350, 0), idx(q_1350, 1) })) })); } } }
(void)b128(o_1347, N((0.06f * num(get(H_1341, W[650], &C[800])))), c_1343, UNDEF);
return UNDEF; }
if (((eq(kind_1342, S(W[300]))) || (eq(kind_1342, S(W[301]))))) { V o_1351 = js_arr(nullptr, 0); (void)o_1351;
{ int i_1353 = 0; (void)i_1353; for (; ((i_1353 <= 10)); i_1353++) { V a_1354 = js_call(mix_800, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_1353) / (float)(10))) })); (void)a_1354;
(void)js_mcall(o_1351, W[431], M_push, 1, Vs({ js_arr(Vs({ a_1354, N(((0.3f * num(s_1344)) + 0.06f)) }), 2) })); } }
{ int i_1355 = 10; (void)i_1355; for (; ((i_1355 >= 0)); i_1355--) { (void)js_mcall(o_1351, W[431], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_800, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_1355) / (float)(10))) })), N(((((-0.24f) * num(s_1344)) + 0.06f) + (0.1f * expf(((-powr((float)((i_1355 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_1352 = js_mcall(js_mcall(js_mcall(o_1351, W[81], M_map, 1, Vs({ js_fn(w206, Vs({ H_1341 }), 1) })), W[80], M_filter, 1, Vs({ js_fn(w207, nullptr, 0) })), W[81], M_map, 1, Vs({ js_fn(w208, Vs({ H_1341 }), 1) })); (void)p_1352;
if ((eq(kind_1342, S(W[301])))) { (void)b129(p_1352, c_1343, N((0.16f * num(get(H_1341, W[650], &C[801])))));
(void)b129(p_1352, b121(c_1343, S(W[180]), N(0.75f)), N((0.01f * num(get(H_1341, W[650], &C[802]))))); } else { (void)b129(p_1352, c_1343, N((0.04f * num(get(H_1341, W[650], &C[803]))))); }
return UNDEF; }
{ V l_2140 = ((eq(kind_1342, S(W[299]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_2140.t != T_OBJ || l_2140.o->kind != K_ARR) js_bad("for of"); else for (int i_2141 = 0; i_2141 < l_2140.o->n; i_2141++) { V m_1360 = l_2140.o->v[i_2141]; (void)m_1360; { (void)b145(H_1341, N((num(m_1360) * X_1345)), N(0.06f), (0.4f * num(s_1344)), js_fn(w209, Vs({ kind_1342, m_1360, c_1343, glass_1346 }), 4), UNDEF); } } }
if ((eq(kind_1342, S(W[299])))) { V p_1362 = js_arr(Vs({ js_mcall(H_1341, W[653], M_none, 3, Vs({ N((X_1345 + (0.36f * num(s_1344)))), N((-0.05f)), N(0.85f) })), js_mcall(H_1341, W[653], M_none, 3, Vs({ N((X_1345 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_1341, W[653], M_none, 3, Vs({ N((X_1345 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_1362;
if (((num(idx(get(H_1341, W[583], &C[807]), 2)) > 0.1f))) { (void)b128(p_1362, N((0.035f * num(get(H_1341, W[650], &C[808])))), c_1343, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_1341, W[583], &C[809]), 2)) > 0.1f))) { (void)b128(js_arr(Vs({ js_mcall(H_1341, W[653], M_none, 3, Vs({ N(((-X_1345) + (0.37f * num(s_1344)))), N(0.1f), N(0.96f) })), js_mcall(H_1341, W[653], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_1341, W[653], M_none, 3, Vs({ N((X_1345 - (0.37f * num(s_1344)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_1341, W[650], &C[810])))), c_1343, UNDEF); }
{ V l_2143 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2143.t != T_OBJ || l_2143.o->kind != K_ARR) js_bad("for of"); else for (int i_2144 = 0; i_2144 < l_2143.o->n; i_2144++) { V m_1363 = l_2143.o->v[i_2144]; (void)m_1363; { V a_1364 = js_mcall(H_1341, W[652], M_none, 3, Vs({ N((num(m_1363) * (X_1345 + (0.37f * num(s_1344))))), N(0.12f), N(0.8f) })); (void)a_1364;
V b_1365 = js_mcall(H_1341, W[652], M_none, 3, Vs({ N((num(m_1363) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_1365;
if ((((num(idx(a_1364, 2)) > 0.1f)) || ((num(idx(b_1365, 2)) > 0.2f)))) { V p_1366 = js_mcall(H_1341, W[651], M_none, 2, Vs({ idx(a_1364, 0), idx(a_1364, 1) })); (void)p_1366;
V q_1367 = js_mcall(H_1341, W[651], M_none, 2, Vs({ idx(b_1365, 0), idx(b_1365, 1) })); (void)q_1367;
if (((num(idx(a_1364, 2)) > (-0.2f)))) { (void)b128(js_arr(Vs({ p_1366, q_1367 }), 2), N((0.07f * num(get(H_1341, W[650], &C[811])))), c_1343, UNDEF); } } } } }
return UNDEF;
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b211(V *E) {
if ((eq(E[0], S(W[285])))) { (void)b131(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b121(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[286])))) { { V l_2149 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_2149.t != T_OBJ || l_2149.o->kind != K_ARR) js_bad("for of"); else for (int i_2150 = 0; i_2150 < l_2149.o->n; i_2150++) { V t_2151 = l_2149.o->v[i_2150]; V x_1376 = idx(t_2151, 0); (void)x_1376; V y_1377 = idx(t_2151, 1); (void)y_1377; { (void)b130(N((num(E[3]) * num(x_1376))), y_1377, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[288])))) { (void)b185(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b185(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[246])))) { (void)b186((float)(1), 0.45f);
set(g_815, W[645], E[2], &C[817]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[290])))) { { V l_2152 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_2152.t != T_OBJ || l_2152.o->kind != K_ARR) js_bad("for of"); else for (int i_2153 = 0; i_2153 < l_2152.o->n; i_2153++) { V y_1378 = l_2152.o->v[i_2153]; (void)y_1378; { (void)b185(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_1378) * 0.3f))), N((num(E[3]) * 1.4f)), y_1378 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[287]))))) { (void)b130(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[289]))))) { (void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[708], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_815, W[645], S(W[712]), &C[818]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
set(g_815, W[645], E[2], &C[819]);
(void)js_mcall(g_815, W[705], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[291]))))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_815, W[645], S(W[215]), &C[820]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); }
return UNDEF;
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211(E)); }
/* marks, avatar-draw.js:183 */
static V b210(V B_1368, V H_1369, V skin_1370) {
V kind_1371 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1368, W[561], &C[812]), S(W[114]) })); (void)kind_1371;
if ((eq(kind_1371, S(W[96])))) { return UNDEF; }
V c_1372 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1368, W[561], &C[813]), S(W[114]) })); (void)c_1372;
V s_1373 = b165(num(get(get(get(B_1368, W[561], &C[814]), W[114], &C[815]), W[23], &C[816]))); (void)s_1373;
V ink_1374 = (((b123(skin_1370) < 0.3f)) ? b121(skin_1370, S(W[710]), N(0.6f)) : b121(skin_1370, S(W[711]), N(0.55f))); (void)ink_1374;
{ V l_2146 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2146.t != T_OBJ || l_2146.o->kind != K_ARR) js_bad("for of"); else for (int i_2147 = 0; i_2147 < l_2146.o->n; i_2147++) { V m_1375 = l_2146.o->v[i_2147]; (void)m_1375; { (void)b145(H_1369, N((num(m_1375) * 0.58f)), N((-0.24f)), (0.2f * num(s_1373)), js_fn(w211, Vs({ kind_1371, skin_1370, c_1372, m_1375, ink_1374 }), 5), UNDEF); } } }
return UNDEF;
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b213(V *E, V b_1385) {
return b210(b_1385, E[0], E[1]);
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b214(V *E, V b_1386) {
return b193(b_1386, E[0], UNDEF);
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b216(V *E) {
return b191(js_mcall(P_791, W[22], M_none, 2, Vs({ get(E[0], W[561], &C[832]), S(W[93]) })), E[1], E[2], num(get(get(E[3], W[83], &C[833]), W[429], &C[834])));
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216(E)); }
/* a function, avatar-draw.js:193 */
static V b215(V *E, V b_1387) {
V c_1388 = ({ auto t_2155 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1387, W[561], &C[828]), S(W[93]) })); tru(t_2155) ? t_2155 : E[0]; }); (void)c_1388;
(void)b145(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_800, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_1387, W[561], &C[829]), W[93], &C[830]), W[23], &C[831]) })))), js_fn(w216, Vs({ b_1387, c_1388, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b218(V *E) {
return ({ auto a_2161 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(E[0], W[561], &C[841]), S(W[87]) })); auto a_2162 = E[1]; auto a_2163 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(E[0], W[561], &C[842]), S(W[87]) })); auto a_2164 = E[2]; auto a_2165 = mx(num(get(get(E[3], W[83], &C[843]), W[446], &C[844])), num(({ auto t_2159 = get(E[3], W[713], &C[845]); tru(t_2159) ? t_2159 : N((float)(0)); }))); auto a_2166 = ({ auto t_2160 = get(E[3], W[664], &C[846]); tru(t_2160) ? t_2160 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b188(a_2161, a_2162, a_2163, a_2164, a_2165, a_2166); });
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218(E)); }
/* a function, avatar-draw.js:194 */
static V b217(V *E, V b_1389) {
float X_1390 = (0.4f * num(js_call(mix_800, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_1389, W[561], &C[835]), W[87], &C[836]), W[27], &C[837]) })))); (void)X_1390;
float s_1391 = (0.285f * num(js_call(mix_800, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_1389, W[561], &C[838]), W[87], &C[839]), W[23], &C[840]) })))); (void)s_1391;
{ V l_2156 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2156.t != T_OBJ || l_2156.o->kind != K_ARR) js_bad("for of"); else for (int i_2157 = 0; i_2157 < l_2156.o->n; i_2157++) { V m_1392 = l_2156.o->v[i_2157]; (void)m_1392; { (void)b145(E[0], N((num(m_1392) * X_1390)), N(0.06f), s_1391, js_fn(w218, Vs({ b_1389, m_1392, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b220(V *E) {
return b189(E[0], E[1], E[2].o->v[0]);
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220(E)); }
/* a function, avatar-draw.js:195 */
static V b219(V *E, V b_1393) {
V kind_1394 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1393, W[561], &C[847]), S(W[89]) })); (void)kind_1394;
Obj *c_1395 = box(js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1393, W[561], &C[848]), S(W[89]) })));
if (((fabsf((b123(c_1395->v[0]) - b123(E[0]))) < 0.1f))) { bset(c_1395, b121(c_1395->v[0], ((tru(E[1])) ? PALE_807 : DARK_805), N(0.4f))); }
float up_1396 = ((0.44f + (0.1f * (num(get(get(get(b_1393, W[561], &C[849]), W[87], &C[850]), W[23], &C[851])) - 0.5f))) + (0.1f * num(get(get(E[2], W[83], &C[852]), W[429], &C[853])))); (void)up_1396;
float X_1397 = (0.42f * num(js_call(mix_800, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_1393, W[561], &C[854]), W[87], &C[855]), W[27], &C[856]) })))); (void)X_1397;
{ V l_2167 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2167.t != T_OBJ || l_2167.o->kind != K_ARR) js_bad("for of"); else for (int i_2168 = 0; i_2168 < l_2167.o->n; i_2168++) { V m_1398 = l_2167.o->v[i_2168]; (void)m_1398; { (void)b145(E[3], N((num(m_1398) * X_1397)), N(up_1396), (0.27f * num(js_call(mix_800, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_1393, W[561], &C[857]), W[89], &C[858]), W[23], &C[859]) })))), js_fn(w220, Vs({ kind_1394, m_1398, O(c_1395) }), 3), UNDEF); } } }
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b222(V *E) {
return ({ auto a_2170 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(E[0], W[561], &C[863]), S(W[91]) })); auto a_2171 = E[1]; auto a_2172 = b124(E[1], N(0.45f)); b190(a_2170, a_2171, a_2172); });
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222(E)); }
/* a function, avatar-draw.js:196 */
static V b221(V *E, V b_1399) {
V c_1400 = ((tru(E[0])) ? b121(E[1], S(W[710]), N(0.4f)) : b124(E[1], N(0.3f))); (void)c_1400;
(void)b145(E[2], N((float)(0)), N((-0.22f)), num(b165(num(get(get(get(b_1399, W[561], &C[860]), W[91], &C[861]), W[23], &C[862])))), js_fn(w222, Vs({ b_1399, c_1400 }), 2), N(1.06f));
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b212(V B_1379, V L_1380) {
V H_1381 = get(B_1379, W[237], &C[821]); (void)H_1381;
V skin_1382 = idx(get(get(P_791, W[402], &C[822]), W[223], &C[823]), get(get(get(B_1379, W[561], &C[824]), W[73], &C[825]), W[71], &C[826])); (void)skin_1382;
bool dark_1383 = (b123(skin_1382) < 0.3f); (void)dark_1383;
V ink_1384 = ((dark_1383) ? b121(skin_1382, S(W[710]), N(0.62f)) : b121(skin_1382, S(W[711]), N(0.62f))); (void)ink_1384;
if (((num(idx(get(H_1381, W[583], &C[827]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_1380, 2, Vs({ S(W[114]), js_fn(w213, Vs({ H_1381, skin_1382 }), 2) }));
(void)js_call(L_1380, 2, Vs({ S(W[95]), js_fn(w214, Vs({ H_1381 }), 1) }));
(void)js_call(L_1380, 2, Vs({ S(W[93]), js_fn(w215, Vs({ ink_1384, H_1381, B_1379 }), 3) }));
(void)js_call(L_1380, 2, Vs({ S(W[87]), js_fn(w217, Vs({ H_1381, skin_1382, B_1379 }), 3) }));
(void)js_call(L_1380, 2, Vs({ S(W[89]), js_fn(w219, Vs({ skin_1382, val(dark_1383), B_1379, H_1381 }), 4) }));
(void)js_call(L_1380, 2, Vs({ S(W[91]), js_fn(w221, Vs({ val(dark_1383), skin_1382, H_1381 }), 3) }));
return UNDEF;
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b224(V *E, float m_1412, float x_1413, float w_1414, float h_1415, float d_1416, V col_1417, float round_1418) {
V q_1419 = js_mcall(E[0], W[652], M_none, 3, Vs({ N((m_1412 * x_1413)), N((-0.04f)), N((float)(0)) })); (void)q_1419;
V o_1420 = js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1419, 0), idx(q_1419, 1) })); (void)o_1420;
float W_1421 = (((w_1414 * fabsf(num(idx(get(E[0], W[427], &C[872]), 0)))) + (d_1416 * fabsf(num(idx(get(E[0], W[583], &C[873]), 0))))) * num(get(E[0], W[650], &C[874]))); (void)W_1421;
float T_1422 = (h_1415 * num(get(E[0], W[650], &C[875]))); (void)T_1422;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(o_1420, 0), idx(o_1420, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ get(E[0], W[649], &C[876]) }));
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[708], M_roundRect, 5, Vs({ N(((-W_1421) / (float)(2))), N(((-T_1422) / (float)(2))), N(W_1421), N(T_1422), N(((mn(W_1421, T_1422) / (float)(2)) * round_1418)) }));
set(g_815, W[645], col_1417, &C[877]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b225(V *E, V p_2179) {
V x_1438 = idx(p_2179, 0); (void)x_1438; V y_1439 = idx(p_2179, 1); (void)y_1439; V q_1440 = js_mcall(E[0], W[652], M_none, 3, Vs({ N((num(E[1]) * num(x_1438))), y_1439, N((float)(0)) })); (void)q_1440;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1440, 0), idx(q_1440, 1) }));
return UNDEF;
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b226(V *E, V p_2180) {
V x_1441 = idx(p_2180, 0); (void)x_1441; V y_1442 = idx(p_2180, 1); (void)y_1442; V q_1443 = js_mcall(E[0], W[652], M_none, 3, Vs({ N((num(E[1]) * num(x_1441))), y_1442, N(0.05f) })); (void)q_1443;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1443, 0), idx(q_1443, 1) }));
return UNDEF;
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b227(V *E, V t_1449) {
return ({ V t_2184 = E[0]; V t_2185 = ({ V t_2186 = js_arr(nullptr, 0); js_push_all(t_2186, t_1449); t_2186; }); js_mcall(t_2184, W[652], M_none, t_2185.o->n, t_2185.o->v); });
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b228(V *E, V t_1451) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(t_1451, 0), idx(t_1451, 1) }));
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b223(V B_1401, V H_1402, V back_1403) {
V kind_1404 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1401, W[561], &C[864]), S(W[99]) })); (void)kind_1404;
if ((eq(kind_1404, S(W[96])))) { return UNDEF; }
V c_1405 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1401, W[561], &C[865]), S(W[99]) })); (void)c_1405;
V s_1406 = b165(num(get(get(get(B_1401, W[561], &C[866]), W[99], &C[867]), W[23], &C[868]))); (void)s_1406;
V hat_1407 = idx(HATS_838, js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1401, W[561], &C[869]), S(W[103]) }))); (void)hat_1407;
V hair_1408 = idx(HAIR_837, js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1401, W[561], &C[870]), S(W[85]) }))); (void)hair_1408;
float R_1409 = (tru(get(hair_1408, W[684], &C[871])) ? 1.3f : 1.17f); (void)R_1409;
V soft_1410 = b124(c_1405, N(0.3f)); (void)soft_1410;
V cup_1411 = js_fn(w224, Vs({ H_1402 }), 1); (void)cup_1411;
if (((eq(kind_1404, S(W[304]))) || (eq(kind_1404, S(W[305]))))) { { V l_2173 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2173.t != T_OBJ || l_2173.o->kind != K_ARR) js_bad("for of"); else for (int i_2174 = 0; i_2174 < l_2173.o->n; i_2174++) { V m_1423 = l_2173.o->v[i_2174]; (void)m_1423; { V q_1424 = js_mcall(H_1402, W[652], M_none, 3, Vs({ N((num(m_1423) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_1424;
if ((!eq(B((num(idx(q_1424, 2)) < (-0.12f))), back_1403))) { continue; }
V o_1425 = js_mcall(H_1402, W[651], M_none, 2, Vs({ idx(q_1424, 0), idx(q_1424, 1) })); (void)o_1425;
V e_1426 = js_mcall(H_1402, W[651], M_none, 2, Vs({ idx(q_1424, 0), N((num(idx(q_1424, 1)) - (0.3f * num(s_1406)))) })); (void)e_1426;
if ((eq(kind_1404, S(W[304])))) { (void)b128(js_arr(Vs({ o_1425, e_1426 }), 2), N(((0.11f * num(s_1406)) * num(get(H_1402, W[650], &C[878])))), c_1405, UNDEF); }
(void)b130(idx(o_1425, 0), idx(o_1425, 1), N(((0.12f * num(s_1406)) * num(get(H_1402, W[650], &C[879])))), c_1405); } } }
return UNDEF; }
if ((!tru(back_1403) && (!eq(kind_1404, S(W[690]))))) { V o_1427 = js_arr(nullptr, 0); (void)o_1427;
float sq_1428 = ((eq(kind_1404, S(W[238]))) ? 0.55f : (float)(1)); (void)sq_1428;
float w_1429 = ((((eq(kind_1404, S(W[265]))) ? 0.07f : ((eq(kind_1404, S(W[238]))) ? 0.1f : 0.13f)) * sqrtf(num(s_1406))) * num(get(H_1402, W[650], &C[880]))); (void)w_1429;
{ int i_1430 = 0; (void)i_1430; for (; ((i_1430 <= 28)); i_1430++) { float a_1431 = (((float)(i_1430) / (float)(28)) * PI_802); (void)a_1431;
float ca_1432 = cosf(a_1431); (void)ca_1432;
float sa_1433 = sinf(a_1431); (void)sa_1433;
V q_1434 = js_mcall(H_1402, W[652], M_none, 3, Vs({ N(((sgn(ca_1432) * powr(fabsf(ca_1432), sq_1428)) * R_1409)), N((powr(sa_1433, sq_1428) * (R_1409 + 0.02f))), N((float)(0)) })); (void)q_1434;
if (((eq(hat_1407, N((float)(1)))) && ((sa_1433 > 0.5f)))) { if (tru(js_len(o_1427))) { (void)b128(o_1427, N(w_1429), c_1405, UNDEF); }
js_set(o_1427, W[714], val(0), &C[881]);
continue; }
(void)js_mcall(o_1427, W[431], M_push, 1, Vs({ js_mcall(H_1402, W[651], M_none, 2, Vs({ idx(q_1434, 0), idx(q_1434, 1) })) })); } }
(void)b128(o_1427, N(w_1429), c_1405, UNDEF);
if (((eq(kind_1404, S(W[307]))) && (!eq(hat_1407, N((float)(1)))))) { { V l_2176 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2176.t != T_OBJ || l_2176.o->kind != K_ARR) js_bad("for of"); else for (int i_2177 = 0; i_2177 < l_2176.o->n; i_2177++) { V m_1435 = l_2176.o->v[i_2177]; (void)m_1435; { V a_1436 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[81], M_map, 1, Vs({ js_fn(w225, Vs({ H_1402, m_1435 }), 2) })); (void)a_1436;
(void)b129(a_1436, c_1405, N((0.1f * num(get(H_1402, W[650], &C[882])))));
V z_1437 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[81], M_map, 1, Vs({ js_fn(w226, Vs({ H_1402, m_1435 }), 2) })); (void)z_1437;
if (((num(idx(get(H_1402, W[583], &C[883]), 2)) > (float)(0)))) { (void)b129(z_1437, b121(c_1405, S(W[220]), N(0.7f)), N((0.03f * num(get(H_1402, W[650], &C[884]))))); } } } } } }
{ V l_2181 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2181.t != T_OBJ || l_2181.o->kind != K_ARR) js_bad("for of"); else for (int i_2182 = 0; i_2182 < l_2181.o->n; i_2182++) { V m_1444 = l_2181.o->v[i_2182]; (void)m_1444; { V z_1445 = idx(js_mcall(H_1402, W[652], M_none, 3, Vs({ N((num(m_1444) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_1445;
if ((!eq(B((num(z_1445) < (-0.25f))), back_1403))) { continue; }
if ((eq(kind_1404, S(W[265])))) { (void)js_call(cup_1411, 7, Vs({ m_1444, N(1.12f), N((0.2f * num(s_1406))), N((0.56f * num(s_1406))), N((0.56f * num(s_1406))), c_1405, N((float)(1)) }));
continue; }
float h_1446 = (0.92f * num(s_1406)); (void)h_1446;
bool sq_1447 = eq(kind_1404, S(W[238])); (void)sq_1447;
(void)js_call(cup_1411, 7, Vs({ m_1444, N(1.03f), N((0.13f * num(s_1406))), N((h_1446 * 0.84f)), N((0.66f * num(s_1406))), soft_1410, N((float)(1)) }));
(void)js_call(cup_1411, 7, Vs({ m_1444, N((1.24f + (0.05f * (num(s_1406) - (float)(1))))), N((0.3f * num(s_1406))), N(h_1446), N((0.78f * num(s_1406))), c_1405, N(((sq_1447) ? 0.5f : 0.95f)) }));
if (((num(z_1445) > 0.3f))) { (void)js_call(cup_1411, 7, Vs({ m_1444, N(1.24f), N(0.1f), N((h_1446 * 0.46f)), N((0.4f * num(s_1406))), soft_1410, N((float)(1)) })); } } } }
if (((eq(kind_1404, S(W[306]))) && !tru(back_1403))) { V p_1448 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[81], M_map, 1, Vs({ js_fn(w227, Vs({ H_1402 }), 1) })); (void)p_1448;
if (((num(idx(idx(p_1448, 1), 2)) > (float)(0)))) { V q_1450 = js_mcall(p_1448, W[81], M_map, 1, Vs({ js_fn(w228, Vs({ H_1402 }), 1) })); (void)q_1450;
(void)b128(q_1450, N((0.07f * num(get(H_1402, W[650], &C[885])))), c_1405, UNDEF);
(void)b130(idx(idx(q_1450, 2), 0), idx(idx(q_1450, 2), 1), N((0.12f * num(get(H_1402, W[650], &C[886])))), c_1405); } }
return UNDEF;
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b126(V av_902, V id_903, V c_904) {
return ({ auto t_2187 = js_mcall(P_791, W[30], M_trim, 2, Vs({ av_902, id_903 })); tru(t_2187) ? t_2187 : b125(c_904); });
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b230(V *E, float k_1469, V y_1470) {
return js_arr(Vs({ y_1470, N((k_1469 * num(E[0]))) }), 2);
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b232(V *E) {
(void)b130(N((float)(0)), N((float)(0)), N((float)(1)), E[0]);
if (tru(E[1])) { (void)b130(N((float)(0)), N((float)(0)), N(0.9f), E[1]);
(void)b130(N((float)(0)), N((float)(0)), N(0.79f), E[0]);
(void)b129(HOME_863, E[1], UNDEF); }
return UNDEF;
}
static V w232(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b232(E)); }
/* badge, avatar-draw.js:214 */
static V b231(V *E, V y_1471, V r_1472, V z0_1473, V col_1474, V hole_1475) {
return b145(E[0], N((float)(0)), y_1471, num(r_1472), js_fn(w232, Vs({ col_1474, hole_1475 }), 2), z0_1473);
}
static V w231(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b231(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b234(V *E, V p_2189) {
V a_1486 = idx(p_2189, 0); (void)a_1486; V r_1487 = idx(p_2189, 1); (void)r_1487; V y_1488 = idx(p_2189, 2); (void)y_1488; V q_1489 = js_mcall(E[0], W[652], M_none, 3, Vs({ N((sinf(num(a_1486)) * num(r_1487))), y_1488, N(((num(E[1]) * cosf(num(a_1486))) * num(r_1487))) })); (void)q_1489;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1489, 0), idx(q_1489, 1) }));
return UNDEF;
}
static V w234(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b234(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b233(V *E, float m_1476, V col_1477) {
V o_1478 = js_arr(nullptr, 0); (void)o_1478;
int N_1479 = 14; (void)N_1479;
float a0_1480 = 1.12f; (void)a0_1480;
{ int i_1482 = 0; (void)i_1482; for (; ((i_1482 <= N_1479)); i_1482++) { V a_1483 = js_call(mix_800, 3, Vs({ N((-a0_1480)), N(a0_1480), N(((float)(i_1482) / (float)(N_1479))) })); (void)a_1483;
(void)js_mcall(o_1478, W[431], M_push, 1, Vs({ js_arr(Vs({ a_1483, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_1483) / a0_1480), (float)(2))))) }), 3) })); } }
{ int i_1484 = N_1479; (void)i_1484; for (; ((i_1484 >= 0)); i_1484--) { V a_1485 = js_call(mix_800, 3, Vs({ N((-a0_1480)), N(a0_1480), N(((float)(i_1484) / (float)(N_1479))) })); (void)a_1485;
(void)js_mcall(o_1478, W[431], M_push, 1, Vs({ js_arr(Vs({ a_1485, N(((1.1f + (0.8f * powr(cosf((((num(a_1485) / a0_1480) * PI_802) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_1485) / a0_1480), (float)(2)))) - (0.2f * cosf((((num(a_1485) / a0_1480) * PI_802) / (float)(2)))))) }), 3) })); } }
V p_1481 = js_mcall(o_1478, W[81], M_map, 1, Vs({ js_fn(w234, Vs({ E[2], val(m_1476) }), 2) })); (void)p_1481;
(void)b129(p_1481, col_1477, N((0.07f * num(get(E[2], W[650], &C[897])))));
return UNDEF;
}
static V w233(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b233(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b235(V *E, V r_1490, V y_1491, V col_1492, float w_1493) {
V o_1494 = js_arr(nullptr, 0); (void)o_1494;
{ int i_1495 = 0; (void)i_1495; for (; ((i_1495 < 40)); i_1495++) { float a_1496 = (((float)(i_1495) / (float)(40)) * TAU_803); (void)a_1496;
V q_1497 = js_mcall(E[0], W[652], M_none, 3, Vs({ N((sinf(a_1496) * num(js_call(r_1490, 1, Vs({ N(a_1496) }))))), js_call(y_1491, 1, Vs({ N(a_1496) })), N((cosf(a_1496) * num(js_call(r_1490, 1, Vs({ N(a_1496) }))))) })); (void)q_1497;
(void)js_mcall(o_1494, W[431], M_push, 1, Vs({ js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1497, 0), idx(q_1497, 1) })) })); } }
(void)b129(o_1494, col_1492, N((w_1493 * num(get(E[0], W[650], &C[898])))));
return UNDEF;
}
static V w235(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b235(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b236(V *E, float h_1498, float r_1499) {
V o_1500 = js_arr(nullptr, 0); (void)o_1500;
{ int i_1501 = 0; (void)i_1501; for (; ((i_1501 <= 8)); i_1501++) { float a_1502 = ((((float)(i_1501) / (float)(8)) * PI_802) / (float)(2)); (void)a_1502;
(void)js_mcall(o_1500, W[431], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_1502) * h_1498))), N(((r_1499 * num(E[1])) * mx(0.04f, powr(cosf(a_1502), 0.75f)))) }), 2) })); } }
(void)b151(E[2], o_1500, E[3]);
return UNDEF;
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b237(V *E, V x_1507, V i_1508) {
V t_1509 = js_mcall(E[0], W[652], M_none, 3, Vs({ x_1507, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_1508)), N((1.05f * num(E[2]))) })); (void)t_1509;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(t_1509, 0), idx(t_1509, 1) }));
return UNDEF;
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b238(V *E) {
return (1.62f * num(E[0]));
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238(E)); }
/* a function, avatar-draw.js:221 */
static float b239(V *E, float a_1512) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_1512))));
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b240(V *E, float a_1513) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_1513)))) * num(E[0]));
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b241(V *E, V a_1514) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_1514)), (float)(2))));
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b242(V *E, V t_1518) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ N(((num(idx(t_1518, 0)) * num(E[1])) * (float)((tru(get(E[0], W[654], &C[908])) ? (-1) : 1)))), N(((num(idx(t_1518, 1)) * num(E[1])) + 0.02f)) }));
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b243(V *E, V t_1532) {
return ({ V t_2193 = E[0]; V t_2194 = ({ V t_2195 = js_arr(nullptr, 0); js_push_all(t_2195, t_1532); t_2195; }); js_mcall(t_2193, W[652], M_none, t_2194.o->n, t_2194.o->v); });
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b244(V q_1533, V t_1534) {
return js_add(q_1533, idx(t_1534, 2));
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b245(V a_1535, V b_1536) {
return (num(idx(a_1535, 0)) - num(idx(b_1536, 0)));
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b247(V *E, V q_1539) {
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(q_1539, 0), idx(q_1539, 1) }));
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b246(V *E, V p_2196) {
V front_1537 = idx(p_2196, 0); (void)front_1537; V f_1538 = idx(p_2196, 1); (void)f_1538; return b129(js_mcall(f_1538, W[81], M_map, 1, Vs({ js_fn(w247, Vs({ E[0] }), 1) })), (tru(front_1537) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[650], &C[910])))));
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b248(V *E) {
if ((tru(E[0]))) { (void)b186(1.3f, 0.45f);
set(g_815, W[645], E[1], &C[912]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } else { (void)b130(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248(E)); }
/* a function, avatar-draw.js:231 */
static V b249(V *E, V t_1554) {
V p_1555 = js_mcall(E[0], W[652], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_1554, 0)))), idx(t_1554, 1), idx(t_1554, 2) })); (void)p_1555;
return js_mcall(E[0], W[651], M_none, 2, Vs({ idx(p_1555, 0), idx(p_1555, 1) }));
return UNDEF;
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b250(V *E, V t_1574) {
return ({ V t_2219 = E[0]; V t_2220 = ({ V t_2221 = js_arr(nullptr, 0); js_push_all(t_2221, t_1574); t_2221; }); js_mcall(t_2219, W[651], M_none, t_2220.o->n, t_2220.o->v); });
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b251(V *E, V t_1578) {
return js_mcall(E[0], W[653], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_1578, 0))) * num(E[2]))), idx(t_1578, 1), idx(t_1578, 2) }));
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b135(V *E, V j_942) {
return js_add(idx(E[0], j_942), ((num(idx(E[0], j_942)) - (num(js_add(idx(E[1], j_942), idx(E[2], j_942))) / (float)(2))) * num(E[3])));
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static float b136(V *E, V j_946) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_946))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_946)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_946))));
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b134(V a_935, V e_936, V b_937, float n_938, float k_939) {
V c_940 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[81], M_map, 1, Vs({ js_fn(w135, Vs({ e_936, a_935, b_937, val(k_939) }), 4) })); (void)c_940;
V o_941 = js_arr(nullptr, 0); (void)o_941;
{ int i_943 = 0; (void)i_943; for (; (((float)(i_943) <= n_938)); i_943++) { float t_944 = ((float)(i_943) / n_938); (void)t_944;
float u_945 = ((float)(1) - t_944); (void)u_945;
(void)js_mcall(o_941, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[81], M_map, 1, Vs({ js_fn(w136, Vs({ val(u_945), a_935, val(t_944), c_940, b_937 }), 5) })) })); } }
return o_941;
return UNDEF;
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b252(V a_1580) {
return b157(num(a_1580), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b253(V *E, V p_2236) {
V x_1587 = idx(p_2236, 0); (void)x_1587; V y_1588 = idx(p_2236, 1); (void)y_1588; V w_1589 = idx(p_2236, 2); (void)w_1589; return js_mcall(E[0], W[652], M_none, 3, Vs({ N((num(x_1587) * num(E[1]))), N(((num(y_1588) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_1589) * num(E[1]))) }));
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b229(V B_1452, V H_1453, V back_1454) {
V kind_1455 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1452, W[561], &C[887]), S(W[103]) })); (void)kind_1455;
if ((eq(kind_1455, S(W[96])))) { return UNDEF; }
V c_1456 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1452, W[561], &C[888]), S(W[103]) })); (void)c_1456;
V z_1457 = b126(get(B_1452, W[561], &C[889]), S(W[103]), c_1456); (void)z_1457;
V s_1458 = js_call(mix_800, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_1452, W[561], &C[890]), W[103], &C[891]), W[23], &C[892]) })); (void)s_1458;
V tall_1459 = js_call(mix_800, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_1452, W[561], &C[893]), W[103], &C[894]), W[23], &C[895]) })); (void)tall_1459;
V band_1460 = ({ auto t_2188 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(B_1452, W[561], &C[896]), S(W[103]) })); tru(t_2188) ? t_2188 : b124(c_1456, N(0.3f)); }); (void)band_1460;
float y0_1461 = 0.44f; (void)y0_1461;
V Rr_1462 = js_fn(w230, Vs({ s_1458 }), 1); (void)Rr_1462;
V badge_1463 = js_fn(w231, Vs({ H_1453 }), 1); (void)badge_1463;
V peak_1464 = js_fn(w233, Vs({ s_1458, val(y0_1461), H_1453 }), 3); (void)peak_1464;
V brim_1465 = js_fn(w235, Vs({ H_1453 }), 1); (void)brim_1465;
V dome_1466 = js_fn(w236, Vs({ val(y0_1461), s_1458, H_1453, c_1456 }), 4); (void)dome_1466;
int m_1467 = ((eq(kind_1455, S(W[310]))) ? (-1) : 1); (void)m_1467;
bool peakBack_1468 = (((float)(m_1467) * num(idx(get(H_1453, W[583], &C[899]), 2))) < (-0.05f)); (void)peakBack_1468;
if (((js_retest("ap", kind_1455)) && (js_retest("Baseball|backwards", kind_1455)))) { V p_1503 = b121(c_1456, z_1457, N(0.28f)); (void)p_1503;
if (tru(back_1454)) { if ((peakBack_1468)) { (void)js_call(peak_1464, 2, Vs({ N((float)(m_1467)), p_1503 })); }
return UNDEF; }
(void)js_call(dome_1466, 1, Vs({ N(0.82f) }));
V top_1504 = js_mcall(H_1453, W[652], M_none, 3, Vs({ N((float)(0)), N((y0_1461 + 0.84f)), N((float)(0)) })); (void)top_1504;
V o_1505 = js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(top_1504, 0), idx(top_1504, 1) })); (void)o_1505;
(void)b130(idx(o_1505, 0), idx(o_1505, 1), N((0.07f * num(get(H_1453, W[650], &C[900])))), p_1503);
if (((m_1467 > 0))) { (void)js_call(badge_1463, 5, Vs({ N((y0_1461 + 0.4f)), N((0.23f * num(s_1458))), N(1.f), z_1457, c_1456 })); } else { if (((num(idx(get(H_1453, W[583], &C[901]), 2)) > (float)(0)))) { V q_1506 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[81], M_map, 1, Vs({ js_fn(w237, Vs({ H_1453, val(y0_1461), s_1458 }), 3) })); (void)q_1506;
(void)b129(q_1506, idx(get(get(P_791, W[402], &C[902]), W[223], &C[903]), get(get(get(B_1452, W[561], &C[904]), W[73], &C[905]), W[71], &C[906])), UNDEF); } }
if (!(peakBack_1468)) { (void)js_call(peak_1464, 2, Vs({ N((float)(m_1467)), p_1503 })); }
return UNDEF; }
if (tru(back_1454)) { if (((eq(kind_1455, S(W[320]))) || (eq(kind_1455, S(W[319]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_1455, S(W[311])))) { (void)js_call(dome_1466, 2, Vs({ N((0.88f * num(tall_1459))), N(1.13f) }));
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.1f)), N((1.16f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.22f)), N((1.17f * num(s_1458))) }), 2) }), 2), band_1460);
V q_1510 = js_mcall(H_1453, W[652], M_none, 3, Vs({ N((float)(0)), N((y0_1461 + (0.98f * num(tall_1459)))), N((float)(0)) })); (void)q_1510;
V o_1511 = js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(q_1510, 0), idx(q_1510, 1) })); (void)o_1511;
(void)b130(idx(o_1511, 0), idx(o_1511, 1), N(((0.22f * num(s_1458)) * num(get(H_1453, W[650], &C[907])))), z_1457); }
if ((eq(kind_1455, S(W[312])))) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.02f)), N((1.62f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.05f)), N((1.62f * num(s_1458))) }), 2) }), 2), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.04f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (1.15f * num(tall_1459)))), N((1.12f * num(s_1458))) }), 2) }), 2), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 + 0.06f)), N((1.05f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.3f)), N((1.06f * num(s_1458))) }), 2) }), 2), z_1457); }
if ((eq(kind_1455, S(W[313])))) { (void)js_call(brim_1465, 3, Vs({ js_fn(w238, Vs({ s_1458 }), 1), js_fn(w239, Vs({ val(y0_1461) }), 1), c_1456 }));
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.08f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (0.6f * num(tall_1459)))), N((0.92f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (0.76f * num(tall_1459)))), N((0.7f * num(s_1458))) }), 2) }), 3), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 + 0.05f)), N((1.08f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.26f)), N((1.03f * num(s_1458))) }), 2) }), 2), band_1460); }
if ((eq(kind_1455, S(W[314])))) { (void)js_call(brim_1465, 3, Vs({ js_fn(w240, Vs({ s_1458 }), 1), js_fn(w241, Vs({ val(y0_1461) }), 1), c_1456 }));
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.06f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (0.62f * num(tall_1459)))), N((0.9f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (0.8f * num(tall_1459)))), N((0.6f * num(s_1458))) }), 2) }), 3), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 + 0.04f)), N((1.07f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.2f)), N((1.03f * num(s_1458))) }), 2) }), 2), band_1460); }
if ((eq(kind_1455, S(W[315])))) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.72f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.06f)), N((1.72f * num(s_1458))) }), 2) }), 2), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.04f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (0.55f * num(tall_1459)))), N((1.02f * num(s_1458))) }), 2) }), 2), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 + 0.07f)), N((1.05f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.28f)), N((1.05f * num(s_1458))) }), 2) }), 2), z_1457); }
if ((eq(kind_1455, S(W[316])))) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 + 0.1f)), N((1.1f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + (0.72f * num(tall_1459)))), N((0.94f * num(s_1458))) }), 2) }), 2), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.2f)), N((1.42f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.16f)), N((1.1f * num(s_1458))) }), 2) }), 2), b121(c_1456, z_1457, N(0.14f))); }
if ((eq(kind_1455, S(W[317])))) { V q_1515 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_1461) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_1461 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_1461 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_1461 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_1461 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_1461 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_1461 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_1461 + 0.02f)) }), 2) }), 8), W[81], M_map, 1, Vs({ js_fn(w242, Vs({ H_1453, s_1458 }), 2) })); (void)q_1515;
(void)b129(b155(q_1515, (float)(4)), c_1456, UNDEF);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.06f)), N((1.07f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.08f)), N((1.07f * num(s_1458))) }), 2) }), 2), band_1460);
V a_1516 = js_mcall(H_1453, W[651], M_none, 2, Vs({ N(0.08f), N((y0_1461 + (0.84f * num(s_1458)))) })); (void)a_1516;
V b_1517 = js_mcall(H_1453, W[651], M_none, 2, Vs({ N(0.14f), N((y0_1461 + (1.f * num(s_1458)))) })); (void)b_1517;
(void)b128(js_arr(Vs({ a_1516, b_1517 }), 2), N((0.09f * num(get(H_1453, W[650], &C[909])))), c_1456, UNDEF); }
if ((eq(kind_1455, S(W[318])))) { float r_1519 = (0.86f * num(s_1458)); (void)r_1519;
int N_1520 = 10; (void)N_1520;
float lo_1521 = (y0_1461 + 0.22f); (void)lo_1521;
V o_1522 = js_arr(nullptr, 0); (void)o_1522;
{ V l_2190 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2190.t != T_OBJ || l_2190.o->kind != K_ARR) js_bad("for of"); else for (int i_2191 = 0; i_2191 < l_2190.o->n; i_2191++) { V w_1523 = l_2190.o->v[i_2191]; (void)w_1523; { V p_1524 = js_arr(nullptr, 0); (void)p_1524;
{ int i_1527 = 0; (void)i_1527; for (; ((i_1527 <= N_1520)); i_1527++) { float a_1528 = ((((float)(i_1527) / (float)(N_1520)) * PI_802) + (tru(w_1523) ? (float)(0) : PI_802)); (void)a_1528;
float aa_1529 = (a_1528 - (PI_802 / (float)(2))); (void)aa_1529;
(void)js_mcall(p_1524, W[431], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_1529) * r_1519)), N(((lo_1521 + (0.32f * num(tall_1459))) + (tru((i_1527 % 2)) ? (0.34f * num(tall_1459)) : (float)(0)))), N((cosf(aa_1529) * r_1519)) }), 3) })); } }
{ int i_1530 = N_1520; (void)i_1530; for (; ((i_1530 >= 0)); i_1530--) { float aa_1531 = (((((float)(i_1530) / (float)(N_1520)) * PI_802) + (tru(w_1523) ? (float)(0) : PI_802)) - (PI_802 / (float)(2))); (void)aa_1531;
(void)js_mcall(p_1524, W[431], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_1531) * r_1519)), N(lo_1521), N((cosf(aa_1531) * r_1519)) }), 3) })); } }
V f_1525 = js_mcall(p_1524, W[81], M_map, 1, Vs({ js_fn(w243, Vs({ H_1453 }), 1) })); (void)f_1525;
bool front_1526 = (num(js_mcall(f_1525, W[715], M_reduce, 2, Vs({ js_fn(w244, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_1526;
(void)js_mcall(o_1522, W[431], M_push, 1, Vs({ js_arr(Vs({ B(front_1526), f_1525 }), 2) })); } } }
(void)js_mcall(js_mcall(o_1522, W[716], M_sort, 1, Vs({ js_fn(w245, nullptr, 0) })), W[717], M_forEach, 1, Vs({ js_fn(w246, Vs({ H_1453, c_1456, band_1460 }), 3) }));
{ V l_2197 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_2197.t != T_OBJ || l_2197.o->kind != K_ARR) js_bad("for of"); else for (int i_2198 = 0; i_2198 < l_2197.o->n; i_2198++) { V a_1540 = l_2197.o->v[i_2198]; (void)a_1540; { V q_1541 = js_mcall(H_1453, W[652], M_none, 3, Vs({ N((sinf(num(a_1540)) * r_1519)), N((lo_1521 + 0.16f)), N(((cosf(num(a_1540)) * r_1519) * 1.02f)) })); (void)q_1541;
if (((num(idx(q_1541, 2)) > 0.1f))) { V p_1542 = js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(q_1541, 0), idx(q_1541, 1) })); (void)p_1542;
(void)b130(idx(p_1542, 0), idx(p_1542, 1), N((0.075f * num(get(H_1453, W[650], &C[911])))), (tru(a_1540) ? S(W[102]) : S(W[215]))); } } } } }
if (((eq(kind_1455, S(W[319]))) || (eq(kind_1455, S(W[320]))))) { bool wz_1543 = eq(kind_1455, S(W[320])); (void)wz_1543;
float h_1544 = (((wz_1543) ? 1.75f : 1.15f) * num(tall_1459)); (void)h_1544;
float r_1545 = ((wz_1543) ? 1.06f : 0.66f); (void)r_1545;
float lo_1546 = ((wz_1543) ? y0_1461 : 0.78f); (void)lo_1546;
if ((wz_1543)) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.04f)), N((1.7f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.03f)), N((1.7f * num(s_1458))) }), 2) }), 2), c_1456); }
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(lo_1546), N((r_1545 * num(s_1458))) }), 2), js_arr(Vs({ N((lo_1546 + (h_1544 * 0.5f))), N(((r_1545 * num(s_1458)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_1546 + h_1544)), N(0.03f) }), 2) }), 3), c_1456);
if ((wz_1543)) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((lo_1546 + 0.04f)), N((1.06f * num(s_1458))) }), 2), js_arr(Vs({ N((lo_1546 + 0.24f)), N((0.95f * num(s_1458))) }), 2) }), 2), z_1457); }
{ V l_2200 = ((wz_1543) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_2200.t != T_OBJ || l_2200.o->kind != K_ARR) js_bad("for of"); else for (int i_2201 = 0; i_2201 < l_2200.o->n; i_2201++) { V t_2202 = l_2200.o->v[i_2201]; V x_1547 = idx(t_2202, 0); (void)x_1547; V y_1548 = idx(t_2202, 1); (void)y_1548; { (void)b145(H_1453, N((num(x_1547) * r_1545)), N((lo_1546 + ((num(y_1548) * h_1544) * 0.75f))), 0.1f, js_fn(w248, Vs({ val(wz_1543), z_1457 }), 2), N(0.55f)); } } }
if (!(wz_1543)) { V q_1549 = js_mcall(H_1453, W[652], M_none, 3, Vs({ N((float)(0)), N((lo_1546 + h_1544)), N((float)(0)) })); (void)q_1549;
V o_1550 = js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(q_1549, 0), idx(q_1549, 1) })); (void)o_1550;
(void)b130(idx(o_1550, 0), idx(o_1550, 1), N((0.16f * num(get(H_1453, W[650], &C[913])))), z_1457); } }
if ((eq(kind_1455, S(W[321])))) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_1458), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_1458)))), N((0.97f * powr(num(s_1458), 0.3f))) }), 2) }), 2), c_1456); }
if ((eq(kind_1455, S(W[322])))) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.02f)), N((1.34f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.06f)), N((1.3f * num(s_1458))) }), 2) }), 2), c_1456);
(void)js_call(dome_1466, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_2203 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_2203.t != T_OBJ || l_2203.o->kind != K_ARR) js_bad("for of"); else for (int i_2204 = 0; i_2204 < l_2203.o->n; i_2204++) { V x_1551 = l_2203.o->v[i_2204]; (void)x_1551; { if (((num(idx(get(H_1453, W[583], &C[914]), 2)) > 0.1f))) { (void)({ auto a_2206 = js_arr(Vs({ js_mcall(H_1453, W[653], M_none, 3, Vs({ x_1551, N((y0_1461 + 0.2f)), N(1.05f) })), js_mcall(H_1453, W[653], M_none, 3, Vs({ N((num(x_1551) * 0.9f)), N(((y0_1461 + 0.86f) - (fabsf(num(x_1551)) * 0.3f))), N(0.45f) })) }), 2); auto a_2207 = N((0.12f * num(get(H_1453, W[650], &C[915])))); auto a_2208 = b121(c_1456, z_1457, N(0.25f)); auto a_2209 = UNDEF; b128(a_2206, a_2207, a_2208, a_2209); }); } } } } }
if ((eq(kind_1455, S(W[324])))) { (void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 + 0.28f)), N((1.06f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.52f)), N(((1.38f * num(s_1458)) * (0.8f + (0.2f * num(tall_1459))))) }), 2), js_arr(Vs({ N((y0_1461 + 0.7f)), N((1.2f * num(s_1458))) }), 2) }), 3), c_1456);
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.08f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.3f)), N((1.08f * num(s_1458))) }), 2) }), 2), band_1460);
(void)js_call(badge_1463, 4, Vs({ N((y0_1461 + 0.5f)), N((0.17f * num(s_1458))), N(1.1f), z_1457 }));
if (!(peakBack_1468)) { (void)js_call(peak_1464, 2, Vs({ N((float)(1)), DARK_805 })); } }
if ((eq(kind_1455, S(W[325])))) { { V l_2210 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2210.t != T_OBJ || l_2210.o->kind != K_ARR) js_bad("for of"); else for (int i_2211 = 0; i_2211 < l_2210.o->n; i_2211++) { V m_1552 = l_2210.o->v[i_2211]; (void)m_1552; { V q_1553 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_1459)))), N((-0.1f)) }), 3) }), 3), W[81], M_map, 1, Vs({ js_fn(w249, Vs({ H_1453, m_1552 }), 2) })); (void)q_1553;
(void)b128(q_1553, N(((0.36f * num(s_1458)) * num(get(H_1453, W[650], &C[916])))), c_1456, UNDEF);
if (((num(idx(get(H_1453, W[583], &C[917]), 2)) > (float)(0)))) { (void)b128(js_arr(Vs({ idx(q_1553, 1), idx(q_1553, 2) }), 2), N(((0.15f * num(s_1458)) * num(get(H_1453, W[650], &C[918])))), (((eq(z_1457, DARK_805)) || (eq(z_1457, PALE_807))) ? S(W[220]) : z_1457), UNDEF); } } } } }
if ((eq(kind_1455, S(W[326])))) { { int i_1556 = 0; (void)i_1556; for (; ((i_1556 < 12)); i_1556++) { float a_1557 = (((float)(i_1556) / (float)(12)) * TAU_803); (void)a_1557;
V q_1558 = js_mcall(H_1453, W[652], M_none, 3, Vs({ N((sinf(a_1557) * 0.92f)), N(0.55f), N((cosf(a_1557) * 0.92f)) })); (void)q_1558;
if (((num(idx(q_1558, 2)) < (-0.1f)))) { continue; }
V o_1559 = js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(q_1558, 0), idx(q_1558, 1) })); (void)o_1559;
float k_1560 = (((tru((i_1556 % 2)) ? 0.2f : 0.15f) * num(s_1458)) * num(get(H_1453, W[650], &C[919]))); (void)k_1560;
V col_1561 = (tru((i_1556 % 2)) ? c_1456 : b121(c_1456, PALE_807, N(0.55f))); (void)col_1561;
{ int j_1562 = 0; (void)j_1562; for (; ((j_1562 < 5)); j_1562++) { (void)b130(js_add(idx(o_1559, 0), ((cosf(((float)(j_1562) * 1.257f)) * k_1560) * 0.7f)), js_add(idx(o_1559, 1), ((sinf(((float)(j_1562) * 1.257f)) * k_1560) * 0.7f)), N((k_1560 * 0.55f)), col_1561); } }
(void)b130(idx(o_1559, 0), idx(o_1559, 1), N((k_1560 * 0.45f)), ((eq(z_1457, DARK_805)) ? S(W[218]) : z_1457)); } } }
if ((eq(kind_1455, S(W[327])))) { (void)js_call(dome_1466, 1, Vs({ N(0.8f) }));
(void)js_call(peak_1464, 2, Vs({ N((float)(1)), z_1457 }));
float a_1563 = ((num(({ auto t_2213 = get(B_1452, W[72], &C[920]); tru(t_2213) ? t_2213 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_2214 = idx(idx(get(B_1452, W[558], &C[921]), get(I_793, W[607], &C[922])), 1); tru(t_2214) ? t_2214 : N((float)(0)); })) * (float)(3))); (void)a_1563;
V t_1564 = js_arr(Vs({ N(((cosf(a_1563) * 0.62f) * num(s_1458))), N((y0_1461 + 1.02f)), N(((sinf(a_1563) * 0.62f) * num(s_1458))) }), 3); (void)t_1564;
V n_1565 = js_mcall(H_1453, W[653], M_none, 3, Vs({ N((float)(0)), N((y0_1461 + 0.8f)), N((float)(0)) })); (void)n_1565;
V k_1566 = js_mcall(H_1453, W[653], M_none, 3, Vs({ N((float)(0)), N((y0_1461 + 1.02f)), N((float)(0)) })); (void)k_1566;
(void)b128(js_arr(Vs({ n_1565, k_1566 }), 2), N((0.07f * num(get(H_1453, W[650], &C[923])))), DARK_805, UNDEF);
(void)b128(js_arr(Vs({ js_mcall(H_1453, W[653], M_none, 3, Vs({ N((-num(idx(t_1564, 0)))), idx(t_1564, 1), N((-num(idx(t_1564, 2)))) })), ({ V t_2215 = H_1453; V t_2216 = ({ V t_2217 = js_arr(nullptr, 0); js_push_all(t_2217, t_1564); t_2217; }); js_mcall(t_2215, W[653], M_none, t_2216.o->n, t_2216.o->v); }) }), 2), N((0.15f * num(get(H_1453, W[650], &C[924])))), z_1457, UNDEF); }
if ((eq(kind_1455, S(W[328])))) { V o_1567 = js_arr(nullptr, 0); (void)o_1567;
{ int i_1568 = 0; (void)i_1568; for (; ((i_1568 < 28)); i_1568++) { float a_1569 = (((float)(i_1568) / (float)(28)) * TAU_803); (void)a_1569;
(void)js_mcall(o_1567, W[431], M_push, 1, Vs({ js_mcall(H_1453, W[653], M_none, 3, Vs({ N(((sinf(a_1569) * 0.8f) * num(s_1458))), N(((1.45f + (0.06f * sinf((num(({ auto t_2218 = get(B_1452, W[72], &C[925]); tru(t_2218) ? t_2218 : N((float)(0)); })) * (float)(3))))) + (cosf(a_1569) * 0.16f))), N(((cosf(a_1569) * 0.8f) * num(s_1458))) })) })); } }
(void)b128(o_1567, N((0.13f * num(get(H_1453, W[650], &C[926])))), c_1456, N((float)(1))); }
if ((eq(kind_1455, S(W[329])))) { float h_1570 = (1.05f * num(tall_1459)); (void)h_1570;
float sw_1571 = (mx((-0.7f), mn(0.7f, (tru(get(B_1452, W[563], &C[927])) ? ((-num(idx(idx(get(B_1452, W[563], &C[928]), get(I_793, W[607], &C[929])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_1571;
V o_1572 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_1458))), N((y0_1461 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_1458))), N((y0_1461 + (0.62f * h_1570))) }), 2), js_arr(Vs({ N((sw_1571 * 0.5f)), N((y0_1461 + (h_1570 * 1.1f))) }), 2), js_arr(Vs({ N((sw_1571 * 1.6f)), N((y0_1461 + (h_1570 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_1458))), N((y0_1461 + (0.5f * h_1570))) }), 2), js_arr(Vs({ N((1.08f * num(s_1458))), N((y0_1461 + 0.1f)) }), 2) }), 6), W[81], M_map, 1, Vs({ js_fn(w250, Vs({ H_1453 }), 1) })); (void)o_1572;
(void)b129(b155(o_1572, (float)(4)), c_1456, N((0.06f * num(get(H_1453, W[650], &C[930])))));
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.08f)), N((1.14f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.2f)), N((1.14f * num(s_1458))) }), 2) }), 2), ((eq(z_1457, DARK_805)) ? PALE_807 : z_1457));
V p_1573 = js_mcall(H_1453, W[651], M_none, 2, Vs({ N((sw_1571 * 1.7f)), N((y0_1461 + (h_1570 * 0.62f))) })); (void)p_1573;
(void)b130(idx(p_1573, 0), idx(p_1573, 1), N(((0.2f * num(s_1458)) * num(get(H_1453, W[650], &C[931])))), ((eq(z_1457, DARK_805)) ? PALE_807 : z_1457)); }
if ((eq(kind_1455, S(W[330])))) { { V l_2222 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2222.t != T_OBJ || l_2222.o->kind != K_ARR) js_bad("for of"); else for (int i_2223 = 0; i_2223 < l_2222.o->n; i_2223++) { V m_1575 = l_2222.o->v[i_2223]; (void)m_1575; { V q_1576 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_1461 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_1461 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_1461 + 0.6f) + (0.45f * num(tall_1459)))), N((float)(0)) }), 3) }), 3), W[81], M_map, 1, Vs({ js_fn(w251, Vs({ H_1453, m_1575, s_1458 }), 3) })); (void)q_1576;
V e_1577 = ({ auto a_2228 = ({ V t_2225 = js_arr(nullptr, 0); js_push_all(t_2225, js_mcall(idx(q_1576, 0), W[676], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_2225, N((float)(0))); t_2225; }); auto a_2229 = ({ V t_2226 = js_arr(nullptr, 0); js_push_all(t_2226, js_mcall(idx(q_1576, 1), W[676], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_2226, N((float)(0))); t_2226; }); auto a_2230 = ({ V t_2227 = js_arr(nullptr, 0); js_push_all(t_2227, js_mcall(idx(q_1576, 2), W[676], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_2227, N((float)(0))); t_2227; }); auto a_2231 = (float)(8); auto a_2232 = 0.6f; b134(a_2228, a_2229, a_2230, a_2231, a_2232); }); (void)e_1577;
{ int i_1579 = 1; (void)i_1579; for (; (((float)(i_1579) < js_len(e_1577))); i_1579++) { (void)b128(js_arr(Vs({ idx(e_1577, (i_1579 - 1)), idx(e_1577, i_1579) }), 2), N(((0.34f * num(get(H_1453, W[650], &C[932]))) * ((float)(1) - (((float)(i_1579) / js_len(e_1577)) * 0.75f)))), ((eq(z_1457, DARK_805)) ? PALE_807 : z_1457), UNDEF); } } } } }
(void)js_call(dome_1466, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N((y0_1461 - 0.03f)), N((1.13f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.16f)), N((1.13f * num(s_1458))) }), 2) }), 2), b124(c_1456, N(0.3f))); }
if ((eq(kind_1455, S(W[331])))) { (void)js_call(dome_1466, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b146(H_1453, js_fn(w252, nullptr, 0), (1.17f * powr(num(s_1458), 0.5f)), c_1456, UNDEF);
{ V l_2233 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_2233.t != T_OBJ || l_2233.o->kind != K_ARR) js_bad("for of"); else for (int i_2234 = 0; i_2234 < l_2233.o->n; i_2234++) { V x_1581 = l_2233.o->v[i_2234]; (void)x_1581; { V o_1582 = js_arr(nullptr, 0); (void)o_1582;
{ int i_1583 = 0; (void)i_1583; for (; ((i_1583 <= 10)); i_1583++) { V a_1584 = js_call(mix_800, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_1583) / (float)(10))) })); (void)a_1584;
V q_1585 = js_mcall(H_1453, W[652], M_none, 3, Vs({ x_1581, N((cosf(num(a_1584)) * 1.22f)), N((sinf(num(a_1584)) * 1.22f)) })); (void)q_1585;
if (((num(idx(q_1585, 2)) > (float)(0)))) { (void)js_mcall(o_1582, W[431], M_push, 1, Vs({ js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(q_1585, 0), idx(q_1585, 1) })) })); } } }
(void)b128(o_1582, N((0.1f * num(get(H_1453, W[650], &C[933])))), z_1457, UNDEF); } } } }
if ((eq(kind_1455, S(W[323])))) { V q_1586 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[81], M_map, 1, Vs({ js_fn(w253, Vs({ H_1453, s_1458, tall_1459 }), 3) })); (void)q_1586;
{ V l_2237 = q_1586; if (l_2237.t != T_OBJ || l_2237.o->kind != K_ARR) js_bad("for of"); else for (int i_2238 = 0; i_2238 < l_2237.o->n; i_2238++) { V t_1590 = l_2237.o->v[i_2238]; (void)t_1590; { V o_1591 = js_mcall(H_1453, W[651], M_none, 2, Vs({ idx(t_1590, 0), idx(t_1590, 1) })); (void)o_1591;
(void)b130(idx(o_1591, 0), idx(o_1591, 1), N(((0.56f * num(s_1458)) * num(get(H_1453, W[650], &C[934])))), c_1456); } } }
(void)b151(H_1453, js_arr(Vs({ js_arr(Vs({ N(y0_1461), N((1.02f * num(s_1458))) }), 2), js_arr(Vs({ N((y0_1461 + 0.55f)), N((1.05f * num(s_1458))) }), 2) }), 2), b121(c_1456, z_1457, N(0.1f))); }
return UNDEF;
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b255(V *E, float v_1606) {
return (v_1606 * num(get(E[0], W[556], &C[944])));
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b256(V *E, V v_1607) {
return js_call(add_794, 3, Vs({ idx(E[0], get(I_793, W[605], &C[945])), js_call(sub_795, 2, Vs({ idx(E[0], get(I_793, W[606], &C[946])), idx(E[0], get(I_793, W[605], &C[947])) })), v_1607 }));
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b257(V *E, V v_1608) {
V k_1609 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_1609;
V x_1610 = js_call(cl_801, 3, Vs({ v_1608, N((float)(0)), N((float)(1)) })); (void)x_1610;
int i_1611 = 0; (void)i_1611;
while ((((i_1611 < 2)) && ((num(idx(k_1609, (i_1611 + 1))) < num(x_1610))))) { (void)i_1611++; }
float t_1612 = ((num(x_1610) - num(idx(k_1609, i_1611))) / (num(idx(k_1609, (i_1611 + 1))) - num(idx(k_1609, i_1611)))); (void)t_1612;
return js_call(mix_800, 3, Vs({ idx(E[0], i_1611), idx(E[0], (i_1611 + 1)), N(((t_1612 * t_1612) * ((float)(3) - ((float)(2) * t_1612)))) }));
return UNDEF;
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b258(V *E, float v_1613) {
return js_call(unit_797, 2, Vs({ js_call(add_794, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_1613)), N((num(idx(E[0], 1)) * v_1613)), N((num(idx(E[0], 2)) * v_1613)) }), 3), E[1], N(((float)(1) - v_1613)) })), E[0] }));
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b259(V *E, V v_1614, V a_1615, V more_1616) {
if (more_1616.t == T_UNDEF) more_1616 = N((float)(0)); V R_1617 = js_call(E[0], 1, Vs({ js_call(cl_801, 1, Vs({ v_1614 })) })); (void)R_1617;
V Z_1618 = js_arr(Vs({ N(((num(idx(R_1617, 1)) * num(idx(E[1], 2))) - (num(idx(R_1617, 2)) * num(idx(E[1], 1))))), N(((num(idx(R_1617, 2)) * num(idx(E[1], 0))) - (num(idx(R_1617, 0)) * num(idx(E[1], 2))))), N(((num(idx(R_1617, 0)) * num(idx(E[1], 1))) - (num(idx(R_1617, 1)) * num(idx(E[1], 0))))) }), 3); (void)Z_1618;
V w_1619 = js_add(js_call(E[2], 1, Vs({ v_1614 })), more_1616); (void)w_1619;
return js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ js_call(E[3], 1, Vs({ v_1614 })), R_1617, N((sinf(num(a_1615)) * num(w_1619))) })), Z_1618, N(((cosf(num(a_1615)) * num(w_1619)) * num(E[4]))) }));
return UNDEF;
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b254(V B_1592) {
V F_1593 = js_mcall(B_1592, W[604], M_none, 0, nullptr); (void)F_1593;
V D_1594 = get(B_1592, W[562], &C[935]); (void)D_1594;
V q_1595 = get(B_1592, W[558], &C[936]); (void)q_1595;
V r_1596 = get(get(F_1593, W[333], &C[937]), W[427], &C[938]); (void)r_1596;
V f_1597 = get(get(F_1593, W[333], &C[939]), W[583], &C[940]); (void)f_1597;
V u_1598 = get(get(F_1593, W[333], &C[941]), W[581], &C[942]); (void)u_1598;
V H_1599 = js_mcall(get(D_1594, W[555], &C[943]), W[81], M_map, 1, Vs({ js_fn(w255, Vs({ D_1594 }), 1) })); (void)H_1599;
float deep_1600 = 0.62f; (void)deep_1600;
V C_1601 = js_fn(w256, Vs({ q_1595 }), 1); (void)C_1601;
V half_1602 = js_fn(w257, Vs({ H_1599 }), 1); (void)half_1602;
V hr_1603 = get(get(F_1593, W[553], &C[948]), W[427], &C[949]); (void)hr_1603;
V turn_1604 = js_fn(w258, Vs({ r_1596, hr_1603 }), 2); (void)turn_1604;
V skin_1605 = js_fn(w259, Vs({ turn_1604, u_1598, half_1602, C_1601, val(deep_1600) }), 5); (void)skin_1605;
return js_objlit(KT[224], Vs({ F_1593, D_1594, C_1601, half_1602, skin_1605, f_1597, B((num(idx(f_1597, 2)) > 0.06f)), N(fabsf(num(idx(f_1597, 0)))) }), 8);
return UNDEF;
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:250 */
static float b262(V a_1624, V b_1625) {
return ({ auto t_2240 = (num(idx(a_1624, 0)) - num(idx(b_1625, 0))); tru(t_2240) ? t_2240 : (num(idx(a_1624, 1)) - num(idx(b_1625, 1))); });
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:250 */
static float b263(V o_1626, V a_1627, V b_1628) {
return (((num(idx(a_1627, 0)) - num(idx(o_1626, 0))) * (num(idx(b_1628, 1)) - num(idx(o_1626, 1)))) - ((num(idx(a_1627, 1)) - num(idx(o_1626, 1))) * (num(idx(b_1628, 0)) - num(idx(o_1626, 0)))));
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:250 */
static V b261(V p_1621) {
p_1621 = js_mcall(js_mcall(p_1621, W[676], M_slice, 0, nullptr), W[716], M_sort, 1, Vs({ js_fn(w262, nullptr, 0) }));
V c_1622 = js_fn(w263, nullptr, 0); (void)c_1622;
V h_1623 = js_arr(nullptr, 0); (void)h_1623;
{ V l_2241 = js_arr(Vs({ p_1621, js_mcall(js_mcall(p_1621, W[676], M_slice, 0, nullptr), W[660], M_reverse, 0, nullptr) }), 2); if (l_2241.t != T_OBJ || l_2241.o->kind != K_ARR) js_bad("for of"); else for (int i_2242 = 0; i_2242 < l_2241.o->n; i_2242++) { V l_1629 = l_2241.o->v[i_2242]; (void)l_1629; { float s_1630 = js_len(h_1623); (void)s_1630;
{ V l_2244 = l_1629; if (l_2244.t != T_OBJ || l_2244.o->kind != K_ARR) js_bad("for of"); else for (int i_2245 = 0; i_2245 < l_2244.o->n; i_2245++) { V q_1631 = l_2244.o->v[i_2245]; (void)q_1631; { while ((((js_len(h_1623) > (s_1630 + (float)(1)))) && ((num(js_call(c_1622, 3, Vs({ idx(h_1623, (js_len(h_1623) - (float)(2))), idx(h_1623, (js_len(h_1623) - (float)(1))), q_1631 }))) <= (float)(0))))) { (void)js_mcall(h_1623, W[720], M_pop, 0, nullptr); }
(void)js_mcall(h_1623, W[431], M_push, 1, Vs({ q_1631 })); } } }
(void)js_mcall(h_1623, W[720], M_pop, 0, nullptr); } } }
return h_1623;
return UNDEF;
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:252 */
static V b265(V *E, V v_1644) {
V l_1645 = js_arr(nullptr, 0); (void)l_1645;
{ int k_1646 = 0; (void)k_1646; for (; ((k_1646 < num(E[0]))); k_1646++) { (void)js_mcall(l_1645, W[431], M_push, 1, Vs({ b127(js_mcall(E[1], W[223], M_none, 3, Vs({ v_1644, N((((float)(k_1646) / (float)(num(E[0]))) * TAU_803)), N((num(E[2]) - (num(E[3]) / (float)(2)))) }))) })); } }
return l_1645;
return UNDEF;
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:251 */
static V b264(V T_1632, V v0_1633, V v1_1634, float more_1635, V c_1636, float round_1637) {
V a_1638 = b127(js_mcall(T_1632, W[719], M_none, 1, Vs({ v0_1633 }))); (void)a_1638;
V b_1639 = b127(js_mcall(T_1632, W[719], M_none, 1, Vs({ v1_1634 }))); (void)b_1639;
float d_1640 = hyp((num(idx(b_1639, 0)) - num(idx(a_1638, 0))), (num(idx(b_1639, 1)) - num(idx(a_1638, 1)))); (void)d_1640;
int N_1641 = 12; (void)N_1641;
V rim_1642 = js_fn(w265, Vs({ val(N_1641), T_1632, val(more_1635), val(round_1637) }), 4); (void)rim_1642;
if (((d_1640 > (((0.55f * fabsf((num(v1_1634) - num(v0_1633)))) * num(get(get(T_1632, W[562], &C[950]), W[550], &C[951]))) * num(S_816))))) { V n_1647 = js_arr(Vs({ N(((-(num(idx(b_1639, 1)) - num(idx(a_1638, 1)))) / d_1640)), N(((num(idx(b_1639, 0)) - num(idx(a_1638, 0))) / d_1640)) }), 2); (void)n_1647;
V l_1648 = js_arr(nullptr, 0); (void)l_1648;
V r_1649 = js_arr(nullptr, 0); (void)r_1649;
float M_1650 = mx((float)(2), rnd(((num(v1_1634) - num(v0_1633)) * (float)(12)))); (void)M_1650;
{ int i_1651 = 0; (void)i_1651; for (; (((float)(i_1651) <= M_1650)); i_1651++) { V p_1652 = js_call(rim_1642, 1, Vs({ js_call(mix_800, 3, Vs({ v0_1633, v1_1634, N(((float)(i_1651) / M_1650)) })) })); (void)p_1652;
V lo_1653 = idx(p_1652, 0); (void)lo_1653;
V hi_1654 = idx(p_1652, 0); (void)hi_1654;
{ V l_2247 = p_1652; if (l_2247.t != T_OBJ || l_2247.o->kind != K_ARR) js_bad("for of"); else for (int i_2248 = 0; i_2248 < l_2247.o->n; i_2248++) { V q_1655 = l_2247.o->v[i_2248]; (void)q_1655; { float k_1656 = ((num(idx(q_1655, 0)) * num(idx(n_1647, 0))) + (num(idx(q_1655, 1)) * num(idx(n_1647, 1)))); (void)k_1656;
if (((k_1656 < ((num(idx(lo_1653, 0)) * num(idx(n_1647, 0))) + (num(idx(lo_1653, 1)) * num(idx(n_1647, 1))))))) { lo_1653 = q_1655; }
if (((k_1656 > ((num(idx(hi_1654, 0)) * num(idx(n_1647, 0))) + (num(idx(hi_1654, 1)) * num(idx(n_1647, 1))))))) { hi_1654 = q_1655; } } } }
(void)js_mcall(l_1648, W[431], M_push, 1, Vs({ lo_1653 }));
(void)js_mcall(r_1649, W[431], M_push, 1, Vs({ hi_1654 })); } }
(void)b129(js_mcall(l_1648, W[496], M_concat, 1, Vs({ js_mcall(r_1649, W[660], M_reverse, 0, nullptr) })), c_1636, N((round_1637 * num(S_816))));
(void)b129(b261(js_call(rim_1642, 1, Vs({ v0_1633 }))), c_1636, N((round_1637 * num(S_816))));
(void)b129(b261(js_call(rim_1642, 1, Vs({ v1_1634 }))), c_1636, N((round_1637 * num(S_816))));
return UNDEF; }
V p_1643 = js_arr(nullptr, 0); (void)p_1643;
{ int i_1657 = 0; (void)i_1657; for (; ((i_1657 <= 6)); i_1657++) { V v_1658 = js_call(mix_800, 3, Vs({ v0_1633, v1_1634, N(((float)(i_1657) / (float)(6))) })); (void)v_1658;
V l_1659 = js_arr(nullptr, 0); (void)l_1659;
int n_1660 = 8; (void)n_1660;
{ int k_1661 = 0; (void)k_1661; for (; ((k_1661 < n_1660)); k_1661++) { (void)js_mcall(l_1659, W[431], M_push, 1, Vs({ b127(js_mcall(T_1632, W[223], M_none, 3, Vs({ v_1658, N((((float)(k_1661) / (float)(n_1660)) * TAU_803)), N((more_1635 - (round_1637 / (float)(2)))) }))) })); } }
(void)js_mcall(p_1643, W[431], M_push, 1, Vs({ l_1659 })); } }
{ int i_1662 = 0; (void)i_1662; for (; ((i_1662 < 6)); i_1662++) { (void)b129(b261(js_mcall(idx(p_1643, i_1662), W[496], M_concat, 1, Vs({ idx(p_1643, (i_1662 + 1)) }))), c_1636, N((round_1637 * num(S_816)))); } }
return UNDEF;
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:266 */
static V b267(V *E, V c_1673) {
return (tru(E[0]) ? b124(c_1673, N(0.12f)) : c_1673);
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:276 */
static V b272(V *E, V c_1720) {
return (tru(E[0]) ? b124(c_1720, N(0.12f)) : c_1720);
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b139(V *E, V v_956, V j_957) {
return js_call(mix_800, 3, Vs({ v_956, idx(idx(E[0], (num(E[1]) + (float)(1))), j_957), N(num(E[2])) }));
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b138(V *E, float t_953) {
float i_954 = mn((num(E[0]) - (float)(1)), floorf((t_953 * num(E[0])))); (void)i_954;
float k_955 = ((t_953 * num(E[0])) - i_954); (void)k_955;
(void)js_mcall(E[1], W[431], M_push, 1, Vs({ js_mcall(idx(E[2], i_954), W[81], M_map, 1, Vs({ js_fn(w139, Vs({ E[2], val(i_954), val(k_955) }), 3) })) }));
return UNDEF;
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b137(V p_947, V a_948, V b_949) {
float n_950 = (js_len(p_947) - (float)(1)); (void)n_950;
V o_951 = js_arr(nullptr, 0); (void)o_951;
V put_952 = js_fn(w138, Vs({ val(n_950), o_951, p_947 }), 3); (void)put_952;
(void)js_call(put_952, 1, Vs({ a_948 }));
{ int i_958 = 0; (void)i_958; for (; (((float)(i_958) <= n_950)); i_958++) { if ((((((float)(i_958) / n_950) > num(a_948))) && ((((float)(i_958) / n_950) < num(b_949))))) { (void)js_mcall(o_951, W[431], M_push, 1, Vs({ idx(p_947, i_958) })); } } }
(void)js_call(put_952, 1, Vs({ b_949 }));
return o_951;
return UNDEF;
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:279 */
static V b273(V p_1725) {
return b127(js_call(add_794, 3, Vs({ p_1725, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:276 */
static V b271(V *E, V b_1708) {
V k_1709 = idx(SHOE_871, js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1708, W[561], &C[978]), S(W[112]) }))); (void)k_1709;
V s_1710 = js_call(mix_800, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_1708, W[561], &C[979]), W[112], &C[980]), W[23], &C[981]) })); (void)s_1710;
V dim_1711 = js_fn(w272, Vs({ E[0] }), 1); (void)dim_1711;
V c_1712 = js_call(dim_1711, 1, Vs({ js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1708, W[561], &C[982]), S(W[112]) })) })); (void)c_1712;
V low_1713 = js_call(add_794, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_1713;
float len_1714 = (((tru(get(k_1709, W[37], &C[983])) ? 1.35f : 0.62f) * num(s_1710)) * (tru(get(k_1709, W[35], &C[984])) ? 1.08f : (float)(1))); (void)len_1714;
float w_1715 = (((tru(get(k_1709, W[721], &C[985])) ? 0.4f : (tru(get(k_1709, W[35], &C[986])) ? 0.38f : (tru(get(k_1709, W[683], &C[987])) ? 0.58f : 0.5f))) * num(js_call(mix_800, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_1708, W[561], &C[988]), W[112], &C[989]), W[23], &C[990]) })))) * num(S_816)); (void)w_1715;
float lift_1716 = (tru(get(k_1709, W[722], &C[991])) ? 0.16f : (float)(0)); (void)lift_1716;
V heel_1717 = js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_1716)) })); (void)heel_1717;
V toe_1718 = js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N(len_1714) })); (void)toe_1718;
if (tru(E[4])) { if (((num(get(k_1709, W[723], &C[992])) > 0.5f))) { V p_1721 = js_mcall(b137(b134(idx(E[5], js_add(get(I_793, W[614], &C[993]), E[6])), idx(E[5], js_add(get(I_793, W[616], &C[994]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_1709, W[723], &C[995])) * 0.5f))), N((float)(1))), W[81], M_map, 1, Vs({ at_819 })); (void)p_1721;
set(g_815, W[725], S(W[724]), &C[996]);
(void)b128(p_1721, N(((0.6f * num(get(E[7], W[557], &C[997]))) * num(S_816))), c_1712, UNDEF);
set(g_815, W[725], S(W[726]), &C[998]);
(void)({ auto a_2254 = js_mcall(p_1721, W[676], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_2255 = N((0.2f * num(S_816))); auto a_2256 = js_call(dim_1711, 1, Vs({ b124(js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1708, W[561], &C[999]), S(W[112]) })), N(0.22f)) })); auto a_2257 = UNDEF; b128(a_2254, a_2255, a_2256, a_2257); }); }
return UNDEF; }
if (tru(get(k_1709, W[727], &C[1000]))) { { V l_2258 = js_arr(Vs({ N((-0.12f)), N((len_1714 - 0.02f)) }), 2); if (l_2258.t != T_OBJ || l_2258.o->kind != K_ARR) js_bad("for of"); else for (int i_2259 = 0; i_2259 < l_2258.o->n; i_2259++) { V t_1722 = l_2258.o->v[i_2259]; (void)t_1722; { V p_1723 = b127(js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], t_1722 })), E[2], N(0.3f) }))); (void)p_1723;
(void)b130(idx(p_1723, 0), idx(p_1723, 1), N((0.13f * num(S_816))), js_call(dim_1711, 1, Vs({ DARK_805 }))); } } } }
if (tru(get(k_1709, W[722], &C[1001]))) { (void)b128(js_arr(Vs({ b127(js_call(add_794, 3, Vs({ heel_1717, E[3].o->v[0], N((-0.02f)) }))), b127(js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ heel_1717, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_816))), c_1712, UNDEF); }
if (tru(get(k_1709, W[728], &C[1002]))) { V sh_1724 = js_fn(w273, nullptr, 0); (void)sh_1724;
(void)({ auto a_2261 = js_arr(Vs({ js_call(sh_1724, 1, Vs({ heel_1717 })), js_call(sh_1724, 1, Vs({ toe_1718 })) }), 2); auto a_2262 = N(w_1715); auto a_2263 = js_call(dim_1711, 1, Vs({ (tru(get(k_1709, W[729], &C[1003])) ? S(W[213]) : PALE_807) })); auto a_2264 = UNDEF; b128(a_2261, a_2262, a_2263, a_2264); }); }
if ((tru(get(k_1709, W[723], &C[1004])) && ((num(get(k_1709, W[723], &C[1005])) < 0.5f)))) { (void)b128(js_mcall(b137(b134(idx(E[5], js_add(get(I_793, W[614], &C[1006]), E[6])), idx(E[5], js_add(get(I_793, W[616], &C[1007]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_1709, W[723], &C[1008])) * 0.5f))), N((float)(1))), W[81], M_map, 1, Vs({ at_819 })), N(((0.56f * num(get(E[7], W[557], &C[1009]))) * num(S_816))), c_1712, UNDEF); }
V body_1719 = (tru(get(k_1709, W[721], &C[1010])) ? js_call(dim_1711, 1, Vs({ E[8] })) : c_1712); (void)body_1719;
(void)b128(js_arr(Vs({ b127(heel_1717), b127(js_call(add_794, 3, Vs({ heel_1717, E[3].o->v[0], N((len_1714 * 0.5f)) }))), b127(toe_1718) }), 3), N(w_1715), body_1719, UNDEF);
if ((tru(get(k_1709, W[35], &C[1011])) && !tru(get(k_1709, W[721], &C[1012])))) { (void)b128(js_arr(Vs({ b127(js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N((len_1714 * 0.7f)) }))), b127(js_call(add_794, 3, Vs({ toe_1718, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_1715 * 0.62f)), body_1719, UNDEF); }
if (tru(get(k_1709, W[730], &C[1013]))) { V p_1726 = js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N((len_1714 * 0.55f)) })); (void)p_1726;
(void)b128(js_arr(Vs({ b127(js_call(add_794, 3, Vs({ p_1726, E[2], N((-0.2f)) }))), b127(js_call(add_794, 3, Vs({ p_1726, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_816))), c_1712, UNDEF);
(void)b128(js_arr(Vs({ b127(js_call(add_794, 3, Vs({ heel_1717, E[2], N((-0.2f)) }))), b127(js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_816))), c_1712, UNDEF); }
if (tru(get(k_1709, W[731], &C[1014]))) { { V l_2265 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_2265.t != T_OBJ || l_2265.o->kind != K_ARR) js_bad("for of"); else for (int i_2266 = 0; i_2266 < l_2265.o->n; i_2266++) { V t_1727 = l_2265.o->v[i_2266]; (void)t_1727; { V p_1728 = js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N((len_1714 * num(t_1727))) })), E[2], N((((-w_1715) / num(S_816)) * 0.3f)) })); (void)p_1728;
V e_1729 = js_call(add_794, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[427], &C[1015]), N(0.1f) })); (void)e_1729;
(void)({ auto a_2268 = js_arr(Vs({ b127(js_call(sub_795, 2, Vs({ p_1728, e_1729 }))), b127(js_call(add_794, 2, Vs({ p_1728, e_1729 }))) }), 2); auto a_2269 = N((0.06f * num(S_816))); auto a_2270 = js_call(dim_1711, 1, Vs({ b126(get(b_1708, W[561], &C[1016]), S(W[112]), js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1708, W[561], &C[1017]), S(W[112]) }))) })); auto a_2271 = UNDEF; b128(a_2268, a_2269, a_2270, a_2271); }); } } } }
if (tru(get(k_1709, W[37], &C[1018]))) { V p_1730 = b127(toe_1718); (void)p_1730;
(void)b130(idx(p_1730, 0), idx(p_1730, 1), N((w_1715 * 0.85f)), c_1712); }
if (tru(get(k_1709, W[732], &C[1019]))) { { V l_2272 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2272.t != T_OBJ || l_2272.o->kind != K_ARR) js_bad("for of"); else for (int i_2273 = 0; i_2273 < l_2272.o->n; i_2273++) { V t_1732 = l_2272.o->v[i_2273]; (void)t_1732; { V p_1733 = js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N((len_1714 * 0.55f)) })), get(E[9], W[427], &C[1020]), N((num(t_1732) * 0.1f)) })); (void)p_1733;
(void)b128(js_arr(Vs({ b127(p_1733), b127(js_call(add_794, 3, Vs({ js_call(add_794, 2, Vs({ p_1733, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[427], &C[1021]), N((num(t_1732) * 0.06f)) }))) }), 2), N((0.13f * num(S_816))), c_1712, UNDEF); } } }
V n_1731 = b127(js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N((len_1714 * 1.25f)) }))); (void)n_1731;
(void)b130(idx(n_1731, 0), idx(n_1731, 1), N((0.06f * num(S_816))), js_call(dim_1711, 1, Vs({ b126(get(b_1708, W[561], &C[1022]), S(W[112]), js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1708, W[561], &C[1023]), S(W[112]) }))) }))); }
if (tru(get(k_1709, W[733], &C[1024]))) { V p_1734 = b127(js_call(add_794, 3, Vs({ low_1713, E[3].o->v[0], N(0.06f) }))); (void)p_1734;
(void)b130(idx(p_1734, 0), N((num(idx(p_1734, 1)) - (0.06f * num(S_816)))), N((0.27f * num(S_816))), js_call(dim_1711, 1, Vs({ PALE_807 }))); }
return UNDEF;
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:274 */
static V b270(V B_1693, V m_1694, V L_1695, V far_1696, V over_1697) {
V q_1698 = get(B_1693, W[558], &C[963]); (void)q_1698;
V D_1699 = get(B_1693, W[562], &C[964]); (void)D_1699;
V F_1700 = get(js_mcall(B_1693, W[604], M_none, 0, nullptr), W[553], &C[965]); (void)F_1700;
V a_1701 = idx(q_1698, js_add(get(I_793, W[618], &C[966]), m_1694)); (void)a_1701;
V sh_1702 = js_call(unit_797, 1, Vs({ js_call(sub_795, 2, Vs({ a_1701, idx(q_1698, js_add(get(I_793, W[616], &C[967]), m_1694)) })) })); (void)sh_1702;
int o_1703 = (tru(m_1694) ? 1 : (-1)); (void)o_1703;
Obj *v_1704 = box(js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_1700, W[583], &C[968]), N((float)(1)) })), get(F_1700, W[427], &C[969]), N(((float)(o_1703) * 0.62f)) })));
bset(v_1704, js_call(add_794, 3, Vs({ v_1704->v[0], get(F_1700, W[581], &C[970]), N(0.38f) })));
bset(v_1704, js_call(add_794, 3, Vs({ v_1704->v[0], sh_1702, N((-num(js_call(dot_796, 2, Vs({ v_1704->v[0], sh_1702 }))))) })));
float flat_1705 = (num(js_call(cl_801, 1, Vs({ N(((float)(1) - ((num(idx(a_1701, 1)) - num(get(D_1699, W[554], &C[971]))) / 0.5f))) }))) * num(js_call(cl_801, 1, Vs({ N(((num(idx(get(F_1700, W[581], &C[972]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_1705;
bset(v_1704, js_call(unit_797, 2, Vs({ v_1704->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_1704, js_call(unit_797, 2, Vs({ js_arr(Vs({ idx(v_1704->v[0], 0), N((num(idx(v_1704->v[0], 1)) * ((float)(1) - flat_1705))), idx(v_1704->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_1706 = js_call(unit_797, 2, Vs({ js_call(add_794, 3, Vs({ sh_1702, v_1704->v[0], N((-num(js_call(dot_796, 2, Vs({ sh_1702, v_1704->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_1706;
V skin_1707 = idx(get(get(P_791, W[402], &C[973]), W[223], &C[974]), get(get(get(B_1693, W[561], &C[975]), W[73], &C[976]), W[71], &C[977])); (void)skin_1707;
(void)js_call(L_1695, 2, Vs({ S(W[112]), js_fn(w271, Vs({ far_1696, a_1701, dn_1706, O(v_1704), over_1697, q_1698, m_1694, D_1699, skin_1707, F_1700 }), 10) }));
return UNDEF;
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:270 */
static V b269(V *E, V v_1689) {
return js_arr(Vs({ js_add(idx(v_1689, 0), num(E[0])), idx(v_1689, 1) }), 2);
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:268 */
static V b268(V *E, V b_1674) {
V kind_1675 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1674, W[561], &C[1025]), S(W[109]) })); (void)kind_1675;
V t_2275 = idx(PANTS_872, kind_1675); V l_1676 = idx(t_2275, 0); (void)l_1676; V fat_1677 = idx(t_2275, 1); (void)fat_1677; V more_1678 = idx(t_2275, 2); (void)more_1678;
V c_1679 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1674, W[561], &C[1026]), S(W[109]) })); (void)c_1679;
V A_1680 = get(get(b_1674, W[561], &C[1027]), W[109], &C[1028]); (void)A_1680;
if (!tru(l_1676)) { return UNDEF; }
V e_1681 = js_call(cl_801, 3, Vs({ N((num(l_1676) * num(((eq(kind_1675, S(W[163]))) ? js_call(mix_800, 3, Vs({ N(0.5f), N(1.7f), get(A_1680, W[26], &C[1029]) })) : js_call(mix_800, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_1680, W[26], &C[1030])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_1681;
float W_1682 = (num(E[0]) + (((num(fat_1677) * num(js_call(mix_800, 3, Vs({ N(0.3f), N(1.9f), get(A_1680, W[23], &C[1031]) })))) + 0.05f) * num(S_816))); (void)W_1682;
V t_1683 = js_mcall(b137(E[1], N((float)(0)), e_1681), W[81], M_map, 1, Vs({ at_819 })); (void)t_1683;
set(g_815, W[725], S(W[724]), &C[1032]);
(void)b128(t_1683, N(W_1682), js_call(E[2], 1, Vs({ c_1679 })), UNDEF);
set(g_815, W[725], S(W[726]), &C[1033]);
(void)b130(idx(idx(t_1683, 0), 0), idx(idx(t_1683, 0), 1), N((W_1682 / (float)(2))), js_call(E[2], 1, Vs({ c_1679 })));
if ((eq(more_1678, S(W[734])))) { V k_1684 = js_mcall(b137(E[1], N((num(e_1681) * 0.55f)), e_1681), W[81], M_map, 1, Vs({ at_819 })); (void)k_1684;
{ int i_1685 = 1; (void)i_1685; for (; (((float)(i_1685) < js_len(k_1684))); i_1685++) { set(g_815, W[725], ((((float)(i_1685) == (js_len(k_1684) - (float)(1)))) ? S(W[724]) : S(W[726])), &C[1034]);
(void)b128(js_arr(Vs({ idx(k_1684, (i_1685 - 1)), idx(k_1684, i_1685) }), 2), N((W_1682 * ((float)(1) + (0.75f * powr(((float)(i_1685) / (js_len(k_1684) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_1679 })), UNDEF); } }
set(g_815, W[725], S(W[726]), &C[1035]); }
if ((eq(more_1678, S(W[735])))) { set(g_815, W[725], S(W[724]), &C[1036]);
(void)({ auto a_2276 = js_mcall(b137(E[1], N((num(e_1681) - 0.06f)), e_1681), W[81], M_map, 1, Vs({ at_819 })); auto a_2277 = N((W_1682 * 0.9f)); auto a_2278 = js_call(E[2], 1, Vs({ b124(c_1679, N(0.28f)) })); auto a_2279 = UNDEF; b128(a_2276, a_2277, a_2278, a_2279); });
set(g_815, W[725], S(W[726]), &C[1037]); }
if ((eq(more_1678, S(W[736])))) { V s_1686 = get(js_mcall(E[3], W[604], M_none, 0, nullptr), W[553], &C[1038]); (void)s_1686;
int o_1687 = (tru(E[4]) ? 1 : (-1)); (void)o_1687;
float k_1688 = (((fabsf(num(idx(get(s_1686, W[427], &C[1039]), 2))) < 0.75f)) ? (((float)((o_1687 * (((num(idx(get(s_1686, W[427], &C[1040]), 0)) > (float)(0))) ? 1 : (-1)))) * W_1682) * 0.33f) : (float)(0)); (void)k_1688;
(void)({ auto a_2280 = js_mcall(js_mcall(b137(E[1], N(0.06f), e_1681), W[81], M_map, 1, Vs({ at_819 })), W[81], M_map, 1, Vs({ js_fn(w269, Vs({ val(k_1688) }), 1) })); auto a_2281 = N((0.09f * num(S_816))); auto a_2282 = js_call(E[2], 1, Vs({ b126(get(b_1674, W[561], &C[1041]), S(W[109]), c_1679) })); auto a_2283 = UNDEF; b128(a_2280, a_2281, a_2282, a_2283); }); }
if ((eq(more_1678, S(W[737])))) { V k_1690 = js_mcall(b137(E[1], N(0.34f), N(0.5f)), W[81], M_map, 1, Vs({ at_819 })); (void)k_1690;
set(g_815, W[725], S(W[724]), &C[1042]);
(void)b128(k_1690, N((W_1682 * 1.16f)), js_call(E[2], 1, Vs({ b124(c_1679, N(0.16f)) })), UNDEF);
(void)({ auto a_2285 = js_mcall(k_1690, W[676], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_2286 = N((W_1682 * 1.18f)); auto a_2287 = js_call(E[2], 1, Vs({ ({ auto t_2284 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(b_1674, W[561], &C[1043]), S(W[109]) })); tru(t_2284) ? t_2284 : b124(c_1679, N(0.32f)); }) })); auto a_2288 = UNDEF; b128(a_2285, a_2286, a_2287, a_2288); });
set(g_815, W[725], S(W[726]), &C[1044]); }
if ((eq(more_1678, S(W[738])))) { set(g_815, W[725], S(W[724]), &C[1045]);
{ V l_2289 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_2289.t != T_OBJ || l_2289.o->kind != K_ARR) js_bad("for of"); else for (int i_2290 = 0; i_2290 < l_2289.o->n; i_2290++) { V v_1691 = l_2289.o->v[i_2290]; (void)v_1691; { (void)({ auto a_2292 = js_mcall(b137(E[1], v_1691, js_add(v_1691, 0.03f)), W[81], M_map, 1, Vs({ at_819 })); auto a_2293 = N((W_1682 * 0.72f)); auto a_2294 = js_call(E[2], 1, Vs({ E[5] })); auto a_2295 = UNDEF; b128(a_2292, a_2293, a_2294, a_2295); }); } } }
set(g_815, W[725], S(W[726]), &C[1046]); }
if ((eq(more_1678, S(W[739])))) { set(g_815, W[725], S(W[724]), &C[1047]);
{ float v_1692 = 0.1f; (void)v_1692; for (; ((v_1692 < num(e_1681))); ({ auto t_2296 = (v_1692 + 0.14f); v_1692 = t_2296; t_2296; })) { (void)({ auto a_2298 = js_mcall(b137(E[1], N(v_1692), N((v_1692 + 0.03f))), W[81], M_map, 1, Vs({ at_819 })); auto a_2299 = N(W_1682); auto a_2300 = js_call(E[2], 1, Vs({ ({ auto t_2297 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(b_1674, W[561], &C[1048]), S(W[109]) })); tru(t_2297) ? t_2297 : b124(c_1679, N(0.3f)); }) })); auto a_2301 = UNDEF; b128(a_2298, a_2299, a_2300, a_2301); }); } }
set(g_815, W[725], S(W[726]), &C[1049]);
(void)({ auto a_2303 = js_mcall(b137(E[1], N(0.03f), N((num(e_1681) - 0.01f))), W[81], M_map, 1, Vs({ at_819 })); auto a_2304 = N((0.07f * num(S_816))); auto a_2305 = js_call(E[2], 1, Vs({ ({ auto t_2302 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(b_1674, W[561], &C[1050]), S(W[109]) })); tru(t_2302) ? t_2302 : b124(c_1679, N(0.3f)); }) })); auto a_2306 = UNDEF; b128(a_2303, a_2304, a_2305, a_2306); }); }
return UNDEF;
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:265 */
static V b266(V B_1663, V m_1664, V L_1665, V far_1666) {
V q_1667 = get(B_1663, W[558], &C[952]); (void)q_1667;
V D_1668 = get(B_1663, W[562], &C[953]); (void)D_1668;
V skin_1669 = idx(get(get(P_791, W[402], &C[954]), W[223], &C[955]), get(get(get(B_1663, W[561], &C[956]), W[73], &C[957]), W[71], &C[958])); (void)skin_1669;
V p_1670 = b134(idx(q_1667, js_add(get(I_793, W[614], &C[959]), m_1664)), idx(q_1667, js_add(get(I_793, W[616], &C[960]), m_1664)), idx(q_1667, js_add(get(I_793, W[618], &C[961]), m_1664)), (float)(12), 0.55f); (void)p_1670;
float w_1671 = ((0.44f * num(get(D_1668, W[557], &C[962]))) * num(S_816)); (void)w_1671;
V dim_1672 = js_fn(w267, Vs({ far_1666 }), 1); (void)dim_1672;
(void)({ auto a_2250 = js_mcall(p_1670, W[81], M_map, 1, Vs({ at_819 })); auto a_2251 = N(w_1671); auto a_2252 = js_call(dim_1672, 1, Vs({ skin_1669 })); auto a_2253 = UNDEF; b128(a_2250, a_2251, a_2252, a_2253); });
(void)b270(B_1663, m_1664, L_1665, far_1666, N((float)(0)));
(void)js_call(L_1665, 2, Vs({ S(W[109]), js_fn(w268, Vs({ val(w_1671), p_1670, dim_1672, B_1663, m_1664, skin_1669 }), 6) }));
(void)b270(B_1663, m_1664, L_1665, far_1666, N((float)(1)));
return UNDEF;
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:291 */
static V b275(V *E, V x0_1760, V y0_1761, V x1_1762, V y1_1763, V w_1764, V col_1765) {
if (w_1764.t == T_UNDEF) w_1764 = N(0.52f); if (col_1765.t == T_UNDEF) col_1765 = E[0]; return b185(col_1765, w_1764, js_arr(Vs({ x0_1760, y0_1761, x1_1762, y1_1763 }), 4));
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:291 */
static V b276(V *E, V x_1766, V w_1767, V col_1768) {
return js_call(E[0], 6, Vs({ x_1766, N((-num(w_1767))), x_1766, w_1767, N(0.5f), col_1768 }));
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:285 */
static V b274(V B_1735, V m_1736, V far_1737) {
V q_1738 = get(B_1735, W[558], &C[1051]); (void)q_1738;
V F_1739 = get(js_mcall(B_1735, W[604], M_none, 0, nullptr), W[333], &C[1052]); (void)F_1739;
V h_1740 = idx(q_1738, js_add(get(I_793, W[612], &C[1053]), m_1736)); (void)h_1740;
V e_1741 = js_call(unit_797, 1, Vs({ js_call(sub_795, 2, Vs({ h_1740, idx(q_1738, js_add(get(I_793, W[610], &C[1054]), m_1736)) })) })); (void)e_1741;
V a_1742 = b127(h_1740); (void)a_1742;
V b_1743 = b127(js_call(add_794, 3, Vs({ h_1740, e_1741, N(0.5f) }))); (void)b_1743;
V th_1744 = js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_1739, W[583], &C[1055]), N(0.5f) })), get(F_1739, W[427], &C[1056]), N((tru(m_1736) ? (-0.5f) : 0.5f)) })); (void)th_1744;
V t_1745 = js_call(unit_797, 1, Vs({ js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ th_1744, e_1741, N((-num(js_call(dot_796, 2, Vs({ th_1744, e_1741 }))))) })), get(F_1739, W[581], &C[1057]), N(1.1f) })) })); (void)t_1745;
V n_1746 = b127(js_call(add_794, 3, Vs({ h_1740, t_1745, N(0.5f) }))); (void)n_1746;
V kind_1747 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1735, W[561], &C[1058]), S(W[117]) })); (void)kind_1747;
if (((tru(m_1736) && tru(get(get(get(B_1735, W[561], &C[1059]), W[116], &C[1060]), W[70], &C[1061]))) && tru(idx(GRIP_875, kind_1747)))) { kind_1747 = S(W[358]); }
V own_1748 = js_mcall(P_791, W[410], M_none, 1, Vs({ get(B_1735, W[561], &C[1062]) })); (void)own_1748;
V c_1749 = b124(own_1748, N((tru(far_1737) ? 0.16f : 0.06f))); (void)c_1749;
V ink_1750 = b124(c_1749, N(0.34f)); (void)ink_1750;
float k_1751 = ((((0.27f * num(get(get(B_1735, W[562], &C[1063]), W[557], &C[1064]))) * num(b165(num(get(get(get(B_1735, W[561], &C[1065]), W[117], &C[1066]), W[23], &C[1067]))))) * ((float)(1) + (num(idx(h_1740, 2)) * 0.05f))) * num(S_816)); (void)k_1751;
if ((eq(kind_1747, S(W[118])))) { (void)b130(idx(a_1742, 0), idx(a_1742, 1), N(k_1751), c_1749);
V p_1759 = js_call(unit_797, 1, Vs({ js_call(add_794, 3, Vs({ t_1745, e_1741, N(0.55f) })) })); (void)p_1759;
(void)b128(js_arr(Vs({ a_1742, b127(js_call(add_794, 3, Vs({ h_1740, p_1759, N(((0.3f * num(get(get(B_1735, W[562], &C[1068]), W[557], &C[1069]))) * num(b165(num(get(get(get(B_1735, W[561], &C[1070]), W[117], &C[1071]), W[23], &C[1072])))))) }))) }), 2), N(((0.15f / 0.27f) * k_1751)), c_1749, UNDEF);
return UNDEF; }
float X_1752 = (num(idx(b_1743, 0)) - num(idx(a_1742, 0))); (void)X_1752;
float Y1_1753 = (num(idx(b_1743, 1)) - num(idx(a_1742, 1))); (void)Y1_1753;
float long_1754 = (hyp(X_1752, Y1_1753) / (0.5f * num(S_816))); (void)long_1754;
float side_1755 = (((X_1752 * (num(idx(n_1746, 1)) - num(idx(a_1742, 1)))) - (Y1_1753 * (num(idx(n_1746, 0)) - num(idx(a_1742, 0))))) / (num(S_816) * num(S_816))); (void)side_1755;
V keep_1756 = ({ auto t_2307 = ({ auto t_2308 = get(B_1735, W[740], &C[1073]); tru(t_2308) ? t_2308 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_1735, W[740], t_2307, &C[1074]); t_2307; }); (void)keep_1756;
if (((fabsf(side_1755) > 0.02f))) { setidx(keep_1756, m_1736, val((((side_1755 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(a_1742, 0), idx(a_1742, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N(atan2f(Y1_1753, X_1752)) }));
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ N(((k_1751 * 1.32f) * num(js_call(mix_800, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_801, 1, Vs({ N(long_1754) })) }))))), N(((k_1751 * 1.32f) * num(idx(keep_1756, m_1736)))) }));
V f_1757 = js_fn(w275, Vs({ c_1749 }), 1); (void)f_1757;
V cuff_1758 = js_fn(w276, Vs({ f_1757 }), 1); (void)cuff_1758;
if ((eq(kind_1747, S(W[166])))) { (void)b130(N((float)(0)), N(0.12f), N(1.08f), c_1749);
(void)js_call(f_1757, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_1757, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b185(ink_1750, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b185(ink_1750, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b185(ink_1750, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_1747, S(W[358])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[708], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_815, W[645], c_1749, &C[1075]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_call(f_1757, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_2309 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_2309.t != T_OBJ || l_2309.o->kind != K_ARR) js_bad("for of"); else for (int i_2310 = 0; i_2310 < l_2309.o->n; i_2310++) { V y_1769 = l_2309.o->v[i_2310]; (void)y_1769; { (void)b185(ink_1750, N(0.13f), js_arr(Vs({ N(0.62f), y_1769, N(1.02f), y_1769 }), 4)); } } }
(void)b185(ink_1750, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_1747, S(W[357])))) { (void)b130(N((float)(0)), N((float)(0)), N(0.95f), c_1749);
{ V l_2312 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_2312.t != T_OBJ || l_2312.o->kind != K_ARR) js_bad("for of"); else for (int i_2313 = 0; i_2313 < l_2312.o->n; i_2313++) { V t_2314 = l_2312.o->v[i_2313]; V x_1770 = idx(t_2314, 0); (void)x_1770; V y_1771 = idx(t_2314, 1); (void)y_1771; { (void)js_call(f_1757, 5, Vs({ N(0.3f), N((num(y_1771) * 0.55f)), x_1770, y_1771, N(0.5f) })); } } }
(void)js_call(f_1757, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_1747, S(W[90])))) { (void)b130(N((float)(0)), N((float)(0)), N(0.9f), c_1749);
{ V l_2315 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_2315.t != T_OBJ || l_2315.o->kind != K_ARR) js_bad("for of"); else for (int i_2316 = 0; i_2316 < l_2315.o->n; i_2316++) { V t_2317 = l_2315.o->v[i_2316]; V x_1772 = idx(t_2317, 0); (void)x_1772; V y_1773 = idx(t_2317, 1); (void)y_1773; { (void)js_call(f_1757, 5, Vs({ N(0.1f), N((num(y_1773) * 0.8f)), x_1772, y_1773, N(0.62f) })); } } }
(void)js_call(f_1757, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b185(ink_1750, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b185(ink_1750, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_1747, S(W[359])))) { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[708], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_815, W[645], c_1749, &C[1076]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_call(f_1757, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_2318 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_2318.t != T_OBJ || l_2318.o->kind != K_ARR) js_bad("for of"); else for (int i_2319 = 0; i_2319 < l_2318.o->n; i_2319++) { V y_1774 = l_2318.o->v[i_2319]; (void)y_1774; { (void)b185(ink_1750, N(0.13f), js_arr(Vs({ N(0.45f), y_1774, N(0.95f), y_1774 }), 4)); } } } }
if (((eq(kind_1747, S(W[360]))) || (eq(kind_1747, S(W[330]))))) { (void)b130(N((float)(0)), N(0.05f), N((float)(1)), c_1749);
bool p_1775 = eq(kind_1747, S(W[360])); (void)p_1775;
(void)js_call(f_1757, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_1775) ? 2.1f : 2.f)), N(((p_1775) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_1757, 5, Vs({ N(0.2f), N(((p_1775) ? 0.05f : 0.55f)), N(((p_1775) ? 2.2f : 1.8f)), N(((p_1775) ? 0.15f : 0.75f)), N(((p_1775) ? 0.5f : 0.46f)) }));
(void)js_call(f_1757, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_1775) ? 0.85f : 0.55f)), N(((p_1775) ? 0.5f : (-0.02f))), N(0.48f), b124(c_1749, N(0.08f)) }));
if ((p_1775)) { (void)b185(ink_1750, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_2321 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_2321.t != T_OBJ || l_2321.o->kind != K_ARR) js_bad("for of"); else for (int i_2322 = 0; i_2322 < l_2321.o->n; i_2322++) { V y_1776 = l_2321.o->v[i_2322]; (void)y_1776; { (void)b185(ink_1750, N(0.13f), js_arr(Vs({ N(0.7f), y_1776, N((float)(1)), y_1776 }), 4)); } } } } }
if ((eq(kind_1747, S(W[225])))) { (void)b131(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_1749);
(void)js_call(f_1757, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_1758, 3, Vs({ N((-0.95f)), N(0.72f), b124(c_1749, N(0.28f)) })); }
if ((eq(kind_1747, S(W[226])))) { (void)b130(N(0.05f), N((float)(0)), N(1.f), c_1749);
{ V l_2324 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_2324.t != T_OBJ || l_2324.o->kind != K_ARR) js_bad("for of"); else for (int i_2325 = 0; i_2325 < l_2324.o->n; i_2325++) { V y_1777 = l_2324.o->v[i_2325]; (void)y_1777; { (void)js_call(f_1757, 5, Vs({ N(0.3f), y_1777, N((1.6f - (fabsf(num(y_1777)) * 0.4f))), N((num(y_1777) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_1757, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_2327 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_2327.t != T_OBJ || l_2327.o->kind != K_ARR) js_bad("for of"); else for (int i_2328 = 0; i_2328 < l_2327.o->n; i_2328++) { V y_1778 = l_2327.o->v[i_2328]; (void)y_1778; { (void)b185(ink_1750, N(0.11f), js_arr(Vs({ N((-0.35f)), y_1778, N(0.25f), y_1778 }), 4)); } } }
(void)js_call(cuff_1758, 3, Vs({ N((-1.f)), N(0.7f), b124(c_1749, N(0.14f)) })); }
if ((eq(kind_1747, S(W[227])))) { (void)b131(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_1749);
(void)js_call(f_1757, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b124(c_1749, N(0.1f)) }));
(void)b131(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b121(c_1749, PALE_807, N(0.35f)));
(void)js_call(f_1757, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_807 })); }
if ((eq(kind_1747, S(W[361])))) { (void)b131(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_1749);
{ V l_2330 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_2330.t != T_OBJ || l_2330.o->kind != K_ARR) js_bad("for of"); else for (int i_2331 = 0; i_2331 < l_2330.o->n; i_2331++) { V y_1780 = l_2330.o->v[i_2331]; (void)y_1780; { (void)b130(N((1.2f - (fabsf(num(y_1780)) * 0.25f))), y_1780, N(0.44f), c_1749); } } }
V pad_1779 = (((b123(own_1748) < 0.3f)) ? S(W[210]) : S(W[741])); (void)pad_1779;
(void)b131(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_1779);
{ V l_2333 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_2333.t != T_OBJ || l_2333.o->kind != K_ARR) js_bad("for of"); else for (int i_2334 = 0; i_2334 < l_2333.o->n; i_2334++) { V y_1781 = l_2333.o->v[i_2334]; (void)y_1781; { (void)b130(N((1.05f - (fabsf(num(y_1781)) * 0.22f))), y_1781, N(0.19f), pad_1779); } } } }
if ((eq(kind_1747, S(W[362])))) { (void)b130(N((float)(0)), N((float)(0)), N((float)(1)), c_1749);
{ V l_2336 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_2336.t != T_OBJ || l_2336.o->kind != K_ARR) js_bad("for of"); else for (int i_2337 = 0; i_2337 < l_2336.o->n; i_2337++) { V y_1782 = l_2336.o->v[i_2337]; (void)y_1782; { float x_1783 = (1.35f - (fabsf(num(y_1782)) * 0.4f)); (void)x_1783;
(void)js_call(f_1757, 5, Vs({ N(0.2f), N((num(y_1782) * 0.7f)), N(x_1783), y_1782, N(0.44f) }));
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N(x_1783), N((num(y_1782) - 0.24f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((x_1783 + 0.75f)), N((num(y_1782) - 0.12f)), N((x_1783 + 0.95f)), js_add(y_1782, 0.28f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((x_1783 + 0.4f)), js_add(y_1782, 0.22f), N(x_1783), js_add(y_1782, 0.24f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], PALE_807, &C[1077]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } } } }
if ((eq(kind_1747, S(W[228])))) { (void)js_call(f_1757, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b130(N(0.25f), N((float)(0)), N(0.62f), b124(c_1749, N(0.2f)));
{ V l_2339 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2339.t != T_OBJ || l_2339.o->kind != K_ARR) js_bad("for of"); else for (int i_2340 = 0; i_2340 < l_2339.o->n; i_2340++) { V s_1784 = l_2339.o->v[i_2340]; (void)s_1784; { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N(0.3f), N((num(s_1784) * 0.3f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_1784) * 1.35f)), N(1.7f), N((num(s_1784) * 0.5f)) }));
set(g_815, W[642], val(0.42f), &C[1078]);
set(g_815, W[643], c_1749, &C[1079]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); } } }
(void)b130(N(0.25f), N((float)(0)), N(0.22f), b125(own_1748)); }
if ((eq(kind_1747, S(W[229])))) { (void)js_call(f_1757, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[213]) }));
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_802) * 0.62f)), N((PI_802 * 0.72f)) }));
set(g_815, W[642], val(0.32f), &C[1080]);
set(g_815, W[643], c_1749, &C[1081]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); }
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:308 */
static V b278(V *E, V c_1796) {
return b124(c_1796, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:309 */
static V b279(V *E, V b_1797) {
return ({ auto t_2346 = B(eq(js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1797, W[561], &C[1093]), S(W[117]) })), S(W[118]))); tru(t_2346) ? t_2346 : ({ auto t_2347 = E[0]; tru(t_2347) ? get(get(get(b_1797, W[561], &C[1094]), W[116], &C[1095]), W[70], &C[1096]) : t_2347; }); });
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:309 */
static V b280(V *E, V b_1798) {
if (tru(js_call(E[0], 1, Vs({ b_1798 })))) { (void)b274(b_1798, E[1], E[2]); }
return UNDEF;
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:249 */
static V b260(V c_1620) {
return (((b123(c_1620) > 0.8f)) ? S(W[180]) : PALE_807);
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b281(V *E, V b_1799) {
V s_1800 = idx(SHIRT_870, js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1799, W[561], &C[1097]), S(W[104]) }))); (void)s_1800;
V A_1801 = get(get(b_1799, W[561], &C[1098]), W[104], &C[1099]); (void)A_1801;
if (!tru(get(s_1800, W[28], &C[1100]))) { return UNDEF; }
V l_1802 = js_call(cl_801, 3, Vs({ N((num(get(s_1800, W[28], &C[1101])) * num((((num(get(s_1800, W[28], &C[1102])) > 0.7f)) ? js_call(mix_800, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_1801, W[28], &C[1103])) * (float)(2)))) })) : js_call(mix_800, 3, Vs({ N(0.4f), N(1.9f), get(A_1801, W[28], &C[1104]) })))))), N(0.1f), N(0.97f) })); (void)l_1802;
V c0_1803 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1799, W[561], &C[1105]), S(W[104]) })); (void)c0_1803;
V z1_1804 = b126(get(b_1799, W[561], &C[1106]), S(W[104]), c0_1803); (void)z1_1804;
V c_1805 = (tru(get(s_1800, W[742], &C[1107])) ? b260(c0_1803) : (tru(get(s_1800, W[743], &C[1108])) ? ((eq(z1_1804, DARK_805)) ? PALE_807 : z1_1804) : c0_1803)); (void)c_1805;
float W_1806 = (num(E[0]) + (num(js_add(js_add(({ auto t_2348 = get(s_1800, W[683], &C[1109]); tru(t_2348) ? t_2348 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_1801, W[23], &C[1110]))))) * num(S_816))); (void)W_1806;
V o_1807 = js_mcall(b137(E[1], N((float)(0)), l_1802), W[81], M_map, 1, Vs({ at_819 })); (void)o_1807;
(void)b128(o_1807, N(W_1806), js_call(E[2], 1, Vs({ c_1805 })), UNDEF);
if (tru(get(s_1800, W[744], &C[1111]))) { set(g_815, W[725], S(W[724]), &C[1112]);
(void)({ auto a_2349 = js_mcall(b137(E[1], N((num(l_1802) * 0.55f)), l_1802), W[81], M_map, 1, Vs({ at_819 })); auto a_2350 = N((W_1806 * 1.35f)); auto a_2351 = js_call(E[2], 1, Vs({ c_1805 })); auto a_2352 = UNDEF; b128(a_2349, a_2350, a_2351, a_2352); });
set(g_815, W[725], S(W[726]), &C[1113]); }
if (tru(get(s_1800, W[745], &C[1114]))) { V q_1808 = RAINBOW_869; (void)q_1808;
set(g_815, W[725], S(W[724]), &C[1115]);
{ int i_1809 = 0; (void)i_1809; for (; ((i_1809 < 5)); i_1809++) { (void)({ auto a_2353 = js_mcall(b137(E[1], N(((num(l_1802) * (float)(i_1809)) / (float)(5))), N(((num(l_1802) * (float)((i_1809 + 1))) / (float)(5)))), W[81], M_map, 1, Vs({ at_819 })); auto a_2354 = N(W_1806); auto a_2355 = js_call(E[2], 1, Vs({ idx(q_1808, i_1809) })); auto a_2356 = UNDEF; b128(a_2353, a_2354, a_2355, a_2356); }); } }
set(g_815, W[725], S(W[726]), &C[1116]); }
if (tru(get(s_1800, W[746], &C[1117]))) { set(g_815, W[725], S(W[724]), &C[1118]);
{ float v_1810 = 0.12f; (void)v_1810; for (; ((v_1810 < num(l_1802))); ({ auto t_2357 = (v_1810 + 0.16f); v_1810 = t_2357; t_2357; })) { (void)({ auto a_2359 = js_mcall(b137(E[1], N(v_1810), N((v_1810 + 0.035f))), W[81], M_map, 1, Vs({ at_819 })); auto a_2360 = N(W_1806); auto a_2361 = js_call(E[2], 1, Vs({ ({ auto t_2358 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(b_1799, W[561], &C[1119]), S(W[104]) })); tru(t_2358) ? t_2358 : b124(c_1805, N(0.3f)); }) })); auto a_2362 = UNDEF; b128(a_2359, a_2360, a_2361, a_2362); }); } }
set(g_815, W[725], S(W[726]), &C[1120]); }
if (tru(get(s_1800, W[747], &C[1121]))) { { V l_2363 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_2363.t != T_OBJ || l_2363.o->kind != K_ARR) js_bad("for of"); else for (int i_2364 = 0; i_2364 < l_2363.o->n; i_2364++) { V v_1811 = l_2363.o->v[i_2364]; (void)v_1811; { V k_1812 = b127(idx(b137(E[1], N((num(l_1802) * num(v_1811))), N(((num(l_1802) * num(v_1811)) + 0.01f))), 0)); (void)k_1812;
(void)b130(idx(k_1812, 0), idx(k_1812, 1), N((0.09f * num(S_816))), js_call(E[2], 1, Vs({ z1_1804 }))); } } } }
if (tru(get(s_1800, W[748], &C[1122]))) { { int i_1813 = 1; (void)i_1813; for (; ((i_1813 < 4)); i_1813++) { V z_1814 = js_mcall(b137(E[1], N(((num(l_1802) * (float)(i_1813)) / (float)(4))), N((((num(l_1802) * (float)(i_1813)) / (float)(4)) + 0.05f))), W[81], M_map, 1, Vs({ at_819 })); (void)z_1814;
set(g_815, W[725], S(W[724]), &C[1123]);
(void)b128(z_1814, N(W_1806), js_call(E[2], 1, Vs({ z1_1804 })), UNDEF);
set(g_815, W[725], S(W[726]), &C[1124]); } } }
if (tru(get(s_1800, W[749], &C[1125]))) { (void)({ auto a_2366 = js_mcall(b137(E[1], N((num(l_1802) - 0.05f)), l_1802), W[81], M_map, 1, Vs({ at_819 })); auto a_2367 = N((W_1806 * 0.95f)); auto a_2368 = js_call(E[2], 1, Vs({ b124(c_1805, N(0.22f)) })); auto a_2369 = UNDEF; b128(a_2366, a_2367, a_2368, a_2369); }); }
if ((tru(get(s_1800, W[750], &C[1126])) && !tru(get(s_1800, W[743], &C[1127])))) { (void)({ auto a_2370 = js_mcall(b137(E[1], l_1802, N(mn((float)(1), num(js_add(l_1802, 0.03f))))), W[81], M_map, 1, Vs({ at_819 })); auto a_2371 = N((W_1806 * 0.86f)); auto a_2372 = js_call(E[2], 1, Vs({ PALE_807 })); auto a_2373 = UNDEF; b128(a_2370, a_2371, a_2372, a_2373); }); }
if (tru(get(s_1800, W[751], &C[1128]))) { (void)({ auto a_2374 = js_mcall(b137(E[1], N((num(l_1802) - 0.03f)), l_1802), W[81], M_map, 1, Vs({ at_819 })); auto a_2375 = N((W_1806 * 0.98f)); auto a_2376 = js_call(E[2], 1, Vs({ z1_1804 })); auto a_2377 = UNDEF; b128(a_2374, a_2375, a_2376, a_2377); }); }
return UNDEF;
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:313 */
static V b282(V *E, V b_1815) {
if (!tru(js_call(E[0], 1, Vs({ b_1815 })))) { (void)b274(b_1815, E[1], E[2]); }
return UNDEF;
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:307 */
static V b277(V B_1785, V m_1786, V L_1787, V far_1788) {
V q_1789 = get(B_1785, W[558], &C[1082]); (void)q_1789;
V D_1790 = get(B_1785, W[562], &C[1083]); (void)D_1790;
V skin_1791 = idx(get(get(P_791, W[402], &C[1084]), W[223], &C[1085]), get(get(get(B_1785, W[561], &C[1086]), W[73], &C[1087]), W[71], &C[1088])); (void)skin_1791;
V p_1792 = b134(idx(q_1789, js_add(get(I_793, W[608], &C[1089]), m_1786)), idx(q_1789, js_add(get(I_793, W[610], &C[1090]), m_1786)), idx(q_1789, js_add(get(I_793, W[612], &C[1091]), m_1786)), (float)(12), 0.7f); (void)p_1792;
float w_1793 = ((0.36f * num(get(D_1790, W[557], &C[1092]))) * num(S_816)); (void)w_1793;
V dim_1794 = js_fn(w278, Vs({ far_1788 }), 1); (void)dim_1794;
(void)({ auto a_2342 = js_mcall(p_1792, W[81], M_map, 1, Vs({ at_819 })); auto a_2343 = N(w_1793); auto a_2344 = js_call(dim_1794, 1, Vs({ skin_1791 })); auto a_2345 = UNDEF; b128(a_2342, a_2343, a_2344, a_2345); });
V plain_1795 = js_fn(w279, Vs({ m_1786 }), 1); (void)plain_1795;
(void)js_call(L_1787, 2, Vs({ S(W[117]), js_fn(w280, Vs({ plain_1795, m_1786, far_1788 }), 3) }));
(void)js_call(L_1787, 2, Vs({ S(W[104]), js_fn(w281, Vs({ val(w_1793), p_1792, dim_1794 }), 3) }));
(void)js_call(L_1787, 2, Vs({ S(W[117]), js_fn(w282, Vs({ plain_1795, m_1786, far_1788 }), 3) }));
return UNDEF;
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:318 */
static V b284(V *E, V b_1822) {
if ((tru(get(b_1822, W[569], &C[1138])) && (eq(get(get(b_1822, W[569], &C[1139]), W[405], &C[1140]), S(W[104]))))) { return UNDEF; }
V c_1823 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1822, W[561], &C[1141]), S(W[109]) })); (void)c_1823;
(void)b264(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_1822, W[561], &C[1142]), W[109], &C[1143]), W[23], &C[1144])))), c_1823, 0.3f);
return UNDEF;
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:321 */
static V b286(V *E, V v_1836, V a_1837, V k_1838) {
if (k_1838.t == T_UNDEF) k_1838 = N((float)(0)); return b127(js_mcall(E[0], W[223], M_none, 3, Vs({ v_1836, a_1837, js_add(E[1], k_1838) })));
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:325 */
static V b287(V *E, V v_1840, float w_1841, V col_1842) {
V p_1843 = js_arr(nullptr, 0); (void)p_1843;
{ int k_1844 = (-5); (void)k_1844; for (; ((k_1844 <= 5)); k_1844++) { float a_1845 = ((((float)(k_1844) / (float)(5)) * PI_802) / (float)(2)); (void)a_1845;
V F_1846 = get(get(E[0], W[718], &C[1168]), W[333], &C[1169]); (void)F_1846;
(void)js_mcall(p_1843, W[431], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_1840, N((a_1845 - atan2f(num(idx(get(F_1846, W[583], &C[1170]), 0)), num(idx(get(F_1846, W[583], &C[1171]), 2))))) })) })); } }
(void)b128(p_1843, N((w_1841 * num(S_816))), col_1842, UNDEF);
return UNDEF;
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:325 */
static V b288(V *E, V v_1847, V a_1848) {
V p_1849 = js_mcall(E[0], W[223], M_none, 3, Vs({ v_1847, a_1848, E[1] })); (void)p_1849;
return (((num(idx(js_call(sub_795, 2, Vs({ p_1849, js_mcall(E[0], W[719], M_none, 1, Vs({ v_1847 })) })), 2)) > 0.06f)) ? b127(p_1849) : NUL_());
return UNDEF;
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:326 */
static V b289(V *E, V v_1856) {
return js_call(E[0], 2, Vs({ v_1856, N(num(E[1])) }));
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:330 */
static V b290(V *E, float d_1866, V w_1867, V col_1868) {
return b129(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_1867))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_1866 * 0.7f))), N(((-num(w_1867)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_1866)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_1866 * 0.7f))), N((num(w_1867) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_1867 })) }), 5), col_1868, N((0.05f * num(S_816))));
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:320 */
static V b285(V *E, V b_1824) {
V s_1825 = idx(SHIRT_870, js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1824, W[561], &C[1147]), S(W[104]) }))); (void)s_1825;
V A_1826 = get(get(b_1824, W[561], &C[1148]), W[104], &C[1149]); (void)A_1826;
V c_1827 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1824, W[561], &C[1150]), S(W[104]) })); (void)c_1827;
V z_1828 = b126(get(b_1824, W[561], &C[1151]), S(W[104]), c_1827); (void)z_1828;
V more_1829 = js_add(js_add(({ auto t_2382 = get(s_1825, W[683], &C[1152]); tru(t_2382) ? t_2382 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_1826, W[23], &C[1153])) - 0.3f))); (void)more_1829;
V base_1830 = (tru(get(s_1825, W[742], &C[1154])) ? b260(c_1827) : c_1827); (void)base_1830;
V front_1831 = get(E[0], W[474], &C[1155]); (void)front_1831;
V on1_1832 = js_fn(w286, Vs({ E[0], more_1829 }), 2); (void)on1_1832;
V sh_1833 = js_mcall(js_arr(Vs({ idx(E[1], get(I_793, W[608], &C[1156])), idx(E[1], get(I_793, W[609], &C[1157])) }), 2), W[81], M_map, 1, Vs({ at_819 })); (void)sh_1833;
if (tru(get(s_1825, W[753], &C[1158]))) { (void)b264(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b264(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b128(sh_1833, N(((0.42f * num(get(E[3], W[557], &C[1159]))) * num(S_816))), E[2], UNDEF); }
if (tru(get(s_1825, W[754], &C[1160]))) { V p_1839 = b127(js_call(add_794, 3, Vs({ js_mcall(E[0], W[719], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[583], &C[1161]), N((-0.35f)) }))); (void)p_1839;
(void)b130(idx(p_1839, 0), idx(p_1839, 1), N((0.62f * num(S_816))), b124(c_1827, N(0.14f))); }
(void)b264(E[0], N((num(get(s_1825, W[755], &C[1162])) - (0.1f * (num(get(A_1826, W[23], &C[1163])) - 0.5f)))), N((tru(get(s_1825, W[753], &C[1164])) ? 0.78f : 0.96f)), num(more_1829), base_1830, 0.22f);
if (!tru(get(s_1825, W[753], &C[1165]))) { (void)b128(js_arr(Vs({ idx(sh_1833, 0), b127(js_mcall(E[0], W[719], M_none, 1, Vs({ N(0.98f) }))), idx(sh_1833, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[557], &C[1166]))), more_1829)) * num(S_816))), (tru(get(s_1825, W[745], &C[1167])) ? idx(RAINBOW_869, 0) : base_1830), UNDEF); }
V around_1834 = js_fn(w287, Vs({ E[0], on1_1832 }), 2); (void)around_1834;
V seen_1835 = js_fn(w288, Vs({ E[0], more_1829 }), 2); (void)seen_1835;
if (tru(get(s_1825, W[745], &C[1172]))) { { int i_1850 = 4; (void)i_1850; for (; ((i_1850 >= 0)); i_1850--) { (void)b264(E[0], js_add(get(s_1825, W[755], &C[1173]), 0.02f), js_call(mix_800, 3, Vs({ get(s_1825, W[755], &C[1174]), N(0.9f), N(((float)((5 - i_1850)) / (float)(5))) })), num(js_add(more_1829, (0.004f * (float)((4 - i_1850))))), idx(RAINBOW_869, i_1850), 0.06f); } } }
if (tru(get(s_1825, W[746], &C[1175]))) { V col_1851 = ({ auto t_2383 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(b_1824, W[561], &C[1176]), S(W[104]) })); tru(t_2383) ? t_2383 : b124(c_1827, N(0.3f)); }); (void)col_1851;
{ int i_1852 = 0; (void)i_1852; for (; ((i_1852 < 5)); i_1852++) { (void)js_call(around_1834, 3, Vs({ N((0.02f + ((float)(i_1852) * 0.2f))), N(0.07f), col_1851 })); } }
{ int k_1853 = 0; (void)k_1853; for (; ((k_1853 < 10)); k_1853++) { float a_1854 = (((float)(k_1853) / (float)(10)) * TAU_803); (void)a_1854;
V p_1855 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[81], M_map, 1, Vs({ js_fn(w289, Vs({ seen_1835, val(a_1854) }), 2) })), W[80], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_1855;
if (((js_len(p_1855) > (float)(1)))) { (void)b128(p_1855, N((0.07f * num(S_816))), col_1851, UNDEF); } } } }
if (tru(get(s_1825, W[747], &C[1177]))) { { int i_1857 = 0; (void)i_1857; for (; ((i_1857 < 4)); i_1857++) { { int k_1858 = 0; (void)k_1858; for (; ((k_1858 < 9)); k_1858++) { V p_1859 = js_call(seen_1835, 2, Vs({ N((0.05f + ((float)(i_1857) * 0.25f))), N(((((float)(k_1858) + ((float)((i_1857 % 2)) / (float)(2))) / (float)(9)) * TAU_803)) })); (void)p_1859;
if (tru(p_1859)) { (void)b130(idx(p_1859, 0), idx(p_1859, 1), N((0.085f * num(S_816))), z_1828); } } } } } }
if (tru(get(s_1825, W[753], &C[1178]))) { { V l_2384 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2384.t != T_OBJ || l_2384.o->kind != K_ARR) js_bad("for of"); else for (int i_2385 = 0; i_2385 < l_2384.o->n; i_2385++) { V m_1860 = l_2384.o->v[i_2385]; (void)m_1860; { { V l_2387 = js_arr(Vs({ N((float)(0)), N(PI_802) }), 2); if (l_2387.t != T_OBJ || l_2387.o->kind != K_ARR) js_bad("for of"); else for (int i_2388 = 0; i_2388 < l_2387.o->n; i_2388++) { V z0_1861 = l_2387.o->v[i_2388]; (void)z0_1861; { V a_1862 = js_add(z0_1861, (num(m_1860) * (tru(z0_1861) ? (-0.6f) : 0.6f))); (void)a_1862;
V F_1863 = js_mcall(E[0], W[223], M_none, 3, Vs({ N(0.74f), a_1862, more_1829 })); (void)F_1863;
V G2_1864 = js_mcall(E[0], W[223], M_none, 3, Vs({ N(1.02f), a_1862, N((-0.12f)) })); (void)G2_1864;
if (((num(idx(js_call(sub_795, 2, Vs({ F_1863, js_mcall(E[0], W[719], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b128(js_arr(Vs({ b127(F_1863), b127(G2_1864) }), 2), N((0.24f * num(S_816))), base_1830, UNDEF); } } } } } } } }
if (tru(front_1831)) { V neck_1865 = js_fn(w290, Vs({ on1_1832 }), 1); (void)neck_1865;
if (((((!tru(get(s_1825, W[756], &C[1179])) && !tru(get(s_1825, W[750], &C[1180]))) && !tru(get(s_1825, W[754], &C[1181]))) && !tru(get(s_1825, W[757], &C[1182]))) && !tru(get(s_1825, W[753], &C[1183])))) { (void)js_call(neck_1865, 3, Vs({ N(0.13f), N(0.5f), b124(E[2], N(0.06f)) })); }
if (tru(get(s_1825, W[753], &C[1184]))) { (void)js_call(neck_1865, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_1825, W[757], &C[1185]))) { (void)({ auto a_2390 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_1832, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_2391 = N((0.05f * num(S_816))); auto a_2392 = b124(c_1827, N(0.2f)); auto a_2393 = UNDEF; b128(a_2390, a_2391, a_2392, a_2393); });
{ V l_2394 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_2394.t != T_OBJ || l_2394.o->kind != K_ARR) js_bad("for of"); else for (int i_2395 = 0; i_2395 < l_2394.o->n; i_2395++) { V v_1869 = l_2394.o->v[i_2395]; (void)v_1869; { V p_1870 = js_call(on1_1832, 2, Vs({ v_1869, N((float)(0)) })); (void)p_1870;
(void)b130(idx(p_1870, 0), idx(p_1870, 1), N((0.055f * num(S_816))), z_1828); } } } }
if (tru(get(s_1825, W[758], &C[1186]))) { (void)js_call(neck_1865, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_2397 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2397.t != T_OBJ || l_2397.o->kind != K_ARR) js_bad("for of"); else for (int i_2398 = 0; i_2398 < l_2397.o->n; i_2398++) { V m_1871 = l_2397.o->v[i_2398]; (void)m_1871; { (void)({ auto a_2400 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(1.04f), N((num(m_1871) * 0.62f)) })), js_call(on1_1832, 2, Vs({ N(0.8f), N((num(m_1871) * 0.34f)) })), js_call(on1_1832, 2, Vs({ N(0.92f), N((num(m_1871) * 0.04f)) })) }), 3); auto a_2401 = b124(c_1827, N(0.1f)); auto a_2402 = N((0.05f * num(S_816))); b129(a_2400, a_2401, a_2402); }); } } } }
if (tru(get(s_1825, W[750], &C[1187]))) { (void)b129(js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_1832, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_1832, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_1825, W[743], &C[1188])) && (!eq(z_1828, DARK_805))) ? z_1828 : PALE_807), N((0.05f * num(S_816))));
{ V l_2403 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2403.t != T_OBJ || l_2403.o->kind != K_ARR) js_bad("for of"); else for (int i_2404 = 0; i_2404 < l_2403.o->n; i_2404++) { V m_1872 = l_2403.o->v[i_2404]; (void)m_1872; { (void)({ auto a_2406 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(1.03f), N((num(m_1872) * 0.5f)) })), js_call(on1_1832, 2, Vs({ N(0.42f), N((num(m_1872) * 0.02f)) })), js_call(on1_1832, 2, Vs({ N(0.7f), N((num(m_1872) * 0.75f)) })), js_call(on1_1832, 2, Vs({ N(0.95f), N((num(m_1872) * 0.85f)) })) }), 4); auto a_2407 = b124(c_1827, N(0.22f)); auto a_2408 = N((0.05f * num(S_816))); b129(a_2406, a_2407, a_2408); }); } } }
{ V l_2409 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_2409.t != T_OBJ || l_2409.o->kind != K_ARR) js_bad("for of"); else for (int i_2410 = 0; i_2410 < l_2409.o->n; i_2410++) { V v_1873 = l_2409.o->v[i_2410]; (void)v_1873; { V p_1874 = js_call(on1_1832, 2, Vs({ v_1873, N(0.06f) })); (void)p_1874;
(void)b130(idx(p_1874, 0), idx(p_1874, 1), N((0.06f * num(S_816))), z_1828); } } }
(void)({ auto a_2412 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_1832, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_2413 = N((0.045f * num(S_816))); auto a_2414 = b124(c_1827, N(0.3f)); auto a_2415 = UNDEF; b128(a_2412, a_2413, a_2414, a_2415); }); }
if (tru(get(s_1825, W[756], &C[1189]))) { (void)js_call(neck_1865, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_2416 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_1832, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_1832, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_2417 = N((0.17f * num(S_816))); auto a_2418 = b124(c_1827, N(0.16f)); auto a_2419 = UNDEF; b128(a_2416, a_2417, a_2418, a_2419); });
(void)({ auto a_2420 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_1832, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_2421 = N((0.17f * num(S_816))); auto a_2422 = b124(c_1827, N(0.16f)); auto a_2423 = UNDEF; b128(a_2420, a_2421, a_2422, a_2423); }); }
if (tru(get(s_1825, W[754], &C[1190]))) { (void)js_call(neck_1865, 3, Vs({ N(0.12f), N(0.5f), b124(E[2], N(0.06f)) }));
{ V l_2424 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2424.t != T_OBJ || l_2424.o->kind != K_ARR) js_bad("for of"); else for (int i_2425 = 0; i_2425 < l_2424.o->n; i_2425++) { V m_1875 = l_2424.o->v[i_2425]; (void)m_1875; { (void)b128(js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(0.9f), N((num(m_1875) * 0.3f)) })), js_call(on1_1832, 2, Vs({ N(0.66f), N((num(m_1875) * 0.3f)) })) }), 2), N((0.06f * num(S_816))), z_1828, UNDEF); } } }
(void)({ auto a_2427 = js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_1832, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_1832, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_1832, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_2428 = b124(c_1827, N(0.12f)); auto a_2429 = N((0.08f * num(S_816))); b129(a_2427, a_2428, a_2429); }); }
if (tru(get(s_1825, W[759], &C[1191]))) { V p_1876 = js_call(on1_1832, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_1876;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(p_1876, 0), idx(p_1876, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[718], &C[1192]), W[333], &C[1193]), W[581], &C[1194]), 0)), num(idx(get(get(get(E[0], W[718], &C[1195]), W[333], &C[1196]), W[581], &C[1197]), 1)))) }));
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ js_call(cl_801, 3, Vs({ idx(get(get(get(E[0], W[718], &C[1198]), W[333], &C[1199]), W[427], &C[1200]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_1825, W[759], &C[1201]), S(W[760])))) { (void)b187((0.3f * num(S_816))); } else { (void)b186((0.36f * num(S_816)), 0.45f); }
set(g_815, W[645], z_1828, &C[1202]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr); }
if (tru(get(s_1825, W[751], &C[1203]))) { V p_1877 = js_call(on1_1832, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_1877;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
set(g_815, W[642], val((0.1f * num(S_816))), &C[1204]);
set(g_815, W[643], z_1828, &C[1205]);
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[648], M_ellipse, 7, Vs({ idx(p_1877, 0), idx(p_1877, 1), N(((0.27f * num(S_816)) * mx(0.1f, num(idx(get(get(get(E[0], W[718], &C[1206]), W[333], &C[1207]), W[427], &C[1208]), 0))))), N((0.27f * num(S_816))), N((float)(0)), N((float)(0)), N(TAU_803) }));
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr); } }
if (tru(get(s_1825, W[748], &C[1209]))) { { int i_1878 = 0; (void)i_1878; for (; ((i_1878 < 5)); i_1878++) { float v_1879 = (0.02f + ((float)(i_1878) * 0.19f)); (void)v_1879;
V p_1880 = js_arr(nullptr, 0); (void)p_1880;
{ int k_1881 = (-5); (void)k_1881; for (; ((k_1881 <= 5)); k_1881++) { float a_1882 = ((((float)(k_1881) / (float)(5)) * PI_802) / (float)(2)); (void)a_1882;
V F_1883 = get(get(E[0], W[718], &C[1210]), W[333], &C[1211]); (void)F_1883;
float y_1884 = atan2f(num(idx(get(F_1883, W[583], &C[1212]), 0)), num(idx(get(F_1883, W[583], &C[1213]), 2))); (void)y_1884;
(void)js_mcall(p_1880, W[431], M_push, 1, Vs({ js_call(on1_1832, 2, Vs({ N(v_1879), N((a_1882 - y_1884)) })) })); } }
(void)b128(p_1880, N((0.13f * num(S_816))), z_1828, UNDEF); } } }
if (tru(get(s_1825, W[749], &C[1214]))) { (void)b264(E[0], N((num(get(s_1825, W[755], &C[1215])) - 0.02f)), js_add(get(s_1825, W[755], &C[1216]), 0.06f), num(more_1829), b124(c_1827, N(0.22f)), 0.2f); }
if (tru(get(s_1825, W[756], &C[1217]))) { (void)b264(E[0], N(0.13f), N(0.2f), num(js_add(more_1829, 0.02f)), DARK_805, 0.1f);
if (tru(front_1831)) { { V l_2430 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2430.t != T_OBJ || l_2430.o->kind != K_ARR) js_bad("for of"); else for (int i_2431 = 0; i_2431 < l_2430.o->n; i_2431++) { V m_1885 = l_2430.o->v[i_2431]; (void)m_1885; { (void)b128(js_arr(Vs({ js_call(on1_1832, 3, Vs({ N(0.16f), N((num(m_1885) * 0.06f)), N(0.04f) })), js_call(on1_1832, 3, Vs({ N((-0.12f)), N((num(m_1885) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_816))), DARK_805, UNDEF); } } } } }
if (tru(get(s_1825, W[761], &C[1218]))) { (void)b264(E[0], N(0.3f), N(0.35f), num(more_1829), b124(c_1827, N(0.22f)), 0.1f); }
if (tru(get(s_1825, W[742], &C[1219]))) { (void)b264(E[0], N((-0.06f)), N(0.3f), num(js_add(more_1829, 0.03f)), c_1827, 0.2f);
{ V l_2433 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2433.t != T_OBJ || l_2433.o->kind != K_ARR) js_bad("for of"); else for (int i_2434 = 0; i_2434 < l_2433.o->n; i_2434++) { V m_1886 = l_2433.o->v[i_2434]; (void)m_1886; { { V l_2436 = js_arr(Vs({ N((float)(0)), N(PI_802) }), 2); if (l_2436.t != T_OBJ || l_2436.o->kind != K_ARR) js_bad("for of"); else for (int i_2437 = 0; i_2437 < l_2436.o->n; i_2437++) { V z0_1887 = l_2436.o->v[i_2437]; (void)z0_1887; { V a_1888 = js_add(z0_1887, (num((tru(z0_1887) ? N((-num(m_1886))) : m_1886)) * 0.55f)); (void)a_1888;
V p_1889 = js_mcall(E[0], W[223], M_none, 3, Vs({ N(0.72f), a_1888, js_add(more_1829, 0.02f) })); (void)p_1889;
if (((num(idx(js_call(sub_795, 2, Vs({ p_1889, js_mcall(E[0], W[719], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b128(js_arr(Vs({ b127(p_1889), b127(js_mcall(E[0], W[223], M_none, 3, Vs({ N(1.02f), a_1888, N(0.04f) }))) }), 2), N((0.16f * num(S_816))), c_1827, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[718], &C[1220]), W[333], &C[1221]), W[583], &C[1222]), 2)) > 0.06f))) { (void)b129(js_arr(Vs({ js_call(on1_1832, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_1832, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_1832, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_1832, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_1827, N((0.08f * num(S_816))));
{ V l_2439 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2439.t != T_OBJ || l_2439.o->kind != K_ARR) js_bad("for of"); else for (int i_2440 = 0; i_2440 < l_2439.o->n; i_2440++) { V m_1890 = l_2439.o->v[i_2440]; (void)m_1890; { V p_1891 = js_call(on1_1832, 2, Vs({ N(0.72f), N((num(m_1890) * 0.55f)) })); (void)p_1891;
(void)b130(idx(p_1891, 0), idx(p_1891, 1), N((0.065f * num(S_816))), z_1828); } } } } }
return UNDEF;
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:315 */
static V b283(V B_1816, V L_1817, V T_1818) {
V D_1819 = get(B_1816, W[562], &C[1129]); (void)D_1819;
V skin_1820 = idx(get(get(P_791, W[402], &C[1130]), W[223], &C[1131]), get(get(get(B_1816, W[561], &C[1132]), W[73], &C[1133]), W[71], &C[1134])); (void)skin_1820;
V q_1821 = get(B_1816, W[558], &C[1135]); (void)q_1821;
if (((eq(get(B_1816, W[752], &C[1136]), S(W[104]))) || (eq(get(B_1816, W[752], &C[1137]), S(W[109]))))) { (void)b264(T_1818, N((float)(0)), N(0.95f), (-0.03f), S(W[681]), 0.16f); }
(void)js_call(L_1817, 2, Vs({ S(W[109]), js_fn(w284, Vs({ T_1818 }), 1) }));
(void)({ auto a_2378 = js_arr(Vs({ b127(js_mcall(T_1818, W[719], M_none, 1, Vs({ N(0.98f) }))), b127(idx(q_1821, get(I_793, W[607], &C[1145]))) }), 2); auto a_2379 = N(((0.5f * num(get(D_1819, W[557], &C[1146]))) * num(S_816))); auto a_2380 = b124(skin_1820, N(0.12f)); auto a_2381 = UNDEF; b128(a_2378, a_2379, a_2380, a_2381); });
(void)js_call(L_1817, 2, Vs({ S(W[104]), js_fn(w285, Vs({ T_1818, q_1821, skin_1820, D_1819 }), 4) }));
return UNDEF;
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:344 */
static V b292(V s_1900, V p_1901) {
return js_add(s_1900, idx(p_1901, 1));
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:344 */
static V b293(V s_1902, V p_1903) {
return js_add(s_1902, idx(p_1903, 1));
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:344 */
static V b291(V B_1892) {
V h_1893 = get(B_1892, W[569], &C[1223]); (void)h_1893;
if (((!tru(h_1893) || !tru(get(h_1893, W[445], &C[1224]))) || !tru(get(h_1893, W[591], &C[1225])))) { return UNDEF; }
V c_1894 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1892, W[561], &C[1226]), get(h_1893, W[405], &C[1227]) })); (void)c_1894;
V top_1895 = js_mcall(get(h_1893, W[591], &C[1228]), W[81], M_map, 1, Vs({ at_819 })); (void)top_1895;
V bot_1896 = js_mcall(get(h_1893, W[445], &C[1229]), W[81], M_map, 1, Vs({ at_819 })); (void)bot_1896;
(void)b129(b261(js_mcall(top_1895, W[496], M_concat, 1, Vs({ bot_1896 }))), c_1894, N((0.14f * num(S_816))));
float inside_1897 = ((num(js_mcall(get(h_1893, W[445], &C[1230]), W[715], M_reduce, 2, Vs({ js_fn(w292, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_1893, W[591], &C[1231]), W[715], M_reduce, 2, Vs({ js_fn(w293, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_1897;
V low_1898 = b261(bot_1896); (void)low_1898;
(void)b129(low_1898, b124(c_1894, N((((inside_1897 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_816))));
V kind_1899 = ((eq(get(h_1893, W[405], &C[1232]), S(W[109]))) ? js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1892, W[561], &C[1233]), S(W[109]) })) : S(W[167])); (void)kind_1899;
if (((eq(kind_1899, S(W[373]))) || (eq(kind_1899, S(W[374]))))) { V col_1904 = ({ auto t_2442 = js_mcall(P_791, W[30], M_trim, 2, Vs({ get(B_1892, W[561], &C[1234]), S(W[109]) })); tru(t_2442) ? t_2442 : b124(c_1894, N(0.24f)); }); (void)col_1904;
{ int i_1905 = 0; (void)i_1905; for (; ((i_1905 < 8)); i_1905++) { if ((((num(idx(idx(get(h_1893, W[445], &C[1235]), i_1905), 2)) - num(idx(idx(get(B_1892, W[558], &C[1236]), get(I_793, W[605], &C[1237])), 2))) > (-0.1f)))) { (void)b128(js_arr(Vs({ idx(top_1895, i_1905), idx(bot_1896, i_1905) }), 2), N((((eq(kind_1899, S(W[373]))) ? 0.08f : 0.05f) * num(S_816))), col_1904, UNDEF); } } } }
return UNDEF;
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:346 */
static bool b296(V s_1912) {
return (eq(get(s_1912, W[664], &C[1239]), S(W[674])));
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:346 */
static V b295(V B_1908) {
V l_1909 = js_mcall(get(B_1908, W[568], &C[1238]), W[80], M_filter, 1, Vs({ js_fn(w296, nullptr, 0) })); (void)l_1909;
if (!tru(js_len(l_1909))) { return UNDEF; }
V c_1910 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1908, W[561], &C[1240]), S(W[107]) })); (void)c_1910;
V n_1911 = get(idx(l_1909, 0), W[423], &C[1241]); (void)n_1911;
{ int i_1913 = 0; (void)i_1913; for (; (((float)(i_1913) < (js_len(l_1909) - (float)(1)))); i_1913++) { V a_1914 = js_mcall(get(idx(l_1909, i_1913), W[445], &C[1242]), W[81], M_map, 1, Vs({ at_819 })); (void)a_1914;
V b_1915 = js_mcall(get(idx(l_1909, (i_1913 + 1)), W[445], &C[1243]), W[81], M_map, 1, Vs({ at_819 })); (void)b_1915;
{ int k_1916 = 0; (void)k_1916; for (; (((float)(k_1916) < num(n_1911))); k_1916++) { (void)b129(js_arr(Vs({ idx(a_1914, k_1916), idx(b_1915, k_1916), idx(b_1915, (k_1916 + 1)), idx(a_1914, (k_1916 + 1)) }), 4), (tru((i_1913 % 2)) ? b124(c_1910, N(0.07f)) : c_1910), N((0.06f * num(S_816)))); } } } }
return UNDEF;
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:345 */
static V b294(V b_1906, V i_1907) {
return idx(get(b_1906, W[558], &C[1247]), i_1907);
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:350 */
static V b299(V *E, V v_1931) {
return js_mcall(E[0], W[223], M_none, 3, Vs({ v_1931, N((float)(0)), E[1] }));
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:350 */
static V b300(V *E, V v_1932, V fn_1933) {
if (((num(idx(get(E[0], W[583], &C[1259]), 2)) < 0.05f))) { return UNDEF; }
V o_1934 = b127(js_call(E[1], 1, Vs({ v_1932 }))); (void)o_1934;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(o_1934, 0), idx(o_1934, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[581], &C[1260]), 0)), num(idx(get(E[0], W[581], &C[1261]), 1)))) }));
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ N(((num(S_816) * num(E[2])) * num(js_call(cl_801, 3, Vs({ idx(get(E[0], W[427], &C[1262]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_816) * num(E[2]))) }));
(void)js_call(fn_1933, 0, nullptr);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:351 */
static V b301(V *E) {
{ V l_2446 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2446.t != T_OBJ || l_2446.o->kind != K_ARR) js_bad("for of"); else for (int i_2447 = 0; i_2447 < l_2446.o->n; i_2447++) { V m_1935 = l_2446.o->v[i_2447]; (void)m_1935; { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((num(m_1935) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N((num(m_1935) * 0.3f)), N((-0.28f)), N((num(m_1935) * 0.56f)), N((-0.36f)), N((num(m_1935) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((num(m_1935) * 0.5f)), N(0.02f), N((num(m_1935) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N((num(m_1935) * 0.56f)), N(0.38f), N((num(m_1935) * 0.3f)), N(0.28f), N((num(m_1935) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], E[0], &C[1263]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); } } }
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[708], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_815, W[645], b124(E[0], N(0.3f)), &C[1264]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301(E)); }
/* a function, avatar-draw.js:352 */
static V b302(V *E) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], E[0], &C[1265]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], b124(E[0], N(0.25f)), &C[1266]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302(E)); }
/* loop, avatar-draw.js:353 */
static V b303(V *E, V v0_1936, V v1_1937, float n_1938, float w_1939, V col_1940) {
V o_1941 = js_arr(nullptr, 0); (void)o_1941;
{ int i_1942 = 0; (void)i_1942; for (; (((float)(i_1942) <= n_1938)); i_1942++) { V a_1943 = js_call(mix_800, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_1942) / n_1938)) })); (void)a_1943;
V v_1944 = js_call(mix_800, 3, Vs({ v0_1936, v1_1937, N(cosf(((num(a_1943) * PI_802) / (float)(3)))) })); (void)v_1944;
V q_1945 = js_mcall(E[0], W[223], M_none, 3, Vs({ v_1944, N((num(a_1943) * 0.8f)), E[1] })); (void)q_1945;
if (((num(idx(js_call(sub_795, 2, Vs({ q_1945, js_mcall(E[0], W[719], M_none, 1, Vs({ v_1944 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_1941, W[431], M_push, 1, Vs({ b127(q_1945) })); } } }
(void)b128(o_1941, N((w_1939 * num(S_816))), col_1940, UNDEF);
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:354 */
static V b304(V *E) {
(void)b130(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[352]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[352]))) ? S(W[706]) : E[1]));
if ((eq(E[0], S(W[352])))) { (void)b186(0.14f, 0.45f);
set(g_815, W[645], S(W[762]), &C[1267]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr); }
return UNDEF;
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304(E)); }
/* a function, avatar-draw.js:356 */
static V b305(V *E, V q_1953, float i_1954) {
if (((eq(get(q_1953, W[405], &C[1269]), S(W[107]))) && ((num(idx(get(get(get(E[0], W[718], &C[1270]), W[333], &C[1271]), W[583], &C[1272]), 2)) > (-0.2f))))) { (void)b169(q_1953, b124(E[1], N((tru(fmodf(i_1954, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:357 */
static V b306(V *E) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], E[0], &C[1275]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
{ V l_2449 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_2449.t != T_OBJ || l_2449.o->kind != K_ARR) js_bad("for of"); else for (int i_2450 = 0; i_2450 < l_2449.o->n; i_2450++) { V t_2451 = l_2449.o->v[i_2450]; V x_1955 = idx(t_2451, 0); (void)x_1955; V y_1956 = idx(t_2451, 1); (void)y_1956; { (void)b130(x_1955, y_1956, N(0.05f), b125(E[0])); } } }
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306(E)); }
/* a function, avatar-draw.js:348 */
static V b298(V *E, V b_1920) {
if ((eq(js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1920, W[561], &C[1244]), S(W[107]) })), S(W[354])))) { if (tru(get(E[0], W[474], &C[1245]))) { V c_1929 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1920, W[561], &C[1246]), S(W[107]) })); (void)c_1929;
V l_1930 = js_mcall(js_arr(Vs({ b294(b_1920, get(I_793, W[608], &C[1248])), js_mcall(E[0], W[719], M_none, 1, Vs({ N(0.94f) })), b294(b_1920, get(I_793, W[609], &C[1249])) }), 3), W[81], M_map, 1, Vs({ at_819 })); (void)l_1930;
(void)b128(b134(({ V t_2443 = js_arr(nullptr, 0); js_push_all(t_2443, idx(l_1930, 0)); js_push(t_2443, N((float)(0))); t_2443; }), js_arr(Vs({ idx(idx(l_1930, 1), 0), js_add(idx(idx(l_1930, 1), 1), (0.12f * num(S_816))), N((float)(0)) }), 3), ({ V t_2444 = js_arr(nullptr, 0); js_push_all(t_2444, idx(l_1930, 2)); js_push(t_2444, N((float)(0))); t_2444; }), (float)(8), 0.4f), N((0.16f * num(S_816))), c_1929, UNDEF);
(void)b130(idx(idx(l_1930, 1), 0), js_add(idx(idx(l_1930, 1), 1), (0.06f * num(S_816))), N((0.12f * num(S_816))), S(W[706])); }
return UNDEF; }
V kind_1921 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1920, W[561], &C[1250]), S(W[107]) })); (void)kind_1921;
V c_1922 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(b_1920, W[561], &C[1251]), S(W[107]) })); (void)c_1922;
V s_1923 = b165(num(get(get(get(b_1920, W[561], &C[1252]), W[107], &C[1253]), W[23], &C[1254]))); (void)s_1923;
V F_1924 = get(get(E[0], W[718], &C[1255]), W[333], &C[1256]); (void)F_1924;
if ((eq(kind_1921, S(W[96])))) { return UNDEF; }
V fat_1925 = js_add(({ auto t_2445 = get(idx(SHIRT_870, js_mcall(P_791, W[22], M_none, 2, Vs({ get(b_1920, W[561], &C[1257]), S(W[104]) }))), W[683], &C[1258]); tru(t_2445) ? t_2445 : N((float)(0)); }), 0.06f); (void)fat_1925;
V p_1926 = js_fn(w299, Vs({ E[0], fat_1925 }), 2); (void)p_1926;
V flat_1927 = js_fn(w300, Vs({ F_1924, p_1926, s_1923 }), 3); (void)flat_1927;
if ((eq(kind_1921, S(W[108])))) { (void)js_call(flat_1927, 2, Vs({ N(0.93f), js_fn(w301, Vs({ c_1922 }), 1) })); }
if ((eq(kind_1921, S(W[349])))) { (void)js_call(flat_1927, 2, Vs({ N(0.93f), js_fn(w302, Vs({ c_1922 }), 1) })); }
V loop_1928 = js_fn(w303, Vs({ E[0], fat_1925 }), 2); (void)loop_1928;
if (((eq(kind_1921, S(W[351]))) || (eq(kind_1921, S(W[352]))))) { (void)js_call(loop_1928, 5, Vs({ N(1.04f), N(((eq(kind_1921, S(W[352]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_1921, S(W[352]))) ? 0.1f : 0.06f)), ((eq(kind_1921, S(W[352]))) ? c_1922 : S(W[706])) }));
(void)js_call(flat_1927, 2, Vs({ N(((eq(kind_1921, S(W[352]))) ? 0.48f : 0.74f)), js_fn(w304, Vs({ kind_1921, c_1922 }), 2) })); }
if (((eq(kind_1921, S(W[326]))) || (eq(kind_1921, S(W[355]))))) { { int i_1946 = 0; (void)i_1946; for (; ((i_1946 < 13)); i_1946++) { V a_1947 = js_call(mix_800, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_1946) / (float)(12))) })); (void)a_1947;
V q_1948 = js_mcall(E[0], W[223], M_none, 3, Vs({ js_call(mix_800, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_1947) / 1.7f) * PI_802) / (float)(2))), 0.8f)) })), N((num(a_1947) * 0.75f)), fat_1925 })); (void)q_1948;
V o_1949 = b127(q_1948); (void)o_1949;
if (((num(idx(js_call(sub_795, 2, Vs({ q_1948, js_mcall(E[0], W[719], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_1921, S(W[355])))) { (void)b130(idx(o_1949, 0), idx(o_1949, 1), N(((0.085f * num(s_1923)) * num(S_816))), c_1922); } else { float k_1950 = ((0.13f * num(s_1923)) * num(S_816)); (void)k_1950;
{ int j_1951 = 0; (void)j_1951; for (; ((j_1951 < 5)); j_1951++) { (void)b130(js_add(idx(o_1949, 0), ((cosf(((float)(j_1951) * 1.257f)) * k_1950) * 0.75f)), js_add(idx(o_1949, 1), ((sinf(((float)(j_1951) * 1.257f)) * k_1950) * 0.75f)), N((k_1950 * 0.6f)), (tru((i_1946 % 2)) ? c_1922 : b121(c_1922, PALE_807, N(0.5f)))); } }
(void)b130(idx(o_1949, 0), idx(o_1949, 1), N((k_1950 * 0.5f)), S(W[218])); } } } }
if ((eq(kind_1921, S(W[350])))) { (void)js_mcall(get(b_1920, W[568], &C[1268]), W[717], M_forEach, 1, Vs({ js_fn(w305, Vs({ E[0], c_1922 }), 2) }));
V y_1952 = b127(js_mcall(E[0], W[719], M_none, 1, Vs({ N(1.f) }))); (void)y_1952;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(y_1952, 0), idx(y_1952, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_1924, W[581], &C[1273]), 0)), num(idx(get(F_1924, W[581], &C[1274]), 1)))) }));
(void)b131(N((float)(0)), N(((-0.06f) * num(S_816))), N(((0.6f * powr(num(s_1923), 0.5f)) * num(S_816))), N(((0.27f * powr(num(s_1923), 0.5f)) * num(S_816))), N((float)(0)), c_1922);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr); }
if ((eq(kind_1921, S(W[353])))) { (void)js_call(flat_1927, 2, Vs({ N(0.94f), js_fn(w306, Vs({ c_1922 }), 1) })); }
return UNDEF;
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:347 */
static V b297(V B_1917, V L_1918, V T_1919) {
(void)js_call(L_1918, 2, Vs({ S(W[107]), js_fn(w298, Vs({ T_1919 }), 1) }));
return UNDEF;
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:362 */
static V b308(V *E, float k_1971) {
return b127(js_call(add_794, 3, Vs({ E[0], E[1], N((k_1971 * num(E[2]))) })));
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:362 */
static V b309(V *E, V k_1972, V fn_1973) {
V o_1974 = js_call(E[0], 1, Vs({ k_1972 })); (void)o_1974;
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(o_1974, 0), idx(o_1974, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_815, W[658], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_1973, 0, nullptr);
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:363 */
static bool b310(V v_1979) {
return (eq(get(v_1979, W[405], &C[1287]), S(W[116])));
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static V b311(V *E) {
(void)b186(0.34f, 0.45f);
set(g_815, W[645], E[0], &C[1291]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E)); }
/* a function, avatar-draw.js:365 */
static V b312(V *E) {
{ int i_1982 = 0; (void)i_1982; for (; ((i_1982 < 6)); i_1982++) { (void)b130(N((cosf(((float)(i_1982) * 1.047f)) * 0.22f)), N((sinf(((float)(i_1982) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b130(N((float)(0)), N((float)(0)), N(0.15f), S(W[218]));
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312(E)); }
/* a function, avatar-draw.js:365 */
static V b313(V *E) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], S(W[763]), &C[1292]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)b130(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b130(N((float)(0)), N((-0.72f)), N(0.2f), b121(E[0], PALE_807, N(0.55f)));
return UNDEF;
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E)); }
/* a function, avatar-draw.js:366 */
static V b314(V *E) {
float w_1983 = (sinf((num(({ auto t_2452 = get(E[0], W[72], &C[1293]); tru(t_2452) ? t_2452 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_1983;
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_1983)), N(0.7f), N((0.16f - w_1983)), N(1.1f), N(w_1983) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_1983)) }));
(void)js_mcall(g_815, W[699], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_1983)), N(0.4f), N((0.52f + w_1983)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], E[1], &C[1294]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E)); }
/* a function, avatar-draw.js:367 */
static V b315(V *E) {
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[647], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_802), N(TAU_803) }));
{ int i_1984 = 0; (void)i_1984; for (; ((i_1984 < 4)); i_1984++) { (void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_1984) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_1984) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], E[0], &C[1295]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
{ V l_2453 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_2453.t != T_OBJ || l_2453.o->kind != K_ARR) js_bad("for of"); else for (int i_2454 = 0; i_2454 < l_2453.o->n; i_2454++) { V x_1985 = l_2453.o->v[i_2454]; (void)x_1985; { (void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_815, W[698], M_quadraticCurveTo, 4, Vs({ N((num(x_1985) * 1.9f)), N((-0.3f)), N((num(x_1985) * (float)(2))), N(0.52f) }));
set(g_815, W[642], val(0.04f), &C[1296]);
set(g_815, W[643], b124(E[0], N(0.25f)), &C[1297]);
(void)js_mcall(g_815, W[644], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315(E)); }
/* hold, avatar-draw.js:361 */
static V b307(V B_1957) {
V kind_1958 = js_mcall(P_791, W[22], M_none, 2, Vs({ get(B_1957, W[561], &C[1276]), S(W[116]) })); (void)kind_1958;
if ((eq(kind_1958, S(W[96])))) { return UNDEF; }
V c_1959 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1957, W[561], &C[1277]), S(W[116]) })); (void)c_1959;
float s_1960 = (1.25f * num(b165(num(get(get(get(B_1957, W[561], &C[1278]), W[116], &C[1279]), W[23], &C[1280]))))); (void)s_1960;
V q_1961 = get(B_1957, W[558], &C[1281]); (void)q_1961;
V F_1962 = get(js_mcall(B_1957, W[604], M_none, 0, nullptr), W[333], &C[1282]); (void)F_1962;
V h_1963 = idx(q_1961, get(I_793, W[613], &C[1283])); (void)h_1963;
V e_1964 = js_call(unit_797, 1, Vs({ js_call(sub_795, 2, Vs({ h_1963, idx(q_1961, get(I_793, W[611], &C[1284])) })) })); (void)e_1964;
V up_1965 = js_call(unit_797, 1, Vs({ js_call(add_794, 3, Vs({ js_call(add_794, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_1962, W[581], &C[1285]), N(0.9f) })), e_1964, N(0.35f) })) })); (void)up_1965;
V P1_1966 = js_fn(w308, Vs({ h_1963, up_1965, val(s_1960) }), 3); (void)P1_1966;
V a_1967 = js_call(P1_1966, 1, Vs({ N((float)(0)) })); (void)a_1967;
float z_1968 = atan2f((num(idx(js_call(P1_1966, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_1967, 0))), (num(idx(a_1967, 1)) - num(idx(js_call(P1_1966, 1, Vs({ N((float)(1)) })), 1)))); (void)z_1968;
float K_1969 = (num(S_816) * s_1960); (void)K_1969;
V turned_1970 = js_fn(w309, Vs({ P1_1966, val(z_1968), val(K_1969) }), 3); (void)turned_1970;
if ((eq(kind_1958, S(W[389])))) { V t_1975 = js_mcall(get(B_1957, W[568], &C[1286]), W[74], M_find, 1, Vs({ js_fn(w310, nullptr, 0) })); (void)t_1975;
if ((!tru(t_1975) || !tru(get(t_1975, W[445], &C[1288])))) { return UNDEF; }
V p_1976 = js_mcall(get(t_1975, W[445], &C[1289]), W[81], M_map, 1, Vs({ at_819 })); (void)p_1976;
V o_1977 = idx(p_1976, (js_len(p_1976) - (float)(1))); (void)o_1977;
V d_1978 = idx(p_1976, (js_len(p_1976) - (float)(2))); (void)d_1978;
(void)b128(p_1976, N((0.045f * num(S_816))), DARK_805, UNDEF);
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ idx(o_1977, 0), idx(o_1977, 1) }));
(void)js_mcall(g_815, W[657], M_rotate, 1, Vs({ N(atan2f((num(idx(o_1977, 0)) - num(idx(d_1978, 0))), (num(idx(d_1978, 1)) - num(idx(o_1977, 1))))) }));
(void)b131(N((float)(0)), N(((-0.75f) * K_1969)), N((0.68f * K_1969)), N((0.82f * K_1969)), N((float)(0)), c_1959);
(void)js_mcall(g_815, W[638], M_beginPath, 0, nullptr);
(void)js_mcall(g_815, W[639], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_1969)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N(((-0.12f) * K_1969)), N((0.12f * K_1969)) }));
(void)js_mcall(g_815, W[640], M_lineTo, 2, Vs({ N((0.12f * K_1969)), N((0.12f * K_1969)) }));
(void)js_mcall(g_815, W[641], M_closePath, 0, nullptr);
set(g_815, W[645], c_1959, &C[1290]);
(void)js_mcall(g_815, W[646], M_fill, 0, nullptr);
(void)b131(N(((-0.26f) * K_1969)), N(((-1.02f) * K_1969)), N((0.11f * K_1969)), N((0.2f * K_1969)), N(0.5f), b121(c_1959, PALE_807, N(0.6f)));
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_1958, S(W[390])))) { (void)b128(js_arr(Vs({ js_call(P1_1966, 1, Vs({ N((-0.15f)) })), js_call(P1_1966, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_1969)), DARK_805, UNDEF);
V o_1980 = js_call(P1_1966, 1, Vs({ N(0.8f) })); (void)o_1980;
(void)b130(idx(o_1980, 0), idx(o_1980, 1), N((0.23f * K_1969)), c_1959); }
if ((eq(kind_1958, S(W[393])))) { (void)b128(js_arr(Vs({ js_call(P1_1966, 1, Vs({ N((-0.2f)) })), js_call(P1_1966, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_1969)), DARK_805, UNDEF);
(void)js_call(turned_1970, 2, Vs({ N(1.15f), js_fn(w311, Vs({ c_1959 }), 1) })); }
if ((eq(kind_1958, S(W[392])))) { V o_1981 = js_call(P1_1966, 1, Vs({ N(0.5f) })); (void)o_1981;
(void)b130(idx(o_1981, 0), idx(o_1981, 1), N((0.38f * K_1969)), c_1959);
(void)b130(N((num(idx(o_1981, 0)) - (0.12f * K_1969))), N((num(idx(o_1981, 1)) - (0.13f * K_1969))), N((0.09f * K_1969)), b121(c_1959, PALE_807, N(0.6f))); }
if ((eq(kind_1958, S(W[391])))) { (void)b128(js_arr(Vs({ js_call(P1_1966, 1, Vs({ N((-0.35f)) })), js_call(P1_1966, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_1969)), S(W[216]), UNDEF);
(void)js_call(turned_1970, 2, Vs({ N(0.9f), js_fn(w312, Vs({ c_1959 }), 1) })); }
if ((eq(kind_1958, S(W[396])))) { (void)js_call(turned_1970, 2, Vs({ N(0.42f), js_fn(w313, Vs({ c_1959 }), 1) })); }
if ((eq(kind_1958, S(W[394])))) { (void)b128(js_arr(Vs({ js_call(P1_1966, 1, Vs({ N((-0.3f)) })), js_call(P1_1966, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_1969)), DARK_805, UNDEF);
(void)js_call(turned_1970, 2, Vs({ N(1.68f), js_fn(w314, Vs({ B_1957, c_1959 }), 2) })); }
if ((eq(kind_1958, S(W[395])))) { (void)b128(js_arr(Vs({ js_call(P1_1966, 1, Vs({ N((-0.25f)) })), js_call(P1_1966, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_1969)), DARK_805, UNDEF);
(void)js_call(turned_1970, 2, Vs({ N(1.75f), js_fn(w315, Vs({ c_1959 }), 1) })); }
return UNDEF;
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:374 */
static V b317(V *E, V part_2009, V fn_2010) {
if ((!tru(E[0]) || (!eq(get(E[1], W[405], &C[1314]), part_2009)))) { return js_call(fn_2010, 1, Vs({ E[2] })); }
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ get(E[1], W[767], &C[1315]), N((float)(0)) }));
(void)js_call(fn_2010, 1, Vs({ E[2] }));
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
(void)js_mcall(g_815, W[656], M_translate, 2, Vs({ N((num(get(E[1], W[767], &C[1316])) - (sgn(num(({ auto t_2458 = get(E[1], W[767], &C[1317]); tru(t_2458) ? t_2458 : N((float)(1)); }))) * num(get(E[1], W[590], &C[1318]))))), N((float)(0)) }));
(void)js_call(fn_2010, 1, Vs({ get(E[1], W[766], &C[1319]) }));
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:375 */
static bool b318(V *E, V m_2011) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_793, W[612], &C[1326]), m_2011)), 2), idx(idx(E[0], js_add(get(I_793, W[610], &C[1327]), m_2011)), 2))) / (float)(2)) > (num(js_call(mix_800, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:375 */
static bool b319(V *E, V m_2012) {
return ((num(idx(idx(E[0], js_add(get(I_793, W[612], &C[1328]), m_2012)), 2)) > num(js_add(idx(idx(E[0], get(I_793, W[607], &C[1329])), 2), (0.35f * num(get(get(E[1], W[562], &C[1330]), W[237], &C[1331])))))));
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:375 */
static bool b320(V *E, V m_2013) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_793, W[616], &C[1332]), m_2013)), 2), idx(idx(E[0], js_add(get(I_793, W[618], &C[1333]), m_2013)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b184(V *E, V s_1254, float i_1255) {
if (((eq(get(s_1254, W[405], &C[1345]), S(W[85]))) && (eq(B((!!tru(get(s_1254, W[474], &C[1346])))), E[0])))) { (void)b169(s_1254, (((eq(get(s_1254, W[664], &C[1347]), S(W[672]))) && tru(fmodf(i_1255, (float)(2)))) ? b124(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b183(V B_1251, V front_1252) {
V c_1253 = js_mcall(P_791, W[29], M_none, 2, Vs({ get(B_1251, W[561], &C[1343]), S(W[85]) })); (void)c_1253;
(void)js_mcall(get(B_1251, W[568], &C[1344]), W[717], M_forEach, 1, Vs({ js_fn(w184, Vs({ front_1252, c_1253 }), 2) }));
return UNDEF;
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:377 */
static V b322(V b_2016) {
(void)b183(b_2016, B(false));
return UNDEF;
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:377 */
static V b321(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w322, nullptr, 0) }));
return UNDEF;
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321(E)); }
/* a function, avatar-draw.js:377 */
static V b325(V *E, V s_2018) {
if ((eq(get(s_2018, W[405], &C[1349]), S(W[99])))) { (void)b169(s_2018, js_mcall(P_791, W[29], M_none, 2, Vs({ get(E[0], W[561], &C[1350]), S(W[99]) }))); }
return UNDEF;
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:377 */
static V b324(V b_2017) {
return js_mcall(get(b_2017, W[568], &C[1348]), W[717], M_forEach, 1, Vs({ js_fn(w325, Vs({ b_2017 }), 1) }));
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:377 */
static V b323(V *E) {
return js_call(E[0], 2, Vs({ S(W[99]), js_fn(w324, nullptr, 0) }));
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323(E)); }
/* a function, avatar-draw.js:379 */
static V b327(V *E, V b_2020) {
return b229(b_2020, E[0], B(true));
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:379 */
static V b328(V *E, V b_2021) {
return b174(b_2021, E[0], B(true));
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:379 */
static V b329(V *E, V b_2022) {
return b223(b_2022, E[0], B(true));
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:379 */
static V b330(V *E, V b_2024) {
return b203(b_2024, E[0], num(E[1]), B(false));
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b331(V *E, V b_2027) {
return b174(b_2027, E[0], B(false));
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b332(V *E, V b_2029) {
return b203(b_2029, E[0], num(E[1]), B(true));
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b333(V *E, V b_2030) {
return b204(b_2030, E[0]);
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b334(V b_2031) {
return b183(b_2031, B(true));
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b335(V b_2032) {

return UNDEF;
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b336(V *E, V b_2033) {
return b223(b_2033, E[0], B(false));
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:381 */
static V b337(V *E, V b_2034) {
return b229(b_2034, E[0], B(false));
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:378 */
static V b326(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[103]), js_fn(w327, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w328, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[99]), js_fn(w329, Vs({ E[1] }), 1) }));
{ V l_2459 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2459.t != T_OBJ || l_2459.o->kind != K_ARR) js_bad("for of"); else for (int i_2460 = 0; i_2460 < l_2459.o->n; i_2460++) { V m_2023 = l_2459.o->v[i_2460]; (void)m_2023; { (void)js_call(E[0], 2, Vs({ S(W[97]), js_fn(w330, Vs({ E[1], m_2023 }), 2) })); } } }
V o_2019 = js_arr(nullptr, 0); (void)o_2019;
{ int i_2025 = 0; (void)i_2025; for (; ((i_2025 < 40)); i_2025++) { float a_2026 = (((float)(i_2025) / (float)(40)) * TAU_803); (void)a_2026;
(void)js_mcall(o_2019, W[431], M_push, 1, Vs({ js_mcall(E[1], W[651], M_none, 2, Vs({ N(cosf(a_2026)), N(sinf(a_2026)) })) })); } }
(void)b129(o_2019, idx(get(get(P_791, W[402], &C[1351]), W[223], &C[1352]), get(get(get(E[2], W[561], &C[1353]), W[73], &C[1354]), W[71], &C[1355])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[583], &C[1356]), 2)) > (-0.45f))))) { (void)b212(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w331, Vs({ E[1] }), 1) }));
{ V l_2462 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2462.t != T_OBJ || l_2462.o->kind != K_ARR) js_bad("for of"); else for (int i_2463 = 0; i_2463 < l_2462.o->n; i_2463++) { V m_2028 = l_2462.o->v[i_2463]; (void)m_2028; { (void)js_call(E[0], 2, Vs({ S(W[97]), js_fn(w332, Vs({ E[1], m_2028 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[98]), js_fn(w333, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w334, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[103]), js_fn(w335, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[99]), js_fn(w336, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[103]), js_fn(w337, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326(E)); }
/* a function, avatar-draw.js:385 */
static V b338(V b_2037) {
if ((tru(get(b_2037, W[569], &C[1367])) && (eq(get(get(b_2037, W[569], &C[1368]), W[405], &C[1369]), S(W[104]))))) { (void)b291(b_2037); }
return UNDEF;
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:385 */
static V b339(V b_2038) {
if ((tru(get(b_2038, W[569], &C[1370])) && (eq(get(get(b_2038, W[569], &C[1371]), W[405], &C[1372]), S(W[109]))))) { (void)b291(b_2038); }
return UNDEF;
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:372 */
static V b316(V ctx_1986, V B_1987, V cam_1988, V slide_1989) {
g_815 = ctx_1986;
S_816 = get(cam_1988, W[764], &C[1298]);
ox_817 = get(cam_1988, W[420], &C[1299]);
oy_818 = get(cam_1988, W[430], &C[1300]);
(void)js_mcall(g_815, W[655], M_save, 0, nullptr);
set(g_815, W[725], ({ auto t_2456 = S(W[726]); set(g_815, W[765], t_2456, &C[1301]); t_2456; }), &C[1302]);
V q_1990 = get(B_1987, W[558], &C[1303]); (void)q_1990;
V two_1991 = ({ auto t_2457 = slide_1989; tru(t_2457) ? get(slide_1989, W[766], &C[1304]) : t_2457; }); (void)two_1991;
set(B_1987, W[237], b140(B_1987), &C[1305]);
if (tru(two_1991)) { set(get(slide_1989, W[766], &C[1307]), W[558], get(B_1987, W[558], &C[1306]), &C[1308]);
set(get(slide_1989, W[766], &C[1310]), W[237], get(B_1987, W[237], &C[1309]), &C[1311]); }
set(B_1987, W[752], (tru(two_1991) ? get(slide_1989, W[405], &C[1312]) : NUL_()), &C[1313]);
V L_1992 = js_fn(w317, Vs({ two_1991, slide_1989, B_1987 }), 3); (void)L_1992;
V H_1993 = get(B_1987, W[237], &C[1320]); (void)H_1993;
V T_1994 = b254(B_1987); (void)T_1994;
V F_1995 = get(T_1994, W[718], &C[1321]); (void)F_1995;
bool facing_1996 = (num(idx(get(get(F_1995, W[237], &C[1322]), W[583], &C[1323]), 2)) >= (-0.08f)); (void)facing_1996;
V chestZ_1997 = idx(idx(q_1990, get(I_793, W[606], &C[1324])), 2); (void)chestZ_1997;
V hipZ_1998 = idx(idx(q_1990, get(I_793, W[605], &C[1325])), 2); (void)hipZ_1998;
V front_1999 = js_fn(w318, Vs({ q_1990, chestZ_1997, hipZ_1998 }), 3); (void)front_1999;
V high_2000 = js_fn(w319, Vs({ q_1990, B_1987 }), 2); (void)high_2000;
V fore_2001 = js_fn(w320, Vs({ q_1990, hipZ_1998 }), 2); (void)fore_2001;
if ((!eq(get(cam_1988, W[768], &C[1334]), N((float)(0))))) { V x_2014 = js_add(ox_817, ((num(js_add(idx(idx(q_1990, get(I_793, W[605], &C[1335])), 0), (num(js_add(idx(idx(q_1990, get(I_793, W[618], &C[1336])), 0), idx(idx(q_1990, get(I_793, W[619], &C[1337])), 0))) / (float)(2)))) / (float)(2)) * num(S_816))); (void)x_2014;
V h_2015 = js_call(cl_801, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_1990, get(I_793, W[618], &C[1338])), 1)), num(idx(idx(q_1990, get(I_793, W[619], &C[1339])), 1))), num(idx(idx(q_1990, get(I_793, W[605], &C[1340])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2015;
set(g_815, W[769], val(0.16f), &C[1341]);
(void)b131(x_2014, js_add(oy_818, (0.06f * num(S_816))), N(((1.7f * num(h_2015)) * num(S_816))), N(((0.34f * num(h_2015)) * num(S_816))), N((float)(0)), DARK_805);
set(g_815, W[769], val(1), &C[1342]); }
V hangBack_2002 = js_fn(w321, Vs({ L_1992 }), 1); (void)hangBack_2002;
V wires_2003 = js_fn(w323, Vs({ L_1992 }), 1); (void)wires_2003;
V head_2004 = js_fn(w326, Vs({ L_1992, H_1993, B_1987, val(facing_1996) }), 4); (void)head_2004;
bool body0_2005 = (num(idx(get(get(F_1995, W[333], &C[1357]), W[583], &C[1358]), 2)) >= (float)(0)); (void)body0_2005;
if ((body0_2005)) { (void)js_call(L_1992, 2, Vs({ S(W[107]), cape_881 })); }
if ((facing_1996)) { (void)js_call(hangBack_2002, 0, nullptr); }
bool low_2006 = (num(idx(idx(q_1990, get(I_793, W[607], &C[1359])), 2)) < (num(chestZ_1997) - 0.5f)); (void)low_2006;
V order_2007 = (((num(js_add(idx(idx(q_1990, get(I_793, W[616], &C[1360])), 2), idx(idx(q_1990, get(I_793, W[618], &C[1361])), 2))) < num(js_add(idx(idx(q_1990, get(I_793, W[617], &C[1362])), 2), idx(idx(q_1990, get(I_793, W[619], &C[1363])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2007;
if ((low_2006)) { (void)js_call(head_2004, 0, nullptr); }
{ V l_2465 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2465.t != T_OBJ || l_2465.o->kind != K_ARR) js_bad("for of"); else for (int i_2466 = 0; i_2466 < l_2465.o->n; i_2466++) { V m_2035 = l_2465.o->v[i_2466]; (void)m_2035; { if (!tru(js_call(front_1999, 1, Vs({ m_2035 })))) { if (tru(m_2035)) { (void)js_call(L_1992, 2, Vs({ S(W[116]), hold_883 })); }
(void)b277(B_1987, m_2035, L_1992, B(true)); } } } }
V farLeg_2008 = (((fabsf(num(idx(get(get(F_1995, W[553], &C[1364]), W[427], &C[1365]), 0))) < 0.8f)) ? idx(order_2007, 0) : N((float)((-1)))); (void)farLeg_2008;
{ V l_2468 = order_2007; if (l_2468.t != T_OBJ || l_2468.o->kind != K_ARR) js_bad("for of"); else for (int i_2469 = 0; i_2469 < l_2468.o->n; i_2469++) { V m_2036 = l_2468.o->v[i_2469]; (void)m_2036; { if (!tru(js_call(fore_2001, 1, Vs({ m_2036 })))) { (void)b266(B_1987, m_2036, L_1992, B(eq(m_2036, farLeg_2008))); } } } }
if ((!eq(idx(idx(q_1990, get(I_793, W[605], &C[1366])), 1), UNDEF))) { (void)js_call(L_1992, 2, Vs({ S(W[104]), js_fn(w338, nullptr, 0) })); }
(void)js_call(L_1992, 2, Vs({ S(W[109]), js_fn(w339, nullptr, 0) }));
(void)b283(B_1987, L_1992, T_1994);
{ V l_2471 = order_2007; if (l_2471.t != T_OBJ || l_2471.o->kind != K_ARR) js_bad("for of"); else for (int i_2472 = 0; i_2472 < l_2471.o->n; i_2472++) { V m_2039 = l_2471.o->v[i_2472]; (void)m_2039; { if (tru(js_call(fore_2001, 1, Vs({ m_2039 })))) { (void)b266(B_1987, m_2039, L_1992, B(eq(m_2039, farLeg_2008))); } } } }
(void)b297(B_1987, L_1992, T_1994);
(void)js_call(wires_2003, 0, nullptr);
if (!(body0_2005)) { (void)js_call(L_1992, 2, Vs({ S(W[107]), cape_881 })); }
{ V l_2474 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2474.t != T_OBJ || l_2474.o->kind != K_ARR) js_bad("for of"); else for (int i_2475 = 0; i_2475 < l_2474.o->n; i_2475++) { V m_2040 = l_2474.o->v[i_2475]; (void)m_2040; { if ((tru(js_call(front_1999, 1, Vs({ m_2040 }))) && !tru(js_call(high_2000, 1, Vs({ m_2040 }))))) { if (tru(m_2040)) { (void)js_call(L_1992, 2, Vs({ S(W[116]), hold_883 })); }
(void)b277(B_1987, m_2040, L_1992, B(false)); } } } }
if (!(low_2006)) { (void)js_call(head_2004, 0, nullptr); }
if (!(facing_1996)) { (void)js_call(hangBack_2002, 0, nullptr); }
{ V l_2477 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2477.t != T_OBJ || l_2477.o->kind != K_ARR) js_bad("for of"); else for (int i_2478 = 0; i_2478 < l_2477.o->n; i_2478++) { V m_2041 = l_2477.o->v[i_2478]; (void)m_2041; { if ((tru(js_call(front_1999, 1, Vs({ m_2041 }))) && tru(js_call(high_2000, 1, Vs({ m_2041 }))))) { if (tru(m_2041)) { (void)js_call(L_1992, 2, Vs({ S(W[116]), hold_883 })); }
(void)b277(B_1987, m_2041, L_1992, B(false)); } } } }
(void)js_mcall(g_815, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:389 */
static V b340(V B_2042, V view_2043, float R_2044, float cx_2045, V cy_2046, float follow_2047) {
V D_2048 = get(B_2042, W[562], &C[1373]); (void)D_2048;
V q_2049 = get(B_2042, W[558], &C[1374]); (void)q_2049;
V all_2050 = js_mcall(Y_792, W[626], M_none, 1, Vs({ D_2048 })); (void)all_2050;
V t_2480 = view_2043; V what_2051 = idx(t_2480, 0); (void)what_2051; V r_2052 = idx(t_2480, 1); (void)r_2052;
V k_2053 = get(D_2048, W[237], &C[1375]); (void)k_2053;
V y_2054 = UNDEF; (void)y_2054;
V x_2055 = val(0); (void)x_2055;
V S0_2056 = UNDEF; (void)S0_2056;
V hd_2057 = (tru(q_2049) ? idx(q_2049, get(I_793, W[607], &C[1376])) : js_arr(Vs({ N((float)(0)), N((num(all_2050) - num(k_2053))), N((float)(0)) }), 3)); (void)hd_2057;
if ((eq(what_2051, S(W[231])))) { float h_2058 = (mx(6.4f, num(js_call(mix_800, 3, Vs({ N(7.4f), all_2050, N(0.62f) })))) + 0.5f); (void)h_2058;
S0_2056 = val(((((float)(2) * R_2044) * 0.8f) / h_2058));
return js_objlit(KT[225], Vs({ S0_2056, N((cx_2045 - (((num(idx(idx(q_2049, get(I_793, W[605], &C[1377])), 0)) * 0.35f) * follow_2047) * num(S0_2056)))), js_add(cy_2046, (R_2044 * 0.8f)) }), 3); }
if ((((eq(what_2051, S(W[237]))) || (eq(what_2051, S(W[85])))) || (eq(what_2051, S(W[103]))))) { S0_2056 = val(((R_2044 * 0.72f) / (num(r_2052) * num(k_2053))));
y_2054 = js_add(idx(hd_2057, 1), (((eq(what_2051, S(W[103]))) ? 0.55f : ((eq(what_2051, S(W[85]))) ? 0.18f : (float)(0))) * num(k_2053)));
x_2055 = idx(hd_2057, 0);
V z_2059 = idx(hd_2057, 2); (void)z_2059;
return js_objlit(KT[225], Vs({ S0_2056, N((cx_2045 - (num(x_2055) * num(S0_2056)))), js_add(cy_2046, ((num(y_2054) - (num(z_2059) * 0.16f)) * num(S0_2056))) }), 3); }
if ((eq(what_2051, S(W[117])))) { S0_2056 = val(((R_2044 * 0.7f) / num(r_2052)));
y_2054 = val((num(js_add(idx(idx(q_2049, get(I_793, W[612], &C[1378])), 1), idx(idx(q_2049, get(I_793, W[613], &C[1379])), 1))) / (float)(2)));
x_2055 = val((num(js_add(idx(idx(q_2049, get(I_793, W[612], &C[1380])), 0), idx(idx(q_2049, get(I_793, W[613], &C[1381])), 0))) / (float)(2)));
return js_objlit(KT[225], Vs({ S0_2056, N((cx_2045 - (num(x_2055) * num(S0_2056)))), js_add(cy_2046, ((num(y_2054) - (num(js_add(idx(idx(q_2049, get(I_793, W[612], &C[1382])), 2), idx(idx(q_2049, get(I_793, W[613], &C[1383])), 2))) * 0.08f)) * num(S0_2056))) }), 3); }
if ((eq(what_2051, S(W[333])))) { S0_2056 = val(((R_2044 * 0.64f) / num(r_2052)));
y_2054 = val((num(idx(idx(q_2049, get(I_793, W[606], &C[1384])), 1)) - 0.55f));
x_2055 = idx(idx(q_2049, get(I_793, W[606], &C[1385])), 0); }
if ((eq(what_2051, S(W[364])))) { S0_2056 = val(((R_2044 * 0.6f) / ((num(get(D_2048, W[549], &C[1386])) * 0.5f) + 0.55f)));
y_2054 = val(((num(idx(idx(q_2049, get(I_793, W[605], &C[1387])), 1)) * 0.5f) + 0.2f));
x_2055 = idx(idx(q_2049, get(I_793, W[605], &C[1388])), 0); }
if ((eq(what_2051, S(W[376])))) { S0_2056 = val(((R_2044 * 0.6f) / num(r_2052)));
y_2054 = val((mn(num(idx(idx(q_2049, get(I_793, W[618], &C[1389])), 1)), num(idx(idx(q_2049, get(I_793, W[619], &C[1390])), 1))) + 0.4f));
x_2055 = val((num(js_add(idx(idx(q_2049, get(I_793, W[618], &C[1391])), 0), idx(idx(q_2049, get(I_793, W[619], &C[1392])), 0))) / (float)(2))); }
return js_objlit(KT[225], Vs({ S0_2056, N((cx_2045 - (num(x_2055) * num(S0_2056)))), js_add(cy_2046, (num(y_2054) * num(S0_2056))) }), 3);
return UNDEF;
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* a function, avatar-draw.js:16 */
static float b133(V *E, V j_934) {
return ((((((num(E[0]) * num(E[0])) * num(E[0])) * num(idx(E[1], j_934))) + (((((float)(3) * num(E[0])) * num(E[0])) * num(E[2])) * num(idx(E[3], j_934)))) + (((((float)(3) * num(E[0])) * num(E[2])) * num(E[2])) * num(idx(E[4], j_934)))) + (((num(E[2]) * num(E[2])) * num(E[2])) * num(idx(E[5], j_934))));
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133(E, (n > 0 ? A[0] : UNDEF))); }
/* bez, avatar-draw.js:16 */
static V b132(V a_925, V b_926, V c_927, V d_928, float n_929) {
V o_930 = js_arr(nullptr, 0); (void)o_930;
{ int i_931 = 0; (void)i_931; for (; (((float)(i_931) <= n_929)); i_931++) { float t_932 = ((float)(i_931) / n_929); (void)t_932;
float u_933 = ((float)(1) - t_932); (void)u_933;
(void)js_mcall(o_930, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w133, Vs({ val(u_933), a_925, val(t_932), b_926, c_927, d_928 }), 6) })) })); } }
return o_930;
return UNDEF;
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b159(V *E, V a_1077) {
return b157(num(a_1077), ({ V t_2495 = js_arr(nullptr, 0); js_push_all(t_2495, E[0]); js_push_all(t_2495, SIDE_834); t_2495; }));
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b158(V p_2494) {
V front_1076 = p_2494; (void)front_1076; return js_fn(w159, Vs({ front_1076 }), 1);
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b160(V a_1078) {
return ((((num(a_1078) > (-0.45f))) && ((num(a_1078) < 1.1f))) ? b157((1.1f - num(a_1078)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b158(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1078 })));
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b161(V a_1079) {
return b157(num(a_1079), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b162(V a_1080) {
return b157(num(a_1080), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b163(V a_1081) {
return b157(num(a_1081), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-draw.js */
static void s341(void) {
line_820 = js_fn(w128, nullptr, 0); area_821 = js_fn(w129, nullptr, 0); ball_822 = js_fn(w130, nullptr, 0); oval_823 = js_fn(w131, nullptr, 0); headOf_827 = js_fn(w140, nullptr, 0); on_828 = js_fn(w145, nullptr, 0); cap_829 = js_fn(w146, nullptr, 0); rings_830 = js_fn(w151, nullptr, 0); hangs_841 = js_fn(w166, nullptr, 0); strand_842 = js_fn(w169, nullptr, 0); tufts_843 = js_fn(w171, nullptr, 0); hairTop_848 = js_fn(w174, nullptr, 0); eye_853 = js_fn(w188, nullptr, 0); brow_854 = js_fn(w189, nullptr, 0); nose_855 = js_fn(w190, nullptr, 0); mouth_856 = js_fn(w191, nullptr, 0); beard_857 = js_fn(w193, nullptr, 0); ear_858 = js_fn(w203, nullptr, 0); glasses_859 = js_fn(w204, nullptr, 0); marks_860 = js_fn(w210, nullptr, 0); face_861 = js_fn(w212, nullptr, 0); phones_862 = js_fn(w223, nullptr, 0); hat_864 = js_fn(w229, nullptr, 0); torsoOf_865 = js_fn(w254, nullptr, 0); hull_867 = js_fn(w261, nullptr, 0); trunk_868 = js_fn(w264, nullptr, 0); leg_873 = js_fn(w266, nullptr, 0); shoe_874 = js_fn(w270, nullptr, 0); hands_876 = js_fn(w274, nullptr, 0); arm_877 = js_fn(w277, nullptr, 0); body_878 = js_fn(w283, nullptr, 0); hem_879 = js_fn(w291, nullptr, 0); cape_881 = js_fn(w295, nullptr, 0); tie_882 = js_fn(w297, nullptr, 0); hold_883 = js_fn(w307, nullptr, 0); draw_884 = js_fn(w316, nullptr, 0); camera_885 = js_fn(w340, nullptr, 0); 
P_791 = get(js_global("window"), W[418], &C[1393]);
Y_792 = get(js_global("window"), W[637], &C[1394]);
V t_2481 = Y_792; I_793 = get(t_2481, W[636], &C[1395]); add_794 = get(t_2481, W[628], &C[1396]); sub_795 = get(t_2481, W[629], &C[1397]); dot_796 = get(t_2481, W[630], &C[1398]); unit_797 = get(t_2481, W[631], &C[1399]); len_798 = get(t_2481, W[26], &C[1400]); mid_799 = get(t_2481, W[632], &C[1401]); mix_800 = get(t_2481, W[633], &C[1402]); cl_801 = get(t_2481, W[634], &C[1403]);
PI_802 = 3.14159265f;
TAU_803 = ((float)(2) * PI_802);
HOUSE_804 = ({ auto t_2491 = get(js_global("window"), W[6], &C[1404]); tru(t_2491) ? t_2491 : js_objlit(nullptr, nullptr, 0); });
DARK_805 = ({ auto t_2492 = get(HOUSE_804, W[3], &C[1405]); tru(t_2492) ? t_2492 : S(W[0]); });
LIGHT_806 = ({ auto t_2493 = get(HOUSE_804, W[4], &C[1406]); tru(t_2493) ? t_2493 : S(W[1]); });
PALE_807 = S(W[106]);
rgb_808 = js_fn(w119, nullptr, 0);
tint_809 = js_fn(w121, nullptr, 0);
lum_810 = js_fn(w123, nullptr, 0);
down_811 = js_fn(w124, nullptr, 0);
other_812 = js_fn(w125, nullptr, 0);
trim_813 = js_fn(w126, nullptr, 0);
TALL_814 = js_objlit(KT[226], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_816 = val(40);
ox_817 = val(0);
oy_818 = val(0);
at_819 = js_fn(w127, nullptr, 0);




bez_824 = js_fn(w132, nullptr, 0);
curve_825 = js_fn(w134, nullptr, 0);
some_826 = js_fn(w137, nullptr, 0);




smooth_831 = js_fn(w155, nullptr, 0);
mid2_832 = js_fn(w156, nullptr, 0);
step_833 = js_fn(w157, nullptr, 0);
SIDE_834 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_835 = js_fn(w158, nullptr, 0);
LINE_836 = js_objlit(KT[227], Vs({ b158(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b158(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b158(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b158(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w160, nullptr, 0), js_fn(w161, nullptr, 0), js_fn(w162, nullptr, 0), js_fn(w163, nullptr, 0) }), 8);
HAIR_837 = js_objlit(KT[244], Vs({ js_objlit(KT[228], Vs({ S(W[693]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[229], Vs({ S(W[693]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[230], Vs({ S(W[693]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[231], Vs({ S(W[667]), N(1.16f) }), 2), js_objlit(KT[232], Vs({ S(W[593]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[233], Vs({ S(W[693]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[234], Vs({ S(W[693]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[235], Vs({ S(W[755]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[236], Vs({ S(W[690]), N((float)(1)) }), 2), js_objlit(KT[231], Vs({ S(W[771]), N(1.13f) }), 2), js_objlit(KT[237], Vs({ S(W[755]), N(1.12f), S(W[662]) }), 3), js_objlit(KT[237], Vs({ S(W[770]), N(1.08f), S(W[37]) }), 3), js_objlit(KT[237], Vs({ S(W[667]), N(1.13f), S(W[669]) }), 3), js_objlit(KT[237], Vs({ S(W[593]), N(1.05f), S(W[668]) }), 3), js_objlit(KT[238], Vs({ S(W[593]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[237], Vs({ S(W[770]), N(1.05f), S(W[670]) }), 3), js_objlit(KT[237], Vs({ S(W[770]), N(1.05f), S(W[671]) }), 3), js_objlit(KT[237], Vs({ S(W[693]), N(1.12f), S(W[672]) }), 3), js_objlit(KT[238], Vs({ S(W[770]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[239], Vs({ S(W[593]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[240], Vs({ S(W[693]), N(1.09f), N((float)(1)), S(W[666]) }), 4), js_objlit(KT[237], Vs({ S(W[667]), N(1.07f), S(W[667]) }), 3), js_objlit(KT[241], Vs({ S(W[593]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[37]) }), 4), js_objlit(KT[242], Vs({ S(W[591]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[243], Vs({ S(W[693]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[237], Vs({ S(W[755]), N(1.1f), S(W[37]) }), 3), js_objlit(KT[237], Vs({ S(W[667]), N(1.12f), S(W[665]) }), 3) }), 28);
HATS_838 = js_objlit(KT[245], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_839 = js_fn(w164, nullptr, 0);
big_840 = js_fn(w165, nullptr, 0);



BASE_844 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_845 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_846 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_847 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_849 = js_fn(w183, nullptr, 0);
seg_850 = js_fn(w185, nullptr, 0);
star_851 = js_fn(w186, nullptr, 0);
heart_852 = js_fn(w187, nullptr, 0);










HOME_863 = js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24);


under_866 = js_fn(w260, nullptr, 0);


RAINBOW_869 = js_arr(Vs({ S(W[102]), S(W[219]), S(W[218]), S(W[216]), S(W[111]) }), 5);
SHIRT_870 = js_objlit(KT[262], Vs({ js_objlit(KT[246], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[246], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[247], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[248], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[249], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[250], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[251], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[252], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[253], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[254], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[255], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[256], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[257], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[258], Vs({ N(0.4f), N((-0.1f)), S(W[760]) }), 3), js_objlit(KT[258], Vs({ N(0.93f), N((-0.1f)), S(W[470]) }), 3), js_objlit(KT[259], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[260], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[261], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18);
SHOE_871 = js_objlit(KT[276], Vs({ js_objlit(KT[263], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[264], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[265], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[265], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[266], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[267], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[268], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[269], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[270], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[271], Vs({ N((float)(1)) }), 1), js_objlit(KT[272], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[273], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[274], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[275], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14);
PANTS_872 = js_objlit(KT[277], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[735]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[734]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[736]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[737]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[738]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[739]) }), 3) }), 14);


GRIP_875 = js_objlit(KT[278], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_880 = js_fn(w294, nullptr, 0);





set(js_global("window"), W[399], js_objlit(KT[279], Vs({ draw_884, hangs_841, camera_885, tint_809, lum_810, down_811, other_812, DARK_805, LIGHT_806, PALE_807 }), 10), &C[1407]);

}
/* beside, avatar-round.js:17 */
static V b353(V *E, V way_2576) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1408]), S(W[39])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[561], &C[1409])); }
return (((num(js_add(E[1].o->v[0], way_2576)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_2576) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1410]), S(W[42])))) { return get(E[3].o->v[0], W[561], &C[1411]); }
float n_2577 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[76], &C[1412])); (void)n_2577;
return js_mcall(E[6].o->v[0], W[414], M_none, 4, Vs({ get(E[3].o->v[0], W[561], &C[1413]), get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1414]), S(W[22]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[561], &C[1415]), get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1416])), W[70], &C[1417]), way_2576), n_2577)), n_2577)) }));
return UNDEF;
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b354(V *E, V av_2578) {
(void)js_mcall(E[0].o->v[0], W[577], M_none, 1, Vs({ av_2578 }));
return UNDEF;
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b355(V *E, V way_2579) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1418]), S(W[42])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_2579) }));
return UNDEF; }
V av_2580 = js_call(E[3].o->v[0], 1, Vs({ way_2579 })); (void)av_2580;
if (!tru(av_2580)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1419]), S(W[39])))) { bset(E[4].o, js_add(E[4].o->v[0], way_2579)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_2580 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b356(V *E, V i_2581) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_2581 })));
V m_2582 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_2582;
(void)js_call(E[3].o->v[0], 1, Vs({ m_2582 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b363(V *E, V i_2585, V a_2586) {
V was_2587 = get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1420]); (void)was_2587;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_2585, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_2586) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[44], &C[1421]), W[79], M_includes, 1, Vs({ a_2586 })))) ? a_2586 : S(W[22])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, val(0));
bset(E[8].o, NUL_());
bset(E[9].o, NUL_());
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1422]), S(W[42])))) { if ((!eq(was_2587, S(W[42])))) { (void)js_call(E[10].o->v[0], 1, Vs({ js_call(E[11].o->v[0], 1, Vs({ E[12].o->v[0] })) })); } } else { if ((eq(was_2587, S(W[42])))) { (void)js_mcall(E[13].o->v[0], W[578], M_none, 1, Vs({ E[14].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1423]), S(W[39])))) { bset(E[15].o, js_arr(Vs({ get(E[13].o->v[0], W[561], &C[1424]) }), 1));
bset(E[16].o, val(0)); }
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b365(V p_2589) {
return (eq(get(p_2589, W[75], &C[1426]), S(W[83])));
}
static V w365(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b365((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b366(V *E) {
return js_objlit(KT[280], Vs({ E[0].o->v[0] }), 1);
}
static V w366(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b366(E)); }
/* anyone, avatar-round.js:31 */
static V b364(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_2588 = js_mcall(E[1].o->v[0], W[43], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_2588;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[401], &C[1425]), W[781], M_findIndex, 1, Vs({ js_fn(w365, nullptr, 0) }))));
bset(E[3].o, S(W[22]));
bset(E[4].o, val(0));
bset(E[5].o, NUL_());
bset(E[6].o, val(0));
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_2588 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_2588 }));
bset(E[11].o, get(E[12].o->v[0], W[68], &C[1427]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[578], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[544], M_none, 1, Vs({ S(W[450]) })), js_fn(w366, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E)); }
/* settle, avatar-round.js:38 */
static V b373(V *E) {
if (tru(E[0].o->v[0])) { V w_2591 = get(E[0].o->v[0], W[586], &C[1428]); (void)w_2591;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_2591)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_2591 })); } }
return UNDEF;
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E)); }
/* press, avatar-round.js:39 */
static V b374(V *E, V p_2592) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, val(0));
bset(E[2].o, js_objlit(KT[281], Vs({ p_2592, p_2592, E[3].o->v[0], NUL_(), js_arr(Vs({ ({ V t_2697 = js_arr(nullptr, 0); js_push(t_2697, E[3].o->v[0]); js_push_all(t_2697, p_2592); t_2697; }) }), 1), (((tru(js_call(E[4].o->v[0], 0, nullptr)) && (!eq(E[5].o->v[0], S(W[22])))) && !tru(js_call(E[6].o->v[0], 0, nullptr))) ? idx(idx(get(E[7].o->v[0], W[561], &C[1429]), get(js_call(E[8].o->v[0], 0, nullptr), W[75], &C[1430])), E[5].o->v[0]) : N((float)(0))), ((tru(js_call(E[4].o->v[0], 0, nullptr)) && tru(js_call(E[6].o->v[0], 0, nullptr))) ? idx(idx(get(E[7].o->v[0], W[561], &C[1431]), get(js_call(E[8].o->v[0], 0, nullptr), W[75], &C[1432])), js_call(E[9].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 8));
(void)js_call(E[10].o->v[0], 1, Vs({ p_2592 }));
return UNDEF;
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:40 */
static V b375(V *E, V p_2593) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_2593 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_2594 = E[1].o->v[0]; (void)d_2594;
float dx_2595 = (num(idx(p_2593, 0)) - num(idx(get(d_2594, W[445], &C[1433]), 0))); (void)dx_2595;
float dy_2596 = (num(idx(p_2593, 1)) - num(idx(get(d_2594, W[445], &C[1434]), 1))); (void)dy_2596;
set(d_2594, W[782], p_2593, &C[1435]);
(void)js_mcall(get(d_2594, W[784], &C[1436]), W[431], M_push, 1, Vs({ ({ V t_2698 = js_arr(nullptr, 0); js_push(t_2698, E[2].o->v[0]); js_push_all(t_2698, p_2593); t_2698; }) }));
if (((js_len(get(d_2594, W[784], &C[1437])) > (float)(6)))) { (void)js_mcall(get(d_2594, W[784], &C[1438]), W[787], M_shift, 0, nullptr); }
if (tru(get(d_2594, W[565], &C[1439]))) { (void)js_mcall(E[3].o->v[0], W[596], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_2593 })) }));
return UNDEF; }
if (!tru(get(d_2594, W[783], &C[1440]))) { if (((hyp(dx_2595, dy_2596) < (float)(9)))) { return UNDEF; }
set(d_2594, W[783], (((fabsf(dx_2595) > fabsf(dy_2596))) ? S(W[420]) : S(W[430])), &C[1441]); }
if ((eq(get(d_2594, W[783], &C[1442]), S(W[420])))) { if ((eq(E[5].o->v[0], S(W[22])))) { int w_2597 = (((dx_2595 < (float)(0))) ? 1 : (-1)); (void)w_2597;
V ok_2598 = js_call(E[6].o->v[0], 1, Vs({ N((float)(w_2597)) })); (void)ok_2598;
bset(E[7].o, val((tru(ok_2598) ? dx_2595 : (dx_2595 * 0.25f))));
if (((((!eq(get(js_call(E[8].o->v[0], 0, nullptr), W[75], &C[1443]), S(W[42]))) && tru(ok_2598)) && !tru(js_call(E[9].o->v[0], 0, nullptr))) && (!tru(E[10].o->v[0]) || (!eq(get(E[10].o->v[0], W[422], &C[1444]), N((float)(w_2597))))))) { bset(E[10].o, js_objlit(KT[282], Vs({ N((float)(w_2597)), js_mcall(E[11].o->v[0], W[622], M_none, 2, Vs({ E[3].o->v[0], ok_2598 })) }), 2)); }
if (((tru(js_call(E[9].o->v[0], 0, nullptr)) && tru(ok_2598)) && (!tru(E[10].o->v[0]) || (!eq(get(E[10].o->v[0], W[422], &C[1445]), N((float)(w_2597))))))) { bset(E[10].o, js_objlit(KT[282], Vs({ N((float)(w_2597)), js_mcall(E[11].o->v[0], W[622], M_none, 2, Vs({ E[3].o->v[0], ok_2598 })) }), 2)); }
if (!tru(ok_2598)) { bset(E[10].o, NUL_()); } } else { if (tru(js_call(E[12].o->v[0], 0, nullptr))) { float n_2599 = js_len(js_call(E[13].o->v[0], 0, nullptr)); (void)n_2599;
V f_2600 = js_call(E[14].o->v[0], 3, Vs({ N((num(get(d_2594, W[786], &C[1446])) - (dx_2595 / (float)(36)))), N((float)(0)), N((n_2599 - (float)(1))) })); (void)f_2600;
float i_2601 = rnd(num(f_2600)); (void)i_2601;
bset(E[15].o, val((num(f_2600) - i_2601)));
if ((!eq(N(i_2601), idx(idx(get(E[3].o->v[0], W[561], &C[1447]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1448])), js_call(E[17].o->v[0], 0, nullptr))))) { (void)js_call(E[18].o->v[0], 1, Vs({ js_mcall(E[19].o->v[0], W[414], M_none, 4, Vs({ get(E[3].o->v[0], W[561], &C[1449]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1450]), E[5].o->v[0], N(i_2601) })) }));
(void)js_call(E[20].o->v[0], 0, nullptr); } } else { V v_2602 = js_call(E[14].o->v[0], 1, Vs({ js_add(get(d_2594, W[785], &C[1451]), (dx_2595 / (1.15f * num(E[21].o->v[0])))) })); (void)v_2602;
(void)js_call(E[18].o->v[0], 1, Vs({ js_mcall(E[19].o->v[0], W[414], M_none, 4, Vs({ get(E[3].o->v[0], W[561], &C[1452]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1453]), E[5].o->v[0], N((rnd((num(v_2602) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[20].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:47 */
static V b376(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
V d_2603 = E[0].o->v[0]; (void)d_2603;
V p_2604 = get(d_2603, W[782], &C[1454]); (void)p_2604;
V a_2605 = idx(get(d_2603, W[784], &C[1455]), 0); (void)a_2605;
V z_2606 = idx(get(d_2603, W[784], &C[1456]), (js_len(get(d_2603, W[784], &C[1457])) - (float)(1))); (void)z_2606;
float dt_2607 = mx((float)(16), (num(idx(z_2606, 0)) - num(idx(a_2605, 0)))); (void)dt_2607;
float vx_2608 = ((num(idx(z_2606, 1)) - num(idx(a_2605, 1))) / dt_2607); (void)vx_2608;
float vy_2609 = ((num(idx(z_2606, 2)) - num(idx(a_2605, 2))) / dt_2607); (void)vy_2609;
float dx_2610 = (num(idx(p_2604, 0)) - num(idx(get(d_2603, W[445], &C[1458]), 0))); (void)dx_2610;
float dy_2611 = (num(idx(p_2604, 1)) - num(idx(get(d_2603, W[445], &C[1459]), 1))); (void)dy_2611;
bset(E[0].o, NUL_());
if (tru(get(d_2603, W[565], &C[1460]))) { { V l_2699 = get(E[1].o->v[0], W[563], &C[1461]); if (l_2699.t != T_OBJ || l_2699.o->kind != K_ARR) js_bad("for of"); else for (int i_2700 = 0; i_2700 < l_2699.o->n; i_2700++) { V v_2614 = l_2699.o->v[i_2700]; (void)v_2614; { ({ V t_2702 = v_2614; auto t_2703 = 0; auto t_2704 = js_add(idx(t_2702, t_2703), (num(js_call(E[2].o->v[0], 3, Vs({ N(((vx_2608 * (float)(1000)) / num(get(E[3].o->v[0], W[764], &C[1462])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_2702, t_2703, t_2704); (void)0; });
({ V t_2705 = v_2614; auto t_2706 = 1; auto t_2707 = js_add(idx(t_2705, t_2706), (num(js_call(E[2].o->v[0], 3, Vs({ N((((-vy_2609) * (float)(1000)) / num(get(E[3].o->v[0], W[764], &C[1463])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_2705, t_2706, t_2707); (void)0; }); } } }
(void)js_mcall(E[1].o->v[0], W[597], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_2603, W[783], &C[1464]))) { return js_call(E[4].o->v[0], 1, Vs({ p_2604 })); }
if ((eq(get(d_2603, W[783], &C[1465]), S(W[430])))) { if ((((fabsf(dy_2611) > (0.22f * num(E[5].o->v[0])))) || ((fabsf(vy_2609) > 0.45f)))) { (void)js_call(E[6].o->v[0], 1, Vs({ js_add(E[7].o->v[0], (float)(((((dy_2611 + (vy_2609 * (float)(90))) < (float)(0))) ? 1 : (-1)))) })); }
return UNDEF; }
if ((!eq(E[8].o->v[0], S(W[22])))) { bset(E[9].o, val(0));
return UNDEF; }
int w_2612 = (((num(E[10].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_2612;
V yes_2613 = ({ auto t_2708 = B(((((fabsf(dx_2610) > (0.3f * num(E[5].o->v[0])))) || ((fabsf(vx_2608) > 0.4f))) && ((sgn(({ auto t_2709 = vx_2608; tru(t_2709) ? t_2709 : dx_2610; })) == sgn(dx_2610))))); tru(t_2708) ? js_call(E[11].o->v[0], 1, Vs({ N((float)(w_2612)) })) : t_2708; }); (void)yes_2613;
bset(E[12].o, js_objlit(KT[283], Vs({ N((float)((tru(yes_2613) ? w_2612 : 0))), N((tru(yes_2613) ? ((float)((-w_2612)) * num(js_call(E[13].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376(E)); }
/* a function, avatar-round.js:58 */
static V b379(V *E) {
return js_objlit(KT[280], Vs({ E[0].o->v[0] }), 1);
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379(E)); }
/* tap, avatar-round.js:54 */
static V b378(V *E, V p_2617) {
if ((((fabsf((num(idx(p_2617, 0)) - (num(idx(get(E[0].o->v[0], W[43], &C[1466]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[67], &C[1467])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_2617, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[43], &C[1468]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[67], &C[1469])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
{ V l_2710 = E[3].o->v[0]; if (l_2710.t != T_OBJ || l_2710.o->kind != K_ARR) js_bad("for of"); else for (int i_2711 = 0; i_2711 < l_2710.o->n; i_2711++) { V w_2619 = l_2710.o->v[i_2711]; (void)w_2619; { if ((((fabsf((num(idx(p_2617, 0)) - num(get(w_2619, W[420], &C[1470])))) < ((num(get(w_2619, W[422], &C[1471])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_2617, 1)) - num(get(w_2619, W[430], &C[1472])))) < (float)(22))))) { bset(E[4].o, get(w_2619, W[649], &C[1473]));
bset(E[5].o, val(0));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((tru(js_call(E[7].o->v[0], 0, nullptr)) && tru(js_call(E[8].o->v[0], 0, nullptr))) && ((fabsf((num(idx(p_2617, 1)) - (num(get(E[0].o->v[0], W[61], &C[1474])) * num(E[1].o->v[0])))) < (float)(24))))) { V i_2620 = js_add(idx(idx(get(E[9].o->v[0], W[561], &C[1475]), get(js_call(E[10].o->v[0], 0, nullptr), W[75], &C[1476])), js_call(E[11].o->v[0], 0, nullptr)), rnd((num(idx(p_2617, 0)) / (float)(36)))); (void)i_2620;
if ((((num(i_2620) >= (float)(0))) && ((num(i_2620) < js_len(js_call(E[12].o->v[0], 0, nullptr)))))) { (void)js_call(E[13].o->v[0], 1, Vs({ js_mcall(E[14].o->v[0], W[414], M_none, 4, Vs({ get(E[9].o->v[0], W[561], &C[1477]), get(js_call(E[10].o->v[0], 0, nullptr), W[75], &C[1478]), E[4].o->v[0], i_2620 })) }));
(void)js_call(E[6].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[15].o->v[0], 0, nullptr), W[75], &C[1479]), S(W[42])))) { (void)js_call(E[16].o->v[0], 1, Vs({ js_call(E[17].o->v[0], 1, Vs({ E[18].o->v[0] })) }));
return UNDEF; }
V m_2618 = idx(js_arr(Vs({ S(W[468]), S(W[450]), S(W[482]) }), 3), floorf((js_random() * (float)(3)))); (void)m_2618;
(void)js_mcall(E[9].o->v[0], W[578], M_none, 2, Vs({ js_mcall(E[19].o->v[0], W[544], M_none, 1, Vs({ m_2618 })), js_fn(w379, Vs({ O(E[20].o) }), 1) }));
return UNDEF;
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:60 */
static V b380(V *E, V k_2621) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_2621, S(W[789]))) || (eq(k_2621, S(W[790]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], (float)(((eq(k_2621, S(W[790]))) ? 1 : (-1)))) })); }
int w_2622 = ((eq(k_2621, S(W[791]))) ? 1 : (-1)); (void)w_2622;
if ((eq(E[3].o->v[0], S(W[22])))) { V ok_2623 = js_call(E[4].o->v[0], 1, Vs({ N((float)(w_2622)) })); (void)ok_2623;
if (!tru(ok_2623)) { return UNDEF; }
if ((eq(get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1480]), S(W[42])))) { return js_call(E[6].o->v[0], 1, Vs({ N((float)(w_2622)) })); }
bset(E[7].o, js_objlit(KT[282], Vs({ N((float)(w_2622)), js_mcall(E[8].o->v[0], W[622], M_none, 2, Vs({ E[9].o->v[0], ok_2623 })) }), 2));
bset(E[10].o, val((-w_2622)));
bset(E[11].o, js_objlit(KT[283], Vs({ N((float)(w_2622)), N(((float)((-w_2622)) * num(js_call(E[12].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[13].o->v[0], 0, nullptr))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[414], M_none, 4, Vs({ get(E[9].o->v[0], W[561], &C[1481]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1482]), E[3].o->v[0], js_call(E[17].o->v[0], 3, Vs({ js_add(idx(idx(get(E[9].o->v[0], W[561], &C[1483]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1484])), js_call(E[18].o->v[0], 0, nullptr)), (float)(w_2622)), N((float)(0)), N((js_len(js_call(E[19].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[414], M_none, 4, Vs({ get(E[9].o->v[0], W[561], &C[1485]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1486]), E[3].o->v[0], js_call(E[17].o->v[0], 1, Vs({ js_add(idx(idx(get(E[9].o->v[0], W[561], &C[1487]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1488])), E[3].o->v[0]), ((float)(w_2622) * 0.06f)) })) })) })); } }
(void)js_call(E[20].o->v[0], 0, nullptr);
return UNDEF;
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:63 */
static V b381(V *E, V t_2624, V x_2625, V y_2626, V px_2627, V weight_2628, V c_2629, V a_2630) {
if (a_2630.t == T_UNDEF) a_2630 = N((float)(1)); set(E[0].o->v[0], W[769], a_2630, &C[1489]);
set(E[0].o->v[0], W[794], js_add(js_add(js_add(js_add(weight_2628, S(W[792])), px_2627), S(W[793])), E[1].o->v[0]), &C[1490]);
set(E[0].o->v[0], W[796], S(W[795]), &C[1491]);
set(E[0].o->v[0], W[798], S(W[797]), &C[1492]);
set(E[0].o->v[0], W[645], c_2629, &C[1493]);
(void)js_mcall(E[0].o->v[0], W[799], M_fillText, 3, Vs({ t_2624, x_2625, y_2626 }));
set(E[0].o->v[0], W[769], val(1), &C[1494]);
return UNDEF;
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:65 */
static V b383(V *E) {
V held_2631 = ({ auto t_2713 = ({ auto t_2714 = E[0].o->v[0]; tru(t_2714) ? get(E[0].o->v[0], W[565], &C[1495]) : t_2714; }); tru(t_2713) ? t_2713 : get(E[1].o->v[0], W[467], &C[1496]); }); (void)held_2631;
V all_2632 = ({ auto t_2715 = ({ auto t_2716 = held_2631; tru(t_2716) ? t_2716 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_2715) ? t_2715 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[234], &C[1497]), 0), S(W[231]))); }); (void)all_2632;
if (tru(all_2632)) { V tools_2634 = ({ auto t_2717 = ({ auto t_2718 = js_call(E[4].o->v[0], 0, nullptr); tru(t_2718) ? B((!tru(held_2631))) : t_2718; }); tru(t_2717) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_2717; }); (void)tools_2634;
bool who_2635 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[75], &C[1498]), S(W[39]))) && !tru(held_2631)); (void)who_2635;
float r_2636 = ((tru(tools_2634) ? 0.64f : ((who_2635) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_2636;
return js_mcall(E[6].o->v[0], W[774], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[231]) }), 1), N(r_2636), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_2634) ? (-0.03f) : ((who_2635) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_2631) ? 0 : 1))) })); }
V c_2633 = js_mcall(E[6].o->v[0], W[774], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[234], &C[1499]), E[5].o->v[0], E[5].o->v[0], N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_2633;
if ((!eq(E[7].o->v[0], S(W[22])))) { ({ V t_2719 = c_2633;  auto t_2721 = (num(get(t_2719, W[430], &C[1500])) - (0.1f * num(E[5].o->v[0]))); set(t_2719, W[430], val(t_2721), &C[1500]); (void)0; }); }
return c_2633;
return UNDEF;
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E)); }
/* a function, avatar-round.js:74 */
static V b385(V *E, V i_2642) {
return js_call(E[0].o->v[0], 3, Vs({ idx(({ auto t_2722 = get(E[1].o->v[0], W[664], &C[1519]); tru(t_2722) ? t_2722 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }), i_2642), idx(E[2], i_2642), N(0.12f) }));
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385(E, (n > 0 ? A[0] : UNDEF))); }
/* step, avatar-round.js:69 */
static V b384(V *E, V dt_2637) {
set(E[0].o->v[0], W[603], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[75], &C[1501]), S(W[117]))), &C[1502]);
dt_2637 = val(mn(0.05f, num(dt_2637)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_2637) * (float)(1000))));
V now_2638 = E[2].o->v[0]; (void)now_2638;
bset(E[3].o, js_add(E[3].o->v[0], dt_2637));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_2637)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - (num(dt_2637) * 1.6f)))));
bset(E[6].o, val(mn((float)(1), num(js_add(E[6].o->v[0], (num(dt_2637) * (float)(5)))))));
if (((((tru(E[7].o->v[0]) && !tru(get(E[7].o->v[0], W[783], &C[1503]))) && !tru(get(E[7].o->v[0], W[565], &C[1504]))) && (((num(now_2638) - num(get(E[7].o->v[0], W[72], &C[1505]))) > num(get(E[8].o->v[0], W[63], &C[1506]))))) && ((num(idx(get(E[7].o->v[0], W[445], &C[1507]), 1)) < (num(get(E[8].o->v[0], W[64], &C[1508])) * num(E[9].o->v[0])))))) { set(E[7].o->v[0], W[565], val(true), &C[1509]);
(void)js_mcall(E[0].o->v[0], W[595], M_none, 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ get(E[7].o->v[0], W[782], &C[1510]) })) }));
(void)js_mcall(E[0].o->v[0], W[596], M_none, 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ get(E[7].o->v[0], W[782], &C[1511]) })) }));
if (tru(get(js_global("navigator"), W[800], &C[1512]))) { { (void)js_mcall(js_global("navigator"), W[800], M_none, 1, Vs({ N((float)(8)) })); } } }
if (tru(E[11].o->v[0])) { bset(E[12].o, js_add(E[12].o->v[0], (((num(get(E[11].o->v[0], W[788], &C[1513])) - num(E[12].o->v[0])) * mn((float)(1), (num(dt_2637) * (float)(15)))) + (sgn((num(get(E[11].o->v[0], W[788], &C[1514])) - num(E[12].o->v[0]))) * mn(fabsf((num(get(E[11].o->v[0], W[788], &C[1515])) - num(E[12].o->v[0]))), (num(dt_2637) * (float)(260)))))));
if (((fabsf((num(get(E[11].o->v[0], W[788], &C[1516])) - num(E[12].o->v[0]))) < (float)(3)))) { (void)js_call(E[13].o->v[0], 0, nullptr); } }
(void)js_mcall(E[0].o->v[0], W[587], M_none, 1, Vs({ dt_2637 }));
if (tru(E[14].o->v[0])) { (void)js_mcall(get(E[14].o->v[0], W[766], &C[1517]), W[587], M_none, 0, nullptr); }
bset(E[15].o, val((num(E[15].o->v[0]) - num(dt_2637))));
if (((num(E[15].o->v[0]) < (-0.13f)))) { bset(E[15].o, val((1.6f + (js_random() * (float)(3))))); }
set(E[0].o->v[0], W[713], val((((num(E[15].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1518]);
V lk_2639 = (tru(E[7].o->v[0]) ? E[16].o->v[0] : js_arr(Vs({ N((sinf((num(now_2638) / (float)(1900))) * 0.7f)), N((sinf((num(now_2638) / (float)(2700))) * 0.3f)) }), 2)); (void)lk_2639;
set(E[0].o->v[0], W[664], js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w385, Vs({ O(E[17].o), O(E[0].o), lk_2639 }), 3) })), &C[1520]);
if (tru(E[14].o->v[0])) { set(get(E[14].o->v[0], W[766], &C[1522]), W[713], get(E[0].o->v[0], W[713], &C[1521]), &C[1523]);
set(get(E[14].o->v[0], W[766], &C[1525]), W[664], get(E[0].o->v[0], W[664], &C[1524]), &C[1526]);
set(get(E[14].o->v[0], W[766], &C[1528]), W[83], get(E[0].o->v[0], W[83], &C[1527]), &C[1529]); }
V to_2640 = js_call(E[18].o->v[0], 0, nullptr); (void)to_2640;
float k_2641 = mn((float)(1), (num(dt_2637) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[8].o->v[0], W[68], &C[1530]), 1.5f))))) || (!eq(idx(E[19].o->v[0], 0), get(E[0].o->v[0], W[561], &C[1531])))) ? 9 : 4)))); (void)k_2641;
if (!tru(E[20].o->v[0])) { bset(E[20].o, ({ V t_2723 = js_objlit(nullptr, nullptr, 0); js_assign(t_2723, to_2640); t_2723; })); } else { set(E[20].o->v[0], W[764], val(expf(num(js_call(E[17].o->v[0], 3, Vs({ N(logf(num(get(E[20].o->v[0], W[764], &C[1532])))), N(logf(num(get(to_2640, W[764], &C[1533])))), N(k_2641) }))))), &C[1534]);
set(E[20].o->v[0], W[420], js_call(E[17].o->v[0], 3, Vs({ get(E[20].o->v[0], W[420], &C[1535]), get(to_2640, W[420], &C[1536]), N(k_2641) })), &C[1537]);
set(E[20].o->v[0], W[430], js_call(E[17].o->v[0], 3, Vs({ get(E[20].o->v[0], W[430], &C[1538]), get(to_2640, W[430], &C[1539]), N(k_2641) })), &C[1540]); }
return UNDEF;
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b387(V *E, V n_2667) {
return js_objlit(KT[285], Vs({ n_2667, ({ auto t_2727 = ({ auto t_2728 = B(eq(n_2667, S(W[29]))); tru(t_2728) ? get(js_call(E[0].o->v[0], 0, nullptr), W[235], &C[1571]) : t_2728; }); tru(t_2727) ? t_2727 : idx(get(E[1].o->v[0], W[403], &C[1572]), n_2667); }) }), 2);
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b388(V *E, V l_2668) {
return js_add(get(js_mcall(E[0].o->v[0], W[803], M_measureText, 1, Vs({ get(l_2668, W[72], &C[1575]) })), W[804], &C[1576]), (0.12f * num(E[1].o->v[0])));
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b389(V s_2669, V v_2670) {
return js_add(s_2669, v_2670);
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b390(V *E, float v_2671, V i_2672) {
setidx(E[0], i_2672, val((v_2671 * num(E[1]))));
return UNDEF;
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:88 */
static V b391(V *E, V l_2673, V i_2674) {
V mid_2675 = js_add(E[0].o->v[0], (num(idx(E[1], i_2674)) / (float)(2))); (void)mid_2675;
bool on_2676 = eq(get(l_2673, W[649], &C[1578]), E[2].o->v[0]); (void)on_2676;
if ((on_2676)) { (void)js_mcall(E[3].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[708], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[59], &C[1579])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_2674), N((num(get(E[6].o->v[0], W[59], &C[1580])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[59], &C[1581])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[645], S(W[805]), &C[1582]);
(void)js_mcall(E[3].o->v[0], W[646], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[708], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[59], &C[1583])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_2674), N((num(get(E[6].o->v[0], W[59], &C[1584])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[59], &C[1585])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[645], S(W[801]), &C[1586]);
(void)js_mcall(E[3].o->v[0], W[646], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_2673, W[72], &C[1587]), js_add(E[4].o->v[0], mid_2675), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_2676) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[431], M_push, 1, Vs({ js_objlit(KT[286], Vs({ get(l_2673, W[649], &C[1588]), mid_2675, N(num(E[5])), idx(E[1], i_2674) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_2674), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:77 */
static V b386(V *E, V ctx_2643) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_2643);
(void)js_mcall(E[2].o->v[0], W[655], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[700], M_clip, 0, nullptr);
set(E[2].o->v[0], W[645], E[4].o->v[0], &C[1541]);
(void)js_mcall(E[2].o->v[0], W[705], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
float dy_2644 = ((tru(E[5].o->v[0]) && (eq(get(E[5].o->v[0], W[783], &C[1542]), S(W[430])))) ? ((num(idx(get(E[5].o->v[0], W[782], &C[1543]), 1)) - num(idx(get(E[5].o->v[0], W[445], &C[1544]), 1))) * 0.45f) : (float)(0)); (void)dy_2644;
V c_2645 = ({ V t_2724 = js_objlit(nullptr, nullptr, 0); js_assign(t_2724, E[0].o->v[0]); js_put(t_2724, W[430], js_add(get(E[0].o->v[0], W[430], &C[1545]), dy_2644)); t_2724; }); (void)c_2645;
bool moves_2646 = eq(get(js_call(E[6].o->v[0], 0, nullptr), W[75], &C[1546]), S(W[42])); (void)moves_2646;
if (((tru(E[7].o->v[0]) && tru(js_call(E[8].o->v[0], 0, nullptr))) && tru(E[9].o->v[0]))) { (void)js_mcall(E[10].o->v[0], W[773], M_none, 3, Vs({ E[2].o->v[0], E[11].o->v[0], ({ V t_2725 = js_objlit(nullptr, nullptr, 0); js_assign(t_2725, c_2645); js_put(t_2725, W[420], js_add(get(c_2645, W[420], &C[1547]), E[7].o->v[0])); t_2725; }) }));
(void)js_mcall(E[10].o->v[0], W[773], M_none, 3, Vs({ E[2].o->v[0], get(E[9].o->v[0], W[766], &C[1548]), ({ V t_2726 = js_objlit(nullptr, nullptr, 0); js_assign(t_2726, c_2645); js_put(t_2726, W[420], N((num(js_add(get(c_2645, W[420], &C[1549]), E[7].o->v[0])) - (sgn(num(E[7].o->v[0])) * num(js_call(E[12].o->v[0], 0, nullptr)))))); t_2726; }) })); } else { (void)js_mcall(E[10].o->v[0], W[773], M_none, 4, Vs({ E[2].o->v[0], E[11].o->v[0], c_2645, (((tru(E[7].o->v[0]) && tru(E[9].o->v[0])) && !(moves_2646)) ? js_objlit(KT[284], Vs({ get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1550]), get(E[9].o->v[0], W[766], &C[1551]), E[7].o->v[0], js_call(E[12].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_2647 = (((num(E[14].o->v[0]) > (float)(0))) ? js_call(E[15].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[16].o->v[0], W[68], &C[1552])) - num(E[14].o->v[0])) * (float)(5)))) })) : (((moves_2646) && !tru(E[5].o->v[0])) ? js_call(E[15].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[17].o->v[0]) - 1.6f) * 2.5f))) })) : N((float)(1)))); (void)a_2647;
V sx_2648 = ((moves_2646) ? E[7].o->v[0] : N((num(E[7].o->v[0]) * 0.5f))); (void)sx_2648;
float fade_2649 = (num(js_call(E[15].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[7].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(E[18].o->v[0])); (void)fade_2649;
float up_2650 = (((-((float)(1) - num(a_2647))) * 0.36f) * num(E[3].o->v[0])); (void)up_2650;
if (((num(a_2647) > (float)(0)))) { (void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[57], &C[1553])) * num(E[3].o->v[0]))), up_2650), N((num(get(E[16].o->v[0], W[56], &C[1554])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[645], E[19].o->v[0], &C[1555]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr);
(void)js_call(E[20].o->v[0], 7, Vs({ get(js_call(E[6].o->v[0], 0, nullptr), W[233], &C[1556]), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[52], &C[1557])) * num(E[3].o->v[0]))), up_2650), N((num(get(E[16].o->v[0], W[53], &C[1558])) * num(E[3].o->v[0]))), N((float)(650)), E[4].o->v[0], E[18].o->v[0] }));
(void)js_call(E[20].o->v[0], 7, Vs({ js_call(E[21].o->v[0], 0, nullptr), js_add(E[3].o->v[0], sx_2648), js_add(js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[54], &C[1559])) * num(E[3].o->v[0]))), up_2650), N((num(get(E[16].o->v[0], W[55], &C[1560])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N((fade_2649 * 0.9f)) })); }
{ V X_2651 = js_add(E[3].o->v[0], (num(idx(get(E[16].o->v[0], W[43], &C[1561]), 0)) * num(E[3].o->v[0]))); (void)X_2651;
V Y_2652 = js_add(E[3].o->v[0], (num(idx(get(E[16].o->v[0], W[43], &C[1562]), 1)) * num(E[3].o->v[0]))); (void)Y_2652;
float q_2653 = (num(get(E[16].o->v[0], W[65], &C[1563])) * num(E[3].o->v[0])); (void)q_2653;
float a0_2654 = ((-0.9f) + (6.283f * num(js_call(E[22].o->v[0], 1, Vs({ E[23].o->v[0] }))))); (void)a0_2654;
float a1_2655 = (a0_2654 + 5.1f); (void)a1_2655;
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[708], M_roundRect, 5, Vs({ N((num(X_2651) - (0.16f * num(E[3].o->v[0])))), N((num(Y_2652) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[645], S(W[801]), &C[1564]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr);
set(E[2].o->v[0], W[643], E[19].o->v[0], &C[1565]);
set(E[2].o->v[0], W[642], val((0.022f * num(E[3].o->v[0]))), &C[1566]);
set(E[2].o->v[0], W[725], S(W[726]), &C[1567]);
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ X_2651, Y_2652, N(q_2653), N(a0_2654), N(a1_2655) }));
(void)js_mcall(E[2].o->v[0], W[644], M_stroke, 0, nullptr);
V ex_2656 = js_add(X_2651, (q_2653 * cosf(a1_2655))); (void)ex_2656;
V ey_2657 = js_add(Y_2652, (q_2653 * sinf(a1_2655))); (void)ey_2657;
float z_2658 = (0.62f * q_2653); (void)z_2658;
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[639], M_moveTo, 2, Vs({ js_add(ex_2656, (z_2658 * cosf((a1_2655 - 2.5f)))), js_add(ey_2657, (z_2658 * sinf((a1_2655 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[640], M_lineTo, 2, Vs({ ex_2656, ey_2657 }));
(void)js_mcall(E[2].o->v[0], W[640], M_lineTo, 2, Vs({ js_add(ex_2656, (z_2658 * cosf((a1_2655 - 0.75f)))), js_add(ey_2657, (z_2658 * sinf((a1_2655 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[644], M_stroke, 0, nullptr);
(void)js_call(E[20].o->v[0], 6, Vs({ get(E[24].o->v[0], W[43], &C[1568]), X_2651, js_add(Y_2652, (0.155f * num(E[3].o->v[0]))), N((num(get(E[16].o->v[0], W[66], &C[1569])) * num(E[3].o->v[0]))), N((float)(550)), E[19].o->v[0] })); }
bset(E[25].o, js_arr(nullptr, 0));
if ((tru(js_call(E[26].o->v[0], 0, nullptr)) && !((num(E[14].o->v[0]) > (float)(0))))) { V list_2659 = js_mcall(get(js_call(E[6].o->v[0], 0, nullptr), W[44], &C[1570]), W[81], M_map, 1, Vs({ js_fn(w387, Vs({ O(E[13].o), O(E[27].o) }), 2) })); (void)list_2659;
float px_2660 = (num(get(E[16].o->v[0], W[60], &C[1573])) * num(E[3].o->v[0])); (void)px_2660;
set(E[2].o->v[0], W[794], js_add(js_add(js_add(S(W[802]), px_2660), S(W[793])), E[28].o->v[0]), &C[1574]);
V w_2661 = js_mcall(list_2659, W[81], M_map, 1, Vs({ js_fn(w388, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_2661;
V sum0_2662 = js_add(js_mcall(w_2661, W[715], M_reduce, 2, Vs({ js_fn(w389, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_2659) - (float)(1)))); (void)sum0_2662;
float fit_2663 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_2662))); (void)fit_2663;
float sum_2664 = (num(sum0_2662) * fit_2663); (void)sum_2664;
(void)js_mcall(w_2661, W[717], M_forEach, 1, Vs({ js_fn(w390, Vs({ w_2661, val(fit_2663) }), 2) }));
Obj *x_2665 = box(val(((-sum_2664) / (float)(2))));
float y_2666 = (num(get(E[16].o->v[0], W[58], &C[1577])) * num(E[3].o->v[0])); (void)y_2666;
(void)js_mcall(list_2659, W[717], M_forEach, 1, Vs({ js_fn(w391, Vs({ O(x_2665), w_2661, O(E[29].o), O(E[2].o), O(E[3].o), val(y_2666), O(E[16].o), O(E[20].o), val(px_2660), val(fit_2663), O(E[4].o), O(E[19].o), O(E[25].o) }), 13) }));
if (tru(js_call(E[30].o->v[0], 0, nullptr))) { V C_2677 = js_call(E[31].o->v[0], 0, nullptr); (void)C_2677;
V n_2678 = js_add(idx(idx(get(E[11].o->v[0], W[561], &C[1589]), get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1590])), js_call(E[32].o->v[0], 0, nullptr)), E[33].o->v[0]); (void)n_2678;
V y_2679 = js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[61], &C[1591])) * num(E[3].o->v[0]))); (void)y_2679;
{ int i_2680 = 0; (void)i_2680; for (; (((float)(i_2680) < js_len(C_2677))); i_2680++) { float d_2681 = (((((float)(i_2680) - num(n_2678)) * (float)(36)) * num(E[3].o->v[0])) / (float)(180)); (void)d_2681;
float k_2682 = expf(((-powr(((float)(i_2680) - num(n_2678)), (float)(2))) * 1.2f)); (void)k_2682;
if (((fabsf(d_2681) > (0.8f * num(E[3].o->v[0]))))) { continue; }
float r_2683 = ((((float)(13) + ((float)(7) * k_2682)) * num(E[3].o->v[0])) / (float)(180)); (void)r_2683;
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ js_add(E[3].o->v[0], d_2681), y_2679, N((r_2683 + ((2.5f * num(E[3].o->v[0])) / (float)(180)))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[645], E[4].o->v[0], &C[1592]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ js_add(E[3].o->v[0], d_2681), y_2679, N(r_2683), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[645], ({ auto t_2729 = idx(C_2677, i_2680); tru(t_2729) ? t_2729 : js_mcall(E[27].o->v[0], W[409], M_none, 3, Vs({ get(E[11].o->v[0], W[561], &C[1593]), get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1594]), E[29].o->v[0] })); }), &C[1595]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr); } } } else { if ((!eq(E[29].o->v[0], S(W[22])))) { V v_2684 = idx(idx(get(E[11].o->v[0], W[561], &C[1596]), get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1597])), E[29].o->v[0]); (void)v_2684;
V t_2730 = idx(get(E[27].o->v[0], W[404], &C[1598]), E[29].o->v[0]); V e0_2685 = idx(t_2730, 0); (void)e0_2685; V e1_2686 = idx(t_2730, 1); (void)e1_2686;
float w_2687 = (0.42f * num(E[3].o->v[0])); (void)w_2687;
V y_2688 = js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[62], &C[1599])) * num(E[3].o->v[0]))); (void)y_2688;
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[708], M_roundRect, 5, Vs({ N((num(E[3].o->v[0]) - (0.74f * num(E[3].o->v[0])))), N((num(y_2688) - (0.1f * num(E[3].o->v[0])))), N((1.48f * num(E[3].o->v[0]))), N((0.2f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[645], S(W[806]), &C[1600]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr);
set(E[2].o->v[0], W[725], S(W[726]), &C[1601]);
set(E[2].o->v[0], W[642], val((0.028f * num(E[3].o->v[0]))), &C[1602]);
set(E[2].o->v[0], W[643], S(W[807]), &C[1603]);
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[639], M_moveTo, 2, Vs({ N((num(E[3].o->v[0]) - w_2687)), y_2688 }));
(void)js_mcall(E[2].o->v[0], W[640], M_lineTo, 2, Vs({ js_add(E[3].o->v[0], w_2687), y_2688 }));
(void)js_mcall(E[2].o->v[0], W[644], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[643], E[19].o->v[0], &C[1604]);
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[639], M_moveTo, 2, Vs({ N((num(E[3].o->v[0]) - w_2687)), y_2688 }));
(void)js_mcall(E[2].o->v[0], W[640], M_lineTo, 2, Vs({ N(((num(E[3].o->v[0]) - w_2687) + (((float)(2) * w_2687) * num(v_2684)))), y_2688 }));
(void)js_mcall(E[2].o->v[0], W[644], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ N(((num(E[3].o->v[0]) - w_2687) + (((float)(2) * w_2687) * num(v_2684)))), y_2688, N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[645], E[19].o->v[0], &C[1605]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr);
(void)js_call(E[20].o->v[0], 6, Vs({ e0_2685, N(((num(E[3].o->v[0]) - w_2687) - (0.16f * num(E[3].o->v[0])))), y_2688, N((0.066f * num(E[3].o->v[0]))), N((float)(500)), E[19].o->v[0] }));
(void)js_call(E[20].o->v[0], 6, Vs({ e1_2686, js_add(js_add(E[3].o->v[0], w_2687), (0.16f * num(E[3].o->v[0]))), y_2688, N((0.066f * num(E[3].o->v[0]))), N((float)(500)), E[19].o->v[0] })); } } }
if ((!eq(get(E[34].o->v[0], W[808], &C[1606]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[638], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[647], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[645], E[19].o->v[0], &C[1607]);
(void)js_mcall(E[2].o->v[0], W[646], M_fill, 0, nullptr);
(void)js_call(E[20].o->v[0], 6, Vs({ ({ auto t_2731 = get(E[34].o->v[0], W[647], &C[1608]); tru(t_2731) ? t_2731 : S(W[809]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b345(V *E, V m_2572) {
return (eq(get(m_2572, W[441], &C[1624]), E[0]));
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b344(V *E, V n_2571) {
return js_mcall(get(E[0].o->v[0], W[543], &C[1623]), W[80], M_filter, 1, Vs({ js_fn(w345, Vs({ n_2571 }), 1) }));
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b346(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w346(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b346(E)); }
/* part, avatar-round.js:11 */
static V b347(V *E) {
return idx(get(E[0].o->v[0], W[401], &C[1628]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w347(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b347(E)); }
/* isPart, avatar-round.js:11 */
static bool b348(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[401], &C[1629])))));
}
static V w348(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b348(E)); }
/* tell, avatar-round.js:11 */
static V b349(V *E) {
return ({ auto t_2741 = get(E[0].o->v[0], W[414], &C[1630]); tru(t_2741) ? js_mcall(E[0].o->v[0], W[414], M_none, 1, Vs({ E[1].o->v[0] })) : t_2741; });
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349(E)); }
/* moveOf, avatar-round.js:15 */
static V b350(V *E, float i_2573) {
return (((i_2573 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[545], M_none, 1, Vs({ N(((i_2573 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_2573 + js_len(E[0])), js_len(E[0]))));
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b351(V *E, float i_2574) {
return (((i_2574 < (float)(0))) ? (i_2574 + js_len(E[0])) : i_2574);
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b352(V *E, float i_2575) {
while (((js_len(E[0].o->v[0]) <= i_2575))) { (void)js_mcall(E[0].o->v[0], W[431], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[43], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_2575);
return UNDEF;
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-round.js:26 */
static V b359(V *E) {
return js_objlit(KT[288], Vs({ E[0], js_call(E[1].o->v[0], 1, Vs({ E[0] })) }), 2);
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359(E)); }
/* a function, avatar-round.js:26 */
static V b358(V *E) {
return js_objlit(KT[288], Vs({ E[0].o->v[0], js_fn(w359, Vs({ E[1], O(E[2].o) }), 2) }), 2);
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358(E)); }
/* start, avatar-round.js:26 */
static V b357(V *E, V m_2583) {
(void)js_mcall(E[0].o->v[0], W[578], M_none, 2, Vs({ m_2583, ((tru(get(m_2583, W[443], &C[1631])) || tru(get(m_2583, W[458], &C[1632]))) ? NUL_() : js_fn(w358, Vs({ O(E[1].o), m_2583, O(E[2].o) }), 3)) }));
return UNDEF;
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:26 */
static V b362(V *E) {
return js_objlit(KT[288], Vs({ E[0], js_call(E[1].o->v[0], 1, Vs({ E[0] })) }), 2);
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E)); }
/* a function, avatar-round.js:26 */
static V b361(V *E) {
return js_objlit(KT[288], Vs({ E[0].o->v[0], js_fn(w362, Vs({ E[1], O(E[2].o) }), 2) }), 2);
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E)); }
/* again, avatar-round.js:26 */
static V b360(V *E, V m_2584) {
return js_fn(w361, Vs({ O(E[0].o), m_2584, O(E[1].o) }), 3);
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:36 */
static V b367(V *E, V p_2590) {
return js_arr(Vs({ N(((num(js_add(idx(p_2590, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[420], &C[1635]))) / num(get(E[1].o->v[0], W[764], &C[1636])))), N((((num(get(E[1].o->v[0], W[430], &C[1637])) - num(idx(p_2590, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[764], &C[1638])))) }), 2);
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:37 */
static V b368(V *E) {
return idx(js_objlit(KT[289], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1639]));
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368(E)); }
/* WIDE, avatar-round.js:37 */
static float b369(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369(E)); }
/* colors, avatar-round.js:37 */
static V b370(V *E) {
return js_mcall(E[0].o->v[0], W[408], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E)); }
/* isColor, avatar-round.js:37 */
static bool b371(V *E) {
return ((eq(E[0].o->v[0], S(W[29]))) || (eq(E[0].o->v[0], S(W[30]))));
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E)); }
/* cKey, avatar-round.js:37 */
static V b372(V *E) {
return ((eq(E[0].o->v[0], S(W[30]))) ? S(W[72]) : S(W[71]));
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E)); }
/* aim, avatar-round.js:53 */
static V b377(V *E, V p_2615) {
float n_2616 = ({ auto t_2744 = ({ V t_2745 = ({ V t_2746 = js_arr(nullptr, 0); js_push_all(t_2746, p_2615); t_2746; }); js_hypot(t_2745.o->n, t_2745.o->v); }); tru(t_2744) ? t_2744 : (float)(1); }); (void)n_2616;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_2615, 0)) / mx(n_2616, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_2615, 1)) / mx(n_2616, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377(E, (n > 0 ? A[0] : UNDEF))); }
/* name, avatar-round.js:64 */
static V b382(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1640]), S(W[39]))) ? (tru(E[1].o->v[0]) ? js_add(js_add(get(E[2].o->v[0], W[41], &C[1641]), S(W[792])), E[1].o->v[0]) : get(E[2].o->v[0], W[40], &C[1642])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1643]), S(W[42]))) ? get(js_call(E[3].o->v[0], 1, Vs({ E[4].o->v[0] })), W[233], &C[1644]) : idx(get(js_call(E[5].o->v[0], 0, nullptr), W[76], &C[1645]), get(idx(get(E[6].o->v[0], W[561], &C[1646]), get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1647])), W[70], &C[1648]))));
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382(E)); }
/* a function, avatar-round.js:95 */
static V b392(V *E) {
return get(E[0].o->v[0], W[561], &C[1649]);
return UNDEF;
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392(E)); }
/* a function, avatar-round.js:95 */
static V b393(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1650]);
return UNDEF;
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393(E)); }
/* a function, avatar-round.js:95 */
static V b394(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E)); }
/* a function, avatar-round.js:95 */
static V b395(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[75], &C[1651]);
return UNDEF;
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E)); }
/* a function, avatar-round.js:96 */
static V b396(V *E, V av_2689) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_2689 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[75], &C[1652]), S(W[39])))) { bset(E[3].o, js_arr(Vs({ av_2689 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:96 */
static bool b398(V *E, V s_2692) {
return (eq(get(s_2692, W[75], &C[1653]), E[0]));
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:96 */
static V b397(V *E, V id_2690, V a_2691) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 2, Vs({ js_mcall(E[2].o->v[0], W[781], M_findIndex, 1, Vs({ js_fn(w398, Vs({ id_2690 }), 1) })), a_2691 }));
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:97 */
static bool b400(V *E, V m_2694) {
return (eq(get(m_2694, W[75], &C[1655]), E[0]));
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:97 */
static V b399(V *E, V id_2693) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[75], &C[1654]), S(W[42])))) { bset(E[2].o, val((js_len(E[3].o->v[0]) - (float)(1))));
bset(E[4].o, S(W[22]));
bset(E[5].o, val(0)); }
(void)js_call(E[6].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_2693)), S(W[438]))) ? N((num(js_add(js_len(E[7]), id_2693)) - (float)(1))) : js_mcall(E[7], W[781], M_findIndex, 1, Vs({ js_fn(w400, Vs({ id_2693 }), 1) }))) }));
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:97 */
static V b401(V *E, V v_2695) {
set(E[0].o->v[0], W[564], v_2695, &C[1656]);
return UNDEF;
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:97 */
static V b402(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[233], &C[1657]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E)); }
/* a function, avatar-round.js:5 */
static V b343(V p_2696) {
Obj *opt_2496 = box(p_2696); Obj *P_2497 = box(UNDEF); Obj *Y_2498 = box(UNDEF); Obj *V_2499 = box(UNDEF); Obj *M_2500 = box(UNDEF); Obj *cl_2501 = box(UNDEF); Obj *mix_2502 = box(UNDEF); Obj *soft_2503 = box(UNDEF); Obj *LIGHT_2504 = box(UNDEF); Obj *DARK_2505 = box(UNDEF); Obj *FACE_2506 = box(UNDEF); Obj *T_2507 = box(UNDEF); Obj *L_2508 = box(UNDEF); Obj *STOPS_2509 = box(UNDEF); Obj *g_2512 = box(UNDEF); Obj *B_2513 = box(UNDEF); Obj *R_2514 = box(UNDEF); Obj *at_2515 = box(UNDEF); Obj *attr_2516 = box(UNDEF); Obj *cam_2517 = box(UNDEF); Obj *down_2518 = box(UNDEF); Obj *slide_2519 = box(UNDEF); Obj *goal_2520 = box(UNDEF); Obj *tw_2521 = box(UNDEF); Obj *shown_2522 = box(UNDEF); Obj *title_2523 = box(UNDEF); Obj *moveNo_2524 = box(UNDEF); Obj *people_2525 = box(UNDEF); Obj *who_2526 = box(UNDEF); Obj *strip_2528 = box(UNDEF); Obj *blink_2529 = box(UNDEF); Obj *words_2530 = box(UNDEF); Obj *look_2531 = box(UNDEF); Obj *clock_2532 = box(UNDEF); Obj *meet_2533 = box(UNDEF); Obj *turn_2534 = box(UNDEF); Obj *idle_2535 = box(UNDEF); Obj *stop_2536 = box(UNDEF); Obj *part_2537 = box(UNDEF); Obj *isPart_2538 = box(UNDEF); Obj *tell_2539 = box(UNDEF); Obj *moveOf_2540 = box(UNDEF); Obj *fix_2541 = box(UNDEF); Obj *person_2542 = box(UNDEF); Obj *beside_2543 = box(UNDEF); Obj *wear_2544 = box(UNDEF); Obj *take_2545 = box(UNDEF); Obj *play_2546 = box(UNDEF); Obj *start_2547 = box(UNDEF); Obj *idle1_2548 = box(UNDEF); Obj *again_2549 = box(UNDEF); Obj *go_2550 = box(UNDEF); Obj *anyone_2551 = box(UNDEF); Obj *toBody_2552 = box(UNDEF); Obj *whole_2553 = box(UNDEF); Obj *WIDE_2554 = box(UNDEF); Obj *colors_2555 = box(UNDEF); Obj *isColor_2556 = box(UNDEF); Obj *cKey_2557 = box(UNDEF); Obj *settle_2558 = box(UNDEF); Obj *aim_2562 = box(UNDEF); Obj *tap_2563 = box(UNDEF); Obj *text_2565 = box(UNDEF); Obj *name_2566 = box(UNDEF); Obj *where_2567 = box(UNDEF); Obj *step_2568 = box(UNDEF); Obj *api_2570 = box(UNDEF); bset(beside_2543, js_fn(w353, Vs({ O(stop_2536), O(who_2526), O(people_2525), O(B_2513), O(person_2542), O(part_2537), O(P_2497) }), 7)); bset(wear_2544, js_fn(w354, Vs({ O(B_2513) }), 1)); bset(take_2545, js_fn(w355, Vs({ O(stop_2536), O(play_2546), O(moveNo_2524), O(beside_2543), O(who_2526), O(wear_2544), O(shown_2522), O(tell_2539) }), 8)); bset(play_2546, js_fn(w356, Vs({ O(moveNo_2524), O(fix_2541), O(moveOf_2540), O(start_2547), O(shown_2522), O(tell_2539) }), 6)); bset(go_2550, js_fn(w363, Vs({ O(stop_2536), O(at_2515), O(cl_2501), O(STOPS_2509), O(attr_2516), O(shown_2522), O(title_2523), O(slide_2519), O(goal_2520), O(tw_2521), O(start_2547), O(moveOf_2540), O(moveNo_2524), O(B_2513), O(idle_2535), O(people_2525), O(who_2526), O(tell_2539) }), 18)); bset(anyone_2551, js_fn(w364, Vs({ O(settle_2558), O(P_2497), O(at_2515), O(attr_2516), O(slide_2519), O(tw_2521), O(shown_2522), O(title_2523), O(people_2525), O(who_2526), O(wear_2544), O(meet_2533), O(L_2508), O(turn_2534), O(B_2513), O(M_2500), O(idle_2535), O(tell_2539) }), 18)); bset(settle_2558, js_fn(w373, Vs({ O(goal_2520), O(slide_2519), O(tw_2521), O(take_2545) }), 4)); V press_2559 = js_fn(w374, Vs({ O(settle_2558), O(meet_2533), O(down_2518), O(clock_2532), O(isPart_2538), O(attr_2516), O(isColor_2556), O(B_2513), O(part_2537), O(cKey_2557), O(aim_2562) }), 11); (void)press_2559; V drag_2560 = js_fn(w375, Vs({ O(aim_2562), O(down_2518), O(clock_2532), O(B_2513), O(toBody_2552), O(attr_2516), O(beside_2543), O(slide_2519), O(stop_2536), O(whole_2553), O(tw_2521), O(Y_2498), O(isColor_2556), O(colors_2555), O(cl_2501), O(strip_2528), O(part_2537), O(cKey_2557), O(wear_2544), O(P_2497), O(tell_2539), O(R_2514) }), 22); (void)drag_2560; V end_2561 = js_fn(w376, Vs({ O(down_2518), O(B_2513), O(cl_2501), O(cam_2517), O(tap_2563), O(R_2514), O(go_2550), O(at_2515), O(attr_2516), O(strip_2528), O(slide_2519), O(beside_2543), O(goal_2520), O(WIDE_2554) }), 14); (void)end_2561; bset(tap_2563, js_fn(w378, Vs({ O(L_2508), O(R_2514), O(anyone_2551), O(words_2530), O(attr_2516), O(shown_2522), O(tell_2539), O(isColor_2556), O(isPart_2538), O(B_2513), O(part_2537), O(cKey_2557), O(colors_2555), O(wear_2544), O(P_2497), O(stop_2536), O(start_2547), O(moveOf_2540), O(moveNo_2524), O(M_2500), O(idle_2535) }), 21)); V key_2564 = js_fn(w380, Vs({ O(settle_2558), O(go_2550), O(at_2515), O(attr_2516), O(beside_2543), O(stop_2536), O(take_2545), O(tw_2521), O(Y_2498), O(B_2513), O(slide_2519), O(goal_2520), O(WIDE_2554), O(isColor_2556), O(wear_2544), O(P_2497), O(part_2537), O(cl_2501), O(cKey_2557), O(colors_2555), O(tell_2539) }), 21); (void)key_2564; bset(text_2565, js_fn(w381, Vs({ O(g_2512), O(FACE_2506) }), 2)); bset(where_2567, js_fn(w383, Vs({ O(down_2518), O(B_2513), O(meet_2533), O(stop_2536), O(isPart_2538), O(R_2514), O(V_2499), O(attr_2516) }), 8)); bset(step_2568, js_fn(w384, Vs({ O(B_2513), O(stop_2536), O(clock_2532), O(shown_2522), O(meet_2533), O(turn_2534), O(title_2523), O(down_2518), O(L_2508), O(R_2514), O(toBody_2552), O(goal_2520), O(slide_2519), O(settle_2558), O(tw_2521), O(blink_2529), O(look_2531), O(mix_2502), O(where_2567), O(people_2525), O(cam_2517) }), 21)); V paint_2569 = js_fn(w386, Vs({ O(cam_2517), O(step_2568), O(g_2512), O(R_2514), O(LIGHT_2504), O(down_2518), O(stop_2536), O(slide_2519), O(whole_2553), O(tw_2521), O(V_2499), O(B_2513), O(WIDE_2554), O(part_2537), O(meet_2533), O(cl_2501), O(L_2508), O(shown_2522), O(title_2523), O(DARK_2505), O(text_2565), O(name_2566), O(soft_2503), O(turn_2534), O(T_2507), O(words_2530), O(isPart_2538), O(P_2497), O(FACE_2506), O(attr_2516), O(isColor_2556), O(colors_2555), O(cKey_2557), O(strip_2528), O(opt_2496) }), 35); (void)paint_2569; 
bset(opt_2496, ({ auto t_2732 = opt_2496->v[0]; tru(t_2732) ? t_2732 : js_objlit(nullptr, nullptr, 0); }));
bset(P_2497, get(js_global("window"), W[418], &C[1609]));
bset(Y_2498, get(js_global("window"), W[637], &C[1610]));
bset(V_2499, get(js_global("window"), W[399], &C[1611]));
bset(M_2500, get(js_global("window"), W[547], &C[1612]));
V t_2733 = Y_2498->v[0]; bset(cl_2501, get(t_2733, W[634], &C[1613])); bset(mix_2502, get(t_2733, W[633], &C[1614])); bset(soft_2503, get(t_2733, W[635], &C[1615]));
bset(LIGHT_2504, get(V_2499->v[0], W[779], &C[1616]));
bset(DARK_2505, get(V_2499->v[0], W[778], &C[1617]));
bset(FACE_2506, S(W[810]));
bset(T_2507, ({ V t_2737 = js_objlit(nullptr, nullptr, 0); js_put(t_2737, W[39], S(W[8])); js_put(t_2737, W[40], S(W[9])); js_put(t_2737, W[41], S(W[10])); js_put(t_2737, W[42], S(W[11])); js_put(t_2737, W[43], S(W[12])); js_assign(t_2737, get(opt_2496->v[0], W[48], &C[1618])); t_2737; }));
bset(L_2508, ({ V t_2738 = js_objlit(nullptr, nullptr, 0); js_put(t_2738, W[52], N((-0.87f))); js_put(t_2738, W[53], N(0.084f)); js_put(t_2738, W[54], N((-0.755f))); js_put(t_2738, W[55], N(0.076f)); js_put(t_2738, W[56], N(1.82f)); js_put(t_2738, W[57], N((-2.49f))); js_put(t_2738, W[58], N(0.645f)); js_put(t_2738, W[59], N(0.146f)); js_put(t_2738, W[60], N(0.074f)); js_put(t_2738, W[61], N(0.43f)); js_put(t_2738, W[62], N(0.44f)); js_put(t_2738, W[63], N((float)(360))); js_put(t_2738, W[64], N(0.5f)); js_put(t_2738, W[43], js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2)); js_put(t_2738, W[65], N(0.07f)); js_put(t_2738, W[66], N(0.068f)); js_put(t_2738, W[67], N(0.2f)); js_put(t_2738, W[68], N(1.8f)); js_assign(t_2738, get(opt_2496->v[0], W[664], &C[1619])); t_2738; }));
bset(STOPS_2509, ({ V t_2739 = js_arr(nullptr, 0); js_push(t_2739, js_objlit(KT[287], Vs({ S(W[39]), get(T_2507->v[0], W[39], &C[1620]), js_arr(Vs({ S(W[231]) }), 1), js_arr(Vs({ S(W[22]) }), 1) }), 4)); js_push_all(t_2739, get(P_2497->v[0], W[401], &C[1621])); js_push(t_2739, js_objlit(KT[287], Vs({ S(W[42]), get(T_2507->v[0], W[42], &C[1622]), js_arr(Vs({ S(W[231]) }), 1), js_arr(Vs({ S(W[22]) }), 1) }), 4)); t_2739; }));
V ORDER_2510 = js_arr(Vs({ S(W[440]), S(W[469]), S(W[489]), S(W[484]), S(W[449]) }), 5); (void)ORDER_2510;
V MOVES_2511 = js_mcall(ORDER_2510, W[168], M_flatMap, 1, Vs({ js_fn(w344, Vs({ O(M_2500) }), 1) })); (void)MOVES_2511;
bset(g_2512, NUL_());
bset(B_2513, js_mcall(Y_2498->v[0], W[621], M_none, 1, Vs({ ({ auto t_2740 = get(opt_2496->v[0], W[49], &C[1625]); tru(t_2740) ? t_2740 : js_mcall(P_2497->v[0], W[411], M_none, 0, nullptr); }) })));
bset(R_2514, val(180));
bset(at_2515, ((eq(get(opt_2496->v[0], W[585], &C[1626]), UNDEF)) ? N((float)(1)) : get(opt_2496->v[0], W[585], &C[1627])));
bset(attr_2516, S(W[22]));
bset(cam_2517, NUL_());
bset(down_2518, NUL_());
bset(slide_2519, val(0));
bset(goal_2520, NUL_());
bset(tw_2521, NUL_());
bset(shown_2522, val(0));
bset(title_2523, val(1));
bset(moveNo_2524, val(0));
bset(people_2525, js_arr(Vs({ NUL_() }), 1));
bset(who_2526, val(0));
int last_2527 = 0; (void)last_2527;
bset(strip_2528, val(0));
bset(blink_2529, val(2));
bset(words_2530, js_arr(nullptr, 0));
bset(look_2531, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_2532, val(0));
bset(meet_2533, val(0));
bset(turn_2534, val(0));
bset(idle_2535, js_mcall(M_2500->v[0], W[544], M_none, 1, Vs({ S(W[447]) })));
bset(stop_2536, js_fn(w346, Vs({ O(STOPS_2509), O(at_2515) }), 2));
bset(part_2537, js_fn(w347, Vs({ O(P_2497), O(at_2515) }), 2));
bset(isPart_2538, js_fn(w348, Vs({ O(at_2515), O(P_2497) }), 2));
bset(tell_2539, js_fn(w349, Vs({ O(opt_2496), O(api_2570) }), 2));
(void)js_mcall(B_2513->v[0], W[578], M_none, 1, Vs({ idle_2535->v[0] }));
(void)js_mcall(B_2513->v[0], W[587], M_none, 1, Vs({ N(0.05f) }));
bset(moveOf_2540, js_fn(w350, Vs({ MOVES_2511, O(M_2500) }), 2));
bset(fix_2541, js_fn(w351, Vs({ MOVES_2511 }), 1));
bset(person_2542, js_fn(w352, Vs({ O(people_2525), O(P_2497) }), 2));




bset(start_2547, js_fn(w357, Vs({ O(B_2513), O(idle1_2548), O(again_2549) }), 3));
bset(idle1_2548, ({ V t_2742 = js_objlit(nullptr, nullptr, 0); js_assign(t_2742, idle_2535->v[0]); js_put(t_2742, W[443], N((float)(0))); js_put(t_2742, W[442], js_arr(Vs({ idx(get(idle_2535->v[0], W[442], &C[1633]), 0), ({ V t_2743 = js_objlit(nullptr, nullptr, 0); js_assign(t_2743, idx(get(idle_2535->v[0], W[442], &C[1634]), 1)); js_put(t_2743, W[72], N(0.5f)); t_2743; }) }), 2)); t_2742; }));
bset(again_2549, js_fn(w360, Vs({ O(idle1_2548), O(again_2549) }), 2));


bset(toBody_2552, js_fn(w367, Vs({ O(R_2514), O(cam_2517) }), 2));
bset(whole_2553, js_fn(w368, Vs({ O(stop_2536) }), 1));
bset(WIDE_2554, js_fn(w369, Vs({ O(R_2514) }), 1));
bset(colors_2555, js_fn(w370, Vs({ O(P_2497), O(part_2537), O(attr_2516) }), 3));
bset(isColor_2556, js_fn(w371, Vs({ O(attr_2516) }), 1));
bset(cKey_2557, js_fn(w372, Vs({ O(attr_2516) }), 1));




bset(aim_2562, js_fn(w377, Vs({ O(look_2531), O(R_2514) }), 2));



bset(name_2566, js_fn(w382, Vs({ O(stop_2536), O(who_2526), O(T_2507), O(moveOf_2540), O(moveNo_2524), O(part_2537), O(B_2513) }), 7));



bset(api_2570, ({ V t_2747 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w392, Vs({ O(B_2513) }), 1); g_.t = T_GET; js_put(t_2747, W[49], g_); } { V g_ = js_fn(w393, Vs({ O(stop_2536) }), 1); g_.t = T_GET; js_put(t_2747, W[811], g_); } { V g_ = js_fn(w394, Vs({ O(attr_2516) }), 1); g_.t = T_GET; js_put(t_2747, W[812], g_); } { V g_ = js_fn(w395, Vs({ O(moveOf_2540), O(moveNo_2524) }), 2); g_.t = T_GET; js_put(t_2747, W[42], g_); } js_put(t_2747, W[813], MOVES_2511); js_put(t_2747, W[73], B_2513->v[0]); js_put(t_2747, W[577], js_fn(w396, Vs({ O(settle_2558), O(wear_2544), O(stop_2536), O(people_2525), O(tell_2539) }), 5)); js_put(t_2747, W[814], js_fn(w397, Vs({ O(settle_2558), O(go_2550), O(STOPS_2509) }), 3)); js_put(t_2747, W[815], anyone_2551->v[0]); js_put(t_2747, W[578], js_fn(w399, Vs({ O(settle_2558), O(stop_2536), O(at_2515), O(STOPS_2509), O(attr_2516), O(title_2523), O(play_2546), MOVES_2511 }), 8)); js_put(t_2747, W[564], js_fn(w401, Vs({ O(B_2513) }), 1)); js_put(t_2747, W[816], press_2559); js_put(t_2747, W[588], drag_2560); js_put(t_2747, W[817], end_2561); js_put(t_2747, W[818], aim_2562->v[0]); js_put(t_2747, W[819], key_2564); js_put(t_2747, W[587], step_2568->v[0]); js_put(t_2747, W[820], paint_2569); { V g_ = js_fn(w402, Vs({ O(stop_2536), O(name_2566) }), 2); g_.t = T_GET; js_put(t_2747, W[46], g_); } t_2747; }));
return api_2570->v[0];
return UNDEF;
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s403(void) {
set(js_global("window"), W[821], js_fn(w343, nullptr, 0), &C[1658]);

}
/* kept, circle-avatar.js:6 */
static V b406(V *E) {
{ return js_mcall(get(js_global("window"), W[418], &C[1671]), W[417], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[823], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406(E)); }
/* keep, circle-avatar.js:6 */
static V b407(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[824], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[418], &C[1672]), W[416], M_none, 1, Vs({ get(E[1].o->v[0], W[49], &C[1673]) })) })); }
return UNDEF;
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407(E)); }
/* open, circle-avatar.js:7 */
static V b408(V *E) {
return ({ auto t_2774 = E[0].o->v[0]; tru(t_2774) ? t_2774 : ({ auto t_2775 = js_mcall(js_global("window"), W[821], M_none, 1, Vs({ js_objlit(KT[290], Vs({ ({ auto t_2776 = js_call(E[1], 0, nullptr); tru(t_2776) ? t_2776 : js_mcall(get(js_global("window"), W[418], &C[1674]), W[411], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3] }), 5) })); bset(E[0].o, t_2775); t_2775; }); });
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408(E)); }
/* at, circle-avatar.js:7 */
static V b409(V *E, float x_2758, float y_2759) {
V t_2777 = js_mcall(E[0], W[825], M_none, 0, nullptr); V cx_2760 = get(t_2777, W[826], &C[1675]); (void)cx_2760; V cy_2761 = get(t_2777, W[827], &C[1676]); (void)cy_2761; V R_2762 = get(t_2777, W[425], &C[1677]); (void)R_2762;
return js_arr(Vs({ N((((x_2758 - num(cx_2760)) / num(R_2762)) * (float)(180))), N((((y_2759 - num(cy_2761)) / num(R_2762)) * (float)(180))) }), 2);
return UNDEF;
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b411(V *E, V x_2763, float cx_2764, float cy_2765, float R_2766) {
(void)js_mcall(x_2763, W[655], M_save, 0, nullptr);
(void)js_mcall(x_2763, W[656], M_translate, 2, Vs({ N((cx_2764 - R_2766)), N((cy_2765 - R_2766)) }));
(void)js_mcall(x_2763, W[658], M_scale, 2, Vs({ N((R_2766 / (float)(180))), N((R_2766 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[820], M_none, 1, Vs({ x_2763 }));
(void)js_mcall(x_2763, W[659], M_restore, 0, nullptr);
return UNDEF;
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b413(V *E, V p_2769, V q_2770) {
return js_mcall(E[0].o->v[0], W[588], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_2769, q_2770 })) }));
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b414(V *E) {
(void)js_mcall(E[0].o->v[0], W[817], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E)); }
/* a function, circle-avatar.js:10 */
static V b412(V *E, V x_2767, V y_2768) {
(void)({ V t_2781 = js_call(E[0], 0, nullptr); js_mcall(t_2781, W[816], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_2767, y_2768 })) })); });
return js_objlit(KT[291], Vs({ js_fn(w413, Vs({ O(E[2].o), E[1] }), 2), js_fn(w414, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b415(V *E, V dt_2771) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[587], M_none, 1, Vs({ dt_2771 }));
return (true);
return 0;
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b416(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[817], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E)); }
/* page, circle-avatar.js:8 */
static V b410(V *E) {
return js_objlit(KT[292], Vs({ B(true), S(W[167]), B(true), js_arr(nullptr, 0), js_fn(w411, Vs({ E[0] }), 1), js_fn(w412, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w415, Vs({ E[0] }), 1), js_fn(w416, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410(E)); }
/* a function, circle-avatar.js:12 */
static V b417(V *E) {
return E[0].o->v[0];
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E)); }
/* a function, circle-avatar.js:3 */
static V b405(V api_2748) {

V KEY_2749 = S(W[822]); (void)KEY_2749;
V T_2750 = get(get(get(get(js_global("window"), W[51], &C[1659]), W[50], &C[1660]), W[49], &C[1661]), W[48], &C[1662]); (void)T_2750;
V L_2751 = get(get(js_global("window"), W[69], &C[1663]), W[49], &C[1664]); (void)L_2751;
Obj *A_2752 = box(NUL_());
(void)({ V t_2772 = get(get(js_global("window"), W[418], &C[1665]), W[403], &C[1666]); js_assign(t_2772, get(T_2750, W[44], &C[1667])); t_2772; });
(void)({ V t_2773 = get(get(js_global("window"), W[418], &C[1668]), W[404], &C[1669]); js_assign(t_2773, get(T_2750, W[45], &C[1670])); t_2773; });
V kept_2753 = js_fn(w406, Vs({ KEY_2749 }), 1); (void)kept_2753;
V keep_2754 = js_fn(w407, Vs({ KEY_2749, O(A_2752) }), 2); (void)keep_2754;
V open_2755 = js_fn(w408, Vs({ O(A_2752), kept_2753, T_2750, L_2751 }), 4); (void)open_2755;
V at_2756 = js_fn(w409, Vs({ api_2748 }), 1); (void)at_2756;
V page_2757 = js_fn(w410, Vs({ open_2755, at_2756, O(A_2752), keep_2754 }), 4); (void)page_2757;
return js_objlit(KT[293], Vs({ js_objlit(KT[5], Vs({ page_2757 }), 1), js_fn(w417, Vs({ O(A_2752) }), 1) }), 2);
return UNDEF;
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s418(void) {
set(js_global("window"), W[833], js_fn(w405, nullptr, 0), &C[1678]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 294; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s44(); s63(); s116(); s341(); s403(); s418(); }
extern const JsPart js_avatar = { WS, W, 834, G, 194, start };
