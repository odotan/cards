/* menu_defaults.h - made by tools/menu_data.mjs from the app's shared/menu.js. Do not edit by hand. */
/* SHA-256 of shared/menu.js: 26e3369eca78387def88094de885280ff151b69facc8fb62a5a41152a073e4b1 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define MENU_PAL_N 9
/* the default palette as the puck keeps it, base first: Deep Blue, Glacier, Burgundy, Lavender, Sage, Citrus, Indigo, Silver, Starlight */
#define MENU_PAL_INIT { { 0xC8D3EA, 0x1C2840 }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E }, { 0xF0E4D3, 0x2E3642 } }
/* a look names a colour by its place in the shared order (Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus, Indigo, Silver, Starlight), as the web app counts it;
   with the default palette on, that colour sits at this place on the puck */
static const uint8_t MENU_DEF_PLACE[MENU_PAL_N] = { 1, 2, 0, 3, 4, 5, 6, 7, 8 };
typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; const char *pick[4]; uint8_t pick_n, r; const char *why, *says[4]; float edge; bool arc, bulb; } menu_look;      /* bulb: its state is a bulb, lit or not, in place of the two words; arc: it lies in the bottom arc, on a screen that has nothing to go back to; pick: the words of a picker, in its marble of radius r, and the line that stands there while it can not be chosen; ci: the place in the shared order; inv: the inverse look; state: a toggle's words for off and on, shown under its name */
typedef struct { const char *key, *title; uint8_t n; const menu_look *items; } menu_screen;
static const menu_look MENU_I_home[] = { { "create", "Create a wallet", 0, 0, .edge = 1.14f }, { "have", "I have a wallet", 1, 0, .edge = 1.14f }, { "settings", "Settings", 3, 0, .arc = true } };
static const menu_look MENU_I_address[] = { { "key", "Private key", 1, 0 } };
static const menu_look MENU_I_home_kept[] = { { "sign", "Sign a payment", 0, 0, .edge = 1.08f }, { "watch_key", "Watch key", 4, 0, .edge = 0.84f }, { "addresses", "Addresses", 5, 0, .edge = 0.94f }, { "wipe", "Wipe Jonemo", 1, 0, .edge = 0.76f }, { "settings", "Settings", 3, 0, .arc = true } };
static const menu_look MENU_I_settings[] = { { "circle_size", "Edge circles", 0, 0, .pick = { "S", "M", "L" }, .pick_n = 3, .r = 54 }, { "guide", "Guide", 6, 0, { "Off", "On" } }, { "light", "Dark mode", 5, 1, { "On", "Off" }, .bulb = true }, { "display", "Display", 4, 0 }, { "screensaver", "Screensaver", 0, 1 }, { "colors", "Colors", 5, 0 }, { "interaction", "Interaction", 3, 1 }, { "sound", "Sound", 1, 0 }, { "security", "Security", 6, 1 }, { "update", "Update software", 7, 0 }, { "extras", "Extras", 8, 1 } };
static const menu_look MENU_I_display[] = { { "clock", "Clock", 4, 1 }, { "brightness", "Brightness", 6, 0, .edge = 1.00f }, { "rotation", "Rotation", 8, 1, .edge = 0.84f }, { "letters", "Letters", 1, 0, { "Normal", "Capitals" } }, { "flat", "Flat look", 7, 1, { "Off", "On" } }, { "dome", "Dome", 0, 0, .pick = { "Off", "1", "2", "3" }, .pick_n = 4, .r = 61, .why = "Not with Flat look" }, { "face", "Face", 3, 0, .edge = 0.76f }, { "fps", "Frame rate", 7, 0, { "Off", "On" } } };
#define MENU_CHECKS_FACE { { "brow", "Eyebrows", NULL }, { "lash", "Eyelashes", NULL }, { "nose", "Nose", NULL }, { "mouth", "Mouth", NULL }, { "hair", "Hair", NULL }, { "tie", "Bow tie", NULL }, { "hat", "Cap", NULL }, { "buds", "Ear buds", "ears" }, { "headphones", "Headphones", "ears" }, { "show_buds", "Show: ears", NULL }, { "show_headphones", "Show: phones", NULL } }   /* a page of check boxes: each box's setting, its words, the group of which only one is checked, and the words of a row of choices */
#define MENU_CHECKS_FACE_N 11
static const menu_look MENU_I_interaction[] = { { "inertia", "Inertia", 5, 0 }, { "gravity", "Gravity", 4, 0 }, { "fall", "Fall time", 0, 0 }, { "elasticity", "Elasticity", 1, 0 } };
static const menu_look MENU_I_factory_reset[] = { { "keep_seed", "Keep the seed", 0, 0 }, { "delete_seed", "Delete the seed", 4, 1 }, { "delete_all", "Delete seed and card", 5, 0 } };
static const menu_look MENU_I_sound[] = { { "microphone", "Microphone", 0, 0 }, { "sound_test_puck", "Sound test", 4, 1 }, { "setup_again", "Set up again", 5, 0 } };
static const menu_look MENU_I_security[] = { { "export_sd", "Export to the SD card", 0, 0 }, { "delete_seed_now", "Delete the seed", 1, 0 }, { "erase_sd", "Erase the SD card", 4, 1 }, { "forget", "Forget on restart", 5, 0, { "Off", "On" } }, { "factory_reset", "Factory reset", 3, 1 }, { "why_safe", "Why it is safe", 7, 0 }, { "phrase_or_seed", "Phrase or seed?", 8, 0 } };
static const menu_look MENU_I_update[] = { { "update_mode", "Update by itself?", 0, 0, .pick = { "Yes", "Ask", "No" }, .pick_n = 3, .r = 65, .says = { "While it rests", "It asks you first", "Only with Look now" } }, { "wifi", "Wi-Fi", 5, 0 }, { "look_now", "Look now", 4, 1 }, { "from_file", "From a file", 3, 1 } };
static const menu_look MENU_I_extras[] = { { "swap", "Swap wheel", 2, 0 }, { "practice", "Word list practice", 0, 0 }, { "line", "Line stories", 2, 1 }, { "game", "Game", 1, 1 }, { "sing", "Sing", 4, 0, .edge = 0.90f }, { "ipod", "iPod", 3, 1, .edge = 0.74f }, { "recorder", "Voice recorder", 6, 0 }, { "about", "About", 5, 0 } };
static const menu_look MENU_I_recorder[] = { { "record", "Record", 1, 1 }, { "recordings", "Recordings", 0, 1, .edge = 0.90f } };
static const menu_look MENU_I_colors[] = { { "palettes", "Palettes", 3, 1, .edge = 1.05f }, { "make", "Make one", 0, 0, .edge = 0.76f }, { "mine", "My colors", 1, 1, .edge = 0.88f }, { "shading", "Shading", 4, 0, .edge = 0.70f } };
static const menu_screen MENU_SCREENS[] = { { "home", "Jonemo", 3, MENU_I_home }, { "address", "", 1, MENU_I_address }, { "home_kept", "Jonemo", 5, MENU_I_home_kept }, { "settings", "Settings", 11, MENU_I_settings }, { "display", "Display", 8, MENU_I_display }, { "clock", "Clock", 0, NULL }, { "interaction", "Interaction", 4, MENU_I_interaction }, { "screensaver", "Screensaver", 0, NULL }, { "factory_reset", "Factory reset", 3, MENU_I_factory_reset }, { "sound", "Sound", 3, MENU_I_sound }, { "security", "Security", 7, MENU_I_security }, { "update", "Update software", 4, MENU_I_update }, { "extras", "Extras", 8, MENU_I_extras }, { "recorder", "Voice recorder", 2, MENU_I_recorder }, { "colors", "", 4, MENU_I_colors }, { "swap", "Swap wheels", 0, NULL }, { "shading", "Shading", 0, NULL } };
#define MENU_SCREENS_N 17
/* the screens without Back in the bottom arc and why: */
/*   home: Home: nothing is behind it. It said Welcome there until 1.1.421; 'the eyes are what we need' (Ofir 2026-12-26 03:30) */
/*   splash: The opening: it goes on to Home by itself */
/*   screen_setup: First start: the puck needs to know which screen setting shows a picture before anything else can be seen */
/*   mic_setup: First start: picking the microphone, with no screen before it. From Settings > Sound it has Back */
/*   clock_setup: First start: the time of day, after the microphone; Next goes on. From Settings > Display it has Back */
/*   restarting: After a factory reset: the puck is restarting */
/*   game: The game needs the whole glass: a long press goes back to Extras, as its pop-up says (Ofir 08:27) */
/*   sing: The game needs the whole glass: a long press goes back to Extras, as its pop-up says (Ofir 08:27) */
/*   ipod: The wheel needs the whole glass: 'don't have that back button on there because you cannot click the entire thing' (Ofir 09:11). A long press goes back to Extras, as its pop-up says; MENU goes back too */
/*   line: His line runs from rim to rim and the words of the poem stand under it: a long press goes back to Extras, as its pop-up says */
#define MENU_NO_BACK_N 10
static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { "home", "splash", "screen_setup", "mic_setup", "clock_setup", "restarting", "game", "sing", "ipod", "line" };
#define MENU_GAME_POPUP "Long press to exit"
#define MENU_SHOW_BULB { "Tap the bulb: light on or off", "Tap elsewhere: go back" }   /* what the bulb over his show says: a tap on it, and one elsewhere */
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
#define PAGE_WATCH_KEY "Watch key"
#define PAGE_FACE "Face"
#define PAGE_PALETTES "Palettes"
#define PAGE_MAKE "Make one"
#define PAGE_MYCOL "My colors"
#define PAGE_GLOBE "Color globe"
#define PAGE_SWAPS "Wheels"
#define PAGE_SWAP "Wheel"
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
#define MENU_SWAP_NEW_WHEEL "New wheel"
#define MENU_SWAP_ADD_PEOPLE "Add people"
#define MENU_SWAP_PEOPLE "People"
#define MENU_SWAP_REMOVE "Drop to remove"
#define MENU_SWAP_SPIN "Spin"
#define MENU_SWAP_SPIN_NOTE "samples"
#define MENU_SWAP_TAP "Tap to add"
#define MENU_SWAP_ALL_ON "Everyone is on the wheel"
#define MENU_SWAP_SLOTS "slots"
#define MENU_SWAP_CLICK "click"
#define MENU_SWAP_CLICKS "clicks"
#define MENU_SWAP_ANY "Any"
#define MENU_SWAP_ANY_NOTE "clicks"
#define MENU_SWAP_ASK_SLOTS "How many slots?"
#define MENU_SWAP_ASK_CLICKS "Spin moves it by"
#define MENU_SWAP_PUSH "Or push the wheel yourself"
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
static const char *const MENU_SAVER_WORDS[4] = { "Start\nscreensaver", "Dim\nscreen", "Screen\noff", "Show\nQR" };
static const char *const MENU_SAVER_KEYS[4] = { "sleep_s", "dim_s", "off_s", "qr_s" };   /* checked against the puck's rows */
