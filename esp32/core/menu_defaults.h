/* menu_defaults.h - made by tools/menu_data.mjs from the app's shared/menu.js. Do not edit by hand. */
/* SHA-256 of shared/menu.js: ac854a63e9f5ab9ef4191050a4d906c32480b2c5d4324f40b23ccf37c7b415a9 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define MENU_PAL_N 9
/* the default palette as the puck keeps it, base first: Deep Blue, Glacier, Burgundy, Lavender, Sage, Citrus, Indigo, Silver, Starlight */
#define MENU_PAL_INIT { { 0xC8D3EA, 0x1C2840 }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E }, { 0xF0E4D3, 0x2E3642 } }
/* a look names a colour by its place in the shared order (Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus, Indigo, Silver, Starlight), as the web app counts it;
   with the default palette on, that colour sits at this place on the puck */
/* the ready palettes, base first, the others in the shared order; the first is the default one */
#define MENU_PALETTE_SETS { { "Jonemo", 9, { { 0xC8D3EA, 0x1C2840 }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E }, { 0xF0E4D3, 0x2E3642 } } }, { "Bitcoin", 9, { { 0xF7931A, 0x32210F }, { 0x8EC07C, 0x273920 }, { 0xFB5F4D, 0x2A0F0C }, { 0xD3869B, 0x361921 }, { 0xB8BB26, 0x363711 }, { 0xFABD2F, 0x514018 }, { 0x83A598, 0x1D2522 }, { 0xEBDBB2, 0x5A4A20 }, { 0xD5C4A1, 0x4D4129 } } }, { "Ethereum", 9, { { 0xBD93F9, 0x282A36 }, { 0x8BE9FD, 0x1C535F }, { 0xFF79C6, 0x4F1737 }, { 0xFF6E6E, 0x411313 }, { 0x50FA7B, 0x1A5B2B }, { 0xF1FA8C, 0x595F1C }, { 0x9AA8E0, 0x222C54 }, { 0xD9D9D2, 0x414139 }, { 0xFFB86C, 0x5B3C1A } } }, { "Solana", 9, { { 0xCBA6F7, 0x1E1E2E }, { 0x94E2D5, 0x1F544B }, { 0xF5C2E7, 0x5F1C4C }, { 0xB4BEFE, 0x1C255F }, { 0xA6E3A1, 0x255421 }, { 0xF9E2AF, 0x5F4A1C }, { 0x89B4FA, 0x1B345D }, { 0xF38BA8, 0x551929 }, { 0xFAB387, 0x5F351C } } }, { "Litecoin", 9, { { 0xD8DEE9, 0x2E3440 }, { 0x88C0D0, 0x203B43 }, { 0xD08770, 0x2D1913 }, { 0xB48EAD, 0x251B23 }, { 0xA3BE8C, 0x2E3A25 }, { 0xEBCB8B, 0x5B451A }, { 0x81A1C1, 0x1A242D }, { 0xCB7E85, 0x241213 }, { 0x8FBCBB, 0x263938 } } }, { "Dogecoin", 9, { { 0xF6C177, 0x26233A }, { 0x9CCFD8, 0x25474D }, { 0xEB6F92, 0x350F1A }, { 0xC4A7E7, 0x3B2159 }, { 0x8FBF9F, 0x25392C }, { 0xF9DDB1, 0x5F451C }, { 0x8FB4C9, 0x23343E }, { 0xD3D0E8, 0x312C4E }, { 0xEBBCBA, 0x582422 } } }, { "Stellar", 9, { { 0xEEE8D5, 0x002B36 }, { 0x2EB1A7, 0x0E2725 }, { 0xE66E6C, 0x2A0D0C }, { 0x898DD0, 0x121324 }, { 0x97AD00, 0x262A0C }, { 0xC99800, 0x2A220C }, { 0x449EDD, 0x0C1D2A }, { 0x93A1A1, 0x212424 }, { 0xEB7443, 0x2A150C } } } }
static const uint8_t MENU_DEF_PLACE[MENU_PAL_N] = { 1, 2, 0, 3, 4, 5, 6, 7, 8 };
typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; const char *pick[4]; uint8_t pick_n, r; const char *why, *says[4]; float edge; bool arc, bulb; } menu_look;      /* bulb: its state is a bulb, lit or not, in place of the two words; arc: it lies in the bottom arc, on a screen that has nothing to go back to; pick: the words of a picker, in its marble of radius r, and the line that stands there while it can not be chosen; ci: the place in the shared order; inv: the inverse look; state: a toggle's words for off and on, shown under its name */
typedef struct { const char *key, *title; uint8_t n; const menu_look *items; float cheeks[3]; } menu_screen;
static const menu_look MENU_I_home[] = { { "create", "Create a wallet", 1, 0, .edge = 0.95f }, { "have", "I have a wallet", 1, 1, .edge = 0.95f }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_address[] = { { "key", "Private key", 1, 1 } };
static const menu_look MENU_I_home_kept[] = { { "sign", "Sign a payment", 1, 0, .edge = 1.08f }, { "watch_key", "Watch key", 4, 1, .edge = 0.84f }, { "addresses", "Addresses", 5, 1, .edge = 0.94f }, { "wipe", "Wipe Jonemo", 7, 1, .edge = 0.76f }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_settings[] = { { "guide", "Guide", 6, 1, { "Off", "On" } }, { "light", "Invert colors", 5, 0, { "On", "Off" }, .bulb = true }, { "display", "Display", 4, 1 }, { "screensaver", "Screensaver", 7, 1 }, { "colors", "Colors", 5, 1 }, { "sound", "Sound", 1, 1 }, { "security", "Security", 8, 1 }, { "update", "Update software", 7, 0 }, { "extras", "Extras", 1, 0 } };
static const menu_look MENU_I_display[] = { { "clock", "Clock", 4, 1 }, { "brightness", "Brightness", 6, 0 }, { "rotation", "Rotation", 8, 1 }, { "letters", "Capitals", 1, 1, { "Off", "On" } }, { "flat", "Flat look", 7, 1, { "Off", "On" } }, { "face", "Face", 3, 0 }, { "hand", "Left hand", 0, 0, { "Off", "On" } } };
#define MENU_CHECKS_FACE { { "brow", "Eyebrows", NULL }, { "lash", "Eyelashes", NULL }, { "nose", "Nose", NULL }, { "mouth", "Mouth", NULL }, { "hair", "Hair", NULL }, { "tie", "Bow tie", NULL }, { "hat", "Cap", NULL }, { "buds", "Ear buds", "ears" }, { "headphones", "Headphones", "ears" }, { "show_buds", "Show: ears", NULL }, { "show_headphones", "Show: phones", NULL } }   /* a page of check boxes: each box's setting, its words, the group of which only one is checked, and the words of a row of choices */
#define MENU_CHECKS_FACE_N 11
static const menu_look MENU_I_interaction[] = { { "inertia", "Inertia", 5, 0 }, { "gravity", "Gravity", 4, 0 }, { "fall", "Fall time", 0, 0 }, { "elasticity", "Elasticity", 1, 0 } };
static const menu_look MENU_I_factory_reset[] = { { "keep_seed", "Keep the seed", 0, 0 }, { "delete_seed", "Delete the seed", 4, 1 }, { "delete_all", "Delete seed and card", 5, 0 } };
static const menu_look MENU_I_sound[] = { { "microphone", "Microphone", 0, 0 }, { "sound_test_puck", "Sound test", 4, 1 }, { "setup_again", "Set up again", 5, 1 } };
static const menu_look MENU_I_security[] = { { "export_sd", "Export to the SD card", 0, 0 }, { "delete_seed_now", "Delete the seed", 1, 0 }, { "erase_sd", "Erase the SD card", 4, 1 }, { "forget", "Forget on restart", 5, 0, { "Off", "On" } }, { "factory_reset", "Factory reset", 3, 1 }, { "why_safe", "Why it is safe", 7, 0 }, { "phrase_or_seed", "Phrase or seed?", 8, 1 } };
static const menu_look MENU_I_update[] = { { "update_mode", "Update by itself?", 0, 0, .pick = { "Yes", "Ask", "No" }, .pick_n = 3, .r = 65, .says = { "At every start", "It asks you first", "Only with Look now" } }, { "wifi", "Wi-Fi", 5, 1 }, { "look_now", "Look now", 4, 1 }, { "from_file", "From a file", 3, 1 } };
static const menu_look MENU_I_advanced[] = { { "circle_size", "Edge circles", 0, 1 }, { "dome", "Dome", 0, 1, .pick = { "Off", "1", "2", "3" }, .pick_n = 4, .r = 61, .why = "Not with Flat look" }, { "shading", "Shading", 4, 0 }, { "fps", "Frame rate", 7, 0, { "Off", "On" } }, { "interaction", "Interaction", 3, 1 } };
static const menu_look MENU_I_extras[] = { { "avatar", "Create avatar", 2, 0 }, { "swap", "Swap tray", 2, 0 }, { "practice", "Word list practice", 0, 1 }, { "line", "Line stories", 2, 1 }, { "game", "Game", 1, 1 }, { "sing", "Sing", 4, 1, .edge = 0.90f }, { "ipod", "iPod", 3, 1, .edge = 0.74f }, { "recorder", "Voice recorder", 6, 1 }, { "advanced", "Advanced", 7, 1 }, { "about", "About", 5, 1 } };
static const menu_look MENU_I_recorder[] = { { "record", "Record", 1, 0 }, { "recordings", "Recordings", 0, 1, .edge = 0.90f } };
static const menu_look MENU_I_colors[] = { { "palettes", "Palettes", 3, 1, .edge = 1.05f }, { "make", "Make one", 0, 1, .edge = 0.76f }, { "mine", "My colors", 1, 1, .edge = 0.88f } };
static const menu_screen MENU_SCREENS[] = { { "home", "Jonemo", 3, MENU_I_home, { 0.320f, 0.650f, 0.360f } }, { "wallet_name", "NAME", 0, NULL }, { "address", "", 1, MENU_I_address }, { "home_kept", "Jonemo", 5, MENU_I_home_kept }, { "settings", "Settings", 9, MENU_I_settings }, { "display", "Display", 7, MENU_I_display }, { "clock", "Clock", 0, NULL }, { "interaction", "Interaction", 4, MENU_I_interaction }, { "screensaver", "Screensaver", 0, NULL }, { "factory_reset", "Factory reset", 3, MENU_I_factory_reset }, { "sound", "Sound", 3, MENU_I_sound }, { "security", "Security", 7, MENU_I_security }, { "update", "Update software", 4, MENU_I_update }, { "advanced", "Advanced", 5, MENU_I_advanced }, { "extras", "Extras", 10, MENU_I_extras }, { "recorder", "Voice recorder", 2, MENU_I_recorder }, { "colors", "Colors", 3, MENU_I_colors }, { "edges", "Edge circles", 0, NULL }, { "sliders", "Sliders", 0, NULL }, { "avatar", "Create avatar", 0, NULL }, { "swap", "Swap trays", 0, NULL }, { "shading", "Shading", 0, NULL } };
#define MENU_SCREENS_N 22
/* the screens without Back in the bottom arc and why: */
/*   update: The screens of a new version: a tap anywhere is the way out, and says so */
/*   home: Home: nothing is behind it. It said Welcome there until 1.1.421;  */
/*   splash: The opening: it goes on to Home by itself */
/*   screen_setup: First start: the puck needs to know which screen setting shows a picture before anything else can be seen */
/*   mic_setup: First start: picking the microphone, with no screen before it. From Settings > Sound it has Back */
/*   clock_setup: First start: the time of day, after the microphone; Next goes on. From Settings > Display it has Back */
/*   restarting: After a factory reset: the puck is restarting */
/*   game: The game needs the whole glass: a long press goes back to Extras, as its pop-up says */
/*   sing: The game needs the whole glass: a long press goes back to Extras, as its pop-up says */
/*   ipod: The wheel needs the whole glass:  A long press goes back to Extras, as its pop-up says; MENU goes back too */
/*   line: His line runs from rim to rim and the words of the poem stand under it: a long press goes back to Extras, as its pop-up says */
#define MENU_NO_BACK_N 11
static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { "update", "home", "splash", "screen_setup", "mic_setup", "clock_setup", "restarting", "game", "sing", "ipod", "line" };
#define MENU_GAME_POPUP "Long press to exit"
#define MENU_EDGES_SIZE "Size"
#define MENU_EDGES_GAP "Gap"
#define MENU_EDGES_DEMO { "One", "Two", "Three", "Four" }
#define MENU_EDGES_DEMO_N 4
#define MENU_QUICK_SAY { "Tap here to invert the colors,", "or hold for more." }
static const struct { const char *id; const char *words[2]; } MENU_QUICK[] = { { "palettes", { "Palettes" } }, { "invert", { "Invert" } } };
#define MENU_SHOW_BULB { "Tap the bulb: light on or off", "Tap anywhere else to go back" }   /* what the bulb over his show says: a tap on it, and one elsewhere */
/* what the bottom arc calls the page Back leads to */
#define PAGE_HOME "Home"
#define PAGE_CREATE "Create a wallet"
#define PAGE_HAVE "I have a wallet"
#define PAGE_SETTINGS "Settings"
#define PAGE_WALLET "Your wallet"
#define PAGE_ADDRESSES "Addresses"
#define PAGE_KEYASK "Private key"
#define PAGE_SEND "Send"
#define PAGE_HIDDEN "Hidden wallet"
#define PAGE_PASSPHRASE "Passphrase"
#define PAGE_MYWORDS "Your words"
#define PAGE_REMOVE "Remove"
#define PAGE_ANOTHER "Another wallet"
#define PAGE_WALLETS "Wallets"
#define PAGE_ADVANCED "Advanced"
#define PAGE_WALLET_NAME "Name"
#define PAGE_WATCH_KEY "Watch key"
#define PAGE_FACE "Face"
#define PAGE_PALETTES "Palettes"
#define PAGE_MAKE "Make one"
#define PAGE_MYCOL "My colors"
#define PAGE_GLOBE "Color globe"
#define PAGE_SWAPS "Trays"
#define PAGE_SWAP "Swap tray"
#define PAGE_SWAP_PEOPLE "People"
#define PAGE_SWAP_SLOTS "Slots"
#define PAGE_SWAP_CLICKS "Clicks"
#define PAGE_SWAP_SLOT "Slot"
#define PAGE_SHADING "Shading"
#define PAGE_DISPLAY "Display"
#define PAGE_COLORS "Colors"
#define PAGE_INTERACTION "Interaction"
#define PAGE_SOUND "Sound"
#define PAGE_SECURITY "Security"
#define PAGE_EXTRAS "Extras"
#define PAGE_UPDATE "Update software"
#define PAGE_FACTORY_RESET "Factory reset"
#define PAGE_HOME_SCREEN "Add to Home Screen"
#define PAGE_OFFLINE "Offline copy"
#define PAGE_SOUND_TEST "Sound test"
#define PAGE_PHRASE_OR_SEED "Phrase or seed?"
#define PAGE_WHY_SAFE "Why it is safe"
#define PAGE_VERIFY "Verify it"
#define PAGE_PRACTICE "Word list practice"
#define PAGE_RECORDER "Voice recorder"
#define PAGE_VIDEO "Make a video"
#define PAGE_RECORDINGS "Recordings"
#define PAGE_RECORDING "Recording"
#define PAGE_ANY "Any text"
#define PAGE_POEM "Your poem"
#define PAGE_TYPE "Your own text"
#define PAGE_WORD "Change a word"
#define PAGE_COUNT "How many words?"
#define PAGE_WORDS "Your words"
#define PAGE_MNEM "Mnemonic phrase"
#define PAGE_ADDRESS "Address"
#define PAGE_HIDORDER "Your order"
#define PAGE_HIDPOEM "The poem"
#define PAGE_HIDKEEP "The order"
#define PAGE_HIDTYPE "The poem"
#define PAGE_HIDOPEN "The order"
#define PAGE_SENDCHECK "Check it"
#define PAGE_PUCKPAY "Sign on Jonemo"
#define PAGE_PUCKSEED "Play to my Jonemo"
#define PAGE_REPLACE "Start another"
#define PAGE_ON_PUCK "On Jonemo"
#define PAGE_ON_PHONE "On my phone"
#define PAGE_LETTERS "Letters"
#define PAGE_READY "Sign a payment"
#define PAGE_PAPER "Write on paper"
/* in the middle of something: the screensaver never moves their circles */
#define MENU_MIDDLE_N 29
static const char *const MENU_MIDDLE[MENU_MIDDLE_N] = { "Create a wallet", "I have a wallet", "On Jonemo", "On my phone", "Any text", "Your poem", "Your own text", "Change a word", "How many words?", "Your words", "Mnemonic phrase", "Letters", "Write on paper", "Hidden wallet", "Your order", "The poem", "The order", "The poem", "The order", "Passphrase", "Send", "Check it", "Sign on Jonemo", "Play to my Jonemo", "Sign a payment", "Start another", "Remove", "Private key", "Factory reset" };
#define MENU_SETTINGS_INSIDE 1.00f
#define MENU_APP_ADDRESS "jonemo.com"
#define MENU_APP_CREATE "https://jonemo.com/#create"
#define MENU_PHONE_SCAN "Scan this to make it on your phone"
#define MENU_PHONE_BRING "Write it down, then bring it here"
#define MENU_PHONE_SOUND "Seed by sound"
#define MENU_PHONE_TYPE "Type the words"
#define MENU_SWAP_SAMPLES "Sample coins only. Nothing real moves."
#define MENU_SWAP_NEW_WHEEL "New tray"
#define MENU_SWAP_ADD_PEOPLE "Add people"
#define MENU_SWAP_PEOPLE "People"
#define MENU_SWAP_REMOVE "Drop to remove"
#define MENU_SWAP_SPIN "Spin"
#define MENU_SWAP_SPIN_NOTE "samples"
#define MENU_SWAP_TAP "Tap to add"
#define MENU_SWAP_ALL_ON "Everyone is on the tray"
#define MENU_SWAP_SLOTS "slots"
#define MENU_SWAP_CLICK "click"
#define MENU_SWAP_CLICKS "clicks"
#define MENU_SWAP_ANY "Any"
#define MENU_SWAP_ANY_NOTE "clicks"
#define MENU_SWAP_ASK_SLOTS "How many slots?"
#define MENU_SWAP_ASK_CLICKS "Spin moves it by"
#define MENU_SWAP_PUSH "Or swipe the tray yourself"
#define MENU_SWAP_CHANCE "It lands where it lands"
#define MENU_SWAP_PUT_IN "Put in"
#define MENU_SWAP_EMPTY "Nobody here yet"
#define MENU_SWAP_ALONE "Gets all that lands here"
#define MENU_SWAP_SPLIT "split what lands here"
#define MENU_SWAP_NONE "None"
#define MENU_SWAP_EACH "each"
#define MENU_SWAP_PERSON "person"
#define MENU_SWAP_COIN "Coin"
#define MENU_SWAP_AMOUNT "Amount"
#define MENU_SWAP_ASK "Spin?"
#define MENU_SWAP_ANY_CLICKS "any number"
#define MENU_SWAP_YES "Yes"
#define MENU_SWAP_NO "Not yet"
#define MENU_SWAP_DONE "Done"
#define MENU_SWAP_DELETE_TRAY "Drop to delete"
#define MENU_SWAP_FULL "Six is the most"
#define MENU_SWAP_HELP_1 "Drag people to any slot. Two in one slot split what lands there"
#define MENU_SWAP_HELP_2 "Tap a slot to choose its coin"
#define MENU_SWAP_HELP_3 "Swipe up or down for more slots or clicks"
#define MENU_SWAP_HELP_4 "Swipe it round, or press Spin. It asks first"
/* the voice recorder: its words, and the colors of its recordings, by their place in the shared order */
static const uint8_t MENU_REC_TINTS[8] = { 5, 3, 4, 0, 8, 7, 6, 1 };
#define MENU_REC_RECORDING "Recording"
#define MENU_REC_STOP "Stop"
#define MENU_REC_SAVED "Saved"
#define MENU_REC_LIST "Recordings"
#define MENU_REC_OLDER "Older"
#define MENU_REC_TODAY "Today"
#define MENU_REC_PLAY "Play"
#define MENU_REC_PAUSE "Pause"
#define MENU_REC_DELETE "Delete"
#define MENU_REC_ASK "Set the time?"
#define MENU_REC_NOT_NOW "Not now"
#define MENU_REC_SET_TIME "Set time"
#define MENU_REC_SET "Set"
#define MENU_REC_IT_IS "It's"
#define MENU_REC_SURE "Delete this?"
#define MENU_REC_GONE "You can't get it back"
#define MENU_REC_PLAYS "Plays in the headphones"
#define MENU_REC_UNSURE "The time may be off"
#define MENU_REC_FULL "The SD card is full"
#define MENU_REC_CUT "A piece is missing"
#define MENU_REC_LONG "It stopped at 12 hours"
#define MENU_REC_NEARLY "SD card nearly full"
#define MENU_REC_NO_CARD "No SD card"
#define MENU_REC_NO_CARD_SAY "Put one in, then press Record."
#define MENU_REC_STRANGE "Can't read the SD card"
#define MENU_REC_STRANGE_SAY "It has to be FAT32. A computer can format it."
#define MENU_REC_NO_ROOM "The SD card is full"
#define MENU_REC_NO_ROOM_SAY "Delete some recordings, or put another card in."
#define MENU_REC_OUT "The SD card is out"
#define MENU_REC_OUT_SAY "What was recorded before that is on it."
#define MENU_REC_NO_MIC "No microphone"
#define MENU_REC_NO_MIC_SAY "The microphone did not start. Try again."
#define MENU_REC_NOT_MADE "It can't record"
#define MENU_REC_NOT_MADE_SAY "The SD card takes no new file."
#define MENU_REC_EMPTY "Nothing here yet"
#define MENU_REC_EMPTY_SAY "Press Record to make one."
#define MENU_REC_NOT_DELETED "Not deleted"
#define MENU_REC_NOT_DELETED_SAY "The SD card may be locked. Try again."
#define MENU_UPD_HAVE "You have"
#define MENU_UPD_CAN_GET "You can get"
#define MENU_UPD_NEWEST "the newest"
#define MENU_UPD_UPDATED "New version updated"
#define MENU_UPD_OFFER "New update available"
#define MENU_UPD_IN "Updates in"
#define MENU_UPD_LOADING "Downloading"
#define MENU_UPD_INSTALLS "Installing %s in"
#define MENU_UPD_LATER "Don't\nupdate now"
#define MENU_UPD_SKIP "Skip this\nversion"
#define MENU_UPD_TAKE "Update"
#define MENU_UPD_STOP "Cancel"
#define MENU_LINE_NEXT "Tap for another story"
#define MENU_SING_HOW "Hum high to rise, low to sink"
#define MENU_POD_MENU "MENU"
#define MENU_POD_HOW "Tap to choose"
#define MENU_POD_ONLY "%s is just a menu here"
typedef struct { const char *name; int8_t opens; } pod_row;   /* opens: the list behind it, or -1 */
typedef struct { const char *title; uint8_t n; const pod_row *rows; const char *each; } pod_list;   /* no rows: each with its number, 1 to n */
static const pod_row POD_TOP[] = { { "Music", 1 }, { "Photos", -1 }, { "Extras", 3 }, { "Settings", 4 }, { "Shuffle", -1 }, { "Now playing", -1 } };
static const pod_row POD_MUSIC[] = { { "Playlists", -1 }, { "Artists", -1 }, { "Albums", -1 }, { "Songs", 2 }, { "Genres", -1 } };
static const pod_row POD_EXTRAS[] = { { "Clock", -1 }, { "Notes", -1 }, { "Stopwatch", -1 } };
static const pod_row POD_SETTINGS[] = { { "Clicker", -1 }, { "Brightness", -1 }, { "About", -1 } };
static const pod_list POD_LISTS[] = { { "Jonemo", 6, POD_TOP, NULL }, { "Music", 5, POD_MUSIC, NULL }, { "Songs", 60, NULL, "Song" }, { "Extras", 3, POD_EXTRAS, NULL }, { "Settings", 3, POD_SETTINGS, NULL } };
enum { MENU_INTER_FALL = 0, MENU_INTER_GRAVITY = 1, MENU_INTER_ELASTICITY = 2, MENU_INTER_INERTIA = 3 };
static const char *const MENU_INTER_WORDS[4] = { "Fall\ntime", "Gravity", "Elasticity", "Inertia" };
static const char *const MENU_CLOCK_WORDS[4] = { "Month", "Day", "Hour", "Minute" };
static const char *const MENU_MONTHS[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
static const char *const MENU_SHADE_WORDS[3] = { "Light", "Dark", "Fade" };
#define MENU_SHADE_UNIT "%"
#define MENU_SHADE_WAY "Curve"
static const char *const MENU_SHADE_WAYS[3] = { "Out", "In", "Mixed" };
static const char *const MENU_SAVER_WORDS[4] = { "Start\nscreensaver", "Dim\nscreen", "Screen\noff", "Show\nQR" };
static const char *const MENU_SAVER_KEYS[4] = { "sleep_s", "dim_s", "off_s", "qr_s" };   /* checked against the puck's rows */
