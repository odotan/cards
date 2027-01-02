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
  "sets_note": "Settings > Display > Colors. Every scheme is seven pairs, each a color and its inverse, listed by their numbers. A number is a place, the same in every scheme: 1 is Home and the space around it, and places says which number each color of order takes (Silver and Starlight take 2 and 3). Jonemo is the default one, with all nine. In a coin's, pairs holds 2 to 7, from the palettes named in from; 1 is the coin's own and stands in one place only, shared/styles.js coin_colours address, which its circle on Colors, its scheme and its address page all read; the circles of 2 to 7 are light or dark in turn. was: the pair the coin's palette began with when it had nine. were: the first of its seven pairs before they changed. Nord, Catppuccin, Solarized and Dracula are the open schemes of those names",
  "note": "The default palette, in this order. A look names a colour; with another palette picked in Colors, the colour at the same place in that palette is used. The base pair is the Home screen (dark) and the space around it (light)."
 },
 "app": {
  "about": "Where the web app is (johnemo.com forwards to it). The only place that says it: whatever names or links the app takes it from here. create: opens it at Create a seed phrase. to: behind it stands the lock of a device that waits for an address to pay, and the page scans one and plays it",
  "address": "jonemo.com",
  "create": "#create", "to": "#to:",
  "phone": { "scan": "Scan this code", "bring": "Write it down, then bring it here", "sound": "Receive by sound", "type": "Type the words" }
 },
 "codes": {
  "about": "Over and under every code: what to scan it with. One for the web app names the circle to press there, by its own name; the others say the phone's camera. in_app: the web app's scanner was shown the code of Jonemo's own Wi-Fi, which only a phone can join",
  "wifi": "Scan with your phone's camera\nand join. Then its page opens", "wifi_big": "Scan with your phone's camera\nto join Jonemo", "page": "Pick your Wi-Fi on the phone", "page_low": "No page there? Scan with the camera", "page_big": "Now scan this with the camera", "page_big_low": "or type 192.168.4.1", "again": "Scan with the camera to try again", "wifi_again": "Try again there, or scan with the camera",
  "in_app": "That is the device's Wi-Fi. Scan it with your phone's camera.",
  "watch": "In the other Jonemo\ntap I have a seed phrase", "watch_low": "then Scan watch key",
  "signed": "In Jonemo on the other device\nselect Scan signed transaction", "signed_low": "Then tap Send it",
  "listen": "Scan its lock, then play", "listen_seed": "Your phone plays the sound:\nscan it, no need to speak", "listen_seed_web": "Scan this with the other phone.\nThen it plays the sound.", "sound_test": "Scan its key, then play"
 },
 "check": {
  "about": "Before a transaction is signed: what is wrong with it, a line each, over the amount",
  "open": "It came unlocked: others may have heard it", "big_fee": "The fee is over a tenth of the amount", "all_back": "All of it comes back to you", "unknown": "It also pays an address I can't read"
 },
 "wipe": {
  "about": "Forget seed on restart, with more than one seed kept",
  "forget_more": "This deletes every seed phrase kept on the device. They work until it restarts or is unplugged. After that, your paper is the only copy.",
  "rec": " ({n} of them)", "rec_one": " (1)"
 },
 "middle": {
  "about": "The screens in the middle of something with a next step: making or bringing a wallet, typing words, paying, signing. The screensaver never moves their circles about, on the puck and in the web app. The light goes down and off as elsewhere. By the ids of bottom_arc.pages",
  "pages": ["create", "have", "on_puck", "on_phone", "any", "story", "poem", "type", "count", "spin_count", "spin", "spin_drop", "hear", "heard", "hear_note", "words", "mnem", "letters", "paper", "hidden", "hidorder", "hidstory", "hidkeep", "hidleave", "words_drop", "hidtype", "hidopen", "passphrase", "send", "sendcheck", "puckpay", "goqr", "signtx", "signfirst", "puckseed", "playto", "playout", "ready", "replace", "remove", "keyask", "pin_copy", "card_lock", "pin_new", "reset", "reset_warn", "reset_ask", "tour"]
 },
 "sheet": {
  "about": "The sheet with Settings comes down from the top edge over every page but these, by the web app's own ids: Settings itself, and where a finger types, turns or plays, the camera looks, something is heard or signed, or a code fills the glass. Jonemo marks its own in main/ui.c, sheet_none",
  "none": ["settings", "type", "letters", "paper", "hidorder", "hidtype", "hidopen", "passphrase", "send", "scan", "sound_test", "puckseed", "playto", "playout", "recording", "sendcheck", "puckpay", "payqr", "goqr", "signtx", "signedqr", "watchkey", "key", "calm", "globe", "mycol", "spin", "hear", "lines", "circle", "soft", "swap", "swap_slot", "swap_people", "sim", "keyboard", "size", "carry", "reset_warn", "reset_ask"]
 },
 "swipes": {
  "about": "The first steps, after the first setup of Jonemo, circles, then what comes from the top. Each goes on by what it teaches: a tap on the circle, and Settings pulled down. Over Settings the lesson stays, here and on, in the web app too the first time that Settings is pulled down there: its circles are quiet until the swipe up, the way back, which leads on. The guide says both swipes again where they are used first (shared/guide.js pull, back)",
  "circles": "Circles open\na new screen", "tap": "Tap one to go on", "down": "Swipe down from the top\nfor Settings", "try": "Try it", "here": "These are your settings", "on": "Swipe up to go back"
 },
 "show": {
  "about": "The words that a touch brings up over his show (js/circle-wake.js; on the puck main/wake.c). wake: how he wakes up, with a finger, once a tap has brought that line. It never comes without a finger. Nothing is said before the light goes down. The bulb_ words and secs, mins: what a tap on the bulb over his show says of the step it went to, only on the device: low and high while a PIN could lock, dimmed and bright while none can; with the bulb off, what the light and the lock will do and after how long, a and b being times in secs or mins. rests, goes and keeps stand under the bulb on Settings > Display > Brightness: it dims, it only goes off, and it does neither, or the bulb is lit. The web app has only wake: the phone has its own light",
  "wake": "Swipe up to unlock",
  "bulb_low": "Stays dimmed, never locks", "bulb_high": "Stays bright, never locks", "bulb_dimmed": "Stays dimmed", "bulb_bright": "Stays bright",
  "bulb_dims_locks": "Dims in {a}, locks in {b}", "bulb_off_locks": "Off in {a}, locks in {b}", "bulb_dims": "Dims in {a}", "bulb_off": "Turns off in {a}", "bulb_locks": "Locks in {a}", "secs": "{n} sec", "mins": "{n} min",
  "rests": "The light dims by itself", "goes": "The light goes off by itself", "keeps": "The light stays on"
 },
 "bottom_arc": {
  "about": "The bottom arc (named by it was called the dome) at the bottom of every screen: every Back is in it, never a small circle. It slides up from below when a screen opens and shows where Back leads: that page's name, with no arrow. Home says Home in letters since 1.1.467. Before that: it was his two eyes, but he is on every screen himself, and there is never a second pair. On Home there is no arc. Coming back to a screen, it is already up.",
  "default": {
   "kind": "back",
   "label": "Back"
  },
  "rule": "Every screen has Back in its bottom arc, one screen back. The only screens without one are in no_back, each with its reason. The device adds a Back to any screen that has neither, and its walk test (tests/host/render11/walk12.c) fails on one.",
  "no_back": [
   {
    "id": "setup_language",
    "on": [
     "puck"
    ],
    "why": "The first setup's language: the page before it found out how the screen is wired"
   },
   {
    "id": "setup_clock",
    "on": [
     "puck"
    ],
    "why": "The first setup's clock: what is before it found out how the screen and the microphone are wired, and nobody goes back into that"
   },
   {
    "id": "setup_mic",
    "on": [
     "puck"
    ],
    "why": "The first setup's microphone: the page before it found out how the screen is wired"
   },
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
    "id": "steps",
    "on": [
     "puck"
    ],
    "why": "First start: the first of the first steps. The setup before it is done, and the way back is what they teach next; its circle goes on"
   },
   {
    "id": "lock",
    "on": [
     "puck"
    ],
    "why": "The page that asks for the PIN at a start and after a pause: nothing is behind it before the right one"
   },
   {
    "id": "restarting",
    "on": [
     "puck"
    ],
    "why": "After a reset: the puck is restarting"
   },
   {
    "id": "game",
    "on": [
     "puck",
     "web"
    ],
    "why": "The game needs the whole glass: a long press goes back to Developer, as its pop-up says"
   },
   {
    "id": "sing",
    "on": [
     "puck",
     "web"
    ],
    "why": "The game needs the whole glass: a long press goes back to Developer, as its pop-up says"
   },
   {
    "id": "ipod",
    "on": [
     "puck",
     "web"
    ],
    "why": "The wheel needs the whole glass:  A long press goes back to Developer, as its pop-up says; MENU goes back too"
   },
   {
    "id": "line",
    "on": [
     "puck",
     "web"
    ],
    "why": "His line runs from rim to rim and the words of the poem stand under it: a long press goes back to Developer, as its pop-up says"
   }
  ],
  "game_popup": "Long press to exit",
  "about_pages": "What Back's arc shows beside its arrow: where it leads. Home is the two eyes, every other page its name, never the word Back; the arc is in that page's own colour, or in its pair turned round where it would not show on this screen. A name with web or device as its key's page id is that build's screen; a page opened by a marble of this file has the marble's words",
  "pages": {
   "home": "Home",
   "create": "Create a seed phrase",
   "have": "I have a seed phrase",
   "settings": "Settings",
   "wallet": "Your wallet",
   "addresses": "My coins",
   "keyask": "Private key",
   "send": "Send",
   "hidden": "Hidden wallet",
   "passphrase": "Passphrase",
   "mywords": "Your words",
   "remove": "Remove",
   "another": "Another wallet",
   "wallets": "Wallets",
   "advanced": "Advanced",
   "testing": "Developer",
   "wallet_name": "Name",
   "watch_key": "Watch key",
   "face": "Screensaver",
   "avatars": "Avatar",
   "clocks": "Clock",
   "page_face": "On every page",
   "palettes": "Colors",
   "mycol": "My colors",
   "globe": "Color globe",
   "swaps": "Trays",
   "swap": "Swap tray",
   "swap_people": "People",
   "swap_slots": "Slots",
   "swap_clicks": "Clicks",
   "swap_slot": "Slot",
   "sim": "Simulator",
   "keyboard": "Keyboard",
   "sound": "Sound",
   "security": "Security",
   "pin": "PIN code",
   "pin_wait": "Require PIN",
   "pin_copy": "Your copy",
   "backup": "Backup",
   "card_wallets": "On this card",
   "card_wallet": "Copy",
   "card_lock": "Lock this copy?",
   "pin_new": "New PIN",
   "general": "General",
   "screen": "Display",
   "about": "About",
   "update": "Software update",
   "reset": "Reset",
   "reset_warn": "Reset",
   "reset_ask": "Reset",
   "home_screen": "Add to Home Screen",
   "language": "Language",
   "newlanguage": "Language",
   "offline": "Offline copy",
   "sound_test": "Sound test",
   "verify": "Verify it",
   "recorder": "Voice recorder",
   "link": "Face to face",
   "link_on": "Face to face",
   "link_done": "Face to face",
   "video": "Video",
   "recordings": "Recordings",
   "recording": "Recording",
   "any": "Any text",
   "story": "Story",
   "poem": "Poem",
   "type": "Your own text",
   "count": "How many words?",
   "spin_count": "How many words?",
   "spin": "Spin a seed phrase",
   "hear": "Receive by sound",
   "heard": "Seed phrase heard",
   "words": "Your words",
   "mnem": "Mnemonic phrase",
   "address": "Address",
   "address_back": "Whole address",
   "hidorder": "Your order",
   "hidstory": "The story",
   "hidkeep": "The order",
   "hidtype": "The story",
   "hidopen": "The order",
   "sendcheck": "Check it",
   "puckpay": "Sign on the device",
   "puckseed": "Play to my device",
   "playto": "Play an address",
   "playout": "Play to a device",
   "replace": "Start another",
   "on_puck": "On this device",
   "on_phone": "On another device",
   "letters": "Letters",
   "ready": "Sign a transaction",
   "paper": "Write on paper"
  }
 },
 "conflict": "If a look is already used on the screen, or matches the screen's own colour, take the same colour's other look, then the next colour in palette order with the same look.",
 "toggle": "A setting with two states flips on a tap of its marble, with no screen of its own, and shows its state under its name. key is the setting it changes, 0 or 1; names are the words for 0 and 1. asks: a change that deletes something opens a question first",
 "kinds": "What an item does. A circle opens a screen, and that is an item with none of these. toggle: a switch, or a sign where it has an icon. pick: a few strengths side by side. kind sign: one thing, done at once. kind step: a value that goes on to the next with each tap. Those four are drawn with no circle, in rows under the screen's name (shared/styles.js signs), and act right there",
 "steps": "Every circle of the page is clearly smaller than the one before it, as shared/styles.js map step says, whatever its r",
 "puck_r": "A circle's radius on the device, px of 180, where it is not to go by its place in the list; as much smaller as the others there where the page is full, down to 85 of 100",
 "pick": "A setting with a few strengths: its marble holds the picker (shared/styles.js picker, picker.in_marble), the one on in a grey circle with its mark, and a tap on another chooses it, with no screen of its own. key is the setting, names the words for 0, 1, 2...; a word that isn't a number gets no mark, and whole words stand in a grey bar as long as they are (signs word_pad). not_with: while that setting is on, why stands in place of the picker and a tap changes nothing",
 "testing": true,
 "testing_about": "true: Settings > General > Advanced has the page Testing and the switch that shows it. false, for the final version: neither is there, in the web app and on the device",
 "screens": {
  "home": {
   "title": "Jonemo",
   "alike": true,
   "inside": 0.205,
   "alike_note": "Its circles are all the same size, on the devices too: They fall like every other screen's, until they lie at the foot of the glass: Home has no bottom arc, since nothing can be pulled up there. inside: how much of the glass the two take together",
   "items": [
    {
     "id": "create",
     "label": "Create a seed phrase",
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
     "label": "I have a seed phrase",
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
     "label": "My coins",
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
     "label": "My coins",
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
     "label": "Show my watch key to another device",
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
    {"id": "sign", "label": "Sign a transaction", "look": ["Glacier", false], "r": 56, "on": ["web"], "about": "A payment that another device made is scanned or heard here, checked and signed, and its signed code goes back. On the device it stands on home_kept"},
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
     "label": "Play to my device",
     "look": [
      "Glacier",
      true
     ],
     "r": 54,
     "on": [
      "web"
     ],
     "about": "The words of the wallet that shows, and its passphrase, as sound to the puck's Receive by sound, always sealed with the lock the puck shows"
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
   "title": "Create a seed phrase",
   "about": "Jonemo: where the seed is made. On the web it is made right there, so Create a seed phrase is the screen after this one",
   "items": [
    { "id": "on_puck", "label": "On this device", "look": ["Deep Blue", false], "on": ["puck"] },
    { "id": "on_phone", "label": "On another device", "look": ["Burgundy", true], "on": ["puck"] }
   ]
  },
  "ways": {
   "title": "Create a seed phrase",
   "about": "How the seed is made. On Jonemo its title is On Jonemo",
   "items": [
    { "id": "any", "label": "Any text", "look": ["Deep Blue", false], "r": 92, "on": ["web", "puck"] },
    { "id": "spin", "label": "Spin a seed phrase", "look": ["Burgundy", false], "on": ["web", "puck"] },
    { "id": "mnem", "label": "Mnemonic phrase", "look": ["Citrus", true], "r": 68, "on": ["web", "puck"] }
   ]
  },
  "any": {
   "title": "Any text",
   "about": "A story, or words of your own",
   "items": [
    { "id": "story", "label": "Generate a poem or story", "look": ["Glacier", false], "r": 90, "on": ["web", "puck"] },
    { "id": "type", "label": "Enter my own", "look": ["Lavender", true], "r": 66, "on": ["web", "puck"] },
    { "id": "hidden", "label": "Hidden wallet", "look": ["Silver", false], "r": 52, "on": ["web"] }
   ]
  },
  "count": {
   "title": "Mnemonic phrase",
   "about": "How many words: 12 are enough and the quickest to write down, so that circle is the biggest and lies on the right, 24 comes next, and the others are small",
   "leads": true,
   "items": [
    { "id": "twelve", "label": "12 words", "look": ["Citrus", false], "r": 86, "puck_r": 54, "on": ["web", "puck"] },
    { "id": "twentyfour", "label": "24 words", "look": ["Burgundy", true], "r": 64, "puck_r": 49, "on": ["web", "puck"] },
    { "id": "eighteen", "label": "18 words", "look": ["Sage", false], "puck_r": 32, "on": ["web", "puck"] },
    { "id": "fifteen", "label": "15 words", "look": ["Indigo", true], "puck_r": 32, "on": ["web", "puck"] },
    { "id": "twentyone", "label": "21 words", "look": ["Lavender", false], "puck_r": 32, "on": ["web", "puck"] }
   ]
  },
  "have": {
   "title": "I have a seed phrase",
   "about": "What is on your paper",
   "leads": true,
   "items": [
    { "id": "type_words", "label": "Type 12 to 24 words", "look": ["Lavender", false], "r": 88, "on": ["web", "puck"] },
    { "id": "type_text", "label": "Type my own text", "look": ["Deep Blue", false], "on": ["web", "puck"] },
    { "id": "watch", "label": "Scan watch key", "look": ["Burgundy", true], "r": 66, "on": ["web"] },
    { "id": "hidden", "label": "Hidden wallet", "look": ["Silver", false], "r": 50, "on": ["web"] },
    { "id": "sound", "label": "Receive by sound", "look": ["Citrus", true], "on": ["web", "puck"] },
    { "id": "hear_watch", "label": "Receive watch key", "look": ["Burgundy", true], "on": ["puck"], "about": "The keys stay on another device; this one shows its coins and sends what that one signs" },
    { "id": "sd", "label": "Load from SD", "look": ["Sage", false], "on": ["puck"] }
   ]
  },
  "wallets": {
   "title": "Wallets",
   "about": "Only with two or more; before the circle here comes one for each wallet (js/circle-many.js; the device has six at most)",
   "items": [
    {"id": "delete_wallet", "label": "Delete the open one", "look": ["Burgundy", true], "r": 48, "on": ["puck"], "about": "The same page as Reset, for this one seed"},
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
   "title": "Name",
   "sub": "Only you see it. It says nothing about the words."
  },
  "another": {
   "title": "Another wallet",
   "sub": "The one you have stays open too",
   "words": { "wallet": "Wallet", "added": "is open", "open": "Open", "delete": "Delete {name}?", "wiped": "Deleted", "now": "{name} is open now." },
   "items": [
    {
     "id": "create",
     "label": "Create a seed phrase",
     "look": ["Burgundy", false],
     "on": ["web", "puck"],
     "edge": 1.14
    },
    {
     "id": "have",
     "label": "I have a seed phrase",
     "look": ["Burgundy", true],
     "on": ["web", "puck"],
     "edge": 1.14
    }
   ]
  },
  "address": {
   "title": "",
   "about": "One address straight on its coin's colour, up and down for more, with its marbles. The puck has no Copy and no Share",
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
      "web",
      "puck"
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
     "label": "Other side",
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
  "home_watch": {
   "title": "Jonemo",
   "about": "Home while only another device's watch key is here",
   "leads": true,
   "items": [
    { "id": "addresses", "label": "My coins", "look": ["Citrus", false], "on": ["puck"] },
    { "id": "forget", "label": "Forget watch key", "look": ["Burgundy", false], "on": ["puck"] },
    { "id": "settings", "label": "Settings", "look": ["Deep Blue", false], "on": ["puck"], "arc": true }
   ]
  },
  "home_kept": {
   "title": "Jonemo",
   "about": "Puck: Home while a seed is kept on the puck",
   "leads": true,
   "leads_note": "The first is the next step, so it is the biggest and lies on the right: the watch key, and once that was out, sign",
   "items": [
    {
     "id": "watch_key",
     "label": "Show my watch key to another device",
     "look": [
      "Sage",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "sign",
     "label": "Sign a transaction from another device",
     "look": [
      "Glacier",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "wipe",
     "label": "Wipe the device",
     "look": [
      "Burgundy",
      false
     ],
     "on": [
      "puck"
     ]
    },
    {
     "id": "addresses",
     "label": "My coins",
     "look": [
      "Citrus",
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
   "inside": 0.42,
   "inside_note": "How much of the glass its circles take together; shared/styles.js map.inside on every other screen",
   "about": "Four circles, and Wi-Fi on Jonemo. What only one of the two has stands on its own page: on",
   "items": [
    {"id": "general", "label": "General", "look": ["Starlight", false], "r": 58, "on": ["web", "puck"]},
    {"id": "security", "label": "Security", "look": ["Silver", true], "r": 56, "on": ["web", "puck"]},
    {"id": "screen", "label": "Display", "look": ["Glacier", true], "r": 54, "on": ["web", "puck"]},
    {"id": "avatars", "label": "Avatar", "look": ["Burgundy", true], "r": 50, "on": ["web", "puck"]},
    {"id": "wifi", "label": "Wi-Fi", "look": ["Citrus", false], "r": 48, "on": ["puck"], "about": "The network it joins to look for new versions and amounts; the web app has the phone's"}
   ]
  },
  "general": {
   "title": "General",
   "steps": true,
   "items": [
    {"id": "update", "label": "Software update", "look": ["Deep Blue", true], "r": 64, "on": ["puck"]},
    {"id": "about", "label": "About", "look": ["Glacier", false], "r": 58, "on": ["web", "puck"]},
    {"id": "clock", "label": "Date & Time", "look": ["Lavender", true], "r": 60, "on": ["puck"]},
    {"id": "language", "label": "Language", "look": ["Citrus", false], "r": 54, "on": ["web", "puck"], "about": "Left out as long as there is only one"},
    {"id": "home_screen", "label": "Add to Home Screen", "look": ["Lavender", false], "r": 52, "on": ["web"], "when": "can_add", "about": "Only where it can be done, and not once the app runs from there (js/circle-add.js)"},
    {"id": "advanced", "label": "Advanced", "look": ["Starlight", false], "r": 50, "on": ["web", "puck"], "when": "testing", "about": "All the switches that aren't the user's"},
    {"id": "restart", "label": "Restart", "look": ["Burgundy", true], "r": 48, "on": ["puck"], "about": "Where the iPhone has Shut Down. At once, unless a wallet that is kept nowhere would go with it"},
    {"id": "testing", "label": "Developer", "look": ["Sage", true], "r": 46, "on": ["web", "puck"], "when": "show_tests", "about": "The last and the smallest: experiments that most likely go"}
   ]
  },
  "screen": {
   "title": "Display",
   "steps": true,
   "about": "Everything about how it looks",
   "items": [
    {"id": "flat", "label": "Flat look", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "flat", "names": ["Off", "On"]}},
    {"id": "light", "label": "Invert colors", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "light", "names": ["Off", "On"]}, "about": "The two colors of every circle change places. Off to start with: 0 in shared/settings.js light, the dark first screen"},
    {"id": "hand", "label": "Mirror", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "hand", "names": ["Off", "On"]}, "about": "The circles stand the other way round, left and right"},
    {"id": "face", "label": "Screensaver", "look": ["Burgundy", false], "r": 64, "on": ["web", "puck"]},
    {"id": "timing", "label": "Brightness", "look": ["Glacier", false], "r": 60, "on": ["web", "puck"]},
    {"id": "colors", "label": "Colors", "look": ["Citrus", false], "r": 62, "on": ["web", "puck"]},
    {"id": "page_face", "label": "On every page", "look": ["Sage", true], "r": 58, "on": ["web", "puck"]},
    {"id": "rotation", "label": "Rotation", "look": ["Lavender", true], "r": 56, "on": ["puck"]},
    {"id": "guide", "label": "Show tips", "look": ["Indigo", false], "on": ["web", "puck"], "toggle": { "key": "guide", "names": ["Off", "On"] }, "about": "He comes up and says what to do on each screen"}
   ]
  },
  "about": {
   "title": "About",
   "words": {"version": "Version", "signed": "Signed", "released": "Released", "why": "Why is Jonemo safe?", "memory": "Memory", "storage": "Storage", "used": "used of", "card": "SD card", "none": "None", "strange": "Can't be read"},
   "about": "Its name, the version, and what is free: a line each under the name. card, none, strange: the SD card, with none in, and with one that Jonemo can't read. signed: when the puck's version was signed; made: when it was made, until it knows that. released: when the web app's version was put online, which has no signature of its own. why: the row under them that opens a text right there (shared/reading.js) and closes it again. On the web also how to verify it, and an offline copy",
   "items": [
    {"id": "verify", "label": "Verify it", "look": ["Deep Blue", true], "r": 50, "on": ["web"]},
    {"id": "offline", "label": "Offline copy", "look": ["Lavender", false], "r": 52, "on": ["web"]},
    {"id": "site", "label": "aftpeople.net", "look": ["Burgundy", false], "r": 50, "on": ["web"], "when": "alone", "about": "Opened by itself, it has a way back to the site it is on"}
   ]
  },
  "pin": {
   "title": "PIN code",
   "about": "Settings > Security > PIN code, only on Jonemo, and the pages that ask for the PIN. The three circles are there with a PIN on; without one the page says what it is good for and sets one. waits: how long after he falls asleep, or after the screen goes dark where there is none, it is asked for again, in seconds, for the setting pin_wait; a longer one than before needs the PIN first. {n}: a number, {t}: a time, {name}: a wallet. least: under the dots of a new one, whose OK is gray until there are so many; from then on more stands there. hardens, checks: what the ring stands for, with three moving dots after it, as after card_wait",
   "items": [
    {"id": "pin_wait", "label": "Require PIN", "look": ["Glacier", false], "r": 64, "on": ["puck"]},
    {"id": "pin_change", "label": "Change it", "look": ["Lavender", true], "r": 56, "on": ["puck"]},
    {"id": "pin_off", "label": "Turn it off", "look": ["Burgundy", false], "r": 56, "on": ["puck"]}
   ],
   "waits": [[0, "Immediately"], [30, "30 seconds"], [60, "1 minute"], [120, "2 minutes"], [300, "5 minutes"]],
   "words": {
    "on": "On", "off": "Off", "wait": "after it goes to sleep", "wait_dark": "after the screen goes dark", "always": "Signing always asks for it", "longer": "Longer needs your PIN",
    "why": "It keeps out whoever picks the device up. Someone with a computer can still get in.", "set": "Set a PIN",
    "none_kept": "Save seed phrase to device memory is off, so none is kept here and there is nothing to lock.",
    "first": "Would you like to set up a PIN code?", "first_no": "Not now",
    "yours": "Your PIN", "installs": "Your PIN installs {t}", "locked": "Locked", "new": "New PIN", "again": "Confirm your PIN", "again_says": "Enter the same PIN again", "differ": "Not the same.\nNew PIN", "forgot": "Forgot your PIN?", "ok": "OK", "least": "Type at least {n} digits", "some": "{n} of at least {n}", "have": "{n} digits.\nTap OK, or add more", "most_there": "{n} digits, that's the most", "hardens": "Hardening your PIN", "checks": "Checking your PIN",
    "easy": "Easy to guess", "easy_says": "This is one of the first that anyone tries.", "easy_no": "Pick another", "easy_yes": "Use it",
    "done": "Your PIN is on", "done_says": "If you forget it, you have to reset the device. Then only your backup can restore your coins.", "changed": "New PIN set", "changed_says": "If you forget it, you have to reset the device. Then only your backup can restore your coins.",
    "failed": "Not changed", "failed_says": "Jonemo could not write it down. Everything is as it was. Try again.",
    "wrong": "Not that one", "next": "Next try in {t}", "left": "{n} tries left", "left_one": "1 try left", "wrong_left": "Not that one, {n} left", "last": "After that, the seed phrase kept here is erased.", "plugged": "Keep it plugged in", "same": "Same one again", "forgot_long": "Forgot PIN",
    "no_room": "Not enough memory", "no_room_says": "Wait a moment and try again. If this stays, turn the device off and on.", "no_room_button": "Try again",
    "fault": "Not checked", "fault_says": "Jonemo could not write the try down, so it did not look. This did not count.",
    "gone": "Erased", "gone_says": "That was the tenth wrong PIN. The seed phrase is gone from the device. Only your written words bring it back.",
    "unread": "The lock can't be read", "unread_says": "Nothing was erased. Get the newest version, or reset the device in Settings, Security.",
    "turn_off": "Turn the PIN off?", "turn_off_says": "The seed phrase then lies on the device unlocked, as before.", "turn_off_button": "Turn off", "turned_off": "The PIN is off",
    "forget_too": "This turns the PIN off too."
   }
  },
  "pin_copy": {
   "title": "Your copy",
   "about": "Before a PIN goes on, and before another wallet goes behind it: the tenth wrong PIN erases all of them, so each should be on paper or on an SD card first. Skip for now goes on without one, by the two circles of shared/styles.js roam; Backup says so, with Copy it now, until there is one. A wallet that came from the card in the puck is not asked about",
   "items": [
    {"id": "copy_paper", "label": "On paper", "look": ["Glacier", false], "r": 70, "on": ["puck"]},
    {"id": "copy_card", "label": "SD card", "look": ["Sage", false], "r": 58, "on": ["puck"]},
    {"id": "copy_show", "label": "Show my words", "look": ["Burgundy", true], "r": 58, "on": ["puck"]},
    {"id": "copy_skip", "label": "Skip for now", "look": ["Indigo", true], "r": 58, "on": ["puck"]}
   ],
   "words": {
    "sub": "10 wrong PINs erase the seed phrase from this device. Where would you like to keep a copy?", "sub_of": "10 wrong PINs erase the wallets from this device. Where would you like to keep a copy of {name}?", "asks": "What is word {n}?", "asks_text": "Fill in the blank:\n\"{word} _____\"", "test": "Check your copy", "skips": "Skip the check", "acts": " skip continue ok okay cancel ignore next back done yes no enter exit close open save send start stop delete remove erase reset confirm accept agree approve return select undo retry repeat update finish forget hold wait tap swipe press push pull go ", "test_skip": "Skip the check?", "test_skip_says": "One mistake loses everything.", "text": "Your text", "text_says": "Write it exactly like this", "with_pass": "Its passphrase has to be there too.",
    "wrong": "Not that word", "wrong_says": "Compare your paper once more. Then there are three new questions.", "right": "Your copy is good", "right_says": "It brings {name} back if anything happens to the device.",
    "skip": "Skip the copy?", "skip_says": "Lost device, lost coins.", "none": "{name} has no copy yet", "none_short": "No copy yet",
    "card_none": "No SD card", "card_put": "Put in an SD card", "card_none_says": "Put one in, and it goes on by itself.", "card_wait_in": "Waiting for an SD card", "card_wait_other": "Waiting for another card", "card_wait_out": "Waiting for the card", "card_other": "This card is full", "card_other_says": "It already holds {n} wallets. Use another one.",
    "card_failed": "Not written", "card_failed_says": "The copy on the SD card could not be read back. Try another card.", "card_out": "Now take the card out", "card_out_says": "The words on it can be read by anyone. Keep it as safe as paper."
   }
  },
  "backup": {
   "title": "Backup",
   "about": "Only while a wallet has no copy, which the page names; else Backup is card_wallets at once",
   "items": [
    {"id": "copy_now", "label": "Copy it now", "look": ["Citrus", false], "r": 66, "on": ["puck"], "about": "Where to keep the copy: screens.pin_copy"},
    {"id": "card_list", "label": "SD card", "look": ["Sage", false], "r": 50, "on": ["puck"], "about": "screens.card_wallets"}
   ]
  },
  "card_wallets": {
   "title": "On this card",
   "about": "Settings > Security > Backup, and I have a seed phrase > Load from SD: the copies on the SD card in the puck, each with its name and whether it is locked. Backup has a circle more, for the open wallet. A copy is never written over; each is a file of its own. most: so many are shown on one card",
   "items": [
    {"id": "card_add", "label": "Add this wallet", "look": ["Sage", false], "r": 58, "on": ["puck"]}
   ],
   "words": {
    "one": "1 wallet", "many": "{n} wallets", "older": "Older copy", "is_open": "not locked", "is_pin": "locked", "is_password": "locked", "is_broken": "can't be read",
    "sub_open": "not locked", "sub_pin": "locked with a PIN", "sub_password": "locked with a password", "sub_broken": "can't be read", "saved": "saved {day}"
   }
  },
  "card_wallet": {
   "title": "Copy",
   "about": "One of the copies on the card. Its page has its name as the title",
   "items": [
    {"id": "card_open", "label": "Open it", "look": ["Burgundy", false], "r": 66, "on": ["puck"]},
    {"id": "card_erase", "label": "Erase it", "look": ["Indigo", false], "r": 54, "on": ["puck"]}
   ],
   "words": {
    "password": "Its password", "password_wrong": "Not that password", "pin": "Its PIN", "pin_wrong": "Not that PIN", "opening": "Opening the copy", "same": "This copy is good", "same_says": "It holds the wallet that is open now.",
    "broken": "Can't open it", "broken_says": "This copy is damaged, or a newer Jonemo wrote it.", "erase_ask": "Erase {name}?", "erase_says": "Only this copy goes.", "erased_not": "Not erased", "erased_not_says": "The card may be locked. Look at the small switch on its side."
   }
  },
  "card_lock": {
   "title": "Lock this copy?",
   "sub": "With a password, it's more secure, even if someone finds the card",
   "about": "Three ways to write a copy, each with a page that says what speaks for it and against it. The password is what is suggested, so it is the biggest and first. A password and a PIN go on with Next; only Not locked has the better way beside it once more. Where the setup was told Locked, only the first two are left, as a question: which",
   "items": [
    {"id": "lock_password", "label": "Password", "look": ["Burgundy", false], "r": 74, "on": ["puck"]},
    {"id": "lock_pin", "label": "PIN", "look": ["Lavender", false], "r": 50, "on": ["puck"]},
    {"id": "lock_open", "label": "Not locked", "look": ["Citrus", false], "r": 50, "on": ["puck"]}
   ],
   "words": {
    "which": "Password or PIN?", "password": "With a password", "password_says": "More secure if you lose the card. If you forget the password, only your paper helps.", "pin": "With a PIN", "pin_says": "A computer can guess a PIN fast. A long password is safer. If you forget it, only your paper helps.",
    "open": "Not locked", "open_says": "Whoever has this card has your coins. It works even if you forget your PIN.", "dont": "Don't lock", "lock": "Lock it",
    "type": "Password", "least": "At least {n} letters", "again": "The same once more", "differ": "Not the same. Again", "pin_new": "PIN for this card", "pin_again": "The same PIN again", "pin_differ": "Not the same.\nPIN for this card",
    "locking": "Locking the copy", "done": "It's on the card", "done_password": "Write its password on paper too. Without it, this copy can't be opened.", "done_pin": "Write its PIN on paper too. Without it, this copy can't be opened.", "done_open": "Take the card out and keep it as safe as your paper.",
    "there": "It's there already", "there_says": "This card has a copy of this wallet that isn't locked.", "not_done": "Not written", "not_done_says": "The card could not be written. Check that it is in properly and try again.",
    "is_locked": "This copy is locked", "is_locked_says": "If you forget its password, it can't bring your coins back.", "paper": "My paper", "add_open": "Add one not locked"
   }
  },
  "reset": {
   "title": "Reset",
   "about": "Settings > Security > Reset, on the web app and on Jonemo. Switches, all off whenever the page is opened from Security, and one button, dim until one is on. Then a page that stands still and says what goes, by the switches that are on (ask, says), with Next. Then the two circles that bounce about (shared/styles.js roam), over the same question and one short line (line; on the device bare_line where there is no seed phrase,): each is to be held, one after the other, and the first is forgotten when the second takes too long. Then a countdown with Press to cancel reset, the ring running back, and what is lost with it: lose, with more than one wallet lose_more, and lose_card where only a backup on the card goes; a page back cancels too, and nothing is erased before 0. How long, and where all of it stands: shared/styles.js erase. {rec}: what the voice recorder keeps, or nothing. A wallet's own Delete, with more than one, is the same page",
   "rows": [
    { "id": "memory", "label": "The device's memory", "ask": "Erase the memory?", "says": "Your settings and seed phrase will be deleted. Only your paper or a copy on a card brings it back.", "more": "Your settings and every seed phrase will be deleted. Only your paper or copies on a card bring them back.", "bare": "Your settings will be deleted. No seed phrase is on the device.", "line": "Your seed phrase goes too.", "bare_line": "All your settings go.", "on": ["puck"] },
    { "id": "card", "label": "The SD card", "none": "No SD card in", "ask": "Erase the SD card?", "says": "Everything on it will be deleted: recordings{rec} and every copy of a wallet.", "line": "Everything on it goes.", "on": ["puck"] },
    { "id": "app", "label": "The app's memory", "ask": "Erase the app's memory?", "says": "Settings, colors, balances and the watch key will be deleted. Only your paper brings your wallet back.", "line": "Your wallet goes too.", "on": ["web"] }
   ],
   "both": { "ask": "Erase device memory and SD card?", "says": "Your seed phrase will be deleted from both. Only your paper brings it back.", "more": "Your seed phrases will be deleted from both. Only your paper brings them back.", "bare": "Everything on both will be deleted, even a seed phrase on the card.", "line": "Everything on both goes." },
   "seed": { "ask": "Delete {name}?", "says": "Its seed phrase will be deleted from the device. Only your paper or a copy on a card brings it back.", "line": "Its seed phrase goes too." },
   "words": { "button": "Reset", "hold": "Hold for {n} sec", "keep": "Hold", "in": "Resetting in", "now": "Resetting", "cancel": "Press to cancel reset", "lose": "You will need your original words, or you will not be able to restore your coins.", "lose_more": "You will need the original words of every wallet, or you will not be able to restore your coins.", "lose_card": "The backup on the card will be deleted too. Without another copy of your words, you will not be able to restore your coins.", "done": "Erased", "restarts": "Restarting", "failed": "Not erased", "failed_card": "The SD card could not be erased. Check it is in properly and try again.", "failed_memory": "The device's memory could not be erased. Try again.", "card_done": "The SD card is empty now." }
  },
  "face": {
   "title": "Screensaver",
   "after": { "label": ["Start after"], "key": "saver_s", "on_key": "saver_on" },
   "who": ["Jonemo", "My avatar", "Random"],
   "glide": { "label": "Seconds", "ways": ["Jump", "Glide"] },
   "unset": "Set Date & Time first",
   "preview": "Preview",
   "about": "Settings > Display > Screensaver: four rows, and in each the name ends at the glass's middle line, a check mark stands on it, and what belongs to the name begins on its other side, shared/styles.js live.saver. After how many seconds it starts (after). Show avatar: who it is (who), Jonemo, the avatar made in Create another avatar, which opens by itself when there is none yet, or somebody new each time; a tap on the name opens the page avatars. Show clock: the name of the chosen one, and a tap on it opens the page clocks; in its place unset, while Jonemo doesn't know the time. Seconds: whether the clock has them, the same as No seconds on the page clocks, and beside it (glide) whether they jump from one to the next or go evenly; pale while there is no clock. With both an avatar and a clock whoever it is stands in front of the clock; with neither the screensaver never starts. What belongs to a name that is off is small and faint, and grows in when it is switched on. preview: the area at the foot, which starts the screensaver at once; any touch ends it",
   "items": [
    { "id": "show_face", "label": "Show avatar", "look": ["Citrus", false], "on": ["web", "puck"], "toggle": { "key": "show_face", "names": ["Off", "On"], "box": true } },
    { "id": "show_clock", "label": "Show clock", "look": ["Citrus", false], "on": ["web", "puck"], "toggle": { "key": "show_clock", "names": ["Off", "On"], "box": true } },
    { "id": "show_secs", "label": "Seconds", "look": ["Citrus", false], "on": ["web", "puck"], "toggle": { "key": "show_secs", "names": ["Off", "On"], "box": true } }
   ]
  },
  "clocks": {
   "title": "Clock",
   "names": ["Hands", "Classic", "Orbit", "Digits", "Juggler", "Random"],
   "secs": ["No seconds", "Ball", "Fill", "Hand"],
   "secs_is": "Seconds: {name}",
   "about": "Settings > Display > Screensaver, a tap on the clock's name: one clock at a time, alive and nearly as big as the glass, its name and a dot for each under it. A finger sideways brings the next one, and the one that shows is the one chosen. A finger up or down changes how it shows the seconds (secs, the ways of js/clock-faces.js), at once and for every clock, Random too; no list goes round. names: in the order of js/clock-faces.js, and Random, another one every minute, last. Juggler needs somebody who juggles, and is left out while Show avatar is off",
   "items": []
  },
  "avatars": {
   "title": "Avatar",
   "about": "Settings > Avatar, and a tap on the avatar's name on Screensaver: whoever was chosen stands on it, alive, his name and a dot for each under him, over the circles for what he has on and for making one. A finger sideways brings the next of who on the page face, and the one that shows is the one chosen; My avatar is left out while there is none. Back leads to where it was opened",
   "items": [
    { "id": "parts", "label": "Parts", "look": ["Lavender", false], "on": ["web", "puck"] },
    { "id": "avatar", "label": "Create another avatar", "look": ["Sage", true], "on": ["web", "puck"] }
   ]
  },
  "page_face": {
   "title": "On every page",
   "who": ["Jonemo", "My avatar"],
   "kinds": ["Digital", "Analog"],
   "size": { "label": "Size", "names": ["Small", "Medium", "Large"] },
   "about": "Settings > Display > On every page: three rows as on the page face, shared/styles.js live.every. Eyes: whose (who), Jonemo's or those of the avatar made in Create another avatar, which opens by itself when there is none yet. Clock: the time, small, in digits or as a tiny clock with two hands (kinds). Size: how large that time is, pale while there is no clock. Both may be on: then the eyes stand above and the time right under them, as one piece, in the place the eyes have on each page; where that is tight both get smaller together. While Jonemo doesn't know the time there is none. This page has them too, at its top, so every choice shows on it at once",
   "items": [
    { "id": "page_eyes", "label": "Eyes", "look": ["Sage", true], "on": ["web", "puck"], "toggle": { "key": "page_eyes", "names": ["Off", "On"], "box": true } },
    { "id": "page_clock", "label": "Clock", "look": ["Sage", true], "on": ["web", "puck"], "toggle": { "key": "page_clock", "names": ["Off", "On"], "box": true } }
   ]
  },
  "parts": {
   "title": "Parts",
   "about": "Settings > Avatar > Parts: a wheel over all of him, with a check mark at each name; a tap on one puts that part on or takes it off. They stand in the order in which he puts them on in his show (js/circle-show.js STAGES), and what only an avatar has beside its neighbors. part: which part of an avatar, js/avatar-parts.js, bit: its place in js/avatar-stage.js BOXES; an avatar's are kept as one number, av_parts, with a bit for each. key: Jonemo's own setting for it; one without a key is something he doesn't have, one without a bit something only he has. fixed: always on. his: what it is called on him; on an avatar it is called what that one wears there. Only what the chosen one has is on the wheel, and with Random all of it",
   "items": [],
   "checks": [
    { "label": "Eyes", "fixed": true }, { "key": "brow", "label": "Eyebrows", "part": "brows", "bit": 1 }, { "key": "mouth", "label": "Mouth", "part": "mouth", "bit": 3 }, { "label": "Beard", "part": "beard", "bit": 4 },
    { "key": "lash", "label": "Eyelashes" }, { "key": "nose", "label": "Nose", "part": "nose", "bit": 2 }, { "label": "Cheeks", "part": "marks", "bit": 5 }, { "label": "Glasses", "part": "glasses", "bit": 7 },
    { "key": "hair", "label": "Hair", "part": "hair", "bit": 0 }, { "key": "hands", "label": "Hands", "part": "hands", "bit": 12 }, { "label": "Holding", "part": "hold", "bit": 15 }, { "key": "tie", "label": "Neck", "his": "Tie", "part": "neck", "bit": 11 },
    { "label": "Shirt", "part": "shirt", "bit": 10 }, { "label": "Pants", "part": "pants", "bit": 13 }, { "label": "Shoes", "part": "shoes", "bit": 14 }, { "key": "ears", "label": "Ears", "part": "ears", "bit": 6 },
    { "key": "hat", "label": "Hat", "part": "hat", "bit": 9 }, { "key": "headphones", "label": "Headphones", "part": "phones", "bit": 8 }
   ]
  },
  "clock": {
   "title": "Date & Time",
   "about": "Settings > General > Date & Time, and the same page at the first setup: a row for the hour and one for the minute, each a carousel in the middle of the page, the switch 24-hour beside the hour, without which the hours go to 12 with AM and PM wherever a time of day stands, GMT and how far from it, and two switches side by side: summer time, an hour more, and Set Automatically, with which the time comes over Wi-Fi whenever the puck looks for a new version. While it has, the hour and the minute stand there as one time and can't be turned; with the switch off, or with no word from Wi-Fi yet, they are the two rows. In Settings the area at the foot leads to the date, three rows; at the first setup it is Next, with no way back, and the date is asked for only where there is no Wi-Fi. The puck has no battery, so after a time without power it starts from the later of the time it saved last and the hour its software was made (main/clock.c). The voice recorder asks with all five rows on one page",
   "gmt": "GMT", "summer": "Summer time", "full": "24-hour", "auto": "Set Automatically", "date": "Date",
   "rows": [
    { "id": "year", "label": ["Year"] },
    { "id": "month", "label": ["Month"], "names": ["Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"], "whole": ["January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"] },
    { "id": "day", "label": ["Day"] },
    { "id": "hour", "label": ["Hour"] },
    { "id": "minute", "label": ["Minute"] }
   ]
  },
  "timing": {
   "title": "Brightness",
   "light": { "label": ["Screen", "brightness"], "unit": "%" },
   "about": "All of the light on one page. On Jonemo first how bright it is, a row like the others (light), and at the foot the bulb, which keeps it on (its words are show dims, off and keeps). Between them seconds after the last touch, a word or two to a row (label: on so many rows). sleep: the light goes down; the web app has none that could. never: the last choice of those that have an on_key, after the longest time. Which setting each has: shared/settings.js",
   "rows": [
    { "id": "sleep", "label": ["Dim screen", "after"], "key": "sleep_s", "on_key": "dim_on", "on": ["puck"] },
    { "id": "off", "label": ["Turn off", "screen after"], "key": "off_s", "on_key": "off_on", "on": ["puck"] },
    { "id": "qr", "label": ["Turn off", "QR after"], "key": "qr_s", "on_key": "qr_ends" }
   ],
   "unit": "seconds",
   "never": "Never"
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
    },
    {"id": "speech", "label": "Speech", "look": ["Silver", true], "r": 62, "on": ["puck"], "about": "Speaking in place of typing, tried out and measured: screens.speech. Beside the microphone it uses"}
   ]
  },
  "security": {
   "title": "Security",
   "about": "What keeps the wallet safe. The PIN code is only on Jonemo: the web app keeps no seed, so there is nothing for it to lock. pin says On or Off under its name",
   "items": [
    {"id": "pin", "label": "PIN code", "look": ["Glacier", false], "r": 60, "on": ["puck"]},
    {"id": "backup", "label": "Backup", "look": ["Glacier", true], "r": 60, "on": ["puck"], "about": "The copies of wallets on the SD card: screens.card_wallets. No copy yet stands under its name while a wallet has none, and then screens.backup comes first"},
    {"id": "forget", "label": "Save seed phrase\nto device memory", "look": ["Citrus", false], "on": ["puck"], "toggle": {"key": "forget", "names": ["Off", "On"], "asks": "The switch shows the setting turned round: on while forget is 0. Off, a seed lives in working memory only and is gone at a restart or when the power goes; turning it off deletes the seed kept on the device, so with one kept it asks first. The first setup asks the same (words.js keep) and sets it"}},
    {"id": "keep_card", "label": "Save seed phrase\nto SD card", "look": ["Citrus", true], "on": ["puck"], "toggle": {"key": "keep_card", "names": ["Off", "On"]}, "about": "On, every seed phrase that is made or entered gets a copy on an SD card, and where none is kept on the device a start asks for the card. The first setup asks the same. Turned on with a wallet open, its copy is made at once"},
    {"id": "add_wallet", "label": "Add another wallet", "look": ["Lavender", false], "r": 60, "on": ["web", "puck"], "when": "open", "about": "One wallet is the usual way, and only here can there be more: with two or more this circle is Wallets. when: only with a wallet open"},
    {"id": "reset", "label": "Reset", "look": ["Burgundy", true], "r": 56, "on": ["web", "puck"], "about": "Here and not under General, as an iPhone has it: it is about the seed phrase. Somebody who forgot the PIN gets to it from the page that asks for it"}
   ]
  },
  "update": {
   "title": "Software update",
   "leads": true,
   "inside": 0.17,
   "about": "Jonemo only (it joins Wi-Fi, loads a new version, installs it and restarts by itself, with as little to do as possible). One page does it all, whether somebody pressed Check now or he found it himself (main/ui.c nv); install, cancel: its two bars where it asks, closes: what is said there with a wallet open; words: wherever a new version is offered, on Jonemo, on jonemo.com/install and in the web app, it says both",
   "words": { "have": "You have", "can_get": "You can get", "newest": "The latest version as of\nthe last check", "put_off": "Put off until", "offer": "New update", "version": "Version", "loading": "Downloading", "checks": "Checking downloaded signature", "valid": "Signature valid", "writes": "Writing", "both": "Downloading and writing", "copy": "Checking written signature", "swaps": "Switching", "swapped": "Switched", "loaded": "Downloaded", "installs": "Switching to v%s in", "tries": "Trying again", "restarts": "Restarting", "of": "of", "mb": "MB", "speed_kb": "@ %d KB/s", "speed_b": "@ %d B/s", "time_left": "about %s remaining", "minute": "minute", "minutes": "minutes", "seconds": "seconds", "soon": "%s is almost ready", "again": "Jonemo looks again by himself in a minute", "swipe": "Swipe up\nto cancel", "released": "Released", "plugged": "Keep it plugged in", "stop": "Cancel the update?", "stop_offer": "Update later?", "keep": "Keep updating", "now": "Update now", "cancel": "Cancel update", "later": "Later", "skip": "Skip this version", "install": "Update", "closes": "It closes your open wallet" },
   "items": [
    {
     "id": "upd_look",
     "label": "Auto check",
     "look": [
      "Glacier",
      false
     ],
     "r": 54,
     "row": "middle",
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
     "row": "middle",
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
     "id": "look_now",
     "label": "Check now",
     "look": [
      "Glacier",
      false
     ],
     "puck_r": 54, "r": 68,
     "on": [
      "puck"
     ]
    },
    { "id": "whats_new", "label": "What's new", "look": ["Sage", false], "puck_r": 40, "r": 48, "on": ["puck"], "about": "What the version that is here brought, as the page after an update has it" },
    {
     "id": "from_file",
     "label": "From a file",
     "look": [
      "Lavender",
      true
     ],
     "puck_r": 38, "r": 48,
     "on": [
      "puck"
     ],
     "about": "A phone hands it one over the puck's own network"
    }
   ]
  },
  "palettes": {
   "title": "Colors",
   "about": "Settings > Display > Colors: the ready palettes (palette.sets), the one that is on bigger than the rest. Those named after a coin look as that coin does, its colors and logo and no name. Random puts on another of palette.schemes with each tap",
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
     "label": "My own",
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
   "about": "Settings > General > Advanced: every switch that isn't the user's, on one page with no circles. Like Developer beside it, it is there only as long as testing (under the screens) is true. row: the switch stands in a list, one over the other, with its name at the left. Those without it on such a page stand side by side, under the row before them. under: it is about that switch, and is pale while that one is off",
   "items": [
    {"id": "bar_on", "label": "Bottom bar", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "bar_on", "names": ["Off", "On"]}, "row": true, "about": "The home bar at the foot of a page. Off: nothing is drawn there, and a swipe up goes back all the same"},
    {"id": "bar_look", "label": "Solid", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "bar_look", "names": ["On", "Off"], "turned": true}, "under": "bar_on", "about": "On: the circles rest on the home bar. Off: it is see-through, and they lie behind it. turned: its setting is 0 where this is on"},
    {"id": "bar_fades", "label": "Fades", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "bar_fades", "names": ["Off", "On"], "box": true}, "under": "bar_on", "about": "The home bar goes a while after a page came up. box: a check box, since it is only about the switch over it"},
    {"id": "letters", "label": "Capitals", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "caps", "names": ["Off", "On"]}, "row": true},
    {"id": "tapzoom", "kind": "step", "label": "Double-tap zoom", "look": ["Citrus", true], "on": ["web"], "row": true},
    {"id": "keys_move", "label": "Growing keys", "look": ["Silver", true], "on": ["puck"], "toggle": {"key": "keys_move", "names": ["Off", "On"]}, "row": true, "about": "Where the words of a seed phrase are typed, the letters that can come next get larger and the others a little smaller, and none of them moves. Off: the others are only paler"},
    {"id": "fps", "label": "Frame rate", "look": ["Silver", false], "on": ["puck"], "toggle": {"names": ["Off", "On"]}, "row": true},
    {"id": "view_size", "kind": "step", "label": "Size on screen", "look": ["Glacier", true], "on": ["web"], "row": true, "about": "Opens the slider for it"},
    {"id": "crash_send", "label": "Send crash reports", "look": ["Silver", true], "on": ["puck"], "toggle": {"key": "crash_send", "names": ["Off", "On"]}, "row": true, "when": "testing", "about": "After a crash or a freeze one report goes out the next time the device is on Wi-Fi anyway (main/crash.h says what is in it); what the last one said stands under the switches"},
    {"id": "upd_no_pin", "label": "Update without PIN", "look": ["Silver", true], "on": ["puck"], "toggle": {"key": "upd_no_pin", "names": ["Off", "On"]}, "row": true, "when": "testing", "about": "Only while a PIN is set, and only as long as testing (under the screens) is true. Off: the PIN is asked for before a new version is taken. On: it goes as if there were none, over the Wi-Fi with Auto update by itself, and from a phone's file. Only a signed, newer one is taken either way. Turning it on asks for the PIN"},
    {"id": "show_tests", "label": "Developer options", "look": ["Silver", true], "on": ["web", "puck"], "toggle": {"key": "show_tests", "names": ["Off", "On"]}, "row": true, "when": "testing", "about": "Off: the circle Developer is gone from General, and what was chosen there goes on working"}
   ]
  },
  "testing": {
   "title": "Developer",
   "steps": true,
   "about": "Settings > General > Developer: only circles, purely experiments and what tries the app itself. None of it will be in the final version, where testing (under the screens) is false",
   "items": [
    {"id": "swap", "label": "Swap tray", "look": ["Glacier", false], "r": 58, "on": ["web", "puck"], "about": "Sample coins only"},
    {"id": "recorder", "label": "Voice recorder", "look": ["Burgundy", true], "r": 60, "on": ["web", "puck"]},
    {"id": "link", "label": "Face to face", "look": ["Deep Blue", true], "r": 58, "on": ["web"], "about": "Two phones pass a sample picture by QR codes, screen to screen: screens.link"},
    {"id": "line", "label": "Line stories", "look": ["Deep Blue", false], "r": 56, "on": ["web", "puck"], "about": "The fellow who is one line acts out poems made on the spot"},
    {"id": "simulator", "label": "Simulator", "look": ["Lavender", true], "r": 60, "on": ["web", "puck"], "about": "Every setting of how the circles move and lie, on one screen"},
    {"id": "load_times", "label": "Update times", "look": ["Citrus", true], "r": 52, "on": ["puck"], "about": "How long the last download, a new version or the speech files, took to fetch, to make room for and to write"},
    {"id": "sound", "label": "Sound", "look": ["Sage", true], "r": 50, "on": ["web", "puck"]},
    {"id": "game", "label": "Game", "look": ["Burgundy", false], "r": 48, "on": ["web", "puck"]},
    {"id": "ipod", "label": "Music", "look": ["Lavender", false], "r": 48, "on": ["web", "puck"]},
    {"id": "video", "label": "Video", "look": ["Glacier", true], "r": 48, "on": ["web"]},
    {"id": "sing", "label": "Sing", "look": ["Citrus", false], "r": 46, "on": ["web", "puck"]}
   ]
  },
  "speech": {
   "title": "Speech",
   "about": "Developer > Sound > Speech, on the puck: under its name what the last speaking took and what the last Speed check measured, and both come back to it",
   "items": [
    {"id": "speak", "label": "Speak", "look": ["Silver", true], "r": 62, "on": ["puck"], "about": "The keyboard with its microphone, to try speaking in place of typing (esp32/main/hear.c)"},
    {"id": "speech_check", "label": "Speed check", "look": ["Glacier", true], "r": 58, "on": ["puck"], "about": "How quick the reading of speech is, with the same sound every time and nobody speaking"}
   ]
  },
  "video": {
   "title": "Video",
   "about": "Developer > Video, on the web only. Jonemo makes a video of himself, to send to someone: his show, his dance, or whatever the person does on a second Jonemo that knows no words, keys or addresses. words: all it says",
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
    "title": "Video",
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
    "failed": "The video wasn't made. It stops when you leave the page or the screen goes dark.",
    "no_video": "This browser can't make a video. On an iPhone it takes iOS 16.4 or later. On a computer, use Chrome, Edge or Safari.",
    "not_here": "Not in a video",
    "not_here_say": "Words, keys and addresses stay out of it",
    "file": "Jonemo.mp4"
   }
  },
  "link": {
   "title": "Face to face",
   "about": "Developer > Face to face, on the web only, since it takes a camera. Two phones are held screen to screen, one of them upside down and shifted, so that each front camera looks at the middle of the other screen. One sends a sample picture as QR codes, the other answers with codes of its own. No words, keys or addresses go through it. words: all it says",
   "items": [
    {"id": "receive", "label": "Receive", "look": ["Glacier", false], "r": 46, "on": ["web"]},
    {"id": "send", "label": "Send", "look": ["Deep Blue", false], "r": 58, "on": ["web"]}
   ],
   "words": {
    "how": "Hold two phones screen to screen, one upside down, about 10 cm apart.",
    "looks": "Each front camera looks at the middle of the other screen.",
    "camera": "Allow the camera",
    "sent": "It's across",
    "got": "It's here",
    "took": "{n} bytes in {s} seconds",
    "codes": "{n} codes, up to {most} bytes in one",
    "eye": "Camera: {fps} pictures a second, {read} of 100 read, {ms} ms each",
    "again": "Again"
   }
  },
  "recorder": {
   "title": "Voice recorder",
   "about": "Developer > Voice recorder. Nothing records before a press on Record, and nothing is written before it. words: all it says; words_web: what the web app says in their place, and of its own: there it's on this phone, and a recording can be saved as a file. tints: the pale colors the recordings go round in. more: the edge circle to the older ones",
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
    "plays": "Kept on this device only", "save_file": "Save file", "saved_file": "It's in your downloads", "not_saved": "It didn't save. Try again.",
    "full": "This device is full", "nearly": "Nearly full", "no_room": "This device is full", "no_room_say": "Delete some recordings, or save them as files first.",
    "no_mic_say": "Let this page use the microphone, then press Record.", "not_made_say": "This browser keeps nothing for this page. A private window may be why.", "not_deleted_say": "Try again.",
    "too": "Your N recordings go too.", "too_one": "Your recording goes too."
   }
  },
  "game": { "title": "", "about": "Developer > Game: no words of its own; how to leave it is bottom_arc.game_popup. Its numbers: shared/styles.js game" },
  "sing": {
   "title": "", "about": "Developer > Sing. how: how it is played, there at the start. web: what only a page has to say, since a phone asks before a page may listen: keeps stands under how; the others stand in its place, big and small, while the phone asks (ask), when it was not allowed (no), when there is no microphone (none) and when the phone let go of it (tap)",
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
   "title": "", "about": "Developer > Line stories. next: what stands under the ground between two stories",
   "next": "Tap for another story"
  },
  "ipod": {
   "title": "", "about": "Developer > Music: its lists, each row with the list it opens, if any; a list with each and count has rows made of the word and a number. menu: the word at the top of the wheel; how: the line under the list; only: what a row without a list says. Just menus: nothing plays",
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
   "words": { "space": "space" },
   "on": ["puck"],
   "about": "The keyboard for the round glass (shared/styles.js typing), wherever something is typed on Jonemo: a text, the words of a seed, a passphrase, the Wi-Fi password. The web app has the phone's"
  },
  "sim": { "title": "Simulator", "items": [], "least": 0.12, "demo": ["One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight"], "reset": "Defaults",
   "rows": [
    { "id": "gravity", "label": "Gravity" }, { "id": "bounce", "label": "Bounce" }, { "id": "glide", "label": "Glide" }, { "id": "attract", "label": "Attraction" }, { "id": "reach", "label": "Pull reach" },
    { "id": "gap", "label": "Gap" }, { "id": "size", "label": "Size" }, { "id": "edge_size", "label": "Edge size" }, { "id": "edge_deep", "label": "Edge depth" }, { "id": "edge_gap", "label": "Edge gap" }, { "id": "glass", "label": "Glass" }
   ],
   "about": "General > Developer > Simulator: how the circles move and lie, tried on real ones. In place of Interaction, Edge circles and Sliders" },
  "avatar": {
   "title": "Create another avatar", "items": [], "words": {
   "who": "Somebody new", "hint": "Swipe for a new one", "person": "Person", "move": "Moves", "random": "Random", "of": "of", "use": "Select", "used": "He's on your screensaver now",
   "attrs": { "style": "Style", "size": "Size", "height": "Height", "build": "Build", "len": "Length", "apart": "Apart", "sleeve": "Sleeves", "color": "Color", "trim": "Trim" },
   "ends": { "size": ["small", "big"], "height": ["short", "tall"], "build": ["slim", "broad"], "len": ["short", "long"], "apart": ["close", "apart"], "sleeve": ["short", "long"] } },
   "about": "Settings > Avatar > Create another avatar (task 27): the words on its screen. The names of the parts, their styles and the moves are data of their own, js/avatar-parts.js and js/avatar-moves.js, which the device's tables come from too"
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
    "help_4": "Swipe it around, or press Spin. It asks first"
   }
  }
 },
 "edge": "An item with edge peeks in from the screen's edge, like the circle it opens: the number is its weight, times shared/styles.js map.sizes for General > Developer > Simulator. An item without lies inside the screen."
};
/* END-SHARED-MENU-JSON */
