/* made by tools/js2cpp.mjs from shared/, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-stage.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "style_y", "style_px", "arc_r", "arc_y", "words_y", "words_h", "words_px", "colors_y", "slider_y", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "whole_s", "SHARED_STYLES", "s", "c", "t", "body", "find", "id", "styles", "indexOf", "pal", "includes", "filter", "map", "Man", "face", "Round", "hair", "Windblown", "eyes", "Rings", "brows", "Soft", "nose", "Button", "mouth", "Smile", "beard", "None", "ears", "glasses", "phones", "Big round", "wear", "#D9483B", "hat", "shirt", "T-shirt", "#F4F6FB", "neck", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "hands", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "Holding", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "part", "of", "sliders", "palette", "auto", "hand", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "h", "x", "b", "w", "n", "L", "R", "l", "r", "k", "mo", "y", "push", "o", "X", "air", "lin", "up", "off", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "e", "idle", "Stand", "Easy", "wave", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "front", "Front flip", "wheel", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "concat", "prance", "Prance", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "fly", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "half", "thick", "limb", "q", "P", "over", "av", "D", "v", "speed", "held", "was", "fade", "strings", "hem", "left", "ghost", "next", "wild", "limpFor", "hide", "bones", "hang", "set", "play", "hangs", "kind", "u", "some", "f", "on", "at", "way", "step", "drag", "stiff", "old", "wide", "waist", "high", "top", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "place", "sizes", "total", "out", "add", "sub", "dot", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "beginPath", "moveTo", "lineTo", "closePath", "lineWidth", "strokeStyle", "stroke", "fillStyle", "fill", "arc", "ellipse", "a", "K", "put", "see", "pt", "away", "save", "translate", "rotate", "scale", "restore", "reverse", "locks", "bob", "lock", "look", "curl", "mullet", "side", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "slice", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "line", "none", "thin", "sides", "plain", "rows", "crop", "tufts", "quiff", "quadraticCurveTo", "bezierCurveTo", "clip", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "fillRect", "#E9C25A", "rgba(200,211,234,.28)", "roundRect", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "forEach", "F", "C", "ring", "pop", "bare", "heel", "shaft", "butt", "lineCap", "round", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "low", "gi", "buttons", "collar", "sign", "heart", "dress", "#B98A22", "#D9A15E", "S", "lineJoin", "B", "by", "shade", "globalAlpha", "parted", "bowl", "full", "draw", "camera", "tint", "lum", "down", "DARK", "LIGHT", "PALE", "start", "alive", "AVATAR_LIFE", "AVATAR_HAS", "parts", "paint", "AVATAR_STAGE", "findIndex", "now", "axis", "trail", "v0", "c0", "shift", "to", "ArrowUp", "ArrowDown", "ArrowRight", " ", "px ", "font", "center", "textAlign", "middle", "textBaseline", "fillText", "vibrate", "rgba(200,211,234,.72)", "600 ", "measureText", "width", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "bottom", "Extras", "Inter, -apple-system, system-ui, sans-serif", "stop", "attr", "MOVES", "go", "anyone", "press", "end", "aim", "key", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "has", "room_y", "room_k", "stage", "made", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[850];
JS_OUT static const Str *KT_[1607]; JS_OUT static const Str **KT[303];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 22, 23, 24, 25, 26, 27, 28, 29, 30, 6, 23, 24, 25, 26, 27, 28, 7, 39, 40, 41, 42, 43, 44, 45, 3, 46, 47, 48, 1, 49, 1, 50, 18, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 43, 65, 66, 67, 68, 1, 71, 1, 72, 19, 73, 83, 85, 87, 89, 91, 93, 95, 97, 98, 99, 103, 104, 107, 109, 112, 114, 116, 117, 1, 70, 3, 70, 71, 23, 5, 223, 85, 87, 224, 101, 5, 225, 226, 227, 228, 229, 7, 75, 233, 234, 78, 235, 44, 76, 5, 75, 233, 234, 44, 76, 6, 75, 233, 234, 78, 44, 76, 7, 75, 233, 124, 234, 78, 44, 76, 21, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 30, 411, 412, 413, 414, 43, 415, 416, 417, 29, 22, 12, 419, 420, 70, 421, 422, 423, 424, 425, 426, 427, 428, 429, 4, 436, 424, 425, 419, 5, 75, 233, 441, 442, 443, 21, 419, 420, 444, 424, 425, 426, 427, 421, 70, 422, 423, 430, 445, 432, 433, 428, 446, 429, 436, 434, 435, 2, 424, 425, 4, 419, 424, 425, 423, 3, 420, 70, 423, 6, 419, 420, 70, 424, 425, 423, 3, 419, 420, 70, 1, 443, 4, 425, 70, 423, 429, 3, 425, 70, 423, 7, 421, 419, 444, 424, 425, 423, 446, 3, 424, 425, 429, 4, 424, 425, 419, 429, 6, 419, 421, 444, 424, 425, 430, 8, 419, 421, 444, 426, 427, 424, 425, 430, 9, 419, 421, 444, 426, 427, 424, 425, 430, 423, 1, 458, 6, 419, 421, 444, 424, 425, 428, 6, 419, 426, 427, 428, 424, 425, 8, 419, 421, 426, 427, 428, 424, 425, 446, 7, 419, 426, 427, 428, 424, 425, 446, 6, 419, 430, 445, 424, 425, 423, 5, 419, 421, 430, 424, 425, 2, 426, 419, 4, 424, 425, 426, 427, 5, 424, 425, 426, 427, 423, 3, 446, 429, 424, 6, 419, 421, 430, 446, 424, 425, 8, 419, 444, 426, 427, 430, 446, 424, 425, 3, 446, 424, 425, 5, 446, 424, 425, 429, 421, 5, 424, 425, 446, 421, 70, 6, 424, 425, 446, 421, 70, 419, 1, 467, 6, 419, 421, 444, 424, 425, 423, 3, 419, 434, 429, 5, 419, 426, 427, 434, 429, 3, 419, 424, 425, 2, 419, 421, 4, 419, 424, 425, 434, 7, 419, 424, 425, 426, 427, 434, 429, 5, 419, 424, 425, 426, 427, 6, 419, 424, 425, 426, 427, 434, 9, 419, 421, 424, 425, 426, 427, 423, 434, 435, 1, 430, 6, 419, 430, 445, 434, 435, 421, 2, 430, 445, 5, 430, 445, 419, 424, 425, 1, 445, 5, 419, 430, 445, 434, 435, 7, 436, 419, 424, 425, 426, 427, 435, 1, 433, 3, 433, 427, 70, 2, 433, 432, 3, 433, 432, 426, 1, 432, 5, 436, 419, 424, 425, 432, 2, 70, 426, 2, 426, 427, 3, 426, 427, 432, 2, 432, 426, 4, 419, 421, 424, 425, 2, 419, 434, 3, 419, 434, 435, 4, 419, 445, 424, 425, 5, 419, 421, 445, 424, 425, 7, 436, 419, 445, 430, 424, 425, 423, 8, 436, 419, 445, 430, 424, 425, 423, 446, 5, 419, 422, 424, 425, 421, 4, 424, 425, 430, 435, 4, 424, 425, 430, 419, 7, 419, 427, 424, 425, 428, 426, 435, 6, 419, 426, 427, 424, 425, 428, 6, 419, 430, 424, 425, 427, 428, 4, 419, 426, 427, 428, 5, 424, 425, 422, 430, 429, 4, 424, 425, 422, 430, 5, 425, 424, 422, 430, 429, 4, 425, 424, 422, 430, 7, 419, 426, 427, 424, 425, 428, 70, 7, 419, 430, 434, 426, 427, 424, 425, 9, 419, 430, 434, 426, 427, 424, 425, 421, 429, 5, 424, 425, 421, 423, 446, 4, 419, 426, 427, 430, 3, 421, 423, 446, 4, 424, 425, 422, 429, 3, 424, 425, 422, 8, 419, 426, 427, 424, 425, 70, 423, 429, 7, 419, 426, 427, 424, 425, 70, 423, 2, 425, 424, 5, 419, 421, 425, 424, 429, 4, 419, 421, 425, 424, 4, 419, 430, 426, 427, 6, 419, 430, 426, 427, 424, 422, 7, 419, 430, 426, 427, 425, 422, 429, 6, 419, 430, 420, 70, 426, 427, 8, 420, 425, 424, 70, 419, 426, 427, 429, 6, 420, 425, 424, 419, 426, 427, 7, 420, 425, 424, 70, 419, 426, 427, 4, 419, 427, 424, 425, 9, 419, 434, 426, 427, 424, 425, 70, 423, 429, 9, 419, 422, 430, 420, 424, 425, 426, 427, 428, 6, 419, 424, 425, 426, 427, 428, 2, 422, 423, 4, 424, 425, 70, 423, 6, 430, 421, 424, 425, 423, 419, 3, 433, 426, 427, 5, 433, 426, 427, 424, 425, 5, 433, 430, 424, 425, 435, 4, 433, 430, 424, 425, 5, 433, 430, 425, 424, 426, 6, 419, 427, 421, 424, 425, 429, 7, 420, 70, 419, 424, 425, 426, 427, 6, 420, 419, 424, 425, 426, 427, 7, 430, 421, 419, 426, 427, 424, 425, 7, 436, 419, 445, 444, 424, 425, 435, 6, 436, 432, 419, 424, 425, 435, 6, 419, 426, 427, 424, 425, 422, 6, 419, 427, 426, 425, 424, 422, 5, 419, 421, 424, 425, 428, 3, 426, 427, 430, 8, 419, 432, 430, 421, 424, 425, 426, 427, 3, 430, 426, 427, 4, 430, 426, 427, 428, 5, 430, 432, 426, 427, 435, 7, 419, 421, 432, 430, 424, 425, 428, 7, 430, 424, 425, 421, 426, 427, 423, 2, 419, 430, 5, 419, 430, 422, 426, 427, 7, 419, 430, 426, 427, 424, 425, 435, 9, 419, 430, 426, 427, 70, 424, 425, 429, 435, 7, 419, 430, 426, 427, 70, 424, 425, 2, 433, 430, 7, 433, 430, 421, 426, 427, 424, 425, 8, 433, 430, 421, 419, 426, 427, 424, 425, 9, 433, 430, 419, 434, 426, 427, 424, 425, 435, 10, 433, 430, 419, 434, 421, 426, 427, 424, 425, 429, 1, 421, 5, 419, 434, 435, 432, 433, 9, 419, 432, 433, 434, 435, 424, 425, 426, 427, 5, 419, 432, 433, 424, 425, 2, 432, 433, 7, 419, 426, 427, 424, 425, 434, 429, 5, 419, 426, 427, 424, 425, 6, 419, 421, 426, 427, 424, 425, 8, 419, 426, 427, 428, 424, 425, 446, 70, 7, 419, 426, 427, 430, 421, 424, 425, 8, 419, 426, 427, 430, 425, 424, 429, 423, 7, 419, 426, 427, 430, 425, 424, 423, 5, 419, 424, 425, 434, 429, 4, 419, 424, 425, 429, 5, 421, 424, 425, 429, 446, 6, 421, 419, 424, 425, 429, 446, 6, 421, 424, 425, 429, 446, 423, 7, 433, 430, 421, 427, 426, 425, 424, 8, 433, 430, 445, 427, 426, 424, 425, 429, 10, 433, 430, 445, 419, 427, 426, 424, 425, 429, 434, 9, 433, 430, 445, 419, 427, 426, 424, 425, 429, 5, 419, 421, 423, 424, 425, 6, 419, 421, 423, 424, 425, 446, 5, 419, 421, 425, 422, 429, 4, 419, 421, 425, 422, 7, 419, 421, 425, 422, 429, 446, 423, 3, 424, 425, 420, 4, 424, 425, 70, 419, 3, 424, 425, 419, 8, 420, 70, 422, 419, 424, 425, 426, 427, 3, 430, 419, 436, 6, 445, 421, 424, 425, 423, 433, 7, 445, 421, 419, 424, 425, 423, 433, 8, 445, 421, 419, 424, 425, 426, 427, 433, 7, 445, 421, 424, 425, 426, 427, 433, 6, 445, 421, 419, 424, 425, 433, 5, 445, 421, 424, 425, 433, 6, 419, 421, 430, 433, 424, 425, 5, 445, 419, 436, 435, 423, 8, 419, 421, 430, 445, 424, 425, 426, 427, 5, 430, 426, 427, 424, 425, 9, 419, 421, 430, 445, 424, 425, 426, 427, 428, 5, 544, 545, 546, 547, 548, 13, 550, 36, 551, 552, 237, 553, 107, 554, 555, 556, 557, 558, 559, 3, 560, 561, 562, 2, 446, 429, 21, 563, 564, 560, 565, 42, 72, 566, 467, 567, 568, 569, 83, 570, 571, 572, 573, 574, 575, 576, 472, 577, 2, 570, 571, 3, 427, 584, 586, 4, 427, 584, 586, 71, 4, 237, 333, 410, 555, 2, 598, 445, 16, 609, 610, 611, 612, 613, 614, 615, 616, 617, 618, 619, 620, 621, 622, 623, 624, 20, 625, 626, 627, 628, 588, 629, 630, 608, 631, 632, 633, 634, 635, 26, 636, 637, 638, 639, 459, 640, 12, 653, 427, 584, 586, 71, 654, 655, 656, 657, 594, 564, 658, 4, 420, 430, 653, 421, 3, 592, 589, 668, 1, 668, 3, 668, 589, 474, 2, 668, 474, 2, 668, 589, 9, 587, 588, 423, 590, 591, 422, 405, 668, 474, 10, 587, 588, 423, 590, 591, 422, 405, 668, 592, 589, 9, 587, 588, 423, 590, 591, 436, 422, 405, 668, 5, 595, 594, 596, 37, 405, 8, 90, 151, 123, 253, 254, 255, 256, 257, 9, 722, 564, 723, 557, 223, 724, 586, 474, 671, 3, 769, 420, 430, 7, 84, 120, 126, 238, 239, 152, 240, 8, 697, 760, 596, 775, 671, 776, 597, 777, 3, 693, 687, 700, 3, 693, 687, 699, 3, 693, 687, 695, 2, 693, 687, 3, 693, 687, 701, 3, 693, 687, 691, 3, 693, 687, 690, 3, 693, 687, 688, 2, 693, 692, 3, 693, 687, 665, 3, 693, 687, 689, 4, 693, 687, 695, 689, 4, 693, 687, 699, 665, 4, 693, 687, 689, 665, 4, 693, 687, 701, 696, 3, 693, 687, 698, 28, 86, 141, 142, 134, 143, 144, 132, 133, 145, 146, 125, 126, 127, 121, 128, 129, 130, 135, 131, 147, 136, 148, 137, 138, 149, 150, 139, 140, 24, 96, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 2, 28, 760, 4, 28, 760, 762, 763, 4, 28, 760, 755, 687, 4, 28, 760, 759, 687, 3, 28, 760, 758, 3, 28, 760, 753, 3, 28, 760, 766, 5, 28, 760, 761, 687, 749, 4, 28, 760, 754, 687, 4, 28, 760, 756, 687, 3, 28, 760, 747, 3, 28, 760, 752, 3, 28, 760, 764, 4, 28, 760, 755, 748, 5, 28, 760, 751, 763, 762, 3, 28, 760, 750, 18, 105, 334, 335, 162, 336, 337, 338, 161, 339, 340, 341, 342, 244, 343, 344, 345, 346, 347, 2, 733, 736, 3, 733, 736, 728, 3, 733, 734, 728, 3, 35, 733, 734, 2, 35, 727, 4, 726, 735, 733, 734, 4, 728, 732, 736, 733, 2, 687, 738, 1, 726, 4, 35, 728, 733, 734, 2, 35, 37, 2, 35, 735, 2, 687, 737, 14, 113, 377, 165, 378, 379, 164, 380, 381, 382, 383, 384, 385, 386, 387, 14, 110, 365, 239, 366, 163, 367, 368, 369, 370, 371, 372, 373, 374, 346, 6, 166, 357, 359, 360, 330, 90, 10, 778, 582, 779, 780, 781, 782, 400, 783, 784, 785, 1, 590, 2, 563, 577, 2, 42, 604, 2, 786, 787, 2, 85, 112, 2, 590, 791, 1, 42, 8, 445, 794, 72, 795, 796, 797, 798, 567, 2, 422, 771, 2, 589, 800, 4, 405, 771, 772, 594, 2, 653, 72, 4, 653, 420, 430, 422, 4, 75, 233, 234, 44, 2, 39, 73, 5, 49, 588, 820, 48, 668, 2, 42, 436, 8, 81, 46, 839, 840, 791, 599, 841, 842, 4, 49, 39, 790, 237, 3, 841, 791, 842, 2, 49, 846, 6, 50, 846, 847, 416, 843, 848 };
JS_OUT static uint8_t C[1727];
JS_OUT static V G[220];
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
#define pull_313 G[94]
#define tick_314 G[95]
#define frames_315 G[96]
#define out_316 G[97]
#define settle_317 G[98]
#define put_318 G[99]
#define copy_319 G[100]
#define ROOT_320 G[101]
#define WAY_321 G[102]
#define IDEAL_322 G[103]
#define WAS_323 G[104]
#define SPOT_324 G[105]
#define speeds_325 G[106]
#define balloon_326 G[107]
#define string_327 G[108]
#define skirt_328 G[109]
#define hangs_329 G[110]
#define twin_330 G[111]
#define still_331 G[112]
#define P_859 G[113]
#define Y_860 G[114]
#define I_861 G[115]
#define add_862 G[116]
#define sub_863 G[117]
#define dot_864 G[118]
#define unit_865 G[119]
#define len_866 G[120]
#define mid_867 G[121]
#define mix_868 G[122]
#define cl_869 G[123]
#define HOUSE_872 G[124]
#define DARK_873 G[125]
#define LIGHT_874 G[126]
#define PALE_875 G[127]
#define rgb_876 G[128]
#define tint_877 G[129]
#define lum_878 G[130]
#define down_879 G[131]
#define other_880 G[132]
#define trim_881 G[133]
#define TALL_882 G[134]
#define g_883 G[135]
#define S_884 G[136]
#define ox_885 G[137]
#define oy_886 G[138]
#define at_887 G[139]
#define line_888 G[140]
#define area_889 G[141]
#define ball_890 G[142]
#define oval_891 G[143]
#define bez_892 G[144]
#define curve_893 G[145]
#define some_894 G[146]
#define headOf_895 G[147]
#define on_896 G[148]
#define cap_897 G[149]
#define rings_898 G[150]
#define smooth_899 G[151]
#define mid2_900 G[152]
#define step_901 G[153]
#define SIDE_902 G[154]
#define edge_903 G[155]
#define LINE_904 G[156]
#define HAIR_905 G[157]
#define HATS_906 G[158]
#define long_907 G[159]
#define big_908 G[160]
#define hangs_909 G[161]
#define strand_910 G[162]
#define tufts_911 G[163]
#define BASE_912 G[164]
#define TIPS_913 G[165]
#define FRONT_914 G[166]
#define DROP_915 G[167]
#define hairTop_916 G[168]
#define locks_917 G[169]
#define seg_918 G[170]
#define star_919 G[171]
#define heart_920 G[172]
#define eye_921 G[173]
#define brow_922 G[174]
#define nose_923 G[175]
#define mouth_924 G[176]
#define beard_925 G[177]
#define ear_926 G[178]
#define glasses_927 G[179]
#define marks_928 G[180]
#define face_929 G[181]
#define phones_930 G[182]
#define HOME_931 G[183]
#define hat_932 G[184]
#define torsoOf_933 G[185]
#define under_934 G[186]
#define hull_935 G[187]
#define trunk_936 G[188]
#define RAINBOW_937 G[189]
#define SHIRT_938 G[190]
#define SHOE_939 G[191]
#define PANTS_940 G[192]
#define leg_941 G[193]
#define shoe_942 G[194]
#define GRIP_943 G[195]
#define hands_944 G[196]
#define arm_945 G[197]
#define body_946 G[198]
#define hem_947 G[199]
#define q0_948 G[200]
#define cape_949 G[201]
#define tie_950 G[202]
#define hold_951 G[203]
#define draw_952 G[204]
#define camera_953 G[205]
#define P_2581 G[206]
#define Y_2582 G[207]
#define V_2583 G[208]
#define M_2584 G[209]
#define mix_2586 G[210]
#define any_2587 G[211]
#define idle_2588 G[212]
#define rest_2589 G[213]
#define again_2590 G[214]
#define start_2591 G[215]
#define alive_2592 G[216]
#define BOXES_2593 G[217]
#define NOTHING_2594 G[218]
#define less_2595 G[219]
static float PI_271;
static float TAU_272;
static int G_273;
static float DT_274;
static float PI_870;
static float TAU_871;
static int R_2585;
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
static float b67(float a_335, float b_336, float k_337);
static V w67(V *E, int n, const V *A);
static V b76(V av_354);
static V w76(V *E, int n, const V *A);
static V b70(V a_342, V b_343);
static V w70(V *E, int n, const V *A);
static float b72(V a_346);
static V w72(V *E, int n, const V *A);
static V b73(V a_347, V or_348);
static V w73(V *E, int n, const V *A);
static V b69(V a_339, V b_340, float k_341);
static V w69(V *E, int n, const V *A);
static float b71(V a_344, V b_345);
static V w71(V *E, int n, const V *A);
static V b74(V a_350, V b_351);
static V w74(V *E, int n, const V *A);
static V b78(V a_363, V t_364, float l_365, V pole_366);
static V w78(V *E, int n, const V *A);
static float b66(float v_332, float a_333, float b_334);
static V w66(V *E, int n, const V *A);
static V b80(V i_416, V D_417);
static V w80(V *E, int n, const V *A);
static V b79(V P_370, V D_371);
static V w79(V *E, int n, const V *A);
static float b83(V *E, V v_424, V i_425);
static V w83(V *E, int n, const V *A);
static V b82(V a_419, V b_420, V k_421);
static V w82(V *E, int n, const V *A);
static float b68(float k_338);
static V w68(V *E, int n, const V *A);
static float b81(V q_418);
static V w81(V *E, int n, const V *A);
static V b84(V M_426, float t_427, V D_428, V carry_429);
static V w84(V *E, int n, const V *A);
static V b85(V D_447);
static V w85(V *E, int n, const V *A);
static V b86(V D_448);
static V w86(V *E, int n, const V *A);
static V b88(V *E, V a_451);
static V w88(V *E, int n, const V *A);
static V b90(V v_455);
static V w90(V *E, int n, const V *A);
static V b89(V *E, V M_453, V then_454);
static V w89(V *E, int n, const V *A);
static V b92(V *E, V s_459, V i_460);
static V w92(V *E, int n, const V *A);
static bool b93(V s_463);
static V w93(V *E, int n, const V *A);
static V b106(V r_526, V u_527, V or_528);
static V w106(V *E, int n, const V *A);
static V b105(V q_521, V D_522);
static V w105(V *E, int n, const V *A);
static V b109(V a_535, V F_536, float x_537, float y_538, float z_539, float k_540);
static V w109(V *E, int n, const V *A);
static V b107(V F_529, V v_530, float k_531);
static V w107(V *E, int n, const V *A);
static V b110(V a_546, V b_547);
static V w110(V *E, int n, const V *A);
static V b111(V u_549, V a_550, V was_551, V most_552);
static V w111(V *E, int n, const V *A);
static V b112(V s_554);
static V w112(V *E, int n, const V *A);
static V b114();
static V w114(V *E, int n, const V *A);
static V b113(V s_566, V f_567, V F_568, V D_569);
static V w113(V *E, int n, const V *A);
static V b115(V H_627, V f_628, V q_629);
static V w115(V *E, int n, const V *A);
static V b116(V B_654, V G0_655);
static V w116(V *E, int n, const V *A);
static V b108(V B_532);
static V w108(V *E, int n, const V *A);
static V b91(V *E);
static V w91(V *E, int n, const V *A);
static V b94(V *E, V p_464);
static V w94(V *E, int n, const V *A);
static V b95(V *E, V p_470);
static V w95(V *E, int n, const V *A);
static V b96(V *E);
static V w96(V *E, int n, const V *A);
static V b101(V *E, V v_496, V i_497);
static V w101(V *E, int n, const V *A);
static V b102(V v_498);
static V w102(V *E, int n, const V *A);
static V b103();
static V w103(V *E, int n, const V *A);
static V b104(V a_499);
static V w104(V *E, int n, const V *A);
static V b99(V a_472, V b_473, float l_474, V both_475);
static V w99(V *E, int n, const V *A);
static V b100(V B_481);
static V w100(V *E, int n, const V *A);
static V b97(V *E, V dt_471);
static V w97(V *E, int n, const V *A);
static V b98(V *E);
static V w98(V *E, int n, const V *A);
static V b87(V av_449);
static V w87(V *E, int n, const V *A);
static V b118(V *E);
static V w118(V *E, int n, const V *A);
static V b119(V *E);
static V w119(V *E, int n, const V *A);
static V b117(V B_664, V av_665);
static V w117(V *E, int n, const V *A);
static V b121();
static V w121(V *E, int n, const V *A);
static V b120(V av_671, V move_672, float t_673, V show_674);
static V w120(V *E, int n, const V *A);
static V b75(V a_352, V b_353);
static V w75(V *E, int n, const V *A);
static V b77(V D_362);
static V w77(V *E, int n, const V *A);
static void s122(void);
static V b134(V p_974, V w_975, V c_976, V close_977);
static V w134(V *E, int n, const V *A);
static V b135(V p_979, V c_980, V round_981);
static V w135(V *E, int n, const V *A);
static V b136(V x_983, V y_984, V r_985, V c_986);
static V w136(V *E, int n, const V *A);
static V b137(V x_987, V y_988, V a_989, V b_990, V turn_991, V c_992);
static V w137(V *E, int n, const V *A);
static V b145(V *E, V v_1053);
static V w145(V *E, int n, const V *A);
static V b133(V p_973);
static V w133(V *E, int n, const V *A);
static V b146(V *E, float x_1054, float y_1055);
static V w146(V *E, int n, const V *A);
static V b147(V *E, float x_1056, float y_1057, float z_1058);
static V w147(V *E, int n, const V *A);
static V b148(V *E, V x_1059, V y_1060, V z_1061);
static V w148(V *E, int n, const V *A);
static V b144(V B_1032);
static V w144(V *E, int n, const V *A);
static V b149(V H_1064, V x_1065, V y_1066, float size_1067, V fn_1068, V z_1069);
static V w149(V *E, int n, const V *A);
static V b151(V *E, V q_1099);
static V w151(V *E, int n, const V *A);
static V b152(V q_1101);
static V w152(V *E, int n, const V *A);
static float b153(V *E, float a_1103);
static V w153(V *E, int n, const V *A);
static V b154(V *E, V q_1104);
static V w154(V *E, int n, const V *A);
static V b150(V H_1075, V height_1076, float fat_1077, V c_1078, V under_1079);
static V w150(V *E, int n, const V *A);
static V b156(V *E, V p_2147);
static V w156(V *E, int n, const V *A);
static V b157(V __1117, V i_1118);
static V w157(V *E, int n, const V *A);
static V b158(V *E, V e_1119);
static V w158(V *E, int n, const V *A);
static V b155(V H_1109, V list_1110, V c_1111);
static V w155(V *E, int n, const V *A);
static V b168(float v_1155);
static V w168(V *E, int n, const V *A);
static V b169(float v_1156);
static V w169(V *E, int n, const V *A);
static V b171(V *E, V at_1170, V n_1171, float step_1172, float w_1173, V more_1174);
static V w171(V *E, int n, const V *A);
static V b172(V a_1175, V y_1176, float r_1177);
static V w172(V *E, int n, const V *A);
static V b170(V av_1157, V D_1158);
static V w170(V *E, int n, const V *A);
static float b174(V *E, V j_1216);
static V w174(V *E, int n, const V *A);
static V b126(V *E, V i_955);
static V w126(V *E, int n, const V *A);
static V b125(V h_954);
static V w125(V *E, int n, const V *A);
static V b128(V *E, V v_961, V i_962);
static V w128(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b127(V a_956, V b_957, V k_958);
static V w127(V *E, int n, const V *A);
V js_lum(V);
static float b129(V h_963);
static V w129(V *E, int n, const V *A);
static V b130(V h_967, V k_968);
static V w130(V *E, int n, const V *A);
static V b173(V s_1201, V c_1202);
static V w173(V *E, int n, const V *A);
static float b176(V *E, V j_1236);
static V w176(V *E, int n, const V *A);
static float b177(V *E, V j_1240);
static V w177(V *E, int n, const V *A);
static V b175(V tips_1223, V base_1224, float bend_1225);
static V w175(V *E, int n, const V *A);
static V b179(V *E, V v_1253);
static V w179(V *E, int n, const V *A);
static V b180(V *E, V t_1308);
static V w180(V *E, int n, const V *A);
static V b181(V *E, V t_1309);
static V w181(V *E, int n, const V *A);
static V b182(V *E, V t_1312, V i_1313);
static V w182(V *E, int n, const V *A);
static V b183(V *E, V t_1315);
static V w183(V *E, int n, const V *A);
static V b184(V *E, V t_1316, V i_1317);
static V w184(V *E, int n, const V *A);
static V b185(V *E, V t_1318);
static V w185(V *E, int n, const V *A);
static V b186(V *E, V t_1322);
static V w186(V *E, int n, const V *A);
static V b160(V a_1139, V b_1140);
static V w160(V *E, int n, const V *A);
static V b159(V p_1126, float n_1127);
static V w159(V *E, int n, const V *A);
static V b178(V B_1241, V H_1242, V back_1243);
static V w178(V *E, int n, const V *A);
static V b189(V c_1329, V w_1330, V p_2187);
static V w189(V *E, int n, const V *A);
static V b191(float r_1338);
static V w191(V *E, int n, const V *A);
static V b131(V h_969);
static V w131(V *E, int n, const V *A);
static V b190(float r_1333, float k_1334);
static V w190(V *E, int n, const V *A);
static V b192(V kind_1339, V m_1340, V c_1341, V skin_1342, float shut_1343, V look_1344);
static V w192(V *E, int n, const V *A);
static V b193(V kind_1359, V m_1360, V c_1361);
static V w193(V *E, int n, const V *A);
static V b194(V kind_1363, V c_1364, V dark_1365);
static V w194(V *E, int n, const V *A);
static V b196(V *E, V w_1373, float h_1374, V y_1375, V teeth_1376);
static V w196(V *E, int n, const V *A);
static V b195(V kind_1366, V c_1367, V ink_1368, float open_1369);
static V w195(V *E, int n, const V *A);
static V b161(float a_1141, V l_1142);
static V w161(V *E, int n, const V *A);
static V b199(V *E, V a_1388);
static V w199(V *E, int n, const V *A);
static V b198(V top_1386, V side_1387);
static V w198(V *E, int n, const V *A);
static V b200(V *E);
static V w200(V *E, int n, const V *A);
static V b201(V *E, V t_1392);
static V w201(V *E, int n, const V *A);
static V b202(V *E);
static V w202(V *E, int n, const V *A);
static V b203(V *E);
static V w203(V *E, int n, const V *A);
static V b204(V *E);
static V w204(V *E, int n, const V *A);
static V b205(V *E, V p_2223);
static V w205(V *E, int n, const V *A);
static V b206(V *E, V q_1401);
static V w206(V *E, int n, const V *A);
static V b197(V B_1379, V H_1380, V L_1381);
static V w197(V *E, int n, const V *A);
static V b207(V B_1402, V H_1403, float m_1404, V near_1405);
static V w207(V *E, int n, const V *A);
static V b209(V *E);
static V w209(V *E, int n, const V *A);
static V b210(V *E, V p_2224);
static V w210(V *E, int n, const V *A);
static bool b211(V q_1431);
static V w211(V *E, int n, const V *A);
static V b212(V *E, V q_1432);
static V w212(V *E, int n, const V *A);
static V b213(V *E);
static V w213(V *E, int n, const V *A);
static V b208(V B_1413, V H_1414);
static V w208(V *E, int n, const V *A);
static V b215(V *E);
static V w215(V *E, int n, const V *A);
static V b214(V B_1441, V H_1442, V skin_1443);
static V w214(V *E, int n, const V *A);
static V b217(V *E, V b_1458);
static V w217(V *E, int n, const V *A);
static V b218(V *E, V b_1459);
static V w218(V *E, int n, const V *A);
static V b220(V *E);
static V w220(V *E, int n, const V *A);
static V b219(V *E, V b_1460);
static V w219(V *E, int n, const V *A);
static V b222(V *E);
static V w222(V *E, int n, const V *A);
static V b221(V *E, V b_1462);
static V w221(V *E, int n, const V *A);
static V b224(V *E);
static V w224(V *E, int n, const V *A);
static V b223(V *E, V b_1466);
static V w223(V *E, int n, const V *A);
static V b226(V *E);
static V w226(V *E, int n, const V *A);
static V b225(V *E, V b_1472);
static V w225(V *E, int n, const V *A);
static V b216(V B_1452, V L_1453);
static V w216(V *E, int n, const V *A);
static V b228(V *E, float m_1485, float x_1486, float w_1487, float h_1488, float d_1489, V col_1490, float round_1491);
static V w228(V *E, int n, const V *A);
static V b229(V *E, V p_2264);
static V w229(V *E, int n, const V *A);
static V b230(V *E, V p_2265);
static V w230(V *E, int n, const V *A);
static V b231(V *E, V t_1522);
static V w231(V *E, int n, const V *A);
static V b232(V *E, V t_1524);
static V w232(V *E, int n, const V *A);
static V b227(V B_1474, V H_1475, V back_1476);
static V w227(V *E, int n, const V *A);
static V b132(V av_970, V id_971, V c_972);
static V w132(V *E, int n, const V *A);
static V b234(V *E, float k_1542, V y_1543);
static V w234(V *E, int n, const V *A);
static V b236(V *E);
static V w236(V *E, int n, const V *A);
static V b235(V *E, V y_1544, V r_1545, V z0_1546, V col_1547, V hole_1548);
static V w235(V *E, int n, const V *A);
static V b238(V *E, V p_2274);
static V w238(V *E, int n, const V *A);
static V b237(V *E, float m_1549, V col_1550);
static V w237(V *E, int n, const V *A);
static V b239(V *E, V r_1563, V y_1564, V col_1565, float w_1566);
static V w239(V *E, int n, const V *A);
static V b240(V *E, float h_1571, float r_1572);
static V w240(V *E, int n, const V *A);
static V b241(V *E, V x_1580, V i_1581);
static V w241(V *E, int n, const V *A);
static float b242(V *E);
static V w242(V *E, int n, const V *A);
static float b243(V *E, float a_1585);
static V w243(V *E, int n, const V *A);
static float b244(V *E, float a_1586);
static V w244(V *E, int n, const V *A);
static float b245(V *E, V a_1587);
static V w245(V *E, int n, const V *A);
static V b246(V *E, V t_1591);
static V w246(V *E, int n, const V *A);
static V b247(V *E, V t_1605);
static V w247(V *E, int n, const V *A);
static V b248(V q_1606, V t_1607);
static V w248(V *E, int n, const V *A);
static float b249(V a_1608, V b_1609);
static V w249(V *E, int n, const V *A);
static V b251(V *E, V q_1612);
static V w251(V *E, int n, const V *A);
static V b250(V *E, V p_2281);
static V w250(V *E, int n, const V *A);
static V b252(V *E);
static V w252(V *E, int n, const V *A);
static V b253(V *E, V t_1627);
static V w253(V *E, int n, const V *A);
static V b254(V *E, V t_1647);
static V w254(V *E, int n, const V *A);
static V b255(V *E, V t_1651);
static V w255(V *E, int n, const V *A);
static V b140(V *E, V j_1013);
static V w140(V *E, int n, const V *A);
static V b139(V a_1006, V e_1007, V b_1008, float n_1009, float k_1010);
static V w139(V *E, int n, const V *A);
static V b256(V a_1653);
static V w256(V *E, int n, const V *A);
static V b257(V *E, V p_2321);
static V w257(V *E, int n, const V *A);
static V b233(V B_1525, V H_1526, V back_1527);
static V w233(V *E, int n, const V *A);
static float b259(V *E, float v_1680);
static V w259(V *E, int n, const V *A);
static V b260(V *E, V v_1681);
static V w260(V *E, int n, const V *A);
static V b261(V *E, V v_1682);
static V w261(V *E, int n, const V *A);
static V b262(V *E, float v_1687);
static V w262(V *E, int n, const V *A);
static V b263(V *E, V v_1688, V a_1689, V more_1690);
static V w263(V *E, int n, const V *A);
static V b264(V *E, V v_1696, float n_1697, V more_1698);
static V w264(V *E, int n, const V *A);
static V b258(V B_1665);
static V w258(V *E, int n, const V *A);
static float b267(V a_1714, V b_1715);
static V w267(V *E, int n, const V *A);
static float b268(V o_1716, V a_1717, V b_1718);
static V w268(V *E, int n, const V *A);
static V b266(V p_1711);
static V w266(V *E, int n, const V *A);
static V b270(V *E, V v_1733);
static V w270(V *E, int n, const V *A);
static V b269(V T_1722, V v0_1723, V v1_1724, float more_1725, V c_1726, float round_1727);
static V w269(V *E, int n, const V *A);
static V b272(V *E, V c_1758);
static V w272(V *E, int n, const V *A);
static V b277(V *E, V c_1805);
static V w277(V *E, int n, const V *A);
static V b143(V *E, V v_1029, V j_1030);
static V w143(V *E, int n, const V *A);
static V b142(V *E, float t_1026);
static V w142(V *E, int n, const V *A);
static V b141(V p_1020, V a_1021, V b_1022);
static V w141(V *E, int n, const V *A);
static V b278(V p_1810);
static V w278(V *E, int n, const V *A);
static V b276(V *E, V b_1793);
static V w276(V *E, int n, const V *A);
static V b275(V B_1778, V m_1779, V L_1780, V far_1781, V over_1782);
static V w275(V *E, int n, const V *A);
static V b274(V *E, V v_1774);
static V w274(V *E, int n, const V *A);
static V b273(V *E, V b_1759);
static V w273(V *E, int n, const V *A);
static V b271(V B_1748, V m_1749, V L_1750, V far_1751);
static V w271(V *E, int n, const V *A);
static V b280(V *E, V x0_1845, V y0_1846, V x1_1847, V y1_1848, V w_1849, V col_1850);
static V w280(V *E, int n, const V *A);
static V b281(V *E, V x_1851, V w_1852, V col_1853);
static V w281(V *E, int n, const V *A);
static V b279(V B_1820, V m_1821, V far_1822);
static V w279(V *E, int n, const V *A);
static V b283(V *E, V c_1881);
static V w283(V *E, int n, const V *A);
static V b284(V *E, V b_1882);
static V w284(V *E, int n, const V *A);
static V b285(V *E, V b_1883);
static V w285(V *E, int n, const V *A);
static V b265(V c_1710);
static V w265(V *E, int n, const V *A);
static V b286(V *E, V b_1884);
static V w286(V *E, int n, const V *A);
static V b287(V *E, V b_1900);
static V w287(V *E, int n, const V *A);
static V b282(V B_1870, V m_1871, V L_1872, V far_1873);
static V w282(V *E, int n, const V *A);
static V b289(V *E, V b_1907);
static V w289(V *E, int n, const V *A);
static V b291(V *E, V v_1921, V a_1922, V k_1923);
static V w291(V *E, int n, const V *A);
static V b292(V *E, V v_1925, float w_1926, V col_1927);
static V w292(V *E, int n, const V *A);
static V b293(V *E, V v_1932, V a_1933);
static V w293(V *E, int n, const V *A);
static V b294(V *E, V v_1941);
static V w294(V *E, int n, const V *A);
static V b295(V *E, float d_1951, V w_1952, V col_1953);
static V w295(V *E, int n, const V *A);
static V b290(V *E, V b_1909);
static V w290(V *E, int n, const V *A);
static V b288(V B_1901, V L_1902, V T_1903);
static V w288(V *E, int n, const V *A);
static V b297(V s_1985, V p_1986);
static V w297(V *E, int n, const V *A);
static V b298(V s_1987, V p_1988);
static V w298(V *E, int n, const V *A);
static V b296(V B_1977);
static V w296(V *E, int n, const V *A);
static bool b301(V s_1997);
static V w301(V *E, int n, const V *A);
static V b300(V B_1993);
static V w300(V *E, int n, const V *A);
static V b299(V b_1991, V i_1992);
static V w299(V *E, int n, const V *A);
static V b304(V *E, V v_2016);
static V w304(V *E, int n, const V *A);
static V b305(V *E, V v_2017, V fn_2018);
static V w305(V *E, int n, const V *A);
static V b306(V *E);
static V w306(V *E, int n, const V *A);
static V b307(V *E);
static V w307(V *E, int n, const V *A);
static V b308(V *E, V v0_2021, V v1_2022, float n_2023, float w_2024, V col_2025);
static V w308(V *E, int n, const V *A);
static V b309(V *E);
static V w309(V *E, int n, const V *A);
static V b310(V *E, V q_2038, float i_2039);
static V w310(V *E, int n, const V *A);
static V b311(V *E);
static V w311(V *E, int n, const V *A);
static V b303(V *E, V b_2005);
static V w303(V *E, int n, const V *A);
static V b302(V B_2002, V L_2003, V T_2004);
static V w302(V *E, int n, const V *A);
static V b313(V *E, float k_2056);
static V w313(V *E, int n, const V *A);
static V b314(V *E, V k_2057, V fn_2058);
static V w314(V *E, int n, const V *A);
static bool b315(V v_2064);
static V w315(V *E, int n, const V *A);
static V b316(V *E);
static V w316(V *E, int n, const V *A);
static V b317(V *E);
static V w317(V *E, int n, const V *A);
static V b318(V *E);
static V w318(V *E, int n, const V *A);
static V b319(V *E);
static V w319(V *E, int n, const V *A);
static V b320(V *E);
static V w320(V *E, int n, const V *A);
static V b312(V B_2042);
static V w312(V *E, int n, const V *A);
static V b322(V *E, V part_2094, V fn_2095);
static V w322(V *E, int n, const V *A);
static bool b323(V *E, V m_2096);
static V w323(V *E, int n, const V *A);
static bool b324(V *E, V m_2097);
static V w324(V *E, int n, const V *A);
static bool b325(V *E, V m_2098);
static V w325(V *E, int n, const V *A);
static V b188(V *E, V s_1327, float i_1328);
static V w188(V *E, int n, const V *A);
static V b187(V B_1324, V front_1325);
static V w187(V *E, int n, const V *A);
static V b327(V b_2101);
static V w327(V *E, int n, const V *A);
static V b326(V *E);
static V w326(V *E, int n, const V *A);
static V b330(V *E, V s_2103);
static V w330(V *E, int n, const V *A);
static V b329(V b_2102);
static V w329(V *E, int n, const V *A);
static V b328(V *E);
static V w328(V *E, int n, const V *A);
static V b332(V *E, V b_2105);
static V w332(V *E, int n, const V *A);
static V b333(V *E, V b_2106);
static V w333(V *E, int n, const V *A);
static V b334(V *E, V b_2107);
static V w334(V *E, int n, const V *A);
static V b335(V *E, V b_2109);
static V w335(V *E, int n, const V *A);
static V b336(V *E, V b_2112);
static V w336(V *E, int n, const V *A);
static V b337(V *E, V b_2114);
static V w337(V *E, int n, const V *A);
static V b338(V *E, V b_2115);
static V w338(V *E, int n, const V *A);
static V b339(V b_2116);
static V w339(V *E, int n, const V *A);
static V b340(V b_2117);
static V w340(V *E, int n, const V *A);
static V b341(V *E, V b_2118);
static V w341(V *E, int n, const V *A);
static V b342(V *E, V b_2119);
static V w342(V *E, int n, const V *A);
static V b331(V *E);
static V w331(V *E, int n, const V *A);
static V b343(V b_2122);
static V w343(V *E, int n, const V *A);
static V b344(V b_2123);
static V w344(V *E, int n, const V *A);
static V b321(V ctx_2071, V B_2072, V cam_2073, V slide_2074);
static V w321(V *E, int n, const V *A);
static V b345(V B_2127, V view_2128, float R_2129, float cx_2130, V cy_2131, float follow_2132);
static V w345(V *E, int n, const V *A);
static V b138(V a_993, V b_994, V c_995, V d_996, float n_997);
static V w138(V *E, int n, const V *A);
static V b163(V *E, V a_1150);
static V w163(V *E, int n, const V *A);
static V b162(V p_2579);
static V w162(V *E, int n, const V *A);
static V b164(V a_1151);
static V w164(V *E, int n, const V *A);
static V b165(V a_1152);
static V w165(V *E, int n, const V *A);
static V b166(V a_1153);
static V w166(V *E, int n, const V *A);
static V b167(V a_1154);
static V w167(V *E, int n, const V *A);
static void s346(void);
static V b355(V *E, V B_2602, V dt_2603, V at_2604);
static V w355(V *E, int n, const V *A);
static V b354();
static V w354(V *E, int n, const V *A);
static V b356(V av_2607, V on_2608);
static V w356(V *E, int n, const V *A);
static float b349(float n_2596);
static V w349(V *E, int n, const V *A);
static V b352(V *E);
static V w352(V *E, int n, const V *A);
static V b351(V *E);
static V w351(V *E, int n, const V *A);
static V b350(V m_2597);
static V w350(V *E, int n, const V *A);
static V b353(V B_2598, V m_2599);
static V w353(V *E, int n, const V *A);
static int b357(V av_2615);
static V w357(V *E, int n, const V *A);
static V b361(V *E, V av_2631);
static V w361(V *E, int n, const V *A);
static V b362(V *E);
static V w362(V *E, int n, const V *A);
static bool b359(V m_2629);
static V w359(V *E, int n, const V *A);
static bool b360(V m_2630);
static V w360(V *E, int n, const V *A);
static V b363(V *E, V dt_2635);
static V w363(V *E, int n, const V *A);
static V b364(V *E, V g_2638, V y_2639, V k_2640);
static V w364(V *E, int n, const V *A);
static V b358(V opt_2619);
static V w358(V *E, int n, const V *A);
static void s365(void);
static V b377(V *E, V way_2736);
static V w377(V *E, int n, const V *A);
static V b378(V *E, V av_2738);
static V w378(V *E, int n, const V *A);
static V b379(V *E, V way_2739);
static V w379(V *E, int n, const V *A);
static V b380(V *E, V i_2741);
static V w380(V *E, int n, const V *A);
static V b382(V *E, V i_2744, V a_2745);
static V w382(V *E, int n, const V *A);
static bool b384(V p_2748);
static V w384(V *E, int n, const V *A);
static V b385(V *E);
static V w385(V *E, int n, const V *A);
static V b383(V *E);
static V w383(V *E, int n, const V *A);
static V b392(V *E);
static V w392(V *E, int n, const V *A);
static V b393(V *E, V p_2751);
static V w393(V *E, int n, const V *A);
static V b394(V *E, V p_2752);
static V w394(V *E, int n, const V *A);
static V b395(V *E);
static V w395(V *E, int n, const V *A);
static V b398(V *E);
static V w398(V *E, int n, const V *A);
static V b397(V *E, V p_2776);
static V w397(V *E, int n, const V *A);
static V b399(V *E, V k_2780);
static V w399(V *E, int n, const V *A);
static V b400(V *E, V t_2783, V x_2784, V y_2785, V px_2786, V weight_2787, V c_2788, V a_2789);
static V w400(V *E, int n, const V *A);
static V b402(V *E);
static V w402(V *E, int n, const V *A);
static V b403(V *E, V dt_2796);
static V w403(V *E, int n, const V *A);
static V b405(V *E, V n_2823);
static V w405(V *E, int n, const V *A);
static V b406(V *E, V l_2824);
static V w406(V *E, int n, const V *A);
static V b407(V s_2825, V v_2826);
static V w407(V *E, int n, const V *A);
static V b408(V *E, float v_2827, V i_2828);
static V w408(V *E, int n, const V *A);
static V b409(V *E, V l_2829, V i_2830);
static V w409(V *E, int n, const V *A);
static V b404(V *E, V ctx_2799);
static V w404(V *E, int n, const V *A);
static bool b369(V *E, V m_2732);
static V w369(V *E, int n, const V *A);
static V b368(V *E, V n_2731);
static V w368(V *E, int n, const V *A);
static V b370(V *E);
static V w370(V *E, int n, const V *A);
static V b371(V *E);
static V w371(V *E, int n, const V *A);
static bool b372(V *E);
static V w372(V *E, int n, const V *A);
static V b373(V *E);
static V w373(V *E, int n, const V *A);
static V b374(V *E, float i_2733);
static V w374(V *E, int n, const V *A);
static float b375(V *E, float i_2734);
static V w375(V *E, int n, const V *A);
static V b376(V *E, float i_2735);
static V w376(V *E, int n, const V *A);
static V b381(V *E, V m_2743);
static V w381(V *E, int n, const V *A);
static V b386(V *E, V p_2749);
static V w386(V *E, int n, const V *A);
static V b387(V *E);
static V w387(V *E, int n, const V *A);
static float b388(V *E);
static V w388(V *E, int n, const V *A);
static V b389(V *E);
static V w389(V *E, int n, const V *A);
static bool b390(V *E);
static V w390(V *E, int n, const V *A);
static V b391(V *E);
static V w391(V *E, int n, const V *A);
static V b396(V *E, V p_2774);
static V w396(V *E, int n, const V *A);
static V b401(V *E);
static V w401(V *E, int n, const V *A);
static V b410(V *E);
static V w410(V *E, int n, const V *A);
static V b411(V *E);
static V w411(V *E, int n, const V *A);
static V b412(V *E);
static V w412(V *E, int n, const V *A);
static V b413(V *E);
static V w413(V *E, int n, const V *A);
static V b414(V *E, V av_2845);
static V w414(V *E, int n, const V *A);
static bool b416(V *E, V s_2848);
static V w416(V *E, int n, const V *A);
static V b415(V *E, V id_2846, V a_2847);
static V w415(V *E, int n, const V *A);
static bool b418(V *E, V m_2850);
static V w418(V *E, int n, const V *A);
static V b417(V *E, V id_2849);
static V w417(V *E, int n, const V *A);
static V b419(V *E, V v_2851);
static V w419(V *E, int n, const V *A);
static V b420(V *E);
static V w420(V *E, int n, const V *A);
static V b367(V p_2852);
static V w367(V *E, int n, const V *A);
static void s421(void);
static V b424(V *E);
static V w424(V *E, int n, const V *A);
static V b425(V *E);
static V w425(V *E, int n, const V *A);
static V b426(V *E);
static V w426(V *E, int n, const V *A);
static V b427(V *E, float x_2912, float y_2913);
static V w427(V *E, int n, const V *A);
static V b429(V *E, V x_2917, float cx_2918, float cy_2919, float R_2920);
static V w429(V *E, int n, const V *A);
static V b431(V *E, V p_2923, V q_2924);
static V w431(V *E, int n, const V *A);
static V b432(V *E);
static V w432(V *E, int n, const V *A);
static V b430(V *E, V x_2921, V y_2922);
static V w430(V *E, int n, const V *A);
static bool b433(V *E, V dt_2925);
static V w433(V *E, int n, const V *A);
static V b434(V *E);
static V w434(V *E, int n, const V *A);
static V b428(V *E);
static V w428(V *E, int n, const V *A);
static bool b436(V *E, V dt_2928);
static V w436(V *E, int n, const V *A);
static V b437(V *E, V x_2929, float cx_2930, float cy_2931, float R_2932);
static V w437(V *E, int n, const V *A);
static V b438();
static V w438(V *E, int n, const V *A);
static V b435(V *E);
static V w435(V *E, int n, const V *A);
static bool b439(V *E);
static V w439(V *E, int n, const V *A);
static V b440(V *E);
static V w440(V *E, int n, const V *A);
static V b441(V *E);
static V w441(V *E, int n, const V *A);
static V b442(V *E);
static V w442(V *E, int n, const V *A);
static V b423(V api_2901);
static V w423(V *E, int n, const V *A);
static void s443(void);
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
/* from, avatar-moves.js:102 */
static float b55(V *E, float a_190, float b_191) {
return (a_190 + ((b_191 - a_190) * num(js_call(E[0], 0, nullptr))));
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:103 */
static V b56(V *E) {
V a_192 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_192;
V l_193 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_193;
V f_194 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_194;
return js_arr(Vs({ N(((cosf(num(a_192)) * num(l_193)) * ((float)(1) - (fabsf(num(f_194)) * 0.3f)))), N((sinf(num(a_192)) * num(l_193))), f_194 }), 3);
return UNDEF;
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E)); }
/* foot, avatar-moves.js:104 */
static V b58(V *E, V m_201) {
return ((eq(N((float)(num(E[0]))), m_201)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b47(V p_213) {
V o_161 = p_213; (void)o_161; return ({ V t_215 = ({ V t_216 = js_arr(nullptr, 0); js_push(t_216, js_objlit(nullptr, nullptr, 0)); js_push(t_216, STAND_132); js_push_all(t_216, o_161); t_216; }); V t_214 = idx(t_215, 0); for (int i_ = 1; i_ < t_215.o->n; i_++) js_assign(t_214, t_215.o->v[i_]); t_214; });
}
static V w47(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b47(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:104 */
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
/* put, avatar-moves.js:105 */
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
/* UPS, avatar-moves.js:118 */
static V b60() {
return b47(js_arr(Vs({ UP_139, js_objlit(KT[21], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w60(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b60()); }
/* dance, avatar-moves.js:100 */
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
/* a function, avatar-moves.js:69 */
static V b53(V p_258) {
V t_177 = idx(p_258, 0); (void)t_177; V o_178 = js_slice(p_258, 1); (void)o_178; return ({ V t_259 = js_arr(nullptr, 0); js_push(t_259, t_177); js_push_all(t_259, o_178); js_push(t_259, js_objlit(KT[66], Vs({ N(0.2f) }), 1)); t_259; });
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static bool b62(V *E, V m_212) {
return (eq(get(m_212, W[75], &C[139]), E[0]));
}
static V w62(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b62(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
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
(void)b49(S(W[497]), S(W[498]), S(W[440]), js_mcall(b51(N(0.42f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[121], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), js_objlit(KT[122], Vs({ N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.14f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.17f), N(0.5f), N(0.36f) }), 3), js_arr(Vs({ N(0.3f), N((-0.15f)), N(0.52f) }), 3), js_arr(Vs({ N(0.36f), N((-0.7f)), N((-0.38f)) }), 3), N(0.05f), js_arr(Vs({ N((-0.06f)), N(0.08f), N((float)(0)) }), 3), N(0.35f) }), 9) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[121], Vs({ N(0.95f), js_arr(Vs({ N(0.16f), N(0.28f), N(0.3f) }), 3), js_arr(Vs({ N(0.28f), N((-0.4f)), N(0.42f) }), 3), js_arr(Vs({ N(0.32f), N((-0.78f)), N((-0.26f)) }), 3) }), 4) }), 2) }), 3), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.84f), js_objlit(KT[121], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[499]), S(W[500]), S(W[440]), js_mcall(b51(N(0.4f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[123], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[124], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[123], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
RB_150 = js_objlit(KT[24], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b49(S(W[501]), S(W[228]), S(W[440]), js_mcall(b51(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_150, js_objlit(KT[125], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_150, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_150, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_150, js_objlit(KT[126], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_150, js_objlit(KT[126], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_150, js_objlit(KT[125], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
G1_151 = js_objlit(KT[127], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b49(S(W[502]), S(W[503]), S(W[440]), b51(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_151, js_objlit(KT[128], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_151, js_objlit(KT[129], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_151, js_objlit(KT[129], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_151, js_objlit(KT[128], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_151, js_objlit(KT[128], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_151, js_objlit(KT[129], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_151, js_objlit(KT[129], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_151, js_objlit(KT[128], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[130], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[131], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[132], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[66], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[504]), S(W[505]), S(W[440]), js_mcall(b51(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[59], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[121], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[59], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[133], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[59], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[506]), S(W[507]), S(W[440]), js_mcall(b51(N(0.5f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[134], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[135], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[134], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[508]), S(W[509]), S(W[440]), js_mcall(js_mcall(b51(N(0.27f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[136], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[136], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[136], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[81], M_map, 1, Vs({ js_fn(w53, nullptr, 0) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
CRAB_152 = js_objlit(KT[137], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_153 = js_objlit(KT[138], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b49(S(W[510]), S(W[511]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[59], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[139], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[59], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[140], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[141], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_152, js_objlit(KT[142], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_152, js_objlit(KT[142], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_152, js_objlit(KT[142], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_152, js_objlit(KT[142], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[143], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_153, js_objlit(KT[144], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_153, js_objlit(KT[145], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_153, js_objlit(KT[144], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_153, js_objlit(KT[146], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_153, js_objlit(KT[146], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[147], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[148], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[148], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[66], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_154 = js_objlit(KT[80], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b49(S(W[512]), S(W[513]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_138, js_objlit(KT[149], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_138, js_objlit(KT[150], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[151], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[152], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[153], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_138, js_objlit(KT[114], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_138, js_objlit(KT[149], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b49(S(W[514]), S(W[515]), S(W[489]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[154], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[155], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[156], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[157], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[158], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_260 = js_objlit(nullptr, nullptr, 0); js_put(t_260, W[433], N(0.42f)); js_put(t_260, W[430], N(0.2f)); js_put(t_260, W[419], N(0.82f)); js_put(t_260, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_260, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_260, GUARD_138); t_260; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_261 = js_objlit(nullptr, nullptr, 0); js_put(t_261, W[433], N(0.45f)); js_put(t_261, W[430], N(0.2f)); js_put(t_261, W[419], N(0.7f)); js_put(t_261, W[426], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_261, W[427], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_261, GUARD_138); t_261; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[154], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[154], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b49(S(W[516]), S(W[517]), S(W[489]), js_mcall(b51(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_148, FISTS_140 }), 3), js_arr(Vs({ N(0.2f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_148, js_objlit(KT[107], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_148, js_objlit(KT[108], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_148, FISTS_140 }), 3) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[518]), S(W[519]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_142, js_objlit(KT[159], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_139, js_objlit(KT[160], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[161], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[161], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[162], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_143, js_objlit(KT[163], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_262 = js_objlit(nullptr, nullptr, 0); js_put(t_262, W[432], N((float)(1))); js_put(t_262, W[433], N(0.45f)); js_assign(t_262, UP_139); js_put(t_262, W[429], N(0.5f)); t_262; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[163], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[163], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b49(S(W[520]), S(W[521]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[59], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[61], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[64], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[59], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[59], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[522]), S(W[523]), S(W[469]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_142 }), 2), js_arr(Vs({ N(0.42f), UP_139, js_objlit(KT[84], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_139, js_objlit(KT[164], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[165], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_263 = js_objlit(nullptr, nullptr, 0); js_put(t_263, W[419], N(0.04f)); js_put(t_263, W[426], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_263, W[427], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_263, UP_139); js_put(t_263, W[429], N(0.5f)); t_263; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_264 = js_objlit(nullptr, nullptr, 0); js_put(t_264, W[419], N(0.04f)); js_put(t_264, W[426], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_264, W[427], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_264, UP_139); js_put(t_264, W[429], N(0.5f)); t_264; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[166], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b49(S(W[524]), S(W[525]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[40], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[42], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[167], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[167], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5), js_objlit(KT[38], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b49(S(W[526]), S(W[527]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[168], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[169], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[170], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4), js_objlit(KT[38], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b49(S(W[528]), S(W[529]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_265 = js_objlit(nullptr, nullptr, 0); js_put(t_265, W[419], N(0.84f)); js_assign(t_265, W2_154); js_put(t_265, W[424], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_265, W[425], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_265; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[171], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[172], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_266 = js_objlit(nullptr, nullptr, 0); js_put(t_266, W[419], N(0.84f)); js_assign(t_266, W2_154); js_put(t_266, W[424], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_266, W[425], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_266, W[429], N(0.5f)); t_266; }) }), 2) }), 4), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[530]), S(W[157]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[173], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[174], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[173], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[174], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[175], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[173], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[531]), S(W[532]), S(W[449]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[155], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[176], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[177], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[178], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[179], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5), js_objlit(KT[55], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[237]), S(W[533]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_154, js_objlit(KT[180], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_154, js_objlit(KT[181], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_154, js_objlit(KT[180], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
GTR_155 = ({ V t_267 = js_objlit(nullptr, nullptr, 0); js_put(t_267, W[424], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_267, W2_154); js_put(t_267, W[427], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_267; });
(void)b49(S(W[534]), S(W[535]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_155, js_objlit(KT[182], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_155, js_objlit(KT[182], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_155, js_objlit(KT[183], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_155, js_objlit(KT[183], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_155, js_objlit(KT[184], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_155, js_objlit(KT[183], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_155, js_objlit(KT[182], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[536]), S(W[537]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[186], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[187], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[186], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[186], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[187], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[186], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
(void)b49(S(W[538]), S(W[539]), S(W[440]), js_mcall(b51(N(0.9f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[188], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[188], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[188], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3), UNDEF), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[188], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[29], Vs({ N((float)(1)) }), 1));
FLAT_156 = js_objlit(KT[189], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b49(S(W[540]), S(W[541]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_156, js_objlit(KT[190], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_156, js_objlit(KT[191], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_156, js_objlit(KT[192], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_156, js_objlit(KT[193], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_156, js_objlit(KT[190], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_156, js_objlit(KT[194], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_156, js_objlit(KT[192], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_156, js_objlit(KT[195], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_156, js_objlit(KT[190], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[196], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[73], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[73], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_157 = js_objlit(KT[197], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b49(S(W[542]), S(W[543]), S(W[440]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[83], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[198], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_157, js_objlit(KT[199], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_157, js_objlit(KT[199], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[200], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[44], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_268 = js_objlit(nullptr, nullptr, 0); js_put(t_268, W[430], N((float)(3))); js_put(t_268, W[424], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_268, W[425], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_268, W[421], N((-0.14f))); js_assign(t_268, W2_154); t_268; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_269 = js_objlit(nullptr, nullptr, 0); js_put(t_269, W[430], N((float)(3))); js_put(t_269, W[424], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_269, W[425], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_269, W[421], N((-0.14f))); js_assign(t_269, W2_154); t_269; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[66], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_158 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[549], js_objlit(KT[201], Vs({ STAND_132, M_134, js_fn(w61, nullptr, 0), dance_159, flip_135 }), 5), &C[140]);

}
/* mix, avatar-body.js:6 */
static float b67(float a_335, float b_336, float k_337) {
return (a_335 + ((b_336 - a_335) * k_337));
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b76(V av_354) {
V b_355 = get(av_354, W[73], &C[141]); (void)b_355;
V tall_356 = get(b_355, W[24], &C[142]); (void)tall_356;
bool woman_357 = eq(get(b_355, W[70], &C[143]), N((float)(1))); (void)woman_357;
float broad_358 = b67(0.72f, 1.34f, num(get(b_355, W[25], &C[144]))); (void)broad_358;
float leg_359 = ((float)(3) * b67(0.5f, 1.42f, num(tall_356))); (void)leg_359;
float torso_360 = ((float)(2) * b67(0.74f, 1.24f, num(tall_356))); (void)torso_360;
float head_361 = b67(1.08f, 1.5f, num(get(get(av_354, W[83], &C[145]), W[23], &C[146]))); (void)head_361;
return js_objlit(KT[202], Vs({ B(woman_357), N(broad_358), N(leg_359), N(torso_360), N(head_361), N(mx((2.62f * b67(0.72f, 1.26f, num(tall_356))), ((head_361 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_357) ? 0.68f : 0.84f) * broad_358)), N((((woman_357) ? 0.4f : 0.34f) * broad_358)), N(0.24f), ((woman_357) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_358), N(b67(0.86f, 1.16f, num(get(b_355, W[25], &C[147])))) }), 13);
return UNDEF;
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b70(V a_342, V b_343) {
return js_arr(Vs({ N((num(idx(a_342, 0)) - num(idx(b_343, 0)))), N((num(idx(a_342, 1)) - num(idx(b_343, 1)))), N((num(idx(a_342, 2)) - num(idx(b_343, 2)))) }), 3);
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b72(V a_346) {
return hyp(num(idx(a_346, 0)), num(idx(a_346, 1)), num(idx(a_346, 2)));
}
static V w72(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b72((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b73(V a_347, V or_348) {
if (or_348.t == T_UNDEF) or_348 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_349 = b72(a_347); (void)l_349;
return (((l_349 < 0.00001f)) ? or_348 : js_arr(Vs({ N((num(idx(a_347, 0)) / l_349)), N((num(idx(a_347, 1)) / l_349)), N((num(idx(a_347, 2)) / l_349)) }), 3));
return UNDEF;
}
static V w73(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b73((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b69(V a_339, V b_340, float k_341) {
return js_arr(Vs({ js_add(idx(a_339, 0), (num(idx(b_340, 0)) * k_341)), js_add(idx(a_339, 1), (num(idx(b_340, 1)) * k_341)), js_add(idx(a_339, 2), (num(idx(b_340, 2)) * k_341)) }), 3);
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b71(V a_344, V b_345) {
return (((num(idx(a_344, 0)) * num(idx(b_345, 0))) + (num(idx(a_344, 1)) * num(idx(b_345, 1)))) + (num(idx(a_344, 2)) * num(idx(b_345, 2))));
}
static V w71(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b71((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b74(V a_350, V b_351) {
return js_arr(Vs({ N(((num(idx(a_350, 1)) * num(idx(b_351, 2))) - (num(idx(a_350, 2)) * num(idx(b_351, 1))))), N(((num(idx(a_350, 2)) * num(idx(b_351, 0))) - (num(idx(a_350, 0)) * num(idx(b_351, 2))))), N(((num(idx(a_350, 0)) * num(idx(b_351, 1))) - (num(idx(a_350, 1)) * num(idx(b_351, 0))))) }), 3);
}
static V w74(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b74((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b78(V a_363, V t_364, float l_365, V pole_366) {
V v_367 = b70(t_364, a_363); (void)v_367;
float d_368 = b72(v_367); (void)d_368;
if (((d_368 > (1.995f * l_365)))) { v_367 = b73(v_367, UNDEF);
t_364 = b69(a_363, v_367, (1.995f * l_365));
d_368 = (1.995f * l_365); }
v_367 = b73(v_367, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_369 = b69(pole_366, v_367, (-b71(pole_366, v_367))); (void)p_369;
p_369 = b73(p_369, b73(b74(v_367, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b69(b69(a_363, v_367, (d_368 / (float)(2))), p_369, sqrtf(mx((float)(0), ((l_365 * l_365) - ((d_368 * d_368) / (float)(4)))))), t_364 }), 2);
return UNDEF;
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b66(float v_332, float a_333, float b_334) {
return (((v_332 < a_333)) ? a_333 : (((v_332 > b_334)) ? b_334 : v_332));
}
static V w66(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b66((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b80(V i_416, V D_417) {
return ((eq(i_416, HEAD_287)) ? N((num(get(D_417, W[237], &C[191])) * 1.02f)) : ((eq(i_416, HIP_285)) ? N(0.42f) : ((eq(i_416, CHEST_286)) ? N(0.5f) : (((eq(i_416, HL_292)) || (eq(i_416, HR_293))) ? N(0.24f) : (((eq(i_416, FL_298)) || (eq(i_416, FR_299))) ? get(D_417, W[556], &C[192]) : N((((eq(i_416, SL_288)) || (eq(i_416, SR_289))) ? 0.32f : 0.2f)))))));
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b79(V P_370, V D_371) {
V hip_372 = js_arr(Vs({ N((num(get(P_370, W[420], &C[148])) * num(get(D_371, W[551], &C[149])))), js_add((num(get(P_370, W[419], &C[150])) * num(get(D_371, W[551], &C[151]))), get(D_371, W[556], &C[152])), N((num(get(P_370, W[444], &C[153])) * num(get(D_371, W[551], &C[154])))) }), 3); (void)hip_372;
float cb_373 = cosf(num(get(P_370, W[421], &C[155]))); (void)cb_373;
float sb_374 = sinf(num(get(P_370, W[421], &C[156]))); (void)sb_374;
float cs_375 = cosf(num(get(P_370, W[70], &C[157]))); (void)cs_375;
float ss_376 = sinf(num(get(P_370, W[70], &C[158]))); (void)ss_376;
V up_377 = js_arr(Vs({ N(ss_376), N((cs_375 * cb_373)), N((cs_375 * sb_374)) }), 3); (void)up_377;
V r_378 = js_arr(Vs({ N(cosf(num(get(P_370, W[422], &C[159])))), N((float)(0)), N((-sinf(num(get(P_370, W[422], &C[160]))))) }), 3); (void)r_378;
r_378 = b73(b69(r_378, up_377, (-b71(r_378, up_377))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_379 = b74(r_378, up_377); (void)f_379;
V chest_380 = b69(hip_372, up_377, num(get(D_371, W[552], &C[161]))); (void)chest_380;
V q_381 = js_newarr(N((float)(16))); (void)q_381;
V t_678 = get(P_370, W[423], &C[162]); V nod_382 = idx(t_678, 0); (void)nod_382; V tilt_383 = idx(t_678, 1); (void)tilt_383; V turn_384 = idx(t_678, 2); (void)turn_384;
V hu_385 = ({ auto a_679 = b69(up_377, f_379, tanf(b66(num(nod_382), (-1.2f), 1.2f))); auto a_680 = r_378; auto a_681 = tanf(b66(num(tilt_383), (-1.2f), 1.2f)); b69(a_679, a_680, a_681); }); (void)hu_385;
hu_385 = b73(hu_385, UNDEF);
V hf_386 = b69(f_379, r_378, tanf(b66(num(turn_384), (-1.3f), 1.3f))); (void)hf_386;
hf_386 = b73(b69(hf_386, hu_385, (-b71(hf_386, hu_385))), f_379);
setidx(q_381, HIP_285, hip_372);
setidx(q_381, CHEST_286, chest_380);
setidx(q_381, HEAD_287, b69(chest_380, hu_385, num(js_add(get(D_371, W[107], &C[163]), get(D_371, W[237], &C[164])))));
setidx(q_381, NOSE_300, b69(idx(q_381, HEAD_287), hf_386, num(get(D_371, W[237], &C[165]))));
{ V l_682 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_682.t != T_OBJ || l_682.o->kind != K_ARR) js_bad("for of"); else for (int i_683 = 0; i_683 < l_682.o->n; i_683++) { V m_399 = l_682.o->v[i_683]; (void)m_399; { int s_400 = (tru(m_399) ? 1 : (-1)); (void)s_400;
V a_401 = (tru(m_399) ? get(P_370, W[425], &C[166]) : get(P_370, W[424], &C[167])); (void)a_401;
V g_402 = (tru(m_399) ? get(P_370, W[427], &C[168]) : get(P_370, W[426], &C[169])); (void)g_402;
V sh_403 = b69(b69(chest_380, up_377, (-0.24f)), r_378, ((float)(s_400) * num(get(D_371, W[554], &C[170])))); (void)sh_403;
V hj_404 = b69(hip_372, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_400) * num(get(D_371, W[555], &C[171])))); (void)hj_404;
V pole_405 = b69(b69(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_379, (-0.7f)), r_378, ((float)(s_400) * 0.7f)); (void)pole_405;
({ V t_685 = pole_405; auto t_686 = 1; auto t_687 = (num(idx(t_685, t_686)) - 0.25f); setidx(t_685, t_686, val(t_687)); (void)0; });
V t_688 = b78(sh_403, b69(b69(b69(sh_403, r_378, (((float)(s_400) * num(idx(a_401, 0))) * num(get(D_371, W[553], &C[172])))), up_377, (num(idx(a_401, 1)) * num(get(D_371, W[553], &C[173])))), f_379, (num(idx(a_401, 2)) * num(get(D_371, W[553], &C[174])))), (num(get(D_371, W[553], &C[175])) / (float)(2)), pole_405); V e_406 = idx(t_688, 0); (void)e_406; V h_407 = idx(t_688, 1); (void)h_407;
V t_689 = b78(hj_404, js_arr(Vs({ N(((float)(s_400) * ((num(idx(g_402, 0)) * num(get(D_371, W[551], &C[176]))) + (float)((((num(idx(g_402, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_402, 1)) * num(get(D_371, W[551], &C[177]))), get(D_371, W[556], &C[178])), N((num(idx(g_402, 2)) * num(get(D_371, W[551], &C[179])))) }), 3), (num(get(D_371, W[551], &C[180])) / (float)(2)), js_arr(Vs({ N(((float)(s_400) * num(js_add(0.22f, get(P_370, W[428], &C[181]))))), N((float)(0)), N((float)(1)) }), 3)); V k_408 = idx(t_689, 0); (void)k_408; V a2_409 = idx(t_689, 1); (void)a2_409;
setidx(q_381, js_add(SL_288, m_399), sh_403);
setidx(q_381, js_add(EL_290, m_399), e_406);
setidx(q_381, js_add(HL_292, m_399), h_407);
setidx(q_381, js_add(PL_294, m_399), hj_404);
setidx(q_381, js_add(KL_296, m_399), k_408);
setidx(q_381, js_add(FL_298, m_399), a2_409); } } }
V c_387 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_371, W[556], &C[182]), (num(get(D_371, W[551], &C[183])) * num(get(P_370, W[419], &C[184])))), (0.3f * num(get(D_371, W[552], &C[185])))), N((float)(0)) }), 3); (void)c_387;
float ap_388 = (num(get(P_370, W[445], &C[186])) * TAU_272); (void)ap_388;
float ao_389 = (num(get(P_370, W[432], &C[187])) * TAU_272); (void)ao_389;
float ay_390 = (num(get(P_370, W[430], &C[188])) * TAU_272); (void)ay_390;
float cp_391 = cosf(ap_388); (void)cp_391;
float sp_392 = sinf(ap_388); (void)sp_392;
float co_393 = cosf(ao_389); (void)co_393;
float so_394 = sinf(ao_389); (void)so_394;
float cy_395 = cosf(ay_390); (void)cy_395;
float sy_396 = sinf(ay_390); (void)sy_396;
float low_397 = 1000000000.f; (void)low_397;
float reach_398 = 1000000000.f; (void)reach_398;
{ int i_410 = 0; (void)i_410; for (; ((i_410 < 16)); i_410++) { V t_690 = idx(q_381, i_410); V x_411 = idx(t_690, 0); (void)x_411; V y_412 = idx(t_690, 1); (void)y_412; V z_413 = idx(t_690, 2); (void)z_413;
y_412 = val((num(y_412) - num(idx(c_387, 1))));
{ auto t_691 = ((num(y_412) * cp_391) - (num(z_413) * sp_392)); auto t_692 = ((num(y_412) * sp_392) + (num(z_413) * cp_391)); y_412 = val(t_691); z_413 = val(t_692); }
{ auto t_693 = ((num(x_411) * co_393) + (num(y_412) * so_394)); auto t_694 = (((-num(x_411)) * so_394) + (num(y_412) * co_393)); x_411 = val(t_693); y_412 = val(t_694); }
{ auto t_695 = ((num(x_411) * cy_395) + (num(z_413) * sy_396)); auto t_696 = (((-num(x_411)) * sy_396) + (num(z_413) * cy_395)); x_411 = val(t_695); z_413 = val(t_696); }
setidx(q_381, i_410, js_arr(Vs({ js_add(x_411, ((num(get(P_370, W[433], &C[189])) * num(get(D_371, W[551], &C[190]))) * 1.2f)), js_add(y_412, idx(c_387, 1)), z_413 }), 3));
if (((((eq(N((float)(i_410)), HL_292)) || (eq(N((float)(i_410)), HR_293))) || (eq(N((float)(i_410)), EL_290))) || (eq(N((float)(i_410)), ER_291)))) { reach_398 = mn(reach_398, (num(idx(idx(q_381, i_410), 1)) - num(b80(N((float)(i_410)), D_371)))); } else { if ((!eq(N((float)(i_410)), NOSE_300))) { low_397 = mn(low_397, (num(idx(idx(q_381, i_410), 1)) - num(b80(N((float)(i_410)), D_371)))); } } } }
low_397 = mn(low_397, b67(low_397, reach_398, num(get(P_370, W[436], &C[193]))));
{ V l_697 = js_arr(Vs({ EL_290, ER_291, HL_292, HR_293 }), 4); if (l_697.t != T_OBJ || l_697.o->kind != K_ARR) js_bad("for of"); else for (int i_698 = 0; i_698 < l_697.o->n; i_698++) { V i_414 = l_697.o->v[i_698]; (void)i_414; { setidx(idx(q_381, i_414), 1, val(mx(num(idx(idx(q_381, i_414), 1)), num(js_add(low_397, b80(i_414, D_371)))))); } } }
{ V l_700 = q_381; if (l_700.t != T_OBJ || l_700.o->kind != K_ARR) js_bad("for of"); else for (int i_701 = 0; i_701 < l_700.o->n; i_701++) { V v_415 = l_700.o->v[i_701]; (void)v_415; { ({ V t_703 = v_415; auto t_704 = 1; auto t_705 = (num(idx(t_703, t_704)) - low_397); setidx(t_703, t_704, val(t_705)); (void)0; }); } } }
return q_381;
return UNDEF;
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b83(V *E, V v_424, V i_425) {
return b67(num(idx(idx(E[0], E[1]), i_425)), num(v_424), num(E[2]));
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b82(V a_419, V b_420, V k_421) {
V o_422 = js_objlit(nullptr, nullptr, 0); (void)o_422;
{ V l_706 = js_keys(b_420); for (int i_707 = 0; i_707 < l_706.o->n; i_707++) { V n_423 = l_706.o->v[i_707]; (void)n_423; { setidx(o_422, n_423, ((eq(S(js_typeof(idx(b_420, n_423))), S(W[438]))) ? N(b67(num(idx(a_419, n_423)), num(idx(b_420, n_423)), num(k_421))) : ((({ V t_708 = idx(b_420, n_423); t_708.t == T_OBJ && t_708.o->kind == K_ARR; })) ? js_mcall(idx(b_420, n_423), W[81], M_map, 1, Vs({ js_fn(w83, Vs({ a_419, n_423, k_421 }), 3) })) : idx(b_420, n_423)))); } } }
return o_422;
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b68(float k_338) {
return ((k_338 * k_338) * ((float)(3) - ((float)(2) * k_338)));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b81(V q_418) {
return (num(js_add(idx(idx(q_418, HIP_285), 1), idx(idx(q_418, CHEST_286), 1))) / (float)(2));
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b84(V M_426, float t_427, V D_428, V carry_429) {
V K_430 = get(M_426, W[442], &C[194]); (void)K_430;
V end_431 = get(idx(K_430, (js_len(K_430) - (float)(1))), W[72], &C[195]); (void)end_431;
int i_432 = 0; (void)i_432;
while (((((float)(i_432) < (js_len(K_430) - (float)(2)))) && ((num(get(idx(K_430, (i_432 + 1)), W[72], &C[196])) <= t_427)))) { (void)i_432++; }
V a_433 = idx(K_430, i_432); (void)a_433;
V b_434 = ({ auto t_709 = idx(K_430, (i_432 + 1)); tru(t_709) ? t_709 : a_433; }); (void)b_434;
float k_435 = b66(((t_427 - num(get(a_433, W[72], &C[197]))) / mx(0.0001f, (num(get(b_434, W[72], &C[198])) - num(get(a_433, W[72], &C[199]))))), (float)(0), (float)(1)); (void)k_435;
V P_436 = b82(a_433, b_434, N((tru(get(a_433, W[435], &C[200])) ? k_435 : b68(k_435)))); (void)P_436;
if ((tru(carry_429) && (eq(get(M_426, W[75], &C[201]), S(W[447]))))) { set(P_436, W[425], js_arr(Vs({ js_add(idx(get(P_436, W[425], &C[202]), 0), 0.24f), js_add(idx(get(P_436, W[425], &C[203]), 1), 0.6f), js_add(idx(get(P_436, W[425], &C[204]), 2), 0.42f) }), 3), &C[205]);
if (((num(carry_429) > (float)(1)))) { set(P_436, W[425], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[206]);
set(P_436, W[424], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[207]); } }
V q_437 = b79(P_436, D_428); (void)q_437;
if (tru(get(a_433, W[434], &C[208]))) { int i0_438 = i_432; (void)i0_438;
int i1_439 = (i_432 + 1); (void)i1_439;
while ((((i0_438 > 0)) && tru(get(idx(K_430, (i0_438 - 1)), W[434], &C[209])))) { (void)i0_438--; }
while (((((float)(i1_439) < (js_len(K_430) - (float)(1)))) && tru(get(idx(K_430, i1_439), W[434], &C[210])))) { (void)i1_439++; }
V t0_440 = get(idx(K_430, i0_438), W[72], &C[211]); (void)t0_440;
V t1_441 = get(idx(K_430, i1_439), W[72], &C[212]); (void)t1_441;
float u_442 = ((t_427 - num(t0_440)) / (num(t1_441) - num(t0_440))); (void)u_442;
float y0_443 = b81(b79(idx(K_430, i0_438), D_428)); (void)y0_443;
float y1_444 = b81(b79(idx(K_430, i1_439), D_428)); (void)y1_444;
float y_445 = ((b67(y0_443, y1_444, u_442) + ((((float)(G_273) / (float)(2)) * (t_427 - num(t0_440))) * (num(t1_441) - t_427))) - b81(q_437)); (void)y_445;
{ V l_710 = q_437; if (l_710.t != T_OBJ || l_710.o->kind != K_ARR) js_bad("for of"); else for (int i_711 = 0; i_711 < l_710.o->n; i_711++) { V v_446 = l_710.o->v[i_711]; (void)v_446; { ({ V t_713 = v_446; auto t_714 = 1; auto t_715 = js_add(idx(t_713, t_714), y_445); setidx(t_713, t_714, t_715); (void)0; }); } } } }
return js_objlit(KT[203], Vs({ q_437, P_436, B((t_427 >= num(end_431))) }), 3);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b85(V D_447) {
return js_arr(Vs({ js_arr(Vs({ HIP_285, CHEST_286, get(D_447, W[552], &C[218]) }), 3), js_arr(Vs({ CHEST_286, HEAD_287, js_add(get(D_447, W[107], &C[219]), get(D_447, W[237], &C[220])) }), 3), js_arr(Vs({ HEAD_287, NOSE_300, get(D_447, W[237], &C[221]) }), 3), js_arr(Vs({ SL_288, SR_289, N(((float)(2) * num(get(D_447, W[554], &C[222])))) }), 3), js_arr(Vs({ CHEST_286, SL_288, N(hyp(0.24f, num(get(D_447, W[554], &C[223])))) }), 3), js_arr(Vs({ CHEST_286, SR_289, N(hyp(0.24f, num(get(D_447, W[554], &C[224])))) }), 3), js_arr(Vs({ PL_294, PR_295, N(((float)(2) * num(get(D_447, W[555], &C[225])))) }), 3), js_arr(Vs({ HIP_285, PL_294, get(D_447, W[555], &C[226]) }), 3), js_arr(Vs({ HIP_285, PR_295, get(D_447, W[555], &C[227]) }), 3), js_arr(Vs({ CHEST_286, PL_294, N(hyp(num(get(D_447, W[552], &C[228])), num(get(D_447, W[555], &C[229])))) }), 3), js_arr(Vs({ CHEST_286, PR_295, N(hyp(num(get(D_447, W[552], &C[230])), num(get(D_447, W[555], &C[231])))) }), 3), js_arr(Vs({ HIP_285, SL_288, N(hyp((num(get(D_447, W[552], &C[232])) - 0.24f), num(get(D_447, W[554], &C[233])))) }), 3), js_arr(Vs({ HIP_285, SR_289, N(hyp((num(get(D_447, W[552], &C[234])) - 0.24f), num(get(D_447, W[554], &C[235])))) }), 3), js_arr(Vs({ SL_288, EL_290, N((num(get(D_447, W[553], &C[236])) / (float)(2))) }), 3), js_arr(Vs({ SR_289, ER_291, N((num(get(D_447, W[553], &C[237])) / (float)(2))) }), 3), js_arr(Vs({ EL_290, HL_292, N((num(get(D_447, W[553], &C[238])) / (float)(2))) }), 3), js_arr(Vs({ ER_291, HR_293, N((num(get(D_447, W[553], &C[239])) / (float)(2))) }), 3), js_arr(Vs({ PL_294, KL_296, N((num(get(D_447, W[551], &C[240])) / (float)(2))) }), 3), js_arr(Vs({ PR_295, KR_297, N((num(get(D_447, W[551], &C[241])) / (float)(2))) }), 3), js_arr(Vs({ KL_296, FL_298, N((num(get(D_447, W[551], &C[242])) / (float)(2))) }), 3), js_arr(Vs({ KR_297, FR_299, N((num(get(D_447, W[551], &C[243])) / (float)(2))) }), 3), js_arr(Vs({ SL_288, HEAD_287, N(hyp(num(js_add(js_add(get(D_447, W[107], &C[244]), get(D_447, W[237], &C[245])), 0.24f)), num(get(D_447, W[554], &C[246])))) }), 3), js_arr(Vs({ SR_289, HEAD_287, N(hyp(num(js_add(js_add(get(D_447, W[107], &C[247]), get(D_447, W[237], &C[248])), 0.24f)), num(get(D_447, W[554], &C[249])))) }), 3), js_arr(Vs({ CHEST_286, NOSE_300, N(hyp(num(js_add(get(D_447, W[107], &C[250]), get(D_447, W[237], &C[251]))), num(get(D_447, W[237], &C[252])))) }), 3) }), 24);
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b86(V D_448) {
return js_arr(Vs({ js_arr(Vs({ HL_292, SL_288, N(0.5f) }), 3), js_arr(Vs({ HR_293, SR_289, N(0.5f) }), 3), js_arr(Vs({ FL_298, PL_294, N((num(get(D_448, W[551], &C[255])) * 0.8f)) }), 3), js_arr(Vs({ FR_299, PR_295, N((num(get(D_448, W[551], &C[256])) * 0.8f)) }), 3), js_arr(Vs({ KL_296, KR_297, N(0.3f) }), 3), js_arr(Vs({ HEAD_287, HIP_285, N(((num(get(D_448, W[552], &C[257])) * 0.9f) + (num(get(D_448, W[237], &C[258])) * 0.5f))) }), 3), js_arr(Vs({ KL_296, CHEST_286, N((num(get(D_448, W[552], &C[259])) * 1.1f)) }), 3), js_arr(Vs({ KR_297, CHEST_286, N((num(get(D_448, W[552], &C[260])) * 1.1f)) }), 3), js_arr(Vs({ HL_292, HEAD_287, js_add(get(D_448, W[237], &C[261]), 0.2f) }), 3), js_arr(Vs({ HR_293, HEAD_287, js_add(get(D_448, W[237], &C[262]), 0.2f) }), 3), js_arr(Vs({ NOSE_300, HIP_285, N((num(get(D_448, W[552], &C[263])) * 0.7f)) }), 3) }), 11);
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b88(V *E, V a_451) {
V D_452 = get(E[0], W[564], &C[213]); (void)D_452;
set(E[0], W[563], a_451, &C[214]);
set(E[0], W[564], b76(a_451), &C[215]);
if ((tru(get(E[0], W[560], &C[216])) && (!eq(js_json(D_452), js_json(get(E[0], W[564], &C[217])))))) { set(E[0], W[578], b85(get(E[0], W[564], &C[253])), &C[254]);
set(E[0], W[27], b86(get(E[0], W[564], &C[264])), &C[265]); }
(void)js_mcall(E[0], W[579], M_none, 0, nullptr);
return UNDEF;
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b90(V v_455) {
return ({ V t_716 = js_arr(nullptr, 0); js_push_all(t_716, v_455); t_716; });
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b89(V *E, V M_453, V then_454) {
set(E[0], W[568], (tru(get(E[0], W[560], &C[267])) ? js_mcall(get(E[0], W[560], &C[268]), W[81], M_map, 1, Vs({ js_fn(w90, nullptr, 0) })) : NUL_()), &C[269]);
set(E[0], W[569], val((tru(get(E[0], W[568], &C[270])) ? 0 : 1)), &C[271]);
set(E[0], W[42], M_453, &C[272]);
set(E[0], W[72], val(0), &C[273]);
set(E[0], W[574], ({ auto t_717 = then_454; tru(t_717) ? t_717 : NUL_(); }), &C[274]);
if ((tru(get(E[0], W[467], &C[275])) && !tru(get(E[0], W[567], &C[276])))) { set(E[0], W[472], ({ auto t_718 = get(E[0], W[472], &C[277]); tru(t_718) ? t_718 : N(0.001f); }), &C[278]); }
return UNDEF;
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b92(V *E, V s_459, V i_460) {
V o_461 = idx(E[0], i_460); (void)o_461;
V keep_462 = ({ auto t_719 = ({ auto t_720 = o_461; tru(t_720) ? B(eq(get(o_461, W[423], &C[286]), get(s_459, W[423], &C[287]))) : t_720; }); tru(t_719) ? B(eq(get(o_461, W[583], &C[288]), get(s_459, W[583], &C[289]))) : t_719; }); (void)keep_462;
return ({ V t_721 = js_objlit(nullptr, nullptr, 0); js_assign(t_721, s_459); js_put(t_721, W[445], (tru(keep_462) ? get(o_461, W[445], &C[290]) : NUL_())); js_put(t_721, W[584], (tru(keep_462) ? get(o_461, W[584], &C[291]) : NUL_())); t_721; });
return UNDEF;
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b93(V s_463) {
return !tru(get(s_463, W[445], &C[301]));
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:107 */
static V b106(V r_526, V u_527, V or_528) {
u_527 = b73(u_527, UNDEF);
r_526 = b73(b69(r_526, u_527, (-b71(r_526, u_527))), or_528);
return js_objlit(KT[207], Vs({ r_526, u_527, b74(r_526, u_527) }), 3);
return UNDEF;
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:106 */
static V b105(V q_521, V D_522) {
V fr_523 = js_fn(w106, nullptr, 0); (void)fr_523;
V hu_524 = b73(b70(idx(q_521, HEAD_287), idx(q_521, CHEST_286)), UNDEF); (void)hu_524;
V hf_525 = b73(({ auto a_725 = b70(idx(q_521, NOSE_300), idx(q_521, HEAD_287)); auto a_726 = hu_524; auto a_727 = (-b71(b70(idx(q_521, NOSE_300), idx(q_521, HEAD_287)), hu_524)); b69(a_725, a_726, a_727); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_525;
return js_objlit(KT[209], Vs({ js_objlit(KT[208], Vs({ b74(hu_524, hf_525), hu_524, hf_525, idx(q_521, HEAD_287) }), 4), ({ V t_728 = js_objlit(nullptr, nullptr, 0); js_assign(t_728, js_call(fr_523, 3, Vs({ b70(idx(q_521, SR_289), idx(q_521, SL_288)), b70(idx(q_521, CHEST_286), idx(q_521, HIP_285)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_728, W[71], idx(q_521, CHEST_286)); t_728; }), ({ V t_729 = js_objlit(nullptr, nullptr, 0); js_assign(t_729, js_call(fr_523, 3, Vs({ b70(idx(q_521, SR_289), idx(q_521, SL_288)), b70(idx(q_521, CHEST_286), idx(q_521, HIP_285)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_729, W[71], idx(q_521, HR_293)); t_729; }), ({ V t_730 = js_objlit(nullptr, nullptr, 0); js_assign(t_730, js_call(fr_523, 3, Vs({ b70(idx(q_521, PR_295), idx(q_521, PL_294)), b70(idx(q_521, CHEST_286), idx(q_521, HIP_285)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_730, W[71], idx(q_521, HIP_285)); t_730; }) }), 4);
return UNDEF;
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-body.js:115 */
static V b109(V a_535, V F_536, float x_537, float y_538, float z_539, float k_540) {
V c_541 = get(F_536, W[71], &C[315]); (void)c_541;
V r_542 = get(F_536, W[427], &C[316]); (void)r_542;
V u_543 = get(F_536, W[584], &C[317]); (void)u_543;
V f_544 = get(F_536, W[586], &C[318]); (void)f_544;
{ int j_545 = 0; (void)j_545; for (; ((j_545 < 3)); j_545++) { setidx(a_535, j_545, js_add(idx(c_541, j_545), ((((num(idx(r_542, j_545)) * x_537) + (num(idx(u_543, j_545)) * y_538)) + (num(idx(f_544, j_545)) * z_539)) * k_540))); } }
return a_535;
return UNDEF;
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN))); }
/* out, avatar-body.js:110 */
static V b107(V F_529, V v_530, float k_531) {
return js_arr(Vs({ js_add(idx(get(F_529, W[71], &C[324]), 0), ((((num(idx(get(F_529, W[427], &C[325]), 0)) * num(idx(v_530, 0))) + (num(idx(get(F_529, W[584], &C[326]), 0)) * num(idx(v_530, 1)))) + (num(idx(get(F_529, W[586], &C[327]), 0)) * num(idx(v_530, 2)))) * k_531)), js_add(idx(get(F_529, W[71], &C[328]), 1), ((((num(idx(get(F_529, W[427], &C[329]), 1)) * num(idx(v_530, 0))) + (num(idx(get(F_529, W[584], &C[330]), 1)) * num(idx(v_530, 1)))) + (num(idx(get(F_529, W[586], &C[331]), 1)) * num(idx(v_530, 2)))) * k_531)), js_add(idx(get(F_529, W[71], &C[332]), 2), ((((num(idx(get(F_529, W[427], &C[333]), 2)) * num(idx(v_530, 0))) + (num(idx(get(F_529, W[584], &C[334]), 2)) * num(idx(v_530, 1)))) + (num(idx(get(F_529, W[586], &C[335]), 2)) * num(idx(v_530, 2)))) * k_531)) }), 3);
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* copy, avatar-body.js:115 */
static V b110(V a_546, V b_547) {
{ int j_548 = 0; (void)j_548; for (; ((j_548 < 3)); j_548++) { setidx(a_546, j_548, idx(b_547, j_548)); } }
return UNDEF;
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* speeds, avatar-body.js:116 */
static V b111(V u_549, V a_550, V was_551, V most_552) {
{ int j_553 = 0; (void)j_553; for (; ((j_553 < 3)); j_553++) { setidx(u_549, j_553, val(b66(((num(idx(a_550, j_553)) - num(idx(was_551, j_553))) / DT_274), (-num(most_552)), num(most_552)))); } }
return UNDEF;
}
static V w111(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b111((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* balloon, avatar-body.js:117 */
static V b112(V s_554) {
V e_555 = idx(get(s_554, W[445], &C[344]), get(s_554, W[423], &C[345])); (void)e_555;
V u_556 = idx(get(s_554, W[584], &C[346]), get(s_554, W[423], &C[347])); (void)u_556;
float most_557 = (num(get(s_554, W[423], &C[348])) * num(get(s_554, W[590], &C[349]))); (void)most_557;
(void)b110(WAS_323, e_555);
({ V t_736 = u_556; auto t_737 = 1; auto t_738 = js_add(idx(t_736, t_737), (((float)(G_273) * num(get(s_554, W[436], &C[350]))) * DT_274)); setidx(t_736, t_737, t_738); (void)0; });
{ int j_560 = 0; (void)j_560; for (; ((j_560 < 3)); j_560++) { ({ V t_739 = u_556; auto t_740 = j_560; auto t_741 = (num(idx(t_739, t_740)) * ((float)(1) - (num(get(s_554, W[591], &C[351])) * DT_274))); setidx(t_739, t_740, val(t_741)); (void)0; });
({ V t_742 = e_555; auto t_743 = j_560; auto t_744 = js_add(idx(t_742, t_743), (num(idx(u_556, j_560)) * DT_274)); setidx(t_742, t_743, t_744); (void)0; }); } }
float l_558 = ({ auto t_745 = hyp((num(idx(e_555, 0)) - num(idx(ROOT_320, 0))), (num(idx(e_555, 1)) - num(idx(ROOT_320, 1))), (num(idx(e_555, 2)) - num(idx(ROOT_320, 2)))); tru(t_745) ? t_745 : 0.00001f; }); (void)l_558;
if (((l_558 > most_557))) { { int j_561 = 0; (void)j_561; for (; ((j_561 < 3)); j_561++) { setidx(e_555, j_561, js_add(idx(ROOT_320, j_561), (((num(idx(e_555, j_561)) - num(idx(ROOT_320, j_561))) / l_558) * most_557))); } } }
if (((num(idx(e_555, 1)) < (float)(1)))) { setidx(e_555, 1, val(1)); }
(void)b111(u_556, e_555, WAS_323, N((float)(14)));
float slack_559 = (mx((float)(0), (most_557 - l_558)) * 0.5f); (void)slack_559;
(void)b110(idx(get(s_554, W[445], &C[352]), 0), ROOT_320);
{ int i_562 = 1; (void)i_562; for (; (((float)(i_562) < num(get(s_554, W[423], &C[353])))); i_562++) { float k_563 = ((float)(i_562) / num(get(s_554, W[423], &C[354]))); (void)k_563;
V a_564 = idx(get(s_554, W[445], &C[355]), i_562); (void)a_564;
{ int j_565 = 0; (void)j_565; for (; ((j_565 < 3)); j_565++) { setidx(a_564, j_565, val(b67(num(idx(ROOT_320, j_565)), num(idx(e_555, j_565)), k_563))); } }
({ V t_746 = a_564; auto t_747 = 1; auto t_748 = (num(idx(t_746, t_747)) - ((((slack_559 * (float)(4)) * k_563) * ((float)(1) - k_563)) * 0.6f)); setidx(t_746, t_747, val(t_748)); (void)0; }); } }
return UNDEF;
}
static V w112(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b112((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:123 */
static V b114() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w114(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b114()); }
/* string, avatar-body.js:122 */
static V b113(V s_566, V f_567, V F_568, V D_569) {
V p_570 = get(s_566, W[445], &C[356]); (void)p_570;
V n_571 = get(s_566, W[423], &C[357]); (void)n_571;
V step_572 = get(s_566, W[590], &C[358]); (void)step_572;
float slow_573 = ((float)(1) - (num(get(s_566, W[591], &C[359])) * DT_274)); (void)slow_573;
V stiff_574 = ({ auto t_749 = get(s_566, W[592], &C[360]); tru(t_749) ? t_749 : N((float)(0)); }); (void)stiff_574;
int front_575 = (tru(get(s_566, W[474], &C[361])) ? 1 : 0); (void)front_575;
if (!tru(get(s_566, W[593], &C[362]))) { set(s_566, W[593], js_mcall(p_570, W[81], M_map, 1, Vs({ js_fn(w114, nullptr, 0) })), &C[363]); }
V old_576 = get(s_566, W[593], &C[364]); (void)old_576;
{ int i_589 = 0; (void)i_589; for (; (((float)(i_589) <= num(n_571))); i_589++) { (void)b110(idx(old_576, i_589), idx(p_570, i_589)); } }
(void)b110(idx(p_570, 0), ROOT_320);
if (tru(stiff_574)) { V w_590 = get(s_566, W[589], &C[365]); (void)w_590;
V c_591 = get(f_567, W[71], &C[366]); (void)c_591;
(void)b109(WAY_321, f_567, num(idx(w_590, 0)), num(idx(w_590, 1)), num(idx(w_590, 2)), (float)(1));
{ int j_592 = 0; (void)j_592; for (; ((j_592 < 3)); j_592++) { ({ V t_750 = WAY_321; auto t_751 = j_592; auto t_752 = (num(idx(t_750, t_751)) - num(idx(c_591, j_592))); setidx(t_750, t_751, val(t_752)); (void)0; }); } } }
{ int i_593 = 1; (void)i_593; for (; (((float)(i_593) <= num(n_571))); i_593++) { V a_594 = idx(p_570, i_593); (void)a_594;
V b_595 = idx(p_570, (i_593 - 1)); (void)b_595;
V u_596 = idx(get(s_566, W[584], &C[367]), i_593); (void)u_596;
({ V t_753 = u_596; auto t_754 = 1; auto t_755 = (num(idx(t_753, t_754)) - (((float)(G_273) * 0.8f) * DT_274)); setidx(t_753, t_754, val(t_755)); (void)0; });
{ int j_597 = 0; (void)j_597; for (; ((j_597 < 3)); j_597++) { ({ V t_756 = u_596; auto t_757 = j_597; auto t_758 = (num(idx(t_756, t_757)) * slow_573); setidx(t_756, t_757, val(t_758)); (void)0; });
({ V t_759 = a_594; auto t_760 = j_597; auto t_761 = js_add(idx(t_759, t_760), (num(idx(u_596, j_597)) * DT_274)); setidx(t_759, t_760, t_761); (void)0; }); } }
if (tru(stiff_574)) { V x_598 = idx(WAY_321, 0); (void)x_598;
V y_599 = idx(WAY_321, 1); (void)y_599;
V z_600 = idx(WAY_321, 2); (void)z_600;
if (((i_593 > 1))) { V c_602 = idx(p_570, (i_593 - 2)); (void)c_602;
x_598 = val(((num(idx(b_595, 0)) - num(idx(c_602, 0))) + (num(x_598) * 0.3f)));
y_599 = val(((num(idx(b_595, 1)) - num(idx(c_602, 1))) + (num(y_599) * 0.3f)));
z_600 = val(((num(idx(b_595, 2)) - num(idx(c_602, 2))) + (num(z_600) * 0.3f))); }
float l_601 = hyp(num(x_598), num(y_599), num(z_600)); (void)l_601;
if (((l_601 < 0.00001f))) { x_598 = val(0);
y_599 = val(1);
z_600 = val(0); } else { x_598 = val((num(x_598) / l_601));
y_599 = val((num(y_599) / l_601));
z_600 = val((num(z_600) / l_601)); }
({ V t_762 = a_594; auto t_763 = 0; auto t_764 = js_add(idx(t_762, t_763), ((num(js_add(idx(b_595, 0), (num(x_598) * num(step_572)))) - num(idx(a_594, 0))) * num(stiff_574))); setidx(t_762, t_763, t_764); (void)0; });
({ V t_765 = a_594; auto t_766 = 1; auto t_767 = js_add(idx(t_765, t_766), ((num(js_add(idx(b_595, 1), (num(y_599) * num(step_572)))) - num(idx(a_594, 1))) * num(stiff_574))); setidx(t_765, t_766, t_767); (void)0; });
({ V t_768 = a_594; auto t_769 = 2; auto t_770 = js_add(idx(t_768, t_769), ((num(js_add(idx(b_595, 2), (num(z_600) * num(step_572)))) - num(idx(a_594, 2))) * num(stiff_574))); setidx(t_768, t_769, t_770); (void)0; }); } } }
V hc_577 = get(get(F_568, W[237], &C[368]), W[71], &C[369]); (void)hc_577;
V cc_578 = get(get(F_568, W[333], &C[370]), W[71], &C[371]); (void)cc_578;
V cu_579 = get(get(F_568, W[333], &C[372]), W[584], &C[373]); (void)cu_579;
V cf_580 = get(get(F_568, W[333], &C[374]), W[586], &C[375]); (void)cf_580;
V cr_581 = get(get(F_568, W[333], &C[376]), W[427], &C[377]); (void)cr_581;
float hx_582 = (num(idx(hc_577, 0)) * (float)(1)); (void)hx_582;
float hy_583 = (num(idx(hc_577, 1)) * (float)(1)); (void)hy_583;
float hz_584 = (num(idx(hc_577, 2)) * (float)(1)); (void)hz_584;
float r_585 = (num(get(D_569, W[237], &C[378])) * (tru(front_575) ? 0.98f : 1.04f)); (void)r_585;
V wide_586 = js_add(get(D_569, W[554], &C[379]), 0.15f); (void)wide_586;
float deep0_587 = (0.55f * num(get(D_569, W[558], &C[380]))); (void)deep0_587;
float foot_588 = ((-num(get(D_569, W[552], &C[381]))) - 0.4f); (void)foot_588;
{ int m_603 = 2; (void)m_603; for (; tru(m_603--); ) { { int i_604 = 1; (void)i_604; for (; (((float)(i_604) <= num(n_571))); i_604++) { V a_605 = idx(p_570, i_604); (void)a_605;
V b_606 = idx(p_570, (i_604 - 1)); (void)b_606;
float bx_607 = (num(idx(b_606, 0)) * (float)(1)); (void)bx_607;
float by_608 = (num(idx(b_606, 1)) * (float)(1)); (void)by_608;
float bz_609 = (num(idx(b_606, 2)) * (float)(1)); (void)bz_609;
float x_610 = (num(idx(a_605, 0)) - bx_607); (void)x_610;
float y_611 = (num(idx(a_605, 1)) - by_608); (void)y_611;
float z_612 = (num(idx(a_605, 2)) - bz_609); (void)z_612;
float k_613 = (num(step_572) / ({ auto t_771 = hyp(x_610, y_611, z_612); tru(t_771) ? t_771 : 0.00001f; })); (void)k_613;
x_610 = (bx_607 + (x_610 * k_613));
y_611 = (by_608 + (y_611 * k_613));
z_612 = (bz_609 + (z_612 * k_613));
float dx_614 = (x_610 - hx_582); (void)dx_614;
float dy_615 = (y_611 - hy_583); (void)dy_615;
float dz_616 = (z_612 - hz_584); (void)dz_616;
float l_617 = hyp(dx_614, dy_615, dz_616); (void)l_617;
if (((l_617 < r_585))) { k_613 = (r_585 / ({ auto t_772 = l_617; tru(t_772) ? t_772 : 0.00001f; }));
x_610 = (hx_582 + (dx_614 * k_613));
y_611 = (hy_583 + (dy_615 * k_613));
z_612 = (hz_584 + (dz_616 * k_613)); }
float ex_618 = (x_610 - num(idx(cc_578, 0))); (void)ex_618;
float ey_619 = (y_611 - num(idx(cc_578, 1))); (void)ey_619;
float ez_620 = (z_612 - num(idx(cc_578, 2))); (void)ez_620;
float up_621 = (((ex_618 * num(idx(cu_579, 0))) + (ey_619 * num(idx(cu_579, 1)))) + (ez_620 * num(idx(cu_579, 2)))); (void)up_621;
if ((((up_621 < 0.1f)) && ((up_621 > foot_588)))) { float o_622 = (((ex_618 * num(idx(cf_580, 0))) + (ey_619 * num(idx(cf_580, 1)))) + (ez_620 * num(idx(cf_580, 2)))); (void)o_622;
float t_623 = ((((ex_618 * num(idx(cr_581, 0))) + (ey_619 * num(idx(cr_581, 1)))) + (ez_620 * num(idx(cr_581, 2)))) / num(wide_586)); (void)t_623;
float d_624 = (deep0_587 * sqrtf(mx((float)(0), ((float)(1) - (t_623 * t_623))))); (void)d_624;
float g_625 = (tru(front_575) ? mx((float)(0), (d_624 - o_622)) : mn((float)(0), ((-d_624) - o_622))); (void)g_625;
x_610 += (num(idx(cf_580, 0)) * g_625);
y_611 += (num(idx(cf_580, 1)) * g_625);
z_612 += (num(idx(cf_580, 2)) * g_625); }
setidx(a_605, 0, val(x_610));
setidx(a_605, 1, val((((y_611 < 0.08f)) ? 0.08f : y_611)));
setidx(a_605, 2, val(z_612)); } } } }
{ int i_626 = 1; (void)i_626; for (; (((float)(i_626) <= num(n_571))); i_626++) { (void)b111(idx(get(s_566, W[584], &C[382]), i_626), idx(p_570, i_626), idx(old_576, i_626), N((float)(40))); } }
return UNDEF;
}
static V w113(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b113((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* skirt, avatar-body.js:143 */
static V b115(V H_627, V f_628, V q_629) {
int N_630 = 8; (void)N_630;
V c_631 = get(f_628, W[71], &C[384]); (void)c_631;
float l_632 = hyp((num(get(H_627, W[594], &C[385])) - num(get(H_627, W[595], &C[386]))), num(js_add(get(H_627, W[37], &C[387]), get(H_627, W[596], &C[388])))); (void)l_632;
if (!tru(get(H_627, W[445], &C[389]))) { set(H_627, W[445], js_arr(nullptr, 0), &C[390]);
set(H_627, W[584], js_arr(nullptr, 0), &C[391]);
{ int i_633 = 0; (void)i_633; for (; ((i_633 < N_630)); i_633++) { float a_634 = (((float)(i_633) / (float)(N_630)) * TAU_272); (void)a_634;
(void)js_mcall(get(H_627, W[445], &C[392]), W[431], M_push, 1, Vs({ b109(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_628, (cosf(a_634) * num(get(H_627, W[594], &C[393]))), (-num(get(H_627, W[37], &C[394]))), (sinf(a_634) * num(get(H_627, W[594], &C[395]))), (float)(1)) }));
(void)js_mcall(get(H_627, W[584], &C[396]), W[431], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (!tru(get(H_627, W[597], &C[397]))) { set(H_627, W[597], js_arr(nullptr, 0), &C[398]);
{ int i_635 = 0; (void)i_635; for (; ((i_635 < N_630)); i_635++) { (void)js_mcall(get(H_627, W[597], &C[399]), W[431], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
{ int i_636 = 0; (void)i_636; for (; ((i_636 < N_630)); i_636++) { float ca_637 = cosf((((float)(i_636) / (float)(N_630)) * TAU_272)); (void)ca_637;
float sa_638 = sinf((((float)(i_636) / (float)(N_630)) * TAU_272)); (void)sa_638;
V w_639 = b109(idx(get(H_627, W[597], &C[400]), i_636), f_628, (ca_637 * num(get(H_627, W[595], &C[401]))), num(get(H_627, W[596], &C[402])), ((sa_638 * num(get(H_627, W[595], &C[403]))) * 0.8f), (float)(1)); (void)w_639;
V p_640 = idx(get(H_627, W[445], &C[404]), i_636); (void)p_640;
V u_641 = idx(get(H_627, W[584], &C[405]), i_636); (void)u_641;
(void)b109(IDEAL_322, f_628, (ca_637 * num(get(H_627, W[594], &C[406]))), (-num(get(H_627, W[37], &C[407]))), ((sa_638 * num(get(H_627, W[594], &C[408]))) * 0.85f), (float)(1));
(void)b110(WAS_323, p_640);
({ V t_773 = u_641; auto t_774 = 1; auto t_775 = (num(idx(t_773, t_774)) - (((float)(G_273) * 0.5f) * DT_274)); setidx(t_773, t_774, val(t_775)); (void)0; });
{ int j_644 = 0; (void)j_644; for (; ((j_644 < 3)); j_644++) { ({ V t_776 = u_641; auto t_777 = j_644; auto t_778 = js_add(idx(t_776, t_777), (((num(idx(IDEAL_322, j_644)) - num(idx(p_640, j_644))) * (float)(110)) * DT_274)); setidx(t_776, t_777, t_778); (void)0; });
({ V t_779 = u_641; auto t_780 = j_644; auto t_781 = (num(idx(t_779, t_780)) * ((float)(1) - ((float)(7) * DT_274))); setidx(t_779, t_780, val(t_781)); (void)0; });
({ V t_782 = p_640; auto t_783 = j_644; auto t_784 = js_add(idx(t_782, t_783), (num(idx(u_641, j_644)) * DT_274)); setidx(t_782, t_783, t_784); (void)0; }); } }
{ int m_645 = 0; (void)m_645; for (; ((m_645 < 4)); m_645++) { V a_646 = idx(q_629, (((m_645 < 2)) ? KL_296 : KR_297)); (void)a_646;
V b_647 = idx(q_629, (((m_645 < 2)) ? FL_298 : FR_299)); (void)b_647;
{ int j_652 = 0; (void)j_652; for (; ((j_652 < 3)); j_652++) { setidx(SPOT_324, j_652, val((tru((m_645 % 2)) ? (num(js_add(idx(a_646, j_652), idx(b_647, j_652))) / (float)(2)) : (num(idx(a_646, j_652)) * (float)(1))))); } }
float x_648 = (num(idx(p_640, 0)) - num(idx(SPOT_324, 0))); (void)x_648;
float y_649 = (num(idx(p_640, 1)) - num(idx(SPOT_324, 1))); (void)y_649;
float z_650 = (num(idx(p_640, 2)) - num(idx(SPOT_324, 2))); (void)z_650;
float d_651 = hyp(x_648, y_649, z_650); (void)d_651;
if (((d_651 < 0.5f))) { if (((d_651 < 0.00001f))) { setidx(p_640, 1, js_add(idx(SPOT_324, 1), 0.5f)); } else { setidx(p_640, 0, js_add(idx(SPOT_324, 0), ((x_648 / d_651) * 0.5f)));
setidx(p_640, 1, js_add(idx(SPOT_324, 1), ((y_649 / d_651) * 0.5f)));
setidx(p_640, 2, js_add(idx(SPOT_324, 2), ((z_650 / d_651) * 0.5f))); } } } }
float e_642 = ({ auto t_785 = hyp((num(idx(p_640, 0)) - num(idx(w_639, 0))), (num(idx(p_640, 1)) - num(idx(w_639, 1))), (num(idx(p_640, 2)) - num(idx(w_639, 2)))); tru(t_785) ? t_785 : 0.00001f; }); (void)e_642;
float k_643 = (b66(e_642, (l_632 * 0.8f), (l_632 * 1.02f)) / e_642); (void)k_643;
{ int j_653 = 0; (void)j_653; for (; ((j_653 < 3)); j_653++) { setidx(p_640, j_653, js_add(idx(w_639, j_653), ((num(idx(p_640, j_653)) - num(idx(w_639, j_653))) * k_643))); } }
if (((num(idx(p_640, 1)) < 0.1f))) { setidx(p_640, 1, val(0.1f)); }
(void)b111(u_641, p_640, WAS_323, N((float)(40))); } }
return UNDEF;
}
static V w115(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b115((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hangs, avatar-body.js:156 */
static V b116(V B_654, V G0_655) {
if ((!tru(js_len(get(B_654, W[570], &C[307]))) && !tru(get(B_654, W[571], &C[308])))) { return UNDEF; }
V F_656 = ({ auto t_731 = G0_655; tru(t_731) ? t_731 : b105(get(B_654, W[560], &C[309]), get(B_654, W[564], &C[310])); }); (void)F_656;
V D_657 = get(B_654, W[564], &C[311]); (void)D_657;
{ V l_732 = get(B_654, W[570], &C[312]); if (l_732.t != T_OBJ || l_732.o->kind != K_ARR) js_bad("for of"); else for (int i_733 = 0; i_733 < l_732.o->n; i_733++) { V s_658 = l_732.o->v[i_733]; (void)s_658; { V f_659 = idx(F_656, get(s_658, W[587], &C[313])); (void)f_659;
V v_660 = get(s_658, W[588], &C[314]); (void)v_660;
(void)b109(ROOT_320, f_659, num(idx(v_660, 0)), num(idx(v_660, 1)), num(idx(v_660, 2)), num(((eq(get(s_658, W[587], &C[319]), S(W[237]))) ? get(D_657, W[237], &C[320]) : N((float)(1)))));
if (!tru(get(s_658, W[445], &C[321]))) { V way_661 = ({ auto t_735 = get(s_658, W[589], &C[322]); tru(t_735) ? t_735 : (tru(get(s_658, W[436], &C[323])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_661;
V to_662 = (tru(way_661) ? b73(b70(b107(f_659, way_661, (float)(1)), get(f_659, W[71], &C[336])), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)); (void)to_662;
set(s_658, W[445], js_arr(nullptr, 0), &C[337]);
set(s_658, W[584], js_arr(nullptr, 0), &C[338]);
{ int i_663 = 0; (void)i_663; for (; (((float)(i_663) <= num(get(s_658, W[423], &C[339])))); i_663++) { (void)js_mcall(get(s_658, W[445], &C[340]), W[431], M_push, 1, Vs({ b69(ROOT_320, to_662, ((float)(i_663) * num(get(s_658, W[590], &C[341])))) }));
(void)js_mcall(get(s_658, W[584], &C[342]), W[431], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_658, W[436], &C[343]))) { (void)b112(s_658); } else { (void)b113(s_658, f_659, F_656, D_657); } } } }
if (tru(get(B_654, W[571], &C[383]))) { (void)b115(get(B_654, W[571], &C[409]), get(F_656, W[555], &C[410]), get(B_654, W[560], &C[411])); }
return UNDEF;
}
static V w116(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b116((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* settle, avatar-body.js:112 */
static V b108(V B_532) {
V F_533 = b105(get(B_532, W[560], &C[305]), get(B_532, W[564], &C[306])); (void)F_533;
{ int i_534 = 0; (void)i_534; for (; ((i_534 < 60)); i_534++) { (void)b116(B_532, F_533); } }
return UNDEF;
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b91(V *E) {
V H_456 = (tru(get(js_global("window"), W[399], &C[280])) ? js_mcall(get(js_global("window"), W[399], &C[281]), W[582], M_none, 2, Vs({ get(E[0], W[563], &C[282]), get(E[0], W[564], &C[283]) })) : js_objlit(KT[206], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_456;
V old_457 = get(E[0], W[570], &C[284]); (void)old_457;
set(E[0], W[570], js_mcall(get(H_456, W[570], &C[285]), W[81], M_map, 1, Vs({ js_fn(w92, Vs({ old_457 }), 1) })), &C[292]);
V h_458 = get(E[0], W[571], &C[293]); (void)h_458;
set(E[0], W[571], (tru(get(H_456, W[571], &C[294])) ? ({ V t_722 = js_objlit(nullptr, nullptr, 0); js_assign(t_722, get(H_456, W[571], &C[295])); js_put(t_722, W[445], ({ auto t_723 = h_458; tru(t_723) ? get(h_458, W[445], &C[296]) : t_723; })); js_put(t_722, W[584], ({ auto t_724 = h_458; tru(t_724) ? get(h_458, W[584], &C[297]) : t_724; })); t_722; }) : NUL_()), &C[298]);
if ((tru(get(E[0], W[560], &C[299])) && (tru(js_mcall(get(E[0], W[570], &C[300]), W[585], M_some, 1, Vs({ js_fn(w93, nullptr, 0) }))) || (tru(get(E[0], W[571], &C[302])) && !tru(get(get(E[0], W[571], &C[303]), W[445], &C[304])))))) { (void)b108(E[0]); }
return UNDEF;
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91(E)); }
/* a function, avatar-body.js:70 */
static V b94(V *E, V p_464) {
V best_465 = val(0); (void)best_465;
float d_466 = 1000000000.f; (void)d_466;
{ V l_786 = js_arr(Vs({ HIP_285, CHEST_286, HEAD_287, HL_292, HR_293, FL_298, FR_299 }), 7); if (l_786.t != T_OBJ || l_786.o->kind != K_ARR) js_bad("for of"); else for (int i_787 = 0; i_787 < l_786.o->n; i_787++) { V i_467 = l_786.o->v[i_787]; (void)i_467; { V v_468 = idx(get(E[0], W[560], &C[417]), i_467); (void)v_468;
float l_469 = hyp((num(idx(v_468, 0)) - num(idx(p_464, 0))), (num(idx(v_468, 1)) - num(idx(p_464, 1)))); (void)l_469;
if (((l_469 < d_466))) { d_466 = l_469;
best_465 = i_467; } } } }
set(E[0], W[567], js_objlit(KT[210], Vs({ best_465, js_arr(Vs({ idx(p_464, 0), N(mx(0.2f, num(idx(p_464, 1)))), idx(idx(get(E[0], W[560], &C[418]), best_465), 2) }), 3) }), 2), &C[419]);
set(E[0], W[467], val(1), &C[420]);
set(E[0], W[472], val(0), &C[421]);
return UNDEF;
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b95(V *E, V p_470) {
if (tru(get(E[0], W[567], &C[423]))) { setidx(get(get(E[0], W[567], &C[424]), W[445], &C[425]), 0, idx(p_470, 0));
setidx(get(get(E[0], W[567], &C[426]), W[445], &C[427]), 1, val(mx(0.2f, num(idx(p_470, 1))))); }
return UNDEF;
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b96(V *E) {
if (tru(get(E[0], W[567], &C[429]))) { set(E[0], W[567], NUL_(), &C[430]);
set(E[0], W[576], val(0), &C[431]); }
return UNDEF;
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E)); }
/* a function, avatar-body.js:85 */
static V b101(V *E, V v_496, V i_497) {
return js_arr(Vs({ N(b67(num(idx(idx(get(E[0], W[568], &C[496]), i_497), 0)), num(idx(v_496, 0)), num(E[1]))), N(b67(num(idx(idx(get(E[0], W[568], &C[497]), i_497), 1)), num(idx(v_496, 1)), num(E[1]))), N(b67(num(idx(idx(get(E[0], W[568], &C[498]), i_497), 2)), num(idx(v_496, 2)), num(E[1]))) }), 3);
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b102(V v_498) {
return ({ V t_804 = js_arr(nullptr, 0); js_push_all(t_804, v_498); t_804; });
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b103() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103()); }
/* a function, avatar-body.js:87 */
static V b104(V a_499) {
return ({ V t_806 = js_arr(nullptr, 0); js_push_all(t_806, a_499); t_806; });
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104((n > 0 ? A[0] : UNDEF))); }
/* pull, avatar-body.js:77 */
static V b99(V a_472, V b_473, float l_474, V both_475) {
float x_476 = (num(idx(b_473, 0)) - num(idx(a_472, 0))); (void)x_476;
float y_477 = (num(idx(b_473, 1)) - num(idx(a_472, 1))); (void)y_477;
float z_478 = (num(idx(b_473, 2)) - num(idx(a_472, 2))); (void)z_478;
float e_479 = ({ auto t_834 = hyp(x_476, y_477, z_478); tru(t_834) ? t_834 : 0.00001f; }); (void)e_479;
if ((!tru(both_475) && ((e_479 >= l_474)))) { return UNDEF; }
float f_480 = (((e_479 - l_474) / e_479) / (float)(2)); (void)f_480;
({ V t_835 = a_472; auto t_836 = 0; auto t_837 = js_add(idx(t_835, t_836), (x_476 * f_480)); setidx(t_835, t_836, t_837); (void)0; });
({ V t_838 = a_472; auto t_839 = 1; auto t_840 = js_add(idx(t_838, t_839), (y_477 * f_480)); setidx(t_838, t_839, t_840); (void)0; });
({ V t_841 = a_472; auto t_842 = 2; auto t_843 = js_add(idx(t_841, t_842), (z_478 * f_480)); setidx(t_841, t_842, t_843); (void)0; });
({ V t_844 = b_473; auto t_845 = 0; auto t_846 = (num(idx(t_844, t_845)) - (x_476 * f_480)); setidx(t_844, t_845, val(t_846)); (void)0; });
({ V t_847 = b_473; auto t_848 = 1; auto t_849 = (num(idx(t_847, t_848)) - (y_477 * f_480)); setidx(t_847, t_848, val(t_849)); (void)0; });
({ V t_850 = b_473; auto t_851 = 2; auto t_852 = (num(idx(t_850, t_851)) - (z_478 * f_480)); setidx(t_850, t_851, val(t_852)); (void)0; });
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* tick, avatar-body.js:80 */
static V b100(V B_481) {
V D_482 = get(B_481, W[564], &C[437]); (void)D_482;
V M_483 = get(B_481, W[42], &C[438]); (void)M_483;
({ V t_792 = B_481;  auto t_794 = js_add(get(t_792, W[72], &C[439]), (DT_274 * num(get(B_481, W[566], &C[440])))); set(t_792, W[72], t_794, &C[439]); (void)0; });
V t_484 = get(B_481, W[72], &C[441]); (void)t_484;
V end_485 = get(idx(get(M_483, W[442], &C[442]), (js_len(get(M_483, W[442], &C[443])) - (float)(1))), W[72], &C[444]); (void)end_485;
if ((tru(get(M_483, W[458], &C[445])) && ((num(t_484) > num(end_485))))) { t_484 = js_add(idx(get(M_483, W[458], &C[446]), 0), fmodf((num(t_484) - num(idx(get(M_483, W[458], &C[447]), 0))), (num(idx(get(M_483, W[458], &C[448]), 1)) - num(idx(get(M_483, W[458], &C[449]), 0))))); } else { if (tru(get(M_483, W[443], &C[450]))) { if (((num(t_484) > num(end_485)))) { set(B_481, W[72], val(({ auto t_795 = fmodf(num(t_484), num(end_485)); t_484 = val(t_795); t_795; })), &C[451]);
set(B_481, W[602], val(1), &C[452]); } } else { if (((num(t_484) > num(end_485)))) { if ((tru(get(M_483, W[467], &C[453])) && !tru(get(B_481, W[467], &C[454])))) { set(B_481, W[467], val(1), &C[455]);
set(B_481, W[576], val(0), &C[456]);
set(B_481, W[472], val(0), &C[457]); } else { if (!tru(get(B_481, W[467], &C[458]))) { V N_493 = get(B_481, W[574], &C[459]); (void)N_493;
if (tru(N_493)) { V n_494 = ((eq(S(js_typeof(N_493)), S(W[603]))) ? js_call(N_493, 0, nullptr) : N_493); (void)n_494;
set(B_481, W[568], NUL_(), &C[460]);
set(B_481, W[42], ({ auto t_796 = get(n_494, W[42], &C[461]); tru(t_796) ? t_796 : n_494; }), &C[462]);
set(B_481, W[574], (tru(get(n_494, W[42], &C[463])) ? get(n_494, W[604], &C[464]) : NUL_()), &C[465]);
set(B_481, W[72], val(({ auto t_797 = 0; t_484 = val(t_797); t_797; })), &C[466]);
set(B_481, W[569], val(1), &C[467]);
set(B_481, W[606], get(B_481, W[605], &C[468]), &C[469]);
set(B_481, W[569], val(0), &C[470]);
set(B_481, W[568], get(B_481, W[605], &C[471]), &C[472]); } else { t_484 = end_485; } } } } } }
V A_486 = b84(get(B_481, W[42], &C[473]), num(t_484), D_482, N((float)((tru(get(B_481, W[607], &C[474])) ? 2 : (tru(get(get(get(B_481, W[563], &C[475]), W[116], &C[476]), W[70], &C[477])) ? 1 : 0))))); (void)A_486;
V q_487 = get(A_486, W[560], &C[478]); (void)q_487;
({ V t_798 = get(B_481, W[83], &C[484]);  auto t_800 = js_add(get(t_798, W[446], &C[479]), ((num(get(get(A_486, W[561], &C[480]), W[446], &C[481])) - num(get(get(B_481, W[83], &C[482]), W[446], &C[483]))) * 0.12f)); set(t_798, W[446], t_800, &C[479]); (void)0; });
({ V t_801 = get(B_481, W[83], &C[490]);  auto t_803 = js_add(get(t_801, W[429], &C[485]), ((num(get(get(A_486, W[561], &C[486]), W[429], &C[487])) - num(get(get(B_481, W[83], &C[488]), W[429], &C[489]))) * 0.16f)); set(t_801, W[429], t_803, &C[485]); (void)0; });
if ((((num(get(B_481, W[569], &C[491])) < (float)(1))) && tru(get(B_481, W[568], &C[492])))) { set(B_481, W[569], val(mn((float)(1), num(js_add(get(B_481, W[569], &C[493]), (DT_274 / 0.28f))))), &C[494]);
float k_495 = b68(num(get(B_481, W[569], &C[495]))); (void)k_495;
q_487 = js_mcall(q_487, W[81], M_map, 1, Vs({ js_fn(w101, Vs({ B_481, val(k_495) }), 2) })); }
if (!tru(get(B_481, W[560], &C[499]))) { set(B_481, W[560], js_mcall(q_487, W[81], M_map, 1, Vs({ js_fn(w102, nullptr, 0) })), &C[500]);
set(B_481, W[565], js_mcall(q_487, W[81], M_map, 1, Vs({ js_fn(w103, nullptr, 0) })), &C[501]);
(void)b108(B_481); }
V goal_488 = ({ auto t_805 = get(B_481, W[605], &C[502]); tru(t_805) ? t_805 : q_487; }); (void)goal_488;
V p_489 = get(B_481, W[560], &C[503]); (void)p_489;
V v_490 = get(B_481, W[565], &C[504]); (void)v_490;
V old_491 = js_mcall(p_489, W[81], M_map, 1, Vs({ js_fn(w104, nullptr, 0) })); (void)old_491;
float m_492 = (float)(1); (void)m_492;
if (tru(get(B_481, W[467], &C[505]))) { m_492 = (float)(0);
if (!tru(get(B_481, W[567], &C[506]))) { ({ V t_807 = B_481;  auto t_809 = js_add(get(t_807, W[576], &C[507]), DT_274); set(t_807, W[576], t_809, &C[507]); (void)0; });
if ((((num(get(B_481, W[576], &C[508])) > 1.7f)) && !tru(get(B_481, W[472], &C[509])))) { set(B_481, W[472], val(0.001f), &C[510]); } }
if (tru(get(B_481, W[472], &C[511]))) { if (tru(get(get(B_481, W[42], &C[512]), W[467], &C[513]))) { set(B_481, W[42], js_mcall(get(js_global("window"), W[549], &C[514]), W[546], M_none, 1, Vs({ S(W[447]) })), &C[515]);
set(B_481, W[72], val(0), &C[516]); }
({ V t_810 = B_481;  auto t_812 = js_add(get(t_810, W[472], &C[517]), (DT_274 / 1.1f)); set(t_810, W[472], t_812, &C[517]); (void)0; });
m_492 = b68(b66(num(get(B_481, W[472], &C[518])), (float)(0), (float)(1)));
m_492 *= m_492;
if (((num(get(B_481, W[472], &C[519])) >= (float)(1)))) { set(B_481, W[467], val(0), &C[520]);
set(B_481, W[472], val(0), &C[521]);
m_492 = (float)(1); }
({ V t_813 = get(B_481, W[83], &C[523]);  auto t_815 = (num(get(t_813, W[446], &C[522])) * 0.97f); set(t_813, W[446], val(t_815), &C[522]); (void)0; }); } else { ({ V t_816 = get(B_481, W[83], &C[528]);  auto t_818 = js_add(get(t_816, W[446], &C[524]), (((float)((tru(get(B_481, W[567], &C[525])) ? 0 : 1)) - num(get(get(B_481, W[83], &C[526]), W[446], &C[527]))) * 0.05f)); set(t_816, W[446], t_818, &C[524]); (void)0; }); }
if (tru(get(B_481, W[567], &C[529]))) { ({ V t_819 = get(B_481, W[83], &C[533]);  auto t_821 = js_add(get(t_819, W[429], &C[530]), ((0.7f - num(get(get(B_481, W[83], &C[531]), W[429], &C[532]))) * 0.1f)); set(t_819, W[429], t_821, &C[530]); (void)0; }); } }
{ int i_500 = 0; (void)i_500; for (; ((i_500 < 16)); i_500++) { float k_501 = (num(idx(FIRM_311, i_500)) * m_492); (void)k_501;
float c_502 = ((((float)(2) * 0.62f) * sqrtf(k_501)) + (((float)(1) - m_492) * 0.6f)); (void)c_502;
{ int j_503 = 0; (void)j_503; for (; ((j_503 < 3)); j_503++) { float gv_504 = (tru(get(B_481, W[605], &C[534])) ? b66(((num(idx(idx(q_487, i_500), j_503)) - num(idx(idx(goal_488, i_500), j_503))) / DT_274), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_504;
({ V t_822 = idx(v_490, i_500); auto t_823 = j_503; auto t_824 = js_add(idx(t_822, t_823), (((((num(idx(idx(q_487, i_500), j_503)) - num(idx(idx(p_489, i_500), j_503))) * k_501) + ((((gv_504 * 0.85f) * m_492) - num(idx(idx(v_490, i_500), j_503))) * c_502)) - ((((float)(j_503) == (float)(1))) ? ((float)(G_273) * ((float)(1) - m_492)) : (float)(0))) * DT_274)); setidx(t_822, t_823, t_824); (void)0; });
({ V t_825 = idx(p_489, i_500); auto t_826 = j_503; auto t_827 = js_add(idx(t_825, t_826), (num(idx(idx(v_490, i_500), j_503)) * DT_274)); setidx(t_825, t_826, t_827); (void)0; }); } } } }
if (tru(get(B_481, W[567], &C[535]))) { V h_505 = get(B_481, W[567], &C[536]); (void)h_505;
V a_506 = idx(p_489, get(h_505, W[598], &C[537])); (void)a_506;
{ int j_507 = 0; (void)j_507; for (; ((j_507 < 3)); j_507++) { ({ V t_828 = a_506; auto t_829 = j_507; auto t_830 = js_add(idx(t_828, t_829), ((num(idx(get(h_505, W[445], &C[538]), j_507)) - num(idx(a_506, j_507))) * 0.35f)); setidx(t_828, t_829, t_830); (void)0; }); } } }
{ int n_508 = (tru(get(B_481, W[467], &C[539])) ? 8 : 3); (void)n_508; for (; tru(n_508--); ) { { V l_831 = get(B_481, W[578], &C[540]); if (l_831.t != T_OBJ || l_831.o->kind != K_ARR) js_bad("for of"); else for (int i_832 = 0; i_832 < l_831.o->n; i_832++) { V t_833 = l_831.o->v[i_832]; V a_509 = idx(t_833, 0); (void)a_509; V b_510 = idx(t_833, 1); (void)b_510; V l_511 = idx(t_833, 2); (void)l_511; { (void)b99(idx(p_489, a_509), idx(p_489, b_510), num(l_511), N((float)(1))); } } }
if (tru(get(B_481, W[467], &C[541]))) { { V l_853 = get(B_481, W[27], &C[542]); if (l_853.t != T_OBJ || l_853.o->kind != K_ARR) js_bad("for of"); else for (int i_854 = 0; i_854 < l_853.o->n; i_854++) { V t_855 = l_853.o->v[i_854]; V a_512 = idx(t_855, 0); (void)a_512; V b_513 = idx(t_855, 1); (void)b_513; V l_514 = idx(t_855, 2); (void)l_514; { (void)b99(idx(p_489, a_512), idx(p_489, b_513), num(l_514), N((float)(0))); } } } }
{ int i_515 = 0; (void)i_515; for (; ((i_515 < 15)); i_515++) { float r_516 = (num(b80(N((float)(i_515)), D_482)) * (tru(get(B_481, W[467], &C[543])) ? (float)(1) : 0.96f)); (void)r_516;
if (((num(idx(idx(p_489, i_515), 1)) < r_516))) { setidx(idx(p_489, i_515), 1, val(r_516)); } } }
if (tru(get(B_481, W[467], &C[544]))) { { int i_517 = 0; (void)i_517; for (; ((i_517 < 16)); i_517++) { setidx(idx(p_489, i_517), 0, val(b66(num(idx(idx(p_489, i_517), 0)), (-3.4f), 3.4f)));
setidx(idx(p_489, i_517), 2, val(b66(num(idx(idx(p_489, i_517), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_518 = 0; (void)i_518; for (; ((i_518 < 16)); i_518++) { bool down_519 = (num(idx(idx(p_489, i_518), 1)) <= (num(b80(N((float)(i_518)), D_482)) * 1.01f)); (void)down_519;
{ int j_520 = 0; (void)j_520; for (; ((j_520 < 3)); j_520++) { setidx(idx(v_490, i_518), j_520, val((((num(idx(idx(p_489, i_518), j_520)) - num(idx(idx(old_491, i_518), j_520))) / DT_274) * (((tru(get(B_481, W[467], &C[545])) && (down_519)) && (((float)(j_520) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_481, W[605], q_487, &C[546]);
(void)b116(B_481, UNDEF);
return UNDEF;
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b97(V *E, V dt_471) {
set(E[0], W[572], val(mn(0.05f, num(js_add(get(E[0], W[572], &C[433]), dt_471)))), &C[434]);
while (((num(get(E[0], W[572], &C[435])) >= DT_274))) { ({ V t_789 = E[0];  auto t_791 = (num(get(t_789, W[572], &C[436])) - DT_274); set(t_789, W[572], val(t_791), &C[436]); (void)0; });
(void)b100(E[0]); }
return UNDEF;
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b98(V *E) {
return b105(get(E[0], W[560], &C[548]), get(E[0], W[564], &C[549]));
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E)); }
/* make, avatar-body.js:64 */
static V b87(V av_449) {
V B_450 = js_objlit(KT[205], Vs({ av_449, b76(av_449), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[204], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)), NUL_() }), 21); (void)B_450;
set(B_450, W[580], js_fn(w88, Vs({ B_450 }), 1), &C[266]);
set(B_450, W[581], js_fn(w89, Vs({ B_450 }), 1), &C[279]);
set(B_450, W[579], js_fn(w91, Vs({ B_450 }), 1), &C[412]);
set(B_450, W[578], b85(get(B_450, W[564], &C[413])), &C[414]);
set(B_450, W[27], b86(get(B_450, W[564], &C[415])), &C[416]);
set(B_450, W[599], js_fn(w94, Vs({ B_450 }), 1), &C[422]);
set(B_450, W[600], js_fn(w95, Vs({ B_450 }), 1), &C[428]);
set(B_450, W[601], js_fn(w96, Vs({ B_450 }), 1), &C[432]);
set(B_450, W[590], js_fn(w97, Vs({ B_450 }), 1), &C[547]);
set(B_450, W[608], js_fn(w98, Vs({ B_450 }), 1), &C[550]);
(void)js_mcall(B_450, W[579], M_none, 0, nullptr);
return B_450;
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:166 */
static V b118(V *E) {
V F_670 = b105(get(E[0], W[560], &C[559]), get(E[0], W[564], &C[560])); (void)F_670;
(void)b116(E[1], F_670);
(void)b116(E[1], F_670);
return UNDEF;
}
static V w118(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b118(E)); }
/* a function, avatar-body.js:166 */
static V b119(V *E) {
return b105(get(E[0], W[560], &C[562]), get(E[0], W[564], &C[563]));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119(E)); }
/* twin, avatar-body.js:166 */
static V b117(V B_664, V av_665) {
V T_666 = ({ V t_856 = js_objlit(nullptr, nullptr, 0); js_assign(t_856, B_664); js_put(t_856, W[563], av_665); js_put(t_856, W[564], ({ V t_857 = js_objlit(nullptr, nullptr, 0); js_assign(t_857, get(B_664, W[564], &C[551])); t_857; })); js_put(t_856, W[570], js_arr(nullptr, 0)); js_put(t_856, W[571], NUL_()); t_856; }); (void)T_666;
V H_667 = js_mcall(get(js_global("window"), W[399], &C[552]), W[582], M_none, 2, Vs({ av_665, b76(av_665) })); (void)H_667;
set(T_666, W[570], get(H_667, W[570], &C[553]), &C[554]);
set(T_666, W[571], get(H_667, W[571], &C[555]), &C[556]);
V F0_668 = b105(get(B_664, W[560], &C[557]), get(B_664, W[564], &C[558])); (void)F0_668;
{ int i_669 = 0; (void)i_669; for (; ((i_669 < 50)); i_669++) { (void)b116(T_666, F0_668); } }
set(T_666, W[590], js_fn(w118, Vs({ B_664, T_666 }), 2), &C[561]);
set(T_666, W[608], js_fn(w119, Vs({ B_664 }), 1), &C[564]);
return T_666;
return UNDEF;
}
static V w117(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b117((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:167 */
static V b121() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121()); }
/* still, avatar-body.js:167 */
static V b120(V av_671, V move_672, float t_673, V show_674) {
if (move_672.t == T_UNDEF) move_672 = S(W[447]); if (show_674.t == T_UNDEF) show_674 = B(false); V B_675 = b87(av_671); (void)B_675;
set(B_675, W[42], js_mcall(get(js_global("window"), W[549], &C[565]), W[546], M_none, 1, Vs({ move_672 })), &C[566]);
set(B_675, W[560], get(b84(get(B_675, W[42], &C[567]), t_673, get(B_675, W[564], &C[568]), N((float)((tru(show_674) ? 2 : (tru(get(get(av_671, W[116], &C[569]), W[70], &C[570])) ? 1 : 0))))), W[560], &C[571]), &C[572]);
set(B_675, W[565], js_mcall(get(B_675, W[560], &C[573]), W[81], M_map, 1, Vs({ js_fn(w121, nullptr, 0) })), &C[574]);
V F_676 = b105(get(B_675, W[560], &C[575]), get(B_675, W[564], &C[576])); (void)F_676;
{ int i_677 = 0; (void)i_677; for (; ((i_677 < 90)); i_677++) { (void)b116(B_675, F_676); } }
return B_675;
return UNDEF;
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b75(V a_352, V b_353) {
return js_arr(Vs({ N((num(js_add(idx(a_352, 0), idx(b_353, 0))) / (float)(2))), N((num(js_add(idx(a_352, 1), idx(b_353, 1))) / (float)(2))), N((num(js_add(idx(a_352, 2), idx(b_353, 2))) / (float)(2))) }), 3);
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b77(V D_362) {
return js_add(js_add(js_add(js_add(get(D_362, W[556], &C[577]), get(D_362, W[551], &C[578])), get(D_362, W[552], &C[579])), get(D_362, W[107], &C[580])), ((float)(2) * num(get(D_362, W[237], &C[581]))));
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s122(void) {
sizes_301 = js_fn(w76, nullptr, 0); bend_303 = js_fn(w78, nullptr, 0); place_304 = js_fn(w79, nullptr, 0); between_307 = js_fn(w82, nullptr, 0); at_308 = js_fn(w84, nullptr, 0); make_312 = js_fn(w87, nullptr, 0); pull_313 = js_fn(w99, nullptr, 0); tick_314 = js_fn(w100, nullptr, 0); frames_315 = js_fn(w105, nullptr, 0); speeds_325 = js_fn(w111, nullptr, 0); balloon_326 = js_fn(w112, nullptr, 0); string_327 = js_fn(w113, nullptr, 0); skirt_328 = js_fn(w115, nullptr, 0); hangs_329 = js_fn(w116, nullptr, 0); twin_330 = js_fn(w117, nullptr, 0); still_331 = js_fn(w120, nullptr, 0); 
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
V t_858 = js_mcall(js_newarr(N((float)(16))), W[442], M_keys, 0, nullptr); HIP_285 = idx(t_858, 0); CHEST_286 = idx(t_858, 1); HEAD_287 = idx(t_858, 2); SL_288 = idx(t_858, 3); SR_289 = idx(t_858, 4); EL_290 = idx(t_858, 5); ER_291 = idx(t_858, 6); HL_292 = idx(t_858, 7); HR_293 = idx(t_858, 8); PL_294 = idx(t_858, 9); PR_295 = idx(t_858, 10); KL_296 = idx(t_858, 11); KR_297 = idx(t_858, 12); FL_298 = idx(t_858, 13); FR_299 = idx(t_858, 14); NOSE_300 = idx(t_858, 15);

total_302 = js_fn(w77, nullptr, 0);


rest_305 = js_fn(w80, nullptr, 0);
heart_306 = js_fn(w81, nullptr, 0);


BONES_309 = js_fn(w85, nullptr, 0);
APART_310 = js_fn(w86, nullptr, 0);
FIRM_311 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);




out_316 = js_fn(w107, nullptr, 0);
settle_317 = js_fn(w108, nullptr, 0);
put_318 = js_fn(w109, nullptr, 0);
copy_319 = js_fn(w110, nullptr, 0);
ROOT_320 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAY_321 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
IDEAL_322 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAS_323 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
SPOT_324 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);







set(js_global("window"), W[641], js_objlit(KT[212], Vs({ make_312, twin_330, still_331, place_304, at_308, sizes_301, total_302, frames_315, out_316, add_278, sub_279, dot_280, unit_282, len_281, mid_284, mix_276, cl_275, soft_277, cross_283, js_objlit(KT[211], Vs({ HIP_285, CHEST_286, HEAD_287, SL_288, SR_289, EL_290, ER_291, HL_292, HR_293, PL_294, PR_295, KL_296, KR_297, FL_298, FR_299, NOSE_300 }), 16) }), 20), &C[582]);

}
/* line, avatar-draw.js:12 */
static V b134(V p_974, V w_975, V c_976, V close_977) {
if (((js_len(p_974) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ idx(idx(p_974, 0), 0), idx(idx(p_974, 0), 1) }));
if (((js_len(p_974) == (float)(1)))) { (void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ js_add(idx(idx(p_974, 0), 0), 0.01f), idx(idx(p_974, 0), 1) })); }
{ int i_978 = 1; (void)i_978; for (; (((float)(i_978) < js_len(p_974))); i_978++) { (void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ idx(idx(p_974, i_978), 0), idx(idx(p_974, i_978), 1) })); } }
if (tru(close_977)) { (void)js_mcall(g_883, W[645], M_closePath, 0, nullptr); }
set(g_883, W[646], w_975, &C[583]);
set(g_883, W[647], c_976, &C[584]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr);
return UNDEF;
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b135(V p_979, V c_980, V round_981) {
if (round_981.t == T_UNDEF) round_981 = N((float)(0)); if (((js_len(p_979) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ idx(idx(p_979, 0), 0), idx(idx(p_979, 0), 1) }));
{ int i_982 = 1; (void)i_982; for (; (((float)(i_982) < js_len(p_979))); i_982++) { (void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ idx(idx(p_979, i_982), 0), idx(idx(p_979, i_982), 1) })); } }
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], c_980, &C[585]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
if (tru(round_981)) { set(g_883, W[646], round_981, &C[586]);
set(g_883, W[647], c_980, &C[587]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b136(V x_983, V y_984, V r_985, V c_986) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ x_983, y_984, N(mx((float)(0), num(r_985))), N((float)(0)), N(TAU_871) }));
set(g_883, W[649], c_986, &C[588]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b137(V x_987, V y_988, V a_989, V b_990, V turn_991, V c_992) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[652], M_ellipse, 7, Vs({ x_987, y_988, N(mx((float)(0), num(a_989))), N(mx((float)(0), num(b_990))), turn_991, N((float)(0)), N(TAU_871) }));
set(g_883, W[649], c_992, &C[589]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b145(V *E, V v_1053) {
return js_arr(Vs({ N(((num(idx(v_1053, 0)) * num(E[0])) - (num(idx(v_1053, 1)) * num(E[1])))), N(((num(idx(v_1053, 0)) * num(E[1])) + (num(idx(v_1053, 1)) * num(E[0])))), idx(v_1053, 2) }), 3);
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b133(V p_973) {
return js_arr(Vs({ js_add(ox_885, (num(idx(p_973, 0)) * num(S_884))), N((num(oy_886) - ((num(idx(p_973, 1)) - (num(idx(p_973, 2)) * 0.16f)) * num(S_884)))) }), 2);
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b146(V *E, float x_1054, float y_1055) {
x_1054 *= (num(E[0]) * (((y_1055 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_1055) * y_1055) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_1055)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_1055 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_1054 * num(E[4])) + (y_1055 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_1054) * num(E[5])) + (y_1055 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b147(V *E, float x_1056, float y_1057, float z_1058) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_1056) + (num(idx(E[1], 0)) * y_1057)) + (num(idx(E[2], 0)) * z_1058))), N((((num(idx(E[0], 1)) * x_1056) + (num(idx(E[1], 1)) * y_1057)) + (num(idx(E[2], 1)) * z_1058))), N((((num(idx(E[0], 2)) * x_1056) + (num(idx(E[1], 2)) * y_1057)) + (num(idx(E[2], 2)) * z_1058))) }), 3);
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b148(V *E, V x_1059, V y_1060, V z_1061) {
V q_1062 = js_call(E[0], 3, Vs({ x_1059, y_1060, z_1061 })); (void)q_1062;
V o_1063 = js_call(E[1], 2, Vs({ idx(q_1062, 0), idx(q_1062, 1) })); (void)o_1063;
(void)js_mcall(o_1063, W[431], M_push, 1, Vs({ idx(q_1062, 2) }));
return o_1063;
return UNDEF;
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b144(V B_1032) {
V F_1033 = get(js_mcall(B_1032, W[608], M_none, 0, nullptr), W[237], &C[590]); (void)F_1033;
float up_1034 = hyp(num(idx(get(F_1033, W[584], &C[591]), 0)), num(idx(get(F_1033, W[584], &C[592]), 1))); (void)up_1034;
int s_1035 = ((((num(idx(get(F_1033, W[586], &C[593]), 2)) < (float)(0))) && ((up_1034 < 0.35f))) ? (-1) : 1); (void)s_1035;
float a_1036 = (((up_1034 > 0.35f)) ? atan2f(num(idx(get(F_1033, W[584], &C[594]), 0)), num(idx(get(F_1033, W[584], &C[595]), 1))) : atan2f(((-num(idx(get(F_1033, W[427], &C[596]), 1))) * (float)(s_1035)), (num(idx(get(F_1033, W[427], &C[597]), 0)) * (float)(s_1035)))); (void)a_1036;
float ca_1037 = cosf(a_1036); (void)ca_1037;
float sa_1038 = sinf(a_1036); (void)sa_1038;
V turn_1039 = js_fn(w145, Vs({ val(ca_1037), val(sa_1038) }), 2); (void)turn_1039;
V r_1040 = js_call(turn_1039, 1, Vs({ get(F_1033, W[427], &C[598]) })); (void)r_1040;
V u_1041 = js_call(turn_1039, 1, Vs({ get(F_1033, W[584], &C[599]) })); (void)u_1041;
V f_1042 = js_call(turn_1039, 1, Vs({ get(F_1033, W[586], &C[600]) })); (void)f_1042;
V c_1043 = b133(get(F_1033, W[71], &C[601])); (void)c_1043;
float K_1044 = (num(S_884) * num(get(get(B_1032, W[564], &C[602]), W[237], &C[603]))); (void)K_1044;
V t_2145 = idx(TALL_882, js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1032, W[563], &C[604]), S(W[83]) }))); V W_1045 = idx(t_2145, 0); (void)W_1045; V T_1046 = idx(t_2145, 1); (void)T_1046; V J_1047 = idx(t_2145, 2); (void)J_1047;
V wide_1048 = js_call(mix_868, 3, Vs({ N((float)(1)), W_1045, N(fabsf(num(idx(r_1040, 0)))) })); (void)wide_1048;
V tall_1049 = js_call(mix_868, 3, Vs({ N((float)(1)), T_1046, N(mx((float)(0), num(idx(u_1041, 1)))) })); (void)tall_1049;
V put_1050 = js_fn(w146, Vs({ wide_1048, J_1047, tall_1049, c_1043, val(ca_1037), val(sa_1038), val(K_1044) }), 7); (void)put_1050;
V see_1051 = js_fn(w147, Vs({ r_1040, u_1041, f_1042 }), 3); (void)see_1051;
V pt_1052 = js_fn(w148, Vs({ see_1051, put_1050 }), 2); (void)pt_1052;
return js_objlit(KT[213], Vs({ N(a_1036), r_1040, u_1041, f_1042, c_1043, N(K_1044), put_1050, see_1051, pt_1052, wide_1048, get(B_1032, W[564], &C[605]), B((num(idx(f_1042, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b149(V H_1064, V x_1065, V y_1066, float size_1067, V fn_1068, V z_1069) {
V w_1070 = ((eq(z_1069, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_1065)) * num(x_1065))) - ((0.36f * num(y_1066)) * num(y_1066))))) : z_1069); (void)w_1070;
V n_1071 = idx(js_mcall(H_1064, W[656], M_none, 3, Vs({ N((num(x_1065) * 0.85f)), N((num(y_1066) * 0.5f)), N(0.75f) })), 2); (void)n_1071;
if (((num(n_1071) < 0.1f))) { return UNDEF; }
V c_1072 = js_mcall(H_1064, W[657], M_none, 3, Vs({ x_1065, y_1066, w_1070 })); (void)c_1072;
V sx_1073 = js_call(cl_869, 3, Vs({ N((num(idx(get(H_1064, W[427], &C[606]), 0)) - ((0.45f * num(x_1065)) * num(idx(get(H_1064, W[586], &C[607]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1073;
V sy_1074 = js_call(cl_869, 3, Vs({ idx(get(H_1064, W[584], &C[608]), 1), N(0.25f), N((float)(1)) })); (void)sy_1074;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(c_1072, 0), idx(c_1072, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ get(H_1064, W[653], &C[609]) }));
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N(((num(sx_1073) * size_1067) * num(get(H_1064, W[654], &C[610])))), N(((num(sy_1074) * size_1067) * num(get(H_1064, W[654], &C[611])))) }));
(void)js_call(fn_1068, 0, nullptr);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b151(V *E, V q_1099) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ N((num(idx(q_1099, 0)) * 1.01f)), N((num(idx(q_1099, 1)) * 1.01f)) }));
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b152(V q_1101) {
float l_1102 = ({ auto t_2146 = hyp(num(idx(q_1101, 0)), num(idx(q_1101, 1))); tru(t_2146) ? t_2146 : (float)(1); }); (void)l_1102;
return js_arr(Vs({ N((num(idx(q_1101, 0)) / l_1102)), N((num(idx(q_1101, 1)) / l_1102)) }), 2);
return UNDEF;
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b153(V *E, float a_1103) {
a_1103 -= num(E[0]);
while (((a_1103 > PI_870))) { a_1103 -= TAU_871; }
while (((a_1103 <= (-PI_870)))) { a_1103 += TAU_871; }
return a_1103;
return 0;
}
static V w153(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b153(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b154(V *E, V q_1104) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ N((num(idx(q_1104, 0)) * 1.01f)), N((num(idx(q_1104, 1)) * 1.01f)) }));
}
static V w154(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b154(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b150(V H_1075, V height_1076, float fat_1077, V c_1078, V under_1079) {
int N_1080 = 48; (void)N_1080;
V p_1081 = js_arr(nullptr, 0); (void)p_1081;
int hid_1082 = 0; (void)hid_1082;
{ int i_1094 = 0; (void)i_1094; for (; ((i_1094 < N_1080)); i_1094++) { float a_1095 = (((float)(i_1094) / (float)(N_1080)) * TAU_871); (void)a_1095;
V y_1096 = js_call(height_1076, 1, Vs({ N((((a_1095 > PI_870)) ? (a_1095 - TAU_871) : a_1095)) })); (void)y_1096;
float k_1097 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1096) * num(y_1096))))); (void)k_1097;
V q_1098 = js_mcall(H_1075, W[656], M_none, 3, Vs({ N((sinf(a_1095) * k_1097)), y_1096, N((cosf(a_1095) * k_1097)) })); (void)q_1098;
if (((fabsf(num(y_1096)) > 0.985f))) { setidx(q_1098, 2, val((-1))); }
(void)js_mcall(p_1081, W[431], M_push, 1, Vs({ q_1098 }));
if (((fabsf(num(idx(q_1098, 2))) < 1e-9f))) { setidx(q_1098, 2, val(0)); }
if (((num(idx(q_1098, 2)) < (float)(0)))) { (void)hid_1082++; } } }
if ((((float)(hid_1082) == (float)(N_1080)))) { return UNDEF; }
if (!tru(hid_1082)) { return b135(js_mcall(p_1081, W[81], M_map, 1, Vs({ js_fn(w151, Vs({ H_1075 }), 1) })), c_1078, UNDEF); }
int i0_1083 = 0; (void)i0_1083;
while (!(((num(idx(idx(p_1081, (((i0_1083 + N_1080) - 1) % N_1080)), 2)) < (float)(0))) && ((num(idx(idx(p_1081, i0_1083), 2)) >= (float)(0))))) { (void)i0_1083++; }
V seen_1084 = js_arr(nullptr, 0); (void)seen_1084;
{ int i_1100 = 0; (void)i_1100; for (; (((i_1100 < N_1080)) && ((num(idx(idx(p_1081, ((i0_1083 + i_1100) % N_1080)), 2)) >= (float)(0)))); i_1100++) { (void)js_mcall(seen_1084, W[431], M_push, 1, Vs({ idx(p_1081, ((i0_1083 + i_1100) % N_1080)) })); } }
V rim_1085 = js_fn(w152, nullptr, 0); (void)rim_1085;
V A_1086 = js_call(rim_1085, 1, Vs({ idx(seen_1084, 0) })); (void)A_1086;
V Z_1087 = js_call(rim_1085, 1, Vs({ idx(seen_1084, (js_len(seen_1084) - (float)(1))) })); (void)Z_1087;
float way_1088 = (tru(under_1079) ? ((-PI_870) / (float)(2)) : (PI_870 / (float)(2))); (void)way_1088;
V a0_1089 = val(atan2f(num(idx(Z_1087, 1)), num(idx(Z_1087, 0)))); (void)a0_1089;
V a1_1090 = val(atan2f(num(idx(A_1086, 1)), num(idx(A_1086, 0)))); (void)a1_1090;
V norm_1091 = js_fn(w153, Vs({ val(way_1088) }), 1); (void)norm_1091;
a0_1089 = js_call(norm_1091, 1, Vs({ a0_1089 }));
a1_1090 = js_call(norm_1091, 1, Vs({ a1_1090 }));
V o_1092 = js_mcall(seen_1084, W[81], M_map, 1, Vs({ js_fn(w154, Vs({ H_1075 }), 1) })); (void)o_1092;
int n_1093 = 26; (void)n_1093;
{ int i_1105 = 0; (void)i_1105; for (; ((i_1105 <= n_1093)); i_1105++) { float t_1106 = ((float)(i_1105) / (float)(n_1093)); (void)t_1106;
V a_1107 = js_add(js_call(mix_868, 3, Vs({ a0_1089, a1_1090, N(t_1106) })), way_1088); (void)a_1107;
float k_1108 = (1.01f + ((fat_1077 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1106)), ((float)(5) * ((float)(1) - t_1106))))); (void)k_1108;
(void)js_mcall(o_1092, W[431], M_push, 1, Vs({ js_mcall(H_1075, W[655], M_none, 2, Vs({ N((cosf(num(a_1107)) * k_1108)), N((sinf(num(a_1107)) * k_1108)) })) })); } }
(void)b135(o_1092, c_1078, UNDEF);
return UNDEF;
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b156(V *E, V p_2147) {
V y_1115 = idx(p_2147, 0); (void)y_1115; V r_1116 = idx(p_2147, 1); (void)r_1116; return js_objlit(KT[214], Vs({ N((float)(0)), N((num(idx(get(E[0], W[584], &C[612]), 1)) * num(y_1115))), r_1116, N((num(r_1116) * fabsf(num(idx(get(E[0], W[584], &C[613]), 2))))) }), 4);
}
static V w156(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b156(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b157(V __1117, V i_1118) {
return i_1118;
}
static V w157(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b157((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b158(V *E, V e_1119) {
V o_1120 = js_arr(nullptr, 0); (void)o_1120;
{ int i_1121 = 0; (void)i_1121; for (; ((i_1121 < 24)); i_1121++) { float a_1122 = (((float)(i_1121) / (float)(24)) * TAU_871); (void)a_1122;
(void)js_mcall(o_1120, W[431], M_push, 1, Vs({ js_mcall(E[0], W[655], M_none, 2, Vs({ js_add(get(e_1119, W[420], &C[615]), (cosf(a_1122) * num(get(e_1119, W[653], &C[616])))), N((mx((-0.4f), num(get(e_1119, W[430], &C[617]))) + (sinf(a_1122) * num(get(e_1119, W[421], &C[618]))))) })) })); } }
return o_1120;
return UNDEF;
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b155(V H_1109, V list_1110, V c_1111) {
V E_1112 = js_mcall(list_1110, W[81], M_map, 1, Vs({ js_fn(w156, Vs({ H_1109 }), 1) })); (void)E_1112;
V order_1113 = js_mcall(E_1112, W[81], M_map, 1, Vs({ js_fn(w157, nullptr, 0) })); (void)order_1113;
if (((num(idx(get(H_1109, W[584], &C[614]), 2)) < (float)(0)))) { (void)js_mcall(order_1113, W[664], M_reverse, 0, nullptr); }
V el_1114 = js_fn(w158, Vs({ H_1109 }), 1); (void)el_1114;
{ int j_1123 = 0; (void)j_1123; for (; (((float)(j_1123) < js_len(order_1113))); j_1123++) { V e_1124 = idx(E_1112, idx(order_1113, j_1123)); (void)e_1124;
(void)b135(js_call(el_1114, 1, Vs({ e_1124 })), c_1111, N((float)(1)));
if (tru(j_1123)) { V d_1125 = idx(E_1112, idx(order_1113, (j_1123 - 1))); (void)d_1125;
(void)b135(js_arr(Vs({ js_mcall(H_1109, W[655], M_none, 2, Vs({ N((-num(get(d_1125, W[653], &C[619])))), get(d_1125, W[430], &C[620]) })), js_mcall(H_1109, W[655], M_none, 2, Vs({ get(d_1125, W[653], &C[621]), get(d_1125, W[430], &C[622]) })), js_mcall(H_1109, W[655], M_none, 2, Vs({ get(e_1124, W[653], &C[623]), get(e_1124, W[430], &C[624]) })), js_mcall(H_1109, W[655], M_none, 2, Vs({ N((-num(get(e_1124, W[653], &C[625])))), get(e_1124, W[430], &C[626]) })) }), 4), c_1111, N((float)(1))); } } }
return UNDEF;
}
static V w155(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b155((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b168(float v_1155) {
return (((v_1155 < 0.5f)) ? js_call(mix_868, 3, Vs({ N(0.45f), N((float)(1)), N((v_1155 * (float)(2))) })) : js_call(mix_868, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1155 * (float)(2)) - (float)(1))) })));
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b169(float v_1156) {
return (((v_1156 < 0.5f)) ? js_call(mix_868, 3, Vs({ N(0.6f), N((float)(1)), N((v_1156 * (float)(2))) })) : js_call(mix_868, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1156 * (float)(2)) - (float)(1))) })));
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b171(V *E, V at_1170, V n_1171, float step_1172, float w_1173, V more_1174) {
return js_mcall(E[0], W[431], M_push, 1, Vs({ ({ V t_2148 = js_objlit(nullptr, nullptr, 0); js_put(t_2148, W[587], S(W[237])); js_put(t_2148, W[588], at_1170); js_put(t_2148, W[423], n_1171); js_put(t_2148, W[590], N((step_1172 * num(E[1])))); js_put(t_2148, W[591], N(2.4f)); js_put(t_2148, W[422], N((w_1173 * num(E[1])))); js_put(t_2148, W[405], S(W[85])); js_assign(t_2148, more_1174); t_2148; }) }));
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b172(V a_1175, V y_1176, float r_1177) {
if (y_1176.t == T_UNDEF) y_1176 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1175)) * r_1177)), y_1176, N((cosf(num(a_1175)) * r_1177)) }), 3);
}
static V w172(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b172((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b170(V av_1157, V D_1158) {
V strings_1159 = js_arr(nullptr, 0); (void)strings_1159;
V h_1160 = idx(HAIR_905, js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[85]) }))); (void)h_1160;
V L_1161 = b168(num(get(get(av_1157, W[85], &C[627]), W[26], &C[628]))); (void)L_1161;
V W_1162 = b169(num(get(get(av_1157, W[85], &C[629]), W[23], &C[630]))); (void)W_1162;
V T_1163 = get(D_1158, W[237], &C[631]); (void)T_1163;
V lock_1164 = js_fn(w171, Vs({ strings_1159, T_1163 }), 2); (void)lock_1164;
V around_1165 = js_fn(w172, nullptr, 0); (void)around_1165;
if ((eq(get(h_1160, W[665], &C[632]), S(W[666])))) { { int i_1178 = 0; (void)i_1178; for (; ((i_1178 < 9)); i_1178++) { V a_1179 = js_call(mix_868, 3, Vs({ N(1.25f), N((TAU_871 - 1.25f)), N(((float)(i_1178) / (float)(8))) })); (void)a_1179;
(void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 2, Vs({ a_1179, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1161))), N((0.52f * num(W_1162))), js_objlit(KT[215], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1179)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1179)) * 0.25f)) }), 3), S(W[667]) }), 3) })); } } }
if ((eq(get(h_1160, W[665], &C[633]), S(W[669])))) { { int i_1180 = 0; (void)i_1180; for (; ((i_1180 < 9)); i_1180++) { V a_1181 = js_call(mix_868, 3, Vs({ N(1.3f), N((TAU_871 - 1.3f)), N(((float)(i_1180) / (float)(8))) })); (void)a_1181;
(void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 2, Vs({ a_1181, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1161))), N((0.46f * num(W_1162))), js_objlit(KT[216], Vs({ S(W[450]) }), 1) })); } } }
if ((eq(get(h_1160, W[665], &C[634]), S(W[670])))) { { int i_1182 = 0; (void)i_1182; for (; ((i_1182 < 6)); i_1182++) { V a_1183 = js_call(mix_868, 3, Vs({ N(2.1f), N((TAU_871 - 2.1f)), N(((float)(i_1182) / (float)(5))) })); (void)a_1183;
(void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 2, Vs({ a_1183, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1161))), N((0.46f * num(W_1162))), js_objlit(KT[216], Vs({ S(W[667]) }), 1) })); } } }
if ((eq(get(h_1160, W[665], &C[635]), S(W[671])))) { (void)js_call(lock_1164, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1161))), N((0.46f * num(W_1162))), js_objlit(KT[217], Vs({ S(W[672]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1160, W[665], &C[636]), S(W[37]))) || (eq(get(h_1160, W[665], &C[637]), S(W[673]))))) { bool wave_1184 = eq(get(h_1160, W[665], &C[638]), S(W[673])); (void)wave_1184;
{ int i_1185 = 0; (void)i_1185; for (; ((i_1185 < 7)); i_1185++) { V a_1186 = js_call(mix_868, 3, Vs({ N(1.75f), N((TAU_871 - 1.75f)), N(((float)(i_1185) / (float)(6))) })); (void)a_1186;
(void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 2, Vs({ a_1186, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1161))), N((0.56f * num(W_1162))), js_objlit(KT[216], Vs({ ((wave_1184) ? S(W[450]) : S(W[667])) }), 1) })); } }
{ V l_2149 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2149.t != T_OBJ || l_2149.o->kind != K_ARR) js_bad("for of"); else for (int i_2150 = 0; i_2150 < l_2149.o->n; i_2150++) { V m_1187 = l_2149.o->v[i_2150]; (void)m_1187; { (void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 3, Vs({ N((num(m_1187) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1161))), N((0.36f * num(W_1162))), js_objlit(KT[218], Vs({ ((wave_1184) ? S(W[450]) : S(W[667])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1160, W[665], &C[639]), S(W[672])))) { (void)js_call(lock_1164, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1161))), N((0.52f * num(W_1162))), js_objlit(KT[219], Vs({ S(W[672]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1160, W[665], &C[640]), S(W[674])))) { { V l_2152 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2152.t != T_OBJ || l_2152.o->kind != K_ARR) js_bad("for of"); else for (int i_2153 = 0; i_2153 < l_2152.o->n; i_2153++) { V m_1188 = l_2152.o->v[i_2153]; (void)m_1188; { (void)js_call(lock_1164, 5, Vs({ js_arr(Vs({ N((num(m_1188) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1161))), N((0.46f * num(W_1162))), js_objlit(KT[219], Vs({ S(W[672]), js_arr(Vs({ m_1188, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1160, W[665], &C[641]), S(W[675])))) { { V l_2155 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2155.t != T_OBJ || l_2155.o->kind != K_ARR) js_bad("for of"); else for (int i_2156 = 0; i_2156 < l_2155.o->n; i_2156++) { V m_1189 = l_2155.o->v[i_2156]; (void)m_1189; { (void)js_call(lock_1164, 5, Vs({ js_arr(Vs({ N((num(m_1189) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1161))), N((0.34f * num(W_1162))), js_objlit(KT[218], Vs({ S(W[675]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1160, W[665], &C[642]), S(W[676])))) { { int i_1190 = 0; (void)i_1190; for (; ((i_1190 < 13)); i_1190++) { V a_1191 = js_call(mix_868, 3, Vs({ N(1.62f), N((TAU_871 - 1.62f)), N(((float)(i_1190) / (float)(12))) })); (void)a_1191;
(void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 2, Vs({ a_1191, N((0.02f - (0.25f * (float)((i_1190 % 2))))) })), N((float)(4)), N((0.42f * num(L_1161))), N((0.2f * num(W_1162))), js_objlit(KT[216], Vs({ S(W[676]) }), 1) })); } }
{ V l_2158 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2158.t != T_OBJ || l_2158.o->kind != K_ARR) js_bad("for of"); else for (int i_2159 = 0; i_2159 < l_2158.o->n; i_2159++) { V m_1192 = l_2158.o->v[i_2159]; (void)m_1192; { { V l_2161 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2161.t != T_OBJ || l_2161.o->kind != K_ARR) js_bad("for of"); else for (int i_2162 = 0; i_2162 < l_2161.o->n; i_2162++) { V t_2163 = l_2161.o->v[i_2162]; V a_1193 = idx(t_2163, 0); (void)a_1193; V l_1194 = idx(t_2163, 1); (void)l_1194; { (void)js_call(lock_1164, 5, Vs({ js_call(around_1165, 3, Vs({ N((num(m_1192) * num(a_1193))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1194) * num(L_1161))), N((0.19f * num(W_1162))), js_objlit(KT[218], Vs({ S(W[676]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[107]) })), S(W[350])))) { { V l_2164 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2164.t != T_OBJ || l_2164.o->kind != K_ARR) js_bad("for of"); else for (int i_2165 = 0; i_2165 < l_2164.o->n; i_2165++) { V m_1195 = l_2164.o->v[i_2165]; (void)m_1195; { (void)js_mcall(strings_1159, W[431], M_push, 1, Vs({ js_objlit(KT[220], Vs({ S(W[333]), js_arr(Vs({ N((0.3f + (num(m_1195) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1158, W[558], &C[643])))) }), 3), N((float)(4)), N((0.36f * num(b169(num(get(get(av_1157, W[107], &C[644]), W[23], &C[645])))))), N(2.2f), N((0.36f * num(b169(num(get(get(av_1157, W[107], &C[646]), W[23], &C[647])))))), S(W[107]), S(W[677]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[107]) })), S(W[354])))) { { int i_1196 = 0; (void)i_1196; for (; ((i_1196 < 6)); i_1196++) { V x_1197 = js_call(mix_868, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1196) / (float)(5))) })); (void)x_1197;
(void)js_mcall(strings_1159, W[431], M_push, 1, Vs({ js_objlit(KT[221], Vs({ S(W[333]), js_arr(Vs({ N(((num(x_1197) * num(get(D_1158, W[554], &C[648]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1158, W[558], &C[649])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1158, W[552], &C[650]), get(D_1158, W[551], &C[651])))) * num(js_call(mix_868, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1157, W[107], &C[652]), W[23], &C[653]) }))))), N(3.2f), N(0.2f), S(W[107]), S(W[678]), N(0.05f), js_arr(Vs({ N((num(x_1197) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[116]) })), S(W[389])))) { (void)js_mcall(strings_1159, W[431], M_push, 1, Vs({ js_objlit(KT[222], Vs({ S(W[410]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[116]), S(W[679]) }), 9) })); }
if ((eq(js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[99]) })), S(W[305])))) { { V l_2167 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2167.t != T_OBJ || l_2167.o->kind != K_ARR) js_bad("for of"); else for (int i_2168 = 0; i_2168 < l_2167.o->n; i_2168++) { V m_1198 = l_2167.o->v[i_2168]; (void)m_1198; { (void)js_mcall(strings_1159, W[431], M_push, 1, Vs({ js_objlit(KT[220], Vs({ S(W[237]), js_arr(Vs({ N((num(m_1198) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[99]), S(W[679]), N((float)(1)) }), 9) })); } } } }
V pants_1166 = js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[109]) })); (void)pants_1166;
bool dress_1167 = eq(js_mcall(P_859, W[22], M_none, 2, Vs({ av_1157, S(W[104]) })), S(W[161])); (void)dress_1167;
bool skirt_1168 = js_retest("kirt|Kilt|Tutu", pants_1166); (void)skirt_1168;
V hem_1169 = NUL_(); (void)hem_1169;
if (((dress_1167) || (skirt_1168))) { V s_1199 = ((dress_1167) ? get(av_1157, W[104], &C[654]) : get(av_1157, W[109], &C[655])); (void)s_1199;
V l_1200 = ((dress_1167) ? js_call(mix_868, 3, Vs({ N(0.3f), N(0.62f), get(s_1199, W[23], &C[656]) })) : ((eq(pants_1166, S(W[369]))) ? js_call(mix_868, 3, Vs({ N(0.6f), N(0.95f), get(s_1199, W[26], &C[657]) })) : ((eq(pants_1166, S(W[374]))) ? js_call(mix_868, 3, Vs({ N(0.12f), N(0.3f), get(s_1199, W[26], &C[658]) })) : ((eq(pants_1166, S(W[373]))) ? js_call(mix_868, 3, Vs({ N(0.3f), N(0.6f), get(s_1199, W[26], &C[659]) })) : js_call(mix_868, 3, Vs({ N(0.22f), N(0.55f), get(s_1199, W[26], &C[660]) })))))); (void)l_1200;
hem_1169 = js_objlit(KT[223], Vs({ N(((num(idx(get(D_1158, W[557], &C[661]), 0)) * num(get(D_1158, W[558], &C[662]))) * 0.9f)), N((((num(idx(get(D_1158, W[557], &C[663]), 0)) * num(get(D_1158, W[558], &C[664]))) * ((dress_1167) ? 1.5f : (((eq(pants_1166, S(W[374]))) ? 1.9f : ((eq(pants_1166, S(W[373]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1199, W[23], &C[665])))))) + 0.15f)), N(((dress_1167) ? 0.55f : 0.4f)), N((num(l_1200) * num(get(D_1158, W[551], &C[666])))), ((dress_1167) ? S(W[104]) : S(W[109])) }), 5); }
return js_objlit(KT[206], Vs({ strings_1159, hem_1169 }), 2);
return UNDEF;
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b174(V *E, V j_1216) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1216))) + ((num(idx(E[1], j_1216)) - num(idx(E[2], j_1216))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1216))) - ((float)(5) * num(idx(E[0], j_1216)))) + ((float)(4) * num(idx(E[1], j_1216)))) - num(idx(E[4], j_1216))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1216))) - num(idx(E[2], j_1216))) - ((float)(3) * num(idx(E[1], j_1216)))), idx(E[4], j_1216))) * num(E[6]))));
}
static V w174(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b174(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b126(V *E, V i_955) {
return N(js_parseint(js_mcall(E[0], W[680], M_slice, 2, Vs({ i_955, js_add(i_955, (float)(2)) })), (float)(16)));
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b125(V h_954) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[81], M_map, 1, Vs({ js_fn(w126, Vs({ h_954 }), 1) }));
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b128(V *E, V v_961, V i_962) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_868, 3, Vs({ v_961, idx(E[0], i_962), E[1] }))))), W[682], M_toString, 1, Vs({ N((float)(16)) })), W[683], M_padStart, 2, Vs({ N((float)(2)), S(W[684]) }));
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b127(V a_956, V b_957, V k_958) {
return js_tint(val(a_956), val(b_957), val(k_958));
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b129(V h_963) {
return num(js_lum(val(h_963)));
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b130(V h_967, V k_968) {
if (k_968.t == T_UNDEF) k_968 = N(0.14f); return b127(h_967, (((b129(h_967) < 0.16f)) ? S(W[685]) : S(W[686])), k_968);
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b173(V s_1201, V c_1202) {
V p_1203 = js_mcall(get(s_1201, W[445], &C[667]), W[81], M_map, 1, Vs({ at_887 })); (void)p_1203;
float n_1204 = js_len(p_1203); (void)n_1204;
float w_1205 = (num(get(s_1201, W[422], &C[668])) * num(S_884)); (void)w_1205;
if (((n_1204 < (float)(2)))) { return UNDEF; }
V q_1206 = js_arr(nullptr, 0); (void)q_1206;
{ int i_1207 = 0; (void)i_1207; for (; (((float)(i_1207) < (n_1204 - (float)(1)))); i_1207++) { V a_1208 = idx(p_1203, mx((float)(0), (float)((i_1207 - 1)))); (void)a_1208;
V b_1209 = idx(p_1203, i_1207); (void)b_1209;
V d_1210 = idx(p_1203, (i_1207 + 1)); (void)d_1210;
V e_1211 = idx(p_1203, mn((n_1204 - (float)(1)), (float)((i_1207 + 2)))); (void)e_1211;
{ int k_1212 = 0; (void)k_1212; for (; ((k_1212 < 4)); k_1212++) { float t_1213 = ((float)(k_1212) / (float)(4)); (void)t_1213;
float u_1214 = (t_1213 * t_1213); (void)u_1214;
float v_1215 = (u_1214 * t_1213); (void)v_1215;
(void)js_mcall(q_1206, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w174, Vs({ b_1209, d_1210, a_1208, val(t_1213), e_1211, val(u_1214), val(v_1215) }), 7) })) })); } } } }
(void)js_mcall(q_1206, W[431], M_push, 1, Vs({ idx(p_1203, (n_1204 - (float)(1))) }));
if ((eq(get(s_1201, W[668], &C[669]), S(W[450])))) { { int i_1217 = 1; (void)i_1217; for (; (((float)(i_1217) < js_len(q_1206))); i_1217++) { V d_1218 = js_arr(Vs({ N((num(idx(idx(q_1206, i_1217), 0)) - num(idx(idx(q_1206, (i_1217 - 1)), 0)))), N((num(idx(idx(q_1206, i_1217), 1)) - num(idx(idx(q_1206, (i_1217 - 1)), 1)))) }), 2); (void)d_1218;
float l_1219 = ({ auto t_2170 = ({ V t_2171 = ({ V t_2172 = js_arr(nullptr, 0); js_push_all(t_2172, d_1218); t_2172; }); js_hypot(t_2171.o->n, t_2171.o->v); }); tru(t_2170) ? t_2170 : (float)(1); }); (void)l_1219;
float k_1220 = ((sinf(((float)(i_1217) * 1.05f)) * w_1205) * 0.3f); (void)k_1220;
setidx(q_1206, i_1217, js_arr(Vs({ N((num(idx(idx(q_1206, i_1217), 0)) - ((num(idx(d_1218, 1)) / l_1219) * k_1220))), js_add(idx(idx(q_1206, i_1217), 1), ((num(idx(d_1218, 0)) / l_1219) * k_1220)) }), 2)); } } }
if ((eq(get(s_1201, W[668], &C[670]), S(W[672])))) { { int i_1221 = 1; (void)i_1221; for (; (((float)(i_1221) < js_len(q_1206))); i_1221++) { (void)b134(js_arr(Vs({ idx(q_1206, (i_1221 - 1)), idx(q_1206, i_1221) }), 2), N(((w_1205 * (0.55f + (0.9f * sinf((PI_870 * mn((float)(1), ((((float)(i_1221) / js_len(q_1206)) * 0.78f) + 0.12f))))))) * ((((float)(i_1221) > (js_len(q_1206) - (float)(5)))) ? 0.72f : (float)(1)))), c_1202, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1201, W[668], &C[671]), S(W[675])))) { { int i_1222 = 0; (void)i_1222; for (; (((float)(i_1222) < js_len(q_1206))); ({ auto t_2173 = (i_1222 + 2); i_1222 = t_2173; t_2173; })) { (void)b136(idx(idx(q_1206, i_1222), 0), idx(idx(q_1206, i_1222), 1), N((w_1205 * 0.56f)), (tru((i_1222 % 4)) ? c_1202 : b130(c_1202, N(0.12f)))); } }
(void)b136(idx(idx(p_1203, (n_1204 - (float)(1))), 0), idx(idx(p_1203, (n_1204 - (float)(1))), 1), N((w_1205 * 0.36f)), b130(c_1202, N(0.3f)));
return UNDEF; }
(void)b134(q_1206, N(w_1205), c_1202, UNDEF);
return UNDEF;
}
static V w173(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b173((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b176(V *E, V j_1236) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1236))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1236)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1236))));
}
static V w176(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b176(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b177(V *E, V j_1240) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1240))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1240)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1240))));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b175(V tips_1223, V base_1224, float bend_1225) {
V o_1226 = js_arr(nullptr, 0); (void)o_1226;
{ int i_1227 = 0; (void)i_1227; for (; (((float)(i_1227) < js_len(tips_1223))); i_1227++) { V t_1228 = idx(tips_1223, i_1227); (void)t_1228;
V a_1229 = idx(base_1224, i_1227); (void)a_1229;
V b_1230 = idx(base_1224, (i_1227 + 1)); (void)b_1230;
V m_1231 = js_arr(Vs({ N(((num(js_add(idx(a_1229, 0), idx(t_1228, 0))) / (float)(2)) + ((bend_1225 * (num(idx(t_1228, 1)) - num(idx(a_1229, 1)))) * 0.25f))), N(((num(js_add(idx(a_1229, 1), idx(t_1228, 1))) / (float)(2)) - ((bend_1225 * (num(idx(t_1228, 0)) - num(idx(a_1229, 0)))) * 0.25f))) }), 2); (void)m_1231;
V n_1232 = js_arr(Vs({ N(((num(js_add(idx(b_1230, 0), idx(t_1228, 0))) / (float)(2)) + ((bend_1225 * (num(idx(t_1228, 1)) - num(idx(b_1230, 1)))) * 0.3f))), N(((num(js_add(idx(b_1230, 1), idx(t_1228, 1))) / (float)(2)) - ((bend_1225 * (num(idx(t_1228, 0)) - num(idx(b_1230, 0)))) * 0.3f))) }), 2); (void)n_1232;
{ int k_1233 = 0; (void)k_1233; for (; ((k_1233 <= 6)); k_1233++) { float s_1234 = ((float)(k_1233) / (float)(6)); (void)s_1234;
float u_1235 = ((float)(1) - s_1234); (void)u_1235;
(void)js_mcall(o_1226, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w176, Vs({ val(u_1235), a_1229, val(s_1234), m_1231, t_1228 }), 5) })) })); } }
{ int k_1237 = 1; (void)k_1237; for (; ((k_1237 <= 6)); k_1237++) { float s_1238 = ((float)(k_1237) / (float)(6)); (void)s_1238;
float u_1239 = ((float)(1) - s_1238); (void)u_1239;
(void)js_mcall(o_1226, W[431], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[81], M_map, 1, Vs({ js_fn(w177, Vs({ val(u_1239), t_1228, val(s_1238), n_1232, b_1230 }), 5) })) })); } } } }
return o_1226;
return UNDEF;
}
static V w175(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b175((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b179(V *E, V v_1253) {
return ((tru(E[0])) ? N(mn(num(v_1253), 0.5f)) : v_1253);
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b180(V *E, V t_1308) {
return js_arr(Vs({ N((num(idx(t_1308, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_1308, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b181(V *E, V t_1309) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ N(((num(idx(t_1309, 0)) * num(E[1])) / 1.1f)), idx(t_1309, 1) }));
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b182(V *E, V t_1312, V i_1313) {
V b_1314 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_912, i_1313), 0), idx(idx(BASE_912, js_add(i_1313, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_912, i_1313), 1), idx(idx(BASE_912, js_add(i_1313, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_1314;
return js_arr(Vs({ js_add(idx(b_1314, 0), ((num(idx(t_1312, 0)) - num(idx(b_1314, 0))) * num(E[0]))), js_add(idx(b_1314, 1), ((num(idx(t_1312, 1)) - num(idx(b_1314, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b183(V *E, V t_1315) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ N((((num(idx(t_1315, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_1315, 1)) * num(E[2])) / 1.02f)) }));
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b184(V *E, V t_1316, V i_1317) {
return js_arr(Vs({ idx(t_1316, 0), js_call(mix_868, 3, Vs({ idx(idx(FRONT_914, i_1317), 1), idx(t_1316, 1), js_call(cl_869, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b185(V *E, V t_1318) {
V q_1319 = js_mcall(E[0], W[656], M_none, 3, Vs({ idx(t_1318, 0), idx(t_1318, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_1318, 0)) * num(idx(t_1318, 0)))) - (num(idx(t_1318, 1)) * num(idx(t_1318, 1))))))) })); (void)q_1319;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1319, 0), idx(q_1319, 1) }));
return UNDEF;
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b186(V *E, V t_1322) {
V q_1323 = js_mcall(E[0], W[656], M_none, 3, Vs({ idx(t_1322, 0), idx(t_1322, 1), idx(t_1322, 2) })); (void)q_1323;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1323, 0), idx(q_1323, 1) }));
return UNDEF;
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b160(V a_1139, V b_1140) {
return js_arr(Vs({ N((num(js_add(idx(a_1139, 0), idx(b_1140, 0))) / (float)(2))), N((num(js_add(idx(a_1139, 1), idx(b_1140, 1))) / (float)(2))) }), 2);
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b159(V p_1126, float n_1127) {
V o_1128 = js_arr(nullptr, 0); (void)o_1128;
float N_1129 = js_len(p_1126); (void)N_1129;
{ int i_1130 = 0; (void)i_1130; for (; (((float)(i_1130) < N_1129)); i_1130++) { V a_1131 = idx(p_1126, fmodf((((float)(i_1130) + N_1129) - (float)(1)), N_1129)); (void)a_1131;
V b_1132 = idx(p_1126, i_1130); (void)b_1132;
V c_1133 = idx(p_1126, fmodf((float)((i_1130 + 1)), N_1129)); (void)c_1133;
V m_1134 = b160(a_1131, b_1132); (void)m_1134;
V e_1135 = b160(b_1132, c_1133); (void)e_1135;
{ int k_1136 = 0; (void)k_1136; for (; (((float)(k_1136) < n_1127)); k_1136++) { float t_1137 = ((float)(k_1136) / n_1127); (void)t_1137;
float u_1138 = ((float)(1) - t_1137); (void)u_1138;
(void)js_mcall(o_1128, W[431], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1138 * u_1138) * num(idx(m_1134, 0))) + ((((float)(2) * u_1138) * t_1137) * num(idx(b_1132, 0)))) + ((t_1137 * t_1137) * num(idx(e_1135, 0))))), N(((((u_1138 * u_1138) * num(idx(m_1134, 1))) + ((((float)(2) * u_1138) * t_1137) * num(idx(b_1132, 1)))) + ((t_1137 * t_1137) * num(idx(e_1135, 1))))) }), 2) })); } } } }
return o_1128;
return UNDEF;
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b178(V B_1241, V H_1242, V back_1243) {
V h_1244 = idx(HAIR_905, js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1241, W[563], &C[672]), S(W[85]) }))); (void)h_1244;
V c_1245 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1241, W[563], &C[673]), S(W[85]) })); (void)c_1245;
V hat_1246 = idx(HATS_906, js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1241, W[563], &C[674]), S(W[103]) }))); (void)hat_1246;
V L_1247 = b168(num(get(get(get(B_1241, W[563], &C[675]), W[85], &C[676]), W[26], &C[677]))); (void)L_1247;
V W_1248 = b169(num(get(get(get(B_1241, W[563], &C[678]), W[85], &C[679]), W[23], &C[680]))); (void)W_1248;
bool low_1249 = eq(hat_1246, N((float)(1))); (void)low_1249;
float fat_1250 = ((float)(1) + ((num(({ auto t_2175 = get(h_1244, W[687], &C[681]); tru(t_2175) ? t_2175 : N((float)(1)); })) - (float)(1)) * num(W_1248))); (void)fat_1250;
V F_1251 = js_fn(w179, Vs({ val(low_1249) }), 1); (void)F_1251;
bool front_1252 = (num(idx(get(H_1242, W[586], &C[682]), 2)) >= (float)(0)); (void)front_1252;
if (tru(get(h_1244, W[688], &C[683]))) { float R_1254 = ((1.18f + (0.42f * num(L_1247))) * ((low_1249) ? 0.92f : (float)(1))); (void)R_1254;
V q_1255 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((float)(0)), N(((low_1249) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_1255;
V o_1256 = js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(q_1255, 0), idx(q_1255, 1) })); (void)o_1256;
if ((eq(back_1243, B(front_1252)))) { (void)b136(idx(o_1256, 0), idx(o_1256, 1), N(((R_1254 * (0.8f + (0.2f * num(W_1248)))) * num(get(H_1242, W[654], &C[684])))), c_1245); } }
{ V l_2176 = ({ auto t_2179 = get(h_1244, W[689], &C[685]); tru(t_2179) ? t_2179 : js_arr(nullptr, 0); }); if (l_2176.t != T_OBJ || l_2176.o->kind != K_ARR) js_bad("for of"); else for (int i_2177 = 0; i_2177 < l_2176.o->n; i_2177++) { V t_2178 = l_2176.o->v[i_2177]; V x_1257 = idx(t_2178, 0); (void)x_1257; V y_1258 = idx(t_2178, 1); (void)y_1258; V z_1259 = idx(t_2178, 2); (void)z_1259; V r_1260 = idx(t_2178, 3); (void)r_1260; { if (((low_1249) && ((num(y_1258) > 0.5f)))) { continue; }
float k_1261 = (num(r_1260) * num(W_1248)); (void)k_1261;
V q_1262 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((num(x_1257) * ((float)(1) + (0.25f * (num(W_1248) - (float)(1)))))), js_add(y_1258, ((num(W_1248) - (float)(1)) * 0.3f)), z_1259 })); (void)q_1262;
V o_1263 = js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(q_1262, 0), idx(q_1262, 1) })); (void)o_1263;
if ((eq(B((num(idx(q_1262, 2)) < (float)(0))), back_1243))) { (void)b136(idx(o_1263, 0), idx(o_1263, 1), N((k_1261 * num(get(H_1242, W[654], &C[686])))), b130(c_1245, N(0.06f))); } } } }
if (tru(get(h_1244, W[690], &C[687]))) { float R_1264 = (0.27f * num(W_1248)); (void)R_1264;
float far_1265 = ((float)(1) + (0.1f * num(L_1247))); (void)far_1265;
{ int k_1266 = 0; (void)k_1266; for (; ((k_1266 < 3)); k_1266++) { V y_1267 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_1266); (void)y_1267;
V n_1268 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_1266); (void)n_1268;
if (((low_1249) && tru(k_1266))) { break; }
{ int i_1269 = 0; (void)i_1269; for (; (((float)(i_1269) < num(n_1268))); i_1269++) { float a_1270 = ((((float)(i_1269) / num(n_1268)) * TAU_871) + ((float)(k_1266) * 0.3f)); (void)a_1270;
float r_1271 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_1267) * num(y_1267))))) * far_1265) + ((((float)(k_1266) == (float)(1))) ? 0.1f : (float)(0))); (void)r_1271;
float lower_1272 = ((((fabsf((((a_1270 > PI_870)) ? (a_1270 - TAU_871) : a_1270)) > 1.2f)) && (((float)(k_1266) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_1272;
V q_1273 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((sinf(a_1270) * (r_1271 + (lower_1272 * 0.4f)))), N(((num(y_1267) - lower_1272) + ((((float)(k_1266) == (float)(2))) ? (0.12f * num(L_1247)) : (float)(0)))), N((cosf(a_1270) * (r_1271 + (lower_1272 * 0.4f)))) })); (void)q_1273;
if ((eq(B((num(idx(q_1273, 2)) < (float)(0))), back_1243))) { V o_1274 = js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(q_1273, 0), idx(q_1273, 1) })); (void)o_1274;
(void)b136(idx(o_1274, 0), idx(o_1274, 1), N((((R_1264 * ((((float)(k_1266) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_868, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_1241, W[563], &C[688]), W[85], &C[689]), W[26], &C[690]) })))) * num(get(H_1242, W[654], &C[691])))), c_1245); } } } } } }
if ((tru(get(h_1244, W[691], &C[692])) && !(low_1249))) { float d_1275 = ((num(L_1247) * 0.5f) * (0.7f + (0.3f * num(W_1248)))); (void)d_1275;
{ V l_2180 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2180.t != T_OBJ || l_2180.o->kind != K_ARR) js_bad("for of"); else for (int i_2181 = 0; i_2181 < l_2180.o->n; i_2181++) { V t_2182 = l_2180.o->v[i_2181]; V y_1276 = idx(t_2182, 0); (void)y_1276; V n_1277 = idx(t_2182, 1); (void)n_1277; { { int i_1278 = 0; (void)i_1278; for (; (((float)(i_1278) < num(n_1277))); i_1278++) { V a_1279 = js_add((((float)(i_1278) / num(n_1277)) * TAU_871), y_1276); (void)a_1279;
float k_1280 = sqrtf(((float)(1) - (num(y_1276) * num(y_1276)))); (void)k_1280;
float ff_1281 = (cosf(num(a_1279)) * k_1280); (void)ff_1281;
V q_1282 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((sinf(num(a_1279)) * k_1280)), y_1276, N(ff_1281) })); (void)q_1282;
if (((!eq(B((num(idx(q_1282, 2)) < (float)(0))), back_1243)) || (((num(y_1276) < 0.5f)) && ((ff_1281 > 0.3f))))) { continue; }
float t_1283 = ((float)(1) + d_1275); (void)t_1283;
V tip_1284 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N(((sinf(num(a_1279)) * k_1280) * t_1283)), N(((num(y_1276) * t_1283) + (0.1f * d_1275))), N((ff_1281 * t_1283)) })); (void)tip_1284;
V p_1285 = js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(tip_1284, 0), idx(tip_1284, 1) })); (void)p_1285;
V m_1286 = js_mcall(H_1242, W[655], M_none, 2, Vs({ N((num(idx(q_1282, 0)) * 0.96f)), N((num(idx(q_1282, 1)) * 0.96f)) })); (void)m_1286;
V v_1287 = js_arr(Vs({ N((num(idx(p_1285, 0)) - num(idx(m_1286, 0)))), N((num(idx(p_1285, 1)) - num(idx(m_1286, 1)))) }), 2); (void)v_1287;
float l_1288 = ({ auto t_2183 = ({ V t_2184 = ({ V t_2185 = js_arr(nullptr, 0); js_push_all(t_2185, v_1287); t_2185; }); js_hypot(t_2184.o->n, t_2184.o->v); }); tru(t_2183) ? t_2183 : (float)(1); }); (void)l_1288;
float w_1289 = ((0.24f * num(W_1248)) * num(get(H_1242, W[654], &C[693]))); (void)w_1289;
V e_1290 = js_arr(Vs({ N((((-num(idx(v_1287, 1))) / l_1288) * w_1289)), N(((num(idx(v_1287, 0)) / l_1288) * w_1289)) }), 2); (void)e_1290;
(void)b135(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_1286, 0), idx(e_1290, 0)), js_add(idx(m_1286, 1), idx(e_1290, 1)) }), 2), p_1285, js_arr(Vs({ N((num(idx(m_1286, 0)) - num(idx(e_1290, 0)))), N((num(idx(m_1286, 1)) - num(idx(e_1290, 1)))) }), 2) }), 3), c_1245, N((0.06f * num(get(H_1242, W[654], &C[694]))))); } } } } } }
if ((tru(get(h_1244, W[692], &C[695])) && !(low_1249))) { V o_1291 = js_arr(nullptr, 0); (void)o_1291;
{ int i_1292 = 0; (void)i_1292; for (; ((i_1292 <= 10)); i_1292++) { V a_1293 = js_call(mix_868, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_1292) / (float)(10))) })); (void)a_1293;
float y_1294 = cosf(num(a_1293)); (void)y_1294;
float z_1295 = (-sinf(num(a_1293))); (void)z_1295;
float t_1296 = ((float)(1) + ((0.55f * num(L_1247)) * (0.75f + (0.25f * (float)((i_1292 % 2)))))); (void)t_1296;
V q_1297 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((float)(0)), N((y_1294 * 0.97f)), N((z_1295 * 0.97f)) })); (void)q_1297;
V s_1298 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((float)(0)), N((y_1294 * t_1296)), N((z_1295 * t_1296)) })); (void)s_1298;
(void)js_mcall(o_1291, W[431], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(q_1297, 0), idx(q_1297, 1) })), js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(s_1298, 0), idx(s_1298, 1) })), idx(q_1297, 2) }), 3) })); } }
{ int i_1299 = 0; (void)i_1299; for (; (((float)(i_1299) < js_len(o_1291))); i_1299++) { if ((eq(B((num(idx(idx(o_1291, i_1299), 2)) < (float)(0))), back_1243))) { (void)b134(js_arr(Vs({ idx(idx(o_1291, i_1299), 0), idx(idx(o_1291, i_1299), 1) }), 2), N(((0.27f * num(W_1248)) * num(get(H_1242, W[654], &C[696])))), c_1245, UNDEF); } } }
if (!tru(back_1243)) { { int i_1300 = 1; (void)i_1300; for (; (((float)(i_1300) < js_len(o_1291))); i_1300++) { if ((((num(idx(idx(o_1291, i_1300), 2)) >= (-0.1f))) && ((num(idx(idx(o_1291, (i_1300 - 1)), 2)) >= (-0.1f))))) { (void)b134(js_arr(Vs({ idx(idx(o_1291, (i_1300 - 1)), 0), idx(idx(o_1291, i_1300), 0) }), 2), N(((0.3f * num(W_1248)) * num(get(H_1242, W[654], &C[697])))), c_1245, UNDEF); } } } } }
if (tru(back_1243)) { return UNDEF; }
if ((tru(get(h_1244, W[693], &C[698])) && (!eq(get(h_1244, W[693], &C[699]), S(W[694]))))) { (void)b150(H_1242, idx(LINE_904, get(h_1244, W[693], &C[700])), fat_1250, (tru(get(h_1244, W[695], &C[701])) ? b127(({ auto t_2186 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1241, W[563], &C[702]), S(W[73]) })); tru(t_2186) ? c_1245 : t_2186; }), idx(get(get(P_859, W[402], &C[703]), W[223], &C[704]), get(get(get(B_1241, W[563], &C[705]), W[73], &C[706]), W[71], &C[707])), N(0.35f)) : c_1245), UNDEF); }
if (tru(get(h_1244, W[696], &C[708]))) { (void)b150(H_1242, get(LINE_904, W[697], &C[709]), 1.015f, b127(c_1245, idx(get(get(P_859, W[402], &C[710]), W[223], &C[711]), get(get(get(B_1241, W[563], &C[712]), W[73], &C[713]), W[71], &C[714])), N(0.55f)), UNDEF);
(void)b150(H_1242, get(LINE_904, W[597], &C[715]), fat_1250, c_1245, UNDEF); }
if (tru(get(h_1244, W[698], &C[716]))) { { int k_1301 = (-4); (void)k_1301; for (; ((k_1301 <= 4)); k_1301++) { V o_1302 = js_arr(nullptr, 0); (void)o_1302;
{ int i_1303 = 0; (void)i_1303; for (; ((i_1303 <= 10)); i_1303++) { V a_1304 = js_call(mix_868, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_1303) / (float)(10))) })); (void)a_1304;
float x_1305 = ((float)(k_1301) * 0.2f); (void)x_1305;
float e_1306 = sqrtf(mx((float)(0), ((float)(1) - (x_1305 * x_1305)))); (void)e_1306;
V q_1307 = js_mcall(H_1242, W[656], M_none, 3, Vs({ N((x_1305 * 1.02f)), N(((cosf(num(a_1304)) * e_1306) * 1.03f)), N(((sinf(num(a_1304)) * e_1306) * 1.03f)) })); (void)q_1307;
if (((num(idx(q_1307, 2)) > (float)(0)))) { (void)js_mcall(o_1302, W[431], M_push, 1, Vs({ js_mcall(H_1242, W[655], M_none, 2, Vs({ idx(q_1307, 0), idx(q_1307, 1) })) })); } } }
(void)b134(o_1302, N(((0.05f * num(W_1248)) * num(get(H_1242, W[654], &C[717])))), b127(c_1245, idx(get(get(P_859, W[402], &C[718]), W[223], &C[719]), get(get(get(B_1241, W[563], &C[720]), W[73], &C[721]), W[71], &C[722])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_1244, W[699], &C[723])) && !(low_1249))) { (void)b135(js_mcall(b175(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[81], M_map, 1, Vs({ js_fn(w180, Vs({ L_1247 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[81], M_map, 1, Vs({ js_fn(w181, Vs({ H_1242, val(fat_1250) }), 2) })), c_1245, UNDEF); }
if (tru(get(h_1244, W[700], &C[724]))) { int m_1310 = (tru(get(H_1242, W[658], &C[725])) ? (-1) : 1); (void)m_1310;
if (!(low_1249)) { V T_1311 = js_mcall(TIPS_913, W[81], M_map, 1, Vs({ js_fn(w182, Vs({ L_1247 }), 1) })); (void)T_1311;
(void)b135(js_mcall(js_mcall(b175(T_1311, BASE_912, (float)((-1))), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[81], M_map, 1, Vs({ js_fn(w183, Vs({ H_1242, val(m_1310), val(fat_1250) }), 3) })), c_1245, UNDEF); }
if (((num(idx(get(H_1242, W[586], &C[726]), 2)) > 0.1f))) { (void)b135(js_mcall(js_mcall(b175(js_mcall(DROP_915, W[81], M_map, 1, Vs({ js_fn(w184, Vs({ L_1247 }), 1) })), FRONT_914, (-0.6f)), W[496], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[81], M_map, 1, Vs({ js_fn(w185, Vs({ H_1242 }), 1) })), c_1245, UNDEF); } }
if (((tru(get(h_1244, W[701], &C[727])) && !(low_1249)) && ((num(idx(get(H_1242, W[586], &C[728]), 2)) > (-0.4f))))) { float k_1320 = (num(L_1247) * 0.9f); (void)k_1320;
V o_1321 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_1320))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_1320))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_1320))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[81], M_map, 1, Vs({ js_fn(w186, Vs({ H_1242 }), 1) })); (void)o_1321;
(void)b135(b159(o_1321, (float)(4)), c_1245, UNDEF); }
return UNDEF;
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b189(V c_1329, V w_1330, V p_2187) {
V p_1331 = p_2187; (void)p_1331; (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ idx(p_1331, 0), idx(p_1331, 1) }));
if (((js_len(p_1331) == (float)(6)))) { (void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ idx(p_1331, 2), idx(p_1331, 3), idx(p_1331, 4), idx(p_1331, 5) })); } else { if (((js_len(p_1331) == (float)(8)))) { (void)({ V t_2188 = g_883; V t_2189 = ({ V t_2190 = js_arr(nullptr, 0); js_push_all(t_2190, js_mcall(p_1331, W[680], M_slice, 1, Vs({ N((float)(2)) }))); t_2190; }); js_mcall(t_2188, W[703], M_bezierCurveTo, t_2189.o->n, t_2189.o->v); }); } else { { int i_1332 = 2; (void)i_1332; for (; (((float)(i_1332) < js_len(p_1331))); ({ auto t_2191 = (i_1332 + 2); i_1332 = t_2191; t_2191; })) { (void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ idx(p_1331, i_1332), idx(p_1331, (i_1332 + 1)) })); } } } }
set(g_883, W[646], w_1330, &C[729]);
set(g_883, W[647], c_1329, &C[730]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr);
return UNDEF;
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b191(float r_1338) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)(0)), N((r_1338 * 0.9f)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N(((-r_1338) * 1.5f)), N(((-r_1338) * 0.1f)), N(((-r_1338) * 0.8f)), N(((-r_1338) * 1.15f)), N((float)(0)), N(((-r_1338) * 0.42f)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N((r_1338 * 0.8f)), N(((-r_1338) * 1.15f)), N((r_1338 * 1.5f)), N(((-r_1338) * 0.1f)), N((float)(0)), N((r_1338 * 0.9f)) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
return UNDEF;
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b131(V h_969) {
return (((b129(h_969) < 0.45f)) ? PALE_875 : DARK_873);
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b190(float r_1333, float k_1334) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
{ int i_1335 = 0; (void)i_1335; for (; ((i_1335 < 10)); i_1335++) { float a_1336 = ((((float)(i_1335) / (float)(10)) * TAU_871) - (PI_870 / (float)(2))); (void)a_1336;
float q_1337 = (tru((i_1335 % 2)) ? (r_1333 * k_1334) : r_1333); (void)q_1337;
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((cosf(a_1336) * q_1337)), N((sinf(a_1336) * q_1337)) })); } }
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
return UNDEF;
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b192(V kind_1339, V m_1340, V c_1341, V skin_1342, float shut_1343, V look_1344) {
V lid_1345 = b130(skin_1342, N(0.5f)); (void)lid_1345;
V ink_1346 = (((b129(skin_1342) < 0.3f)) ? PALE_875 : DARK_873); (void)ink_1346;
if ((eq(kind_1339, S(W[247])))) { if (((num(m_1340) > (float)(0)))) { shut_1343 = (float)(1); }
kind_1339 = S(W[84]); }
if ((eq(kind_1339, S(W[245])))) { (void)b189(ink_1346, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_1343 > 0.75f))) { (void)b189(ink_1346, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_1343 * 0.9f))) }));
V x_1347 = val((num(idx(look_1344, 0)) * 0.28f)); (void)x_1347; V y_1348 = val((num(idx(look_1344, 1)) * 0.28f)); (void)y_1348;
if ((eq(kind_1339, S(W[88])))) { if (((fabsf((b129(c_1341) - b129(skin_1342))) < 0.22f))) { (void)b136(N((float)(0)), N((float)(0)), N(1.16f), (((b129(c_1341) < 0.5f)) ? PALE_875 : DARK_873)); }
(void)b136(N((float)(0)), N((float)(0)), N((float)(1)), c_1341);
(void)b136(x_1347, y_1348, N(0.44f), (((b129(c_1341) < 0.6f)) ? PALE_875 : DARK_873)); } else { if ((eq(kind_1339, S(W[244])))) { if (((fabsf((b129(c_1341) - b129(skin_1342))) < 0.15f))) { (void)b136(N((float)(0)), N((float)(0)), N(0.72f), PALE_875); }
(void)b136(x_1347, y_1348, N(0.55f), c_1341); } else { if ((eq(kind_1339, S(W[248])))) { (void)b191(1.25f);
set(g_883, W[649], c_1341, &C[731]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } else { if ((eq(kind_1339, S(W[249])))) { (void)b136(N((float)(0)), N((float)(0)), N((float)(1)), PALE_875);
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
{ int i_1349 = 0; (void)i_1349; for (; ((i_1349 <= 40)); i_1349++) { float a_1350 = ((((float)(i_1349) / (float)(40)) * 4.6f) * PI_870); (void)a_1350;
float q_1351 = ((0.85f * (float)(i_1349)) / (float)(40)); (void)q_1351;
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((cosf(a_1350) * q_1351)), N((sinf(a_1350) * q_1351)) })); } }
set(g_883, W[646], val(0.17f), &C[732]);
set(g_883, W[647], c_1341, &C[733]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); } else { if ((eq(kind_1339, S(W[250])))) { (void)b136(N((float)(0)), N((float)(0)), N((float)(1)), c_1341);
{ V l_2192 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2192.t != T_OBJ || l_2192.o->kind != K_ARR) js_bad("for of"); else for (int i_2193 = 0; i_2193 < l_2192.o->n; i_2193++) { V t_2194 = l_2192.o->v[i_2193]; V a_1352 = idx(t_2194, 0); (void)a_1352; V b_1353 = idx(t_2194, 1); (void)b_1353; { (void)b136(a_1352, b_1353, N(0.16f), b131(c_1341)); } } } } else { if ((eq(kind_1339, S(W[246])))) { (void)b190(1.3f, 0.45f);
set(g_883, W[646], val(0.2f), &C[734]);
set(g_883, W[649], ({ auto t_2195 = c_1341; set(g_883, W[647], t_2195, &C[735]); t_2195; }), &C[736]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); } else { bool almond_1354 = ((eq(kind_1339, S(W[153]))) || (eq(kind_1339, S(W[155])))); (void)almond_1354;
float R_1355 = ((eq(kind_1339, S(W[154]))) ? 1.28f : (float)(1)); (void)R_1355;
if ((almond_1354)) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_1340) * 0.22f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_1340)) * 0.22f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_1340) * 0.22f)) }));
set(g_883, W[649], PALE_875, &C[737]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[704], M_clip, 0, nullptr); } else { (void)b136(N((float)(0)), N((float)(0)), N(R_1355), PALE_875); }
if ((eq(kind_1339, S(W[155])))) { (void)b136(x_1347, y_1348, N(0.8f), c_1341);
(void)b137(x_1347, y_1348, N(0.2f), N(0.66f), N((float)(0)), DARK_873); } else { (void)b136(x_1347, y_1348, N(((eq(kind_1339, S(W[154]))) ? 0.92f : 0.62f)), c_1341);
(void)b136(x_1347, y_1348, N(((eq(kind_1339, S(W[154]))) ? 0.5f : 0.32f)), (((b129(c_1341) < 0.2f)) ? S(W[705]) : DARK_873));
(void)b136(N((num(x_1347) - (0.22f * R_1355))), N((num(y_1348) - (0.26f * R_1355))), N((0.17f * R_1355)), PALE_875); } } } } } } }
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
if ((eq(kind_1339, S(W[122])))) { { V l_2196 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2196.t != T_OBJ || l_2196.o->kind != K_ARR) js_bad("for of"); else for (int i_2197 = 0; i_2197 < l_2196.o->n; i_2197++) { V t_2198 = l_2196.o->v[i_2197]; V a_1356 = idx(t_2198, 0); (void)a_1356; V l_1357 = idx(t_2198, 1); (void)l_1357; { V q_1358 = (((num(m_1340) > (float)(0))) ? a_1356 : N((PI_870 - num(a_1356)))); (void)q_1358;
(void)b189(ink_1346, N(0.17f), js_arr(Vs({ N((cosf(num(q_1358)) * 1.02f)), N((sinf(num(q_1358)) * 1.02f)), N((cosf(num(q_1358)) * num(js_add(1.02f, l_1357)))), N(((sinf(num(q_1358)) * num(js_add(1.02f, l_1357))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_1339, S(W[153]))) || (eq(kind_1339, S(W[122]))))) { (void)b189(ink_1346, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_1339, S(W[153]))) ? (num(m_1340) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_1339, S(W[153]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_1339, S(W[153]))) ? ((-num(m_1340)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_1339, S(W[251])))) { (void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ m_1340, N((float)(1)) }));
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], skin_1342, &C[738]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)b189(ink_1346, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr); }
if ((eq(kind_1339, S(W[243])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_870), N(TAU_871) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], b130(skin_1342, N(0.16f)), &C[739]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)b189(lid_1345, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b193(V kind_1359, V m_1360, V c_1361) {
V b_1362 = idx(js_objlit(KT[224], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_1359); (void)b_1362;
if (!tru(b_1362)) { return UNDEF; }
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ m_1360, N((float)(1)) }));
if ((eq(kind_1359, S(W[90])))) { (void)b189(c_1361, idx(b_1362, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b189(c_1361, idx(b_1362, 0), js_arr(Vs({ N(((eq(kind_1359, S(W[257]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_1362, 2), ((eq(kind_1359, S(W[257]))) ? 0.06f : (float)(0))), idx(b_1362, 3), idx(b_1362, 4), idx(b_1362, 5), idx(b_1362, 6) }), 6)); }
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b194(V kind_1363, V c_1364, V dark_1365) {
if ((eq(kind_1363, S(W[92])))) { (void)b136(N((float)(0)), N((float)(0)), N(0.09f), c_1364); }
if ((eq(kind_1363, S(W[159])))) { (void)b189(c_1364, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_1363, S(W[160])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], ({ auto t_2199 = c_1364; set(g_883, W[647], t_2199, &C[740]); t_2199; }), &C[741]);
set(g_883, W[646], val(0.06f), &C[742]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
if ((eq(kind_1363, S(W[126])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_883, W[649], c_1364, &C[743]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); }
if ((eq(kind_1363, S(W[239])))) { (void)b137(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_1364);
(void)b136(N((-0.1f)), N(0.06f), N(0.035f), dark_1365);
(void)b136(N(0.1f), N(0.06f), N(0.035f), dark_1365); }
if ((eq(kind_1363, S(W[262])))) { (void)b136(N((float)(0)), N((float)(0)), N(0.2f), S(W[102]));
(void)b136(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[210])); }
if ((eq(kind_1363, S(W[155])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], ({ auto t_2200 = S(W[706]); set(g_883, W[647], t_2200, &C[744]); t_2200; }), &C[745]);
set(g_883, W[646], val(0.05f), &C[746]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr);
(void)b189(dark_1365, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_1363, S(W[259])))) { (void)b136(N((float)(0)), N(0.02f), N(0.21f), c_1364); }
if ((eq(kind_1363, S(W[260])))) { (void)b189(c_1364, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_1363, S(W[261])))) { (void)b189(c_1364, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b136(N((-0.06f)), N(0.06f), N(0.03f), dark_1365);
(void)b136(N(0.06f), N(0.06f), N(0.03f), dark_1365); }
if ((eq(kind_1363, S(W[244])))) { (void)b136(N((-0.07f)), N(0.04f), N(0.038f), c_1364);
(void)b136(N(0.07f), N(0.04f), N(0.038f), c_1364); }
return UNDEF;
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b196(V *E, V w_1373, float h_1374, V y_1375, V teeth_1376) {
if (y_1375.t == T_UNDEF) y_1375 = N((float)(0)); (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-num(w_1373))), y_1375 }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_1375) - (h_1374 * 0.25f))), w_1373, y_1375 }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ w_1373, js_add(y_1375, (h_1374 * 1.25f)), N((-num(w_1373))), js_add(y_1375, (h_1374 * 1.25f)), N((-num(w_1373))), y_1375 }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], E[0], &C[747]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[704], M_clip, 0, nullptr);
(void)b137(N((float)(0)), js_add(y_1375, (h_1374 * 1.02f)), N((num(w_1373) * 0.6f)), N((h_1374 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_1376)) { set(g_883, W[649], PALE_875, &C[748]);
(void)js_mcall(g_883, W[709], M_fillRect, 4, Vs({ N((-num(w_1373))), N((num(y_1375) - (h_1374 * 0.3f))), N(((float)(2) * num(w_1373))), N((h_1374 * 0.46f)) })); }
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_883, W[646], val(0.14f), &C[749]);
set(g_883, W[647], E[2], &C[750]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b195(V kind_1366, V c_1367, V ink_1368, float open_1369) {
V IN_1370 = S(W[707]); (void)IN_1370;
V TONGUE_1371 = S(W[708]); (void)TONGUE_1371;
V hole_1372 = js_fn(w196, Vs({ IN_1370, TONGUE_1371, c_1367, ink_1368 }), 4); (void)hole_1372;
if ((((open_1369 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[157]), S(W[267]), S(W[156]), S(W[266]) }), 4), W[79], M_includes, 1, Vs({ kind_1366 }))))) { (void)js_call(hole_1372, 3, Vs({ N((0.55f + (0.25f * open_1369))), N((0.5f + open_1369)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_1366, S(W[94])))) { (void)b189(c_1367, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_1366, S(W[158])))) { (void)b189(c_1367, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_1366, S(W[151])))) { (void)b189(c_1367, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_1366, S(W[268])))) { (void)b189(c_1367, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_1366, S(W[265])))) { (void)b189(c_1367, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_1366, S(W[270])))) { (void)b136(N((float)(0)), N(0.05f), N(0.26f), c_1367);
(void)b136(N((float)(0)), N(0.05f), N(0.11f), IN_1370); }
if ((eq(kind_1366, S(W[271])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_883, W[646], val(0.17f), &C[751]);
set(g_883, W[647], c_1367, &C[752]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
if (((eq(kind_1366, S(W[272]))) || (eq(kind_1366, S(W[273]))))) { set(g_883, W[649], PALE_875, &C[753]);
if ((eq(kind_1366, S(W[272])))) { (void)js_mcall(g_883, W[709], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_883, W[709], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2201 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2201.t != T_OBJ || l_2201.o->kind != K_ARR) js_bad("for of"); else for (int i_2202 = 0; i_2202 < l_2201.o->n; i_2202++) { V m_1377 = l_2201.o->v[i_2202]; (void)m_1377; { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((num(m_1377) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((num(m_1377) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((num(m_1377) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } } } }
(void)b189(c_1367, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_1366, S(W[273]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_1366, S(W[157])))) { (void)js_call(hole_1372, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_1369))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_1366, S(W[267])))) { (void)b137(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_1369))), N((float)(0)), IN_1370);
(void)b137(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_1371); }
if (((eq(kind_1366, S(W[156]))) || (eq(kind_1366, S(W[269]))))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], PALE_875, &C[754]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
if ((eq(kind_1366, S(W[269])))) { (void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[704], M_clip, 0, nullptr);
set(g_883, W[649], IN_1370, &C[755]);
(void)js_mcall(g_883, W[709], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr); }
set(g_883, W[646], val(0.13f), &C[756]);
set(g_883, W[647], c_1367, &C[757]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
if ((eq(kind_1366, S(W[264])))) { V q_1378 = ((eq(c_1367, ink_1368)) ? b127(c_1367, S(W[209]), N(0.45f)) : c_1367); (void)q_1378;
set(g_883, W[649], q_1378, &C[758]);
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)b189(b130(q_1378, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_1366, S(W[266])))) { (void)b189(c_1367, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_883, W[649], TONGUE_1371, &C[759]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); }
return UNDEF;
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b161(float a_1141, V l_1142) {
a_1141 = fabsf(a_1141);
{ int i_1143 = 1; (void)i_1143; for (; (((float)(i_1143) < js_len(l_1142))); i_1143++) { if (((a_1141 <= num(idx(idx(l_1142, i_1143), 0))))) { V t_2204 = idx(l_1142, (i_1143 - 1)); V x0_1144 = idx(t_2204, 0); (void)x0_1144; V y0_1145 = idx(t_2204, 1); (void)y0_1145;
V t_2205 = idx(l_1142, i_1143); V x1_1146 = idx(t_2205, 0); (void)x1_1146; V y1_1147 = idx(t_2205, 1); (void)y1_1147;
float k_1148 = ((a_1141 - num(x0_1144)) / (num(x1_1146) - num(x0_1144))); (void)k_1148;
return js_call(mix_868, 3, Vs({ y0_1145, y1_1147, N(((k_1148 * k_1148) * ((float)(3) - ((float)(2) * k_1148)))) })); } } }
return idx(idx(l_1142, (js_len(l_1142) - (float)(1))), 1);
return UNDEF;
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b199(V *E, V a_1388) {
return b161(num(a_1388), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b198(V top_1386, V side_1387) {
return js_fn(w199, Vs({ top_1386, side_1387 }), 2);
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b200(V *E) {
return b137(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200(E)); }
/* a function, avatar-draw.js:164 */
static V b201(V *E, V t_1392) {
V q_1393 = ({ V t_2211 = E[0]; V t_2212 = ({ V t_2213 = js_arr(nullptr, 0); js_push_all(t_2213, t_1392); t_2213; }); js_mcall(t_2211, W[656], M_none, t_2212.o->n, t_2212.o->v); }); (void)q_1393;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1393, 0), idx(q_1393, 1) }));
return UNDEF;
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b202(V *E) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_883, W[649], E[1], &C[771]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202(E)); }
/* a function, avatar-draw.js:166 */
static V b203(V *E) {
{ V l_2214 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2214.t != T_OBJ || l_2214.o->kind != K_ARR) js_bad("for of"); else for (int i_2215 = 0; i_2215 < l_2214.o->n; i_2215++) { V m_1394 = l_2214.o->v[i_2215]; (void)m_1394; { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((num(m_1394) * 0.24f)), N((-0.16f)), N(((num(m_1394) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((num(m_1394) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_883, W[649], E[1], &C[772]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203(E)); }
/* a function, avatar-draw.js:167 */
static V b204(V *E) {
{ V l_2217 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2217.t != T_OBJ || l_2217.o->kind != K_ARR) js_bad("for of"); else for (int i_2218 = 0; i_2218 < l_2217.o->n; i_2218++) { V m_1395 = l_2217.o->v[i_2218]; (void)m_1395; { (void)b189(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_1395) * 0.2f)), N(0.1f), N(((num(m_1395) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_1395) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204(E)); }
/* a function, avatar-draw.js:168 */
static V b205(V *E, V p_2223) {
V x_1398 = idx(p_2223, 0); (void)x_1398; V y_1399 = idx(p_2223, 1); (void)y_1399; V q_1400 = js_mcall(E[0], W[656], M_none, 3, Vs({ N(((num(E[1]) * num(x_1398)) * sqrtf(((float)(1) - ((num(y_1399) * num(y_1399)) * 0.8f))))), y_1399, N((((num(x_1398) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_1400;
return q_1400;
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b206(V *E, V q_1401) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1401, 0), idx(q_1401, 1) }));
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b197(V B_1379, V H_1380, V L_1381) {
V kind_1382 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1379, W[563], &C[760]), S(W[95]) })); (void)kind_1382;
V c_1383 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1379, W[563], &C[761]), S(W[95]) })); (void)c_1383;
V l_1384 = b168(num(get(get(get(B_1379, W[563], &C[762]), W[95], &C[763]), W[26], &C[764]))); (void)l_1384;
if ((eq(kind_1382, S(W[96])))) { return UNDEF; }
V chin_1385 = js_fn(w198, nullptr, 0); (void)chin_1385;
if ((eq(kind_1382, S(W[275])))) { (void)({ auto a_2206 = H_1380; auto a_2207 = js_call(chin_1385, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2208 = 1.005f; auto a_2209 = b127(c_1383, idx(get(get(P_859, W[402], &C[765]), W[223], &C[766]), get(get(get(B_1379, W[563], &C[767]), W[73], &C[768]), W[71], &C[769])), N(0.68f)); auto a_2210 = N((float)(1)); b150(a_2206, a_2207, a_2208, a_2209, a_2210); }); }
if ((eq(kind_1382, S(W[282])))) { (void)b150(H_1380, js_call(chin_1385, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_1384))), c_1383, N((float)(1))); }
if ((eq(kind_1382, S(W[283])))) { (void)b149(H_1380, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w200, Vs({ l_1384, c_1383 }), 2), UNDEF); }
if (((eq(kind_1382, S(W[279]))) || (eq(kind_1382, S(W[280]))))) { (void)b150(H_1380, js_call(chin_1385, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_1384))), c_1383, N((float)(1)));
if (((eq(kind_1382, S(W[280]))) && ((num(idx(get(H_1380, W[586], &C[770]), 2)) > (-0.2f))))) { float w_1389 = 0.62f; (void)w_1389;
float d_1390 = ((0.75f * num(l_1384)) + 0.1f); (void)d_1390;
V o_1391 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_1389)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_1389), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_1389 * 0.8f)), N(((float)((-1)) - (d_1390 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_1390)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_1389) * 0.8f)), N(((float)((-1)) - (d_1390 * 0.5f))), N(0.85f) }), 3) }), 5), W[81], M_map, 1, Vs({ js_fn(w201, Vs({ H_1380 }), 1) })); (void)o_1391;
(void)b135(b159(o_1391, (float)(4)), c_1383, UNDEF); } }
if ((eq(kind_1382, S(W[278])))) { (void)b149(H_1380, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w202, Vs({ l_1384, c_1383 }), 2), UNDEF); }
if ((((eq(kind_1382, S(W[276]))) || (eq(kind_1382, S(W[279])))) || (eq(kind_1382, S(W[280]))))) { (void)b149(H_1380, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w203, Vs({ l_1384, c_1383 }), 2), UNDEF); }
if ((eq(kind_1382, S(W[277])))) { (void)b149(H_1380, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w204, Vs({ c_1383, l_1384 }), 2), UNDEF); }
if ((eq(kind_1382, S(W[281])))) { { V l_2220 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2220.t != T_OBJ || l_2220.o->kind != K_ARR) js_bad("for of"); else for (int i_2221 = 0; i_2221 < l_2220.o->n; i_2221++) { V m_1396 = l_2220.o->v[i_2221]; (void)m_1396; { V o_1397 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_1384)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_1384)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[81], M_map, 1, Vs({ js_fn(w205, Vs({ H_1380, m_1396 }), 2) })); (void)o_1397;
if (((num(idx(idx(o_1397, 0), 2)) > (-0.25f)))) { (void)b135(js_mcall(o_1397, W[81], M_map, 1, Vs({ js_fn(w206, Vs({ H_1380 }), 1) })), c_1383, N((0.05f * num(get(H_1380, W[654], &C[773]))))); } } } } }
return UNDEF;
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b207(V B_1402, V H_1403, float m_1404, V near_1405) {
V q_1406 = js_mcall(H_1403, W[656], M_none, 3, Vs({ N((m_1404 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_1406;
V kind_1407 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1402, W[563], &C[774]), S(W[97]) })); (void)kind_1407;
if ((!eq(B((num(idx(q_1406, 2)) >= 0.15f)), near_1405))) { return UNDEF; }
float s_1408 = (num(b169(num(get(get(get(B_1402, W[563], &C[775]), W[97], &C[776]), W[23], &C[777])))) * 0.22f); (void)s_1408;
V c_1409 = b130(idx(get(get(P_859, W[402], &C[778]), W[223], &C[779]), get(get(get(B_1402, W[563], &C[780]), W[73], &C[781]), W[71], &C[782])), N((tru(near_1405) ? 0.1f : 0.05f))); (void)c_1409;
V o_1410 = js_mcall(H_1403, W[655], M_none, 2, Vs({ idx(q_1406, 0), idx(q_1406, 1) })); (void)o_1410;
V w_1411 = js_call(mix_868, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_1403, W[586], &C[783]), 0)))) })); (void)w_1411;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(o_1410, 0), idx(o_1410, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ get(H_1403, W[653], &C[784]) }));
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N((s_1408 * num(get(H_1403, W[654], &C[785])))), N((s_1408 * num(get(H_1403, W[654], &C[786])))) }));
if ((eq(kind_1407, S(W[152])))) { int d_1412 = (((num(idx(q_1406, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_1412;
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N(((float)((-d_1412)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(((float)(d_1412) * 1.2f)), N(0.6f), N(((float)(d_1412) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(((float)(d_1412) * 0.1f)), N((-1.1f)), N(((float)((-d_1412)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], c_1409, &C[787]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } else { (void)b137(N((float)(0)), N((float)(0)), w_1411, N(1.12f), N((float)(0)), c_1409); }
if (tru(near_1405)) { (void)b137(N((float)(0)), N((float)(0)), N((num(w_1411) * 0.5f)), N(0.6f), N((float)(0)), b130(c_1409, N(0.18f))); }
if ((eq(kind_1407, S(W[293])))) { (void)b136(N((float)(0)), N(1.25f), N(0.34f), S(W[710])); }
if ((eq(kind_1407, S(W[294])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_871) }));
set(g_883, W[646], val(0.24f), &C[788]);
set(g_883, W[647], S(W[710]), &C[789]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b209(V *E) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_883, W[649], E[0], &C[798]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209(E)); }
/* a function, avatar-draw.js:175 */
static V b210(V *E, V p_2224) {
V a_1429 = idx(p_2224, 0); (void)a_1429; V y_1430 = idx(p_2224, 1); (void)y_1430; return js_mcall(E[0], W[656], M_none, 3, Vs({ N((sinf(num(a_1429)) * 1.04f)), y_1430, N((cosf(num(a_1429)) * 1.04f)) }));
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b211(V q_1431) {
return ((num(idx(q_1431, 2)) > (-0.05f)));
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b212(V *E, V q_1432) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1432, 0), idx(q_1432, 1) }));
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b213(V *E) {
bool dark_1434 = (((eq(E[0], S(W[296]))) || (eq(E[0], S(W[246])))) || (eq(E[0], S(W[248])))); (void)dark_1434;
if ((eq(E[0], S(W[238])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[712], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[297])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[298])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_870) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[296])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[246])))) { (void)b190(1.35f, 0.55f); } else { if ((eq(E[0], S(W[248])))) { (void)b191(1.25f); } else { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_871) })); } } } } } }
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], ((dark_1434) ? E[2] : E[3]), &C[803]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
set(g_883, W[646], val(0.17f), &C[804]);
set(g_883, W[647], E[2], &C[805]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr);
if ((dark_1434)) { (void)b189(S(W[713]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213(E)); }
/* glasses, avatar-draw.js:173 */
static V b208(V B_1413, V H_1414) {
V kind_1415 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1413, W[563], &C[790]), S(W[98]) })); (void)kind_1415;
if ((eq(kind_1415, S(W[96])))) { return UNDEF; }
V c_1416 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1413, W[563], &C[791]), S(W[98]) })); (void)c_1416;
V s_1417 = js_call(mix_868, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_1413, W[563], &C[792]), W[98], &C[793]), W[23], &C[794]) })); (void)s_1417;
float X_1418 = (0.4f * num(js_call(mix_868, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_1413, W[563], &C[795]), W[87], &C[796]), W[27], &C[797]) })))); (void)X_1418;
V glass_1419 = S(W[711]); (void)glass_1419;
if ((eq(kind_1415, S(W[302])))) { (void)b149(H_1414, N((-X_1418)), N(0.06f), (0.4f * num(s_1417)), js_fn(w209, Vs({ c_1416 }), 1), UNDEF);
V o_1420 = js_arr(nullptr, 0); (void)o_1420;
{ int i_1421 = 0; (void)i_1421; for (; ((i_1421 <= 14)); i_1421++) { V a_1422 = js_call(mix_868, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_1421) / (float)(14))) })); (void)a_1422;
V q_1423 = js_mcall(H_1414, W[656], M_none, 3, Vs({ N((sinf(num(a_1422)) * 1.02f)), N((0.22f + ((0.22f * num(a_1422)) / 1.5f))), N((cosf(num(a_1422)) * 1.f)) })); (void)q_1423;
if (((num(idx(q_1423, 2)) > (float)(0)))) { (void)js_mcall(o_1420, W[431], M_push, 1, Vs({ js_mcall(H_1414, W[655], M_none, 2, Vs({ idx(q_1423, 0), idx(q_1423, 1) })) })); } } }
(void)b134(o_1420, N((0.06f * num(get(H_1414, W[654], &C[799])))), c_1416, UNDEF);
return UNDEF; }
if (((eq(kind_1415, S(W[300]))) || (eq(kind_1415, S(W[301]))))) { V o_1424 = js_arr(nullptr, 0); (void)o_1424;
{ int i_1426 = 0; (void)i_1426; for (; ((i_1426 <= 10)); i_1426++) { V a_1427 = js_call(mix_868, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_1426) / (float)(10))) })); (void)a_1427;
(void)js_mcall(o_1424, W[431], M_push, 1, Vs({ js_arr(Vs({ a_1427, N(((0.3f * num(s_1417)) + 0.06f)) }), 2) })); } }
{ int i_1428 = 10; (void)i_1428; for (; ((i_1428 >= 0)); i_1428--) { (void)js_mcall(o_1424, W[431], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_868, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_1428) / (float)(10))) })), N(((((-0.24f) * num(s_1417)) + 0.06f) + (0.1f * expf(((-powr((float)((i_1428 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_1425 = js_mcall(js_mcall(js_mcall(o_1424, W[81], M_map, 1, Vs({ js_fn(w210, Vs({ H_1414 }), 1) })), W[80], M_filter, 1, Vs({ js_fn(w211, nullptr, 0) })), W[81], M_map, 1, Vs({ js_fn(w212, Vs({ H_1414 }), 1) })); (void)p_1425;
if ((eq(kind_1415, S(W[301])))) { (void)b135(p_1425, c_1416, N((0.16f * num(get(H_1414, W[654], &C[800])))));
(void)b135(p_1425, b127(c_1416, S(W[180]), N(0.75f)), N((0.01f * num(get(H_1414, W[654], &C[801]))))); } else { (void)b135(p_1425, c_1416, N((0.04f * num(get(H_1414, W[654], &C[802]))))); }
return UNDEF; }
{ V l_2225 = ((eq(kind_1415, S(W[299]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_2225.t != T_OBJ || l_2225.o->kind != K_ARR) js_bad("for of"); else for (int i_2226 = 0; i_2226 < l_2225.o->n; i_2226++) { V m_1433 = l_2225.o->v[i_2226]; (void)m_1433; { (void)b149(H_1414, N((num(m_1433) * X_1418)), N(0.06f), (0.4f * num(s_1417)), js_fn(w213, Vs({ kind_1415, m_1433, c_1416, glass_1419 }), 4), UNDEF); } } }
if ((eq(kind_1415, S(W[299])))) { V p_1435 = js_arr(Vs({ js_mcall(H_1414, W[657], M_none, 3, Vs({ N((X_1418 + (0.36f * num(s_1417)))), N((-0.05f)), N(0.85f) })), js_mcall(H_1414, W[657], M_none, 3, Vs({ N((X_1418 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_1414, W[657], M_none, 3, Vs({ N((X_1418 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_1435;
if (((num(idx(get(H_1414, W[586], &C[806]), 2)) > 0.1f))) { (void)b134(p_1435, N((0.035f * num(get(H_1414, W[654], &C[807])))), c_1416, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_1414, W[586], &C[808]), 2)) > 0.1f))) { (void)b134(js_arr(Vs({ js_mcall(H_1414, W[657], M_none, 3, Vs({ N(((-X_1418) + (0.37f * num(s_1417)))), N(0.1f), N(0.96f) })), js_mcall(H_1414, W[657], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_1414, W[657], M_none, 3, Vs({ N((X_1418 - (0.37f * num(s_1417)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_1414, W[654], &C[809])))), c_1416, UNDEF); }
{ V l_2228 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2228.t != T_OBJ || l_2228.o->kind != K_ARR) js_bad("for of"); else for (int i_2229 = 0; i_2229 < l_2228.o->n; i_2229++) { V m_1436 = l_2228.o->v[i_2229]; (void)m_1436; { V a_1437 = js_mcall(H_1414, W[656], M_none, 3, Vs({ N((num(m_1436) * (X_1418 + (0.37f * num(s_1417))))), N(0.12f), N(0.8f) })); (void)a_1437;
V b_1438 = js_mcall(H_1414, W[656], M_none, 3, Vs({ N((num(m_1436) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_1438;
if ((((num(idx(a_1437, 2)) > 0.1f)) || ((num(idx(b_1438, 2)) > 0.2f)))) { V p_1439 = js_mcall(H_1414, W[655], M_none, 2, Vs({ idx(a_1437, 0), idx(a_1437, 1) })); (void)p_1439;
V q_1440 = js_mcall(H_1414, W[655], M_none, 2, Vs({ idx(b_1438, 0), idx(b_1438, 1) })); (void)q_1440;
if (((num(idx(a_1437, 2)) > (-0.2f)))) { (void)b134(js_arr(Vs({ p_1439, q_1440 }), 2), N((0.07f * num(get(H_1414, W[654], &C[810])))), c_1416, UNDEF); } } } } }
return UNDEF;
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b215(V *E) {
if ((eq(E[0], S(W[285])))) { (void)b137(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b127(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[286])))) { { V l_2234 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_2234.t != T_OBJ || l_2234.o->kind != K_ARR) js_bad("for of"); else for (int i_2235 = 0; i_2235 < l_2234.o->n; i_2235++) { V t_2236 = l_2234.o->v[i_2235]; V x_1449 = idx(t_2236, 0); (void)x_1449; V y_1450 = idx(t_2236, 1); (void)y_1450; { (void)b136(N((num(E[3]) * num(x_1449))), y_1450, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[288])))) { (void)b189(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b189(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[246])))) { (void)b190((float)(1), 0.45f);
set(g_883, W[649], E[2], &C[816]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[290])))) { { V l_2237 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_2237.t != T_OBJ || l_2237.o->kind != K_ARR) js_bad("for of"); else for (int i_2238 = 0; i_2238 < l_2237.o->n; i_2238++) { V y_1451 = l_2237.o->v[i_2238]; (void)y_1451; { (void)b189(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_1451) * 0.3f))), N((num(E[3]) * 1.4f)), y_1451 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[287]))))) { (void)b136(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[289]))))) { (void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[712], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_883, W[649], S(W[716]), &C[817]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
set(g_883, W[649], E[2], &C[818]);
(void)js_mcall(g_883, W[709], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[291]))))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_883, W[649], S(W[215]), &C[819]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); }
return UNDEF;
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215(E)); }
/* marks, avatar-draw.js:183 */
static V b214(V B_1441, V H_1442, V skin_1443) {
V kind_1444 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1441, W[563], &C[811]), S(W[114]) })); (void)kind_1444;
if ((eq(kind_1444, S(W[96])))) { return UNDEF; }
V c_1445 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1441, W[563], &C[812]), S(W[114]) })); (void)c_1445;
V s_1446 = b169(num(get(get(get(B_1441, W[563], &C[813]), W[114], &C[814]), W[23], &C[815]))); (void)s_1446;
V ink_1447 = (((b129(skin_1443) < 0.3f)) ? b127(skin_1443, S(W[714]), N(0.6f)) : b127(skin_1443, S(W[715]), N(0.55f))); (void)ink_1447;
{ V l_2231 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2231.t != T_OBJ || l_2231.o->kind != K_ARR) js_bad("for of"); else for (int i_2232 = 0; i_2232 < l_2231.o->n; i_2232++) { V m_1448 = l_2231.o->v[i_2232]; (void)m_1448; { (void)b149(H_1442, N((num(m_1448) * 0.58f)), N((-0.24f)), (0.2f * num(s_1446)), js_fn(w215, Vs({ kind_1444, skin_1443, c_1445, m_1448, ink_1447 }), 5), UNDEF); } } }
return UNDEF;
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b217(V *E, V b_1458) {
return b214(b_1458, E[0], E[1]);
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b218(V *E, V b_1459) {
return b197(b_1459, E[0], UNDEF);
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b220(V *E) {
return b195(js_mcall(P_859, W[22], M_none, 2, Vs({ get(E[0], W[563], &C[831]), S(W[93]) })), E[1], E[2], num(get(get(E[3], W[83], &C[832]), W[429], &C[833])));
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220(E)); }
/* a function, avatar-draw.js:193 */
static V b219(V *E, V b_1460) {
V c_1461 = ({ auto t_2240 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1460, W[563], &C[827]), S(W[93]) })); tru(t_2240) ? t_2240 : E[0]; }); (void)c_1461;
(void)b149(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_868, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_1460, W[563], &C[828]), W[93], &C[829]), W[23], &C[830]) })))), js_fn(w220, Vs({ b_1460, c_1461, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b222(V *E) {
return ({ auto a_2246 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(E[0], W[563], &C[840]), S(W[87]) })); auto a_2247 = E[1]; auto a_2248 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(E[0], W[563], &C[841]), S(W[87]) })); auto a_2249 = E[2]; auto a_2250 = mx(num(get(get(E[3], W[83], &C[842]), W[446], &C[843])), num(({ auto t_2244 = get(E[3], W[717], &C[844]); tru(t_2244) ? t_2244 : N((float)(0)); }))); auto a_2251 = ({ auto t_2245 = get(E[3], W[668], &C[845]); tru(t_2245) ? t_2245 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b192(a_2246, a_2247, a_2248, a_2249, a_2250, a_2251); });
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222(E)); }
/* a function, avatar-draw.js:194 */
static V b221(V *E, V b_1462) {
float X_1463 = (0.4f * num(js_call(mix_868, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_1462, W[563], &C[834]), W[87], &C[835]), W[27], &C[836]) })))); (void)X_1463;
float s_1464 = (0.285f * num(js_call(mix_868, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_1462, W[563], &C[837]), W[87], &C[838]), W[23], &C[839]) })))); (void)s_1464;
{ V l_2241 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2241.t != T_OBJ || l_2241.o->kind != K_ARR) js_bad("for of"); else for (int i_2242 = 0; i_2242 < l_2241.o->n; i_2242++) { V m_1465 = l_2241.o->v[i_2242]; (void)m_1465; { (void)b149(E[0], N((num(m_1465) * X_1463)), N(0.06f), s_1464, js_fn(w222, Vs({ b_1462, m_1465, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b224(V *E) {
return b193(E[0], E[1], E[2].o->v[0]);
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224(E)); }
/* a function, avatar-draw.js:195 */
static V b223(V *E, V b_1466) {
V kind_1467 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_1466, W[563], &C[846]), S(W[89]) })); (void)kind_1467;
Obj *c_1468 = box(js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1466, W[563], &C[847]), S(W[89]) })));
if (((fabsf((b129(c_1468->v[0]) - b129(E[0]))) < 0.1f))) { bset(c_1468, b127(c_1468->v[0], ((tru(E[1])) ? PALE_875 : DARK_873), N(0.4f))); }
float up_1469 = ((0.44f + (0.1f * (num(get(get(get(b_1466, W[563], &C[848]), W[87], &C[849]), W[23], &C[850])) - 0.5f))) + (0.1f * num(get(get(E[2], W[83], &C[851]), W[429], &C[852])))); (void)up_1469;
float X_1470 = (0.42f * num(js_call(mix_868, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_1466, W[563], &C[853]), W[87], &C[854]), W[27], &C[855]) })))); (void)X_1470;
{ V l_2252 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2252.t != T_OBJ || l_2252.o->kind != K_ARR) js_bad("for of"); else for (int i_2253 = 0; i_2253 < l_2252.o->n; i_2253++) { V m_1471 = l_2252.o->v[i_2253]; (void)m_1471; { (void)b149(E[3], N((num(m_1471) * X_1470)), N(up_1469), (0.27f * num(js_call(mix_868, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_1466, W[563], &C[856]), W[89], &C[857]), W[23], &C[858]) })))), js_fn(w224, Vs({ kind_1467, m_1471, O(c_1468) }), 3), UNDEF); } } }
return UNDEF;
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b226(V *E) {
return ({ auto a_2255 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(E[0], W[563], &C[862]), S(W[91]) })); auto a_2256 = E[1]; auto a_2257 = b130(E[1], N(0.45f)); b194(a_2255, a_2256, a_2257); });
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226(E)); }
/* a function, avatar-draw.js:196 */
static V b225(V *E, V b_1472) {
V c_1473 = ((tru(E[0])) ? b127(E[1], S(W[714]), N(0.4f)) : b130(E[1], N(0.3f))); (void)c_1473;
(void)b149(E[2], N((float)(0)), N((-0.22f)), num(b169(num(get(get(get(b_1472, W[563], &C[859]), W[91], &C[860]), W[23], &C[861])))), js_fn(w226, Vs({ b_1472, c_1473 }), 2), N(1.06f));
return UNDEF;
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b216(V B_1452, V L_1453) {
V H_1454 = get(B_1452, W[237], &C[820]); (void)H_1454;
V skin_1455 = idx(get(get(P_859, W[402], &C[821]), W[223], &C[822]), get(get(get(B_1452, W[563], &C[823]), W[73], &C[824]), W[71], &C[825])); (void)skin_1455;
bool dark_1456 = (b129(skin_1455) < 0.3f); (void)dark_1456;
V ink_1457 = ((dark_1456) ? b127(skin_1455, S(W[714]), N(0.62f)) : b127(skin_1455, S(W[715]), N(0.62f))); (void)ink_1457;
if (((num(idx(get(H_1454, W[586], &C[826]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_1453, 2, Vs({ S(W[114]), js_fn(w217, Vs({ H_1454, skin_1455 }), 2) }));
(void)js_call(L_1453, 2, Vs({ S(W[95]), js_fn(w218, Vs({ H_1454 }), 1) }));
(void)js_call(L_1453, 2, Vs({ S(W[93]), js_fn(w219, Vs({ ink_1457, H_1454, B_1452 }), 3) }));
(void)js_call(L_1453, 2, Vs({ S(W[87]), js_fn(w221, Vs({ H_1454, skin_1455, B_1452 }), 3) }));
(void)js_call(L_1453, 2, Vs({ S(W[89]), js_fn(w223, Vs({ skin_1455, val(dark_1456), B_1452, H_1454 }), 4) }));
(void)js_call(L_1453, 2, Vs({ S(W[91]), js_fn(w225, Vs({ val(dark_1456), skin_1455, H_1454 }), 3) }));
return UNDEF;
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b228(V *E, float m_1485, float x_1486, float w_1487, float h_1488, float d_1489, V col_1490, float round_1491) {
V q_1492 = js_mcall(E[0], W[656], M_none, 3, Vs({ N((m_1485 * x_1486)), N((-0.04f)), N((float)(0)) })); (void)q_1492;
V o_1493 = js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1492, 0), idx(q_1492, 1) })); (void)o_1493;
float W_1494 = (((w_1487 * fabsf(num(idx(get(E[0], W[427], &C[871]), 0)))) + (d_1489 * fabsf(num(idx(get(E[0], W[586], &C[872]), 0))))) * num(get(E[0], W[654], &C[873]))); (void)W_1494;
float T_1495 = (h_1488 * num(get(E[0], W[654], &C[874]))); (void)T_1495;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(o_1493, 0), idx(o_1493, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ get(E[0], W[653], &C[875]) }));
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[712], M_roundRect, 5, Vs({ N(((-W_1494) / (float)(2))), N(((-T_1495) / (float)(2))), N(W_1494), N(T_1495), N(((mn(W_1494, T_1495) / (float)(2)) * round_1491)) }));
set(g_883, W[649], col_1490, &C[876]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b229(V *E, V p_2264) {
V x_1511 = idx(p_2264, 0); (void)x_1511; V y_1512 = idx(p_2264, 1); (void)y_1512; V q_1513 = js_mcall(E[0], W[656], M_none, 3, Vs({ N((num(E[1]) * num(x_1511))), y_1512, N((float)(0)) })); (void)q_1513;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1513, 0), idx(q_1513, 1) }));
return UNDEF;
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b230(V *E, V p_2265) {
V x_1514 = idx(p_2265, 0); (void)x_1514; V y_1515 = idx(p_2265, 1); (void)y_1515; V q_1516 = js_mcall(E[0], W[656], M_none, 3, Vs({ N((num(E[1]) * num(x_1514))), y_1515, N(0.05f) })); (void)q_1516;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1516, 0), idx(q_1516, 1) }));
return UNDEF;
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b231(V *E, V t_1522) {
return ({ V t_2269 = E[0]; V t_2270 = ({ V t_2271 = js_arr(nullptr, 0); js_push_all(t_2271, t_1522); t_2271; }); js_mcall(t_2269, W[656], M_none, t_2270.o->n, t_2270.o->v); });
}
static V w231(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b231(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b232(V *E, V t_1524) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(t_1524, 0), idx(t_1524, 1) }));
}
static V w232(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b232(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b227(V B_1474, V H_1475, V back_1476) {
V kind_1477 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1474, W[563], &C[863]), S(W[99]) })); (void)kind_1477;
if ((eq(kind_1477, S(W[96])))) { return UNDEF; }
V c_1478 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1474, W[563], &C[864]), S(W[99]) })); (void)c_1478;
V s_1479 = b169(num(get(get(get(B_1474, W[563], &C[865]), W[99], &C[866]), W[23], &C[867]))); (void)s_1479;
V hat_1480 = idx(HATS_906, js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1474, W[563], &C[868]), S(W[103]) }))); (void)hat_1480;
V hair_1481 = idx(HAIR_905, js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1474, W[563], &C[869]), S(W[85]) }))); (void)hair_1481;
float R_1482 = (tru(get(hair_1481, W[688], &C[870])) ? 1.3f : 1.17f); (void)R_1482;
V soft_1483 = b130(c_1478, N(0.3f)); (void)soft_1483;
V cup_1484 = js_fn(w228, Vs({ H_1475 }), 1); (void)cup_1484;
if (((eq(kind_1477, S(W[304]))) || (eq(kind_1477, S(W[305]))))) { { V l_2258 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2258.t != T_OBJ || l_2258.o->kind != K_ARR) js_bad("for of"); else for (int i_2259 = 0; i_2259 < l_2258.o->n; i_2259++) { V m_1496 = l_2258.o->v[i_2259]; (void)m_1496; { V q_1497 = js_mcall(H_1475, W[656], M_none, 3, Vs({ N((num(m_1496) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_1497;
if ((!eq(B((num(idx(q_1497, 2)) < (-0.12f))), back_1476))) { continue; }
V o_1498 = js_mcall(H_1475, W[655], M_none, 2, Vs({ idx(q_1497, 0), idx(q_1497, 1) })); (void)o_1498;
V e_1499 = js_mcall(H_1475, W[655], M_none, 2, Vs({ idx(q_1497, 0), N((num(idx(q_1497, 1)) - (0.3f * num(s_1479)))) })); (void)e_1499;
if ((eq(kind_1477, S(W[304])))) { (void)b134(js_arr(Vs({ o_1498, e_1499 }), 2), N(((0.11f * num(s_1479)) * num(get(H_1475, W[654], &C[877])))), c_1478, UNDEF); }
(void)b136(idx(o_1498, 0), idx(o_1498, 1), N(((0.12f * num(s_1479)) * num(get(H_1475, W[654], &C[878])))), c_1478); } } }
return UNDEF; }
if ((!tru(back_1476) && (!eq(kind_1477, S(W[694]))))) { V o_1500 = js_arr(nullptr, 0); (void)o_1500;
float sq_1501 = ((eq(kind_1477, S(W[238]))) ? 0.55f : (float)(1)); (void)sq_1501;
float w_1502 = ((((eq(kind_1477, S(W[265]))) ? 0.07f : ((eq(kind_1477, S(W[238]))) ? 0.1f : 0.13f)) * sqrtf(num(s_1479))) * num(get(H_1475, W[654], &C[879]))); (void)w_1502;
{ int i_1503 = 0; (void)i_1503; for (; ((i_1503 <= 28)); i_1503++) { float a_1504 = (((float)(i_1503) / (float)(28)) * PI_870); (void)a_1504;
float ca_1505 = cosf(a_1504); (void)ca_1505;
float sa_1506 = sinf(a_1504); (void)sa_1506;
V q_1507 = js_mcall(H_1475, W[656], M_none, 3, Vs({ N(((sgn(ca_1505) * powr(fabsf(ca_1505), sq_1501)) * R_1482)), N((powr(sa_1506, sq_1501) * (R_1482 + 0.02f))), N((float)(0)) })); (void)q_1507;
if (((eq(hat_1480, N((float)(1)))) && ((sa_1506 > 0.5f)))) { if (tru(js_len(o_1500))) { (void)b134(o_1500, N(w_1502), c_1478, UNDEF); }
js_set(o_1500, W[718], val(0), &C[880]);
continue; }
(void)js_mcall(o_1500, W[431], M_push, 1, Vs({ js_mcall(H_1475, W[655], M_none, 2, Vs({ idx(q_1507, 0), idx(q_1507, 1) })) })); } }
(void)b134(o_1500, N(w_1502), c_1478, UNDEF);
if (((eq(kind_1477, S(W[307]))) && (!eq(hat_1480, N((float)(1)))))) { { V l_2261 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2261.t != T_OBJ || l_2261.o->kind != K_ARR) js_bad("for of"); else for (int i_2262 = 0; i_2262 < l_2261.o->n; i_2262++) { V m_1508 = l_2261.o->v[i_2262]; (void)m_1508; { V a_1509 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[81], M_map, 1, Vs({ js_fn(w229, Vs({ H_1475, m_1508 }), 2) })); (void)a_1509;
(void)b135(a_1509, c_1478, N((0.1f * num(get(H_1475, W[654], &C[881])))));
V z_1510 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[81], M_map, 1, Vs({ js_fn(w230, Vs({ H_1475, m_1508 }), 2) })); (void)z_1510;
if (((num(idx(get(H_1475, W[586], &C[882]), 2)) > (float)(0)))) { (void)b135(z_1510, b127(c_1478, S(W[220]), N(0.7f)), N((0.03f * num(get(H_1475, W[654], &C[883]))))); } } } } } }
{ V l_2266 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2266.t != T_OBJ || l_2266.o->kind != K_ARR) js_bad("for of"); else for (int i_2267 = 0; i_2267 < l_2266.o->n; i_2267++) { V m_1517 = l_2266.o->v[i_2267]; (void)m_1517; { V z_1518 = idx(js_mcall(H_1475, W[656], M_none, 3, Vs({ N((num(m_1517) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_1518;
if ((!eq(B((num(z_1518) < (-0.25f))), back_1476))) { continue; }
if ((eq(kind_1477, S(W[265])))) { (void)js_call(cup_1484, 7, Vs({ m_1517, N(1.12f), N((0.2f * num(s_1479))), N((0.56f * num(s_1479))), N((0.56f * num(s_1479))), c_1478, N((float)(1)) }));
continue; }
float h_1519 = (0.92f * num(s_1479)); (void)h_1519;
bool sq_1520 = eq(kind_1477, S(W[238])); (void)sq_1520;
(void)js_call(cup_1484, 7, Vs({ m_1517, N(1.03f), N((0.13f * num(s_1479))), N((h_1519 * 0.84f)), N((0.66f * num(s_1479))), soft_1483, N((float)(1)) }));
(void)js_call(cup_1484, 7, Vs({ m_1517, N((1.24f + (0.05f * (num(s_1479) - (float)(1))))), N((0.3f * num(s_1479))), N(h_1519), N((0.78f * num(s_1479))), c_1478, N(((sq_1520) ? 0.5f : 0.95f)) }));
if (((num(z_1518) > 0.3f))) { (void)js_call(cup_1484, 7, Vs({ m_1517, N(1.24f), N(0.1f), N((h_1519 * 0.46f)), N((0.4f * num(s_1479))), soft_1483, N((float)(1)) })); } } } }
if (((eq(kind_1477, S(W[306]))) && !tru(back_1476))) { V p_1521 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[81], M_map, 1, Vs({ js_fn(w231, Vs({ H_1475 }), 1) })); (void)p_1521;
if (((num(idx(idx(p_1521, 1), 2)) > (float)(0)))) { V q_1523 = js_mcall(p_1521, W[81], M_map, 1, Vs({ js_fn(w232, Vs({ H_1475 }), 1) })); (void)q_1523;
(void)b134(q_1523, N((0.07f * num(get(H_1475, W[654], &C[884])))), c_1478, UNDEF);
(void)b136(idx(idx(q_1523, 2), 0), idx(idx(q_1523, 2), 1), N((0.12f * num(get(H_1475, W[654], &C[885])))), c_1478); } }
return UNDEF;
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b132(V av_970, V id_971, V c_972) {
return ({ auto t_2272 = js_mcall(P_859, W[30], M_trim, 2, Vs({ av_970, id_971 })); tru(t_2272) ? t_2272 : b131(c_972); });
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b234(V *E, float k_1542, V y_1543) {
return js_arr(Vs({ y_1543, N((k_1542 * num(E[0]))) }), 2);
}
static V w234(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b234(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b236(V *E) {
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N((float)(1)), js_call(cl_869, 3, Vs({ N(((float)(1) - (1.1f * num(idx(get(E[0], W[586], &C[896]), 1))))), N(0.4f), N((float)(1)) })) }));
(void)b136(N((float)(0)), N((float)(0)), N((float)(1)), E[1]);
if (tru(E[2])) { (void)b136(N((float)(0)), N((float)(0)), N(0.9f), E[2]);
(void)b136(N((float)(0)), N((float)(0)), N(0.79f), E[1]);
(void)b135(HOME_931, E[2], UNDEF); }
return UNDEF;
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236(E)); }
/* badge, avatar-draw.js:214 */
static V b235(V *E, V y_1544, V r_1545, V z0_1546, V col_1547, V hole_1548) {
return b149(E[0], N((float)(0)), y_1544, num(r_1545), js_fn(w236, Vs({ E[0], col_1547, hole_1548 }), 3), z0_1546);
}
static V w235(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b235(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b238(V *E, V p_2274) {
V a_1559 = idx(p_2274, 0); (void)a_1559; V r_1560 = idx(p_2274, 1); (void)r_1560; V y_1561 = idx(p_2274, 2); (void)y_1561; V q_1562 = js_mcall(E[0], W[656], M_none, 3, Vs({ N((sinf(num(a_1559)) * num(r_1560))), y_1561, N(((num(E[1]) * cosf(num(a_1559))) * num(r_1560))) })); (void)q_1562;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1562, 0), idx(q_1562, 1) }));
return UNDEF;
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b237(V *E, float m_1549, V col_1550) {
V o_1551 = js_arr(nullptr, 0); (void)o_1551;
int N_1552 = 14; (void)N_1552;
float a0_1553 = 1.12f; (void)a0_1553;
{ int i_1555 = 0; (void)i_1555; for (; ((i_1555 <= N_1552)); i_1555++) { V a_1556 = js_call(mix_868, 3, Vs({ N((-a0_1553)), N(a0_1553), N(((float)(i_1555) / (float)(N_1552))) })); (void)a_1556;
(void)js_mcall(o_1551, W[431], M_push, 1, Vs({ js_arr(Vs({ a_1556, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_1556) / a0_1553), (float)(2))))) }), 3) })); } }
{ int i_1557 = N_1552; (void)i_1557; for (; ((i_1557 >= 0)); i_1557--) { V a_1558 = js_call(mix_868, 3, Vs({ N((-a0_1553)), N(a0_1553), N(((float)(i_1557) / (float)(N_1552))) })); (void)a_1558;
(void)js_mcall(o_1551, W[431], M_push, 1, Vs({ js_arr(Vs({ a_1558, N(((1.1f + (0.8f * powr(cosf((((num(a_1558) / a0_1553) * PI_870) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_1558) / a0_1553), (float)(2)))) - (0.2f * cosf((((num(a_1558) / a0_1553) * PI_870) / (float)(2)))))) }), 3) })); } }
V p_1554 = js_mcall(o_1551, W[81], M_map, 1, Vs({ js_fn(w238, Vs({ E[2], val(m_1549) }), 2) })); (void)p_1554;
(void)b135(p_1554, col_1550, N((0.07f * num(get(E[2], W[654], &C[897])))));
return UNDEF;
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b239(V *E, V r_1563, V y_1564, V col_1565, float w_1566) {
V o_1567 = js_arr(nullptr, 0); (void)o_1567;
{ int i_1568 = 0; (void)i_1568; for (; ((i_1568 < 40)); i_1568++) { float a_1569 = (((float)(i_1568) / (float)(40)) * TAU_871); (void)a_1569;
V q_1570 = js_mcall(E[0], W[656], M_none, 3, Vs({ N((sinf(a_1569) * num(js_call(r_1563, 1, Vs({ N(a_1569) }))))), js_call(y_1564, 1, Vs({ N(a_1569) })), N((cosf(a_1569) * num(js_call(r_1563, 1, Vs({ N(a_1569) }))))) })); (void)q_1570;
(void)js_mcall(o_1567, W[431], M_push, 1, Vs({ js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1570, 0), idx(q_1570, 1) })) })); } }
(void)b135(o_1567, col_1565, N((w_1566 * num(get(E[0], W[654], &C[898])))));
return UNDEF;
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b240(V *E, float h_1571, float r_1572) {
V o_1573 = js_arr(nullptr, 0); (void)o_1573;
{ int i_1574 = 0; (void)i_1574; for (; ((i_1574 <= 8)); i_1574++) { float a_1575 = ((((float)(i_1574) / (float)(8)) * PI_870) / (float)(2)); (void)a_1575;
(void)js_mcall(o_1573, W[431], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_1575) * h_1571))), N(((r_1572 * num(E[1])) * mx(0.04f, powr(cosf(a_1575), 0.75f)))) }), 2) })); } }
(void)b155(E[2], o_1573, E[3]);
return UNDEF;
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b241(V *E, V x_1580, V i_1581) {
V t_1582 = js_mcall(E[0], W[656], M_none, 3, Vs({ x_1580, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_1581)), N((1.05f * num(E[2]))) })); (void)t_1582;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(t_1582, 0), idx(t_1582, 1) }));
return UNDEF;
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b242(V *E) {
return (1.62f * num(E[0]));
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242(E)); }
/* a function, avatar-draw.js:221 */
static float b243(V *E, float a_1585) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_1585))));
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b244(V *E, float a_1586) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_1586)))) * num(E[0]));
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b245(V *E, V a_1587) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_1587)), (float)(2))));
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b246(V *E, V t_1591) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ N(((num(idx(t_1591, 0)) * num(E[1])) * (float)((tru(get(E[0], W[658], &C[908])) ? (-1) : 1)))), N(((num(idx(t_1591, 1)) * num(E[1])) + 0.02f)) }));
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b247(V *E, V t_1605) {
return ({ V t_2278 = E[0]; V t_2279 = ({ V t_2280 = js_arr(nullptr, 0); js_push_all(t_2280, t_1605); t_2280; }); js_mcall(t_2278, W[656], M_none, t_2279.o->n, t_2279.o->v); });
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b248(V q_1606, V t_1607) {
return js_add(q_1606, idx(t_1607, 2));
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b249(V a_1608, V b_1609) {
return (num(idx(a_1608, 0)) - num(idx(b_1609, 0)));
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b251(V *E, V q_1612) {
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(q_1612, 0), idx(q_1612, 1) }));
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b250(V *E, V p_2281) {
V front_1610 = idx(p_2281, 0); (void)front_1610; V f_1611 = idx(p_2281, 1); (void)f_1611; return b135(js_mcall(f_1611, W[81], M_map, 1, Vs({ js_fn(w251, Vs({ E[0] }), 1) })), (tru(front_1610) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[654], &C[910])))));
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b252(V *E) {
if ((tru(E[0]))) { (void)b190(1.3f, 0.45f);
set(g_883, W[649], E[1], &C[912]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } else { (void)b136(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252(E)); }
/* a function, avatar-draw.js:231 */
static V b253(V *E, V t_1627) {
V p_1628 = js_mcall(E[0], W[656], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_1627, 0)))), idx(t_1627, 1), idx(t_1627, 2) })); (void)p_1628;
return js_mcall(E[0], W[655], M_none, 2, Vs({ idx(p_1628, 0), idx(p_1628, 1) }));
return UNDEF;
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b254(V *E, V t_1647) {
return ({ V t_2304 = E[0]; V t_2305 = ({ V t_2306 = js_arr(nullptr, 0); js_push_all(t_2306, t_1647); t_2306; }); js_mcall(t_2304, W[655], M_none, t_2305.o->n, t_2305.o->v); });
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b255(V *E, V t_1651) {
return js_mcall(E[0], W[657], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_1651, 0))) * num(E[2]))), idx(t_1651, 1), idx(t_1651, 2) }));
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b140(V *E, V j_1013) {
return js_add(idx(E[0], j_1013), ((num(idx(E[0], j_1013)) - (num(js_add(idx(E[1], j_1013), idx(E[2], j_1013))) / (float)(2))) * num(E[3])));
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b139(V a_1006, V e_1007, V b_1008, float n_1009, float k_1010) {
V c_1011 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[81], M_map, 1, Vs({ js_fn(w140, Vs({ e_1007, a_1006, b_1008, val(k_1010) }), 4) })); (void)c_1011;
V o_1012 = js_arr(nullptr, 0); (void)o_1012;
{ int i_1014 = 0; (void)i_1014; for (; (((float)(i_1014) <= n_1009)); i_1014++) { float t_1015 = ((float)(i_1014) / n_1009); (void)t_1015;
float u_1016 = ((float)(1) - t_1015); (void)u_1016;
float k0_1017 = (u_1016 * u_1016); (void)k0_1017;
float k1_1018 = (((float)(2) * u_1016) * t_1015); (void)k1_1018;
float k2_1019 = (t_1015 * t_1015); (void)k2_1019;
(void)js_mcall(o_1012, W[431], M_push, 1, Vs({ js_arr(Vs({ N((((k0_1017 * num(idx(a_1006, 0))) + (k1_1018 * num(idx(c_1011, 0)))) + (k2_1019 * num(idx(b_1008, 0))))), N((((k0_1017 * num(idx(a_1006, 1))) + (k1_1018 * num(idx(c_1011, 1)))) + (k2_1019 * num(idx(b_1008, 1))))), N((((k0_1017 * num(idx(a_1006, 2))) + (k1_1018 * num(idx(c_1011, 2)))) + (k2_1019 * num(idx(b_1008, 2))))) }), 3) })); } }
return o_1012;
return UNDEF;
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b256(V a_1653) {
return b161(num(a_1653), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b257(V *E, V p_2321) {
V x_1660 = idx(p_2321, 0); (void)x_1660; V y_1661 = idx(p_2321, 1); (void)y_1661; V w_1662 = idx(p_2321, 2); (void)w_1662; return js_mcall(E[0], W[656], M_none, 3, Vs({ N((num(x_1660) * num(E[1]))), N(((num(y_1661) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_1662) * num(E[1]))) }));
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b233(V B_1525, V H_1526, V back_1527) {
V kind_1528 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1525, W[563], &C[886]), S(W[103]) })); (void)kind_1528;
if ((eq(kind_1528, S(W[96])))) { return UNDEF; }
V c_1529 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1525, W[563], &C[887]), S(W[103]) })); (void)c_1529;
V z_1530 = b132(get(B_1525, W[563], &C[888]), S(W[103]), c_1529); (void)z_1530;
V s_1531 = js_call(mix_868, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_1525, W[563], &C[889]), W[103], &C[890]), W[23], &C[891]) })); (void)s_1531;
V tall_1532 = js_call(mix_868, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_1525, W[563], &C[892]), W[103], &C[893]), W[23], &C[894]) })); (void)tall_1532;
V band_1533 = ({ auto t_2273 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(B_1525, W[563], &C[895]), S(W[103]) })); tru(t_2273) ? t_2273 : b130(c_1529, N(0.3f)); }); (void)band_1533;
float y0_1534 = 0.44f; (void)y0_1534;
V Rr_1535 = js_fn(w234, Vs({ s_1531 }), 1); (void)Rr_1535;
V badge_1536 = js_fn(w235, Vs({ H_1526 }), 1); (void)badge_1536;
V peak_1537 = js_fn(w237, Vs({ s_1531, val(y0_1534), H_1526 }), 3); (void)peak_1537;
V brim_1538 = js_fn(w239, Vs({ H_1526 }), 1); (void)brim_1538;
V dome_1539 = js_fn(w240, Vs({ val(y0_1534), s_1531, H_1526, c_1529 }), 4); (void)dome_1539;
int m_1540 = ((eq(kind_1528, S(W[310]))) ? (-1) : 1); (void)m_1540;
bool peakBack_1541 = (((float)(m_1540) * num(idx(get(H_1526, W[586], &C[899]), 2))) < (-0.05f)); (void)peakBack_1541;
if (((js_retest("ap", kind_1528)) && (js_retest("Baseball|backwards", kind_1528)))) { V p_1576 = b127(c_1529, z_1530, N(0.28f)); (void)p_1576;
if (tru(back_1527)) { if ((peakBack_1541)) { (void)js_call(peak_1537, 2, Vs({ N((float)(m_1540)), p_1576 })); }
return UNDEF; }
(void)js_call(dome_1539, 1, Vs({ N(0.82f) }));
V top_1577 = js_mcall(H_1526, W[656], M_none, 3, Vs({ N((float)(0)), N((y0_1534 + 0.84f)), N((float)(0)) })); (void)top_1577;
V o_1578 = js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(top_1577, 0), idx(top_1577, 1) })); (void)o_1578;
(void)b136(idx(o_1578, 0), idx(o_1578, 1), N((0.07f * num(get(H_1526, W[654], &C[900])))), p_1576);
if (((m_1540 > 0))) { (void)js_call(badge_1536, 5, Vs({ N((y0_1534 + 0.445f)), N((0.23f * num(s_1531))), N(0.8f), z_1530, c_1529 })); } else { if (((num(idx(get(H_1526, W[586], &C[901]), 2)) > (float)(0)))) { V q_1579 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[81], M_map, 1, Vs({ js_fn(w241, Vs({ H_1526, val(y0_1534), s_1531 }), 3) })); (void)q_1579;
(void)b135(q_1579, idx(get(get(P_859, W[402], &C[902]), W[223], &C[903]), get(get(get(B_1525, W[563], &C[904]), W[73], &C[905]), W[71], &C[906])), UNDEF); } }
if (!(peakBack_1541)) { (void)js_call(peak_1537, 2, Vs({ N((float)(m_1540)), p_1576 })); }
return UNDEF; }
if (tru(back_1527)) { if (((eq(kind_1528, S(W[320]))) || (eq(kind_1528, S(W[319]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_1528, S(W[311])))) { (void)js_call(dome_1539, 2, Vs({ N((0.88f * num(tall_1532))), N(1.13f) }));
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.1f)), N((1.16f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.22f)), N((1.17f * num(s_1531))) }), 2) }), 2), band_1533);
V q_1583 = js_mcall(H_1526, W[656], M_none, 3, Vs({ N((float)(0)), N((y0_1534 + (0.98f * num(tall_1532)))), N((float)(0)) })); (void)q_1583;
V o_1584 = js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(q_1583, 0), idx(q_1583, 1) })); (void)o_1584;
(void)b136(idx(o_1584, 0), idx(o_1584, 1), N(((0.22f * num(s_1531)) * num(get(H_1526, W[654], &C[907])))), z_1530); }
if ((eq(kind_1528, S(W[312])))) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.02f)), N((1.62f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.05f)), N((1.62f * num(s_1531))) }), 2) }), 2), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.04f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (1.15f * num(tall_1532)))), N((1.12f * num(s_1531))) }), 2) }), 2), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 + 0.06f)), N((1.05f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.3f)), N((1.06f * num(s_1531))) }), 2) }), 2), z_1530); }
if ((eq(kind_1528, S(W[313])))) { (void)js_call(brim_1538, 3, Vs({ js_fn(w242, Vs({ s_1531 }), 1), js_fn(w243, Vs({ val(y0_1534) }), 1), c_1529 }));
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.08f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (0.6f * num(tall_1532)))), N((0.92f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (0.76f * num(tall_1532)))), N((0.7f * num(s_1531))) }), 2) }), 3), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 + 0.05f)), N((1.08f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.26f)), N((1.03f * num(s_1531))) }), 2) }), 2), band_1533); }
if ((eq(kind_1528, S(W[314])))) { (void)js_call(brim_1538, 3, Vs({ js_fn(w244, Vs({ s_1531 }), 1), js_fn(w245, Vs({ val(y0_1534) }), 1), c_1529 }));
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.06f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (0.62f * num(tall_1532)))), N((0.9f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (0.8f * num(tall_1532)))), N((0.6f * num(s_1531))) }), 2) }), 3), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 + 0.04f)), N((1.07f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.2f)), N((1.03f * num(s_1531))) }), 2) }), 2), band_1533); }
if ((eq(kind_1528, S(W[315])))) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.72f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.06f)), N((1.72f * num(s_1531))) }), 2) }), 2), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.04f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (0.55f * num(tall_1532)))), N((1.02f * num(s_1531))) }), 2) }), 2), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 + 0.07f)), N((1.05f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.28f)), N((1.05f * num(s_1531))) }), 2) }), 2), z_1530); }
if ((eq(kind_1528, S(W[316])))) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 + 0.1f)), N((1.1f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + (0.72f * num(tall_1532)))), N((0.94f * num(s_1531))) }), 2) }), 2), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.2f)), N((1.42f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.16f)), N((1.1f * num(s_1531))) }), 2) }), 2), b127(c_1529, z_1530, N(0.14f))); }
if ((eq(kind_1528, S(W[317])))) { V q_1588 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_1534) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_1534 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_1534 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_1534 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_1534 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_1534 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_1534 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_1534 + 0.02f)) }), 2) }), 8), W[81], M_map, 1, Vs({ js_fn(w246, Vs({ H_1526, s_1531 }), 2) })); (void)q_1588;
(void)b135(b159(q_1588, (float)(4)), c_1529, UNDEF);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.06f)), N((1.07f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.08f)), N((1.07f * num(s_1531))) }), 2) }), 2), band_1533);
V a_1589 = js_mcall(H_1526, W[655], M_none, 2, Vs({ N(0.08f), N((y0_1534 + (0.84f * num(s_1531)))) })); (void)a_1589;
V b_1590 = js_mcall(H_1526, W[655], M_none, 2, Vs({ N(0.14f), N((y0_1534 + (1.f * num(s_1531)))) })); (void)b_1590;
(void)b134(js_arr(Vs({ a_1589, b_1590 }), 2), N((0.09f * num(get(H_1526, W[654], &C[909])))), c_1529, UNDEF); }
if ((eq(kind_1528, S(W[318])))) { float r_1592 = (0.86f * num(s_1531)); (void)r_1592;
int N_1593 = 10; (void)N_1593;
float lo_1594 = (y0_1534 + 0.22f); (void)lo_1594;
V o_1595 = js_arr(nullptr, 0); (void)o_1595;
{ V l_2275 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2275.t != T_OBJ || l_2275.o->kind != K_ARR) js_bad("for of"); else for (int i_2276 = 0; i_2276 < l_2275.o->n; i_2276++) { V w_1596 = l_2275.o->v[i_2276]; (void)w_1596; { V p_1597 = js_arr(nullptr, 0); (void)p_1597;
{ int i_1600 = 0; (void)i_1600; for (; ((i_1600 <= N_1593)); i_1600++) { float a_1601 = ((((float)(i_1600) / (float)(N_1593)) * PI_870) + (tru(w_1596) ? (float)(0) : PI_870)); (void)a_1601;
float aa_1602 = (a_1601 - (PI_870 / (float)(2))); (void)aa_1602;
(void)js_mcall(p_1597, W[431], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_1602) * r_1592)), N(((lo_1594 + (0.32f * num(tall_1532))) + (tru((i_1600 % 2)) ? (0.34f * num(tall_1532)) : (float)(0)))), N((cosf(aa_1602) * r_1592)) }), 3) })); } }
{ int i_1603 = N_1593; (void)i_1603; for (; ((i_1603 >= 0)); i_1603--) { float aa_1604 = (((((float)(i_1603) / (float)(N_1593)) * PI_870) + (tru(w_1596) ? (float)(0) : PI_870)) - (PI_870 / (float)(2))); (void)aa_1604;
(void)js_mcall(p_1597, W[431], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_1604) * r_1592)), N(lo_1594), N((cosf(aa_1604) * r_1592)) }), 3) })); } }
V f_1598 = js_mcall(p_1597, W[81], M_map, 1, Vs({ js_fn(w247, Vs({ H_1526 }), 1) })); (void)f_1598;
bool front_1599 = (num(js_mcall(f_1598, W[719], M_reduce, 2, Vs({ js_fn(w248, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_1599;
(void)js_mcall(o_1595, W[431], M_push, 1, Vs({ js_arr(Vs({ B(front_1599), f_1598 }), 2) })); } } }
(void)js_mcall(js_mcall(o_1595, W[720], M_sort, 1, Vs({ js_fn(w249, nullptr, 0) })), W[721], M_forEach, 1, Vs({ js_fn(w250, Vs({ H_1526, c_1529, band_1533 }), 3) }));
{ V l_2282 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_2282.t != T_OBJ || l_2282.o->kind != K_ARR) js_bad("for of"); else for (int i_2283 = 0; i_2283 < l_2282.o->n; i_2283++) { V a_1613 = l_2282.o->v[i_2283]; (void)a_1613; { V q_1614 = js_mcall(H_1526, W[656], M_none, 3, Vs({ N((sinf(num(a_1613)) * r_1592)), N((lo_1594 + 0.16f)), N(((cosf(num(a_1613)) * r_1592) * 1.02f)) })); (void)q_1614;
if (((num(idx(q_1614, 2)) > 0.1f))) { V p_1615 = js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(q_1614, 0), idx(q_1614, 1) })); (void)p_1615;
(void)b136(idx(p_1615, 0), idx(p_1615, 1), N((0.075f * num(get(H_1526, W[654], &C[911])))), (tru(a_1613) ? S(W[102]) : S(W[215]))); } } } } }
if (((eq(kind_1528, S(W[319]))) || (eq(kind_1528, S(W[320]))))) { bool wz_1616 = eq(kind_1528, S(W[320])); (void)wz_1616;
float h_1617 = (((wz_1616) ? 1.75f : 1.15f) * num(tall_1532)); (void)h_1617;
float r_1618 = ((wz_1616) ? 1.06f : 0.66f); (void)r_1618;
float lo_1619 = ((wz_1616) ? y0_1534 : 0.78f); (void)lo_1619;
if ((wz_1616)) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.04f)), N((1.7f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.03f)), N((1.7f * num(s_1531))) }), 2) }), 2), c_1529); }
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(lo_1619), N((r_1618 * num(s_1531))) }), 2), js_arr(Vs({ N((lo_1619 + (h_1617 * 0.5f))), N(((r_1618 * num(s_1531)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_1619 + h_1617)), N(0.03f) }), 2) }), 3), c_1529);
if ((wz_1616)) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((lo_1619 + 0.04f)), N((1.06f * num(s_1531))) }), 2), js_arr(Vs({ N((lo_1619 + 0.24f)), N((0.95f * num(s_1531))) }), 2) }), 2), z_1530); }
{ V l_2285 = ((wz_1616) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_2285.t != T_OBJ || l_2285.o->kind != K_ARR) js_bad("for of"); else for (int i_2286 = 0; i_2286 < l_2285.o->n; i_2286++) { V t_2287 = l_2285.o->v[i_2286]; V x_1620 = idx(t_2287, 0); (void)x_1620; V y_1621 = idx(t_2287, 1); (void)y_1621; { (void)b149(H_1526, N((num(x_1620) * r_1618)), N((lo_1619 + ((num(y_1621) * h_1617) * 0.75f))), 0.1f, js_fn(w252, Vs({ val(wz_1616), z_1530 }), 2), N(0.55f)); } } }
if (!(wz_1616)) { V q_1622 = js_mcall(H_1526, W[656], M_none, 3, Vs({ N((float)(0)), N((lo_1619 + h_1617)), N((float)(0)) })); (void)q_1622;
V o_1623 = js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(q_1622, 0), idx(q_1622, 1) })); (void)o_1623;
(void)b136(idx(o_1623, 0), idx(o_1623, 1), N((0.16f * num(get(H_1526, W[654], &C[913])))), z_1530); } }
if ((eq(kind_1528, S(W[321])))) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_1531), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_1531)))), N((0.97f * powr(num(s_1531), 0.3f))) }), 2) }), 2), c_1529); }
if ((eq(kind_1528, S(W[322])))) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.02f)), N((1.34f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.06f)), N((1.3f * num(s_1531))) }), 2) }), 2), c_1529);
(void)js_call(dome_1539, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_2288 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_2288.t != T_OBJ || l_2288.o->kind != K_ARR) js_bad("for of"); else for (int i_2289 = 0; i_2289 < l_2288.o->n; i_2289++) { V x_1624 = l_2288.o->v[i_2289]; (void)x_1624; { if (((num(idx(get(H_1526, W[586], &C[914]), 2)) > 0.1f))) { (void)({ auto a_2291 = js_arr(Vs({ js_mcall(H_1526, W[657], M_none, 3, Vs({ x_1624, N((y0_1534 + 0.2f)), N(1.05f) })), js_mcall(H_1526, W[657], M_none, 3, Vs({ N((num(x_1624) * 0.9f)), N(((y0_1534 + 0.86f) - (fabsf(num(x_1624)) * 0.3f))), N(0.45f) })) }), 2); auto a_2292 = N((0.12f * num(get(H_1526, W[654], &C[915])))); auto a_2293 = b127(c_1529, z_1530, N(0.25f)); auto a_2294 = UNDEF; b134(a_2291, a_2292, a_2293, a_2294); }); } } } } }
if ((eq(kind_1528, S(W[324])))) { (void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 + 0.28f)), N((1.06f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.52f)), N(((1.38f * num(s_1531)) * (0.8f + (0.2f * num(tall_1532))))) }), 2), js_arr(Vs({ N((y0_1534 + 0.7f)), N((1.2f * num(s_1531))) }), 2) }), 3), c_1529);
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.08f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.3f)), N((1.08f * num(s_1531))) }), 2) }), 2), band_1533);
(void)js_call(badge_1536, 4, Vs({ N((y0_1534 + 0.5f)), N((0.17f * num(s_1531))), N(1.1f), z_1530 }));
if (!(peakBack_1541)) { (void)js_call(peak_1537, 2, Vs({ N((float)(1)), DARK_873 })); } }
if ((eq(kind_1528, S(W[325])))) { { V l_2295 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2295.t != T_OBJ || l_2295.o->kind != K_ARR) js_bad("for of"); else for (int i_2296 = 0; i_2296 < l_2295.o->n; i_2296++) { V m_1625 = l_2295.o->v[i_2296]; (void)m_1625; { V q_1626 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_1532)))), N((-0.1f)) }), 3) }), 3), W[81], M_map, 1, Vs({ js_fn(w253, Vs({ H_1526, m_1625 }), 2) })); (void)q_1626;
(void)b134(q_1626, N(((0.36f * num(s_1531)) * num(get(H_1526, W[654], &C[916])))), c_1529, UNDEF);
if (((num(idx(get(H_1526, W[586], &C[917]), 2)) > (float)(0)))) { (void)b134(js_arr(Vs({ idx(q_1626, 1), idx(q_1626, 2) }), 2), N(((0.15f * num(s_1531)) * num(get(H_1526, W[654], &C[918])))), (((eq(z_1530, DARK_873)) || (eq(z_1530, PALE_875))) ? S(W[220]) : z_1530), UNDEF); } } } } }
if ((eq(kind_1528, S(W[326])))) { { int i_1629 = 0; (void)i_1629; for (; ((i_1629 < 12)); i_1629++) { float a_1630 = (((float)(i_1629) / (float)(12)) * TAU_871); (void)a_1630;
V q_1631 = js_mcall(H_1526, W[656], M_none, 3, Vs({ N((sinf(a_1630) * 0.92f)), N(0.55f), N((cosf(a_1630) * 0.92f)) })); (void)q_1631;
if (((num(idx(q_1631, 2)) < (-0.1f)))) { continue; }
V o_1632 = js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(q_1631, 0), idx(q_1631, 1) })); (void)o_1632;
float k_1633 = (((tru((i_1629 % 2)) ? 0.2f : 0.15f) * num(s_1531)) * num(get(H_1526, W[654], &C[919]))); (void)k_1633;
V col_1634 = (tru((i_1629 % 2)) ? c_1529 : b127(c_1529, PALE_875, N(0.55f))); (void)col_1634;
{ int j_1635 = 0; (void)j_1635; for (; ((j_1635 < 5)); j_1635++) { (void)b136(js_add(idx(o_1632, 0), ((cosf(((float)(j_1635) * 1.257f)) * k_1633) * 0.7f)), js_add(idx(o_1632, 1), ((sinf(((float)(j_1635) * 1.257f)) * k_1633) * 0.7f)), N((k_1633 * 0.55f)), col_1634); } }
(void)b136(idx(o_1632, 0), idx(o_1632, 1), N((k_1633 * 0.45f)), ((eq(z_1530, DARK_873)) ? S(W[218]) : z_1530)); } } }
if ((eq(kind_1528, S(W[327])))) { (void)js_call(dome_1539, 1, Vs({ N(0.8f) }));
(void)js_call(peak_1537, 2, Vs({ N((float)(1)), z_1530 }));
float a_1636 = ((num(({ auto t_2298 = get(B_1525, W[72], &C[920]); tru(t_2298) ? t_2298 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_2299 = idx(idx(get(B_1525, W[560], &C[921]), get(I_861, W[611], &C[922])), 1); tru(t_2299) ? t_2299 : N((float)(0)); })) * (float)(3))); (void)a_1636;
V t_1637 = js_arr(Vs({ N(((cosf(a_1636) * 0.62f) * num(s_1531))), N((y0_1534 + 1.02f)), N(((sinf(a_1636) * 0.62f) * num(s_1531))) }), 3); (void)t_1637;
V n_1638 = js_mcall(H_1526, W[657], M_none, 3, Vs({ N((float)(0)), N((y0_1534 + 0.8f)), N((float)(0)) })); (void)n_1638;
V k_1639 = js_mcall(H_1526, W[657], M_none, 3, Vs({ N((float)(0)), N((y0_1534 + 1.02f)), N((float)(0)) })); (void)k_1639;
(void)b134(js_arr(Vs({ n_1638, k_1639 }), 2), N((0.07f * num(get(H_1526, W[654], &C[923])))), DARK_873, UNDEF);
(void)b134(js_arr(Vs({ js_mcall(H_1526, W[657], M_none, 3, Vs({ N((-num(idx(t_1637, 0)))), idx(t_1637, 1), N((-num(idx(t_1637, 2)))) })), ({ V t_2300 = H_1526; V t_2301 = ({ V t_2302 = js_arr(nullptr, 0); js_push_all(t_2302, t_1637); t_2302; }); js_mcall(t_2300, W[657], M_none, t_2301.o->n, t_2301.o->v); }) }), 2), N((0.15f * num(get(H_1526, W[654], &C[924])))), z_1530, UNDEF); }
if ((eq(kind_1528, S(W[328])))) { V o_1640 = js_arr(nullptr, 0); (void)o_1640;
{ int i_1641 = 0; (void)i_1641; for (; ((i_1641 < 28)); i_1641++) { float a_1642 = (((float)(i_1641) / (float)(28)) * TAU_871); (void)a_1642;
(void)js_mcall(o_1640, W[431], M_push, 1, Vs({ js_mcall(H_1526, W[657], M_none, 3, Vs({ N(((sinf(a_1642) * 0.8f) * num(s_1531))), N(((1.45f + (0.06f * sinf((num(({ auto t_2303 = get(B_1525, W[72], &C[925]); tru(t_2303) ? t_2303 : N((float)(0)); })) * (float)(3))))) + (cosf(a_1642) * 0.16f))), N(((cosf(a_1642) * 0.8f) * num(s_1531))) })) })); } }
(void)b134(o_1640, N((0.13f * num(get(H_1526, W[654], &C[926])))), c_1529, N((float)(1))); }
if ((eq(kind_1528, S(W[329])))) { float h_1643 = (1.05f * num(tall_1532)); (void)h_1643;
float sw_1644 = (mx((-0.7f), mn(0.7f, (tru(get(B_1525, W[565], &C[927])) ? ((-num(idx(idx(get(B_1525, W[565], &C[928]), get(I_861, W[611], &C[929])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_1644;
V o_1645 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_1531))), N((y0_1534 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_1531))), N((y0_1534 + (0.62f * h_1643))) }), 2), js_arr(Vs({ N((sw_1644 * 0.5f)), N((y0_1534 + (h_1643 * 1.1f))) }), 2), js_arr(Vs({ N((sw_1644 * 1.6f)), N((y0_1534 + (h_1643 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_1531))), N((y0_1534 + (0.5f * h_1643))) }), 2), js_arr(Vs({ N((1.08f * num(s_1531))), N((y0_1534 + 0.1f)) }), 2) }), 6), W[81], M_map, 1, Vs({ js_fn(w254, Vs({ H_1526 }), 1) })); (void)o_1645;
(void)b135(b159(o_1645, (float)(4)), c_1529, N((0.06f * num(get(H_1526, W[654], &C[930])))));
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.08f)), N((1.14f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.2f)), N((1.14f * num(s_1531))) }), 2) }), 2), ((eq(z_1530, DARK_873)) ? PALE_875 : z_1530));
V p_1646 = js_mcall(H_1526, W[655], M_none, 2, Vs({ N((sw_1644 * 1.7f)), N((y0_1534 + (h_1643 * 0.62f))) })); (void)p_1646;
(void)b136(idx(p_1646, 0), idx(p_1646, 1), N(((0.2f * num(s_1531)) * num(get(H_1526, W[654], &C[931])))), ((eq(z_1530, DARK_873)) ? PALE_875 : z_1530)); }
if ((eq(kind_1528, S(W[330])))) { { V l_2307 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2307.t != T_OBJ || l_2307.o->kind != K_ARR) js_bad("for of"); else for (int i_2308 = 0; i_2308 < l_2307.o->n; i_2308++) { V m_1648 = l_2307.o->v[i_2308]; (void)m_1648; { V q_1649 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_1534 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_1534 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_1534 + 0.6f) + (0.45f * num(tall_1532)))), N((float)(0)) }), 3) }), 3), W[81], M_map, 1, Vs({ js_fn(w255, Vs({ H_1526, m_1648, s_1531 }), 3) })); (void)q_1649;
V e_1650 = ({ auto a_2313 = ({ V t_2310 = js_arr(nullptr, 0); js_push_all(t_2310, js_mcall(idx(q_1649, 0), W[680], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_2310, N((float)(0))); t_2310; }); auto a_2314 = ({ V t_2311 = js_arr(nullptr, 0); js_push_all(t_2311, js_mcall(idx(q_1649, 1), W[680], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_2311, N((float)(0))); t_2311; }); auto a_2315 = ({ V t_2312 = js_arr(nullptr, 0); js_push_all(t_2312, js_mcall(idx(q_1649, 2), W[680], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_2312, N((float)(0))); t_2312; }); auto a_2316 = (float)(8); auto a_2317 = 0.6f; b139(a_2313, a_2314, a_2315, a_2316, a_2317); }); (void)e_1650;
{ int i_1652 = 1; (void)i_1652; for (; (((float)(i_1652) < js_len(e_1650))); i_1652++) { (void)b134(js_arr(Vs({ idx(e_1650, (i_1652 - 1)), idx(e_1650, i_1652) }), 2), N(((0.34f * num(get(H_1526, W[654], &C[932]))) * ((float)(1) - (((float)(i_1652) / js_len(e_1650)) * 0.75f)))), ((eq(z_1530, DARK_873)) ? PALE_875 : z_1530), UNDEF); } } } } }
(void)js_call(dome_1539, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N((y0_1534 - 0.03f)), N((1.13f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.16f)), N((1.13f * num(s_1531))) }), 2) }), 2), b130(c_1529, N(0.3f))); }
if ((eq(kind_1528, S(W[331])))) { (void)js_call(dome_1539, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b150(H_1526, js_fn(w256, nullptr, 0), (1.17f * powr(num(s_1531), 0.5f)), c_1529, UNDEF);
{ V l_2318 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_2318.t != T_OBJ || l_2318.o->kind != K_ARR) js_bad("for of"); else for (int i_2319 = 0; i_2319 < l_2318.o->n; i_2319++) { V x_1654 = l_2318.o->v[i_2319]; (void)x_1654; { V o_1655 = js_arr(nullptr, 0); (void)o_1655;
{ int i_1656 = 0; (void)i_1656; for (; ((i_1656 <= 10)); i_1656++) { V a_1657 = js_call(mix_868, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_1656) / (float)(10))) })); (void)a_1657;
V q_1658 = js_mcall(H_1526, W[656], M_none, 3, Vs({ x_1654, N((cosf(num(a_1657)) * 1.22f)), N((sinf(num(a_1657)) * 1.22f)) })); (void)q_1658;
if (((num(idx(q_1658, 2)) > (float)(0)))) { (void)js_mcall(o_1655, W[431], M_push, 1, Vs({ js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(q_1658, 0), idx(q_1658, 1) })) })); } } }
(void)b134(o_1655, N((0.1f * num(get(H_1526, W[654], &C[933])))), z_1530, UNDEF); } } } }
if ((eq(kind_1528, S(W[323])))) { V q_1659 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[81], M_map, 1, Vs({ js_fn(w257, Vs({ H_1526, s_1531, tall_1532 }), 3) })); (void)q_1659;
{ V l_2322 = q_1659; if (l_2322.t != T_OBJ || l_2322.o->kind != K_ARR) js_bad("for of"); else for (int i_2323 = 0; i_2323 < l_2322.o->n; i_2323++) { V t_1663 = l_2322.o->v[i_2323]; (void)t_1663; { V o_1664 = js_mcall(H_1526, W[655], M_none, 2, Vs({ idx(t_1663, 0), idx(t_1663, 1) })); (void)o_1664;
(void)b136(idx(o_1664, 0), idx(o_1664, 1), N(((0.56f * num(s_1531)) * num(get(H_1526, W[654], &C[934])))), c_1529); } } }
(void)b155(H_1526, js_arr(Vs({ js_arr(Vs({ N(y0_1534), N((1.02f * num(s_1531))) }), 2), js_arr(Vs({ N((y0_1534 + 0.55f)), N((1.05f * num(s_1531))) }), 2) }), 2), b127(c_1529, z_1530, N(0.1f))); }
return UNDEF;
}
static V w233(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b233((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b259(V *E, float v_1680) {
return (v_1680 * num(get(E[0], W[558], &C[944])));
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b260(V *E, V v_1681) {
return js_call(add_862, 3, Vs({ idx(E[0], get(I_861, W[609], &C[945])), js_call(sub_863, 2, Vs({ idx(E[0], get(I_861, W[610], &C[946])), idx(E[0], get(I_861, W[609], &C[947])) })), v_1681 }));
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b261(V *E, V v_1682) {
V k_1683 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_1683;
V x_1684 = js_call(cl_869, 3, Vs({ v_1682, N((float)(0)), N((float)(1)) })); (void)x_1684;
int i_1685 = 0; (void)i_1685;
while ((((i_1685 < 2)) && ((num(idx(k_1683, (i_1685 + 1))) < num(x_1684))))) { (void)i_1685++; }
float t_1686 = ((num(x_1684) - num(idx(k_1683, i_1685))) / (num(idx(k_1683, (i_1685 + 1))) - num(idx(k_1683, i_1685)))); (void)t_1686;
return js_call(mix_868, 3, Vs({ idx(E[0], i_1685), idx(E[0], (i_1685 + 1)), N(((t_1686 * t_1686) * ((float)(3) - ((float)(2) * t_1686)))) }));
return UNDEF;
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b262(V *E, float v_1687) {
return js_call(unit_865, 2, Vs({ js_call(add_862, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_1687)), N((num(idx(E[0], 1)) * v_1687)), N((num(idx(E[0], 2)) * v_1687)) }), 3), E[1], N(((float)(1) - v_1687)) })), E[0] }));
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b263(V *E, V v_1688, V a_1689, V more_1690) {
if (more_1690.t == T_UNDEF) more_1690 = N((float)(0)); V R_1691 = js_call(E[0], 1, Vs({ js_call(cl_869, 1, Vs({ v_1688 })) })); (void)R_1691;
V w_1692 = js_add(js_call(E[1], 1, Vs({ v_1688 })), more_1690); (void)w_1692;
float x_1693 = (sinf(num(a_1689)) * num(w_1692)); (void)x_1693;
float z_1694 = ((cosf(num(a_1689)) * num(w_1692)) * num(E[2])); (void)z_1694;
V c_1695 = js_call(E[3], 1, Vs({ v_1688 })); (void)c_1695;
return js_arr(Vs({ js_add(js_add(idx(c_1695, 0), (num(idx(R_1691, 0)) * x_1693)), (((num(idx(R_1691, 1)) * num(idx(E[4], 2))) - (num(idx(R_1691, 2)) * num(idx(E[4], 1)))) * z_1694)), js_add(js_add(idx(c_1695, 1), (num(idx(R_1691, 1)) * x_1693)), (((num(idx(R_1691, 2)) * num(idx(E[4], 0))) - (num(idx(R_1691, 0)) * num(idx(E[4], 2)))) * z_1694)), js_add(js_add(idx(c_1695, 2), (num(idx(R_1691, 2)) * x_1693)), (((num(idx(R_1691, 0)) * num(idx(E[4], 1))) - (num(idx(R_1691, 1)) * num(idx(E[4], 0)))) * z_1694)) }), 3);
return UNDEF;
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ring, avatar-draw.js:247 */
static V b264(V *E, V v_1696, float n_1697, V more_1698) {
V R_1699 = js_call(E[0], 1, Vs({ js_call(cl_869, 1, Vs({ v_1696 })) })); (void)R_1699;
V w_1700 = js_add(js_call(E[1], 1, Vs({ v_1696 })), more_1698); (void)w_1700;
V c_1701 = js_call(E[2], 1, Vs({ v_1696 })); (void)c_1701;
float Zx_1702 = ((num(idx(R_1699, 1)) * num(idx(E[3], 2))) - (num(idx(R_1699, 2)) * num(idx(E[3], 1)))); (void)Zx_1702;
float Zy_1703 = ((num(idx(R_1699, 2)) * num(idx(E[3], 0))) - (num(idx(R_1699, 0)) * num(idx(E[3], 2)))); (void)Zy_1703;
float Zz_1704 = ((num(idx(R_1699, 0)) * num(idx(E[3], 1))) - (num(idx(R_1699, 1)) * num(idx(E[3], 0)))); (void)Zz_1704;
V l_1705 = js_arr(nullptr, 0); (void)l_1705;
{ int k_1706 = 0; (void)k_1706; for (; (((float)(k_1706) < n_1697)); k_1706++) { float a_1707 = (((float)(k_1706) / n_1697) * TAU_871); (void)a_1707;
float x_1708 = (sinf(a_1707) * num(w_1700)); (void)x_1708;
float z_1709 = ((cosf(a_1707) * num(w_1700)) * num(E[4])); (void)z_1709;
(void)js_mcall(l_1705, W[431], M_push, 1, Vs({ js_arr(Vs({ js_add(ox_885, (num(js_add(js_add(idx(c_1701, 0), (num(idx(R_1699, 0)) * x_1708)), (Zx_1702 * z_1709))) * num(S_884))), N((num(oy_886) - ((num(js_add(js_add(idx(c_1701, 1), (num(idx(R_1699, 1)) * x_1708)), (Zy_1703 * z_1709))) - (num(js_add(js_add(idx(c_1701, 2), (num(idx(R_1699, 2)) * x_1708)), (Zz_1704 * z_1709))) * 0.16f)) * num(S_884)))) }), 2) })); } }
return l_1705;
return UNDEF;
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b258(V B_1665) {
V F_1666 = js_mcall(B_1665, W[608], M_none, 0, nullptr); (void)F_1666;
V D_1667 = get(B_1665, W[564], &C[935]); (void)D_1667;
V q_1668 = get(B_1665, W[560], &C[936]); (void)q_1668;
V r_1669 = get(get(F_1666, W[333], &C[937]), W[427], &C[938]); (void)r_1669;
V f_1670 = get(get(F_1666, W[333], &C[939]), W[586], &C[940]); (void)f_1670;
V u_1671 = get(get(F_1666, W[333], &C[941]), W[584], &C[942]); (void)u_1671;
V H_1672 = js_mcall(get(D_1667, W[557], &C[943]), W[81], M_map, 1, Vs({ js_fn(w259, Vs({ D_1667 }), 1) })); (void)H_1672;
float deep_1673 = 0.62f; (void)deep_1673;
V C_1674 = js_fn(w260, Vs({ q_1668 }), 1); (void)C_1674;
V half_1675 = js_fn(w261, Vs({ H_1672 }), 1); (void)half_1675;
V hr_1676 = get(get(F_1666, W[555], &C[948]), W[427], &C[949]); (void)hr_1676;
V turn_1677 = js_fn(w262, Vs({ r_1669, hr_1676 }), 2); (void)turn_1677;
V skin_1678 = js_fn(w263, Vs({ turn_1677, half_1675, val(deep_1673), C_1674, u_1671 }), 5); (void)skin_1678;
V ring_1679 = js_fn(w264, Vs({ turn_1677, half_1675, C_1674, u_1671, val(deep_1673) }), 5); (void)ring_1679;
return js_objlit(KT[225], Vs({ F_1666, D_1667, C_1674, half_1675, skin_1678, ring_1679, f_1670, B((num(idx(f_1670, 2)) > 0.06f)), N(fabsf(num(idx(f_1670, 0)))) }), 9);
return UNDEF;
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:251 */
static float b267(V a_1714, V b_1715) {
return ({ auto t_2325 = (num(idx(a_1714, 0)) - num(idx(b_1715, 0))); tru(t_2325) ? t_2325 : (num(idx(a_1714, 1)) - num(idx(b_1715, 1))); });
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:251 */
static float b268(V o_1716, V a_1717, V b_1718) {
return (((num(idx(a_1717, 0)) - num(idx(o_1716, 0))) * (num(idx(b_1718, 1)) - num(idx(o_1716, 1)))) - ((num(idx(a_1717, 1)) - num(idx(o_1716, 1))) * (num(idx(b_1718, 0)) - num(idx(o_1716, 0)))));
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:251 */
static V b266(V p_1711) {
p_1711 = js_mcall(js_mcall(p_1711, W[680], M_slice, 0, nullptr), W[720], M_sort, 1, Vs({ js_fn(w267, nullptr, 0) }));
V c_1712 = js_fn(w268, nullptr, 0); (void)c_1712;
V h_1713 = js_arr(nullptr, 0); (void)h_1713;
{ V l_2326 = js_arr(Vs({ p_1711, js_mcall(js_mcall(p_1711, W[680], M_slice, 0, nullptr), W[664], M_reverse, 0, nullptr) }), 2); if (l_2326.t != T_OBJ || l_2326.o->kind != K_ARR) js_bad("for of"); else for (int i_2327 = 0; i_2327 < l_2326.o->n; i_2327++) { V l_1719 = l_2326.o->v[i_2327]; (void)l_1719; { float s_1720 = js_len(h_1713); (void)s_1720;
{ V l_2329 = l_1719; if (l_2329.t != T_OBJ || l_2329.o->kind != K_ARR) js_bad("for of"); else for (int i_2330 = 0; i_2330 < l_2329.o->n; i_2330++) { V q_1721 = l_2329.o->v[i_2330]; (void)q_1721; { while ((((js_len(h_1713) > (s_1720 + (float)(1)))) && ((num(js_call(c_1712, 3, Vs({ idx(h_1713, (js_len(h_1713) - (float)(2))), idx(h_1713, (js_len(h_1713) - (float)(1))), q_1721 }))) <= (float)(0))))) { (void)js_mcall(h_1713, W[725], M_pop, 0, nullptr); }
(void)js_mcall(h_1713, W[431], M_push, 1, Vs({ q_1721 })); } } }
(void)js_mcall(h_1713, W[725], M_pop, 0, nullptr); } } }
return h_1713;
return UNDEF;
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:253 */
static V b270(V *E, V v_1733) {
return js_mcall(E[0], W[724], M_none, 3, Vs({ v_1733, N((float)(12)), N((num(E[1]) - (num(E[2]) / (float)(2)))) }));
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:252 */
static V b269(V T_1722, V v0_1723, V v1_1724, float more_1725, V c_1726, float round_1727) {
V a_1728 = b133(js_mcall(T_1722, W[723], M_none, 1, Vs({ v0_1723 }))); (void)a_1728;
V b_1729 = b133(js_mcall(T_1722, W[723], M_none, 1, Vs({ v1_1724 }))); (void)b_1729;
float d_1730 = hyp((num(idx(b_1729, 0)) - num(idx(a_1728, 0))), (num(idx(b_1729, 1)) - num(idx(a_1728, 1)))); (void)d_1730;
V rim_1731 = js_fn(w270, Vs({ T_1722, val(more_1725), val(round_1727) }), 3); (void)rim_1731;
if (((d_1730 > (((0.55f * fabsf((num(v1_1724) - num(v0_1723)))) * num(get(get(T_1722, W[564], &C[950]), W[552], &C[951]))) * num(S_884))))) { V n_1734 = js_arr(Vs({ N(((-(num(idx(b_1729, 1)) - num(idx(a_1728, 1)))) / d_1730)), N(((num(idx(b_1729, 0)) - num(idx(a_1728, 0))) / d_1730)) }), 2); (void)n_1734;
V l_1735 = js_arr(nullptr, 0); (void)l_1735;
V r_1736 = js_arr(nullptr, 0); (void)r_1736;
float M_1737 = mx((float)(2), rnd(((num(v1_1724) - num(v0_1723)) * (float)(12)))); (void)M_1737;
{ int i_1738 = 0; (void)i_1738; for (; (((float)(i_1738) <= M_1737)); i_1738++) { V p_1739 = js_call(rim_1731, 1, Vs({ js_call(mix_868, 3, Vs({ v0_1723, v1_1724, N(((float)(i_1738) / M_1737)) })) })); (void)p_1739;
V lo_1740 = idx(p_1739, 0); (void)lo_1740;
V hi_1741 = idx(p_1739, 0); (void)hi_1741;
float least_1742 = 1000000000.f; (void)least_1742;
float most_1743 = (-1000000000.f); (void)most_1743;
{ V l_2332 = p_1739; if (l_2332.t != T_OBJ || l_2332.o->kind != K_ARR) js_bad("for of"); else for (int i_2333 = 0; i_2333 < l_2332.o->n; i_2333++) { V q_1744 = l_2332.o->v[i_2333]; (void)q_1744; { float k_1745 = ((num(idx(q_1744, 0)) * num(idx(n_1734, 0))) + (num(idx(q_1744, 1)) * num(idx(n_1734, 1)))); (void)k_1745;
if (((k_1745 < least_1742))) { least_1742 = k_1745;
lo_1740 = q_1744; }
if (((k_1745 > most_1743))) { most_1743 = k_1745;
hi_1741 = q_1744; } } } }
(void)js_mcall(l_1735, W[431], M_push, 1, Vs({ lo_1740 }));
(void)js_mcall(r_1736, W[431], M_push, 1, Vs({ hi_1741 })); } }
(void)b135(js_mcall(l_1735, W[496], M_concat, 1, Vs({ js_mcall(r_1736, W[664], M_reverse, 0, nullptr) })), c_1726, N((round_1727 * num(S_884))));
(void)b135(b266(js_call(rim_1731, 1, Vs({ v0_1723 }))), c_1726, N((round_1727 * num(S_884))));
(void)b135(b266(js_call(rim_1731, 1, Vs({ v1_1724 }))), c_1726, N((round_1727 * num(S_884))));
return UNDEF; }
V p_1732 = js_arr(nullptr, 0); (void)p_1732;
{ int i_1746 = 0; (void)i_1746; for (; ((i_1746 <= 6)); i_1746++) { (void)js_mcall(p_1732, W[431], M_push, 1, Vs({ js_mcall(T_1722, W[724], M_none, 3, Vs({ js_call(mix_868, 3, Vs({ v0_1723, v1_1724, N(((float)(i_1746) / (float)(6))) })), N((float)(8)), N((more_1725 - (round_1727 / (float)(2)))) })) })); } }
{ int i_1747 = 0; (void)i_1747; for (; ((i_1747 < 6)); i_1747++) { (void)b135(b266(js_mcall(idx(p_1732, i_1747), W[496], M_concat, 1, Vs({ idx(p_1732, (i_1747 + 1)) }))), c_1726, N((round_1727 * num(S_884)))); } }
return UNDEF;
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:267 */
static V b272(V *E, V c_1758) {
return (tru(E[0]) ? b130(c_1758, N(0.12f)) : c_1758);
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:277 */
static V b277(V *E, V c_1805) {
return (tru(E[0]) ? b130(c_1805, N(0.12f)) : c_1805);
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b143(V *E, V v_1029, V j_1030) {
return js_call(mix_868, 3, Vs({ v_1029, idx(idx(E[0], (num(E[1]) + (float)(1))), j_1030), N(num(E[2])) }));
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b142(V *E, float t_1026) {
float i_1027 = mn((num(E[0]) - (float)(1)), floorf((t_1026 * num(E[0])))); (void)i_1027;
float k_1028 = ((t_1026 * num(E[0])) - i_1027); (void)k_1028;
(void)js_mcall(E[1], W[431], M_push, 1, Vs({ js_mcall(idx(E[2], i_1027), W[81], M_map, 1, Vs({ js_fn(w143, Vs({ E[2], val(i_1027), val(k_1028) }), 3) })) }));
return UNDEF;
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b141(V p_1020, V a_1021, V b_1022) {
float n_1023 = (js_len(p_1020) - (float)(1)); (void)n_1023;
V o_1024 = js_arr(nullptr, 0); (void)o_1024;
V put_1025 = js_fn(w142, Vs({ val(n_1023), o_1024, p_1020 }), 3); (void)put_1025;
(void)js_call(put_1025, 1, Vs({ a_1021 }));
{ int i_1031 = 0; (void)i_1031; for (; (((float)(i_1031) <= n_1023)); i_1031++) { if ((((((float)(i_1031) / n_1023) > num(a_1021))) && ((((float)(i_1031) / n_1023) < num(b_1022))))) { (void)js_mcall(o_1024, W[431], M_push, 1, Vs({ idx(p_1020, i_1031) })); } } }
(void)js_call(put_1025, 1, Vs({ b_1022 }));
return o_1024;
return UNDEF;
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:280 */
static V b278(V p_1810) {
return b133(js_call(add_862, 3, Vs({ p_1810, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:277 */
static V b276(V *E, V b_1793) {
V k_1794 = idx(SHOE_939, js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_1793, W[563], &C[978]), S(W[112]) }))); (void)k_1794;
V s_1795 = js_call(mix_868, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_1793, W[563], &C[979]), W[112], &C[980]), W[23], &C[981]) })); (void)s_1795;
V dim_1796 = js_fn(w277, Vs({ E[0] }), 1); (void)dim_1796;
V c_1797 = js_call(dim_1796, 1, Vs({ js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1793, W[563], &C[982]), S(W[112]) })) })); (void)c_1797;
V low_1798 = js_call(add_862, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_1798;
float len_1799 = (((tru(get(k_1794, W[37], &C[983])) ? 1.35f : 0.62f) * num(s_1795)) * (tru(get(k_1794, W[35], &C[984])) ? 1.08f : (float)(1))); (void)len_1799;
float w_1800 = (((tru(get(k_1794, W[726], &C[985])) ? 0.4f : (tru(get(k_1794, W[35], &C[986])) ? 0.38f : (tru(get(k_1794, W[687], &C[987])) ? 0.58f : 0.5f))) * num(js_call(mix_868, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_1793, W[563], &C[988]), W[112], &C[989]), W[23], &C[990]) })))) * num(S_884)); (void)w_1800;
float lift_1801 = (tru(get(k_1794, W[727], &C[991])) ? 0.16f : (float)(0)); (void)lift_1801;
V heel_1802 = js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_1801)) })); (void)heel_1802;
V toe_1803 = js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N(len_1799) })); (void)toe_1803;
if (tru(E[4])) { if (((num(get(k_1794, W[728], &C[992])) > 0.5f))) { V p_1806 = js_mcall(b141(b139(idx(E[5], js_add(get(I_861, W[618], &C[993]), E[6])), idx(E[5], js_add(get(I_861, W[620], &C[994]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_1794, W[728], &C[995])) * 0.5f))), N((float)(1))), W[81], M_map, 1, Vs({ at_887 })); (void)p_1806;
set(g_883, W[730], S(W[729]), &C[996]);
(void)b134(p_1806, N(((0.6f * num(get(E[7], W[559], &C[997]))) * num(S_884))), c_1797, UNDEF);
set(g_883, W[730], S(W[731]), &C[998]);
(void)({ auto a_2339 = js_mcall(p_1806, W[680], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_2340 = N((0.2f * num(S_884))); auto a_2341 = js_call(dim_1796, 1, Vs({ b130(js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1793, W[563], &C[999]), S(W[112]) })), N(0.22f)) })); auto a_2342 = UNDEF; b134(a_2339, a_2340, a_2341, a_2342); }); }
return UNDEF; }
if (tru(get(k_1794, W[732], &C[1000]))) { { V l_2343 = js_arr(Vs({ N((-0.12f)), N((len_1799 - 0.02f)) }), 2); if (l_2343.t != T_OBJ || l_2343.o->kind != K_ARR) js_bad("for of"); else for (int i_2344 = 0; i_2344 < l_2343.o->n; i_2344++) { V t_1807 = l_2343.o->v[i_2344]; (void)t_1807; { V p_1808 = b133(js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], t_1807 })), E[2], N(0.3f) }))); (void)p_1808;
(void)b136(idx(p_1808, 0), idx(p_1808, 1), N((0.13f * num(S_884))), js_call(dim_1796, 1, Vs({ DARK_873 }))); } } } }
if (tru(get(k_1794, W[727], &C[1001]))) { (void)b134(js_arr(Vs({ b133(js_call(add_862, 3, Vs({ heel_1802, E[3].o->v[0], N((-0.02f)) }))), b133(js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ heel_1802, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_884))), c_1797, UNDEF); }
if (tru(get(k_1794, W[733], &C[1002]))) { V sh_1809 = js_fn(w278, nullptr, 0); (void)sh_1809;
(void)({ auto a_2346 = js_arr(Vs({ js_call(sh_1809, 1, Vs({ heel_1802 })), js_call(sh_1809, 1, Vs({ toe_1803 })) }), 2); auto a_2347 = N(w_1800); auto a_2348 = js_call(dim_1796, 1, Vs({ (tru(get(k_1794, W[734], &C[1003])) ? S(W[213]) : PALE_875) })); auto a_2349 = UNDEF; b134(a_2346, a_2347, a_2348, a_2349); }); }
if ((tru(get(k_1794, W[728], &C[1004])) && ((num(get(k_1794, W[728], &C[1005])) < 0.5f)))) { (void)b134(js_mcall(b141(b139(idx(E[5], js_add(get(I_861, W[618], &C[1006]), E[6])), idx(E[5], js_add(get(I_861, W[620], &C[1007]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_1794, W[728], &C[1008])) * 0.5f))), N((float)(1))), W[81], M_map, 1, Vs({ at_887 })), N(((0.56f * num(get(E[7], W[559], &C[1009]))) * num(S_884))), c_1797, UNDEF); }
V body_1804 = (tru(get(k_1794, W[726], &C[1010])) ? js_call(dim_1796, 1, Vs({ E[8] })) : c_1797); (void)body_1804;
(void)b134(js_arr(Vs({ b133(heel_1802), b133(js_call(add_862, 3, Vs({ heel_1802, E[3].o->v[0], N((len_1799 * 0.5f)) }))), b133(toe_1803) }), 3), N(w_1800), body_1804, UNDEF);
if ((tru(get(k_1794, W[35], &C[1011])) && !tru(get(k_1794, W[726], &C[1012])))) { (void)b134(js_arr(Vs({ b133(js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N((len_1799 * 0.7f)) }))), b133(js_call(add_862, 3, Vs({ toe_1803, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_1800 * 0.62f)), body_1804, UNDEF); }
if (tru(get(k_1794, W[735], &C[1013]))) { V p_1811 = js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N((len_1799 * 0.55f)) })); (void)p_1811;
(void)b134(js_arr(Vs({ b133(js_call(add_862, 3, Vs({ p_1811, E[2], N((-0.2f)) }))), b133(js_call(add_862, 3, Vs({ p_1811, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_884))), c_1797, UNDEF);
(void)b134(js_arr(Vs({ b133(js_call(add_862, 3, Vs({ heel_1802, E[2], N((-0.2f)) }))), b133(js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_884))), c_1797, UNDEF); }
if (tru(get(k_1794, W[736], &C[1014]))) { { V l_2350 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_2350.t != T_OBJ || l_2350.o->kind != K_ARR) js_bad("for of"); else for (int i_2351 = 0; i_2351 < l_2350.o->n; i_2351++) { V t_1812 = l_2350.o->v[i_2351]; (void)t_1812; { V p_1813 = js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N((len_1799 * num(t_1812))) })), E[2], N((((-w_1800) / num(S_884)) * 0.3f)) })); (void)p_1813;
V e_1814 = js_call(add_862, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[427], &C[1015]), N(0.1f) })); (void)e_1814;
(void)({ auto a_2353 = js_arr(Vs({ b133(js_call(sub_863, 2, Vs({ p_1813, e_1814 }))), b133(js_call(add_862, 2, Vs({ p_1813, e_1814 }))) }), 2); auto a_2354 = N((0.06f * num(S_884))); auto a_2355 = js_call(dim_1796, 1, Vs({ b132(get(b_1793, W[563], &C[1016]), S(W[112]), js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1793, W[563], &C[1017]), S(W[112]) }))) })); auto a_2356 = UNDEF; b134(a_2353, a_2354, a_2355, a_2356); }); } } } }
if (tru(get(k_1794, W[37], &C[1018]))) { V p_1815 = b133(toe_1803); (void)p_1815;
(void)b136(idx(p_1815, 0), idx(p_1815, 1), N((w_1800 * 0.85f)), c_1797); }
if (tru(get(k_1794, W[737], &C[1019]))) { { V l_2357 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2357.t != T_OBJ || l_2357.o->kind != K_ARR) js_bad("for of"); else for (int i_2358 = 0; i_2358 < l_2357.o->n; i_2358++) { V t_1817 = l_2357.o->v[i_2358]; (void)t_1817; { V p_1818 = js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N((len_1799 * 0.55f)) })), get(E[9], W[427], &C[1020]), N((num(t_1817) * 0.1f)) })); (void)p_1818;
(void)b134(js_arr(Vs({ b133(p_1818), b133(js_call(add_862, 3, Vs({ js_call(add_862, 2, Vs({ p_1818, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[427], &C[1021]), N((num(t_1817) * 0.06f)) }))) }), 2), N((0.13f * num(S_884))), c_1797, UNDEF); } } }
V n_1816 = b133(js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N((len_1799 * 1.25f)) }))); (void)n_1816;
(void)b136(idx(n_1816, 0), idx(n_1816, 1), N((0.06f * num(S_884))), js_call(dim_1796, 1, Vs({ b132(get(b_1793, W[563], &C[1022]), S(W[112]), js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1793, W[563], &C[1023]), S(W[112]) }))) }))); }
if (tru(get(k_1794, W[738], &C[1024]))) { V p_1819 = b133(js_call(add_862, 3, Vs({ low_1798, E[3].o->v[0], N(0.06f) }))); (void)p_1819;
(void)b136(idx(p_1819, 0), N((num(idx(p_1819, 1)) - (0.06f * num(S_884)))), N((0.27f * num(S_884))), js_call(dim_1796, 1, Vs({ PALE_875 }))); }
return UNDEF;
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:275 */
static V b275(V B_1778, V m_1779, V L_1780, V far_1781, V over_1782) {
V q_1783 = get(B_1778, W[560], &C[963]); (void)q_1783;
V D_1784 = get(B_1778, W[564], &C[964]); (void)D_1784;
V F_1785 = get(js_mcall(B_1778, W[608], M_none, 0, nullptr), W[555], &C[965]); (void)F_1785;
V a_1786 = idx(q_1783, js_add(get(I_861, W[622], &C[966]), m_1779)); (void)a_1786;
V sh_1787 = js_call(unit_865, 1, Vs({ js_call(sub_863, 2, Vs({ a_1786, idx(q_1783, js_add(get(I_861, W[620], &C[967]), m_1779)) })) })); (void)sh_1787;
int o_1788 = (tru(m_1779) ? 1 : (-1)); (void)o_1788;
Obj *v_1789 = box(js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_1785, W[586], &C[968]), N((float)(1)) })), get(F_1785, W[427], &C[969]), N(((float)(o_1788) * 0.62f)) })));
bset(v_1789, js_call(add_862, 3, Vs({ v_1789->v[0], get(F_1785, W[584], &C[970]), N(0.38f) })));
bset(v_1789, js_call(add_862, 3, Vs({ v_1789->v[0], sh_1787, N((-num(js_call(dot_864, 2, Vs({ v_1789->v[0], sh_1787 }))))) })));
float flat_1790 = (num(js_call(cl_869, 1, Vs({ N(((float)(1) - ((num(idx(a_1786, 1)) - num(get(D_1784, W[556], &C[971]))) / 0.5f))) }))) * num(js_call(cl_869, 1, Vs({ N(((num(idx(get(F_1785, W[584], &C[972]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_1790;
bset(v_1789, js_call(unit_865, 2, Vs({ v_1789->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_1789, js_call(unit_865, 2, Vs({ js_arr(Vs({ idx(v_1789->v[0], 0), N((num(idx(v_1789->v[0], 1)) * ((float)(1) - flat_1790))), idx(v_1789->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_1791 = js_call(unit_865, 2, Vs({ js_call(add_862, 3, Vs({ sh_1787, v_1789->v[0], N((-num(js_call(dot_864, 2, Vs({ sh_1787, v_1789->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_1791;
V skin_1792 = idx(get(get(P_859, W[402], &C[973]), W[223], &C[974]), get(get(get(B_1778, W[563], &C[975]), W[73], &C[976]), W[71], &C[977])); (void)skin_1792;
(void)js_call(L_1780, 2, Vs({ S(W[112]), js_fn(w276, Vs({ far_1781, a_1786, dn_1791, O(v_1789), over_1782, q_1783, m_1779, D_1784, skin_1792, F_1785 }), 10) }));
return UNDEF;
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:271 */
static V b274(V *E, V v_1774) {
return js_arr(Vs({ js_add(idx(v_1774, 0), num(E[0])), idx(v_1774, 1) }), 2);
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:269 */
static V b273(V *E, V b_1759) {
V kind_1760 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_1759, W[563], &C[1025]), S(W[109]) })); (void)kind_1760;
V t_2360 = idx(PANTS_940, kind_1760); V l_1761 = idx(t_2360, 0); (void)l_1761; V fat_1762 = idx(t_2360, 1); (void)fat_1762; V more_1763 = idx(t_2360, 2); (void)more_1763;
V c_1764 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1759, W[563], &C[1026]), S(W[109]) })); (void)c_1764;
V A_1765 = get(get(b_1759, W[563], &C[1027]), W[109], &C[1028]); (void)A_1765;
if (!tru(l_1761)) { return UNDEF; }
V e_1766 = js_call(cl_869, 3, Vs({ N((num(l_1761) * num(((eq(kind_1760, S(W[163]))) ? js_call(mix_868, 3, Vs({ N(0.5f), N(1.7f), get(A_1765, W[26], &C[1029]) })) : js_call(mix_868, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_1765, W[26], &C[1030])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_1766;
float W_1767 = (num(E[0]) + (((num(fat_1762) * num(js_call(mix_868, 3, Vs({ N(0.3f), N(1.9f), get(A_1765, W[23], &C[1031]) })))) + 0.05f) * num(S_884))); (void)W_1767;
V t_1768 = js_mcall(b141(E[1], N((float)(0)), e_1766), W[81], M_map, 1, Vs({ at_887 })); (void)t_1768;
set(g_883, W[730], S(W[729]), &C[1032]);
(void)b134(t_1768, N(W_1767), js_call(E[2], 1, Vs({ c_1764 })), UNDEF);
set(g_883, W[730], S(W[731]), &C[1033]);
(void)b136(idx(idx(t_1768, 0), 0), idx(idx(t_1768, 0), 1), N((W_1767 / (float)(2))), js_call(E[2], 1, Vs({ c_1764 })));
if ((eq(more_1763, S(W[739])))) { V k_1769 = js_mcall(b141(E[1], N((num(e_1766) * 0.55f)), e_1766), W[81], M_map, 1, Vs({ at_887 })); (void)k_1769;
{ int i_1770 = 1; (void)i_1770; for (; (((float)(i_1770) < js_len(k_1769))); i_1770++) { set(g_883, W[730], ((((float)(i_1770) == (js_len(k_1769) - (float)(1)))) ? S(W[729]) : S(W[731])), &C[1034]);
(void)b134(js_arr(Vs({ idx(k_1769, (i_1770 - 1)), idx(k_1769, i_1770) }), 2), N((W_1767 * ((float)(1) + (0.75f * powr(((float)(i_1770) / (js_len(k_1769) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_1764 })), UNDEF); } }
set(g_883, W[730], S(W[731]), &C[1035]); }
if ((eq(more_1763, S(W[740])))) { set(g_883, W[730], S(W[729]), &C[1036]);
(void)({ auto a_2361 = js_mcall(b141(E[1], N((num(e_1766) - 0.06f)), e_1766), W[81], M_map, 1, Vs({ at_887 })); auto a_2362 = N((W_1767 * 0.9f)); auto a_2363 = js_call(E[2], 1, Vs({ b130(c_1764, N(0.28f)) })); auto a_2364 = UNDEF; b134(a_2361, a_2362, a_2363, a_2364); });
set(g_883, W[730], S(W[731]), &C[1037]); }
if ((eq(more_1763, S(W[741])))) { V s_1771 = get(js_mcall(E[3], W[608], M_none, 0, nullptr), W[555], &C[1038]); (void)s_1771;
int o_1772 = (tru(E[4]) ? 1 : (-1)); (void)o_1772;
float k_1773 = (((fabsf(num(idx(get(s_1771, W[427], &C[1039]), 2))) < 0.75f)) ? (((float)((o_1772 * (((num(idx(get(s_1771, W[427], &C[1040]), 0)) > (float)(0))) ? 1 : (-1)))) * W_1767) * 0.33f) : (float)(0)); (void)k_1773;
(void)({ auto a_2365 = js_mcall(js_mcall(b141(E[1], N(0.06f), e_1766), W[81], M_map, 1, Vs({ at_887 })), W[81], M_map, 1, Vs({ js_fn(w274, Vs({ val(k_1773) }), 1) })); auto a_2366 = N((0.09f * num(S_884))); auto a_2367 = js_call(E[2], 1, Vs({ b132(get(b_1759, W[563], &C[1041]), S(W[109]), c_1764) })); auto a_2368 = UNDEF; b134(a_2365, a_2366, a_2367, a_2368); }); }
if ((eq(more_1763, S(W[742])))) { V k_1775 = js_mcall(b141(E[1], N(0.34f), N(0.5f)), W[81], M_map, 1, Vs({ at_887 })); (void)k_1775;
set(g_883, W[730], S(W[729]), &C[1042]);
(void)b134(k_1775, N((W_1767 * 1.16f)), js_call(E[2], 1, Vs({ b130(c_1764, N(0.16f)) })), UNDEF);
(void)({ auto a_2370 = js_mcall(k_1775, W[680], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_2371 = N((W_1767 * 1.18f)); auto a_2372 = js_call(E[2], 1, Vs({ ({ auto t_2369 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(b_1759, W[563], &C[1043]), S(W[109]) })); tru(t_2369) ? t_2369 : b130(c_1764, N(0.32f)); }) })); auto a_2373 = UNDEF; b134(a_2370, a_2371, a_2372, a_2373); });
set(g_883, W[730], S(W[731]), &C[1044]); }
if ((eq(more_1763, S(W[743])))) { set(g_883, W[730], S(W[729]), &C[1045]);
{ V l_2374 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_2374.t != T_OBJ || l_2374.o->kind != K_ARR) js_bad("for of"); else for (int i_2375 = 0; i_2375 < l_2374.o->n; i_2375++) { V v_1776 = l_2374.o->v[i_2375]; (void)v_1776; { (void)({ auto a_2377 = js_mcall(b141(E[1], v_1776, js_add(v_1776, 0.03f)), W[81], M_map, 1, Vs({ at_887 })); auto a_2378 = N((W_1767 * 0.72f)); auto a_2379 = js_call(E[2], 1, Vs({ E[5] })); auto a_2380 = UNDEF; b134(a_2377, a_2378, a_2379, a_2380); }); } } }
set(g_883, W[730], S(W[731]), &C[1046]); }
if ((eq(more_1763, S(W[744])))) { set(g_883, W[730], S(W[729]), &C[1047]);
{ float v_1777 = 0.1f; (void)v_1777; for (; ((v_1777 < num(e_1766))); ({ auto t_2381 = (v_1777 + 0.14f); v_1777 = t_2381; t_2381; })) { (void)({ auto a_2383 = js_mcall(b141(E[1], N(v_1777), N((v_1777 + 0.03f))), W[81], M_map, 1, Vs({ at_887 })); auto a_2384 = N(W_1767); auto a_2385 = js_call(E[2], 1, Vs({ ({ auto t_2382 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(b_1759, W[563], &C[1048]), S(W[109]) })); tru(t_2382) ? t_2382 : b130(c_1764, N(0.3f)); }) })); auto a_2386 = UNDEF; b134(a_2383, a_2384, a_2385, a_2386); }); } }
set(g_883, W[730], S(W[731]), &C[1049]);
(void)({ auto a_2388 = js_mcall(b141(E[1], N(0.03f), N((num(e_1766) - 0.01f))), W[81], M_map, 1, Vs({ at_887 })); auto a_2389 = N((0.07f * num(S_884))); auto a_2390 = js_call(E[2], 1, Vs({ ({ auto t_2387 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(b_1759, W[563], &C[1050]), S(W[109]) })); tru(t_2387) ? t_2387 : b130(c_1764, N(0.3f)); }) })); auto a_2391 = UNDEF; b134(a_2388, a_2389, a_2390, a_2391); }); }
return UNDEF;
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:266 */
static V b271(V B_1748, V m_1749, V L_1750, V far_1751) {
V q_1752 = get(B_1748, W[560], &C[952]); (void)q_1752;
V D_1753 = get(B_1748, W[564], &C[953]); (void)D_1753;
V skin_1754 = idx(get(get(P_859, W[402], &C[954]), W[223], &C[955]), get(get(get(B_1748, W[563], &C[956]), W[73], &C[957]), W[71], &C[958])); (void)skin_1754;
V p_1755 = b139(idx(q_1752, js_add(get(I_861, W[618], &C[959]), m_1749)), idx(q_1752, js_add(get(I_861, W[620], &C[960]), m_1749)), idx(q_1752, js_add(get(I_861, W[622], &C[961]), m_1749)), (float)(12), 0.55f); (void)p_1755;
float w_1756 = ((0.44f * num(get(D_1753, W[559], &C[962]))) * num(S_884)); (void)w_1756;
V dim_1757 = js_fn(w272, Vs({ far_1751 }), 1); (void)dim_1757;
(void)({ auto a_2335 = js_mcall(p_1755, W[81], M_map, 1, Vs({ at_887 })); auto a_2336 = N(w_1756); auto a_2337 = js_call(dim_1757, 1, Vs({ skin_1754 })); auto a_2338 = UNDEF; b134(a_2335, a_2336, a_2337, a_2338); });
(void)b275(B_1748, m_1749, L_1750, far_1751, N((float)(0)));
(void)js_call(L_1750, 2, Vs({ S(W[109]), js_fn(w273, Vs({ val(w_1756), p_1755, dim_1757, B_1748, m_1749, skin_1754 }), 6) }));
(void)b275(B_1748, m_1749, L_1750, far_1751, N((float)(1)));
return UNDEF;
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:292 */
static V b280(V *E, V x0_1845, V y0_1846, V x1_1847, V y1_1848, V w_1849, V col_1850) {
if (w_1849.t == T_UNDEF) w_1849 = N(0.52f); if (col_1850.t == T_UNDEF) col_1850 = E[0]; return b189(col_1850, w_1849, js_arr(Vs({ x0_1845, y0_1846, x1_1847, y1_1848 }), 4));
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:292 */
static V b281(V *E, V x_1851, V w_1852, V col_1853) {
return js_call(E[0], 6, Vs({ x_1851, N((-num(w_1852))), x_1851, w_1852, N(0.5f), col_1853 }));
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:286 */
static V b279(V B_1820, V m_1821, V far_1822) {
V q_1823 = get(B_1820, W[560], &C[1051]); (void)q_1823;
V F_1824 = get(js_mcall(B_1820, W[608], M_none, 0, nullptr), W[333], &C[1052]); (void)F_1824;
V h_1825 = idx(q_1823, js_add(get(I_861, W[616], &C[1053]), m_1821)); (void)h_1825;
V e_1826 = js_call(unit_865, 1, Vs({ js_call(sub_863, 2, Vs({ h_1825, idx(q_1823, js_add(get(I_861, W[614], &C[1054]), m_1821)) })) })); (void)e_1826;
V a_1827 = b133(h_1825); (void)a_1827;
V b_1828 = b133(js_call(add_862, 3, Vs({ h_1825, e_1826, N(0.5f) }))); (void)b_1828;
V th_1829 = js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_1824, W[586], &C[1055]), N(0.5f) })), get(F_1824, W[427], &C[1056]), N((tru(m_1821) ? (-0.5f) : 0.5f)) })); (void)th_1829;
V t_1830 = js_call(unit_865, 1, Vs({ js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ th_1829, e_1826, N((-num(js_call(dot_864, 2, Vs({ th_1829, e_1826 }))))) })), get(F_1824, W[584], &C[1057]), N(1.1f) })) })); (void)t_1830;
V n_1831 = b133(js_call(add_862, 3, Vs({ h_1825, t_1830, N(0.5f) }))); (void)n_1831;
V kind_1832 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1820, W[563], &C[1058]), S(W[117]) })); (void)kind_1832;
if (((tru(m_1821) && tru(get(get(get(B_1820, W[563], &C[1059]), W[116], &C[1060]), W[70], &C[1061]))) && tru(idx(GRIP_943, kind_1832)))) { kind_1832 = S(W[358]); }
V own_1833 = js_mcall(P_859, W[410], M_none, 1, Vs({ get(B_1820, W[563], &C[1062]) })); (void)own_1833;
V c_1834 = b130(own_1833, N((tru(far_1822) ? 0.16f : 0.06f))); (void)c_1834;
V ink_1835 = b130(c_1834, N(0.34f)); (void)ink_1835;
float k_1836 = ((((0.27f * num(get(get(B_1820, W[564], &C[1063]), W[559], &C[1064]))) * num(b169(num(get(get(get(B_1820, W[563], &C[1065]), W[117], &C[1066]), W[23], &C[1067]))))) * ((float)(1) + (num(idx(h_1825, 2)) * 0.05f))) * num(S_884)); (void)k_1836;
if ((eq(kind_1832, S(W[118])))) { (void)b136(idx(a_1827, 0), idx(a_1827, 1), N(k_1836), c_1834);
V p_1844 = js_call(unit_865, 1, Vs({ js_call(add_862, 3, Vs({ t_1830, e_1826, N(0.55f) })) })); (void)p_1844;
(void)b134(js_arr(Vs({ a_1827, b133(js_call(add_862, 3, Vs({ h_1825, p_1844, N(((0.3f * num(get(get(B_1820, W[564], &C[1068]), W[559], &C[1069]))) * num(b169(num(get(get(get(B_1820, W[563], &C[1070]), W[117], &C[1071]), W[23], &C[1072])))))) }))) }), 2), N(((0.15f / 0.27f) * k_1836)), c_1834, UNDEF);
return UNDEF; }
float X_1837 = (num(idx(b_1828, 0)) - num(idx(a_1827, 0))); (void)X_1837;
float Y1_1838 = (num(idx(b_1828, 1)) - num(idx(a_1827, 1))); (void)Y1_1838;
float long_1839 = (hyp(X_1837, Y1_1838) / (0.5f * num(S_884))); (void)long_1839;
float side_1840 = (((X_1837 * (num(idx(n_1831, 1)) - num(idx(a_1827, 1)))) - (Y1_1838 * (num(idx(n_1831, 0)) - num(idx(a_1827, 0))))) / (num(S_884) * num(S_884))); (void)side_1840;
V keep_1841 = ({ auto t_2392 = ({ auto t_2393 = get(B_1820, W[745], &C[1073]); tru(t_2393) ? t_2393 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_1820, W[745], t_2392, &C[1074]); t_2392; }); (void)keep_1841;
if (((fabsf(side_1840) > 0.02f))) { setidx(keep_1841, m_1821, val((((side_1840 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(a_1827, 0), idx(a_1827, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N(atan2f(Y1_1838, X_1837)) }));
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N(((k_1836 * 1.32f) * num(js_call(mix_868, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_869, 1, Vs({ N(long_1839) })) }))))), N(((k_1836 * 1.32f) * num(idx(keep_1841, m_1821)))) }));
V f_1842 = js_fn(w280, Vs({ c_1834 }), 1); (void)f_1842;
V cuff_1843 = js_fn(w281, Vs({ f_1842 }), 1); (void)cuff_1843;
if ((eq(kind_1832, S(W[166])))) { (void)b136(N((float)(0)), N(0.12f), N(1.08f), c_1834);
(void)js_call(f_1842, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_1842, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b189(ink_1835, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b189(ink_1835, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b189(ink_1835, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_1832, S(W[358])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[712], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_883, W[649], c_1834, &C[1075]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_call(f_1842, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_2394 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_2394.t != T_OBJ || l_2394.o->kind != K_ARR) js_bad("for of"); else for (int i_2395 = 0; i_2395 < l_2394.o->n; i_2395++) { V y_1854 = l_2394.o->v[i_2395]; (void)y_1854; { (void)b189(ink_1835, N(0.13f), js_arr(Vs({ N(0.62f), y_1854, N(1.02f), y_1854 }), 4)); } } }
(void)b189(ink_1835, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_1832, S(W[357])))) { (void)b136(N((float)(0)), N((float)(0)), N(0.95f), c_1834);
{ V l_2397 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_2397.t != T_OBJ || l_2397.o->kind != K_ARR) js_bad("for of"); else for (int i_2398 = 0; i_2398 < l_2397.o->n; i_2398++) { V t_2399 = l_2397.o->v[i_2398]; V x_1855 = idx(t_2399, 0); (void)x_1855; V y_1856 = idx(t_2399, 1); (void)y_1856; { (void)js_call(f_1842, 5, Vs({ N(0.3f), N((num(y_1856) * 0.55f)), x_1855, y_1856, N(0.5f) })); } } }
(void)js_call(f_1842, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_1832, S(W[90])))) { (void)b136(N((float)(0)), N((float)(0)), N(0.9f), c_1834);
{ V l_2400 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_2400.t != T_OBJ || l_2400.o->kind != K_ARR) js_bad("for of"); else for (int i_2401 = 0; i_2401 < l_2400.o->n; i_2401++) { V t_2402 = l_2400.o->v[i_2401]; V x_1857 = idx(t_2402, 0); (void)x_1857; V y_1858 = idx(t_2402, 1); (void)y_1858; { (void)js_call(f_1842, 5, Vs({ N(0.1f), N((num(y_1858) * 0.8f)), x_1857, y_1858, N(0.62f) })); } } }
(void)js_call(f_1842, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b189(ink_1835, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b189(ink_1835, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_1832, S(W[359])))) { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[712], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_883, W[649], c_1834, &C[1076]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_call(f_1842, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_2403 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_2403.t != T_OBJ || l_2403.o->kind != K_ARR) js_bad("for of"); else for (int i_2404 = 0; i_2404 < l_2403.o->n; i_2404++) { V y_1859 = l_2403.o->v[i_2404]; (void)y_1859; { (void)b189(ink_1835, N(0.13f), js_arr(Vs({ N(0.45f), y_1859, N(0.95f), y_1859 }), 4)); } } } }
if (((eq(kind_1832, S(W[360]))) || (eq(kind_1832, S(W[330]))))) { (void)b136(N((float)(0)), N(0.05f), N((float)(1)), c_1834);
bool p_1860 = eq(kind_1832, S(W[360])); (void)p_1860;
(void)js_call(f_1842, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_1860) ? 2.1f : 2.f)), N(((p_1860) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_1842, 5, Vs({ N(0.2f), N(((p_1860) ? 0.05f : 0.55f)), N(((p_1860) ? 2.2f : 1.8f)), N(((p_1860) ? 0.15f : 0.75f)), N(((p_1860) ? 0.5f : 0.46f)) }));
(void)js_call(f_1842, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_1860) ? 0.85f : 0.55f)), N(((p_1860) ? 0.5f : (-0.02f))), N(0.48f), b130(c_1834, N(0.08f)) }));
if ((p_1860)) { (void)b189(ink_1835, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_2406 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_2406.t != T_OBJ || l_2406.o->kind != K_ARR) js_bad("for of"); else for (int i_2407 = 0; i_2407 < l_2406.o->n; i_2407++) { V y_1861 = l_2406.o->v[i_2407]; (void)y_1861; { (void)b189(ink_1835, N(0.13f), js_arr(Vs({ N(0.7f), y_1861, N((float)(1)), y_1861 }), 4)); } } } } }
if ((eq(kind_1832, S(W[225])))) { (void)b137(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_1834);
(void)js_call(f_1842, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_1843, 3, Vs({ N((-0.95f)), N(0.72f), b130(c_1834, N(0.28f)) })); }
if ((eq(kind_1832, S(W[226])))) { (void)b136(N(0.05f), N((float)(0)), N(1.f), c_1834);
{ V l_2409 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_2409.t != T_OBJ || l_2409.o->kind != K_ARR) js_bad("for of"); else for (int i_2410 = 0; i_2410 < l_2409.o->n; i_2410++) { V y_1862 = l_2409.o->v[i_2410]; (void)y_1862; { (void)js_call(f_1842, 5, Vs({ N(0.3f), y_1862, N((1.6f - (fabsf(num(y_1862)) * 0.4f))), N((num(y_1862) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_1842, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_2412 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_2412.t != T_OBJ || l_2412.o->kind != K_ARR) js_bad("for of"); else for (int i_2413 = 0; i_2413 < l_2412.o->n; i_2413++) { V y_1863 = l_2412.o->v[i_2413]; (void)y_1863; { (void)b189(ink_1835, N(0.11f), js_arr(Vs({ N((-0.35f)), y_1863, N(0.25f), y_1863 }), 4)); } } }
(void)js_call(cuff_1843, 3, Vs({ N((-1.f)), N(0.7f), b130(c_1834, N(0.14f)) })); }
if ((eq(kind_1832, S(W[227])))) { (void)b137(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_1834);
(void)js_call(f_1842, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b130(c_1834, N(0.1f)) }));
(void)b137(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b127(c_1834, PALE_875, N(0.35f)));
(void)js_call(f_1842, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_875 })); }
if ((eq(kind_1832, S(W[361])))) { (void)b137(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_1834);
{ V l_2415 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_2415.t != T_OBJ || l_2415.o->kind != K_ARR) js_bad("for of"); else for (int i_2416 = 0; i_2416 < l_2415.o->n; i_2416++) { V y_1865 = l_2415.o->v[i_2416]; (void)y_1865; { (void)b136(N((1.2f - (fabsf(num(y_1865)) * 0.25f))), y_1865, N(0.44f), c_1834); } } }
V pad_1864 = (((b129(own_1833) < 0.3f)) ? S(W[210]) : S(W[746])); (void)pad_1864;
(void)b137(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_1864);
{ V l_2418 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_2418.t != T_OBJ || l_2418.o->kind != K_ARR) js_bad("for of"); else for (int i_2419 = 0; i_2419 < l_2418.o->n; i_2419++) { V y_1866 = l_2418.o->v[i_2419]; (void)y_1866; { (void)b136(N((1.05f - (fabsf(num(y_1866)) * 0.22f))), y_1866, N(0.19f), pad_1864); } } } }
if ((eq(kind_1832, S(W[362])))) { (void)b136(N((float)(0)), N((float)(0)), N((float)(1)), c_1834);
{ V l_2421 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_2421.t != T_OBJ || l_2421.o->kind != K_ARR) js_bad("for of"); else for (int i_2422 = 0; i_2422 < l_2421.o->n; i_2422++) { V y_1867 = l_2421.o->v[i_2422]; (void)y_1867; { float x_1868 = (1.35f - (fabsf(num(y_1867)) * 0.4f)); (void)x_1868;
(void)js_call(f_1842, 5, Vs({ N(0.2f), N((num(y_1867) * 0.7f)), N(x_1868), y_1867, N(0.44f) }));
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N(x_1868), N((num(y_1867) - 0.24f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((x_1868 + 0.75f)), N((num(y_1867) - 0.12f)), N((x_1868 + 0.95f)), js_add(y_1867, 0.28f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((x_1868 + 0.4f)), js_add(y_1867, 0.22f), N(x_1868), js_add(y_1867, 0.24f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], PALE_875, &C[1077]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } } } }
if ((eq(kind_1832, S(W[228])))) { (void)js_call(f_1842, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b136(N(0.25f), N((float)(0)), N(0.62f), b130(c_1834, N(0.2f)));
{ V l_2424 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2424.t != T_OBJ || l_2424.o->kind != K_ARR) js_bad("for of"); else for (int i_2425 = 0; i_2425 < l_2424.o->n; i_2425++) { V s_1869 = l_2424.o->v[i_2425]; (void)s_1869; { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N(0.3f), N((num(s_1869) * 0.3f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_1869) * 1.35f)), N(1.7f), N((num(s_1869) * 0.5f)) }));
set(g_883, W[646], val(0.42f), &C[1078]);
set(g_883, W[647], c_1834, &C[1079]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); } } }
(void)b136(N(0.25f), N((float)(0)), N(0.22f), b131(own_1833)); }
if ((eq(kind_1832, S(W[229])))) { (void)js_call(f_1842, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[213]) }));
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_870) * 0.62f)), N((PI_870 * 0.72f)) }));
set(g_883, W[646], val(0.32f), &C[1080]);
set(g_883, W[647], c_1834, &C[1081]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); }
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:309 */
static V b283(V *E, V c_1881) {
return b130(c_1881, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:310 */
static V b284(V *E, V b_1882) {
return ({ auto t_2431 = B(eq(js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_1882, W[563], &C[1093]), S(W[117]) })), S(W[118]))); tru(t_2431) ? t_2431 : ({ auto t_2432 = E[0]; tru(t_2432) ? get(get(get(b_1882, W[563], &C[1094]), W[116], &C[1095]), W[70], &C[1096]) : t_2432; }); });
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b285(V *E, V b_1883) {
if (tru(js_call(E[0], 1, Vs({ b_1883 })))) { (void)b279(b_1883, E[1], E[2]); }
return UNDEF;
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:250 */
static V b265(V c_1710) {
return (((b129(c_1710) > 0.8f)) ? S(W[180]) : PALE_875);
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:311 */
static V b286(V *E, V b_1884) {
V s_1885 = idx(SHIRT_938, js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_1884, W[563], &C[1097]), S(W[104]) }))); (void)s_1885;
V A_1886 = get(get(b_1884, W[563], &C[1098]), W[104], &C[1099]); (void)A_1886;
if (!tru(get(s_1885, W[28], &C[1100]))) { return UNDEF; }
V l_1887 = js_call(cl_869, 3, Vs({ N((num(get(s_1885, W[28], &C[1101])) * num((((num(get(s_1885, W[28], &C[1102])) > 0.7f)) ? js_call(mix_868, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_1886, W[28], &C[1103])) * (float)(2)))) })) : js_call(mix_868, 3, Vs({ N(0.4f), N(1.9f), get(A_1886, W[28], &C[1104]) })))))), N(0.1f), N(0.97f) })); (void)l_1887;
V c0_1888 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1884, W[563], &C[1105]), S(W[104]) })); (void)c0_1888;
V z1_1889 = b132(get(b_1884, W[563], &C[1106]), S(W[104]), c0_1888); (void)z1_1889;
V c_1890 = (tru(get(s_1885, W[747], &C[1107])) ? b265(c0_1888) : (tru(get(s_1885, W[748], &C[1108])) ? ((eq(z1_1889, DARK_873)) ? PALE_875 : z1_1889) : c0_1888)); (void)c_1890;
float W_1891 = (num(E[0]) + (num(js_add(js_add(({ auto t_2433 = get(s_1885, W[687], &C[1109]); tru(t_2433) ? t_2433 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_1886, W[23], &C[1110]))))) * num(S_884))); (void)W_1891;
V o_1892 = js_mcall(b141(E[1], N((float)(0)), l_1887), W[81], M_map, 1, Vs({ at_887 })); (void)o_1892;
(void)b134(o_1892, N(W_1891), js_call(E[2], 1, Vs({ c_1890 })), UNDEF);
if (tru(get(s_1885, W[749], &C[1111]))) { set(g_883, W[730], S(W[729]), &C[1112]);
(void)({ auto a_2434 = js_mcall(b141(E[1], N((num(l_1887) * 0.55f)), l_1887), W[81], M_map, 1, Vs({ at_887 })); auto a_2435 = N((W_1891 * 1.35f)); auto a_2436 = js_call(E[2], 1, Vs({ c_1890 })); auto a_2437 = UNDEF; b134(a_2434, a_2435, a_2436, a_2437); });
set(g_883, W[730], S(W[731]), &C[1113]); }
if (tru(get(s_1885, W[750], &C[1114]))) { V q_1893 = RAINBOW_937; (void)q_1893;
set(g_883, W[730], S(W[729]), &C[1115]);
{ int i_1894 = 0; (void)i_1894; for (; ((i_1894 < 5)); i_1894++) { (void)({ auto a_2438 = js_mcall(b141(E[1], N(((num(l_1887) * (float)(i_1894)) / (float)(5))), N(((num(l_1887) * (float)((i_1894 + 1))) / (float)(5)))), W[81], M_map, 1, Vs({ at_887 })); auto a_2439 = N(W_1891); auto a_2440 = js_call(E[2], 1, Vs({ idx(q_1893, i_1894) })); auto a_2441 = UNDEF; b134(a_2438, a_2439, a_2440, a_2441); }); } }
set(g_883, W[730], S(W[731]), &C[1116]); }
if (tru(get(s_1885, W[751], &C[1117]))) { set(g_883, W[730], S(W[729]), &C[1118]);
{ float v_1895 = 0.12f; (void)v_1895; for (; ((v_1895 < num(l_1887))); ({ auto t_2442 = (v_1895 + 0.16f); v_1895 = t_2442; t_2442; })) { (void)({ auto a_2444 = js_mcall(b141(E[1], N(v_1895), N((v_1895 + 0.035f))), W[81], M_map, 1, Vs({ at_887 })); auto a_2445 = N(W_1891); auto a_2446 = js_call(E[2], 1, Vs({ ({ auto t_2443 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(b_1884, W[563], &C[1119]), S(W[104]) })); tru(t_2443) ? t_2443 : b130(c_1890, N(0.3f)); }) })); auto a_2447 = UNDEF; b134(a_2444, a_2445, a_2446, a_2447); }); } }
set(g_883, W[730], S(W[731]), &C[1120]); }
if (tru(get(s_1885, W[752], &C[1121]))) { { V l_2448 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_2448.t != T_OBJ || l_2448.o->kind != K_ARR) js_bad("for of"); else for (int i_2449 = 0; i_2449 < l_2448.o->n; i_2449++) { V v_1896 = l_2448.o->v[i_2449]; (void)v_1896; { V k_1897 = b133(idx(b141(E[1], N((num(l_1887) * num(v_1896))), N(((num(l_1887) * num(v_1896)) + 0.01f))), 0)); (void)k_1897;
(void)b136(idx(k_1897, 0), idx(k_1897, 1), N((0.09f * num(S_884))), js_call(E[2], 1, Vs({ z1_1889 }))); } } } }
if (tru(get(s_1885, W[753], &C[1122]))) { { int i_1898 = 1; (void)i_1898; for (; ((i_1898 < 4)); i_1898++) { V z_1899 = js_mcall(b141(E[1], N(((num(l_1887) * (float)(i_1898)) / (float)(4))), N((((num(l_1887) * (float)(i_1898)) / (float)(4)) + 0.05f))), W[81], M_map, 1, Vs({ at_887 })); (void)z_1899;
set(g_883, W[730], S(W[729]), &C[1123]);
(void)b134(z_1899, N(W_1891), js_call(E[2], 1, Vs({ z1_1889 })), UNDEF);
set(g_883, W[730], S(W[731]), &C[1124]); } } }
if (tru(get(s_1885, W[754], &C[1125]))) { (void)({ auto a_2451 = js_mcall(b141(E[1], N((num(l_1887) - 0.05f)), l_1887), W[81], M_map, 1, Vs({ at_887 })); auto a_2452 = N((W_1891 * 0.95f)); auto a_2453 = js_call(E[2], 1, Vs({ b130(c_1890, N(0.22f)) })); auto a_2454 = UNDEF; b134(a_2451, a_2452, a_2453, a_2454); }); }
if ((tru(get(s_1885, W[755], &C[1126])) && !tru(get(s_1885, W[748], &C[1127])))) { (void)({ auto a_2455 = js_mcall(b141(E[1], l_1887, N(mn((float)(1), num(js_add(l_1887, 0.03f))))), W[81], M_map, 1, Vs({ at_887 })); auto a_2456 = N((W_1891 * 0.86f)); auto a_2457 = js_call(E[2], 1, Vs({ PALE_875 })); auto a_2458 = UNDEF; b134(a_2455, a_2456, a_2457, a_2458); }); }
if (tru(get(s_1885, W[756], &C[1128]))) { (void)({ auto a_2459 = js_mcall(b141(E[1], N((num(l_1887) - 0.03f)), l_1887), W[81], M_map, 1, Vs({ at_887 })); auto a_2460 = N((W_1891 * 0.98f)); auto a_2461 = js_call(E[2], 1, Vs({ z1_1889 })); auto a_2462 = UNDEF; b134(a_2459, a_2460, a_2461, a_2462); }); }
return UNDEF;
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:314 */
static V b287(V *E, V b_1900) {
if (!tru(js_call(E[0], 1, Vs({ b_1900 })))) { (void)b279(b_1900, E[1], E[2]); }
return UNDEF;
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:308 */
static V b282(V B_1870, V m_1871, V L_1872, V far_1873) {
V q_1874 = get(B_1870, W[560], &C[1082]); (void)q_1874;
V D_1875 = get(B_1870, W[564], &C[1083]); (void)D_1875;
V skin_1876 = idx(get(get(P_859, W[402], &C[1084]), W[223], &C[1085]), get(get(get(B_1870, W[563], &C[1086]), W[73], &C[1087]), W[71], &C[1088])); (void)skin_1876;
V p_1877 = b139(idx(q_1874, js_add(get(I_861, W[612], &C[1089]), m_1871)), idx(q_1874, js_add(get(I_861, W[614], &C[1090]), m_1871)), idx(q_1874, js_add(get(I_861, W[616], &C[1091]), m_1871)), (float)(12), 0.7f); (void)p_1877;
float w_1878 = ((0.36f * num(get(D_1875, W[559], &C[1092]))) * num(S_884)); (void)w_1878;
V dim_1879 = js_fn(w283, Vs({ far_1873 }), 1); (void)dim_1879;
(void)({ auto a_2427 = js_mcall(p_1877, W[81], M_map, 1, Vs({ at_887 })); auto a_2428 = N(w_1878); auto a_2429 = js_call(dim_1879, 1, Vs({ skin_1876 })); auto a_2430 = UNDEF; b134(a_2427, a_2428, a_2429, a_2430); });
V plain_1880 = js_fn(w284, Vs({ m_1871 }), 1); (void)plain_1880;
(void)js_call(L_1872, 2, Vs({ S(W[117]), js_fn(w285, Vs({ plain_1880, m_1871, far_1873 }), 3) }));
(void)js_call(L_1872, 2, Vs({ S(W[104]), js_fn(w286, Vs({ val(w_1878), p_1877, dim_1879 }), 3) }));
(void)js_call(L_1872, 2, Vs({ S(W[117]), js_fn(w287, Vs({ plain_1880, m_1871, far_1873 }), 3) }));
return UNDEF;
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:319 */
static V b289(V *E, V b_1907) {
if ((tru(get(b_1907, W[571], &C[1143])) && (eq(get(get(b_1907, W[571], &C[1144]), W[405], &C[1145]), S(W[104]))))) { return UNDEF; }
V c_1908 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1907, W[563], &C[1146]), S(W[109]) })); (void)c_1908;
(void)b269(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_1907, W[563], &C[1147]), W[109], &C[1148]), W[23], &C[1149])))), c_1908, 0.3f);
return UNDEF;
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:322 */
static V b291(V *E, V v_1921, V a_1922, V k_1923) {
if (k_1923.t == T_UNDEF) k_1923 = N((float)(0)); return b133(js_mcall(E[0], W[223], M_none, 3, Vs({ v_1921, a_1922, js_add(E[1], k_1923) })));
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:326 */
static V b292(V *E, V v_1925, float w_1926, V col_1927) {
V p_1928 = js_arr(nullptr, 0); (void)p_1928;
{ int k_1929 = (-5); (void)k_1929; for (; ((k_1929 <= 5)); k_1929++) { float a_1930 = ((((float)(k_1929) / (float)(5)) * PI_870) / (float)(2)); (void)a_1930;
V F_1931 = get(get(E[0], W[722], &C[1173]), W[333], &C[1174]); (void)F_1931;
(void)js_mcall(p_1928, W[431], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_1925, N((a_1930 - atan2f(num(idx(get(F_1931, W[586], &C[1175]), 0)), num(idx(get(F_1931, W[586], &C[1176]), 2))))) })) })); } }
(void)b134(p_1928, N((w_1926 * num(S_884))), col_1927, UNDEF);
return UNDEF;
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:326 */
static V b293(V *E, V v_1932, V a_1933) {
V p_1934 = js_mcall(E[0], W[223], M_none, 3, Vs({ v_1932, a_1933, E[1] })); (void)p_1934;
return (((num(idx(js_call(sub_863, 2, Vs({ p_1934, js_mcall(E[0], W[723], M_none, 1, Vs({ v_1932 })) })), 2)) > 0.06f)) ? b133(p_1934) : NUL_());
return UNDEF;
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:327 */
static V b294(V *E, V v_1941) {
return js_call(E[0], 2, Vs({ v_1941, N(num(E[1])) }));
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:331 */
static V b295(V *E, float d_1951, V w_1952, V col_1953) {
return b135(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_1952))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_1951 * 0.7f))), N(((-num(w_1952)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_1951)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_1951 * 0.7f))), N((num(w_1952) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_1952 })) }), 5), col_1953, N((0.05f * num(S_884))));
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:321 */
static V b290(V *E, V b_1909) {
V s_1910 = idx(SHIRT_938, js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_1909, W[563], &C[1152]), S(W[104]) }))); (void)s_1910;
V A_1911 = get(get(b_1909, W[563], &C[1153]), W[104], &C[1154]); (void)A_1911;
V c_1912 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_1909, W[563], &C[1155]), S(W[104]) })); (void)c_1912;
V z_1913 = b132(get(b_1909, W[563], &C[1156]), S(W[104]), c_1912); (void)z_1913;
V more_1914 = js_add(js_add(({ auto t_2467 = get(s_1910, W[687], &C[1157]); tru(t_2467) ? t_2467 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_1911, W[23], &C[1158])) - 0.3f))); (void)more_1914;
V base_1915 = (tru(get(s_1910, W[747], &C[1159])) ? b265(c_1912) : c_1912); (void)base_1915;
V front_1916 = get(E[0], W[474], &C[1160]); (void)front_1916;
V on1_1917 = js_fn(w291, Vs({ E[0], more_1914 }), 2); (void)on1_1917;
V sh_1918 = js_mcall(js_arr(Vs({ idx(E[1], get(I_861, W[612], &C[1161])), idx(E[1], get(I_861, W[613], &C[1162])) }), 2), W[81], M_map, 1, Vs({ at_887 })); (void)sh_1918;
if (tru(get(s_1910, W[758], &C[1163]))) { (void)b269(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b269(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b134(sh_1918, N(((0.42f * num(get(E[3], W[559], &C[1164]))) * num(S_884))), E[2], UNDEF); }
if (tru(get(s_1910, W[759], &C[1165]))) { V p_1924 = b133(js_call(add_862, 3, Vs({ js_mcall(E[0], W[723], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[586], &C[1166]), N((-0.35f)) }))); (void)p_1924;
(void)b136(idx(p_1924, 0), idx(p_1924, 1), N((0.62f * num(S_884))), b130(c_1912, N(0.14f))); }
(void)b269(E[0], N((num(get(s_1910, W[760], &C[1167])) - (0.1f * (num(get(A_1911, W[23], &C[1168])) - 0.5f)))), N((tru(get(s_1910, W[758], &C[1169])) ? 0.78f : 0.96f)), num(more_1914), base_1915, 0.22f);
if (!tru(get(s_1910, W[758], &C[1170]))) { (void)b134(js_arr(Vs({ idx(sh_1918, 0), b133(js_mcall(E[0], W[723], M_none, 1, Vs({ N(0.98f) }))), idx(sh_1918, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[559], &C[1171]))), more_1914)) * num(S_884))), (tru(get(s_1910, W[750], &C[1172])) ? idx(RAINBOW_937, 0) : base_1915), UNDEF); }
V around_1919 = js_fn(w292, Vs({ E[0], on1_1917 }), 2); (void)around_1919;
V seen_1920 = js_fn(w293, Vs({ E[0], more_1914 }), 2); (void)seen_1920;
if (tru(get(s_1910, W[750], &C[1177]))) { { int i_1935 = 4; (void)i_1935; for (; ((i_1935 >= 0)); i_1935--) { (void)b269(E[0], js_add(get(s_1910, W[760], &C[1178]), 0.02f), js_call(mix_868, 3, Vs({ get(s_1910, W[760], &C[1179]), N(0.9f), N(((float)((5 - i_1935)) / (float)(5))) })), num(js_add(more_1914, (0.004f * (float)((4 - i_1935))))), idx(RAINBOW_937, i_1935), 0.06f); } } }
if (tru(get(s_1910, W[751], &C[1180]))) { V col_1936 = ({ auto t_2468 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(b_1909, W[563], &C[1181]), S(W[104]) })); tru(t_2468) ? t_2468 : b130(c_1912, N(0.3f)); }); (void)col_1936;
{ int i_1937 = 0; (void)i_1937; for (; ((i_1937 < 5)); i_1937++) { (void)js_call(around_1919, 3, Vs({ N((0.02f + ((float)(i_1937) * 0.2f))), N(0.07f), col_1936 })); } }
{ int k_1938 = 0; (void)k_1938; for (; ((k_1938 < 10)); k_1938++) { float a_1939 = (((float)(k_1938) / (float)(10)) * TAU_871); (void)a_1939;
V p_1940 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[81], M_map, 1, Vs({ js_fn(w294, Vs({ seen_1920, val(a_1939) }), 2) })), W[80], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_1940;
if (((js_len(p_1940) > (float)(1)))) { (void)b134(p_1940, N((0.07f * num(S_884))), col_1936, UNDEF); } } } }
if (tru(get(s_1910, W[752], &C[1182]))) { { int i_1942 = 0; (void)i_1942; for (; ((i_1942 < 4)); i_1942++) { { int k_1943 = 0; (void)k_1943; for (; ((k_1943 < 9)); k_1943++) { V p_1944 = js_call(seen_1920, 2, Vs({ N((0.05f + ((float)(i_1942) * 0.25f))), N(((((float)(k_1943) + ((float)((i_1942 % 2)) / (float)(2))) / (float)(9)) * TAU_871)) })); (void)p_1944;
if (tru(p_1944)) { (void)b136(idx(p_1944, 0), idx(p_1944, 1), N((0.085f * num(S_884))), z_1913); } } } } } }
if (tru(get(s_1910, W[758], &C[1183]))) { { V l_2469 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2469.t != T_OBJ || l_2469.o->kind != K_ARR) js_bad("for of"); else for (int i_2470 = 0; i_2470 < l_2469.o->n; i_2470++) { V m_1945 = l_2469.o->v[i_2470]; (void)m_1945; { { V l_2472 = js_arr(Vs({ N((float)(0)), N(PI_870) }), 2); if (l_2472.t != T_OBJ || l_2472.o->kind != K_ARR) js_bad("for of"); else for (int i_2473 = 0; i_2473 < l_2472.o->n; i_2473++) { V z0_1946 = l_2472.o->v[i_2473]; (void)z0_1946; { V a_1947 = js_add(z0_1946, (num(m_1945) * (tru(z0_1946) ? (-0.6f) : 0.6f))); (void)a_1947;
V F_1948 = js_mcall(E[0], W[223], M_none, 3, Vs({ N(0.74f), a_1947, more_1914 })); (void)F_1948;
V G2_1949 = js_mcall(E[0], W[223], M_none, 3, Vs({ N(1.02f), a_1947, N((-0.12f)) })); (void)G2_1949;
if (((num(idx(js_call(sub_863, 2, Vs({ F_1948, js_mcall(E[0], W[723], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b134(js_arr(Vs({ b133(F_1948), b133(G2_1949) }), 2), N((0.24f * num(S_884))), base_1915, UNDEF); } } } } } } } }
if (tru(front_1916)) { V neck_1950 = js_fn(w295, Vs({ on1_1917 }), 1); (void)neck_1950;
if (((((!tru(get(s_1910, W[761], &C[1184])) && !tru(get(s_1910, W[755], &C[1185]))) && !tru(get(s_1910, W[759], &C[1186]))) && !tru(get(s_1910, W[762], &C[1187]))) && !tru(get(s_1910, W[758], &C[1188])))) { (void)js_call(neck_1950, 3, Vs({ N(0.13f), N(0.5f), b130(E[2], N(0.06f)) })); }
if (tru(get(s_1910, W[758], &C[1189]))) { (void)js_call(neck_1950, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_1910, W[762], &C[1190]))) { (void)({ auto a_2475 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_1917, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_2476 = N((0.05f * num(S_884))); auto a_2477 = b130(c_1912, N(0.2f)); auto a_2478 = UNDEF; b134(a_2475, a_2476, a_2477, a_2478); });
{ V l_2479 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_2479.t != T_OBJ || l_2479.o->kind != K_ARR) js_bad("for of"); else for (int i_2480 = 0; i_2480 < l_2479.o->n; i_2480++) { V v_1954 = l_2479.o->v[i_2480]; (void)v_1954; { V p_1955 = js_call(on1_1917, 2, Vs({ v_1954, N((float)(0)) })); (void)p_1955;
(void)b136(idx(p_1955, 0), idx(p_1955, 1), N((0.055f * num(S_884))), z_1913); } } } }
if (tru(get(s_1910, W[763], &C[1191]))) { (void)js_call(neck_1950, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_2482 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2482.t != T_OBJ || l_2482.o->kind != K_ARR) js_bad("for of"); else for (int i_2483 = 0; i_2483 < l_2482.o->n; i_2483++) { V m_1956 = l_2482.o->v[i_2483]; (void)m_1956; { (void)({ auto a_2485 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(1.04f), N((num(m_1956) * 0.62f)) })), js_call(on1_1917, 2, Vs({ N(0.8f), N((num(m_1956) * 0.34f)) })), js_call(on1_1917, 2, Vs({ N(0.92f), N((num(m_1956) * 0.04f)) })) }), 3); auto a_2486 = b130(c_1912, N(0.1f)); auto a_2487 = N((0.05f * num(S_884))); b135(a_2485, a_2486, a_2487); }); } } } }
if (tru(get(s_1910, W[755], &C[1192]))) { (void)b135(js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_1917, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_1917, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_1910, W[748], &C[1193])) && (!eq(z_1913, DARK_873))) ? z_1913 : PALE_875), N((0.05f * num(S_884))));
{ V l_2488 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2488.t != T_OBJ || l_2488.o->kind != K_ARR) js_bad("for of"); else for (int i_2489 = 0; i_2489 < l_2488.o->n; i_2489++) { V m_1957 = l_2488.o->v[i_2489]; (void)m_1957; { (void)({ auto a_2491 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(1.03f), N((num(m_1957) * 0.5f)) })), js_call(on1_1917, 2, Vs({ N(0.42f), N((num(m_1957) * 0.02f)) })), js_call(on1_1917, 2, Vs({ N(0.7f), N((num(m_1957) * 0.75f)) })), js_call(on1_1917, 2, Vs({ N(0.95f), N((num(m_1957) * 0.85f)) })) }), 4); auto a_2492 = b130(c_1912, N(0.22f)); auto a_2493 = N((0.05f * num(S_884))); b135(a_2491, a_2492, a_2493); }); } } }
{ V l_2494 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_2494.t != T_OBJ || l_2494.o->kind != K_ARR) js_bad("for of"); else for (int i_2495 = 0; i_2495 < l_2494.o->n; i_2495++) { V v_1958 = l_2494.o->v[i_2495]; (void)v_1958; { V p_1959 = js_call(on1_1917, 2, Vs({ v_1958, N(0.06f) })); (void)p_1959;
(void)b136(idx(p_1959, 0), idx(p_1959, 1), N((0.06f * num(S_884))), z_1913); } } }
(void)({ auto a_2497 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_1917, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_2498 = N((0.045f * num(S_884))); auto a_2499 = b130(c_1912, N(0.3f)); auto a_2500 = UNDEF; b134(a_2497, a_2498, a_2499, a_2500); }); }
if (tru(get(s_1910, W[761], &C[1194]))) { (void)js_call(neck_1950, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_2501 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_1917, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_1917, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_2502 = N((0.17f * num(S_884))); auto a_2503 = b130(c_1912, N(0.16f)); auto a_2504 = UNDEF; b134(a_2501, a_2502, a_2503, a_2504); });
(void)({ auto a_2505 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_1917, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_2506 = N((0.17f * num(S_884))); auto a_2507 = b130(c_1912, N(0.16f)); auto a_2508 = UNDEF; b134(a_2505, a_2506, a_2507, a_2508); }); }
if (tru(get(s_1910, W[759], &C[1195]))) { (void)js_call(neck_1950, 3, Vs({ N(0.12f), N(0.5f), b130(E[2], N(0.06f)) }));
{ V l_2509 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2509.t != T_OBJ || l_2509.o->kind != K_ARR) js_bad("for of"); else for (int i_2510 = 0; i_2510 < l_2509.o->n; i_2510++) { V m_1960 = l_2509.o->v[i_2510]; (void)m_1960; { (void)b134(js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(0.9f), N((num(m_1960) * 0.3f)) })), js_call(on1_1917, 2, Vs({ N(0.66f), N((num(m_1960) * 0.3f)) })) }), 2), N((0.06f * num(S_884))), z_1913, UNDEF); } } }
(void)({ auto a_2512 = js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_1917, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_1917, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_1917, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_2513 = b130(c_1912, N(0.12f)); auto a_2514 = N((0.08f * num(S_884))); b135(a_2512, a_2513, a_2514); }); }
if (tru(get(s_1910, W[764], &C[1196]))) { V p_1961 = js_call(on1_1917, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_1961;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(p_1961, 0), idx(p_1961, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[722], &C[1197]), W[333], &C[1198]), W[584], &C[1199]), 0)), num(idx(get(get(get(E[0], W[722], &C[1200]), W[333], &C[1201]), W[584], &C[1202]), 1)))) }));
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ js_call(cl_869, 3, Vs({ idx(get(get(get(E[0], W[722], &C[1203]), W[333], &C[1204]), W[427], &C[1205]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_1910, W[764], &C[1206]), S(W[765])))) { (void)b191((0.3f * num(S_884))); } else { (void)b190((0.36f * num(S_884)), 0.45f); }
set(g_883, W[649], z_1913, &C[1207]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr); }
if (tru(get(s_1910, W[756], &C[1208]))) { V p_1962 = js_call(on1_1917, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_1962;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
set(g_883, W[646], val((0.1f * num(S_884))), &C[1209]);
set(g_883, W[647], z_1913, &C[1210]);
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[652], M_ellipse, 7, Vs({ idx(p_1962, 0), idx(p_1962, 1), N(((0.27f * num(S_884)) * mx(0.1f, num(idx(get(get(get(E[0], W[722], &C[1211]), W[333], &C[1212]), W[427], &C[1213]), 0))))), N((0.27f * num(S_884))), N((float)(0)), N((float)(0)), N(TAU_871) }));
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr); } }
if (tru(get(s_1910, W[753], &C[1214]))) { { int i_1963 = 0; (void)i_1963; for (; ((i_1963 < 5)); i_1963++) { float v_1964 = (0.02f + ((float)(i_1963) * 0.19f)); (void)v_1964;
V p_1965 = js_arr(nullptr, 0); (void)p_1965;
{ int k_1966 = (-5); (void)k_1966; for (; ((k_1966 <= 5)); k_1966++) { float a_1967 = ((((float)(k_1966) / (float)(5)) * PI_870) / (float)(2)); (void)a_1967;
V F_1968 = get(get(E[0], W[722], &C[1215]), W[333], &C[1216]); (void)F_1968;
float y_1969 = atan2f(num(idx(get(F_1968, W[586], &C[1217]), 0)), num(idx(get(F_1968, W[586], &C[1218]), 2))); (void)y_1969;
(void)js_mcall(p_1965, W[431], M_push, 1, Vs({ js_call(on1_1917, 2, Vs({ N(v_1964), N((a_1967 - y_1969)) })) })); } }
(void)b134(p_1965, N((0.13f * num(S_884))), z_1913, UNDEF); } } }
if (tru(get(s_1910, W[754], &C[1219]))) { (void)b269(E[0], N((num(get(s_1910, W[760], &C[1220])) - 0.02f)), js_add(get(s_1910, W[760], &C[1221]), 0.06f), num(more_1914), b130(c_1912, N(0.22f)), 0.2f); }
if (tru(get(s_1910, W[761], &C[1222]))) { (void)b269(E[0], N(0.13f), N(0.2f), num(js_add(more_1914, 0.02f)), DARK_873, 0.1f);
if (tru(front_1916)) { { V l_2515 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2515.t != T_OBJ || l_2515.o->kind != K_ARR) js_bad("for of"); else for (int i_2516 = 0; i_2516 < l_2515.o->n; i_2516++) { V m_1970 = l_2515.o->v[i_2516]; (void)m_1970; { (void)b134(js_arr(Vs({ js_call(on1_1917, 3, Vs({ N(0.16f), N((num(m_1970) * 0.06f)), N(0.04f) })), js_call(on1_1917, 3, Vs({ N((-0.12f)), N((num(m_1970) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_884))), DARK_873, UNDEF); } } } } }
if (tru(get(s_1910, W[766], &C[1223]))) { (void)b269(E[0], N(0.3f), N(0.35f), num(more_1914), b130(c_1912, N(0.22f)), 0.1f); }
if (tru(get(s_1910, W[747], &C[1224]))) { (void)b269(E[0], N((-0.06f)), N(0.3f), num(js_add(more_1914, 0.03f)), c_1912, 0.2f);
{ V l_2518 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2518.t != T_OBJ || l_2518.o->kind != K_ARR) js_bad("for of"); else for (int i_2519 = 0; i_2519 < l_2518.o->n; i_2519++) { V m_1971 = l_2518.o->v[i_2519]; (void)m_1971; { { V l_2521 = js_arr(Vs({ N((float)(0)), N(PI_870) }), 2); if (l_2521.t != T_OBJ || l_2521.o->kind != K_ARR) js_bad("for of"); else for (int i_2522 = 0; i_2522 < l_2521.o->n; i_2522++) { V z0_1972 = l_2521.o->v[i_2522]; (void)z0_1972; { V a_1973 = js_add(z0_1972, (num((tru(z0_1972) ? N((-num(m_1971))) : m_1971)) * 0.55f)); (void)a_1973;
V p_1974 = js_mcall(E[0], W[223], M_none, 3, Vs({ N(0.72f), a_1973, js_add(more_1914, 0.02f) })); (void)p_1974;
if (((num(idx(js_call(sub_863, 2, Vs({ p_1974, js_mcall(E[0], W[723], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b134(js_arr(Vs({ b133(p_1974), b133(js_mcall(E[0], W[223], M_none, 3, Vs({ N(1.02f), a_1973, N(0.04f) }))) }), 2), N((0.16f * num(S_884))), c_1912, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[722], &C[1225]), W[333], &C[1226]), W[586], &C[1227]), 2)) > 0.06f))) { (void)b135(js_arr(Vs({ js_call(on1_1917, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_1917, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_1917, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_1917, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_1912, N((0.08f * num(S_884))));
{ V l_2524 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2524.t != T_OBJ || l_2524.o->kind != K_ARR) js_bad("for of"); else for (int i_2525 = 0; i_2525 < l_2524.o->n; i_2525++) { V m_1975 = l_2524.o->v[i_2525]; (void)m_1975; { V p_1976 = js_call(on1_1917, 2, Vs({ N(0.72f), N((num(m_1975) * 0.55f)) })); (void)p_1976;
(void)b136(idx(p_1976, 0), idx(p_1976, 1), N((0.065f * num(S_884))), z_1913); } } } } }
return UNDEF;
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:316 */
static V b288(V B_1901, V L_1902, V T_1903) {
V D_1904 = get(B_1901, W[564], &C[1129]); (void)D_1904;
V skin_1905 = idx(get(get(P_859, W[402], &C[1130]), W[223], &C[1131]), get(get(get(B_1901, W[563], &C[1132]), W[73], &C[1133]), W[71], &C[1134])); (void)skin_1905;
V q_1906 = get(B_1901, W[560], &C[1135]); (void)q_1906;
if ((((eq(get(B_1901, W[757], &C[1136]), S(W[104]))) || (eq(get(B_1901, W[757], &C[1137]), S(W[109])))) || (tru(get(B_1901, W[577], &C[1138])) && (tru(get(get(B_1901, W[577], &C[1139]), W[104], &C[1140])) || tru(get(get(B_1901, W[577], &C[1141]), W[109], &C[1142])))))) { (void)b269(T_1903, N((float)(0)), N(0.95f), (-0.03f), S(W[685]), 0.16f); }
(void)js_call(L_1902, 2, Vs({ S(W[109]), js_fn(w289, Vs({ T_1903 }), 1) }));
(void)({ auto a_2463 = js_arr(Vs({ b133(js_mcall(T_1903, W[723], M_none, 1, Vs({ N(0.98f) }))), b133(idx(q_1906, get(I_861, W[611], &C[1150]))) }), 2); auto a_2464 = N(((0.5f * num(get(D_1904, W[559], &C[1151]))) * num(S_884))); auto a_2465 = b130(skin_1905, N(0.12f)); auto a_2466 = UNDEF; b134(a_2463, a_2464, a_2465, a_2466); });
(void)js_call(L_1902, 2, Vs({ S(W[104]), js_fn(w290, Vs({ T_1903, q_1906, skin_1905, D_1904 }), 4) }));
return UNDEF;
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b297(V s_1985, V p_1986) {
return js_add(s_1985, idx(p_1986, 1));
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b298(V s_1987, V p_1988) {
return js_add(s_1987, idx(p_1988, 1));
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:345 */
static V b296(V B_1977) {
V h_1978 = get(B_1977, W[571], &C[1228]); (void)h_1978;
if (((!tru(h_1978) || !tru(get(h_1978, W[445], &C[1229]))) || !tru(get(h_1978, W[597], &C[1230])))) { return UNDEF; }
V c_1979 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1977, W[563], &C[1231]), get(h_1978, W[405], &C[1232]) })); (void)c_1979;
V top_1980 = js_mcall(get(h_1978, W[597], &C[1233]), W[81], M_map, 1, Vs({ at_887 })); (void)top_1980;
V bot_1981 = js_mcall(get(h_1978, W[445], &C[1234]), W[81], M_map, 1, Vs({ at_887 })); (void)bot_1981;
(void)b135(b266(js_mcall(top_1980, W[496], M_concat, 1, Vs({ bot_1981 }))), c_1979, N((0.14f * num(S_884))));
float inside_1982 = ((num(js_mcall(get(h_1978, W[445], &C[1235]), W[719], M_reduce, 2, Vs({ js_fn(w297, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_1978, W[597], &C[1236]), W[719], M_reduce, 2, Vs({ js_fn(w298, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_1982;
V low_1983 = b266(bot_1981); (void)low_1983;
(void)b135(low_1983, b130(c_1979, N((((inside_1982 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_884))));
V kind_1984 = ((eq(get(h_1978, W[405], &C[1237]), S(W[109]))) ? js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_1977, W[563], &C[1238]), S(W[109]) })) : S(W[167])); (void)kind_1984;
if (((eq(kind_1984, S(W[373]))) || (eq(kind_1984, S(W[374]))))) { V col_1989 = ({ auto t_2527 = js_mcall(P_859, W[30], M_trim, 2, Vs({ get(B_1977, W[563], &C[1239]), S(W[109]) })); tru(t_2527) ? t_2527 : b130(c_1979, N(0.24f)); }); (void)col_1989;
{ int i_1990 = 0; (void)i_1990; for (; ((i_1990 < 8)); i_1990++) { if ((((num(idx(idx(get(h_1978, W[445], &C[1240]), i_1990), 2)) - num(idx(idx(get(B_1977, W[560], &C[1241]), get(I_861, W[609], &C[1242])), 2))) > (-0.1f)))) { (void)b134(js_arr(Vs({ idx(top_1980, i_1990), idx(bot_1981, i_1990) }), 2), N((((eq(kind_1984, S(W[373]))) ? 0.08f : 0.05f) * num(S_884))), col_1989, UNDEF); } } } }
return UNDEF;
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:347 */
static bool b301(V s_1997) {
return (eq(get(s_1997, W[668], &C[1244]), S(W[678])));
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:347 */
static V b300(V B_1993) {
V l_1994 = js_mcall(get(B_1993, W[570], &C[1243]), W[80], M_filter, 1, Vs({ js_fn(w301, nullptr, 0) })); (void)l_1994;
if (!tru(js_len(l_1994))) { return UNDEF; }
V c_1995 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1993, W[563], &C[1245]), S(W[107]) })); (void)c_1995;
V n_1996 = get(idx(l_1994, 0), W[423], &C[1246]); (void)n_1996;
{ int i_1998 = 0; (void)i_1998; for (; (((float)(i_1998) < (js_len(l_1994) - (float)(1)))); i_1998++) { V a_1999 = js_mcall(get(idx(l_1994, i_1998), W[445], &C[1247]), W[81], M_map, 1, Vs({ at_887 })); (void)a_1999;
V b_2000 = js_mcall(get(idx(l_1994, (i_1998 + 1)), W[445], &C[1248]), W[81], M_map, 1, Vs({ at_887 })); (void)b_2000;
{ int k_2001 = 0; (void)k_2001; for (; (((float)(k_2001) < num(n_1996))); k_2001++) { (void)b135(js_arr(Vs({ idx(a_1999, k_2001), idx(b_2000, k_2001), idx(b_2000, (k_2001 + 1)), idx(a_1999, (k_2001 + 1)) }), 4), (tru((i_1998 % 2)) ? b130(c_1995, N(0.07f)) : c_1995), N((0.06f * num(S_884)))); } } } }
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:346 */
static V b299(V b_1991, V i_1992) {
return idx(get(b_1991, W[560], &C[1252]), i_1992);
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:351 */
static V b304(V *E, V v_2016) {
return js_mcall(E[0], W[223], M_none, 3, Vs({ v_2016, N((float)(0)), E[1] }));
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:351 */
static V b305(V *E, V v_2017, V fn_2018) {
if (((num(idx(get(E[0], W[586], &C[1264]), 2)) < 0.05f))) { return UNDEF; }
V o_2019 = b133(js_call(E[1], 1, Vs({ v_2017 }))); (void)o_2019;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(o_2019, 0), idx(o_2019, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[584], &C[1265]), 0)), num(idx(get(E[0], W[584], &C[1266]), 1)))) }));
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N(((num(S_884) * num(E[2])) * num(js_call(cl_869, 3, Vs({ idx(get(E[0], W[427], &C[1267]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_884) * num(E[2]))) }));
(void)js_call(fn_2018, 0, nullptr);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:352 */
static V b306(V *E) {
{ V l_2531 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2531.t != T_OBJ || l_2531.o->kind != K_ARR) js_bad("for of"); else for (int i_2532 = 0; i_2532 < l_2531.o->n; i_2532++) { V m_2020 = l_2531.o->v[i_2532]; (void)m_2020; { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((num(m_2020) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N((num(m_2020) * 0.3f)), N((-0.28f)), N((num(m_2020) * 0.56f)), N((-0.36f)), N((num(m_2020) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((num(m_2020) * 0.5f)), N(0.02f), N((num(m_2020) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N((num(m_2020) * 0.56f)), N(0.38f), N((num(m_2020) * 0.3f)), N(0.28f), N((num(m_2020) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], E[0], &C[1268]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); } } }
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[712], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_883, W[649], b130(E[0], N(0.3f)), &C[1269]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306(E)); }
/* a function, avatar-draw.js:353 */
static V b307(V *E) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], E[0], &C[1270]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], b130(E[0], N(0.25f)), &C[1271]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307(E)); }
/* loop, avatar-draw.js:354 */
static V b308(V *E, V v0_2021, V v1_2022, float n_2023, float w_2024, V col_2025) {
V o_2026 = js_arr(nullptr, 0); (void)o_2026;
{ int i_2027 = 0; (void)i_2027; for (; (((float)(i_2027) <= n_2023)); i_2027++) { V a_2028 = js_call(mix_868, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2027) / n_2023)) })); (void)a_2028;
V v_2029 = js_call(mix_868, 3, Vs({ v0_2021, v1_2022, N(cosf(((num(a_2028) * PI_870) / (float)(3)))) })); (void)v_2029;
V q_2030 = js_mcall(E[0], W[223], M_none, 3, Vs({ v_2029, N((num(a_2028) * 0.8f)), E[1] })); (void)q_2030;
if (((num(idx(js_call(sub_863, 2, Vs({ q_2030, js_mcall(E[0], W[723], M_none, 1, Vs({ v_2029 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_2026, W[431], M_push, 1, Vs({ b133(q_2030) })); } } }
(void)b134(o_2026, N((w_2024 * num(S_884))), col_2025, UNDEF);
return UNDEF;
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:355 */
static V b309(V *E) {
(void)b136(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[352]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[352]))) ? S(W[710]) : E[1]));
if ((eq(E[0], S(W[352])))) { (void)b190(0.14f, 0.45f);
set(g_883, W[649], S(W[767]), &C[1272]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr); }
return UNDEF;
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309(E)); }
/* a function, avatar-draw.js:357 */
static V b310(V *E, V q_2038, float i_2039) {
if (((eq(get(q_2038, W[405], &C[1274]), S(W[107]))) && ((num(idx(get(get(get(E[0], W[722], &C[1275]), W[333], &C[1276]), W[586], &C[1277]), 2)) > (-0.2f))))) { (void)b173(q_2038, b130(E[1], N((tru(fmodf(i_2039, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:358 */
static V b311(V *E) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], E[0], &C[1280]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
{ V l_2534 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_2534.t != T_OBJ || l_2534.o->kind != K_ARR) js_bad("for of"); else for (int i_2535 = 0; i_2535 < l_2534.o->n; i_2535++) { V t_2536 = l_2534.o->v[i_2535]; V x_2040 = idx(t_2536, 0); (void)x_2040; V y_2041 = idx(t_2536, 1); (void)y_2041; { (void)b136(x_2040, y_2041, N(0.05f), b131(E[0])); } } }
return UNDEF;
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E)); }
/* a function, avatar-draw.js:349 */
static V b303(V *E, V b_2005) {
if ((eq(js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_2005, W[563], &C[1249]), S(W[107]) })), S(W[354])))) { if (tru(get(E[0], W[474], &C[1250]))) { V c_2014 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_2005, W[563], &C[1251]), S(W[107]) })); (void)c_2014;
V l_2015 = js_mcall(js_arr(Vs({ b299(b_2005, get(I_861, W[612], &C[1253])), js_mcall(E[0], W[723], M_none, 1, Vs({ N(0.94f) })), b299(b_2005, get(I_861, W[613], &C[1254])) }), 3), W[81], M_map, 1, Vs({ at_887 })); (void)l_2015;
(void)b134(b139(({ V t_2528 = js_arr(nullptr, 0); js_push_all(t_2528, idx(l_2015, 0)); js_push(t_2528, N((float)(0))); t_2528; }), js_arr(Vs({ idx(idx(l_2015, 1), 0), js_add(idx(idx(l_2015, 1), 1), (0.12f * num(S_884))), N((float)(0)) }), 3), ({ V t_2529 = js_arr(nullptr, 0); js_push_all(t_2529, idx(l_2015, 2)); js_push(t_2529, N((float)(0))); t_2529; }), (float)(8), 0.4f), N((0.16f * num(S_884))), c_2014, UNDEF);
(void)b136(idx(idx(l_2015, 1), 0), js_add(idx(idx(l_2015, 1), 1), (0.06f * num(S_884))), N((0.12f * num(S_884))), S(W[710])); }
return UNDEF; }
V kind_2006 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_2005, W[563], &C[1255]), S(W[107]) })); (void)kind_2006;
V c_2007 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(b_2005, W[563], &C[1256]), S(W[107]) })); (void)c_2007;
V s_2008 = b169(num(get(get(get(b_2005, W[563], &C[1257]), W[107], &C[1258]), W[23], &C[1259]))); (void)s_2008;
V F_2009 = get(get(E[0], W[722], &C[1260]), W[333], &C[1261]); (void)F_2009;
if ((eq(kind_2006, S(W[96])))) { return UNDEF; }
V fat_2010 = js_add(({ auto t_2530 = get(idx(SHIRT_938, js_mcall(P_859, W[22], M_none, 2, Vs({ get(b_2005, W[563], &C[1262]), S(W[104]) }))), W[687], &C[1263]); tru(t_2530) ? t_2530 : N((float)(0)); }), 0.06f); (void)fat_2010;
V p_2011 = js_fn(w304, Vs({ E[0], fat_2010 }), 2); (void)p_2011;
V flat_2012 = js_fn(w305, Vs({ F_2009, p_2011, s_2008 }), 3); (void)flat_2012;
if ((eq(kind_2006, S(W[108])))) { (void)js_call(flat_2012, 2, Vs({ N(0.93f), js_fn(w306, Vs({ c_2007 }), 1) })); }
if ((eq(kind_2006, S(W[349])))) { (void)js_call(flat_2012, 2, Vs({ N(0.93f), js_fn(w307, Vs({ c_2007 }), 1) })); }
V loop_2013 = js_fn(w308, Vs({ E[0], fat_2010 }), 2); (void)loop_2013;
if (((eq(kind_2006, S(W[351]))) || (eq(kind_2006, S(W[352]))))) { (void)js_call(loop_2013, 5, Vs({ N(1.04f), N(((eq(kind_2006, S(W[352]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_2006, S(W[352]))) ? 0.1f : 0.06f)), ((eq(kind_2006, S(W[352]))) ? c_2007 : S(W[710])) }));
(void)js_call(flat_2012, 2, Vs({ N(((eq(kind_2006, S(W[352]))) ? 0.48f : 0.74f)), js_fn(w309, Vs({ kind_2006, c_2007 }), 2) })); }
if (((eq(kind_2006, S(W[326]))) || (eq(kind_2006, S(W[355]))))) { { int i_2031 = 0; (void)i_2031; for (; ((i_2031 < 13)); i_2031++) { V a_2032 = js_call(mix_868, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_2031) / (float)(12))) })); (void)a_2032;
V q_2033 = js_mcall(E[0], W[223], M_none, 3, Vs({ js_call(mix_868, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_2032) / 1.7f) * PI_870) / (float)(2))), 0.8f)) })), N((num(a_2032) * 0.75f)), fat_2010 })); (void)q_2033;
V o_2034 = b133(q_2033); (void)o_2034;
if (((num(idx(js_call(sub_863, 2, Vs({ q_2033, js_mcall(E[0], W[723], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_2006, S(W[355])))) { (void)b136(idx(o_2034, 0), idx(o_2034, 1), N(((0.085f * num(s_2008)) * num(S_884))), c_2007); } else { float k_2035 = ((0.13f * num(s_2008)) * num(S_884)); (void)k_2035;
{ int j_2036 = 0; (void)j_2036; for (; ((j_2036 < 5)); j_2036++) { (void)b136(js_add(idx(o_2034, 0), ((cosf(((float)(j_2036) * 1.257f)) * k_2035) * 0.75f)), js_add(idx(o_2034, 1), ((sinf(((float)(j_2036) * 1.257f)) * k_2035) * 0.75f)), N((k_2035 * 0.6f)), (tru((i_2031 % 2)) ? c_2007 : b127(c_2007, PALE_875, N(0.5f)))); } }
(void)b136(idx(o_2034, 0), idx(o_2034, 1), N((k_2035 * 0.5f)), S(W[218])); } } } }
if ((eq(kind_2006, S(W[350])))) { (void)js_mcall(get(b_2005, W[570], &C[1273]), W[721], M_forEach, 1, Vs({ js_fn(w310, Vs({ E[0], c_2007 }), 2) }));
V y_2037 = b133(js_mcall(E[0], W[723], M_none, 1, Vs({ N(1.f) }))); (void)y_2037;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(y_2037, 0), idx(y_2037, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_2009, W[584], &C[1278]), 0)), num(idx(get(F_2009, W[584], &C[1279]), 1)))) }));
(void)b137(N((float)(0)), N(((-0.06f) * num(S_884))), N(((0.6f * powr(num(s_2008), 0.5f)) * num(S_884))), N(((0.27f * powr(num(s_2008), 0.5f)) * num(S_884))), N((float)(0)), c_2007);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr); }
if ((eq(kind_2006, S(W[353])))) { (void)js_call(flat_2012, 2, Vs({ N(0.94f), js_fn(w311, Vs({ c_2007 }), 1) })); }
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:348 */
static V b302(V B_2002, V L_2003, V T_2004) {
(void)js_call(L_2003, 2, Vs({ S(W[107]), js_fn(w303, Vs({ T_2004 }), 1) }));
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:363 */
static V b313(V *E, float k_2056) {
return b133(js_call(add_862, 3, Vs({ E[0], E[1], N((k_2056 * num(E[2]))) })));
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:363 */
static V b314(V *E, V k_2057, V fn_2058) {
V o_2059 = js_call(E[0], 1, Vs({ k_2057 })); (void)o_2059;
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(o_2059, 0), idx(o_2059, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_883, W[662], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_2058, 0, nullptr);
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static bool b315(V v_2064) {
return (eq(get(v_2064, W[405], &C[1292]), S(W[116])));
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:365 */
static V b316(V *E) {
(void)b190(0.34f, 0.45f);
set(g_883, W[649], E[0], &C[1296]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316(E)); }
/* a function, avatar-draw.js:366 */
static V b317(V *E) {
{ int i_2067 = 0; (void)i_2067; for (; ((i_2067 < 6)); i_2067++) { (void)b136(N((cosf(((float)(i_2067) * 1.047f)) * 0.22f)), N((sinf(((float)(i_2067) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b136(N((float)(0)), N((float)(0)), N(0.15f), S(W[218]));
return UNDEF;
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317(E)); }
/* a function, avatar-draw.js:366 */
static V b318(V *E) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], S(W[768]), &C[1297]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)b136(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b136(N((float)(0)), N((-0.72f)), N(0.2f), b127(E[0], PALE_875, N(0.55f)));
return UNDEF;
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318(E)); }
/* a function, avatar-draw.js:367 */
static V b319(V *E) {
float w_2068 = (sinf((num(({ auto t_2537 = get(E[0], W[72], &C[1298]); tru(t_2537) ? t_2537 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_2068;
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_2068)), N(0.7f), N((0.16f - w_2068)), N(1.1f), N(w_2068) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_2068)) }));
(void)js_mcall(g_883, W[703], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_2068)), N(0.4f), N((0.52f + w_2068)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], E[1], &C[1299]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
return UNDEF;
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319(E)); }
/* a function, avatar-draw.js:368 */
static V b320(V *E) {
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[651], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_870), N(TAU_871) }));
{ int i_2069 = 0; (void)i_2069; for (; ((i_2069 < 4)); i_2069++) { (void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_2069) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_2069) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], E[0], &C[1300]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
{ V l_2538 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_2538.t != T_OBJ || l_2538.o->kind != K_ARR) js_bad("for of"); else for (int i_2539 = 0; i_2539 < l_2538.o->n; i_2539++) { V x_2070 = l_2538.o->v[i_2539]; (void)x_2070; { (void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_883, W[702], M_quadraticCurveTo, 4, Vs({ N((num(x_2070) * 1.9f)), N((-0.3f)), N((num(x_2070) * (float)(2))), N(0.52f) }));
set(g_883, W[646], val(0.04f), &C[1301]);
set(g_883, W[647], b130(E[0], N(0.25f)), &C[1302]);
(void)js_mcall(g_883, W[648], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320(E)); }
/* hold, avatar-draw.js:362 */
static V b312(V B_2042) {
V kind_2043 = js_mcall(P_859, W[22], M_none, 2, Vs({ get(B_2042, W[563], &C[1281]), S(W[116]) })); (void)kind_2043;
if ((eq(kind_2043, S(W[96])))) { return UNDEF; }
V c_2044 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_2042, W[563], &C[1282]), S(W[116]) })); (void)c_2044;
float s_2045 = (1.25f * num(b169(num(get(get(get(B_2042, W[563], &C[1283]), W[116], &C[1284]), W[23], &C[1285]))))); (void)s_2045;
V q_2046 = get(B_2042, W[560], &C[1286]); (void)q_2046;
V F_2047 = get(js_mcall(B_2042, W[608], M_none, 0, nullptr), W[333], &C[1287]); (void)F_2047;
V h_2048 = idx(q_2046, get(I_861, W[617], &C[1288])); (void)h_2048;
V e_2049 = js_call(unit_865, 1, Vs({ js_call(sub_863, 2, Vs({ h_2048, idx(q_2046, get(I_861, W[615], &C[1289])) })) })); (void)e_2049;
V up_2050 = js_call(unit_865, 1, Vs({ js_call(add_862, 3, Vs({ js_call(add_862, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2047, W[584], &C[1290]), N(0.9f) })), e_2049, N(0.35f) })) })); (void)up_2050;
V P1_2051 = js_fn(w313, Vs({ h_2048, up_2050, val(s_2045) }), 3); (void)P1_2051;
V a_2052 = js_call(P1_2051, 1, Vs({ N((float)(0)) })); (void)a_2052;
float z_2053 = atan2f((num(idx(js_call(P1_2051, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_2052, 0))), (num(idx(a_2052, 1)) - num(idx(js_call(P1_2051, 1, Vs({ N((float)(1)) })), 1)))); (void)z_2053;
float K_2054 = (num(S_884) * s_2045); (void)K_2054;
V turned_2055 = js_fn(w314, Vs({ P1_2051, val(z_2053), val(K_2054) }), 3); (void)turned_2055;
if ((eq(kind_2043, S(W[389])))) { V t_2060 = js_mcall(get(B_2042, W[570], &C[1291]), W[74], M_find, 1, Vs({ js_fn(w315, nullptr, 0) })); (void)t_2060;
if ((!tru(t_2060) || !tru(get(t_2060, W[445], &C[1293])))) { return UNDEF; }
V p_2061 = js_mcall(get(t_2060, W[445], &C[1294]), W[81], M_map, 1, Vs({ at_887 })); (void)p_2061;
V o_2062 = idx(p_2061, (js_len(p_2061) - (float)(1))); (void)o_2062;
V d_2063 = idx(p_2061, (js_len(p_2061) - (float)(2))); (void)d_2063;
(void)b134(p_2061, N((0.045f * num(S_884))), DARK_873, UNDEF);
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ idx(o_2062, 0), idx(o_2062, 1) }));
(void)js_mcall(g_883, W[661], M_rotate, 1, Vs({ N(atan2f((num(idx(o_2062, 0)) - num(idx(d_2063, 0))), (num(idx(d_2063, 1)) - num(idx(o_2062, 1))))) }));
(void)b137(N((float)(0)), N(((-0.75f) * K_2054)), N((0.68f * K_2054)), N((0.82f * K_2054)), N((float)(0)), c_2044);
(void)js_mcall(g_883, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_883, W[643], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_2054)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N(((-0.12f) * K_2054)), N((0.12f * K_2054)) }));
(void)js_mcall(g_883, W[644], M_lineTo, 2, Vs({ N((0.12f * K_2054)), N((0.12f * K_2054)) }));
(void)js_mcall(g_883, W[645], M_closePath, 0, nullptr);
set(g_883, W[649], c_2044, &C[1295]);
(void)js_mcall(g_883, W[650], M_fill, 0, nullptr);
(void)b137(N(((-0.26f) * K_2054)), N(((-1.02f) * K_2054)), N((0.11f * K_2054)), N((0.2f * K_2054)), N(0.5f), b127(c_2044, PALE_875, N(0.6f)));
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_2043, S(W[390])))) { (void)b134(js_arr(Vs({ js_call(P1_2051, 1, Vs({ N((-0.15f)) })), js_call(P1_2051, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_2054)), DARK_873, UNDEF);
V o_2065 = js_call(P1_2051, 1, Vs({ N(0.8f) })); (void)o_2065;
(void)b136(idx(o_2065, 0), idx(o_2065, 1), N((0.23f * K_2054)), c_2044); }
if ((eq(kind_2043, S(W[393])))) { (void)b134(js_arr(Vs({ js_call(P1_2051, 1, Vs({ N((-0.2f)) })), js_call(P1_2051, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_2054)), DARK_873, UNDEF);
(void)js_call(turned_2055, 2, Vs({ N(1.15f), js_fn(w316, Vs({ c_2044 }), 1) })); }
if ((eq(kind_2043, S(W[392])))) { V o_2066 = js_call(P1_2051, 1, Vs({ N(0.5f) })); (void)o_2066;
(void)b136(idx(o_2066, 0), idx(o_2066, 1), N((0.38f * K_2054)), c_2044);
(void)b136(N((num(idx(o_2066, 0)) - (0.12f * K_2054))), N((num(idx(o_2066, 1)) - (0.13f * K_2054))), N((0.09f * K_2054)), b127(c_2044, PALE_875, N(0.6f))); }
if ((eq(kind_2043, S(W[391])))) { (void)b134(js_arr(Vs({ js_call(P1_2051, 1, Vs({ N((-0.35f)) })), js_call(P1_2051, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_2054)), S(W[216]), UNDEF);
(void)js_call(turned_2055, 2, Vs({ N(0.9f), js_fn(w317, Vs({ c_2044 }), 1) })); }
if ((eq(kind_2043, S(W[396])))) { (void)js_call(turned_2055, 2, Vs({ N(0.42f), js_fn(w318, Vs({ c_2044 }), 1) })); }
if ((eq(kind_2043, S(W[394])))) { (void)b134(js_arr(Vs({ js_call(P1_2051, 1, Vs({ N((-0.3f)) })), js_call(P1_2051, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_2054)), DARK_873, UNDEF);
(void)js_call(turned_2055, 2, Vs({ N(1.68f), js_fn(w319, Vs({ B_2042, c_2044 }), 2) })); }
if ((eq(kind_2043, S(W[395])))) { (void)b134(js_arr(Vs({ js_call(P1_2051, 1, Vs({ N((-0.25f)) })), js_call(P1_2051, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_2054)), DARK_873, UNDEF);
(void)js_call(turned_2055, 2, Vs({ N(1.75f), js_fn(w320, Vs({ c_2044 }), 1) })); }
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:375 */
static V b322(V *E, V part_2094, V fn_2095) {
if ((tru(get(E[0], W[577], &C[1319])) && tru(idx(get(E[0], W[577], &C[1320]), part_2094)))) { return UNDEF; }
if ((!tru(E[1]) || (!eq(get(E[2], W[405], &C[1321]), part_2094)))) { return js_call(fn_2095, 1, Vs({ E[0] })); }
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ get(E[2], W[772], &C[1322]), N((float)(0)) }));
(void)js_call(fn_2095, 1, Vs({ E[0] }));
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
(void)js_mcall(g_883, W[660], M_translate, 2, Vs({ N((num(get(E[2], W[772], &C[1323])) - (sgn(num(({ auto t_2543 = get(E[2], W[772], &C[1324]); tru(t_2543) ? t_2543 : N((float)(1)); }))) * num(get(E[2], W[594], &C[1325]))))), N((float)(0)) }));
(void)js_call(fn_2095, 1, Vs({ get(E[2], W[771], &C[1326]) }));
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:376 */
static bool b323(V *E, V m_2096) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_861, W[616], &C[1333]), m_2096)), 2), idx(idx(E[0], js_add(get(I_861, W[614], &C[1334]), m_2096)), 2))) / (float)(2)) > (num(js_call(mix_868, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:376 */
static bool b324(V *E, V m_2097) {
return ((num(idx(idx(E[0], js_add(get(I_861, W[616], &C[1335]), m_2097)), 2)) > num(js_add(idx(idx(E[0], get(I_861, W[611], &C[1336])), 2), (0.35f * num(get(get(E[1], W[564], &C[1337]), W[237], &C[1338])))))));
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:376 */
static bool b325(V *E, V m_2098) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_861, W[620], &C[1339]), m_2098)), 2), idx(idx(E[0], js_add(get(I_861, W[622], &C[1340]), m_2098)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b188(V *E, V s_1327, float i_1328) {
if (((eq(get(s_1327, W[405], &C[1352]), S(W[85]))) && (eq(B((!!tru(get(s_1327, W[474], &C[1353])))), E[0])))) { (void)b173(s_1327, (((eq(get(s_1327, W[668], &C[1354]), S(W[676]))) && tru(fmodf(i_1328, (float)(2)))) ? b130(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b187(V B_1324, V front_1325) {
V c_1326 = js_mcall(P_859, W[29], M_none, 2, Vs({ get(B_1324, W[563], &C[1350]), S(W[85]) })); (void)c_1326;
(void)js_mcall(get(B_1324, W[570], &C[1351]), W[721], M_forEach, 1, Vs({ js_fn(w188, Vs({ front_1325, c_1326 }), 2) }));
return UNDEF;
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b327(V b_2101) {
(void)b187(b_2101, B(false));
return UNDEF;
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:378 */
static V b326(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w327, nullptr, 0) }));
return UNDEF;
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326(E)); }
/* a function, avatar-draw.js:378 */
static V b330(V *E, V s_2103) {
if ((eq(get(s_2103, W[405], &C[1356]), S(W[99])))) { (void)b173(s_2103, js_mcall(P_859, W[29], M_none, 2, Vs({ get(E[0], W[563], &C[1357]), S(W[99]) }))); }
return UNDEF;
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b329(V b_2102) {
return js_mcall(get(b_2102, W[570], &C[1355]), W[721], M_forEach, 1, Vs({ js_fn(w330, Vs({ b_2102 }), 1) }));
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:378 */
static V b328(V *E) {
return js_call(E[0], 2, Vs({ S(W[99]), js_fn(w329, nullptr, 0) }));
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E)); }
/* a function, avatar-draw.js:380 */
static V b332(V *E, V b_2105) {
return b233(b_2105, E[0], B(true));
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b333(V *E, V b_2106) {
return b178(b_2106, E[0], B(true));
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b334(V *E, V b_2107) {
return b227(b_2107, E[0], B(true));
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b335(V *E, V b_2109) {
return b207(b_2109, E[0], num(E[1]), B(false));
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b336(V *E, V b_2112) {
return b178(b_2112, E[0], B(false));
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b337(V *E, V b_2114) {
return b207(b_2114, E[0], num(E[1]), B(true));
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b338(V *E, V b_2115) {
return b208(b_2115, E[0]);
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b339(V b_2116) {
return b187(b_2116, B(true));
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b340(V b_2117) {

return UNDEF;
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b341(V *E, V b_2118) {
return b227(b_2118, E[0], B(false));
}
static V w341(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b341(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b342(V *E, V b_2119) {
return b233(b_2119, E[0], B(false));
}
static V w342(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b342(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:379 */
static V b331(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[103]), js_fn(w332, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w333, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[99]), js_fn(w334, Vs({ E[1] }), 1) }));
{ V l_2544 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2544.t != T_OBJ || l_2544.o->kind != K_ARR) js_bad("for of"); else for (int i_2545 = 0; i_2545 < l_2544.o->n; i_2545++) { V m_2108 = l_2544.o->v[i_2545]; (void)m_2108; { (void)js_call(E[0], 2, Vs({ S(W[97]), js_fn(w335, Vs({ E[1], m_2108 }), 2) })); } } }
V o_2104 = js_arr(nullptr, 0); (void)o_2104;
{ int i_2110 = 0; (void)i_2110; for (; ((i_2110 < 40)); i_2110++) { float a_2111 = (((float)(i_2110) / (float)(40)) * TAU_871); (void)a_2111;
(void)js_mcall(o_2104, W[431], M_push, 1, Vs({ js_mcall(E[1], W[655], M_none, 2, Vs({ N(cosf(a_2111)), N(sinf(a_2111)) })) })); } }
(void)b135(o_2104, idx(get(get(P_859, W[402], &C[1358]), W[223], &C[1359]), get(get(get(E[2], W[563], &C[1360]), W[73], &C[1361]), W[71], &C[1362])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[586], &C[1363]), 2)) > (-0.45f))))) { (void)b216(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w336, Vs({ E[1] }), 1) }));
{ V l_2547 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2547.t != T_OBJ || l_2547.o->kind != K_ARR) js_bad("for of"); else for (int i_2548 = 0; i_2548 < l_2547.o->n; i_2548++) { V m_2113 = l_2547.o->v[i_2548]; (void)m_2113; { (void)js_call(E[0], 2, Vs({ S(W[97]), js_fn(w337, Vs({ E[1], m_2113 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[98]), js_fn(w338, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[85]), js_fn(w339, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[103]), js_fn(w340, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[99]), js_fn(w341, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[103]), js_fn(w342, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E)); }
/* a function, avatar-draw.js:386 */
static V b343(V b_2122) {
if ((tru(get(b_2122, W[571], &C[1374])) && (eq(get(get(b_2122, W[571], &C[1375]), W[405], &C[1376]), S(W[104]))))) { (void)b296(b_2122); }
return UNDEF;
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:386 */
static V b344(V b_2123) {
if ((tru(get(b_2123, W[571], &C[1377])) && (eq(get(get(b_2123, W[571], &C[1378]), W[405], &C[1379]), S(W[109]))))) { (void)b296(b_2123); }
return UNDEF;
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:373 */
static V b321(V ctx_2071, V B_2072, V cam_2073, V slide_2074) {
g_883 = ctx_2071;
S_884 = get(cam_2073, W[769], &C[1303]);
ox_885 = get(cam_2073, W[420], &C[1304]);
oy_886 = get(cam_2073, W[430], &C[1305]);
(void)js_mcall(g_883, W[659], M_save, 0, nullptr);
set(g_883, W[730], ({ auto t_2541 = S(W[731]); set(g_883, W[770], t_2541, &C[1306]); t_2541; }), &C[1307]);
V q_2075 = get(B_2072, W[560], &C[1308]); (void)q_2075;
V two_2076 = ({ auto t_2542 = slide_2074; tru(t_2542) ? get(slide_2074, W[771], &C[1309]) : t_2542; }); (void)two_2076;
set(B_2072, W[237], b144(B_2072), &C[1310]);
if (tru(two_2076)) { set(get(slide_2074, W[771], &C[1312]), W[560], get(B_2072, W[560], &C[1311]), &C[1313]);
set(get(slide_2074, W[771], &C[1315]), W[237], get(B_2072, W[237], &C[1314]), &C[1316]); }
set(B_2072, W[757], (tru(two_2076) ? get(slide_2074, W[405], &C[1317]) : NUL_()), &C[1318]);
V L_2077 = js_fn(w322, Vs({ B_2072, two_2076, slide_2074 }), 3); (void)L_2077;
V H_2078 = get(B_2072, W[237], &C[1327]); (void)H_2078;
V T_2079 = b258(B_2072); (void)T_2079;
V F_2080 = get(T_2079, W[722], &C[1328]); (void)F_2080;
bool facing_2081 = (num(idx(get(get(F_2080, W[237], &C[1329]), W[586], &C[1330]), 2)) >= (-0.08f)); (void)facing_2081;
V chestZ_2082 = idx(idx(q_2075, get(I_861, W[610], &C[1331])), 2); (void)chestZ_2082;
V hipZ_2083 = idx(idx(q_2075, get(I_861, W[609], &C[1332])), 2); (void)hipZ_2083;
V front_2084 = js_fn(w323, Vs({ q_2075, chestZ_2082, hipZ_2083 }), 3); (void)front_2084;
V high_2085 = js_fn(w324, Vs({ q_2075, B_2072 }), 2); (void)high_2085;
V fore_2086 = js_fn(w325, Vs({ q_2075, hipZ_2083 }), 2); (void)fore_2086;
if ((!eq(get(cam_2073, W[773], &C[1341]), N((float)(0))))) { V x_2099 = js_add(ox_885, ((num(js_add(idx(idx(q_2075, get(I_861, W[609], &C[1342])), 0), (num(js_add(idx(idx(q_2075, get(I_861, W[622], &C[1343])), 0), idx(idx(q_2075, get(I_861, W[623], &C[1344])), 0))) / (float)(2)))) / (float)(2)) * num(S_884))); (void)x_2099;
V h_2100 = js_call(cl_869, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_2075, get(I_861, W[622], &C[1345])), 1)), num(idx(idx(q_2075, get(I_861, W[623], &C[1346])), 1))), num(idx(idx(q_2075, get(I_861, W[609], &C[1347])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2100;
set(g_883, W[774], val(0.16f), &C[1348]);
(void)b137(x_2099, js_add(oy_886, (0.06f * num(S_884))), N(((1.7f * num(h_2100)) * num(S_884))), N(((0.34f * num(h_2100)) * num(S_884))), N((float)(0)), DARK_873);
set(g_883, W[774], val(1), &C[1349]); }
V hangBack_2087 = js_fn(w326, Vs({ L_2077 }), 1); (void)hangBack_2087;
V wires_2088 = js_fn(w328, Vs({ L_2077 }), 1); (void)wires_2088;
V head_2089 = js_fn(w331, Vs({ L_2077, H_2078, B_2072, val(facing_2081) }), 4); (void)head_2089;
bool body0_2090 = (num(idx(get(get(F_2080, W[333], &C[1364]), W[586], &C[1365]), 2)) >= (float)(0)); (void)body0_2090;
if ((body0_2090)) { (void)js_call(L_2077, 2, Vs({ S(W[107]), cape_949 })); }
if ((facing_2081)) { (void)js_call(hangBack_2087, 0, nullptr); }
bool low_2091 = (num(idx(idx(q_2075, get(I_861, W[611], &C[1366])), 2)) < (num(chestZ_2082) - 0.5f)); (void)low_2091;
V order_2092 = (((num(js_add(idx(idx(q_2075, get(I_861, W[620], &C[1367])), 2), idx(idx(q_2075, get(I_861, W[622], &C[1368])), 2))) < num(js_add(idx(idx(q_2075, get(I_861, W[621], &C[1369])), 2), idx(idx(q_2075, get(I_861, W[623], &C[1370])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2092;
if ((low_2091)) { (void)js_call(head_2089, 0, nullptr); }
{ V l_2550 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2550.t != T_OBJ || l_2550.o->kind != K_ARR) js_bad("for of"); else for (int i_2551 = 0; i_2551 < l_2550.o->n; i_2551++) { V m_2120 = l_2550.o->v[i_2551]; (void)m_2120; { if (!tru(js_call(front_2084, 1, Vs({ m_2120 })))) { if (tru(m_2120)) { (void)js_call(L_2077, 2, Vs({ S(W[116]), hold_951 })); }
(void)b282(B_2072, m_2120, L_2077, B(true)); } } } }
V farLeg_2093 = (((fabsf(num(idx(get(get(F_2080, W[555], &C[1371]), W[427], &C[1372]), 0))) < 0.8f)) ? idx(order_2092, 0) : N((float)((-1)))); (void)farLeg_2093;
{ V l_2553 = order_2092; if (l_2553.t != T_OBJ || l_2553.o->kind != K_ARR) js_bad("for of"); else for (int i_2554 = 0; i_2554 < l_2553.o->n; i_2554++) { V m_2121 = l_2553.o->v[i_2554]; (void)m_2121; { if (!tru(js_call(fore_2086, 1, Vs({ m_2121 })))) { (void)b271(B_2072, m_2121, L_2077, B(eq(m_2121, farLeg_2093))); } } } }
if ((!eq(idx(idx(q_2075, get(I_861, W[609], &C[1373])), 1), UNDEF))) { (void)js_call(L_2077, 2, Vs({ S(W[104]), js_fn(w343, nullptr, 0) })); }
(void)js_call(L_2077, 2, Vs({ S(W[109]), js_fn(w344, nullptr, 0) }));
(void)b288(B_2072, L_2077, T_2079);
{ V l_2556 = order_2092; if (l_2556.t != T_OBJ || l_2556.o->kind != K_ARR) js_bad("for of"); else for (int i_2557 = 0; i_2557 < l_2556.o->n; i_2557++) { V m_2124 = l_2556.o->v[i_2557]; (void)m_2124; { if (tru(js_call(fore_2086, 1, Vs({ m_2124 })))) { (void)b271(B_2072, m_2124, L_2077, B(eq(m_2124, farLeg_2093))); } } } }
(void)b302(B_2072, L_2077, T_2079);
(void)js_call(wires_2088, 0, nullptr);
if (!(body0_2090)) { (void)js_call(L_2077, 2, Vs({ S(W[107]), cape_949 })); }
{ V l_2559 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2559.t != T_OBJ || l_2559.o->kind != K_ARR) js_bad("for of"); else for (int i_2560 = 0; i_2560 < l_2559.o->n; i_2560++) { V m_2125 = l_2559.o->v[i_2560]; (void)m_2125; { if ((tru(js_call(front_2084, 1, Vs({ m_2125 }))) && !tru(js_call(high_2085, 1, Vs({ m_2125 }))))) { if (tru(m_2125)) { (void)js_call(L_2077, 2, Vs({ S(W[116]), hold_951 })); }
(void)b282(B_2072, m_2125, L_2077, B(false)); } } } }
if (!(low_2091)) { (void)js_call(head_2089, 0, nullptr); }
if (!(facing_2081)) { (void)js_call(hangBack_2087, 0, nullptr); }
{ V l_2562 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2562.t != T_OBJ || l_2562.o->kind != K_ARR) js_bad("for of"); else for (int i_2563 = 0; i_2563 < l_2562.o->n; i_2563++) { V m_2126 = l_2562.o->v[i_2563]; (void)m_2126; { if ((tru(js_call(front_2084, 1, Vs({ m_2126 }))) && tru(js_call(high_2085, 1, Vs({ m_2126 }))))) { if (tru(m_2126)) { (void)js_call(L_2077, 2, Vs({ S(W[116]), hold_951 })); }
(void)b282(B_2072, m_2126, L_2077, B(false)); } } } }
(void)js_mcall(g_883, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:390 */
static V b345(V B_2127, V view_2128, float R_2129, float cx_2130, V cy_2131, float follow_2132) {
V D_2133 = get(B_2127, W[564], &C[1380]); (void)D_2133;
V q_2134 = get(B_2127, W[560], &C[1381]); (void)q_2134;
V all_2135 = js_mcall(Y_860, W[630], M_none, 1, Vs({ D_2133 })); (void)all_2135;
V t_2565 = view_2128; V what_2136 = idx(t_2565, 0); (void)what_2136; V r_2137 = idx(t_2565, 1); (void)r_2137;
V k_2138 = get(D_2133, W[237], &C[1382]); (void)k_2138;
V y_2139 = UNDEF; (void)y_2139;
V x_2140 = val(0); (void)x_2140;
V S0_2141 = UNDEF; (void)S0_2141;
V hd_2142 = (tru(q_2134) ? idx(q_2134, get(I_861, W[611], &C[1383])) : js_arr(Vs({ N((float)(0)), N((num(all_2135) - num(k_2138))), N((float)(0)) }), 3)); (void)hd_2142;
if ((eq(what_2136, S(W[231])))) { float h_2143 = (mx(6.4f, num(js_call(mix_868, 3, Vs({ N(7.4f), all_2135, N(0.62f) })))) + 0.5f); (void)h_2143;
S0_2141 = val(((((float)(2) * R_2129) * 0.8f) / h_2143));
return js_objlit(KT[226], Vs({ S0_2141, N((cx_2130 - (((num(idx(idx(q_2134, get(I_861, W[609], &C[1384])), 0)) * 0.35f) * follow_2132) * num(S0_2141)))), js_add(cy_2131, (R_2129 * 0.8f)) }), 3); }
if ((((eq(what_2136, S(W[237]))) || (eq(what_2136, S(W[85])))) || (eq(what_2136, S(W[103]))))) { S0_2141 = val(((R_2129 * 0.72f) / (num(r_2137) * num(k_2138))));
y_2139 = js_add(idx(hd_2142, 1), (((eq(what_2136, S(W[103]))) ? 0.55f : ((eq(what_2136, S(W[85]))) ? 0.18f : (float)(0))) * num(k_2138)));
x_2140 = idx(hd_2142, 0);
V z_2144 = idx(hd_2142, 2); (void)z_2144;
return js_objlit(KT[226], Vs({ S0_2141, N((cx_2130 - (num(x_2140) * num(S0_2141)))), js_add(cy_2131, ((num(y_2139) - (num(z_2144) * 0.16f)) * num(S0_2141))) }), 3); }
if ((eq(what_2136, S(W[117])))) { S0_2141 = val(((R_2129 * 0.7f) / num(r_2137)));
y_2139 = val((num(js_add(idx(idx(q_2134, get(I_861, W[616], &C[1385])), 1), idx(idx(q_2134, get(I_861, W[617], &C[1386])), 1))) / (float)(2)));
x_2140 = val((num(js_add(idx(idx(q_2134, get(I_861, W[616], &C[1387])), 0), idx(idx(q_2134, get(I_861, W[617], &C[1388])), 0))) / (float)(2)));
return js_objlit(KT[226], Vs({ S0_2141, N((cx_2130 - (num(x_2140) * num(S0_2141)))), js_add(cy_2131, ((num(y_2139) - (num(js_add(idx(idx(q_2134, get(I_861, W[616], &C[1389])), 2), idx(idx(q_2134, get(I_861, W[617], &C[1390])), 2))) * 0.08f)) * num(S0_2141))) }), 3); }
if ((eq(what_2136, S(W[333])))) { S0_2141 = val(((R_2129 * 0.64f) / num(r_2137)));
y_2139 = val((num(idx(idx(q_2134, get(I_861, W[610], &C[1391])), 1)) - 0.55f));
x_2140 = idx(idx(q_2134, get(I_861, W[610], &C[1392])), 0); }
if ((eq(what_2136, S(W[364])))) { S0_2141 = val(((R_2129 * 0.6f) / ((num(get(D_2133, W[551], &C[1393])) * 0.5f) + 0.55f)));
y_2139 = val(((num(idx(idx(q_2134, get(I_861, W[609], &C[1394])), 1)) * 0.5f) + 0.2f));
x_2140 = idx(idx(q_2134, get(I_861, W[609], &C[1395])), 0); }
if ((eq(what_2136, S(W[376])))) { S0_2141 = val(((R_2129 * 0.6f) / num(r_2137)));
y_2139 = val((mn(num(idx(idx(q_2134, get(I_861, W[622], &C[1396])), 1)), num(idx(idx(q_2134, get(I_861, W[623], &C[1397])), 1))) + 0.4f));
x_2140 = val((num(js_add(idx(idx(q_2134, get(I_861, W[622], &C[1398])), 0), idx(idx(q_2134, get(I_861, W[623], &C[1399])), 0))) / (float)(2))); }
return js_objlit(KT[226], Vs({ S0_2141, N((cx_2130 - (num(x_2140) * num(S0_2141)))), js_add(cy_2131, (num(y_2139) * num(S0_2141))) }), 3);
return UNDEF;
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* bez, avatar-draw.js:16 */
static V b138(V a_993, V b_994, V c_995, V d_996, float n_997) {
V o_998 = js_arr(nullptr, 0); (void)o_998;
{ int i_999 = 0; (void)i_999; for (; (((float)(i_999) <= n_997)); i_999++) { float t_1000 = ((float)(i_999) / n_997); (void)t_1000;
float u_1001 = ((float)(1) - t_1000); (void)u_1001;
float k0_1002 = ((u_1001 * u_1001) * u_1001); (void)k0_1002;
float k1_1003 = ((((float)(3) * u_1001) * u_1001) * t_1000); (void)k1_1003;
float k2_1004 = ((((float)(3) * u_1001) * t_1000) * t_1000); (void)k2_1004;
float k3_1005 = ((t_1000 * t_1000) * t_1000); (void)k3_1005;
(void)js_mcall(o_998, W[431], M_push, 1, Vs({ js_arr(Vs({ N(((((k0_1002 * num(idx(a_993, 0))) + (k1_1003 * num(idx(b_994, 0)))) + (k2_1004 * num(idx(c_995, 0)))) + (k3_1005 * num(idx(d_996, 0))))), N(((((k0_1002 * num(idx(a_993, 1))) + (k1_1003 * num(idx(b_994, 1)))) + (k2_1004 * num(idx(c_995, 1)))) + (k3_1005 * num(idx(d_996, 1))))) }), 2) })); } }
return o_998;
return UNDEF;
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b163(V *E, V a_1150) {
return b161(num(a_1150), ({ V t_2580 = js_arr(nullptr, 0); js_push_all(t_2580, E[0]); js_push_all(t_2580, SIDE_902); t_2580; }));
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b162(V p_2579) {
V front_1149 = p_2579; (void)front_1149; return js_fn(w163, Vs({ front_1149 }), 1);
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b164(V a_1151) {
return ((((num(a_1151) > (-0.45f))) && ((num(a_1151) < 1.1f))) ? b161((1.1f - num(a_1151)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b162(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1151 })));
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b165(V a_1152) {
return b161(num(a_1152), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b166(V a_1153) {
return b161(num(a_1153), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b167(V a_1154) {
return b161(num(a_1154), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-draw.js */
static void s346(void) {
line_888 = js_fn(w134, nullptr, 0); area_889 = js_fn(w135, nullptr, 0); ball_890 = js_fn(w136, nullptr, 0); oval_891 = js_fn(w137, nullptr, 0); headOf_895 = js_fn(w144, nullptr, 0); on_896 = js_fn(w149, nullptr, 0); cap_897 = js_fn(w150, nullptr, 0); rings_898 = js_fn(w155, nullptr, 0); hangs_909 = js_fn(w170, nullptr, 0); strand_910 = js_fn(w173, nullptr, 0); tufts_911 = js_fn(w175, nullptr, 0); hairTop_916 = js_fn(w178, nullptr, 0); eye_921 = js_fn(w192, nullptr, 0); brow_922 = js_fn(w193, nullptr, 0); nose_923 = js_fn(w194, nullptr, 0); mouth_924 = js_fn(w195, nullptr, 0); beard_925 = js_fn(w197, nullptr, 0); ear_926 = js_fn(w207, nullptr, 0); glasses_927 = js_fn(w208, nullptr, 0); marks_928 = js_fn(w214, nullptr, 0); face_929 = js_fn(w216, nullptr, 0); phones_930 = js_fn(w227, nullptr, 0); hat_932 = js_fn(w233, nullptr, 0); torsoOf_933 = js_fn(w258, nullptr, 0); hull_935 = js_fn(w266, nullptr, 0); trunk_936 = js_fn(w269, nullptr, 0); leg_941 = js_fn(w271, nullptr, 0); shoe_942 = js_fn(w275, nullptr, 0); hands_944 = js_fn(w279, nullptr, 0); arm_945 = js_fn(w282, nullptr, 0); body_946 = js_fn(w288, nullptr, 0); hem_947 = js_fn(w296, nullptr, 0); cape_949 = js_fn(w300, nullptr, 0); tie_950 = js_fn(w302, nullptr, 0); hold_951 = js_fn(w312, nullptr, 0); draw_952 = js_fn(w321, nullptr, 0); camera_953 = js_fn(w345, nullptr, 0); 
P_859 = get(js_global("window"), W[418], &C[1400]);
Y_860 = get(js_global("window"), W[641], &C[1401]);
V t_2566 = Y_860; I_861 = get(t_2566, W[640], &C[1402]); add_862 = get(t_2566, W[632], &C[1403]); sub_863 = get(t_2566, W[633], &C[1404]); dot_864 = get(t_2566, W[634], &C[1405]); unit_865 = get(t_2566, W[635], &C[1406]); len_866 = get(t_2566, W[26], &C[1407]); mid_867 = get(t_2566, W[636], &C[1408]); mix_868 = get(t_2566, W[637], &C[1409]); cl_869 = get(t_2566, W[638], &C[1410]);
PI_870 = 3.14159265f;
TAU_871 = ((float)(2) * PI_870);
HOUSE_872 = ({ auto t_2576 = get(js_global("window"), W[6], &C[1411]); tru(t_2576) ? t_2576 : js_objlit(nullptr, nullptr, 0); });
DARK_873 = ({ auto t_2577 = get(HOUSE_872, W[3], &C[1412]); tru(t_2577) ? t_2577 : S(W[0]); });
LIGHT_874 = ({ auto t_2578 = get(HOUSE_872, W[4], &C[1413]); tru(t_2578) ? t_2578 : S(W[1]); });
PALE_875 = S(W[106]);
rgb_876 = js_fn(w125, nullptr, 0);
tint_877 = js_fn(w127, nullptr, 0);
lum_878 = js_fn(w129, nullptr, 0);
down_879 = js_fn(w130, nullptr, 0);
other_880 = js_fn(w131, nullptr, 0);
trim_881 = js_fn(w132, nullptr, 0);
TALL_882 = js_objlit(KT[227], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_884 = val(40);
ox_885 = val(0);
oy_886 = val(0);
at_887 = js_fn(w133, nullptr, 0);




bez_892 = js_fn(w138, nullptr, 0);
curve_893 = js_fn(w139, nullptr, 0);
some_894 = js_fn(w141, nullptr, 0);




smooth_899 = js_fn(w159, nullptr, 0);
mid2_900 = js_fn(w160, nullptr, 0);
step_901 = js_fn(w161, nullptr, 0);
SIDE_902 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_903 = js_fn(w162, nullptr, 0);
LINE_904 = js_objlit(KT[228], Vs({ b162(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b162(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b162(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b162(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w164, nullptr, 0), js_fn(w165, nullptr, 0), js_fn(w166, nullptr, 0), js_fn(w167, nullptr, 0) }), 8);
HAIR_905 = js_objlit(KT[245], Vs({ js_objlit(KT[229], Vs({ S(W[697]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[230], Vs({ S(W[697]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[231], Vs({ S(W[697]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[232], Vs({ S(W[671]), N(1.16f) }), 2), js_objlit(KT[233], Vs({ S(W[596]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[234], Vs({ S(W[697]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[235], Vs({ S(W[697]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[236], Vs({ S(W[760]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[237], Vs({ S(W[694]), N((float)(1)) }), 2), js_objlit(KT[232], Vs({ S(W[776]), N(1.13f) }), 2), js_objlit(KT[238], Vs({ S(W[760]), N(1.12f), S(W[666]) }), 3), js_objlit(KT[238], Vs({ S(W[775]), N(1.08f), S(W[37]) }), 3), js_objlit(KT[238], Vs({ S(W[671]), N(1.13f), S(W[673]) }), 3), js_objlit(KT[238], Vs({ S(W[596]), N(1.05f), S(W[672]) }), 3), js_objlit(KT[239], Vs({ S(W[596]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[238], Vs({ S(W[775]), N(1.05f), S(W[674]) }), 3), js_objlit(KT[238], Vs({ S(W[775]), N(1.05f), S(W[675]) }), 3), js_objlit(KT[238], Vs({ S(W[697]), N(1.12f), S(W[676]) }), 3), js_objlit(KT[239], Vs({ S(W[775]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[240], Vs({ S(W[596]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[241], Vs({ S(W[697]), N(1.09f), N((float)(1)), S(W[670]) }), 4), js_objlit(KT[238], Vs({ S(W[671]), N(1.07f), S(W[671]) }), 3), js_objlit(KT[242], Vs({ S(W[596]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[37]) }), 4), js_objlit(KT[243], Vs({ S(W[597]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[244], Vs({ S(W[697]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[238], Vs({ S(W[760]), N(1.1f), S(W[37]) }), 3), js_objlit(KT[238], Vs({ S(W[671]), N(1.12f), S(W[669]) }), 3) }), 28);
HATS_906 = js_objlit(KT[246], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_907 = js_fn(w168, nullptr, 0);
big_908 = js_fn(w169, nullptr, 0);



BASE_912 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_913 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_914 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_915 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_917 = js_fn(w187, nullptr, 0);
seg_918 = js_fn(w189, nullptr, 0);
star_919 = js_fn(w190, nullptr, 0);
heart_920 = js_fn(w191, nullptr, 0);










HOME_931 = js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24);


under_934 = js_fn(w265, nullptr, 0);


RAINBOW_937 = js_arr(Vs({ S(W[102]), S(W[219]), S(W[218]), S(W[216]), S(W[111]) }), 5);
SHIRT_938 = js_objlit(KT[263], Vs({ js_objlit(KT[247], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[247], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[248], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[249], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[250], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[251], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[252], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[253], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[254], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[255], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[256], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[257], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[258], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[259], Vs({ N(0.4f), N((-0.1f)), S(W[765]) }), 3), js_objlit(KT[259], Vs({ N(0.93f), N((-0.1f)), S(W[470]) }), 3), js_objlit(KT[260], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[261], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[262], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18);
SHOE_939 = js_objlit(KT[277], Vs({ js_objlit(KT[264], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[265], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[266], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[266], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[267], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[268], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[269], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[270], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[271], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[272], Vs({ N((float)(1)) }), 1), js_objlit(KT[273], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[274], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[275], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[276], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14);
PANTS_940 = js_objlit(KT[278], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[740]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[739]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[741]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[742]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[743]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[744]) }), 3) }), 14);


GRIP_943 = js_objlit(KT[279], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_948 = js_fn(w299, nullptr, 0);





set(js_global("window"), W[399], js_objlit(KT[280], Vs({ draw_952, hangs_909, camera_953, tint_877, lum_878, down_879, other_880, DARK_873, LIGHT_874, PALE_875 }), 10), &C[1414]);

}
/* a function, avatar-stage.js:11 */
static V b355(V *E, V B_2602, V dt_2603, V at_2604) {
bset(E[0].o, js_add(E[0].o->v[0], dt_2603));
bset(E[1].o, val((num(E[1].o->v[0]) - num(dt_2603))));
if (((num(E[1].o->v[0]) < (-0.13f)))) { bset(E[1].o, val((1.6f + (js_random() * (float)(3))))); }
set(B_2602, W[717], val((((num(E[1].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1415]);
V to_2605 = ({ auto t_2641 = at_2604; tru(t_2641) ? t_2641 : js_arr(Vs({ N((sinf((num(E[0].o->v[0]) / 1.9f)) * 0.7f)), N((sinf((num(E[0].o->v[0]) / 2.7f)) * 0.3f)) }), 2); }); (void)to_2605;
V was_2606 = ({ auto t_2642 = get(B_2602, W[668], &C[1416]); tru(t_2642) ? t_2642 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_2606;
set(B_2602, W[668], js_arr(Vs({ js_call(mix_2586, 3, Vs({ idx(was_2606, 0), idx(to_2605, 0), N(0.12f) })), js_call(mix_2586, 3, Vs({ idx(was_2606, 1), idx(to_2605, 1), N(0.12f) })) }), 2), &C[1417]);
return UNDEF;
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* alive, avatar-stage.js:10 */
static V b354() {
Obj *blink_2600 = box(val(2));
Obj *clock_2601 = box(val(0));
return js_objlit(KT[281], Vs({ js_fn(w355, Vs({ O(clock_2601), O(blink_2600) }), 2) }), 1);
return UNDEF;
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354()); }
/* less, avatar-stage.js:17 */
static V b356(V av_2607, V on_2608) {
V a_2609 = js_mcall(P_2581, W[413], M_none, 1, Vs({ av_2607 })); (void)a_2609;
V hide_2610 = js_objlit(nullptr, nullptr, 0); (void)hide_2610;
V left_2611 = on_2608; (void)left_2611;
{ V l_2643 = BOXES_2593; if (l_2643.t != T_OBJ || l_2643.o->kind != K_ARR) js_bad("for of"); else for (int i_2644 = 0; i_2644 < l_2643.o->n; i_2644++) { V id_2612 = l_2643.o->v[i_2644]; (void)id_2612; { float yes_2613 = fmodf(num(left_2611), (float)(2)); (void)yes_2613;
left_2611 = val(floorf((num(left_2611) / (float)(2))));
if (tru(yes_2613)) { continue; }
V s_2614 = js_mcall(P_2581, W[406], M_none, 2, Vs({ id_2612, ({ auto t_2646 = idx(NOTHING_2594, id_2612); tru(t_2646) ? t_2646 : S(W[96]); }) })); (void)s_2614;
if (((num(s_2614) >= (float)(0)))) { set(idx(a_2609, id_2612), W[70], s_2614, &C[1418]); } else { setidx(hide_2610, id_2612, val(1)); } } } }
return js_objlit(KT[282], Vs({ a_2609, hide_2610 }), 2);
return UNDEF;
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* any, avatar-stage.js:6 */
static float b349(float n_2596) {
return floorf((js_random() * n_2596));
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349((n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-stage.js:8 */
static V b352(V *E) {
return js_objlit(KT[283], Vs({ E[0], b350(E[0]) }), 2);
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E)); }
/* a function, avatar-stage.js:8 */
static V b351(V *E) {
return js_objlit(KT[283], Vs({ rest_2589, js_fn(w352, Vs({ E[0] }), 1) }), 2);
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E)); }
/* again, avatar-stage.js:8 */
static V b350(V m_2597) {
return js_fn(w351, Vs({ m_2597 }), 1);
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350((n > 0 ? A[0] : UNDEF))); }
/* start, avatar-stage.js:9 */
static V b353(V B_2598, V m_2599) {
(void)js_mcall(B_2598, W[581], M_none, 2, Vs({ m_2599, ((tru(get(m_2599, W[443], &C[1426])) || tru(get(m_2599, W[458], &C[1427]))) ? NUL_() : b350(m_2599)) }));
return UNDEF;
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-stage.js:23 */
static int b357(V av_2615) {
int n_2616 = 0; (void)n_2616;
int bit_2617 = 1; (void)bit_2617;
{ V l_2651 = BOXES_2593; if (l_2651.t != T_OBJ || l_2651.o->kind != K_ARR) js_bad("for of"); else for (int i_2652 = 0; i_2652 < l_2651.o->n; i_2652++) { V id_2618 = l_2651.o->v[i_2652]; (void)id_2618; { if ((!eq(get(idx(av_2615, id_2618), W[70], &C[1429]), js_mcall(P_2581, W[406], M_none, 2, Vs({ id_2618, ({ auto t_2654 = idx(NOTHING_2594, id_2618); tru(t_2654) ? t_2654 : S(W[96]); }) }))))) { n_2616 += bit_2617; }
bit_2617 *= 2; } } }
return n_2616;
return 0;
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-stage.js:28 */
static V b361(V *E, V av_2631) {
V l_2632 = b356(av_2631, get(E[0], W[790], &C[1431])); (void)l_2632;
if (tru(E[1].o->v[0])) { (void)js_mcall(E[1].o->v[0], W[580], M_none, 1, Vs({ get(l_2632, W[563], &C[1432]) })); } else { bset(E[1].o, js_mcall(Y_2582, W[625], M_none, 1, Vs({ get(l_2632, W[563], &C[1433]) }))); }
set(E[1].o->v[0], W[577], get(l_2632, W[577], &C[1434]), &C[1435]);
return UNDEF;
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E, (n > 0 ? A[0] : UNDEF))); }
/* next, avatar-stage.js:29 */
static V b362(V *E) {
if (tru(get(E[0], W[237], &C[1436]))) { bset(E[1].o, val(4));
if (((eq(get(E[0], W[39], &C[1437]), N((float)(2)))) && tru(E[2].o->v[0]))) { (void)js_call(E[3].o->v[0], 1, Vs({ js_mcall(P_2581, W[43], M_none, 1, Vs({ N(((float)(1) + b349((float)(999999)))) })) })); }
(void)({ float t_2655 = num(E[2].o->v[0]); bset(E[2].o, val((t_2655 + 1))); t_2655; });
return UNDEF; }
float k_2633 = fmodf(num(E[2].o->v[0]), (float)(3)); (void)k_2633;
V l_2634 = (tru(k_2633) ? E[4].o->v[0] : E[5].o->v[0]); (void)l_2634;
(void)({ float t_2656 = num(E[2].o->v[0]); bset(E[2].o, val((t_2656 + 1))); t_2656; });
bset(E[1].o, val((((k_2633 == (float)(1))) ? 6 : 8)));
(void)b353(E[6].o->v[0], (((k_2633 == (float)(1))) ? js_mcall(M_2584, W[546], M_none, 1, Vs({ S(W[497]) })) : idx(l_2634, b349(js_len(l_2634)))));
return UNDEF;
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E)); }
/* a function, avatar-stage.js:27 */
static bool b359(V m_2629) {
return ((eq(get(m_2629, W[441], &C[1439]), S(W[440]))) && (!eq(get(m_2629, W[75], &C[1440]), S(W[497]))));
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:27 */
static bool b360(V m_2630) {
return (eq(get(m_2630, W[441], &C[1442]), S(W[469])));
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:35 */
static V b363(V *E, V dt_2635) {
dt_2635 = val(mn(0.05f, num(dt_2635)));
bset(E[0].o, val((num(E[0].o->v[0]) - num(dt_2635))));
if (((num(E[0].o->v[0]) < (float)(0)))) { (void)js_call(E[1].o->v[0], 0, nullptr); }
(void)js_mcall(E[2].o->v[0], W[590], M_none, 1, Vs({ dt_2635 }));
(void)js_mcall(E[3], W[590], M_none, 3, Vs({ E[2].o->v[0], dt_2635, NUL_() }));
V to_2636 = (tru(get(E[4], W[237], &C[1446])) ? js_mcall(V_2583, W[779], M_none, 5, Vs({ E[2].o->v[0], js_arr(Vs({ S(W[103]), N(1.75f) }), 2), N((float)(R_2585)), N((float)(R_2585)), N(((float)(R_2585) + (0.06f * (float)(R_2585)))) })) : js_mcall(V_2583, W[779], M_none, 6, Vs({ E[2].o->v[0], js_arr(Vs({ S(W[231]) }), 1), N((0.86f * (float)(R_2585))), N((float)(R_2585)), N((0.95f * (float)(R_2585))), N((float)(1)) }))); (void)to_2636;
float k_2637 = mn((float)(1), (num(dt_2635) * (float)(5))); (void)k_2637;
if (!tru(E[5].o->v[0])) { bset(E[5].o, ({ V t_2657 = js_objlit(nullptr, nullptr, 0); js_assign(t_2657, to_2636); t_2657; })); } else { set(E[5].o->v[0], W[769], js_call(mix_2586, 3, Vs({ get(E[5].o->v[0], W[769], &C[1447]), get(to_2636, W[769], &C[1448]), N(k_2637) })), &C[1449]);
set(E[5].o->v[0], W[420], js_call(mix_2586, 3, Vs({ get(E[5].o->v[0], W[420], &C[1450]), get(to_2636, W[420], &C[1451]), N(k_2637) })), &C[1452]);
set(E[5].o->v[0], W[430], js_call(mix_2586, 3, Vs({ get(E[5].o->v[0], W[430], &C[1453]), get(to_2636, W[430], &C[1454]), N(k_2637) })), &C[1455]); }
return UNDEF;
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b364(V *E, V g_2638, V y_2639, V k_2640) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
(void)js_mcall(g_2638, W[659], M_save, 0, nullptr);
(void)js_mcall(g_2638, W[642], M_beginPath, 0, nullptr);
(void)js_mcall(g_2638, W[651], M_arc, 5, Vs({ N((float)(R_2585)), N((float)(R_2585)), N((float)(R_2585)), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_2638, W[704], M_clip, 0, nullptr);
set(g_2638, W[649], get(V_2583, W[784], &C[1456]), &C[1457]);
(void)js_mcall(g_2638, W[709], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_2585))), N((float)((2 * R_2585))) }));
(void)js_mcall(g_2638, W[660], M_translate, 2, Vs({ N((float)(R_2585)), js_add((float)(R_2585), y_2639) }));
(void)js_mcall(g_2638, W[662], M_scale, 2, Vs({ k_2640, k_2640 }));
(void)js_mcall(g_2638, W[660], M_translate, 2, Vs({ N((float)((-R_2585))), N((float)((-R_2585))) }));
(void)js_mcall(V_2583, W[778], M_none, 4, Vs({ g_2638, E[1].o->v[0], E[0].o->v[0], NUL_() }));
(void)js_mcall(g_2638, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-stage.js:26 */
static V b358(V opt_2619) {
Obj *B_2620 = box(UNDEF); Obj *turn_2622 = box(UNDEF); Obj *left_2623 = box(UNDEF); Obj *DANCES_2625 = box(UNDEF); Obj *JUMPS_2626 = box(UNDEF); Obj *put_2627 = box(UNDEF); Obj *next_2628 = box(UNDEF); bset(put_2627, js_fn(w361, Vs({ opt_2619, O(B_2620) }), 2)); bset(next_2628, js_fn(w362, Vs({ opt_2619, O(left_2623), O(turn_2622), O(put_2627), O(JUMPS_2626), O(DANCES_2625), O(B_2620) }), 7)); bset(B_2620, NUL_());
Obj *cam_2621 = box(NUL_());
bset(turn_2622, val(0));
bset(left_2623, val(0));
V life_2624 = b354(); (void)life_2624;
bset(DANCES_2625, js_mcall(get(M_2584, W[545], &C[1438]), W[80], M_filter, 1, Vs({ js_fn(w359, nullptr, 0) })));
bset(JUMPS_2626, js_mcall(get(M_2584, W[545], &C[1441]), W[80], M_filter, 1, Vs({ js_fn(w360, nullptr, 0) })));


(void)js_call(put_2627->v[0], 1, Vs({ ((eq(get(opt_2619, W[39], &C[1443]), N((float)(2)))) ? js_mcall(P_2581, W[43], M_none, 1, Vs({ N(((float)(1) + b349((float)(999999)))) })) : get(opt_2619, W[49], &C[1444])) }));
(void)js_mcall(B_2620->v[0], W[581], M_none, 1, Vs({ idle_2588 }));
(void)js_mcall(B_2620->v[0], W[590], M_none, 1, Vs({ N(0.05f) }));
if (!tru(get(opt_2619, W[237], &C[1445]))) { bset(left_2623, val(1.2f)); }
return js_objlit(KT[286], Vs({ js_fn(w363, Vs({ O(left_2623), O(next_2628), O(B_2620), life_2624, opt_2619, O(cam_2621) }), 6), js_fn(w364, Vs({ O(cam_2621), O(B_2620) }), 2) }), 2);
return UNDEF;
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-stage.js */
static void s365(void) {
alive_2592 = js_fn(w354, nullptr, 0); less_2595 = js_fn(w356, nullptr, 0); 
P_2581 = get(js_global("window"), W[418], &C[1419]);
Y_2582 = get(js_global("window"), W[641], &C[1420]);
V_2583 = get(js_global("window"), W[399], &C[1421]);
M_2584 = get(js_global("window"), W[549], &C[1422]);
R_2585 = 180;
V t_2647 = Y_2582; mix_2586 = get(t_2647, W[637], &C[1423]);
any_2587 = js_fn(w349, nullptr, 0);
idle_2588 = js_mcall(M_2584, W[546], M_none, 1, Vs({ S(W[447]) }));
rest_2589 = ({ V t_2649 = js_objlit(nullptr, nullptr, 0); js_assign(t_2649, idle_2588); js_put(t_2649, W[443], N((float)(0))); js_put(t_2649, W[442], js_arr(Vs({ idx(get(idle_2588, W[442], &C[1424]), 0), ({ V t_2650 = js_objlit(nullptr, nullptr, 0); js_assign(t_2650, idx(get(idle_2588, W[442], &C[1425]), 1)); js_put(t_2650, W[72], N(0.5f)); t_2650; }) }), 2)); t_2649; });
again_2590 = js_fn(w350, nullptr, 0);
start_2591 = js_fn(w353, nullptr, 0);

set(js_global("window"), W[788], js_objlit(KT[284], Vs({ start_2591, alive_2592 }), 2), &C[1428]);
BOXES_2593 = js_arr(Vs({ S(W[85]), S(W[89]), S(W[91]), S(W[93]), S(W[95]), S(W[114]), S(W[97]), S(W[98]), S(W[99]), S(W[103]), S(W[104]), S(W[107]), S(W[117]), S(W[109]), S(W[112]), S(W[116]) }), 16);
NOTHING_2594 = js_objlit(KT[285], Vs({ S(W[147]), S(W[383]) }), 2);

set(js_global("window"), W[789], js_fn(w357, nullptr, 0), &C[1430]);
set(js_global("window"), W[792], js_fn(w358, nullptr, 0), &C[1458]);

}
/* beside, avatar-round.js:17 */
static V b377(V *E, V way_2736) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1459]), S(W[39])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[563], &C[1460])); }
return (((num(js_add(E[1].o->v[0], way_2736)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_2736) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1461]), S(W[42])))) { return get(E[3].o->v[0], W[563], &C[1462]); }
float n_2737 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[76], &C[1463])); (void)n_2737;
return js_mcall(E[6].o->v[0], W[414], M_none, 4, Vs({ get(E[3].o->v[0], W[563], &C[1464]), get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1465]), S(W[22]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[563], &C[1466]), get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1467])), W[70], &C[1468]), way_2736), n_2737)), n_2737)) }));
return UNDEF;
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b378(V *E, V av_2738) {
(void)js_mcall(E[0].o->v[0], W[580], M_none, 1, Vs({ av_2738 }));
return UNDEF;
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b379(V *E, V way_2739) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1469]), S(W[42])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_2739) }));
return UNDEF; }
V av_2740 = js_call(E[3].o->v[0], 1, Vs({ way_2739 })); (void)av_2740;
if (!tru(av_2740)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1470]), S(W[39])))) { bset(E[4].o, js_add(E[4].o->v[0], way_2739)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_2740 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b380(V *E, V i_2741) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_2741 })));
V m_2742 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_2742;
(void)js_call(E[3].o->v[0], 1, Vs({ m_2742 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b382(V *E, V i_2744, V a_2745) {
V was_2746 = get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1471]); (void)was_2746;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_2744, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_2745) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[44], &C[1472]), W[79], M_includes, 1, Vs({ a_2745 })))) ? a_2745 : S(W[22])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, val(0));
bset(E[8].o, NUL_());
bset(E[9].o, NUL_());
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1473]), S(W[42])))) { if ((!eq(was_2746, S(W[42])))) { (void)js_call(E[10].o->v[0], 1, Vs({ js_call(E[11].o->v[0], 1, Vs({ E[12].o->v[0] })) })); } } else { if ((eq(was_2746, S(W[42])))) { (void)js_mcall(E[13].o->v[0], W[581], M_none, 1, Vs({ E[14].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1474]), S(W[39])))) { bset(E[15].o, js_arr(Vs({ get(E[13].o->v[0], W[563], &C[1475]) }), 1));
bset(E[16].o, val(0)); }
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b384(V p_2748) {
return (eq(get(p_2748, W[75], &C[1477]), S(W[83])));
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b385(V *E) {
return js_objlit(KT[287], Vs({ E[0].o->v[0] }), 1);
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385(E)); }
/* anyone, avatar-round.js:31 */
static V b383(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_2747 = js_mcall(E[1].o->v[0], W[43], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_2747;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[401], &C[1476]), W[793], M_findIndex, 1, Vs({ js_fn(w384, nullptr, 0) }))));
bset(E[3].o, S(W[22]));
bset(E[4].o, val(0));
bset(E[5].o, NUL_());
bset(E[6].o, val(0));
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_2747 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_2747 }));
bset(E[11].o, get(E[12].o->v[0], W[68], &C[1478]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[581], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[546], M_none, 1, Vs({ S(W[450]) })), js_fn(w385, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E)); }
/* settle, avatar-round.js:38 */
static V b392(V *E) {
if (tru(E[0].o->v[0])) { V w_2750 = get(E[0].o->v[0], W[589], &C[1479]); (void)w_2750;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_2750)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_2750 })); } }
return UNDEF;
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392(E)); }
/* press, avatar-round.js:39 */
static V b393(V *E, V p_2751) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, val(0));
bset(E[2].o, js_objlit(KT[288], Vs({ p_2751, p_2751, E[3].o->v[0], NUL_(), js_arr(Vs({ ({ V t_2853 = js_arr(nullptr, 0); js_push(t_2853, E[3].o->v[0]); js_push_all(t_2853, p_2751); t_2853; }) }), 1), (((tru(js_call(E[4].o->v[0], 0, nullptr)) && (!eq(E[5].o->v[0], S(W[22])))) && !tru(js_call(E[6].o->v[0], 0, nullptr))) ? idx(idx(get(E[7].o->v[0], W[563], &C[1480]), get(js_call(E[8].o->v[0], 0, nullptr), W[75], &C[1481])), E[5].o->v[0]) : N((float)(0))), ((tru(js_call(E[4].o->v[0], 0, nullptr)) && tru(js_call(E[6].o->v[0], 0, nullptr))) ? idx(idx(get(E[7].o->v[0], W[563], &C[1482]), get(js_call(E[8].o->v[0], 0, nullptr), W[75], &C[1483])), js_call(E[9].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 8));
(void)js_call(E[10].o->v[0], 1, Vs({ p_2751 }));
return UNDEF;
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:40 */
static V b394(V *E, V p_2752) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_2752 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_2753 = E[1].o->v[0]; (void)d_2753;
float dx_2754 = (num(idx(p_2752, 0)) - num(idx(get(d_2753, W[445], &C[1484]), 0))); (void)dx_2754;
float dy_2755 = (num(idx(p_2752, 1)) - num(idx(get(d_2753, W[445], &C[1485]), 1))); (void)dy_2755;
set(d_2753, W[794], p_2752, &C[1486]);
(void)js_mcall(get(d_2753, W[796], &C[1487]), W[431], M_push, 1, Vs({ ({ V t_2854 = js_arr(nullptr, 0); js_push(t_2854, E[2].o->v[0]); js_push_all(t_2854, p_2752); t_2854; }) }));
if (((js_len(get(d_2753, W[796], &C[1488])) > (float)(6)))) { (void)js_mcall(get(d_2753, W[796], &C[1489]), W[799], M_shift, 0, nullptr); }
if (tru(get(d_2753, W[567], &C[1490]))) { (void)js_mcall(E[3].o->v[0], W[600], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_2752 })) }));
return UNDEF; }
if (!tru(get(d_2753, W[795], &C[1491]))) { if (((hyp(dx_2754, dy_2755) < (float)(9)))) { return UNDEF; }
set(d_2753, W[795], (((fabsf(dx_2754) > fabsf(dy_2755))) ? S(W[420]) : S(W[430])), &C[1492]); }
if ((eq(get(d_2753, W[795], &C[1493]), S(W[420])))) { if ((eq(E[5].o->v[0], S(W[22])))) { int w_2756 = (((dx_2754 < (float)(0))) ? 1 : (-1)); (void)w_2756;
V ok_2757 = js_call(E[6].o->v[0], 1, Vs({ N((float)(w_2756)) })); (void)ok_2757;
bset(E[7].o, val((tru(ok_2757) ? dx_2754 : (dx_2754 * 0.25f))));
if (((((!eq(get(js_call(E[8].o->v[0], 0, nullptr), W[75], &C[1494]), S(W[42]))) && tru(ok_2757)) && !tru(js_call(E[9].o->v[0], 0, nullptr))) && (!tru(E[10].o->v[0]) || (!eq(get(E[10].o->v[0], W[422], &C[1495]), N((float)(w_2756))))))) { bset(E[10].o, js_objlit(KT[289], Vs({ N((float)(w_2756)), js_mcall(E[11].o->v[0], W[626], M_none, 2, Vs({ E[3].o->v[0], ok_2757 })) }), 2)); }
if (((tru(js_call(E[9].o->v[0], 0, nullptr)) && tru(ok_2757)) && (!tru(E[10].o->v[0]) || (!eq(get(E[10].o->v[0], W[422], &C[1496]), N((float)(w_2756))))))) { bset(E[10].o, js_objlit(KT[289], Vs({ N((float)(w_2756)), js_mcall(E[11].o->v[0], W[626], M_none, 2, Vs({ E[3].o->v[0], ok_2757 })) }), 2)); }
if (!tru(ok_2757)) { bset(E[10].o, NUL_()); } } else { if (tru(js_call(E[12].o->v[0], 0, nullptr))) { float n_2758 = js_len(js_call(E[13].o->v[0], 0, nullptr)); (void)n_2758;
V f_2759 = js_call(E[14].o->v[0], 3, Vs({ N((num(get(d_2753, W[798], &C[1497])) - (dx_2754 / (float)(36)))), N((float)(0)), N((n_2758 - (float)(1))) })); (void)f_2759;
float i_2760 = rnd(num(f_2759)); (void)i_2760;
bset(E[15].o, val((num(f_2759) - i_2760)));
if ((!eq(N(i_2760), idx(idx(get(E[3].o->v[0], W[563], &C[1498]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1499])), js_call(E[17].o->v[0], 0, nullptr))))) { (void)js_call(E[18].o->v[0], 1, Vs({ js_mcall(E[19].o->v[0], W[414], M_none, 4, Vs({ get(E[3].o->v[0], W[563], &C[1500]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1501]), E[5].o->v[0], N(i_2760) })) }));
(void)js_call(E[20].o->v[0], 0, nullptr); } } else { V v_2761 = js_call(E[14].o->v[0], 1, Vs({ js_add(get(d_2753, W[797], &C[1502]), (dx_2754 / (1.15f * num(E[21].o->v[0])))) })); (void)v_2761;
(void)js_call(E[18].o->v[0], 1, Vs({ js_mcall(E[19].o->v[0], W[414], M_none, 4, Vs({ get(E[3].o->v[0], W[563], &C[1503]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1504]), E[5].o->v[0], N((rnd((num(v_2761) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[20].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:47 */
static V b395(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
V d_2762 = E[0].o->v[0]; (void)d_2762;
V p_2763 = get(d_2762, W[794], &C[1505]); (void)p_2763;
V a_2764 = idx(get(d_2762, W[796], &C[1506]), 0); (void)a_2764;
V z_2765 = idx(get(d_2762, W[796], &C[1507]), (js_len(get(d_2762, W[796], &C[1508])) - (float)(1))); (void)z_2765;
float dt_2766 = mx((float)(16), (num(idx(z_2765, 0)) - num(idx(a_2764, 0)))); (void)dt_2766;
float vx_2767 = ((num(idx(z_2765, 1)) - num(idx(a_2764, 1))) / dt_2766); (void)vx_2767;
float vy_2768 = ((num(idx(z_2765, 2)) - num(idx(a_2764, 2))) / dt_2766); (void)vy_2768;
float dx_2769 = (num(idx(p_2763, 0)) - num(idx(get(d_2762, W[445], &C[1509]), 0))); (void)dx_2769;
float dy_2770 = (num(idx(p_2763, 1)) - num(idx(get(d_2762, W[445], &C[1510]), 1))); (void)dy_2770;
bset(E[0].o, NUL_());
if (tru(get(d_2762, W[567], &C[1511]))) { { V l_2855 = get(E[1].o->v[0], W[565], &C[1512]); if (l_2855.t != T_OBJ || l_2855.o->kind != K_ARR) js_bad("for of"); else for (int i_2856 = 0; i_2856 < l_2855.o->n; i_2856++) { V v_2773 = l_2855.o->v[i_2856]; (void)v_2773; { ({ V t_2858 = v_2773; auto t_2859 = 0; auto t_2860 = js_add(idx(t_2858, t_2859), (num(js_call(E[2].o->v[0], 3, Vs({ N(((vx_2767 * (float)(1000)) / num(get(E[3].o->v[0], W[769], &C[1513])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_2858, t_2859, t_2860); (void)0; });
({ V t_2861 = v_2773; auto t_2862 = 1; auto t_2863 = js_add(idx(t_2861, t_2862), (num(js_call(E[2].o->v[0], 3, Vs({ N((((-vy_2768) * (float)(1000)) / num(get(E[3].o->v[0], W[769], &C[1514])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_2861, t_2862, t_2863); (void)0; }); } } }
(void)js_mcall(E[1].o->v[0], W[601], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_2762, W[795], &C[1515]))) { return js_call(E[4].o->v[0], 1, Vs({ p_2763 })); }
if ((eq(get(d_2762, W[795], &C[1516]), S(W[430])))) { if ((((fabsf(dy_2770) > (0.22f * num(E[5].o->v[0])))) || ((fabsf(vy_2768) > 0.45f)))) { (void)js_call(E[6].o->v[0], 1, Vs({ js_add(E[7].o->v[0], (float)(((((dy_2770 + (vy_2768 * (float)(90))) < (float)(0))) ? 1 : (-1)))) })); }
return UNDEF; }
if ((!eq(E[8].o->v[0], S(W[22])))) { bset(E[9].o, val(0));
return UNDEF; }
int w_2771 = (((num(E[10].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_2771;
V yes_2772 = ({ auto t_2864 = B(((((fabsf(dx_2769) > (0.3f * num(E[5].o->v[0])))) || ((fabsf(vx_2767) > 0.4f))) && ((sgn(({ auto t_2865 = vx_2767; tru(t_2865) ? t_2865 : dx_2769; })) == sgn(dx_2769))))); tru(t_2864) ? js_call(E[11].o->v[0], 1, Vs({ N((float)(w_2771)) })) : t_2864; }); (void)yes_2772;
bset(E[12].o, js_objlit(KT[290], Vs({ N((float)((tru(yes_2772) ? w_2771 : 0))), N((tru(yes_2772) ? ((float)((-w_2771)) * num(js_call(E[13].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E)); }
/* a function, avatar-round.js:58 */
static V b398(V *E) {
return js_objlit(KT[287], Vs({ E[0].o->v[0] }), 1);
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398(E)); }
/* tap, avatar-round.js:54 */
static V b397(V *E, V p_2776) {
if ((((fabsf((num(idx(p_2776, 0)) - (num(idx(get(E[0].o->v[0], W[43], &C[1517]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[67], &C[1518])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_2776, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[43], &C[1519]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[67], &C[1520])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
{ V l_2866 = E[3].o->v[0]; if (l_2866.t != T_OBJ || l_2866.o->kind != K_ARR) js_bad("for of"); else for (int i_2867 = 0; i_2867 < l_2866.o->n; i_2867++) { V w_2778 = l_2866.o->v[i_2867]; (void)w_2778; { if ((((fabsf((num(idx(p_2776, 0)) - num(get(w_2778, W[420], &C[1521])))) < ((num(get(w_2778, W[422], &C[1522])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_2776, 1)) - num(get(w_2778, W[430], &C[1523])))) < (float)(22))))) { bset(E[4].o, get(w_2778, W[653], &C[1524]));
bset(E[5].o, val(0));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((tru(js_call(E[7].o->v[0], 0, nullptr)) && tru(js_call(E[8].o->v[0], 0, nullptr))) && ((fabsf((num(idx(p_2776, 1)) - (num(get(E[0].o->v[0], W[61], &C[1525])) * num(E[1].o->v[0])))) < (float)(24))))) { V i_2779 = js_add(idx(idx(get(E[9].o->v[0], W[563], &C[1526]), get(js_call(E[10].o->v[0], 0, nullptr), W[75], &C[1527])), js_call(E[11].o->v[0], 0, nullptr)), rnd((num(idx(p_2776, 0)) / (float)(36)))); (void)i_2779;
if ((((num(i_2779) >= (float)(0))) && ((num(i_2779) < js_len(js_call(E[12].o->v[0], 0, nullptr)))))) { (void)js_call(E[13].o->v[0], 1, Vs({ js_mcall(E[14].o->v[0], W[414], M_none, 4, Vs({ get(E[9].o->v[0], W[563], &C[1528]), get(js_call(E[10].o->v[0], 0, nullptr), W[75], &C[1529]), E[4].o->v[0], i_2779 })) }));
(void)js_call(E[6].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[15].o->v[0], 0, nullptr), W[75], &C[1530]), S(W[42])))) { (void)js_call(E[16].o->v[0], 1, Vs({ js_call(E[17].o->v[0], 1, Vs({ E[18].o->v[0] })) }));
return UNDEF; }
V m_2777 = idx(js_arr(Vs({ S(W[468]), S(W[450]), S(W[482]) }), 3), floorf((js_random() * (float)(3)))); (void)m_2777;
(void)js_mcall(E[9].o->v[0], W[581], M_none, 2, Vs({ js_mcall(E[19].o->v[0], W[546], M_none, 1, Vs({ m_2777 })), js_fn(w398, Vs({ O(E[20].o) }), 1) }));
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:60 */
static V b399(V *E, V k_2780) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_2780, S(W[801]))) || (eq(k_2780, S(W[802]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], (float)(((eq(k_2780, S(W[802]))) ? 1 : (-1)))) })); }
int w_2781 = ((eq(k_2780, S(W[803]))) ? 1 : (-1)); (void)w_2781;
if ((eq(E[3].o->v[0], S(W[22])))) { V ok_2782 = js_call(E[4].o->v[0], 1, Vs({ N((float)(w_2781)) })); (void)ok_2782;
if (!tru(ok_2782)) { return UNDEF; }
if ((eq(get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1531]), S(W[42])))) { return js_call(E[6].o->v[0], 1, Vs({ N((float)(w_2781)) })); }
bset(E[7].o, js_objlit(KT[289], Vs({ N((float)(w_2781)), js_mcall(E[8].o->v[0], W[626], M_none, 2, Vs({ E[9].o->v[0], ok_2782 })) }), 2));
bset(E[10].o, val((-w_2781)));
bset(E[11].o, js_objlit(KT[290], Vs({ N((float)(w_2781)), N(((float)((-w_2781)) * num(js_call(E[12].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[13].o->v[0], 0, nullptr))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[414], M_none, 4, Vs({ get(E[9].o->v[0], W[563], &C[1532]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1533]), E[3].o->v[0], js_call(E[17].o->v[0], 3, Vs({ js_add(idx(idx(get(E[9].o->v[0], W[563], &C[1534]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1535])), js_call(E[18].o->v[0], 0, nullptr)), (float)(w_2781)), N((float)(0)), N((js_len(js_call(E[19].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[414], M_none, 4, Vs({ get(E[9].o->v[0], W[563], &C[1536]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1537]), E[3].o->v[0], js_call(E[17].o->v[0], 1, Vs({ js_add(idx(idx(get(E[9].o->v[0], W[563], &C[1538]), get(js_call(E[16].o->v[0], 0, nullptr), W[75], &C[1539])), E[3].o->v[0]), ((float)(w_2781) * 0.06f)) })) })) })); } }
(void)js_call(E[20].o->v[0], 0, nullptr);
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:63 */
static V b400(V *E, V t_2783, V x_2784, V y_2785, V px_2786, V weight_2787, V c_2788, V a_2789) {
if (a_2789.t == T_UNDEF) a_2789 = N((float)(1)); set(E[0].o->v[0], W[774], a_2789, &C[1540]);
set(E[0].o->v[0], W[806], js_add(js_add(js_add(js_add(weight_2787, S(W[804])), px_2786), S(W[805])), E[1].o->v[0]), &C[1541]);
set(E[0].o->v[0], W[808], S(W[807]), &C[1542]);
set(E[0].o->v[0], W[810], S(W[809]), &C[1543]);
set(E[0].o->v[0], W[649], c_2788, &C[1544]);
(void)js_mcall(E[0].o->v[0], W[811], M_fillText, 3, Vs({ t_2783, x_2784, y_2785 }));
set(E[0].o->v[0], W[774], val(1), &C[1545]);
return UNDEF;
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:65 */
static V b402(V *E) {
V held_2790 = ({ auto t_2869 = ({ auto t_2870 = E[0].o->v[0]; tru(t_2870) ? get(E[0].o->v[0], W[567], &C[1546]) : t_2870; }); tru(t_2869) ? t_2869 : get(E[1].o->v[0], W[467], &C[1547]); }); (void)held_2790;
V all_2791 = ({ auto t_2871 = ({ auto t_2872 = held_2790; tru(t_2872) ? t_2872 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_2871) ? t_2871 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[234], &C[1548]), 0), S(W[231]))); }); (void)all_2791;
if (tru(all_2791)) { V tools_2793 = ({ auto t_2873 = ({ auto t_2874 = js_call(E[4].o->v[0], 0, nullptr); tru(t_2874) ? B((!tru(held_2790))) : t_2874; }); tru(t_2873) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_2873; }); (void)tools_2793;
bool who_2794 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[75], &C[1549]), S(W[39]))) && !tru(held_2790)); (void)who_2794;
float r_2795 = ((tru(tools_2793) ? 0.64f : ((who_2794) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_2795;
return js_mcall(E[6].o->v[0], W[779], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[231]) }), 1), N(r_2795), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_2793) ? (-0.03f) : ((who_2794) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_2790) ? 0 : 1))) })); }
V c_2792 = js_mcall(E[6].o->v[0], W[779], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[234], &C[1550]), E[5].o->v[0], E[5].o->v[0], N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_2792;
if ((!eq(E[7].o->v[0], S(W[22])))) { ({ V t_2875 = c_2792;  auto t_2877 = (num(get(t_2875, W[430], &C[1551])) - (0.1f * num(E[5].o->v[0]))); set(t_2875, W[430], val(t_2877), &C[1551]); (void)0; }); }
return c_2792;
return UNDEF;
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E)); }
/* step, avatar-round.js:69 */
static V b403(V *E, V dt_2796) {
set(E[0].o->v[0], W[607], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[75], &C[1552]), S(W[117]))), &C[1553]);
dt_2796 = val(mn(0.05f, num(dt_2796)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_2796) * (float)(1000))));
bset(E[3].o, js_add(E[3].o->v[0], dt_2796));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_2796)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - (num(dt_2796) * 1.6f)))));
bset(E[6].o, val(mn((float)(1), num(js_add(E[6].o->v[0], (num(dt_2796) * (float)(5)))))));
if (((((tru(E[7].o->v[0]) && !tru(get(E[7].o->v[0], W[795], &C[1554]))) && !tru(get(E[7].o->v[0], W[567], &C[1555]))) && (((num(E[2].o->v[0]) - num(get(E[7].o->v[0], W[72], &C[1556]))) > num(get(E[8].o->v[0], W[63], &C[1557]))))) && ((num(idx(get(E[7].o->v[0], W[445], &C[1558]), 1)) < (num(get(E[8].o->v[0], W[64], &C[1559])) * num(E[9].o->v[0])))))) { set(E[7].o->v[0], W[567], val(true), &C[1560]);
(void)js_mcall(E[0].o->v[0], W[599], M_none, 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ get(E[7].o->v[0], W[794], &C[1561]) })) }));
(void)js_mcall(E[0].o->v[0], W[600], M_none, 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ get(E[7].o->v[0], W[794], &C[1562]) })) }));
if (tru(get(js_global("navigator"), W[812], &C[1563]))) { { (void)js_mcall(js_global("navigator"), W[812], M_none, 1, Vs({ N((float)(8)) })); } } }
if (tru(E[11].o->v[0])) { bset(E[12].o, js_add(E[12].o->v[0], (((num(get(E[11].o->v[0], W[800], &C[1564])) - num(E[12].o->v[0])) * mn((float)(1), (num(dt_2796) * (float)(15)))) + (sgn((num(get(E[11].o->v[0], W[800], &C[1565])) - num(E[12].o->v[0]))) * mn(fabsf((num(get(E[11].o->v[0], W[800], &C[1566])) - num(E[12].o->v[0]))), (num(dt_2796) * (float)(260)))))));
if (((fabsf((num(get(E[11].o->v[0], W[800], &C[1567])) - num(E[12].o->v[0]))) < (float)(3)))) { (void)js_call(E[13].o->v[0], 0, nullptr); } }
(void)js_mcall(E[0].o->v[0], W[590], M_none, 1, Vs({ dt_2796 }));
if (tru(E[14].o->v[0])) { (void)js_mcall(get(E[14].o->v[0], W[771], &C[1568]), W[590], M_none, 0, nullptr); }
(void)js_mcall(E[15].o->v[0], W[590], M_none, 3, Vs({ E[0].o->v[0], dt_2796, (tru(E[7].o->v[0]) ? E[16].o->v[0] : NUL_()) }));
if (tru(E[14].o->v[0])) { set(get(E[14].o->v[0], W[771], &C[1570]), W[717], get(E[0].o->v[0], W[717], &C[1569]), &C[1571]);
set(get(E[14].o->v[0], W[771], &C[1573]), W[668], get(E[0].o->v[0], W[668], &C[1572]), &C[1574]);
set(get(E[14].o->v[0], W[771], &C[1576]), W[83], get(E[0].o->v[0], W[83], &C[1575]), &C[1577]); }
V to_2797 = js_call(E[17].o->v[0], 0, nullptr); (void)to_2797;
float k_2798 = mn((float)(1), (num(dt_2796) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[8].o->v[0], W[68], &C[1578]), 1.5f))))) || (!eq(idx(E[18].o->v[0], 0), get(E[0].o->v[0], W[563], &C[1579])))) ? 9 : 4)))); (void)k_2798;
if (!tru(E[19].o->v[0])) { bset(E[19].o, ({ V t_2878 = js_objlit(nullptr, nullptr, 0); js_assign(t_2878, to_2797); t_2878; })); } else { set(E[19].o->v[0], W[769], val(expf(num(js_call(E[20].o->v[0], 3, Vs({ N(logf(num(get(E[19].o->v[0], W[769], &C[1580])))), N(logf(num(get(to_2797, W[769], &C[1581])))), N(k_2798) }))))), &C[1582]);
set(E[19].o->v[0], W[420], js_call(E[20].o->v[0], 3, Vs({ get(E[19].o->v[0], W[420], &C[1583]), get(to_2797, W[420], &C[1584]), N(k_2798) })), &C[1585]);
set(E[19].o->v[0], W[430], js_call(E[20].o->v[0], 3, Vs({ get(E[19].o->v[0], W[430], &C[1586]), get(to_2797, W[430], &C[1587]), N(k_2798) })), &C[1588]); }
return UNDEF;
}
static V w403(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b403(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b405(V *E, V n_2823) {
return js_objlit(KT[292], Vs({ n_2823, ({ auto t_2882 = ({ auto t_2883 = B(eq(n_2823, S(W[29]))); tru(t_2883) ? get(js_call(E[0].o->v[0], 0, nullptr), W[235], &C[1619]) : t_2883; }); tru(t_2882) ? t_2882 : idx(get(E[1].o->v[0], W[403], &C[1620]), n_2823); }) }), 2);
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b406(V *E, V l_2824) {
return js_add(get(js_mcall(E[0].o->v[0], W[815], M_measureText, 1, Vs({ get(l_2824, W[72], &C[1623]) })), W[816], &C[1624]), (0.12f * num(E[1].o->v[0])));
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b407(V s_2825, V v_2826) {
return js_add(s_2825, v_2826);
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:87 */
static V b408(V *E, float v_2827, V i_2828) {
setidx(E[0], i_2828, val((v_2827 * num(E[1]))));
return UNDEF;
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:88 */
static V b409(V *E, V l_2829, V i_2830) {
V mid_2831 = js_add(E[0].o->v[0], (num(idx(E[1], i_2830)) / (float)(2))); (void)mid_2831;
bool on_2832 = eq(get(l_2829, W[653], &C[1626]), E[2].o->v[0]); (void)on_2832;
if ((on_2832)) { (void)js_mcall(E[3].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[712], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[59], &C[1627])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_2830), N((num(get(E[6].o->v[0], W[59], &C[1628])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[59], &C[1629])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[649], S(W[817]), &C[1630]);
(void)js_mcall(E[3].o->v[0], W[650], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[712], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[59], &C[1631])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_2830), N((num(get(E[6].o->v[0], W[59], &C[1632])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[59], &C[1633])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[649], S(W[813]), &C[1634]);
(void)js_mcall(E[3].o->v[0], W[650], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_2829, W[72], &C[1635]), js_add(E[4].o->v[0], mid_2831), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_2832) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[431], M_push, 1, Vs({ js_objlit(KT[293], Vs({ get(l_2829, W[653], &C[1636]), mid_2831, N(num(E[5])), idx(E[1], i_2830) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_2830), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:77 */
static V b404(V *E, V ctx_2799) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_2799);
(void)js_mcall(E[2].o->v[0], W[659], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[704], M_clip, 0, nullptr);
set(E[2].o->v[0], W[649], E[4].o->v[0], &C[1589]);
(void)js_mcall(E[2].o->v[0], W[709], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
float dy_2800 = ((tru(E[5].o->v[0]) && (eq(get(E[5].o->v[0], W[795], &C[1590]), S(W[430])))) ? ((num(idx(get(E[5].o->v[0], W[794], &C[1591]), 1)) - num(idx(get(E[5].o->v[0], W[445], &C[1592]), 1))) * 0.45f) : (float)(0)); (void)dy_2800;
V c_2801 = ({ V t_2879 = js_objlit(nullptr, nullptr, 0); js_assign(t_2879, E[0].o->v[0]); js_put(t_2879, W[430], js_add(get(E[0].o->v[0], W[430], &C[1593]), dy_2800)); t_2879; }); (void)c_2801;
bool moves_2802 = eq(get(js_call(E[6].o->v[0], 0, nullptr), W[75], &C[1594]), S(W[42])); (void)moves_2802;
if (((tru(E[7].o->v[0]) && tru(js_call(E[8].o->v[0], 0, nullptr))) && tru(E[9].o->v[0]))) { (void)js_mcall(E[10].o->v[0], W[778], M_none, 3, Vs({ E[2].o->v[0], E[11].o->v[0], ({ V t_2880 = js_objlit(nullptr, nullptr, 0); js_assign(t_2880, c_2801); js_put(t_2880, W[420], js_add(get(c_2801, W[420], &C[1595]), E[7].o->v[0])); t_2880; }) }));
(void)js_mcall(E[10].o->v[0], W[778], M_none, 3, Vs({ E[2].o->v[0], get(E[9].o->v[0], W[771], &C[1596]), ({ V t_2881 = js_objlit(nullptr, nullptr, 0); js_assign(t_2881, c_2801); js_put(t_2881, W[420], N((num(js_add(get(c_2801, W[420], &C[1597]), E[7].o->v[0])) - (sgn(num(E[7].o->v[0])) * num(js_call(E[12].o->v[0], 0, nullptr)))))); t_2881; }) })); } else { (void)js_mcall(E[10].o->v[0], W[778], M_none, 4, Vs({ E[2].o->v[0], E[11].o->v[0], c_2801, (((tru(E[7].o->v[0]) && tru(E[9].o->v[0])) && !(moves_2802)) ? js_objlit(KT[291], Vs({ get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1598]), get(E[9].o->v[0], W[771], &C[1599]), E[7].o->v[0], js_call(E[12].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_2803 = (((num(E[14].o->v[0]) > (float)(0))) ? js_call(E[15].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[16].o->v[0], W[68], &C[1600])) - num(E[14].o->v[0])) * (float)(5)))) })) : (((moves_2802) && !tru(E[5].o->v[0])) ? js_call(E[15].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[17].o->v[0]) - 1.6f) * 2.5f))) })) : N((float)(1)))); (void)a_2803;
V sx_2804 = ((moves_2802) ? E[7].o->v[0] : N((num(E[7].o->v[0]) * 0.5f))); (void)sx_2804;
float fade_2805 = (num(js_call(E[15].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[7].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(E[18].o->v[0])); (void)fade_2805;
float up_2806 = (((-((float)(1) - num(a_2803))) * 0.36f) * num(E[3].o->v[0])); (void)up_2806;
if (((num(a_2803) > (float)(0)))) { (void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[57], &C[1601])) * num(E[3].o->v[0]))), up_2806), N((num(get(E[16].o->v[0], W[56], &C[1602])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[649], E[19].o->v[0], &C[1603]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr);
(void)js_call(E[20].o->v[0], 7, Vs({ get(js_call(E[6].o->v[0], 0, nullptr), W[233], &C[1604]), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[52], &C[1605])) * num(E[3].o->v[0]))), up_2806), N((num(get(E[16].o->v[0], W[53], &C[1606])) * num(E[3].o->v[0]))), N((float)(650)), E[4].o->v[0], E[18].o->v[0] }));
(void)js_call(E[20].o->v[0], 7, Vs({ js_call(E[21].o->v[0], 0, nullptr), js_add(E[3].o->v[0], sx_2804), js_add(js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[54], &C[1607])) * num(E[3].o->v[0]))), up_2806), N((num(get(E[16].o->v[0], W[55], &C[1608])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N((fade_2805 * 0.9f)) })); }
{ V X_2807 = js_add(E[3].o->v[0], (num(idx(get(E[16].o->v[0], W[43], &C[1609]), 0)) * num(E[3].o->v[0]))); (void)X_2807;
V Y_2808 = js_add(E[3].o->v[0], (num(idx(get(E[16].o->v[0], W[43], &C[1610]), 1)) * num(E[3].o->v[0]))); (void)Y_2808;
float q_2809 = (num(get(E[16].o->v[0], W[65], &C[1611])) * num(E[3].o->v[0])); (void)q_2809;
float a0_2810 = ((-0.9f) + (6.283f * num(js_call(E[22].o->v[0], 1, Vs({ E[23].o->v[0] }))))); (void)a0_2810;
float a1_2811 = (a0_2810 + 5.1f); (void)a1_2811;
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[712], M_roundRect, 5, Vs({ N((num(X_2807) - (0.16f * num(E[3].o->v[0])))), N((num(Y_2808) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[649], S(W[813]), &C[1612]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr);
set(E[2].o->v[0], W[647], E[19].o->v[0], &C[1613]);
set(E[2].o->v[0], W[646], val((0.022f * num(E[3].o->v[0]))), &C[1614]);
set(E[2].o->v[0], W[730], S(W[731]), &C[1615]);
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ X_2807, Y_2808, N(q_2809), N(a0_2810), N(a1_2811) }));
(void)js_mcall(E[2].o->v[0], W[648], M_stroke, 0, nullptr);
V ex_2812 = js_add(X_2807, (q_2809 * cosf(a1_2811))); (void)ex_2812;
V ey_2813 = js_add(Y_2808, (q_2809 * sinf(a1_2811))); (void)ey_2813;
float z_2814 = (0.62f * q_2809); (void)z_2814;
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[643], M_moveTo, 2, Vs({ js_add(ex_2812, (z_2814 * cosf((a1_2811 - 2.5f)))), js_add(ey_2813, (z_2814 * sinf((a1_2811 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[644], M_lineTo, 2, Vs({ ex_2812, ey_2813 }));
(void)js_mcall(E[2].o->v[0], W[644], M_lineTo, 2, Vs({ js_add(ex_2812, (z_2814 * cosf((a1_2811 - 0.75f)))), js_add(ey_2813, (z_2814 * sinf((a1_2811 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[648], M_stroke, 0, nullptr);
(void)js_call(E[20].o->v[0], 6, Vs({ get(E[24].o->v[0], W[43], &C[1616]), X_2807, js_add(Y_2808, (0.155f * num(E[3].o->v[0]))), N((num(get(E[16].o->v[0], W[66], &C[1617])) * num(E[3].o->v[0]))), N((float)(550)), E[19].o->v[0] })); }
bset(E[25].o, js_arr(nullptr, 0));
if ((tru(js_call(E[26].o->v[0], 0, nullptr)) && !((num(E[14].o->v[0]) > (float)(0))))) { V list_2815 = js_mcall(get(js_call(E[6].o->v[0], 0, nullptr), W[44], &C[1618]), W[81], M_map, 1, Vs({ js_fn(w405, Vs({ O(E[13].o), O(E[27].o) }), 2) })); (void)list_2815;
float px_2816 = (num(get(E[16].o->v[0], W[60], &C[1621])) * num(E[3].o->v[0])); (void)px_2816;
set(E[2].o->v[0], W[806], js_add(js_add(js_add(S(W[814]), px_2816), S(W[805])), E[28].o->v[0]), &C[1622]);
V w_2817 = js_mcall(list_2815, W[81], M_map, 1, Vs({ js_fn(w406, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_2817;
V sum0_2818 = js_add(js_mcall(w_2817, W[719], M_reduce, 2, Vs({ js_fn(w407, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_2815) - (float)(1)))); (void)sum0_2818;
float fit_2819 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_2818))); (void)fit_2819;
float sum_2820 = (num(sum0_2818) * fit_2819); (void)sum_2820;
(void)js_mcall(w_2817, W[721], M_forEach, 1, Vs({ js_fn(w408, Vs({ w_2817, val(fit_2819) }), 2) }));
Obj *x_2821 = box(val(((-sum_2820) / (float)(2))));
float y_2822 = (num(get(E[16].o->v[0], W[58], &C[1625])) * num(E[3].o->v[0])); (void)y_2822;
(void)js_mcall(list_2815, W[721], M_forEach, 1, Vs({ js_fn(w409, Vs({ O(x_2821), w_2817, O(E[29].o), O(E[2].o), O(E[3].o), val(y_2822), O(E[16].o), O(E[20].o), val(px_2816), val(fit_2819), O(E[4].o), O(E[19].o), O(E[25].o) }), 13) }));
if (tru(js_call(E[30].o->v[0], 0, nullptr))) { V C_2833 = js_call(E[31].o->v[0], 0, nullptr); (void)C_2833;
V n_2834 = js_add(idx(idx(get(E[11].o->v[0], W[563], &C[1637]), get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1638])), js_call(E[32].o->v[0], 0, nullptr)), E[33].o->v[0]); (void)n_2834;
V y_2835 = js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[61], &C[1639])) * num(E[3].o->v[0]))); (void)y_2835;
{ int i_2836 = 0; (void)i_2836; for (; (((float)(i_2836) < js_len(C_2833))); i_2836++) { float d_2837 = (((((float)(i_2836) - num(n_2834)) * (float)(36)) * num(E[3].o->v[0])) / (float)(180)); (void)d_2837;
float k_2838 = expf(((-powr(((float)(i_2836) - num(n_2834)), (float)(2))) * 1.2f)); (void)k_2838;
if (((fabsf(d_2837) > (0.8f * num(E[3].o->v[0]))))) { continue; }
float r_2839 = ((((float)(13) + ((float)(7) * k_2838)) * num(E[3].o->v[0])) / (float)(180)); (void)r_2839;
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ js_add(E[3].o->v[0], d_2837), y_2835, N((r_2839 + ((2.5f * num(E[3].o->v[0])) / (float)(180)))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[649], E[4].o->v[0], &C[1640]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ js_add(E[3].o->v[0], d_2837), y_2835, N(r_2839), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[649], ({ auto t_2884 = idx(C_2833, i_2836); tru(t_2884) ? t_2884 : js_mcall(E[27].o->v[0], W[409], M_none, 3, Vs({ get(E[11].o->v[0], W[563], &C[1641]), get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1642]), E[29].o->v[0] })); }), &C[1643]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr); } } } else { if ((!eq(E[29].o->v[0], S(W[22])))) { V v_2840 = idx(idx(get(E[11].o->v[0], W[563], &C[1644]), get(js_call(E[13].o->v[0], 0, nullptr), W[75], &C[1645])), E[29].o->v[0]); (void)v_2840;
V t_2885 = idx(get(E[27].o->v[0], W[404], &C[1646]), E[29].o->v[0]); V e0_2841 = idx(t_2885, 0); (void)e0_2841; V e1_2842 = idx(t_2885, 1); (void)e1_2842;
float w_2843 = (0.42f * num(E[3].o->v[0])); (void)w_2843;
V y_2844 = js_add(E[3].o->v[0], (num(get(E[16].o->v[0], W[62], &C[1647])) * num(E[3].o->v[0]))); (void)y_2844;
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[712], M_roundRect, 5, Vs({ N((num(E[3].o->v[0]) - (0.74f * num(E[3].o->v[0])))), N((num(y_2844) - (0.1f * num(E[3].o->v[0])))), N((1.48f * num(E[3].o->v[0]))), N((0.2f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[649], S(W[818]), &C[1648]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr);
set(E[2].o->v[0], W[730], S(W[731]), &C[1649]);
set(E[2].o->v[0], W[646], val((0.028f * num(E[3].o->v[0]))), &C[1650]);
set(E[2].o->v[0], W[647], S(W[819]), &C[1651]);
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[643], M_moveTo, 2, Vs({ N((num(E[3].o->v[0]) - w_2843)), y_2844 }));
(void)js_mcall(E[2].o->v[0], W[644], M_lineTo, 2, Vs({ js_add(E[3].o->v[0], w_2843), y_2844 }));
(void)js_mcall(E[2].o->v[0], W[648], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[647], E[19].o->v[0], &C[1652]);
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[643], M_moveTo, 2, Vs({ N((num(E[3].o->v[0]) - w_2843)), y_2844 }));
(void)js_mcall(E[2].o->v[0], W[644], M_lineTo, 2, Vs({ N(((num(E[3].o->v[0]) - w_2843) + (((float)(2) * w_2843) * num(v_2840)))), y_2844 }));
(void)js_mcall(E[2].o->v[0], W[648], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ N(((num(E[3].o->v[0]) - w_2843) + (((float)(2) * w_2843) * num(v_2840)))), y_2844, N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[649], E[19].o->v[0], &C[1653]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr);
(void)js_call(E[20].o->v[0], 6, Vs({ e0_2841, N(((num(E[3].o->v[0]) - w_2843) - (0.16f * num(E[3].o->v[0])))), y_2844, N((0.066f * num(E[3].o->v[0]))), N((float)(500)), E[19].o->v[0] }));
(void)js_call(E[20].o->v[0], 6, Vs({ e1_2842, js_add(js_add(E[3].o->v[0], w_2843), (0.16f * num(E[3].o->v[0]))), y_2844, N((0.066f * num(E[3].o->v[0]))), N((float)(500)), E[19].o->v[0] })); } } }
if ((!eq(get(E[34].o->v[0], W[820], &C[1654]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[642], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[651], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[649], E[19].o->v[0], &C[1655]);
(void)js_mcall(E[2].o->v[0], W[650], M_fill, 0, nullptr);
(void)js_call(E[20].o->v[0], 6, Vs({ ({ auto t_2886 = get(E[34].o->v[0], W[651], &C[1656]); tru(t_2886) ? t_2886 : S(W[821]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w404(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b404(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b369(V *E, V m_2732) {
return (eq(get(m_2732, W[441], &C[1672]), E[0]));
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b368(V *E, V n_2731) {
return js_mcall(get(E[0].o->v[0], W[545], &C[1671]), W[80], M_filter, 1, Vs({ js_fn(w369, Vs({ n_2731 }), 1) }));
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b370(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E)); }
/* part, avatar-round.js:11 */
static V b371(V *E) {
return idx(get(E[0].o->v[0], W[401], &C[1677]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E)); }
/* isPart, avatar-round.js:11 */
static bool b372(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[401], &C[1678])))));
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E)); }
/* tell, avatar-round.js:11 */
static V b373(V *E) {
return ({ auto t_2896 = get(E[0].o->v[0], W[414], &C[1679]); tru(t_2896) ? js_mcall(E[0].o->v[0], W[414], M_none, 1, Vs({ E[1].o->v[0] })) : t_2896; });
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E)); }
/* moveOf, avatar-round.js:15 */
static V b374(V *E, float i_2733) {
return (((i_2733 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[547], M_none, 1, Vs({ N(((i_2733 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_2733 + js_len(E[0])), js_len(E[0]))));
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b375(V *E, float i_2734) {
return (((i_2734 < (float)(0))) ? (i_2734 + js_len(E[0])) : i_2734);
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b376(V *E, float i_2735) {
while (((js_len(E[0].o->v[0]) <= i_2735))) { (void)js_mcall(E[0].o->v[0], W[431], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[43], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_2735);
return UNDEF;
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376(E, (n > 0 ? num(A[0]) : NAN))); }
/* start, avatar-round.js:26 */
static V b381(V *E, V m_2743) {
(void)js_mcall(get(js_global("window"), W[788], &C[1680]), W[786], M_none, 2, Vs({ E[0].o->v[0], m_2743 }));
return UNDEF;
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:36 */
static V b386(V *E, V p_2749) {
return js_arr(Vs({ N(((num(js_add(idx(p_2749, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[420], &C[1681]))) / num(get(E[1].o->v[0], W[769], &C[1682])))), N((((num(get(E[1].o->v[0], W[430], &C[1683])) - num(idx(p_2749, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[769], &C[1684])))) }), 2);
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:37 */
static V b387(V *E) {
return idx(js_objlit(KT[295], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1685]));
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387(E)); }
/* WIDE, avatar-round.js:37 */
static float b388(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388(E)); }
/* colors, avatar-round.js:37 */
static V b389(V *E) {
return js_mcall(E[0].o->v[0], W[408], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389(E)); }
/* isColor, avatar-round.js:37 */
static bool b390(V *E) {
return ((eq(E[0].o->v[0], S(W[29]))) || (eq(E[0].o->v[0], S(W[30]))));
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390(E)); }
/* cKey, avatar-round.js:37 */
static V b391(V *E) {
return ((eq(E[0].o->v[0], S(W[30]))) ? S(W[72]) : S(W[71]));
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391(E)); }
/* aim, avatar-round.js:53 */
static V b396(V *E, V p_2774) {
float n_2775 = ({ auto t_2897 = ({ V t_2898 = ({ V t_2899 = js_arr(nullptr, 0); js_push_all(t_2899, p_2774); t_2899; }); js_hypot(t_2898.o->n, t_2898.o->v); }); tru(t_2897) ? t_2897 : (float)(1); }); (void)n_2775;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_2774, 0)) / mx(n_2775, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_2774, 1)) / mx(n_2775, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* name, avatar-round.js:64 */
static V b401(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1686]), S(W[39]))) ? (tru(E[1].o->v[0]) ? js_add(js_add(get(E[2].o->v[0], W[41], &C[1687]), S(W[804])), E[1].o->v[0]) : get(E[2].o->v[0], W[40], &C[1688])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1689]), S(W[42]))) ? get(js_call(E[3].o->v[0], 1, Vs({ E[4].o->v[0] })), W[233], &C[1690]) : idx(get(js_call(E[5].o->v[0], 0, nullptr), W[76], &C[1691]), get(idx(get(E[6].o->v[0], W[563], &C[1692]), get(js_call(E[5].o->v[0], 0, nullptr), W[75], &C[1693])), W[70], &C[1694]))));
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E)); }
/* a function, avatar-round.js:95 */
static V b410(V *E) {
return get(E[0].o->v[0], W[563], &C[1695]);
return UNDEF;
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410(E)); }
/* a function, avatar-round.js:95 */
static V b411(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[75], &C[1696]);
return UNDEF;
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411(E)); }
/* a function, avatar-round.js:95 */
static V b412(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412(E)); }
/* a function, avatar-round.js:95 */
static V b413(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[75], &C[1697]);
return UNDEF;
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413(E)); }
/* a function, avatar-round.js:96 */
static V b414(V *E, V av_2845) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_2845 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[75], &C[1698]), S(W[39])))) { bset(E[3].o, js_arr(Vs({ av_2845 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:96 */
static bool b416(V *E, V s_2848) {
return (eq(get(s_2848, W[75], &C[1699]), E[0]));
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:96 */
static V b415(V *E, V id_2846, V a_2847) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 2, Vs({ js_mcall(E[2].o->v[0], W[793], M_findIndex, 1, Vs({ js_fn(w416, Vs({ id_2846 }), 1) })), a_2847 }));
return UNDEF;
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:97 */
static bool b418(V *E, V m_2850) {
return (eq(get(m_2850, W[75], &C[1701]), E[0]));
}
static V w418(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b418(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:97 */
static V b417(V *E, V id_2849) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[75], &C[1700]), S(W[42])))) { bset(E[2].o, val((js_len(E[3].o->v[0]) - (float)(1))));
bset(E[4].o, S(W[22]));
bset(E[5].o, val(0)); }
(void)js_call(E[6].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_2849)), S(W[438]))) ? N((num(js_add(js_len(E[7]), id_2849)) - (float)(1))) : js_mcall(E[7], W[793], M_findIndex, 1, Vs({ js_fn(w418, Vs({ id_2849 }), 1) }))) }));
return UNDEF;
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:97 */
static V b419(V *E, V v_2851) {
set(E[0].o->v[0], W[566], v_2851, &C[1702]);
return UNDEF;
}
static V w419(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b419(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:97 */
static V b420(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[233], &C[1703]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w420(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b420(E)); }
/* a function, avatar-round.js:5 */
static V b367(V p_2852) {
Obj *opt_2658 = box(p_2852); Obj *P_2659 = box(UNDEF); Obj *Y_2660 = box(UNDEF); Obj *V_2661 = box(UNDEF); Obj *M_2662 = box(UNDEF); Obj *cl_2663 = box(UNDEF); Obj *mix_2664 = box(UNDEF); Obj *soft_2665 = box(UNDEF); Obj *LIGHT_2666 = box(UNDEF); Obj *DARK_2667 = box(UNDEF); Obj *FACE_2668 = box(UNDEF); Obj *T_2669 = box(UNDEF); Obj *L_2670 = box(UNDEF); Obj *STOPS_2671 = box(UNDEF); Obj *g_2674 = box(UNDEF); Obj *B_2675 = box(UNDEF); Obj *R_2676 = box(UNDEF); Obj *at_2677 = box(UNDEF); Obj *attr_2678 = box(UNDEF); Obj *cam_2679 = box(UNDEF); Obj *down_2680 = box(UNDEF); Obj *slide_2681 = box(UNDEF); Obj *goal_2682 = box(UNDEF); Obj *tw_2683 = box(UNDEF); Obj *shown_2684 = box(UNDEF); Obj *title_2685 = box(UNDEF); Obj *moveNo_2686 = box(UNDEF); Obj *people_2687 = box(UNDEF); Obj *who_2688 = box(UNDEF); Obj *strip_2690 = box(UNDEF); Obj *words_2691 = box(UNDEF); Obj *look_2692 = box(UNDEF); Obj *clock_2693 = box(UNDEF); Obj *meet_2694 = box(UNDEF); Obj *turn_2695 = box(UNDEF); Obj *life_2696 = box(UNDEF); Obj *idle_2697 = box(UNDEF); Obj *stop_2698 = box(UNDEF); Obj *part_2699 = box(UNDEF); Obj *isPart_2700 = box(UNDEF); Obj *tell_2701 = box(UNDEF); Obj *moveOf_2702 = box(UNDEF); Obj *fix_2703 = box(UNDEF); Obj *person_2704 = box(UNDEF); Obj *beside_2705 = box(UNDEF); Obj *wear_2706 = box(UNDEF); Obj *take_2707 = box(UNDEF); Obj *play_2708 = box(UNDEF); Obj *start_2709 = box(UNDEF); Obj *go_2710 = box(UNDEF); Obj *anyone_2711 = box(UNDEF); Obj *toBody_2712 = box(UNDEF); Obj *whole_2713 = box(UNDEF); Obj *WIDE_2714 = box(UNDEF); Obj *colors_2715 = box(UNDEF); Obj *isColor_2716 = box(UNDEF); Obj *cKey_2717 = box(UNDEF); Obj *settle_2718 = box(UNDEF); Obj *aim_2722 = box(UNDEF); Obj *tap_2723 = box(UNDEF); Obj *text_2725 = box(UNDEF); Obj *name_2726 = box(UNDEF); Obj *where_2727 = box(UNDEF); Obj *step_2728 = box(UNDEF); Obj *api_2730 = box(UNDEF); bset(beside_2705, js_fn(w377, Vs({ O(stop_2698), O(who_2688), O(people_2687), O(B_2675), O(person_2704), O(part_2699), O(P_2659) }), 7)); bset(wear_2706, js_fn(w378, Vs({ O(B_2675) }), 1)); bset(take_2707, js_fn(w379, Vs({ O(stop_2698), O(play_2708), O(moveNo_2686), O(beside_2705), O(who_2688), O(wear_2706), O(shown_2684), O(tell_2701) }), 8)); bset(play_2708, js_fn(w380, Vs({ O(moveNo_2686), O(fix_2703), O(moveOf_2702), O(start_2709), O(shown_2684), O(tell_2701) }), 6)); bset(go_2710, js_fn(w382, Vs({ O(stop_2698), O(at_2677), O(cl_2663), O(STOPS_2671), O(attr_2678), O(shown_2684), O(title_2685), O(slide_2681), O(goal_2682), O(tw_2683), O(start_2709), O(moveOf_2702), O(moveNo_2686), O(B_2675), O(idle_2697), O(people_2687), O(who_2688), O(tell_2701) }), 18)); bset(anyone_2711, js_fn(w383, Vs({ O(settle_2718), O(P_2659), O(at_2677), O(attr_2678), O(slide_2681), O(tw_2683), O(shown_2684), O(title_2685), O(people_2687), O(who_2688), O(wear_2706), O(meet_2694), O(L_2670), O(turn_2695), O(B_2675), O(M_2662), O(idle_2697), O(tell_2701) }), 18)); bset(settle_2718, js_fn(w392, Vs({ O(goal_2682), O(slide_2681), O(tw_2683), O(take_2707) }), 4)); V press_2719 = js_fn(w393, Vs({ O(settle_2718), O(meet_2694), O(down_2680), O(clock_2693), O(isPart_2700), O(attr_2678), O(isColor_2716), O(B_2675), O(part_2699), O(cKey_2717), O(aim_2722) }), 11); (void)press_2719; V drag_2720 = js_fn(w394, Vs({ O(aim_2722), O(down_2680), O(clock_2693), O(B_2675), O(toBody_2712), O(attr_2678), O(beside_2705), O(slide_2681), O(stop_2698), O(whole_2713), O(tw_2683), O(Y_2660), O(isColor_2716), O(colors_2715), O(cl_2663), O(strip_2690), O(part_2699), O(cKey_2717), O(wear_2706), O(P_2659), O(tell_2701), O(R_2676) }), 22); (void)drag_2720; V end_2721 = js_fn(w395, Vs({ O(down_2680), O(B_2675), O(cl_2663), O(cam_2679), O(tap_2723), O(R_2676), O(go_2710), O(at_2677), O(attr_2678), O(strip_2690), O(slide_2681), O(beside_2705), O(goal_2682), O(WIDE_2714) }), 14); (void)end_2721; bset(tap_2723, js_fn(w397, Vs({ O(L_2670), O(R_2676), O(anyone_2711), O(words_2691), O(attr_2678), O(shown_2684), O(tell_2701), O(isColor_2716), O(isPart_2700), O(B_2675), O(part_2699), O(cKey_2717), O(colors_2715), O(wear_2706), O(P_2659), O(stop_2698), O(start_2709), O(moveOf_2702), O(moveNo_2686), O(M_2662), O(idle_2697) }), 21)); V key_2724 = js_fn(w399, Vs({ O(settle_2718), O(go_2710), O(at_2677), O(attr_2678), O(beside_2705), O(stop_2698), O(take_2707), O(tw_2683), O(Y_2660), O(B_2675), O(slide_2681), O(goal_2682), O(WIDE_2714), O(isColor_2716), O(wear_2706), O(P_2659), O(part_2699), O(cl_2663), O(cKey_2717), O(colors_2715), O(tell_2701) }), 21); (void)key_2724; bset(text_2725, js_fn(w400, Vs({ O(g_2674), O(FACE_2668) }), 2)); bset(where_2727, js_fn(w402, Vs({ O(down_2680), O(B_2675), O(meet_2694), O(stop_2698), O(isPart_2700), O(R_2676), O(V_2661), O(attr_2678) }), 8)); bset(step_2728, js_fn(w403, Vs({ O(B_2675), O(stop_2698), O(clock_2693), O(shown_2684), O(meet_2694), O(turn_2695), O(title_2685), O(down_2680), O(L_2670), O(R_2676), O(toBody_2712), O(goal_2682), O(slide_2681), O(settle_2718), O(tw_2683), O(life_2696), O(look_2692), O(where_2727), O(people_2687), O(cam_2679), O(mix_2664) }), 21)); V paint_2729 = js_fn(w404, Vs({ O(cam_2679), O(step_2728), O(g_2674), O(R_2676), O(LIGHT_2666), O(down_2680), O(stop_2698), O(slide_2681), O(whole_2713), O(tw_2683), O(V_2661), O(B_2675), O(WIDE_2714), O(part_2699), O(meet_2694), O(cl_2663), O(L_2670), O(shown_2684), O(title_2685), O(DARK_2667), O(text_2725), O(name_2726), O(soft_2665), O(turn_2695), O(T_2669), O(words_2691), O(isPart_2700), O(P_2659), O(FACE_2668), O(attr_2678), O(isColor_2716), O(colors_2715), O(cKey_2717), O(strip_2690), O(opt_2658) }), 35); (void)paint_2729; 
bset(opt_2658, ({ auto t_2887 = opt_2658->v[0]; tru(t_2887) ? t_2887 : js_objlit(nullptr, nullptr, 0); }));
bset(P_2659, get(js_global("window"), W[418], &C[1657]));
bset(Y_2660, get(js_global("window"), W[641], &C[1658]));
bset(V_2661, get(js_global("window"), W[399], &C[1659]));
bset(M_2662, get(js_global("window"), W[549], &C[1660]));
V t_2888 = Y_2660->v[0]; bset(cl_2663, get(t_2888, W[638], &C[1661])); bset(mix_2664, get(t_2888, W[637], &C[1662])); bset(soft_2665, get(t_2888, W[639], &C[1663]));
bset(LIGHT_2666, get(V_2661->v[0], W[784], &C[1664]));
bset(DARK_2667, get(V_2661->v[0], W[783], &C[1665]));
bset(FACE_2668, S(W[822]));
bset(T_2669, ({ V t_2892 = js_objlit(nullptr, nullptr, 0); js_put(t_2892, W[39], S(W[8])); js_put(t_2892, W[40], S(W[9])); js_put(t_2892, W[41], S(W[10])); js_put(t_2892, W[42], S(W[11])); js_put(t_2892, W[43], S(W[12])); js_assign(t_2892, get(opt_2658->v[0], W[48], &C[1666])); t_2892; }));
bset(L_2670, ({ V t_2893 = js_objlit(nullptr, nullptr, 0); js_put(t_2893, W[52], N((-0.87f))); js_put(t_2893, W[53], N(0.084f)); js_put(t_2893, W[54], N((-0.755f))); js_put(t_2893, W[55], N(0.076f)); js_put(t_2893, W[56], N(1.82f)); js_put(t_2893, W[57], N((-2.49f))); js_put(t_2893, W[58], N(0.645f)); js_put(t_2893, W[59], N(0.146f)); js_put(t_2893, W[60], N(0.074f)); js_put(t_2893, W[61], N(0.43f)); js_put(t_2893, W[62], N(0.44f)); js_put(t_2893, W[63], N((float)(360))); js_put(t_2893, W[64], N(0.5f)); js_put(t_2893, W[43], js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2)); js_put(t_2893, W[65], N(0.07f)); js_put(t_2893, W[66], N(0.068f)); js_put(t_2893, W[67], N(0.2f)); js_put(t_2893, W[68], N(1.8f)); js_assign(t_2893, get(opt_2658->v[0], W[668], &C[1667])); t_2893; }));
bset(STOPS_2671, ({ V t_2894 = js_arr(nullptr, 0); js_push(t_2894, js_objlit(KT[294], Vs({ S(W[39]), get(T_2669->v[0], W[39], &C[1668]), js_arr(Vs({ S(W[231]) }), 1), js_arr(Vs({ S(W[22]) }), 1) }), 4)); js_push_all(t_2894, get(P_2659->v[0], W[401], &C[1669])); js_push(t_2894, js_objlit(KT[294], Vs({ S(W[42]), get(T_2669->v[0], W[42], &C[1670]), js_arr(Vs({ S(W[231]) }), 1), js_arr(Vs({ S(W[22]) }), 1) }), 4)); t_2894; }));
V ORDER_2672 = js_arr(Vs({ S(W[440]), S(W[469]), S(W[489]), S(W[484]), S(W[449]) }), 5); (void)ORDER_2672;
V MOVES_2673 = js_mcall(ORDER_2672, W[168], M_flatMap, 1, Vs({ js_fn(w368, Vs({ O(M_2662) }), 1) })); (void)MOVES_2673;
bset(g_2674, NUL_());
bset(B_2675, js_mcall(Y_2660->v[0], W[625], M_none, 1, Vs({ ({ auto t_2895 = get(opt_2658->v[0], W[49], &C[1673]); tru(t_2895) ? t_2895 : js_mcall(P_2659->v[0], W[411], M_none, 0, nullptr); }) })));
bset(R_2676, val(180));
bset(at_2677, ((eq(get(opt_2658->v[0], W[588], &C[1674]), UNDEF)) ? N((float)(1)) : get(opt_2658->v[0], W[588], &C[1675])));
bset(attr_2678, S(W[22]));
bset(cam_2679, NUL_());
bset(down_2680, NUL_());
bset(slide_2681, val(0));
bset(goal_2682, NUL_());
bset(tw_2683, NUL_());
bset(shown_2684, val(0));
bset(title_2685, val(1));
bset(moveNo_2686, val(0));
bset(people_2687, js_arr(Vs({ NUL_() }), 1));
bset(who_2688, val(0));
int last_2689 = 0; (void)last_2689;
bset(strip_2690, val(0));
bset(words_2691, js_arr(nullptr, 0));
bset(look_2692, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_2693, val(0));
bset(meet_2694, val(0));
bset(turn_2695, val(0));
bset(life_2696, js_mcall(get(js_global("window"), W[788], &C[1676]), W[787], M_none, 0, nullptr));
bset(idle_2697, js_mcall(M_2662->v[0], W[546], M_none, 1, Vs({ S(W[447]) })));
bset(stop_2698, js_fn(w370, Vs({ O(STOPS_2671), O(at_2677) }), 2));
bset(part_2699, js_fn(w371, Vs({ O(P_2659), O(at_2677) }), 2));
bset(isPart_2700, js_fn(w372, Vs({ O(at_2677), O(P_2659) }), 2));
bset(tell_2701, js_fn(w373, Vs({ O(opt_2658), O(api_2730) }), 2));
(void)js_mcall(B_2675->v[0], W[581], M_none, 1, Vs({ idle_2697->v[0] }));
(void)js_mcall(B_2675->v[0], W[590], M_none, 1, Vs({ N(0.05f) }));
bset(moveOf_2702, js_fn(w374, Vs({ MOVES_2673, O(M_2662) }), 2));
bset(fix_2703, js_fn(w375, Vs({ MOVES_2673 }), 1));
bset(person_2704, js_fn(w376, Vs({ O(people_2687), O(P_2659) }), 2));




bset(start_2709, js_fn(w381, Vs({ O(B_2675) }), 1));


bset(toBody_2712, js_fn(w386, Vs({ O(R_2676), O(cam_2679) }), 2));
bset(whole_2713, js_fn(w387, Vs({ O(stop_2698) }), 1));
bset(WIDE_2714, js_fn(w388, Vs({ O(R_2676) }), 1));
bset(colors_2715, js_fn(w389, Vs({ O(P_2659), O(part_2699), O(attr_2678) }), 3));
bset(isColor_2716, js_fn(w390, Vs({ O(attr_2678) }), 1));
bset(cKey_2717, js_fn(w391, Vs({ O(attr_2678) }), 1));




bset(aim_2722, js_fn(w396, Vs({ O(look_2692), O(R_2676) }), 2));



bset(name_2726, js_fn(w401, Vs({ O(stop_2698), O(who_2688), O(T_2669), O(moveOf_2702), O(moveNo_2686), O(part_2699), O(B_2675) }), 7));



bset(api_2730, ({ V t_2900 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w410, Vs({ O(B_2675) }), 1); g_.t = T_GET; js_put(t_2900, W[49], g_); } { V g_ = js_fn(w411, Vs({ O(stop_2698) }), 1); g_.t = T_GET; js_put(t_2900, W[823], g_); } { V g_ = js_fn(w412, Vs({ O(attr_2678) }), 1); g_.t = T_GET; js_put(t_2900, W[824], g_); } { V g_ = js_fn(w413, Vs({ O(moveOf_2702), O(moveNo_2686) }), 2); g_.t = T_GET; js_put(t_2900, W[42], g_); } js_put(t_2900, W[825], MOVES_2673); js_put(t_2900, W[73], B_2675->v[0]); js_put(t_2900, W[580], js_fn(w414, Vs({ O(settle_2718), O(wear_2706), O(stop_2698), O(people_2687), O(tell_2701) }), 5)); js_put(t_2900, W[826], js_fn(w415, Vs({ O(settle_2718), O(go_2710), O(STOPS_2671) }), 3)); js_put(t_2900, W[827], anyone_2711->v[0]); js_put(t_2900, W[581], js_fn(w417, Vs({ O(settle_2718), O(stop_2698), O(at_2677), O(STOPS_2671), O(attr_2678), O(title_2685), O(play_2708), MOVES_2673 }), 8)); js_put(t_2900, W[566], js_fn(w419, Vs({ O(B_2675) }), 1)); js_put(t_2900, W[828], press_2719); js_put(t_2900, W[591], drag_2720); js_put(t_2900, W[829], end_2721); js_put(t_2900, W[830], aim_2722->v[0]); js_put(t_2900, W[831], key_2724); js_put(t_2900, W[590], step_2728->v[0]); js_put(t_2900, W[791], paint_2729); { V g_ = js_fn(w420, Vs({ O(stop_2698), O(name_2726) }), 2); g_.t = T_GET; js_put(t_2900, W[46], g_); } t_2900; }));
return api_2730->v[0];
return UNDEF;
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s421(void) {
set(js_global("window"), W[832], js_fn(w367, nullptr, 0), &C[1704]);

}
/* kept, circle-avatar.js:6 */
static V b424(V *E) {
{ return js_mcall(get(js_global("window"), W[418], &C[1717]), W[417], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[834], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w424(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b424(E)); }
/* keep, circle-avatar.js:6 */
static V b425(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[835], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[418], &C[1718]), W[416], M_none, 1, Vs({ get(E[1].o->v[0], W[49], &C[1719]) })) })); }
return UNDEF;
}
static V w425(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b425(E)); }
/* open, circle-avatar.js:7 */
static V b426(V *E) {
return ({ auto t_2935 = E[0].o->v[0]; tru(t_2935) ? t_2935 : ({ auto t_2936 = js_mcall(js_global("window"), W[832], M_none, 1, Vs({ js_objlit(KT[296], Vs({ ({ auto t_2937 = js_call(E[1], 0, nullptr); tru(t_2937) ? t_2937 : js_mcall(get(js_global("window"), W[418], &C[1720]), W[411], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3] }), 5) })); bset(E[0].o, t_2936); t_2936; }); });
}
static V w426(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b426(E)); }
/* at, circle-avatar.js:7 */
static V b427(V *E, float x_2912, float y_2913) {
V t_2938 = js_mcall(E[0], W[836], M_none, 0, nullptr); V cx_2914 = get(t_2938, W[837], &C[1721]); (void)cx_2914; V cy_2915 = get(t_2938, W[838], &C[1722]); (void)cy_2915; V R_2916 = get(t_2938, W[425], &C[1723]); (void)R_2916;
return js_arr(Vs({ N((((x_2912 - num(cx_2914)) / num(R_2916)) * (float)(180))), N((((y_2913 - num(cy_2915)) / num(R_2916)) * (float)(180))) }), 2);
return UNDEF;
}
static V w427(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b427(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b429(V *E, V x_2917, float cx_2918, float cy_2919, float R_2920) {
(void)js_mcall(x_2917, W[659], M_save, 0, nullptr);
(void)js_mcall(x_2917, W[660], M_translate, 2, Vs({ N((cx_2918 - R_2920)), N((cy_2919 - R_2920)) }));
(void)js_mcall(x_2917, W[662], M_scale, 2, Vs({ N((R_2920 / (float)(180))), N((R_2920 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[791], M_none, 1, Vs({ x_2917 }));
(void)js_mcall(x_2917, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w429(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b429(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b431(V *E, V p_2923, V q_2924) {
return js_mcall(E[0].o->v[0], W[591], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_2923, q_2924 })) }));
}
static V w431(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b431(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b432(V *E) {
(void)js_mcall(E[0].o->v[0], W[829], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w432(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b432(E)); }
/* a function, circle-avatar.js:10 */
static V b430(V *E, V x_2921, V y_2922) {
(void)({ V t_2942 = js_call(E[0], 0, nullptr); js_mcall(t_2942, W[828], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_2921, y_2922 })) })); });
return js_objlit(KT[297], Vs({ js_fn(w431, Vs({ O(E[2].o), E[1] }), 2), js_fn(w432, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w430(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b430(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b433(V *E, V dt_2925) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[590], M_none, 1, Vs({ dt_2925 }));
return (true);
return 0;
}
static V w433(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b433(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b434(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[829], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w434(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b434(E)); }
/* page, circle-avatar.js:8 */
static V b428(V *E) {
return js_objlit(KT[298], Vs({ B(true), S(W[167]), B(true), js_arr(nullptr, 0), js_fn(w429, Vs({ E[0] }), 1), js_fn(w430, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w433, Vs({ E[0] }), 1), js_fn(w434, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w428(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b428(E)); }
/* a function, circle-avatar.js:13 */
static bool b436(V *E, V dt_2928) {
(void)js_mcall(E[0], W[590], M_none, 1, Vs({ dt_2928 }));
return (true);
return 0;
}
static V w436(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b436(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:13 */
static V b437(V *E, V x_2929, float cx_2930, float cy_2931, float R_2932) {
(void)js_mcall(x_2929, W[659], M_save, 0, nullptr);
(void)js_mcall(x_2929, W[660], M_translate, 2, Vs({ N((cx_2930 - R_2932)), N((cy_2931 - R_2932)) }));
(void)js_mcall(x_2929, W[662], M_scale, 2, Vs({ N((R_2932 / (float)(180))), N((R_2932 / (float)(180))) }));
(void)js_mcall(E[0], W[791], M_none, 3, Vs({ x_2929, js_mcall(E[1], W[844], M_none, 0, nullptr), js_mcall(E[1], W[845], M_none, 0, nullptr) }));
(void)js_mcall(x_2929, W[663], M_restore, 0, nullptr);
return UNDEF;
}
static V w437(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b437(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:13 */
static V b438() {

return UNDEF;
}
static V w438(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b438()); }
/* stage, circle-avatar.js:13 */
static V b435(V *E) {
V own_2926 = ({ auto t_2943 = js_call(E[0], 0, nullptr); tru(t_2943) ? t_2943 : js_mcall(get(js_global("window"), W[418], &C[1724]), W[411], M_none, 0, nullptr); }); (void)own_2926;
(void)js_mcall(E[1], W[843], M_none, 1, Vs({ js_mcall(js_global("window"), W[789], M_none, 1, Vs({ own_2926 })) }));
V S_2927 = js_mcall(js_global("window"), W[792], M_none, 1, Vs({ js_objlit(KT[299], Vs({ own_2926, js_mcall(E[1], W[39], M_none, 0, nullptr), js_mcall(E[1], W[790], M_none, 0, nullptr), js_mcall(E[1], W[237], M_none, 0, nullptr) }), 4) })); (void)S_2927;
return js_objlit(KT[300], Vs({ js_fn(w436, Vs({ S_2927 }), 1), js_fn(w437, Vs({ S_2927, E[1] }), 2), js_fn(w438, nullptr, 0) }), 3);
return UNDEF;
}
static V w435(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b435(E)); }
/* a function, circle-avatar.js:14 */
static bool b439(V *E) {
return !!tru(js_call(E[0], 0, nullptr));
}
static V w439(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b439(E)); }
/* a function, circle-avatar.js:14 */
static V b440(V *E) {
{ return ({ auto t_2944 = js_mcall(js_global("localStorage"), W[834], M_getItem, 1, Vs({ E[0] })); tru(t_2944) ? t_2944 : S(W[167]); }); }
return UNDEF;
}
static V w440(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b440(E)); }
/* a function, circle-avatar.js:14 */
static V b441(V *E) {
return js_mcall(js_global("window"), W[789], M_none, 1, Vs({ ({ auto t_2945 = js_call(E[0], 0, nullptr); tru(t_2945) ? t_2945 : js_mcall(get(js_global("window"), W[418], &C[1725]), W[411], M_none, 0, nullptr); }) }));
}
static V w441(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b441(E)); }
/* a function, circle-avatar.js:14 */
static V b442(V *E) {
return E[0].o->v[0];
}
static V w442(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b442(E)); }
/* a function, circle-avatar.js:3 */
static V b423(V api_2901) {

V KEY_2902 = S(W[833]); (void)KEY_2902;
V T_2903 = get(get(get(get(js_global("window"), W[51], &C[1705]), W[50], &C[1706]), W[49], &C[1707]), W[48], &C[1708]); (void)T_2903;
V L_2904 = get(get(js_global("window"), W[69], &C[1709]), W[49], &C[1710]); (void)L_2904;
Obj *A_2905 = box(NUL_());
(void)({ V t_2933 = get(get(js_global("window"), W[418], &C[1711]), W[403], &C[1712]); js_assign(t_2933, get(T_2903, W[44], &C[1713])); t_2933; });
(void)({ V t_2934 = get(get(js_global("window"), W[418], &C[1714]), W[404], &C[1715]); js_assign(t_2934, get(T_2903, W[45], &C[1716])); t_2934; });
V kept_2906 = js_fn(w424, Vs({ KEY_2902 }), 1); (void)kept_2906;
V keep_2907 = js_fn(w425, Vs({ KEY_2902, O(A_2905) }), 2); (void)keep_2907;
V open_2908 = js_fn(w426, Vs({ O(A_2905), kept_2906, T_2903, L_2904 }), 4); (void)open_2908;
V at_2909 = js_fn(w427, Vs({ api_2901 }), 1); (void)at_2909;
V page_2910 = js_fn(w428, Vs({ open_2908, at_2909, O(A_2905), keep_2907 }), 4); (void)page_2910;
V stage_2911 = js_fn(w435, Vs({ kept_2906, api_2901 }), 2); (void)stage_2911;
return js_objlit(KT[302], Vs({ js_objlit(KT[301], Vs({ page_2910, stage_2911 }), 2), stage_2911, js_fn(w439, Vs({ kept_2906 }), 1), js_fn(w440, Vs({ KEY_2902 }), 1), js_fn(w441, Vs({ kept_2906 }), 1), js_fn(w442, Vs({ O(A_2905) }), 1) }), 6);
return UNDEF;
}
static V w423(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b423((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s443(void) {
set(js_global("window"), W[849], js_fn(w423, nullptr, 0), &C[1726]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 303; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s44(); s63(); s122(); s346(); s365(); s421(); s443(); }
extern const JsPart js_avatar = { WS, W, 850, G, 220, start };
