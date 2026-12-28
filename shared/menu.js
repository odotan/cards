/* One menu for the web app and the puck (Ofir 2026-12-25 07:38). The web app reads window.SHARED_MENU; the puck's
   build reads the JSON between the two SHARED-MENU-JSON lines below and makes its C header from it. Change a label,
   an order or a colour here, and both follow. */
/* SHARED-MENU-JSON */
window.SHARED_MENU = {
 "about": "One menu for the web app and the puck (Ofir 2026-12-25 07:38: 'written in one place... implemented in two places... an exclude list or an include list for the web or for the puck'). Each screen lists its marbles in order of importance. look is [palette colour name, inverse]: false is the light colour with its ink, true is the ink colour with the light colour on it. Home is the base dark blue, so its marbles all use the light look there, where a dark marble would hardly show. A screen's own colour is the look of the marble that opened it, so no item uses its parent's look. on says which builds show it. r is the web app's marble radius (the puck sizes by order). Labels, titles and notes are written here only.",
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
  "sets": [
    { "name": "Jonemo" },
    { "name": "Bitcoin", "from": "Gruvbox", "pairs": [["#8EC07C", "#273920"], ["#FB5F4D", "#2A0F0C"], ["#F7931A", "#32210F"], ["#D3869B", "#361921"], ["#B8BB26", "#363711"], ["#FABD2F", "#514018"], ["#83A598", "#1D2522"], ["#EBDBB2", "#5A4A20"], ["#D5C4A1", "#4D4129"]] },
    { "name": "Ethereum", "from": "Dracula", "pairs": [["#8BE9FD", "#1C535F"], ["#FF79C6", "#4F1737"], ["#BD93F9", "#282A36"], ["#FF6E6E", "#411313"], ["#50FA7B", "#1A5B2B"], ["#F1FA8C", "#595F1C"], ["#9AA8E0", "#222C54"], ["#D9D9D2", "#414139"], ["#FFB86C", "#5B3C1A"]] },
    { "name": "Solana", "from": "Catppuccin", "pairs": [["#94E2D5", "#1F544B"], ["#F5C2E7", "#5F1C4C"], ["#CBA6F7", "#1E1E2E"], ["#B4BEFE", "#1C255F"], ["#A6E3A1", "#255421"], ["#F9E2AF", "#5F4A1C"], ["#89B4FA", "#1B345D"], ["#F38BA8", "#551929"], ["#FAB387", "#5F351C"]] },
    { "name": "Litecoin", "from": "Nord", "pairs": [["#88C0D0", "#203B43"], ["#D08770", "#2D1913"], ["#D8DEE9", "#2E3440"], ["#B48EAD", "#251B23"], ["#A3BE8C", "#2E3A25"], ["#EBCB8B", "#5B451A"], ["#81A1C1", "#1A242D"], ["#CB7E85", "#241213"], ["#8FBCBB", "#263938"]] },
    { "name": "Dogecoin", "from": "Rosé Pine", "pairs": [["#9CCFD8", "#25474D"], ["#EB6F92", "#350F1A"], ["#F6C177", "#26233A"], ["#C4A7E7", "#3B2159"], ["#8FBF9F", "#25392C"], ["#F9DDB1", "#5F451C"], ["#8FB4C9", "#23343E"], ["#D3D0E8", "#312C4E"], ["#EBBCBA", "#582422"]] },
    { "name": "Stellar", "from": "Solarized", "pairs": [["#2EB1A7", "#0E2725"], ["#E66E6C", "#2A0D0C"], ["#EEE8D5", "#002B36"], ["#898DD0", "#121324"], ["#97AD00", "#262A0C"], ["#C99800", "#2A220C"], ["#449EDD", "#0C1D2A"], ["#93A1A1", "#212424"], ["#EB7443", "#2A150C"]] }
  ],
  "sets_note": "Settings > Colors > Palettes (Ofir 2026-12-28 05:38: 'let's call them according to some crypto coin... all palettes have a base color and an inverse color', chosen 'by some good color schemes that have been published'). Jonemo is the default one, in pairs. The others have their colors from the open scheme named in from, in the places of order: the third pair is the base one, light and dark; every light color has a dark partner of its own hue, deep enough to read on (contrast 5.8 or more). The first three ready palettes until 1.1.480 had one dark color for all, so a screen's dark circles were alike and others took their places",
  "note": "The default palette, in this order. A look names a colour; with another palette picked in Colors, the colour at the same place in that palette is used. The base pair is the Home screen (dark) and the space around it (light)."
 },
 "app": {
  "about": "Where the web app is (Ofir 2026-12-26 10:31: 'let's put it on puck dot any dot network'; 10:32: 'either one is the official domain'; 14:37: he bought jonemo.com, and johnemo.com, which forwards to it). The only place that says it: whatever names or links the app takes it from here. create: opens it at Create a wallet",
  "address": "jonemo.com",
  "create": "#create",
  "phone": { "scan": "Scan this to make it on your phone", "bring": "Write it down, then bring it here", "sound": "Seed by sound", "type": "Type the words" }
 },
 "middle": {
  "about": "The screens in the middle of something with a next step: making or bringing a wallet, typing words, paying, signing. The screensaver never moves their circles about, on the puck and in the web app (Ofir 2026-12-26 10:26: 'I'm generating a phrase, and then the screensaver started, which meant that all the bubbles started moving around, and if I ... wanted to press it, I would have to kind of chase it around'). The light goes down and off as elsewhere. By the ids of bottom_arc.pages",
  "pages": ["create", "have", "on_puck", "on_phone", "any", "poem", "type", "word", "count", "words", "mnem", "letters", "paper", "hidden", "hidorder", "hidpoem", "hidkeep", "hidleave", "hidtype", "hidopen", "passphrase", "send", "sendcheck", "puckpay", "puckseed", "ready", "replace", "remove", "keyask", "factory_reset"]
 },
 "show": {
  "about": "What the bulb over his show says while it is up (Ofir 2026-12-27 01:53 to 01:57: 'it fades in, and there's the message says tap to keep light on or off, and tap again to activate the interface'): what a tap on it does, and one anywhere else. circle-show.js LIGHT touch() is what they do",
  "bulb": ["Tap the bulb: light on or off", "Tap anywhere else to go back"],
  "web": ["The light stays on here", "Tap anywhere to go back"],
  "web_note": "In the web app the light never dims, so there the bulb is no switch: it only says so, once, a few seconds after the show starts (Ofir 2026-12-28 00:39: 'the light should never dim on the web app... But we should pop it up just to make sure the user is aware of it')"
 },
 "bottom_arc": {
  "about": "The bottom arc (Ofir 07:28; named by Ofir 08:04, it was called the dome) at the bottom of every screen: every Back is in it, never a small circle. It slides up from below when a screen opens and shows where Back leads: that page's name, with no arrow (Ofir 2026-12-26 03:30). Home says Home in letters since 1.1.467 (Ofir 2026-12-26 18:47: 'that light blue sort of like curved smile... I don't know where that's coming from', of the bent bar before it). Before that: it was his two eyes, but he is on every screen himself, and there is never a second pair (Ofir 15:11: 'I have two sets of eyes... obviously that's wrong'). On Home there is no arc. Coming back to a screen, it is already up.",
  "default": {
   "kind": "back",
   "label": "Back"
  },
  "rule": "Every screen has Back in its bottom arc, one screen back (Ofir 2026-12-25 08:21: 'virtually everything should have a back... the only reason it shouldn't have a back is if you started a process and you need to finish it'). The only screens without one are in no_back, each with its reason. The puck adds a Back to any screen that has neither, and its walk test (tests/host/render11/walk12.c) fails on one.",
  "no_back": [
   {
    "id": "home",
    "on": [
     "puck",
     "web"
    ],
    "why": "Home: nothing is behind it. It said Welcome there until 1.1.421; 'the eyes are what we need' (Ofir 2026-12-26 03:30)"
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
    "why": "First start: the time of day, after the microphone; Next goes on. From Settings > Display it has Back"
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
    "why": "The game needs the whole glass: a long press goes back to Extras, as its pop-up says (Ofir 08:27)"
   },
   {
    "id": "sing",
    "on": [
     "puck",
     "web"
    ],
    "why": "The game needs the whole glass: a long press goes back to Extras, as its pop-up says (Ofir 08:27)"
   },
   {
    "id": "ipod",
    "on": [
     "puck",
     "web"
    ],
    "why": "The wheel needs the whole glass: 'don't have that back button on there because you cannot click the entire thing' (Ofir 09:11). A long press goes back to Extras, as its pop-up says; MENU goes back too"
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
   "wallet_more": "More",
   "wallet_name": "Name",
   "watch_key": "Watch key",
   "face": "Face",
   "palettes": "Palettes",
   "make": "Make one",
   "mycol": "My colors",
   "globe": "Color globe",
   "swaps": "Trays",
   "swap": "Swap tray",
   "swap_people": "People",
   "swap_slots": "Slots",
   "swap_clicks": "Clicks",
   "swap_slot": "Slot",
   "shading": "Shading",
   "display": "Display",
   "colors": "Colors",
   "interaction": "Interaction",
   "sound": "Sound",
   "security": "Security",
   "extras": "Extras",
   "update": "Update software",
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
   "poem": "Your poem",
   "type": "Your own text",
   "word": "Change a word",
   "count": "How many words?",
   "words": "Your words",
   "mnem": "Mnemonic phrase",
   "address": "Address",
   "hidorder": "Your order",
   "hidpoem": "The poem",
   "hidkeep": "The order",
   "hidtype": "The poem",
   "hidopen": "The order",
   "sendcheck": "Check it",
   "puckpay": "Sign on Jonemo",
   "puckseed": "Play to my Jonemo",
   "replace": "Start another",
   "on_puck": "On Jonemo",
   "on_phone": "On my phone",
   "letters": "Letters",
   "ready": "Sign a payment",
   "paper": "Write on paper"
  }
 },
 "conflict": "If a look is already used on the screen, or matches the screen's own colour, take the same colour's other look, then the next colour in palette order with the same look.",
 "toggle": "A setting with two states flips on a tap of its marble, with no screen of its own, and shows its state under its name (Ofir 2026-12-25 09:52: 'Let's toggle them from outside without needing to press to get inside'). key is the setting it changes, 0 or 1; names are the words for 0 and 1. asks: a change that deletes something opens a question first",
 "pick": "A setting with a few strengths: its marble holds the picker (shared/styles.js picker, picker.in_marble), the one on in a grey circle with its mark, and a tap on another chooses it, with no screen of its own (Ofir 2026-12-26 03:03: 'give me a setting for the domed screen', 'with the one time and three thing'). key is the setting, names the words for 0, 1, 2...; a word that isn't a number gets no mark. not_with: while that setting is on, why stands in place of the picker and a tap changes nothing",
 "quick": { "say": ["Tap here to invert the colors,", "or hold for more."], "items": [ { "id": "palettes", "words": ["Palettes"] }, { "id": "invert", "words": ["Invert"] }, { "id": "edges", "words": ["Edge", "circles"] } ],
  "about": "The quick button at the top of Home, on the web (Ofir 2026-12-28 00:35). No light switch there: on the web the light never dims" },
 "screens": {
  "home": {
   "title": "Jonemo",
   "items": [
    {
     "id": "create",
     "label": "Create a wallet",
     "look": [
      "Burgundy",
      false
     ],
     "r": 82,
     "on": [
      "web",
      "puck"
     ],
     "edge": 1.14
    },
    {
     "id": "have",
     "label": "I have a wallet",
     "look": [
      "Burgundy",
      true
     ],
     "r": 72,
     "on": [
      "web",
      "puck"
     ],
     "edge": 1.14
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
   "about": "Web: Home while a wallet is open on the page. Nothing here makes or brings another one (Ofir 2026-12-28 08:06: 'I already have a wallet... I shouldn't have to click create a wallet or I have a wallet')",
   "items": [
    {
     "id": "wallet",
     "label": "Your wallet",
     "look": [
      "Burgundy",
      false
     ],
     "r": 88,
     "on": [
      "web"
     ],
     "edge": 1.1
    },
    {
     "id": "addresses",
     "label": "Addresses",
     "look": [
      "Citrus",
      true
     ],
     "r": 72,
     "on": [
      "web"
     ],
     "edge": 1.14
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
   "about": "Web: the open wallet, inside the circle (Ofir 2026-12-25 09:39: 'when I choose these words, I'm taken to the old Square interface'). The puck has the same on its Home, home_kept",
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
      true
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
      true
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
     "about": "Ofir 2026-12-25 12:19: moved into the circle; it was only in the Classic view"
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
     "about": "Ofir 2026-12-26 10:07: 'I want to seed by sound from the web app'. The words of the wallet that shows, and its passphrase, as sound to the puck's Seed by sound, always sealed with the lock the puck shows"
    },
    {
     "id": "which",
     "label": "Showing",
     "look": [
      "Silver",
      true
     ],
     "r": 48,
     "on": [
      "web"
     ],
     "about": "Only while a hidden wallet is open: which of the two is shown, the actual or the apparent one; a tap changes it"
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
  "wallet_one": {
   "about": "Your wallet while there is more than one: its face and name, Addresses and Your words from wallet, and this for all the rest (js/circle-many.js)",
   "items": [
    {
     "id": "more",
     "label": "More",
     "look": ["Silver", true],
     "r": 40,
     "on": ["web"]
    }
   ]
  },
  "wallet_more": {
   "title": "More",
   "items": [
    {
     "id": "name",
     "label": "Name",
     "look": ["Citrus", true],
     "r": 48,
     "on": ["web"]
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
   "words": { "wallet": "Wallet", "added": "is open", "new_face": "Another face" },
   "items": [
    {
     "id": "create",
     "label": "Create a wallet",
     "look": ["Burgundy", false],
     "on": ["web"],
     "edge": 1.14
    },
    {
     "id": "have",
     "label": "I have a wallet",
     "look": ["Burgundy", true],
     "on": ["web"],
     "edge": 1.14
    }
   ]
  },
  "address": {
   "title": "",
   "about": "One address straight on its coin's colour (Ofir 2026-12-26 02:21), up and down for more, with its marbles; the puck, offline, has only the eye",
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
     "label": "Copy",
     "look": [
      "Citrus",
      true
     ],
     "r": 21,
     "on": [
      "web"
     ],
     "icon": "copy"
    },
    {
     "id": "share",
     "label": "Share",
     "look": [
      "Sage",
      true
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
      true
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
     "label": "Sign a payment",
     "look": [
      "Burgundy",
      false
     ],
     "on": [
      "puck"
     ],
     "edge": 1.08
    },
    {
     "id": "watch_key",
     "label": "Watch key",
     "look": [
      "Sage",
      true
     ],
     "on": [
      "puck"
     ],
     "edge": 0.84
    },
    {
     "id": "addresses",
     "label": "Addresses",
     "look": [
      "Citrus",
      true
     ],
     "on": [
      "puck"
     ],
     "edge": 0.94
    },
    {
     "id": "wipe",
     "label": "Wipe Jonemo",
     "look": [
      "Silver",
      true
     ],
     "on": [
      "puck"
     ],
     "edge": 0.76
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
   "inside": 1.0,
   "inside_note": "How much of the glass its circles take together (Ofir 2026-12-26 10:23: 'let's make the marbles bigger because right now they're occupying about half ... let's make them occupy like 70%'); shared/styles.js map.inside on every other screen",
   "items": [
    {
     "id": "circle_size",
     "label": "Edge circles",
     "look": [
      "Glacier",
      true
     ],
     "r": 58,
     "on": [
      "web",
      "puck"
     ],
     "about": "How big the circles are that peek in from the edge, and how far apart: two sliders with the circles round them (Ofir 2026-12-28 05:14; until 1.1.481 Small, Medium, Large)"
    },
    {
     "id": "guide",
     "label": "Guide",
     "look": [
      "Indigo",
      true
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
     "about": "His eyes come up and say what to do on each screen (Ofir 2026-12-26 07:43: 'a mentor and somebody that helps you move around the interface and gives you instructions'; 08:43: 'let's build both')"
    },
    {
     "id": "light",
     "label": "Invert colors",
     "look": [
      "Citrus",
      false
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
     "about": "Dark mode is on to start with. Off, the two colors of every circle change places (Ofir 2026-12-26 06:21: 'maybe like a dark mode switch'; 'they should just be the inverses of each other'; 09:16: 'we need a dark mode switch, remember?'). It saves light in shared/settings.js: 0 is dark, 1 is light, so the first name is the one for dark"
    },
    {
     "id": "display",
     "label": "Display",
     "look": [
      "Sage",
      true
     ],
     "r": 50,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "screensaver",
     "label": "Screensaver",
     "look": [
      "Silver",
      true
     ],
     "r": 46,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "colors",
     "label": "Colors",
     "look": [
      "Citrus",
      true
     ],
     "r": 64,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "interaction",
     "label": "Interaction",
     "look": [
      "Lavender",
      true
     ],
     "r": 48,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "sound",
     "label": "Sound",
     "look": [
      "Burgundy",
      true
     ],
     "r": 52,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "security",
     "label": "Security",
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
     "id": "update",
     "label": "Update software",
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
      "Burgundy",
      false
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
     "about": "Ofir 2026-12-26 18:13: 'like a home screen icon... somewhere where it makes sense and doesn't clutter'. Only where it can be done, and not once the app runs from there (js/circle-add.js)"
    }
   ]
  },
  "display": {
   "title": "Display",
   "sub": "Tap one to change it",
   "items": [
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
     "id": "brightness",
     "label": "Brightness",
     "look": [
      "Indigo",
      false
     ],
     "on": [
      "puck"
     ],
     "edge": 1.0
    },
    {
     "id": "rotation",
     "label": "Rotation",
     "look": [
      "Starlight",
      true
     ],
     "on": [
      "puck"
     ],
     "edge": 0.84
    },
    {
     "id": "letters",
     "label": "Letters",
     "look": [
      "Burgundy",
      true
     ],
     "r": 54,
     "on": [
      "web",
      "puck"
     ],
     "toggle": {
      "key": "caps",
      "names": [
       "Normal",
       "Capitals"
      ]
     }
    },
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
     "id": "dome",
     "label": "Dome",
     "look": [
      "Glacier",
      true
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
     ],
     "edge": 0.76
    },
    {
     "id": "view_size",
     "label": "Size on screen",
     "look": [
      "Indigo",
      true
     ],
     "r": 54,
     "on": [
      "web"
     ]
    },
    {
     "id": "hand",
     "label": "Held in",
     "look": [
      "Glacier",
      false
     ],
     "r": 52,
     "on": [
      "web"
     ],
     "toggle": {
      "key": "hand",
      "names": [
       "Right hand",
       "Left hand"
      ]
     }
    },
    {
     "id": "tapzoom",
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
    }
   ]
  },
  "face": {
   "title": "",
   "about": "Display > Face: a page of check boxes with him at the top, so each change shows on him (Ofir 2026-12-26 02:09: 'let's make one page with check boxes for the different elements', 'And have a preview when we select it'). Row by row in two columns; more rows than fit scroll under him. Of a group only one is on at a time: headphones or ear buds.",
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
   "about": "The puck's time of day, on the page of Screensaver and Interaction: four rows, each a carousel (Ofir 2026-12-26 10:17: 'we should have the ability to set the clock... at setup you should set the clock'). The puck has no battery, so after a time without power it starts from the later of the time it saved last and the hour its software was made (main/clock.c). At the first setup the same page stands with Next in place of Back. The year follows by itself",
   "rows": [
    { "id": "month", "label": ["Month"], "names": ["Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"] },
    { "id": "day", "label": ["Day"] },
    { "id": "hour", "label": ["Hour"] },
    { "id": "minute", "label": ["Minute"] }
   ]
  },
  "interaction": {
   "title": "Interaction",
   "about": "How the circles move: the same page as Screensaver, with four rows (Ofir 2026-12-26 09:06: 'If we go to the screensaver settings... We have four like carousels, right? We should have the exact same interface, for those four other parameters'). Every change drops a ball, on the left and on the right in turn, and every tap drops one from that spot, also on a carousel, which only a swipe turns here (09:06). Fall time and Gravity are one number seen two ways. Up to 1.1.430 each was a page of its own behind a circle",
   "rows": [
    {
     "id": "fall",
     "label": [
      "Fall",
      "time"
     ]
    },
    {
     "id": "gravity",
     "label": [
      "Gravity"
     ]
    },
    {
     "id": "elasticity",
     "label": [
      "Elasticity"
     ]
    },
    {
     "id": "inertia",
     "label": [
      "Inertia"
     ]
    }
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
      true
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
      true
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
      "web"
     ],
     "about": "One wallet is the usual way, and only here can there be more (Ofir 2026-12-28 09:09: 'the main interface doesn't show you add an additional key when you've already added a key, but under the settings, you can find that'). when: only with a wallet open"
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
      true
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
      "Glacier",
      true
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
   "title": "Update software",
   "about": "Jonemo only (Ofir 2026-12-26 09:20: it joins Wi-Fi, loads a new version, installs it and restarts by itself, with as little to do as possible). words: wherever a new version is offered, on Jonemo, on jonemo.com/install and in the web app, it says both (2026-12-27 03:34: 'you should tell me what version I have and what version I can download')",
   "words": { "have": "You have", "can_get": "You can get", "newest": "the newest", "updated": "New version updated" },
   "items": [
    {
     "id": "update_mode",
     "label": "Update by itself?",
     "look": [
      "Glacier",
      false
     ],
     "r": 70,
     "on": [
      "puck"
     ],
     "pick": {
      "key": "upd_mode",
      "names": [
       "Yes",
       "Ask",
       "No"
      ],
      "says": [
       "While it rests",
       "It asks you first",
       "Only with Look now"
      ]
     },
     "about": "Yes: a new version is taken while the puck rests. Ask: it says so and waits. No: only when Look now is tapped"
    },
    {
     "id": "wifi",
     "label": "Wi-Fi",
     "look": [
      "Citrus",
      true
     ],
     "r": 52,
     "on": [
      "puck"
     ],
     "about": "The network it joins to look, picked on a phone once"
    },
    {
     "id": "look_now",
     "label": "Look now",
     "look": [
      "Sage",
      true
     ],
     "r": 52,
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
      "web"
     ],
     "about": "An avatar out of 19 parts, with moves (task 27; Ofir 2026-12-28 00:18: 'let's put it in the extras menu and like the create avatar option')"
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
      true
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
     "about": "The fellow who is one line acts out poems made on the spot (task 18; Ofir 2026-12-26 22:17)"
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
      true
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
      true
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
     "id": "sliders",
     "label": "Sliders",
     "look": [
      "Glacier",
      true
     ],
     "r": 50,
     "on": [
      "web"
     ],
     "about": "To try what a finger can do on the round screen (Ofir 2026-12-28 05:14: 'let's create such an interface for trying swiping on the screen')"
    },
    {
     "id": "about",
     "label": "About",
     "look": [
      "Citrus",
      true
     ],
     "r": 54,
     "on": [
      "web",
      "puck"
     ]
    },
    {
     "id": "classic",
     "label": "Classic view",
     "look": [
      "Sage",
      true
     ],
     "r": 50,
     "on": [
      "web"
     ]
    }
   ]
  },
  "video": {
   "title": "Make a video",
   "about": "Extras > Make a video, on the web only (Ofir 2026-12-27 02:11: 'just export a screenshot like that without me needing to record a screenshot'). Jonemo makes a video of himself, to send to someone: his show, his dance, or whatever the person does on a second Jonemo that knows no words, keys or addresses. words: all it says",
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
      true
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
      true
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
   "about": "Extras > Voice recorder (Ofir 2026-12-26 10:02: 'make a voice recorder', 'let's put it on the extras screen'; 10:18: 'let's just use the same interface concept for everything', so the recordings are circles). Nothing records before a press on Record, and nothing is written before it. words: all it says; words_web: what the web app says in their place, and of its own: there it's on this phone, and a recording can be saved as a file. tints: the pale colors the recordings go round in. more: the edge circle to the older ones",
   "items": [
    {
     "id": "record",
     "label": "Record",
     "look": [
      "Burgundy",
      false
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
     "edge": 0.9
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
  "colors": {
   "title": "Colors",
   "items": [
    {
     "id": "palettes",
     "label": "Palettes",
     "look": [
      "Lavender",
      true
     ],
     "r": 60,
     "on": [
      "web",
      "puck"
     ],
     "edge": 1.05
    },
    {
     "id": "make",
     "label": "Make one",
     "look": [
      "Glacier",
      true
     ],
     "r": 54,
     "on": [
      "web",
      "puck"
     ],
     "edge": 0.76
    },
    {
     "id": "mine",
     "label": "My colors",
     "look": [
      "Burgundy",
      true
     ],
     "r": 56,
     "on": [
      "web",
      "puck"
     ],
     "edge": 0.88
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
     "edge": 0.7,
     "when": "shaded",
     "about": "Not there with Flat look on, which has no shading, nor on the small Jonemo, which draws none"
    }
   ]
  },
  "edges": { "title": "Edge circles", "items": [], "words": { "size": "Size", "gap": "Gap", "demo": ["One", "Two", "Three", "Four"] } },
  "sliders": { "title": "Sliders", "items": [], "words": { "up": "up and down", "across": "sideways", "sides": "One on each side", "next": "Tap here for the next" } },
  "avatar": {
   "title": "Create avatar", "items": [], "words": {
   "who": "Somebody new", "hint": "Swipe for a new one", "person": "Person", "move": "Moves",
   "attrs": { "style": "Style", "size": "Size", "height": "Height", "build": "Build", "len": "Length", "apart": "Apart", "sleeve": "Sleeves", "color": "Color", "trim": "Trim" },
   "ends": { "size": ["small", "big"], "height": ["short", "tall"], "build": ["slim", "broad"], "len": ["short", "long"], "apart": ["close", "apart"], "sleeve": ["short", "long"] } },
   "about": "Extras > Create avatar (task 27): the words on its screen. The names of the parts, their styles and the moves are data of their own, js/avatar-parts.js and js/avatar-moves.js, which the device's tables come from too"
  },
  "swap": {
   "title": "Swap trays",
   "about": "The swap tray (Ofir 2026-12-26 07:58 and 19:22, task 20): people sit in slots, what lies before them goes round, and what lands before a slot is split between the people in it. He doesn't want them called a group. Sample coins only: samples says so on the first page, and spin_note on the button that spins",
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
   "about": "How strong the shading is (Ofir 2026-12-26 09:23: 'the shading is too prominent... maybe we can make an interface to adjust all that on the screen. While I'm watching'): the same page as Screensaver, with three rows, and the page itself shows each change. Light is the light edge at the top left, Dark the dark one at the bottom right, Fade how a page goes from light at its top to dark at its foot. In per cent of the shading as it was; the steps are in shared/settings.js",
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
 "edge": "An item with edge peeks in from the screen's edge, like the circle it opens: the number is its weight, times shared/styles.js map.sizes for Settings > Edge circles. An item without lies inside the screen."
};
/* END-SHARED-MENU-JSON */
