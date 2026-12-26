/* menu_defaults.h - made by tools/menu_data.mjs from the app's shared/menu.js. Do not edit by hand. */
/* SHA-256 of shared/menu.js: 8e88c53a07b0d79ec8b544941a4f7e1c2fafd14825fffe3daa7646c0d9f69786 */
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
#define MENU_CHECKS_FACE { { "brow", "Eyebrows", NULL }, { "lash", "Eyelashes", NULL }, { "nose", "Nose", NULL }, { "mouth", "Mouth", NULL }, { "hair", "Hair", NULL }, { "tie", "Bow tie", NULL }, { "hat", "Cap", NULL }, { "buds", "Ear buds", "ears" }, { "headphones", "Headphones", "ears" } }   /* a page of check boxes: each box's setting, its words, the group of which only one is checked, and the words of a row of choices */
#define MENU_CHECKS_FACE_N 9
static const menu_look MENU_I_interaction[] = { { "inertia", "Inertia", 5, 0 }, { "gravity", "Gravity", 4, 0 }, { "fall", "Fall time", 0, 0 }, { "elasticity", "Elasticity", 1, 0 } };
static const menu_look MENU_I_factory_reset[] = { { "keep_seed", "Keep the seed", 0, 0 }, { "delete_seed", "Delete the seed", 4, 1 }, { "delete_all", "Delete seed and card", 5, 0 } };
static const menu_look MENU_I_sound[] = { { "microphone", "Microphone", 0, 0 }, { "sound_test_puck", "Sound test", 4, 1 }, { "setup_again", "Set up again", 5, 0 } };
static const menu_look MENU_I_security[] = { { "export_sd", "Export to the SD card", 0, 0 }, { "delete_seed_now", "Delete the seed", 1, 0 }, { "erase_sd", "Erase the SD card", 4, 1 }, { "forget", "Forget on restart", 5, 0, { "Off", "On" } }, { "factory_reset", "Factory reset", 3, 1 }, { "why_safe", "Why it is safe", 7, 0 }, { "phrase_or_seed", "Phrase or seed?", 8, 0 } };
static const menu_look MENU_I_update[] = { { "update_mode", "Update by itself?", 0, 0, .pick = { "Yes", "Ask", "No" }, .pick_n = 3, .r = 65, .says = { "While it rests", "It asks you first", "Only with Look now" } }, { "wifi", "Wi-Fi", 5, 0 }, { "look_now", "Look now", 4, 1 }, { "from_file", "From a file", 3, 1 } };
static const menu_look MENU_I_extras[] = { { "practice", "Word list practice", 0, 0 }, { "game", "Game", 1, 1 }, { "sing", "Sing", 4, 0, .edge = 0.90f }, { "ipod", "iPod", 3, 1, .edge = 0.74f }, { "about", "About", 5, 0 } };
static const menu_look MENU_I_colors[] = { { "palettes", "Palettes", 3, 1, .edge = 1.05f }, { "make", "Make one", 0, 0, .edge = 0.76f }, { "mine", "My colors", 1, 1, .edge = 0.88f }, { "shading", "Shading", 4, 0, .edge = 0.70f } };
static const menu_screen MENU_SCREENS[] = { { "home", "Jonemo", 3, MENU_I_home }, { "address", "", 1, MENU_I_address }, { "home_kept", "Jonemo", 5, MENU_I_home_kept }, { "settings", "Settings", 11, MENU_I_settings }, { "display", "Display", 8, MENU_I_display }, { "clock", "Clock", 0, NULL }, { "interaction", "Interaction", 4, MENU_I_interaction }, { "screensaver", "Screensaver", 0, NULL }, { "factory_reset", "Factory reset", 3, MENU_I_factory_reset }, { "sound", "Sound", 3, MENU_I_sound }, { "security", "Security", 7, MENU_I_security }, { "update", "Update software", 4, MENU_I_update }, { "extras", "Extras", 5, MENU_I_extras }, { "colors", "", 4, MENU_I_colors }, { "shading", "Shading", 0, NULL } };
#define MENU_SCREENS_N 15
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
#define MENU_NO_BACK_N 9
static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { "home", "splash", "screen_setup", "mic_setup", "clock_setup", "restarting", "game", "sing", "ipod" };
#define MENU_GAME_POPUP "Long press to exit"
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
enum { MENU_INTER_FALL = 0, MENU_INTER_GRAVITY = 1, MENU_INTER_ELASTICITY = 2, MENU_INTER_INERTIA = 3 };
static const char *const MENU_INTER_WORDS[4] = { "Fall\ntime", "Gravity", "Elasticity", "Inertia" };
static const char *const MENU_CLOCK_WORDS[4] = { "Month", "Day", "Hour", "Minute" };
static const char *const MENU_MONTHS[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
static const char *const MENU_SHADE_WORDS[3] = { "Light", "Dark", "Fade" };
#define MENU_SHADE_UNIT "%"
static const char *const MENU_SAVER_WORDS[4] = { "Start\nscreensaver", "Dim\nscreen", "Screen\noff", "Show\nQR" };
static const char *const MENU_SAVER_KEYS[4] = { "sleep_s", "dim_s", "off_s", "qr_s" };   /* checked against the puck's rows */
