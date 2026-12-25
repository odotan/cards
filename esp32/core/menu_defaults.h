/* menu_defaults.h - made by tools/menu_data.mjs from the app's shared/menu.js. Do not edit by hand. */
/* SHA-256 of shared/menu.js: 3f548091b350e3b08bf2bcab929178169e92510f53074f93aebffdeca4963189 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#define MENU_PAL_N 9
/* the default palette as the puck keeps it, base first: Deep Blue, Glacier, Burgundy, Lavender, Sage, Citrus, Indigo, Silver, Starlight */
#define MENU_PAL_INIT { { 0xC8D3EA, 0x1C2840 }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E }, { 0xF0E4D3, 0x2E3642 } }
/* a look names a colour by its place in the shared order (Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus, Indigo, Silver, Starlight), as the web app counts it;
   with the default palette on, that colour sits at this place on the puck */
static const uint8_t MENU_DEF_PLACE[MENU_PAL_N] = { 1, 2, 0, 3, 4, 5, 6, 7, 8 };
typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; } menu_look;      /* ci: the place in the shared order; inv: the inverse look; state: a toggle's words for off and on, shown under its name */
typedef struct { const char *key, *title; uint8_t n; const menu_look *items; } menu_screen;
static const menu_look MENU_I_home[] = { { "create", "Create a wallet", 0, 0 }, { "have", "I have a wallet", 1, 0 }, { "settings", "Settings", 3, 0 } };
static const menu_look MENU_I_address[] = { { "key", "Private key", 1, 0 } };
static const menu_look MENU_I_home_kept[] = { { "sign", "Sign a payment", 0, 0 }, { "watch_key", "Watch key", 4, 0 }, { "addresses", "Addresses", 5, 0 }, { "wipe", "Wipe the puck", 1, 0 }, { "settings", "Settings", 3, 0 } };
static const menu_look MENU_I_settings[] = { { "display", "Display", 4, 0 }, { "screensaver", "Screensaver", 0, 1 }, { "colors", "Colors", 5, 0 }, { "interaction", "Interaction", 3, 1 }, { "sound", "Sound", 1, 0 }, { "security", "Security", 6, 1 }, { "update", "Update software", 7, 0 }, { "extras", "Extras", 8, 1 } };
static const menu_look MENU_I_display[] = { { "brightness", "Brightness", 6, 0 }, { "rotation", "Rotation", 8, 1 }, { "letters", "Letters", 1, 0, { "Normal", "Capitals" } }, { "flat", "Flat look", 7, 1, { "Off", "On" } }, { "fps", "Frame rate", 7, 0, { "Off", "On" } } };
static const menu_look MENU_I_interaction[] = { { "inertia", "Inertia", 5, 0 }, { "gravity", "Gravity", 4, 0 }, { "fall", "Fall time", 0, 0 }, { "elasticity", "Elasticity", 1, 0 } };
static const menu_look MENU_I_factory_reset[] = { { "keep_seed", "Keep the seed", 0, 0 }, { "delete_seed", "Delete the seed", 4, 1 }, { "delete_all", "Delete seed and card", 5, 0 } };
static const menu_look MENU_I_sound[] = { { "microphone", "Microphone", 0, 0 }, { "sound_test_puck", "Sound test", 4, 1 }, { "setup_again", "Set up again", 5, 0 } };
static const menu_look MENU_I_security[] = { { "export_sd", "Export to the SD card", 0, 0 }, { "delete_seed_now", "Delete the seed", 1, 0 }, { "erase_sd", "Erase the SD card", 4, 1 }, { "forget", "Forget on restart", 5, 0, { "Off", "On" } }, { "factory_reset", "Factory reset", 3, 1 } };
static const menu_look MENU_I_extras[] = { { "practice", "Word list practice", 0, 0 }, { "game", "Game", 1, 1 }, { "sing", "Sing", 4, 0 }, { "ipod", "iPod", 3, 1 }, { "about", "About", 5, 0 } };
static const menu_look MENU_I_colors[] = { { "palettes", "Palettes", 3, 1 }, { "make", "Make one", 0, 0 }, { "mine", "My colors", 1, 1 } };
static const menu_screen MENU_SCREENS[] = { { "home", "Phrase to seed", 3, MENU_I_home }, { "address", "", 1, MENU_I_address }, { "home_kept", "Phrase to seed", 5, MENU_I_home_kept }, { "settings", "Settings", 8, MENU_I_settings }, { "display", "Display", 5, MENU_I_display }, { "interaction", "Interaction", 4, MENU_I_interaction }, { "screensaver", "Screensaver", 0, NULL }, { "factory_reset", "Factory reset", 3, MENU_I_factory_reset }, { "sound", "Sound", 3, MENU_I_sound }, { "security", "Security", 5, MENU_I_security }, { "extras", "Extras", 5, MENU_I_extras }, { "colors", "", 3, MENU_I_colors } };
#define MENU_SCREENS_N 12
#define MENU_DOME_HOME "Welcome"   /* the bottom dome's message on Home */
/* the screens without Back in the bottom arc (Home has its message), and why: */
/*   splash: The opening: it goes on to Home by itself */
/*   screen_setup: First start: the puck needs to know which screen setting shows a picture before anything else can be seen */
/*   mic_setup: First start: picking the microphone, with no screen before it. From Settings > Sound it has Back */
/*   restarting: After a factory reset: the puck is restarting */
/*   game: The game needs the whole glass: a long press goes back to Extras, as its pop-up says (Ofir 08:27) */
/*   sing: The game needs the whole glass: a long press goes back to Extras, as its pop-up says (Ofir 08:27) */
/*   ipod: The wheel needs the whole glass: 'don't have that back button on there because you cannot click the entire thing' (Ofir 09:11). A long press goes back to Extras, as its pop-up says; MENU goes back too */
#define MENU_NO_BACK_N 7
static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { "splash", "screen_setup", "mic_setup", "restarting", "game", "sing", "ipod" };
#define MENU_GAME_POPUP "Long press to exit"
static const char *const MENU_SAVER_WORDS[4] = { "Start\nscreensaver", "Dim\nscreen", "Screen\noff", "Extend QR\ntime by" };
static const char *const MENU_SAVER_KEYS[4] = { "sleep_s", "dim_s", "off_s", "qr_s" };   /* checked against the puck's rows */
