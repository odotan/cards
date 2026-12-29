/* One menu for the web app and the puck. The web app reads window.SHARED_MENU; the puck's
   build reads the JSON between the two SHARED-MENU-JSON lines below and makes its C header from it. Change a label,
   an order or a colour here, and both follow. */
/* SHARED-MENU-JSON */
window.SHARED_MENU = {
 "about": "One menu for the web app and the puck. Each screen lists its marbles in order of importance. look is [palette colour name, inverse]: false is the light colour with its ink, true is the ink colour with the light colour on it. Home is the base dark blue, so its marbles all use the light look there, where a dark marble would hardly show. A screen's own colour is the look of the marble that opened it, so no item uses its parent's look. on says which builds show it. r is the web app's marble radius (the puck sizes by order). Labels, titles and notes are written here only.",
 "palette": {
  "base": "Deep Blue",
  "order": [
   "Glacier",
   "Burgundy",
   "Deep Blue",
   "Lavender",
   "Sage",
   "Citrus",
   "Indigo",
   "Silver",
   "Starlight"
  ],
  "pairs": {
   "Glacier": [
    "#C8DDEA",
    "#1C3340"
   ],
   "Burgundy": [
    "#EAC8CF",
    "#411A23"
   ],
   "Deep Blue": [
    "#C8D3EA",
    "#1C2840"
   ],
   "Lavender": [
    "#D7C8EA",
    "#2C1C40"
   ],
   "Sage": [
    "#DBEAC8",
    "#31401C"
   ],
   "Citrus": [
    "#F0EDC2",
    "#494612"
   ],
   "Indigo": [
    "#C8CCEA",
    "#1C2040"
   ],
   "Silver": [
    "#E3E4E5",
    "#2E2C2E"
   ],
   "Starlight": [
    "#F0E4D3",
    "#2E3642"
   ]
  },
  "schemes": [
    [["#C5DEE9", "#162E37"], ["#B9E4DC", "#0C312C"], ["#E8D8B2", "#342809"], ["#F7D1B5", "#3E230C"], ["#D9DDB6", "#2A2D0D"], ["#C1E3CD", "#163022"], ["#FDCCC2", "#411F19"]],
    [["#C7DDEB", "#182D39"], ["#B6E2F0", "#072F3A"], ["#EFD5AB", "#392600"], ["#FACFB2", "#422004"], ["#DEDCAD", "#2F2B00"], ["#B4E4E2", "#043130"], ["#FECBC2", "#451C15"]],
    [["#E0D4E8", "#302536"], ["#EAD1DA", "#38232B"], ["#C9DCEC", "#1B2C3A"], ["#F3D0CD", "#3B2322"], ["#C3E0DF", "#12302F"], ["#E6D6C4", "#352716"], ["#CFDECC", "#202F1E"]],
    [["#D3DDC9", "#242E1B"], ["#F0D4B7", "#39250F"], ["#E0D9C0", "#302A15"], ["#DFD8CF", "#2E2922"], ["#FECCC1", "#411F18"], ["#C4E1D6", "#173028"], ["#DCDDB1", "#2C2C07"]],
    [["#CDDAEE", "#1F2B3B"], ["#FECAC7", "#451B1B"], ["#D3DCD0", "#262C23"], ["#C3E0E1", "#122F31"], ["#FDCEB6", "#431E09"], ["#FCC9DA", "#421B2B"], ["#F1D4B0", "#3A2506"]],
    [["#ECD5BF", "#372616"], ["#D7DCC6", "#282D18"], ["#C7E0D6", "#173027"], ["#DFD7D3", "#2F2926"], ["#F2CFD1", "#3A2325"], ["#C5DEE8", "#152E37"], ["#E9D2DE", "#37232E"]],
    [["#C8D9FE", "#1C2948"], ["#B8DFFE", "#0D2D43"], ["#AFE3F3", "#00303B"], ["#BFE0E7", "#132F34"], ["#D9D3FD", "#2A2542"], ["#B1E5E3", "#003231"], ["#CEDAEE", "#212A3C"]],
    [["#ECD1D6", "#392327"], ["#EBD4C8", "#38251A"], ["#DCD6E5", "#2C2833"], ["#DDDAC4", "#2E2B16"], ["#CBDBED", "#1D2B3B"], ["#CBDFD0", "#1C2F22"], ["#C3E0E1", "#122F31"]],
    [["#C0DFEA", "#142E36"], ["#C5E0D6", "#163028"], ["#E0D9C3", "#302A15"], ["#F4D3AD", "#3D2400"], ["#FECCBB", "#441D10"], ["#E4DAAB", "#332A00"], ["#FECACE", "#451B20"]],
    [["#D3D5FF", "#262549"], ["#FDC9D7", "#431B28"], ["#E2D0FB", "#312144"], ["#B2E2F3", "#022F3C"], ["#FECBC4", "#451B18"], ["#F1CBED", "#3C1D39"], ["#C0DDF9", "#162C40"]],
    [["#D6D7ED", "#27283B"], ["#E3D4E1", "#312630"], ["#ECD2CD", "#3A241F"], ["#E3D8C3", "#332815"], ["#C5DEE8", "#152E37"], ["#D3DDC9", "#252E1B"], ["#C6E0D8", "#163029"]],
    [["#CCDFCF", "#1D2F21"], ["#DCD9CF", "#2C2A22"], ["#C4E0DC", "#13302D"], ["#E7D6C5", "#362717"], ["#C1DFEA", "#142E36"], ["#ECD2D3", "#3A2324"], ["#CFD9EE", "#222A3C"]],
    [["#FECBC6", "#451B1A"], ["#D5D7ED", "#26283B"], ["#D5DADC", "#272B2C"], ["#FCCEB6", "#431F09"], ["#C7DDEB", "#182D39"], ["#FCC9DA", "#431B2B"], ["#E5D2E2", "#342432"]],
    [["#D4D8ED", "#26283B"], ["#DDDAC4", "#2E2A16"], ["#FECCBE", "#411F16"], ["#C8E0D3", "#193025"], ["#F7D1B2", "#3E2309"], ["#FECAD0", "#411D24"], ["#EED3C3", "#382519"]],
    [["#DCD2FE", "#2D2246"], ["#EDD6AB", "#382700"], ["#FECCBB", "#441D10"], ["#FFC9D1", "#441A24"], ["#C4DBFE", "#162A4A"], ["#DCDDAE", "#2D2C00"], ["#EDCCF2", "#391E3D"]],
    [["#CFDAEE", "#212A3C"], ["#D9DAD6", "#2A2A27"], ["#CEDFCD", "#202F1F"], ["#E0D9C3", "#302A15"], ["#DDD5EA", "#2D2639"], ["#C3DFE1", "#122F31"], ["#E7D2E0", "#362330"]],
    [["#F6CBDF", "#3D1F2E"], ["#FECAC7", "#451B1B"], ["#FACFB2", "#422003"], ["#C4DEE7", "#142E36"], ["#EED6AB", "#382700"], ["#ECCEEE", "#362139"], ["#EAD6BC", "#352714"]],
    [["#B1E5DE", "#00322E"], ["#F6D2AE", "#3F2200"], ["#C4E0DE", "#13302E"], ["#E8D9AB", "#352900"], ["#B0E4EE", "#013038"], ["#FDCDBC", "#412014"], ["#F0D2C4", "#39241A"]],
    [["#C8DCEB", "#192D3A"], ["#FECBC3", "#441D17"], ["#E2D8C3", "#322915"], ["#F0D3C1", "#392518"], ["#FEC9D4", "#421C27"], ["#D0DECB", "#222E1D"], ["#D7D6EE", "#29273B"]],
    [["#C4DCF2", "#1A2C3B"], ["#D5DFB8", "#272D0F"], ["#C6E3C0", "#1B3017"], ["#BBE4D6", "#0F3128"], ["#B6E3E4", "#073132"], ["#E5D9B2", "#322909"], ["#D0D7F9", "#242840"]]
  ],
  "places": [2, 3, 1, 4, 5, 6, 7],
  "sets": [
    { "name": "Jonemo" },
    { "name": "Nord", "pairs": [["#D8DEE9", "#2E3440"], ["#88C0D0", "#003A46"], ["#A3BE8C", "#283917"], ["#EBCB8B", "#432F00"], ["#D08770", "#4E2113"], ["#B48EAD", "#42243D"], ["#81A1C1", "#183550"]] },
    { "name": "Catppuccin", "pairs": [["#B4BEFE", "#1E1E2E"], ["#89DCEB", "#003A42"], ["#F5C2E7", "#46263E"], ["#A6E3A1", "#153D13"], ["#F9E2AF", "#403007"], ["#FAB387", "#502605"], ["#CBA6F7", "#3D2557"]] },
    { "name": "Solarized", "pairs": [["#EEE8D5", "#002B36"], ["#C7EEE9", "#0D706A"], ["#CFE8FE", "#0367A2"], ["#E0EBBE", "#5C6A06"], ["#F5E3BD", "#7E5F08"], ["#FEDCD0", "#AE3A04"], ["#DFE3FE", "#595CAD"]] },
    { "name": "Dracula", "pairs": [["#BD93F9", "#282A36"], ["#8BE9FD", "#023A43"], ["#FF79C6", "#55183D"], ["#50FA7B", "#003F14"], ["#F1FA8C", "#343600"], ["#FFB86C", "#4A2A01"], ["#FF5555", "#520D10"]] },
    { "name": "Bitcoin", "coin": "btc", "from": "media.io/color-palette/orange-color-palette: Carrot and Charcoal UI, Papaya Lagoon, Sunset Terracotta, Neon Mandarin Night, Marmalade and Stone", "was": ["#F7931A", "#32210F"], "pairs": [["#FFF1E3", "#3A3A3A"], ["#FFE0B0", "#07575B"], ["#FFB26B", "#111111"], ["#FFD0A3", "#4B2E2A"], ["#FFD166", "#1B1B3A"], ["#A9A9A9", "#2E2E2E"]] },
    { "name": "Ethereum", "coin": "eth", "from": "media.io/color-palette/royal-blue-color-palette, media.io/color-palette/gray-white-color-palette: Vintage Porcelain, Winter Gala Lights, Heritage Navy Blend, Indigo Ink, Steel & Snow, Berry Royale", "was": ["#BD93F9", "#282A36"], "were": ["#FFFFFF", "#3C3C3D"], "pairs": [["#C7D2FE", "#2B4C9A"], ["#93C5FD", "#111827"], ["#F3EFE6", "#274C77"], ["#60A5FA", "#312E81"], ["#DFE6EE", "#22272E"], ["#FCE7F3", "#7C3AED"]] },
    { "name": "Solana", "coin": "sol", "from": "media.io/color-palette/purple-green-color-palette: Eggplant Mint Minimal, Royal Purple Emerald Luxe, Amethyst Meadow, Plum Pine Contrast, Deep Violet Chartreuse Edge, Neon Orchid Green Circuit", "was": ["#CBA6F7", "#1E1E2E"], "pairs": [["#7AE0C3", "#2A063A"], ["#F5F3FF", "#4C1D95"], ["#C4B5FD", "#0B1320"], ["#F5E6D3", "#0F4C3A"], ["#B9F500", "#2B004F"], ["#FF4DCE", "#0D0D0D"]] },
    { "name": "Litecoin", "coin": "ltc", "from": "media.io/color-palette/royal-blue-color-palette, media.io/color-palette/gray-white-color-palette: Polar Night, Winter Gala Lights, Heritage Navy Blend, Winter Linen, Indigo Ink, Soft Slate", "was": ["#D8DEE9", "#2E3440"], "pairs": [["#D9DDE1", "#515A66"], ["#93C5FD", "#111827"], ["#C2B280", "#2D2A32"], ["#F0EEE8", "#4A4946"], ["#60A5FA", "#312E81"], ["#C2C7D0", "#343A44"]] },
    { "name": "Dogecoin", "coin": "doge", "from": "media.io/color-palette/gold-color-palette: Gilded Ivory, Antique Brass, Sunlit Marigold, Slate Gold Corporate, Coastal Gold and Blue, Olive and Gold Accent", "was": ["#F6C177", "#26233A"], "pairs": [["#F5F0E6", "#3B2F2F"], ["#E0D2B2", "#6B4F3A"], ["#F7D67B", "#2D2A26"], ["#CAD2C5", "#2F3E46"], ["#E3F2FD", "#1D4E89"], ["#F1E7C8", "#3D4A2F"]] },
    { "name": "Stellar", "coin": "xlm", "from": "media.io/color-palette/black-yellow-color-palette: Taxi Stripe, Lemon Graphite, Honeyed Charcoal, Desert Bee, Cosmic Gold, Retro Arcade", "was": ["#EEE8D5", "#002B36"], "pairs": [["#FFF1A8", "#2B2B2B"], ["#E5E9F0", "#3C4048"], ["#CFA300", "#34363C"], ["#FFF3D6", "#4A3B2B"], ["#9AA3FF", "#1A1B22"], ["#FF4FD8", "#050508"]] }
  ],
  "sets_note": "Settings > Colors. Every scheme is seven pairs, each a color and its inverse, listed by their numbers. A number is a place, the same in every scheme: 1 is Home and the space around it, and places says which number each color of order takes (Silver and Starlight take 2 and 3). Jonemo is the default one, with all nine. In a coin's, pairs holds 2 to 7, from the palettes named in from; 1 is the coin's own and stands in one place only, shared/styles.js coin_colours address, which its circle on Colors, its scheme and its address page all read; the circles of 2 to 7 are light or dark in turn. was: the pair the coin's palette began with when it had nine. were: the first of its seven pairs before they changed. Nord, Catppuccin, Solarized and Dracula are the open schemes of those names",
  "note": "The default palette, in this order. A look names a colour; with another palette picked in Colors, the colour at the same place in that palette is used. The base pair is the Home screen (dark) and the space around it (light)."
 },
 "app": {
  "about": "Where the web app is (he bought jonemo.com, and johnemo.com, which forwards to it). The only place that says it: whatever names or links the app takes it from here. create: opens it at Create a wallet",
  "address": "jonemo.com",
  "create": "#create",
  "phone": { "scan": "Scan with your phone's camera", "bring": "Write it down, then bring it here", "sound": "Seed by sound", "type": "Type the words" }
 },
 "codes": {
  "about": "Over and under every code: what to scan it with. One for the web app names the circle to press there, by its own name; the others say the phone's camera. in_app: the web app's scanner was shown the code of Jonemo's own Wi-Fi, which only a phone can join",
  "wifi": "Scan with your phone's camera\nand join. Then its page opens", "wifi_big": "Scan with your phone's camera\nto join Jonemo", "page": "Pick your Wi-Fi on the phone", "page_low": "No page there? Scan with the camera", "page_big": "Now scan this with the camera", "page_big_low": "or type 192.168.4.1", "again": "Scan with the camera to try again", "wifi_again": "Try again there, or scan with the camera",
  "in_app": "That is Jonemo's Wi-Fi. Scan it with your phone's camera.",
  "watch": "Open Jonemo on your phone\nand select Scan watch key", "watch_low": "It's in I have a wallet",
  "signed": "In Jonemo on your phone\nselect Scan signed transaction", "signed_low": "Then tap Send it",
  "listen": "In Jonemo: Scan its lock, then play", "sound_test": "In Jonemo: Scan its key, then play"
 },
 "check": {
  "about": "Before a transaction is signed: what is wrong with it, a line each, over the amount",
  "open": "It came unlocked: others may have heard it", "big_fee": "The fee is over a tenth of the amount", "all_back": "All of it comes back to you", "unknown": "It also pays an address I can't read"
 },
 "wipe": {
  "about": "Before something is deleted: all of it in view, in two or three short lines. {rec} is what the voice recorder keeps, or nothing",
  "seed": "The seed is deleted from Jonemo. Keep your words on paper.",
  "card": "Everything on it is erased, the seed{rec} too. Keep your words on paper.",
  "reset_keep": "Settings go back. The seed and the SD card stay.",
  "reset_seed": "Settings go back and the seed is deleted. Keep your words on paper.",
  "reset_keep_more": "Settings go back. The seeds and the SD card stay.",
  "reset_seed_more": "Settings go back and every seed is deleted. Keep your words on paper.",
  "reset_all_more": "Settings go back. Every seed{rec} and the SD card are erased. Keep your words on paper.",
  "forget_more": "This deletes every seed kept on Jonemo. They work until Jonemo restarts or is unplugged. After that, your paper is the only copy.",
  "reset_all": "Settings go back. The seed{rec} and the SD card are erased. Keep your words on paper.",
  "rec": ", {n} recordings", "rec_one": ", 1 recording", "hold": "Hold for 3 seconds"
 },
 "middle": {
  "about": "The screens in the middle of something with a next step: making or bringing a wallet, typing words, paying, signing. The screensaver never moves their circles about, on the puck and in the web app. The light goes down and off as elsewhere. By the ids of bottom_arc.pages",
  "pages": ["create", "have", "on_puck", "on_phone", "any", "story", "type", "word", "count", "words", "mnem", "letters", "paper", "hidden", "hidorder", "hidstory", "hidkeep", "hidleave", "hidtype", "hidopen", "passphrase", "send", "sendcheck", "puckpay", "puckseed", "ready", "replace", "remove", "keyask", "factory_reset"]
 },
 "sheet": {
  "about": "The sheet with Settings comes down from the top edge over every page but these, by the web app's own ids: Settings itself, and where a finger types, turns or plays, the camera looks, something is heard or signed, or a code fills the glass. Jonemo marks its own in main/ui.c, sheet_none",
  "none": ["settings", "type", "letters", "paper", "ownword", "hidorder", "hidtype", "hidopen", "passphrase", "send", "scan", "sound_test", "puckseed", "recording", "sendcheck", "puckpay", "payqr", "watchkey", "key", "calm", "globe", "mycol", "lines", "circle", "soft", "swap", "swap_slot", "swap_people", "sim", "keyboard", "size", "practice", "carry"]
 },
 "show": {
  "about": "The words that a touch brings up over his show (js/circle-wake.js; on Jonemo main/ui.c), and the lights on Settings: under the brightness dim and unit stand before and after the seconds until it dims; on: past the last number the light stays on, beside is that one while it stands next to the last number, and never is it on Settings > Screensaver; bright, while a finger moves the arc; wake: how he wakes up, with a finger, once all this is there. The web app has only wake: the phone has its own light",
  "on": "Always on",
  "beside": "On",
  "dim": "Dims in",
  "unit": "sec",
  "never": "Never",
  "bright": "Brightness %d%%",
  "wake": "Swipe up or down to wake"
 },
 "bottom_arc": {
  "about": "The bottom arc (named by it was called the dome) at the bottom of every screen: every Back is in it, never a small circle. It slides up from below when a screen opens and shows where Back leads: that page's name, with no arrow. Home says Home in letters since 1.1.467. Before that: it was his two eyes, but he is on every screen himself, and there is never a second pair. On Home there is no arc. Coming back to a screen, it is already up.",
  "default": {
   "kind": "back",
   "label": "Back"
  },
  "rule": "Every screen has Back in its bottom arc, one screen back. The only screens without one are in no_back, each with its reason. The puck adds a Back to any screen that has neither, and its walk test (tests/host/render11/walk12.c) fails on one.",
  "no_back": [
   {
    "id": "home",
    "on": [
     "puck",
     "web"
    ],
    "why": "Home: nothing is behind it. It said Welcome there until 1.1.421; "
   },
   {
    "id": "splash",
    "on": [
     "puck"
    ],
    "why": "The opening: it goes on to Home by itself"
   },
   {
    "id": "screen_setup",
    "on": [
     "puck"
    ],
    "why": "First start: the puck needs to know which screen setting shows a picture before anything else can be seen"
   },
   {
    "id": "mic_setup",
    "on": [
     "puck"
    ],
    "why": "First start: picking the microphone, with no screen before it. From Settings > Sound it has Back"
   },
   {
    "id": "clock_setup",
    "on": [
     "puck"
    ],
    "why": "First start: the time of day, after the microphone; Next goes on. From Extras it has Back"
   },
   {
    "id": "restarting",
    "on": [
     "puck"
    ],
    "why": "After a factory reset: the puck is restarting"
   },
   {
    "id": "game",
    "on": [
     "puck",
     "web"
    ],
    "why": "The game needs the whole glass: a long press goes back to Extras, as its pop-up says"
   },
   {
    "id": "sing",
    "on": [
     "puck",
     "web"
    ],
    "why": "The game needs the whole glass: a long press goes back to Extras, as its pop-up says"
   },
   {
    "id": "ipod",
    "on": [
     "puck",
     "web"
    ],
    "why": "The wheel needs the whole glass:  A long press goes back to Extras, as its pop-up says; MENU goes back too"
   },
   {
    "id": "line",
    "on": [
     "puck",
     "web"
    ],
    "why": "His line runs from rim to rim and the words of the poem stand under it: a long press goes back to Extras, as its pop-up says"
   }
  ],
  "game_popup": "Long press to exit",
  "about_pages": "What Back's arc shows beside its arrow: where it leads. Home is the two eyes, every other page its name, never the word Back; the arc is in that page's own colour, or in its pair turned round where it would not show on this screen. A name with web or puck as its key's page id is that build's screen; a page opened by a marble of this file has the marble's words",
  "pages": {
   "home": "Home",
   "create": "Create a wallet",
   "have": "I have a wallet",
   "settings": "Settings",
   "wallet": "Your wallet",
   "addresses": "Addresses",
   "keyask": "Private key",
   "send": "Send",
   "hidden": "Hidden wallet",
   "passphrase": "Passphrase",
   "mywords": "Your words",
   "remove": "Remove",
   "another": "Another wallet",
   "wallets": "Wallets",
   "advanced": "Advanced",
   "wallet_name": "Name",
   "watch_key": "Watch key",
   "face": "Face",
   "palettes": "Colors",
   "mycol": "My colors",
   "globe": "Color globe",
   "swaps": "Trays",
   "swap": "Swap tray",
   "swap_people": "People",
   "swap_slots": "Slots",
   "swap_clicks": "Clicks",
   "swap_slot": "Slot",
   "shading": "Shading",
   "sim": "Simulator",
   "keyboard": "Keyboard",
   "sound": "Sound",
   "security": "Security",
   "extras": "Extras",
   "update": "Software update",
   "factory_reset": "Factory reset",
   "home_screen": "Add to Home Screen",
   "offline": "Offline copy",
   "sound_test": "Sound test",
   "phrase_or_seed": "Phrase or seed?",
   "why_safe": "Why it is safe",
   "verify": "Verify it",
   "practice": "Word list practice",
   "recorder": "Voice recorder",
   "video": "Make a video",
   "recordings": "Recordings",
   "recording": "Recording",
   "any": "Any text",
   "story": "Your story",
   "type": "Your own text",
   "word": "Change a word",
   "count": "How many words?",
   "words": "Your words",
   "mnem": "Mnemonic phrase",
   "address": "Address",
   "hidorder": "Your order",
   "hidstory": "The story",
   "hidkeep": "The order",
   "hidtype": "The story",
   "hidopen": "The order",
   "sendcheck": "Check it",
   "puckpay": "Sign on Jonemo",
   "puckseed": "Play to my Jonemo",
   "replace": "Start another",
   "on_puck": "On Jonemo",
   "on_phone": "On my phone",
   "letters": "Letters",
   "ready": "Sign a transaction",
   "paper": "Write on paper"
  }
 },
 "conflict": "If a look is already used on the screen, or matches the screen's own colour, take the same colour's other look, then the next colour in palette order with the same look.",
 "toggle": "A setting with two states flips on a tap of its marble, with no screen of its own, and shows its state under its name. key is the setting it changes, 0 or 1; names are the words for 0 and 1. asks: a change that deletes something opens a question first",
 "kinds": "What an item does. A circle opens a screen, and that is an item with none of these. toggle: a switch, or a sign where it has an icon. pick: a few strengths side by side. kind sign: one thing, done at once. kind step: a value that goes on to the next with each tap. Those four are drawn with no circle, in rows under the screen's name (shared/styles.js signs), and act right there",
 "pick": "A setting with a few strengths: its marble holds the picker (shared/styles.js picker, picker.in_marble), the one on in a grey circle with its mark, and a tap on another chooses it, with no screen of its own. key is the setting, names the words for 0, 1, 2...; a word that isn't a number gets no mark. not_with: while that setting is on, why stands in place of the picker and a tap changes nothing",
 "screens": {
  "home": {
   "title": "Jonemo",
   "alike": true,
   "inside": 0.205,
   "alike_note": "Its circles are all the same size, on the devices too: They fall like every other screen's, until they lie at the foot of the glass: Home has no bottom arc, since nothing can be pulled up there. inside: how much of the glass the two take together",
   "items": [
    {
     "id": "create",
     "label": "Create a wallet",
     "look": [
      "Glacier",
      false
     ],
     "r": 72,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "have",
     "label": "I have a wallet",
     "look": [
      "Burgundy",
      false
     ],
     "r": 72,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "settings",
     "label": "Settings",
     "look": [
      "Deep Blue",
      false
     ],
     "on": [
      "web",
      "puck"
     ],
     "arc": true
    }
   ]
  },
  "home_open": {
   "title": "Jonemo",
   "alike": true,
   "inside": 0.205,
   "about": "Web: Home while a wallet is open on the page. Nothing here makes or brings another one",
   "items": [
    {
     "id": "wallet",
     "label": "Your wallet",
     "look": [
      "Glacier",
      false
     ],
     "r": 72,
     "on": [
      "web"
     ]
    },
    {
     "id": "addresses",
     "label": "Addresses",
     "look": [
      "Citrus",
      false
     ],
     "r": 72,
     "on": [
      "web"
     ]
    },
    {
     "id": "settings",
     "label": "Settings",
     "look": [
      "Deep Blue",
      false
     ],
     "on": [
      "web"
     ],
     "arc": true
    }
   ]
  },
  "wallet": {
   "title": "Your wallet",
   "about": "Web: the open wallet, inside the circle. The puck has the same on its Home, home_kept",
   "items": [
    {
     "id": "addresses",
     "label": "Addresses",
     "look": [
      "Citrus",
      false
     ],
     "r": 82,
     "on": [
      "web"
     ],
     "edge": 1.12
    },
    {
     "id": "words",
     "label": "Your words",
     "look": [
      "Lavender",
      false
     ],
     "r": 62,
     "on": [
      "web"
     ],
     "edge": 0.86
    },
    {
     "id": "watch_key",
     "label": "Watch key",
     "look": [
      "Sage",
      false
     ],
     "r": 54,
     "on": [
      "web"
     ],
     "edge": 0.8
    },
    {
     "id": "hidden",
     "label": "Hidden wallet",
     "look": [
      "Starlight",
      true
     ],
     "r": 48,
     "on": [
      "web"
     ],
     "about": "Moved into the circle; it was only in the Classic view"
    },
    {
     "id": "passphrase",
     "label": "Passphrase",
     "look": [
      "Indigo",
      true
     ],
     "r": 48,
     "on": [
      "web"
     ]
    },
    {
     "id": "play",
     "label": "Play to my Jonemo",
     "look": [
      "Glacier",
      true
     ],
     "r": 54,
     "on": [
      "web"
     ],
     "about": "The words of the wallet that shows, and its passphrase, as sound to the puck's Seed by sound, always sealed with the lock the puck shows"
    },
    {
     "id": "which",
     "label": "Showing",
     "look": [
      "Silver",
      false
     ],
     "r": 48,
     "on": [
      "web"
     ],
     "about": "Only while a hidden wallet is open: which of the two is shown, the actual or the apparent one; a tap changes it",
     "kind": "step"
    },
    {
     "id": "remove",
     "label": "Remove",
     "look": [
      "Burgundy",
      true
     ],
     "r": 44,
     "on": [
      "web"
     ],
     "edge": 0.74
    }
   ]
  },
  "create": {
   "title": "Create a wallet",
   "about": "Jonemo: where the seed is made. On the web it is made right there, so Create a wallet is the screen after this one",
   "items": [
    { "id": "on_puck", "label": "On Jonemo", "look": ["Deep Blue", false], "on": ["puck"] },
    { "id": "on_phone", "label": "On my phone", "look": ["Burgundy", true], "on": ["puck"] }
   ]
  },
  "ways": {
   "title": "Create a wallet",
   "about": "How the seed is made. On Jonemo its title is On Jonemo",
   "items": [
    { "id": "any", "label": "Any text", "look": ["Deep Blue", false], "r": 92, "on": ["web", "puck"] },
    { "id": "spin", "label": "Spin a seed", "look": ["Burgundy", false], "on": ["puck"] },
    { "id": "mnem", "label": "Mnemonic phrase", "look": ["Citrus", true], "r": 68, "on": ["web", "puck"] }
   ]
  },
  "any": {
   "title": "Any text",
   "about": "A story, or words of your own",
   "items": [
    { "id": "story", "label": "Make a story", "look": ["Glacier", false], "r": 90, "on": ["web", "puck"] },
    { "id": "type", "label": "Type my own", "look": ["Lavender", true], "r": 66, "on": ["web", "puck"] },
    { "id": "hidden", "label": "Hidden wallet", "look": ["Silver", false], "r": 52, "on": ["web"] }
   ]
  },
  "count": {
   "title": "Mnemonic phrase",
   "about": "How many words, the most used number first",
   "items": [
    { "id": "twelve", "label": "12 words", "look": ["Citrus", false], "r": 86, "on": ["web", "puck"] },
    { "id": "twentyfour", "label": "24 words", "look": ["Burgundy", true], "r": 64, "on": ["web", "puck"] },
    { "id": "eighteen", "label": "18 words", "look": ["Sage", false], "on": ["puck"] },
    { "id": "fifteen", "label": "15 words", "look": ["Indigo", true], "on": ["puck"] },
    { "id": "twentyone", "label": "21 words", "look": ["Lavender", false], "on": ["puck"] }
   ]
  },
  "have": {
   "title": "I have a wallet",
   "about": "What is on your paper",
   "items": [
    { "id": "type_text", "label": "Type my text", "look": ["Deep Blue", false], "on": ["puck"] },
    { "id": "type_words", "label": "Type my words", "look": ["Lavender", false], "r": 88, "on": ["web", "puck"] },
    { "id": "watch", "label": "Scan watch key", "look": ["Burgundy", true], "r": 66, "on": ["web"] },
    { "id": "hidden", "label": "Hidden wallet", "look": ["Silver", false], "r": 50, "on": ["web"] },
    { "id": "sound", "label": "Seed by sound", "look": ["Citrus", true], "on": ["puck"] },
    { "id": "sd", "label": "Load from SD", "look": ["Sage", false], "on": ["puck"] }
   ]
  },
  "wallets": {
   "title": "Wallets",
   "about": "Only with two or more; before the circle here comes one for each wallet (js/circle-many.js; the device has six at most)",
   "items": [
    {
     "id": "add_wallet",
     "label": "Add another wallet",
     "look": ["Glacier", true],
     "r": 48,
     "on": ["web", "puck"]
    }
   ]
  },
  "wallet_name": {
   "title": "NAME",
   "sub": "Only you see it. It says nothing about the words."
  },
  "another": {
   "title": "Another wallet",
   "sub": "The one you have stays open too",
   "words": { "wallet": "Wallet", "added": "is open", "open": "Open", "delete": "Delete {name}?", "wiped": "Deleted", "now": "{name} is open now." },
   "items": [
    {
     "id": "create",
     "label": "Create a wallet",
     "look": ["Burgundy", false],
     "on": ["web", "puck"],
     "edge": 1.14
    },
    {
     "id": "have",
     "label": "I have a wallet",
     "look": ["Burgundy", true],
     "on": ["web", "puck"],
     "edge": 1.14
    }
   ]
  },
  "address": {
   "title": "",
   "about": "One address straight on its coin's colour, up and down for more, with its marbles; the puck, offline, has only the eye",
   "items": [
    {
     "id": "send",
     "label": "Send",
     "look": [
      "Glacier",
      false
     ],
     "r": 21,
     "on": [
      "web"
     ],
     "icon": "send"
    },
    {
     "id": "copy",
     "kind": "sign",
     "label": "Copy",
     "look": [
      "Citrus",
      false
     ],
     "r": 21,
     "on": [
      "web"
     ],
     "icon": "copy"
    },
    {
     "id": "share",
     "kind": "sign",
     "label": "Share",
     "look": [
      "Sage",
      false
     ],
     "r": 21,
     "on": [
      "web"
     ],
     "icon": "share"
    },
    {
     "id": "key",
     "label": "Private key",
     "look": [
      "Burgundy",
      false
     ],
     "r": 21,
     "on": [
      "web",
      "puck"
     ],
     "icon": "eye"
    }
   ]
  },
  "home_kept": {
   "title": "Jonemo",
   "about": "Puck: Home while a seed is kept on the puck",
   "items": [
    {
     "id": "sign",
     "label": "Sign a transaction",
     "look": [
      "Glacier",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "watch_key",
     "label": "Watch key",
     "look": [
      "Sage",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "addresses",
     "label": "Addresses",
     "look": [
      "Citrus",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "wipe",
     "label": "Wipe Jonemo",
     "look": [
      "Burgundy",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "settings",
     "label": "Settings",
     "look": [
      "Deep Blue",
      false
     ],
     "on": [
      "puck"
     ],
     "arc": true
    }
   ]
  },
  "settings": {
   "title": "Settings",
   "inside": 0.92,
   "inside_note": "How much of the glass its circles take together; shared/styles.js map.inside on every other screen",
   "items": [
    {
     "id": "flat",
     "label": "Flat look",
     "look": [
      "Silver",
      true
     ],
     "r": 52,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "key": "flat",
      "names": [
       "Off",
       "On"
      ]
     }
    },
    {
     "id": "light",
     "label": "Invert colors",
     "look": [
      "Citrus",
      true
     ],
     "r": 46,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "icon": "mode",
      "key": "light",
      "names": [
       "On",
       "Off"
      ]
     },
     "about": "Dark mode is on to start with. Off, the two colors of every circle change places. It saves light in shared/settings.js: 0 is dark, 1 is light, so the first name is the one for dark"
    },
    {
     "id": "guide",
     "label": "Tips",
     "look": [
      "Indigo",
      false
     ],
     "r": 50,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "key": "guide",
      "names": [
       "Off",
       "On"
      ]
     },
     "about": "His eyes come up and say what to do on each screen"
    },
    {
     "id": "colors",
     "label": "Colors",
     "look": [
      "Citrus",
      false
     ],
     "r": 64,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "rotation",
     "label": "Rotation",
     "look": [
      "Starlight",
      true
     ],
     "r": 54,
     "on": [
      "puck"
     ]
    },
    {
     "id": "sound",
     "label": "Sound",
     "look": [
      "Burgundy",
      false
     ],
     "r": 52,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "screensaver",
     "label": "Screensaver",
     "look": [
      "Glacier",
      true
     ],
     "r": 46,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "security",
     "label": "Security",
     "look": [
      "Silver",
      true
     ],
     "r": 50,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "update",
     "label": "Software update",
     "look": [
      "Silver",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "extras",
     "label": "Extras",
     "look": [
      "Starlight",
      true
     ],
     "r": 50,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "home_screen",
     "label": "Add to Home Screen",
     "look": [
      "Lavender",
      false
     ],
     "r": 48,
     "on": [
      "web"
     ],
     "when": "can_add",
     "about": "Only where it can be done, and not once the app runs from there (js/circle-add.js)"
    }
   ]
  },
  "face": {
   "title": "",
   "about": "Extras > Face: a page of check boxes with him at the top, so each change shows on him. Row by row in two columns; more rows than fit scroll under him. Of a group only one is on at a time: headphones or ear buds.",
   "checks": [
    {
     "key": "brow",
     "label": "Eyebrows"
    },
    {
     "key": "lash",
     "label": "Eyelashes"
    },
    {
     "key": "nose",
     "label": "Nose"
    },
    {
     "key": "mouth",
     "label": "Mouth"
    },
    {
     "key": "hair",
     "label": "Hair"
    },
    {
     "key": "tie",
     "label": "Bow tie"
    },
    {
     "key": "hat",
     "label": "Cap"
    },
    {
     "key": "buds",
     "label": "Ear buds",
     "group": "ears"
    },
    {
     "key": "headphones",
     "label": "Headphones",
     "group": "ears"
    },
    {
     "key": "show_buds",
     "label": "Show: ears"
    },
    {
     "key": "show_headphones",
     "label": "Show: phones"
    }
   ]
  },
  "clock": {
   "title": "Clock",
   "about": "The puck's time of day, on the page of Screensaver: four rows, each a carousel. The puck has no battery, so after a time without power it starts from the later of the time it saved last and the hour its software was made (main/clock.c). At the first setup the same page stands with Next in place of Back. The year follows by itself",
   "rows": [
    { "id": "month", "label": ["Month"], "names": ["Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"] },
    { "id": "day", "label": ["Day"] },
    { "id": "hour", "label": ["Hour"] },
    { "id": "minute", "label": ["Minute"] }
   ]
  },
  "screensaver": {
   "title": "Screensaver",
   "rows": [
    {
     "id": "sleep",
     "label": [
      "Start",
      "screensaver"
     ],
     "key": "sleep_s",
     "on_key": "dim_on"
    },
    {
     "id": "dim",
     "on": ["puck"],
     "label": [
      "Dim",
      "screen"
     ],
     "key": "dim_s"
    },
    {
     "id": "off",
     "on": ["puck"],
     "label": [
      "Screen",
      "off"
     ],
     "key": "off_s",
     "on_key": "off_on"
    },
    {
     "id": "qr",
     "label": [
      "Show",
      "QR"
     ],
     "key": "qr_s",
     "on_key": "qr_on"
    }
   ],
   "steps": {
    "note": "seconds, the puck's secs_step: 1 to 10, then 5 s up to 20, then 10 s up to 600; 0 is Off (the row's on_key goes to 0)",
    "list": [
     0,
     1,
     2,
     3,
     4,
     5,
     6,
     7,
     8,
     9,
     10,
     15,
     20,
     30,
     40,
     50,
     60,
     70,
     80,
     90,
     100,
     110,
     120,
     130,
     140,
     150,
     160,
     170,
     180,
     190,
     200,
     210,
     220,
     230,
     240,
     250,
     260,
     270,
     280,
     290,
     300,
     310,
     320,
     330,
     340,
     350,
     360,
     370,
     380,
     390,
     400,
     410,
     420,
     430,
     440,
     450,
     460,
     470,
     480,
     490,
     500,
     510,
     520,
     530,
     540,
     550,
     560,
     570,
     580,
     590,
     600
    ]
   },
   "unit": "seconds",
   "off": "Off"
  },
  "factory_reset": {
   "title": "Factory reset",
   "items": [
    {
     "id": "reset_all",
     "label": "Reset everything",
     "look": [
      "Citrus",
      false
     ],
     "r": 60,
     "on": [
      "web"
     ]
    },
    {
     "id": "keep_seed",
     "label": "Keep the seed",
     "look": [
      "Glacier",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "delete_seed",
     "label": "Delete the seed",
     "look": [
      "Sage",
      true
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "delete_all",
     "label": "Delete seed and card",
     "look": [
      "Citrus",
      false
     ],
     "on": [
      "puck"
     ]
    }
   ],
   "sub_web": "Removes everything this page keeps on this phone: settings, colors, balances and the watch key. Your paper is the way back to your wallet."
  },
  "sound": {
   "title": "Sound",
   "about": "Puck only: in the web app Sound opens the Sound test itself, the only thing there",
   "items": [
    {
     "id": "microphone",
     "label": "Microphone",
     "look": [
      "Glacier",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "sound_test_puck",
     "label": "Sound test",
     "look": [
      "Sage",
      true
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "setup_again",
     "label": "Set up again",
     "look": [
      "Citrus",
      false
     ],
     "on": [
      "puck"
     ]
    }
   ]
  },
  "security": {
   "title": "Security",
   "about": "What keeps the wallet safe, and the two pages about it",
   "items": [
    {
     "id": "export_sd",
     "label": "Export to the SD card",
     "look": [
      "Glacier",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "delete_seed_now",
     "label": "Delete the seed",
     "look": [
      "Burgundy",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "erase_sd",
     "label": "Erase the SD card",
     "look": [
      "Sage",
      true
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "forget",
     "label": "Forget on restart",
     "look": [
      "Citrus",
      false
     ],
     "on": [
      "puck"
     ],
     "toggle": {
      "key": "forget",
      "names": [
       "Off",
       "On"
      ],
      "asks": "Turning it on deletes the seed kept on the puck, so with one kept it asks first"
     }
    },
    {
     "id": "add_wallet",
     "label": "Add another wallet",
     "look": [
      "Glacier",
      true
     ],
     "r": 56,
     "when": "open",
     "on": [
      "web",
      "puck"
     ],
     "about": "One wallet is the usual way, and only here can there be more: with two or more this circle is Wallets. when: only with a wallet open"
    },
    {
     "id": "factory_reset",
     "label": "Factory reset",
     "look": [
      "Lavender",
      true
     ],
     "r": 46,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "why_safe",
     "label": "Why it is safe",
     "look": [
      "Silver",
      false
     ],
     "r": 66,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "phrase_or_seed",
     "label": "Phrase or seed?",
     "look": [
      "Starlight",
      false
     ],
     "r": 62,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "verify",
     "label": "Verify it",
     "look": [
      "Deep Blue",
      false
     ],
     "r": 54,
     "on": [
      "web"
     ]
    },
    {
     "id": "offline",
     "label": "Offline copy",
     "look": [
      "Indigo",
      true
     ],
     "r": 58,
     "on": [
      "web"
     ]
    }
   ]
  },
  "update": {
   "title": "Software update",
   "about": "Jonemo only (it joins Wi-Fi, loads a new version, installs it and restarts by itself, with as little to do as possible). new, ready, install, closes, ends: on the sheet that comes down over any page when there is one (main/ui.c pop); words: wherever a new version is offered, on Jonemo, on jonemo.com/install and in the web app, it says both",
   "words": { "have": "You have", "can_get": "You can get", "newest": "the latest", "updated": "New version updated", "offer": "New update", "version": "Version", "loading": "Downloading", "loaded": "Downloaded", "installs": "Installing in", "restarts": "Restarting", "of": "of", "mb": "MB", "speed_kb": "@ %d KB/s", "time_left": "about %s remaining", "minute": "minute", "minutes": "minutes", "seconds": "seconds", "soon": "%s is almost ready", "again": "Jonemo looks again by himself in a minute", "take": "Update", "swipe": "Swipe up to cancel", "swipe_offer": "Swipe up for Home", "plugged": "Keep it plugged in", "stop": "Cancel the update?", "stop_offer": "Update later?", "keep": "Keep updating", "now": "Update now", "cancel": "Not now", "later": "Later", "skip": "Skip this version", "new": "New version %s", "ready": "%s is ready", "install": "Install", "closes": "It closes your open wallet", "ends": "It ends what you do here" },
   "items": [
    {
     "id": "upd_look",
     "label": "Check for updates",
     "look": [
      "Glacier",
      false
     ],
     "r": 54,
     "on": [
      "puck"
     ],
     "toggle": {
      "key": "upd_look",
      "names": [
       "Off",
       "On"
      ]
     },
     "about": "On: he looks at the start and about every minute, also while he is used, loads a new version and asks before it goes on. Off: only Check now looks"
    },
    {
     "id": "upd_auto",
     "label": "Auto update",
     "look": [
      "Citrus",
      true
     ],
     "r": 54,
     "on": [
      "puck"
     ],
     "toggle": {
      "key": "upd_auto",
      "names": [
       "Off",
       "On"
      ]
     },
     "about": "On: a new version goes on by itself after a countdown that a swipe up calls off, and he asks only where something would be lost. It turns the other one on, and goes off with it"
    },
    {
     "id": "wifi",
     "label": "Wi-Fi",
     "look": [
      "Citrus",
      false
     ],
     "r": 52,
     "on": [
      "puck"
     ],
     "about": "The network it joins to look, picked on a phone once"
    },
    {
     "id": "look_now",
     "label": "Check now",
     "look": [
      "Glacier",
      false
     ],
     "r": 68,
     "on": [
      "puck"
     ]
    },
    {
     "id": "from_file",
     "label": "From a file",
     "look": [
      "Lavender",
      true
     ],
     "r": 48,
     "on": [
      "puck"
     ],
     "about": "A phone hands it one over the puck's own network"
    }
   ]
  },
  "palettes": {
   "title": "COLORS",
   "about": "Settings > Colors: the ready palettes (palette.sets), the one that is on bigger than the rest. Those named after a coin look as that coin does, its colors and logo and no name. Random puts on another of palette.schemes with each tap",
   "items": [
    {
     "id": "random",
     "kind": "sign",
     "label": "Random",
     "sign": "again",
     "look": [
      "Glacier",
      false
     ],
     "r": 40,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "mine",
     "label": "Make your own",
     "look": [
      "Burgundy",
      true
     ],
     "r": 44,
     "on": [
      "web",
      "puck"
     ]
    }
   ]
  },
  "advanced": {
   "title": "Advanced",
   "about": "Settings that nobody needs, for trying things out: Extras > Advanced",
   "items": [
    {
     "id": "letters",
     "label": "Capitals",
     "look": [
      "Burgundy",
      false
     ],
     "r": 54,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "key": "caps",
      "names": [
       "Off",
       "On"
      ]
     }
    },
    {
     "id": "hand",
     "label": "Left hand",
     "look": [
      "Glacier",
      false
     ],
     "r": 60,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "key": "hand",
      "names": [
       "Off",
       "On"
      ]
     }
    },
    {
     "id": "sign_now",
     "label": "Icon as now",
     "look": [
      "Glacier",
      false
     ],
     "r": 54,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "key": "sign_now",
      "names": [
       "Off",
       "On"
      ]
     }
    },
    {
     "id": "tapzoom",
     "kind": "step",
     "label": "Double-tap zoom",
     "look": [
      "Citrus",
      true
     ],
     "r": 52,
     "on": [
      "web"
     ]
    },
    {
     "id": "dome",
     "label": "Dome",
     "look": [
      "Glacier",
      false
     ],
     "r": 66,
     "on": [
      "web",
      "puck"
     ],
     "pick": {
      "key": "dome",
      "names": [
       "Off",
       "1",
       "2",
       "3"
      ],
      "not_with": "flat",
      "why": "Not with Flat look"
     }
    },
    {
     "id": "view_size",
     "label": "Size on screen",
     "look": [
      "Glacier",
      true
     ],
     "r": 54,
     "on": [
      "web"
     ]
    },
    {
     "id": "shading",
     "label": "Shading",
     "look": [
      "Sage",
      false
     ],
     "r": 50,
     "on": [
      "web",
      "puck"
     ],
     "when": "shaded",
     "about": "Not there with Flat look on, which has no shading, nor on the small Jonemo, which draws none"
    },
    {
     "id": "fps",
     "label": "Frame rate",
     "look": [
      "Silver",
      false
     ],
     "on": [
      "puck"
     ],
     "toggle": {
      "names": [
       "Off",
       "On"
      ]
     }
    },
    {
     "id": "keyboard",
     "label": "Keyboard",
     "look": ["Deep Blue", true],
     "r": 56,
     "on": ["web", "puck"],
     "about": "To try the letter keyboard for the round screen; nothing typed there is kept"
    },
    {
     "id": "simulator",
     "label": "Simulator",
     "look": [
      "Lavender",
      true
     ],
     "r": 58,
     "on": [
      "web",
      "puck"
     ],
     "about": "Every setting of how the circles move and lie, on one screen"
    }
   ]
  },
  "extras": {
   "title": "Extras",
   "items": [
    {
     "id": "avatar",
     "label": "Create avatar",
     "look": [
      "Deep Blue",
      false
     ],
     "r": 76,
     "on": [
      "puck",
      "web"
     ],
     "about": "An avatar out of 19 parts, with moves"
    },
    {
     "id": "face",
     "label": "Face",
     "look": [
      "Lavender",
      false
     ],
     "r": 50,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "swap",
     "label": "Swap tray",
     "look": [
      "Deep Blue",
      false
     ],
     "r": 76,
     "on": [
      "web",
      "puck"
     ],
     "about": "Sample coins only (task 20)"
    },
    {
     "id": "practice",
     "label": "Word list practice",
     "look": [
      "Glacier",
      false
     ],
     "r": 72,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "line",
     "label": "Line stories",
     "look": [
      "Deep Blue",
      true
     ],
     "r": 68,
     "on": [
      "web",
      "puck"
     ],
     "about": "The fellow who is one line acts out poems made on the spot"
    },
    {
     "id": "game",
     "label": "Game",
     "look": [
      "Burgundy",
      true
     ],
     "r": 66,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "sing",
     "label": "Sing",
     "look": [
      "Sage",
      false
     ],
     "r": 58,
     "on": [
      "web",
      "puck"
     ],
     "edge": 0.9
    },
    {
     "id": "ipod",
     "label": "iPod",
     "look": [
      "Lavender",
      true
     ],
     "r": 52,
     "on": [
      "web",
      "puck"
     ],
     "edge": 0.74
    },
    {
     "id": "recorder",
     "label": "Voice recorder",
     "look": [
      "Indigo",
      false
     ],
     "r": 56,
     "on": [
      "puck",
      "web"
     ]
    },
    {
     "id": "video",
     "label": "Make a video",
     "look": [
      "Lavender",
      false
     ],
     "r": 54,
     "on": [
      "web"
     ]
    },
    {
     "id": "clock",
     "label": "Clock",
     "look": [
      "Sage",
      true
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "advanced",
     "label": "Advanced",
     "look": ["Silver", true],
     "r": 46,
     "on": ["web", "puck"]
    },
    {
     "id": "about",
     "label": "About",
     "look": [
      "Citrus",
      false
     ],
     "r": 54,
     "on": [
      "web",
      "puck"
     ]
    }
   ]
  },
  "video": {
   "title": "Make a video",
   "about": "Extras > Make a video, on the web only. Jonemo makes a video of himself, to send to someone: his show, his dance, or whatever the person does on a second Jonemo that knows no words, keys or addresses. words: all it says",
   "items": [
    {
     "id": "show",
     "label": "His show",
     "note": "5 minutes",
     "look": [
      "Glacier",
      false
     ],
     "r": 74,
     "on": [
      "web"
     ]
    },
    {
     "id": "live",
     "label": "What I do",
     "note": "up to 3 minutes",
     "look": [
      "Citrus",
      false
     ],
     "r": 70,
     "on": [
      "web"
     ]
    },
    {
     "id": "dance",
     "label": "His dance",
     "note": "1 minute",
     "look": [
      "Burgundy",
      false
     ],
     "r": 62,
     "on": [
      "web"
     ]
    }
   ],
   "words": {
    "title": "Make a video",
    "sub": "Your words, keys and addresses are never in it",
    "opening": "Getting Jonemo ready",
    "making": "Making the video. Keep this page open.",
    "go_there": "This Jonemo has no wallet in it. Go to the page you want, then press Film.",
    "film": "Film",
    "filming": "Filming",
    "stop": "Stop",
    "ending": "Finishing the video",
    "done": "Your video is ready:",
    "on_iphone": "Share has Save Video in it too.",
    "share": "Share",
    "save": "Save",
    "another": "Another",
    "again": "Try again",
    "close": "Close",
    "not_shared": "It wasn't shared. Try again.",
    "failed": "The video wasn't made. It stops when you leave the page or the phone goes dark.",
    "no_video": "This browser can't make a video. On an iPhone it takes iOS 16.4 or later. On a computer, use Chrome, Edge or Safari.",
    "not_here": "Not in a video",
    "not_here_say": "Words, keys and addresses stay out of it",
    "file": "Jonemo.mp4"
   }
  },
  "recorder": {
   "title": "Voice recorder",
   "about": "Extras > Voice recorder. Nothing records before a press on Record, and nothing is written before it. words: all it says; words_web: what the web app says in their place, and of its own: there it's on this phone, and a recording can be saved as a file. tints: the pale colors the recordings go round in. more: the edge circle to the older ones",
   "items": [
    {
     "id": "record",
     "label": "Record",
     "look": [
      "Burgundy",
      true
     ],
     "r": 72,
     "on": [
      "puck",
      "web"
     ]
    },
    {
     "id": "recordings",
     "label": "Recordings",
     "look": [
      "Glacier",
      true
     ],
     "on": [
      "puck",
      "web"
     ],
     "edge": 1.22
    }
   ],
   "tints": ["Citrus", "Lavender", "Sage", "Glacier", "Starlight", "Silver", "Indigo", "Burgundy"],
   "words": {
    "recording": "Recording", "stop": "Stop", "saved": "Saved", "list": "Recordings", "older": "Older", "today": "Today", "play": "Play", "pause": "Pause", "delete": "Delete",
    "ask": "Set the time?", "not_now": "Not now", "set_time": "Set time", "set": "Set", "it_is": "It's",
    "sure": "Delete this?", "gone": "You can't get it back",
    "plays": "Plays in the headphones", "unsure": "The time may be off", "full": "The SD card is full", "cut": "A piece is missing", "long": "It stopped at 12 hours", "nearly": "SD card nearly full",
    "no_card": "No SD card", "no_card_say": "Put one in, then press Record.", "strange": "Can't read the SD card", "strange_say": "It has to be FAT32. A computer can format it.", "no_room": "The SD card is full", "no_room_say": "Delete some recordings, or put another card in.",
    "out": "The SD card is out", "out_say": "What was recorded before that is on it.", "no_mic": "No microphone", "no_mic_say": "The microphone did not start. Try again.", "not_made": "It can't record", "not_made_say": "The SD card takes no new file.",
    "empty": "Nothing here yet", "empty_say": "Press Record to make one.", "not_deleted": "Not deleted", "not_deleted_say": "The SD card may be locked. Try again."
   },
   "words_web": {
    "plays": "Kept on this phone only", "save_file": "Save file", "saved_file": "It's in your downloads", "not_saved": "It didn't save. Try again.",
    "full": "This phone is full", "nearly": "Nearly full", "no_room": "This phone is full", "no_room_say": "Delete some recordings, or save them as files first.",
    "no_mic_say": "Let this page use the microphone, then press Record.", "not_made_say": "This browser keeps nothing for this page. A private window may be why.", "not_deleted_say": "Try again.",
    "too": "Your N recordings go too.", "too_one": "Your recording goes too."
   }
  },
  "game": { "title": "", "about": "Extras > Game: no words of its own; how to leave it is bottom_arc.game_popup. Its numbers: shared/styles.js game" },
  "sing": {
   "title": "", "about": "Extras > Sing. how: how it is played, there at the start. web: what only a page has to say, since a phone asks before a page may listen: keeps stands under how; the others stand in its place, big and small, while the phone asks (ask), when it was not allowed (no), when there is no microphone (none) and when the phone let go of it (tap)",
   "how": "Hum high to rise, low to sink",
   "web": {
    "keeps": "It listens only here, and keeps nothing",
    "ask": ["Allow the microphone", "It listens only here, and keeps nothing"],
    "no": ["The microphone isn\u2019t allowed", "Allow it for this page in your browser\u2019s settings, then tap here"],
    "none": ["No microphone here", "Tap to try again"],
    "tap": ["Tap to go on", "The microphone is off"]
   }
  },
  "line": {
   "title": "", "about": "Extras > Line stories. next: what stands under the ground between two stories",
   "next": "Tap for another story"
  },
  "ipod": {
   "title": "", "about": "Extras > iPod: its lists, each row with the list it opens, if any; a list with each and count has rows made of the word and a number. menu: the word at the top of the wheel; how: the line under the list; only: what a row without a list says. Just menus: nothing plays",
   "menu": "MENU", "how": "Tap to choose", "only": "{} is just a menu here",
   "lists": {
    "top": { "title": "Jonemo", "items": [["Music", "music"], ["Photos"], ["Extras", "extras"], ["Settings", "settings"], ["Shuffle"], ["Now playing"]] },
    "music": { "title": "Music", "items": [["Playlists"], ["Artists"], ["Albums"], ["Songs", "songs"], ["Genres"]] },
    "songs": { "title": "Songs", "each": "Song", "count": 60 },
    "extras": { "title": "Extras", "items": [["Clock"], ["Notes"], ["Stopwatch"]] },
    "settings": { "title": "Settings", "items": [["Clicker"], ["Brightness"], ["About"]] }
   }
  },
  "keyboard": {
   "title": "Keyboard",
   "words": { "hint": "Type here", "space": "space", "shift": "Capitals", "erase": "Erase", "ok": "Done", "typed": "Typed: {text}" },
   "on": ["web", "puck"],
   "about": "Extras > Advanced > Keyboard: the keyboard for the round screen (shared/styles.js typing), to try it. Done ticks the line, and the next letter begins a new one. Nothing that is typed here is kept, counted or sent"
  },
  "sim": { "title": "Simulator", "items": [], "least": 0.12, "demo": ["One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight"], "reset": "Defaults",
   "rows": [
    { "id": "gravity", "label": "Gravity" }, { "id": "bounce", "label": "Bounce" }, { "id": "glide", "label": "Glide" }, { "id": "attract", "label": "Attraction" }, { "id": "reach", "label": "Pull reach" },
    { "id": "gap", "label": "Gap" }, { "id": "size", "label": "Size" }, { "id": "edge_size", "label": "Edge size" }, { "id": "edge_deep", "label": "Edge depth" }, { "id": "edge_gap", "label": "Edge gap" }
   ],
   "about": "Extras > Advanced > Simulator: how the circles move and lie, tried on real ones. In place of Interaction, Edge circles and Sliders" },
  "avatar": {
   "title": "Create avatar", "items": [], "words": {
   "who": "Somebody new", "hint": "Swipe for a new one", "person": "Person", "move": "Moves", "random": "Random",
   "attrs": { "style": "Style", "size": "Size", "height": "Height", "build": "Build", "len": "Length", "apart": "Apart", "sleeve": "Sleeves", "color": "Color", "trim": "Trim" },
   "ends": { "size": ["small", "big"], "height": ["short", "tall"], "build": ["slim", "broad"], "len": ["short", "long"], "apart": ["close", "apart"], "sleeve": ["short", "long"] } },
   "about": "Extras > Create avatar (task 27): the words on its screen. The names of the parts, their styles and the moves are data of their own, js/avatar-parts.js and js/avatar-moves.js, which the device's tables come from too"
  },
  "swap": {
   "title": "Swap trays",
   "about": "The swap tray: people sit in slots, what lies before them goes round, and what lands before a slot is split between the people in it. He doesn't want them called a group. Sample coins only: samples says so on the first page, and spin_note on the button that spins",
   "words": {
    "samples": "Sample coins only. Nothing real moves.",
    "new_wheel": "New tray",
    "add_people": "Add people",
    "people": "People",
    "remove": "Drop to remove",
    "spin": "Spin",
    "spin_note": "samples",
    "tap": "Tap to add",
    "all_on": "Everyone is on the tray",
    "slots": "slots",
    "click": "click",
    "clicks": "clicks",
    "any": "Any",
    "any_note": "clicks",
    "ask_slots": "How many slots?",
    "ask_clicks": "Spin moves it by",
    "push": "Or swipe the tray yourself",
    "chance": "It lands where it lands",
    "put_in": "Put in",
    "empty": "Nobody here yet",
    "alone": "Gets all that lands here",
    "split": "split what lands here",
    "none": "None",
    "each": "each",
    "person": "person",
    "coin": "Coin",
    "amount": "Amount",
    "ask": "Spin?",
    "any_clicks": "any number",
    "yes": "Yes",
    "no": "Not yet",
    "done": "Done",
    "delete_tray": "Drop to delete",
    "full": "Six is the most",
    "help_1": "Drag people to any slot. Two in one slot split what lands there",
    "help_2": "Tap a slot to choose its coin",
    "help_3": "Swipe up or down for more slots or clicks",
    "help_4": "Swipe it round, or press Spin. It asks first"
   }
  },
  "shading": {
   "title": "Shading",
   "about": "How strong the shading is: the same page as Screensaver, with three rows, and the page itself shows each change. Light is the light edge at the top left, Dark the dark one at the bottom right, Fade how a page goes from light at its top to dark at its foot. In per cent of the shading as it was; the steps are in shared/settings.js",
   "rows": [
    {
     "id": "light",
     "label": [
      "Light"
     ],
     "key": "shade_light"
    },
    {
     "id": "dark",
     "label": [
      "Dark"
     ],
     "key": "shade_dark"
    },
    {
     "id": "fade",
     "label": [
      "Fade"
     ],
     "key": "shade_fade"
    }
   ],
   "ways": [
    {
     "id": "curve",
     "label": [
      "Curve"
     ],
     "key": "shade_curve",
     "names": ["Out", "In", "Mixed"]
    }
   ],
   "unit": "%"
  }
 },
 "edge": "An item with edge peeks in from the screen's edge, like the circle it opens: the number is its weight, times shared/styles.js map.sizes for Extras > Advanced > Edge circles. An item without lies inside the screen."
};
/* END-SHARED-MENU-JSON */
