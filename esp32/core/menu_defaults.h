/* menu_defaults.h - made by tools/menu_data.mjs from the app's shared/menu.js. Do not edit by hand. */
/* SHA-256 of shared/menu.js: e5a655d28c585a5f8ebc693b0c33c613f96625008770b0a1d78470a5da14f0d4 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "sign_icons.h"
#define MENU_PAL_N 9
/* the default palette as the puck keeps it, base first: Deep Blue, Glacier, Burgundy, Lavender, Sage, Citrus, Indigo, Silver, Starlight */
#define MENU_PAL_INIT { { 0xC8D3EA, 0x1C2840 }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E }, { 0xF0E4D3, 0x2E3642 } }
/* a look names a colour by its place in the shared order (Glacier, Burgundy, Deep Blue, Lavender, Sage, Citrus, Indigo, Silver, Starlight), as the web app counts it;
   with the default palette on, that colour sits at this place on the puck */
/* what Random on Colors picks from, base first */
#define MENU_SCHEMES_N 20
#define MENU_PAIRS 7
#define MENU_SCHEMES { { { 0xC5DEE9, 0x162E37 }, { 0xB9E4DC, 0x0C312C }, { 0xE8D8B2, 0x342809 }, { 0xF7D1B5, 0x3E230C }, { 0xD9DDB6, 0x2A2D0D }, { 0xC1E3CD, 0x163022 }, { 0xFDCCC2, 0x411F19 } }, { { 0xC7DDEB, 0x182D39 }, { 0xB6E2F0, 0x072F3A }, { 0xEFD5AB, 0x392600 }, { 0xFACFB2, 0x422004 }, { 0xDEDCAD, 0x2F2B00 }, { 0xB4E4E2, 0x043130 }, { 0xFECBC2, 0x451C15 } }, { { 0xE0D4E8, 0x302536 }, { 0xEAD1DA, 0x38232B }, { 0xC9DCEC, 0x1B2C3A }, { 0xF3D0CD, 0x3B2322 }, { 0xC3E0DF, 0x12302F }, { 0xE6D6C4, 0x352716 }, { 0xCFDECC, 0x202F1E } }, { { 0xD3DDC9, 0x242E1B }, { 0xF0D4B7, 0x39250F }, { 0xE0D9C0, 0x302A15 }, { 0xDFD8CF, 0x2E2922 }, { 0xFECCC1, 0x411F18 }, { 0xC4E1D6, 0x173028 }, { 0xDCDDB1, 0x2C2C07 } }, { { 0xCDDAEE, 0x1F2B3B }, { 0xFECAC7, 0x451B1B }, { 0xD3DCD0, 0x262C23 }, { 0xC3E0E1, 0x122F31 }, { 0xFDCEB6, 0x431E09 }, { 0xFCC9DA, 0x421B2B }, { 0xF1D4B0, 0x3A2506 } }, { { 0xECD5BF, 0x372616 }, { 0xD7DCC6, 0x282D18 }, { 0xC7E0D6, 0x173027 }, { 0xDFD7D3, 0x2F2926 }, { 0xF2CFD1, 0x3A2325 }, { 0xC5DEE8, 0x152E37 }, { 0xE9D2DE, 0x37232E } }, { { 0xC8D9FE, 0x1C2948 }, { 0xB8DFFE, 0x0D2D43 }, { 0xAFE3F3, 0x00303B }, { 0xBFE0E7, 0x132F34 }, { 0xD9D3FD, 0x2A2542 }, { 0xB1E5E3, 0x003231 }, { 0xCEDAEE, 0x212A3C } }, { { 0xECD1D6, 0x392327 }, { 0xEBD4C8, 0x38251A }, { 0xDCD6E5, 0x2C2833 }, { 0xDDDAC4, 0x2E2B16 }, { 0xCBDBED, 0x1D2B3B }, { 0xCBDFD0, 0x1C2F22 }, { 0xC3E0E1, 0x122F31 } }, { { 0xC0DFEA, 0x142E36 }, { 0xC5E0D6, 0x163028 }, { 0xE0D9C3, 0x302A15 }, { 0xF4D3AD, 0x3D2400 }, { 0xFECCBB, 0x441D10 }, { 0xE4DAAB, 0x332A00 }, { 0xFECACE, 0x451B20 } }, { { 0xD3D5FF, 0x262549 }, { 0xFDC9D7, 0x431B28 }, { 0xE2D0FB, 0x312144 }, { 0xB2E2F3, 0x022F3C }, { 0xFECBC4, 0x451B18 }, { 0xF1CBED, 0x3C1D39 }, { 0xC0DDF9, 0x162C40 } }, { { 0xD6D7ED, 0x27283B }, { 0xE3D4E1, 0x312630 }, { 0xECD2CD, 0x3A241F }, { 0xE3D8C3, 0x332815 }, { 0xC5DEE8, 0x152E37 }, { 0xD3DDC9, 0x252E1B }, { 0xC6E0D8, 0x163029 } }, { { 0xCCDFCF, 0x1D2F21 }, { 0xDCD9CF, 0x2C2A22 }, { 0xC4E0DC, 0x13302D }, { 0xE7D6C5, 0x362717 }, { 0xC1DFEA, 0x142E36 }, { 0xECD2D3, 0x3A2324 }, { 0xCFD9EE, 0x222A3C } }, { { 0xFECBC6, 0x451B1A }, { 0xD5D7ED, 0x26283B }, { 0xD5DADC, 0x272B2C }, { 0xFCCEB6, 0x431F09 }, { 0xC7DDEB, 0x182D39 }, { 0xFCC9DA, 0x431B2B }, { 0xE5D2E2, 0x342432 } }, { { 0xD4D8ED, 0x26283B }, { 0xDDDAC4, 0x2E2A16 }, { 0xFECCBE, 0x411F16 }, { 0xC8E0D3, 0x193025 }, { 0xF7D1B2, 0x3E2309 }, { 0xFECAD0, 0x411D24 }, { 0xEED3C3, 0x382519 } }, { { 0xDCD2FE, 0x2D2246 }, { 0xEDD6AB, 0x382700 }, { 0xFECCBB, 0x441D10 }, { 0xFFC9D1, 0x441A24 }, { 0xC4DBFE, 0x162A4A }, { 0xDCDDAE, 0x2D2C00 }, { 0xEDCCF2, 0x391E3D } }, { { 0xCFDAEE, 0x212A3C }, { 0xD9DAD6, 0x2A2A27 }, { 0xCEDFCD, 0x202F1F }, { 0xE0D9C3, 0x302A15 }, { 0xDDD5EA, 0x2D2639 }, { 0xC3DFE1, 0x122F31 }, { 0xE7D2E0, 0x362330 } }, { { 0xF6CBDF, 0x3D1F2E }, { 0xFECAC7, 0x451B1B }, { 0xFACFB2, 0x422003 }, { 0xC4DEE7, 0x142E36 }, { 0xEED6AB, 0x382700 }, { 0xECCEEE, 0x362139 }, { 0xEAD6BC, 0x352714 } }, { { 0xB1E5DE, 0x00322E }, { 0xF6D2AE, 0x3F2200 }, { 0xC4E0DE, 0x13302E }, { 0xE8D9AB, 0x352900 }, { 0xB0E4EE, 0x013038 }, { 0xFDCDBC, 0x412014 }, { 0xF0D2C4, 0x39241A } }, { { 0xC8DCEB, 0x192D3A }, { 0xFECBC3, 0x441D17 }, { 0xE2D8C3, 0x322915 }, { 0xF0D3C1, 0x392518 }, { 0xFEC9D4, 0x421C27 }, { 0xD0DECB, 0x222E1D }, { 0xD7D6EE, 0x29273B } }, { { 0xC4DCF2, 0x1A2C3B }, { 0xD5DFB8, 0x272D0F }, { 0xC6E3C0, 0x1B3017 }, { 0xBBE4D6, 0x0F3128 }, { 0xB6E3E4, 0x073132 }, { 0xE5D9B2, 0x322909 }, { 0xD0D7F9, 0x242840 } } }
/* the ready palettes, base first, the others in the shared order; the first is the default one */
#define MENU_PALETTE_SETS { { "Jonemo", NULL, { 0x000000, 0x000000 }, { 0x000000, 0x000000 }, 9, { { 0xC8D3EA, 0x1C2840 }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E }, { 0xF0E4D3, 0x2E3642 } } }, { "Nord", NULL, { 0x000000, 0x000000 }, { 0x000000, 0x000000 }, 7, { { 0xD8DEE9, 0x2E3440 }, { 0x88C0D0, 0x003A46 }, { 0xA3BE8C, 0x283917 }, { 0xEBCB8B, 0x432F00 }, { 0xD08770, 0x4E2113 }, { 0xB48EAD, 0x42243D }, { 0x81A1C1, 0x183550 } } }, { "Catppuccin", NULL, { 0x000000, 0x000000 }, { 0x000000, 0x000000 }, 7, { { 0xB4BEFE, 0x1E1E2E }, { 0x89DCEB, 0x003A42 }, { 0xF5C2E7, 0x46263E }, { 0xA6E3A1, 0x153D13 }, { 0xF9E2AF, 0x403007 }, { 0xFAB387, 0x502605 }, { 0xCBA6F7, 0x3D2557 } } }, { "Solarized", NULL, { 0x000000, 0x000000 }, { 0x000000, 0x000000 }, 7, { { 0xEEE8D5, 0x002B36 }, { 0xC7EEE9, 0x0D706A }, { 0xCFE8FE, 0x0367A2 }, { 0xE0EBBE, 0x5C6A06 }, { 0xF5E3BD, 0x7E5F08 }, { 0xFEDCD0, 0xAE3A04 }, { 0xDFE3FE, 0x595CAD } } }, { "Dracula", NULL, { 0x000000, 0x000000 }, { 0x000000, 0x000000 }, 7, { { 0xBD93F9, 0x282A36 }, { 0x8BE9FD, 0x023A43 }, { 0xFF79C6, 0x55183D }, { 0x50FA7B, 0x003F14 }, { 0xF1FA8C, 0x343600 }, { 0xFFB86C, 0x4A2A01 }, { 0xFF5555, 0x520D10 } } }, { "Bitcoin", "btc", { 0xF7931A, 0x32210F }, { 0x000000, 0x000000 }, 7, { { 0xFFFFFF, 0xD9730A }, { 0xFFF1E3, 0x3A3A3A }, { 0xFFE0B0, 0x07575B }, { 0xFFB26B, 0x111111 }, { 0xFFD0A3, 0x4B2E2A }, { 0xFFD166, 0x1B1B3A }, { 0xA9A9A9, 0x2E2E2E } } }, { "Ethereum", "eth", { 0xBD93F9, 0x282A36 }, { 0xFFFFFF, 0x3C3C3D }, 7, { { 0xFFFFFF, 0x627EEA }, { 0xC7D2FE, 0x2B4C9A }, { 0x93C5FD, 0x111827 }, { 0xF3EFE6, 0x274C77 }, { 0x60A5FA, 0x312E81 }, { 0xDFE6EE, 0x22272E }, { 0xFCE7F3, 0x7C3AED } } }, { "Solana", "sol", { 0xCBA6F7, 0x1E1E2E }, { 0x000000, 0x000000 }, 7, { { 0xFFFFFF, 0x9945FF }, { 0x7AE0C3, 0x2A063A }, { 0xF5F3FF, 0x4C1D95 }, { 0xC4B5FD, 0x0B1320 }, { 0xF5E6D3, 0x0F4C3A }, { 0xB9F500, 0x2B004F }, { 0xFF4DCE, 0x0D0D0D } } }, { "Litecoin", "ltc", { 0xD8DEE9, 0x2E3440 }, { 0x000000, 0x000000 }, 7, { { 0xFFFFFF, 0x345D9D }, { 0xD9DDE1, 0x515A66 }, { 0x93C5FD, 0x111827 }, { 0xC2B280, 0x2D2A32 }, { 0xF0EEE8, 0x4A4946 }, { 0x60A5FA, 0x312E81 }, { 0xC2C7D0, 0x343A44 } } }, { "Dogecoin", "doge", { 0xF6C177, 0x26233A }, { 0x000000, 0x000000 }, 7, { { 0xFFFFFF, 0xA48C2B }, { 0xF5F0E6, 0x3B2F2F }, { 0xE0D2B2, 0x6B4F3A }, { 0xF7D67B, 0x2D2A26 }, { 0xCAD2C5, 0x2F3E46 }, { 0xE3F2FD, 0x1D4E89 }, { 0xF1E7C8, 0x3D4A2F } } }, { "Stellar", "xlm", { 0xEEE8D5, 0x002B36 }, { 0x000000, 0x000000 }, 7, { { 0x0F0F0F, 0xFDDA24 }, { 0xFFF1A8, 0x2B2B2B }, { 0xE5E9F0, 0x3C4048 }, { 0xCFA300, 0x34363C }, { 0xFFF3D6, 0x4A3B2B }, { 0x9AA3FF, 0x1A1B22 }, { 0xFF4FD8, 0x050508 } } } }
static const uint8_t MENU_DEF_PLACE[MENU_PAL_N] = { 1, 2, 0, 3, 4, 5, 6, 7, 8 };
/* the same for a scheme of MENU_PAIRS pairs, which are kept by their numbers */
static const uint8_t MENU_PAIR_PLACE[MENU_PAIRS] = { 1, 2, 0, 3, 4, 5, 6 };
typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; const char *pick[4]; uint8_t pick_n, r; const char *why, *says[4]; float edge; bool arc; uint8_t sign; bool away, acts; } menu_look;      /* arc: it lies in the bottom arc, on a screen that has nothing to go back to; pick: the words of a picker, in its marble of radius r, and the line that stands there while it can not be chosen; ci: the place in the shared order; inv: the inverse look; state: a toggle's words for off and on, shown under its name */
typedef struct { const char *key, *title; uint8_t n; const menu_look *items; bool alike; float inside; } menu_screen;
static const menu_look MENU_I_home[] = { { "create", "Create a wallet", 0, 0 }, { "have", "I have a wallet", 1, 0 }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_create[] = { { "on_puck", "On the puck", 2, 0 }, { "on_phone", "On my phone", 1, 1 } };
static const menu_look MENU_I_ways[] = { { "any", "Any text", 2, 0 }, { "spin", "Spin a seed", 1, 0 }, { "mnem", "Mnemonic phrase", 5, 1 } };
static const menu_look MENU_I_any[] = { { "story", "Make a story", 0, 0 }, { "type", "Type my own", 3, 1 }, { "hidden", "Hidden wallet", 7, 0, .away = true } };
static const menu_look MENU_I_count[] = { { "twelve", "12 words", 5, 0 }, { "twentyfour", "24 words", 1, 1 }, { "eighteen", "18 words", 4, 0 }, { "fifteen", "15 words", 6, 1 }, { "twentyone", "21 words", 3, 0 } };
static const menu_look MENU_I_have[] = { { "type_text", "Type my text", 2, 0 }, { "type_words", "Type my words", 3, 0 }, { "watch", "Scan watch key", 1, 1, .away = true }, { "hidden", "Hidden wallet", 7, 0, .away = true }, { "sound", "Seed by sound", 5, 1 }, { "sd", "Load from SD", 4, 0 } };
static const menu_look MENU_I_wallets[] = { { "copy_now", "Copy it now", 5, 0 }, { "delete_wallet", "Delete the open one", 1, 1 }, { "add_wallet", "Add another wallet", 0, 1 } };
static const menu_look MENU_I_another[] = { { "create", "Create a wallet", 1, 0, .edge = 1.14f }, { "have", "I have a wallet", 1, 1, .edge = 1.14f } };
static const menu_look MENU_I_address[] = { { "send", "Send", 0, 0 }, { "copy", "Copy", 5, 0, .away = true, .acts = true }, { "share", "Share", 4, 0, .away = true, .acts = true }, { "key", "Other side", 1, 0 } };
static const menu_look MENU_I_home_kept[] = { { "sign", "Sign a transaction", 0, 0 }, { "watch_key", "Watch key", 4, 0 }, { "addresses", "Coins", 5, 0 }, { "wipe", "Wipe the puck", 1, 0 }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_settings[] = { { "general", "General", 8, 0 }, { "security", "Security", 7, 1 }, { "face", "Face", 1, 0 }, { "screen", "Screen", 0, 1 }, { "wifi", "Wi-Fi", 5, 0 }, { "extras", "Extras", 4, 1 } };
static const menu_look MENU_I_general[] = { { "about", "About", 0, 0 }, { "update", "Software update", 2, 1 }, { "reset", "Reset", 1, 1 }, { "home_screen", "Add to Home Screen", 3, 0, .away = true } };
static const menu_look MENU_I_screen[] = { { "flat", "Flat look", 7, 1, { "Off", "On" }, .acts = true }, { "light", "Invert colors", 7, 1, { "Off", "On" }, .acts = true }, { "hand", "Mirror", 7, 1, { "Off", "On" }, .acts = true }, { "colors", "Colors", 5, 0 }, { "timing", "Brightness", 0, 0 }, { "rotation", "Rotation", 3, 1 } };
static const menu_look MENU_I_pin[] = { { "pin_wait", "Require PIN", 0, 0 }, { "pin_change", "Change it", 3, 1 }, { "pin_off", "Turn it off", 1, 0 } };
static const menu_look MENU_I_pin_copy[] = { { "copy_paper", "My paper", 0, 0 }, { "copy_card", "SD card", 4, 0 }, { "copy_show", "Show my words", 1, 1 }, { "copy_skip", "Skip for now", 6, 1 } };
#define MENU_CHECKS_FACE { { "brow", "Eyebrows" }, { "lash", "Eyelashes" }, { "nose", "Nose" }, { "mouth", "Mouth" }, { "hair", "Hair" }, { "tie", "Bow tie" }, { "hat", "Cap" }, { "ears", "Ears" }, { "headphones", "Headphones" } }   /* a page of check boxes: each box's setting and its words */
#define MENU_CHECKS_FACE_N 9
static const menu_look MENU_I_face[] = { { "show_face", "Show face", 5, 0, { "Off", "On" }, .acts = true }, { "guide", "Show tips", 6, 0, { "Off", "On" }, .acts = true }, { "avatar", "Create avatar", 4, 1 } };
static const menu_look MENU_I_sound[] = { { "microphone", "Microphone", 0, 0 }, { "sound_test_puck", "Sound test", 4, 1 }, { "setup_again", "Set up again", 5, 0 } };
static const menu_look MENU_I_security[] = { { "pin", "PIN code", 0, 0 }, { "pin_grid", "Number grid", 7, 1, { "Off", "On" }, .acts = true }, { "backup", "Backup", 0, 1 }, { "forget", "Forget on restart", 5, 0, { "Off", "On" }, .acts = true }, { "add_wallet", "Add another wallet", 3, 0 } };
static const menu_look MENU_I_update[] = { { "upd_look", "Check for updates", 0, 0, { "Off", "On" }, .acts = true }, { "upd_auto", "Auto update", 5, 1, { "Off", "On" }, .acts = true }, { "look_now", "Check now", 0, 0 }, { "from_file", "From a file", 3, 1 } };
static const menu_look MENU_I_palettes[] = { { "random", "Random", 0, 0, .sign = SIGN_AGAIN, .acts = true }, { "mine", "My own", 1, 1 } };
static const menu_look MENU_I_advanced[] = { { "letters", "Capitals", 7, 1, { "Off", "On" }, .acts = true }, { "tapzoom", "Double-tap zoom", 5, 1, .away = true, .acts = true }, { "keys_move", "Moving keys", 7, 1, { "Off", "On" }, .acts = true }, { "fps", "Frame rate", 7, 0, { "Off", "On" }, .acts = true }, { "view_size", "Size on screen", 0, 1, .away = true }, { "simulator", "Simulator", 3, 0 }, { "load_times", "Last download", 5, 0 }, { "speech", "Speech test", 7, 1 }, { "speech_times", "Speech speed", 5, 1 }, { "speech_check", "Speed check", 0, 1 } };
static const menu_look MENU_I_extras[] = { { "swap", "Swap tray", 0, 0 }, { "recorder", "Voice recorder", 1, 1 }, { "line", "Line stories", 2, 0 }, { "game", "Game", 1, 0 }, { "ipod", "Music", 3, 0 }, { "clock", "Clock", 3, 1 }, { "practice", "Word list", 8, 0 }, { "sing", "Sing", 5, 0 }, { "video", "Video", 0, 1, .away = true }, { "sound", "Sound", 5, 1 }, { "advanced", "Advanced", 2, 1 } };
static const menu_look MENU_I_recorder[] = { { "record", "Record", 1, 1 }, { "recordings", "Recordings", 0, 1, .edge = 1.22f } };
static const menu_screen MENU_SCREENS[] = { { "home", "Jonemo", 3, MENU_I_home, true, 0.205f }, { "create", "Create a wallet", 2, MENU_I_create }, { "ways", "Create a wallet", 3, MENU_I_ways }, { "any", "Any text", 3, MENU_I_any }, { "count", "Mnemonic phrase", 5, MENU_I_count }, { "have", "I have a wallet", 6, MENU_I_have }, { "wallets", "Wallets", 3, MENU_I_wallets }, { "wallet_name", "Name", 0, NULL }, { "another", "Another wallet", 2, MENU_I_another }, { "address", "", 4, MENU_I_address }, { "home_kept", "Jonemo", 5, MENU_I_home_kept }, { "settings", "Settings", 6, MENU_I_settings, false, 0.420f }, { "general", "General", 4, MENU_I_general }, { "screen", "Screen", 6, MENU_I_screen }, { "pin", "PIN code", 3, MENU_I_pin }, { "pin_copy", "Your copy", 4, MENU_I_pin_copy }, { "reset", "Reset", 0, NULL }, { "face", "Face", 3, MENU_I_face }, { "clock", "Clock", 0, NULL }, { "timing", "Brightness", 0, NULL }, { "sound", "Sound", 3, MENU_I_sound }, { "security", "Security", 5, MENU_I_security }, { "update", "Software update", 4, MENU_I_update }, { "palettes", "Colors", 2, MENU_I_palettes }, { "advanced", "Advanced", 10, MENU_I_advanced }, { "extras", "Extras", 11, MENU_I_extras }, { "recorder", "Voice recorder", 2, MENU_I_recorder }, { "keyboard", "Keyboard", 0, NULL }, { "sim", "Simulator", 0, NULL }, { "avatar", "Create avatar", 0, NULL }, { "swap", "Swap trays", 0, NULL } };
#define MENU_SCREENS_N 31
/* the screens without Back in the bottom arc and why: */
/*   home: Home: nothing is behind it. It said Welcome there until 1.1.421;  */
/*   splash: The opening: it goes on to Home by itself */
/*   screen_setup: First start: the puck needs to know which screen setting shows a picture before anything else can be seen */
/*   mic_setup: First start: picking the microphone, with no screen before it. From Extras > Sound it has Back */
/*   clock_setup: First start: the time of day, after the microphone; Next goes on. From Extras it has Back */
/*   steps: First start: the first of the first steps. Nothing is behind it, and its circle goes on */
/*   net_offer: First start: whether to use Wi-Fi, after the time of day. Not now and Yes both go on */
/*   lock: The page that asks for the PIN at a start and after a pause: nothing is behind it before the right one */
/*   pin_first: First start: whether to set a PIN, asked once. Not now goes on */
/*   restarting: After a reset: the puck is restarting */
/*   game: The game needs the whole glass: a long press goes back to Extras, as its pop-up says */
/*   sing: The game needs the whole glass: a long press goes back to Extras, as its pop-up says */
/*   ipod: The wheel needs the whole glass:  A long press goes back to Extras, as its pop-up says; MENU goes back too */
/*   line: His line runs from rim to rim and the words of the poem stand under it: a long press goes back to Extras, as its pop-up says */
#define MENU_NO_BACK_N 14
static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { "home", "splash", "screen_setup", "mic_setup", "clock_setup", "steps", "net_offer", "lock", "pin_first", "restarting", "game", "sing", "ipod", "line" };
#define MENU_GAME_POPUP "Long press to exit"
#define MENU_KEYBOARD_SPACE "space"
enum { MENU_SIM_GRAVITY, MENU_SIM_BOUNCE, MENU_SIM_GLIDE, MENU_SIM_ATTRACT, MENU_SIM_REACH, MENU_SIM_GAP, MENU_SIM_SIZE, MENU_SIM_EDGE_SIZE, MENU_SIM_EDGE_DEEP, MENU_SIM_EDGE_GAP, MENU_SIM_N };
static const char *const MENU_SIM_NAMES[] = { "Gravity", "Bounce", "Glide", "Attraction", "Pull reach", "Gap", "Size", "Edge size", "Edge depth", "Edge gap" };
#define MENU_SIM_DEMO { "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight" }
#define MENU_SIM_LEAST 0.120f
#define MENU_SIM_RESET "Defaults"
#define MENU_SWIPES_CIRCLES "Circles open\na new screen"
#define MENU_SWIPES_TAP "Tap one to go on"
#define MENU_SWIPES_UP "Swipe up from the\nbottom to go back"
#define MENU_SWIPES_DOWN "Swipe down from the top\nfor Settings"
#define MENU_SWIPES_TRY "Try it"
#define MENU_SWIPES_HERE "These are your settings"
#define MENU_SWIPES_ON "Swipe up to go on"
#define MENU_TIMING_UNIT "seconds"
#define MENU_TIMING_NEVER "Never"
#define MENU_SHOW_WAKE "Swipe up to unlock"
#define MENU_SHOW_WAKE_AGAIN "Swipe up again to unlock"
#define MENU_SHOW_DIMS "Dimming in %d seconds"
#define MENU_SHOW_DIMS_1 "Dimming in 1 second"
#define MENU_SHOW_OFF "Screen off in %d seconds"
#define MENU_SHOW_OFF_1 "Screen off in 1 second"
#define MENU_SHOW_DIMMED "Dimmed"
#define MENU_SHOW_KEEPS "Keeping the lights on"
/* what the bottom arc calls the page Back leads to */
#define PAGE_HOME "Home"
#define PAGE_CREATE "Create a wallet"
#define PAGE_HAVE "I have a wallet"
#define PAGE_SETTINGS "Settings"
#define PAGE_WALLET "Your wallet"
#define PAGE_ADDRESSES "Coins"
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
#define PAGE_PALETTES "Colors"
#define PAGE_MYCOL "My colors"
#define PAGE_GLOBE "Color globe"
#define PAGE_SWAPS "Trays"
#define PAGE_SWAP "Swap tray"
#define PAGE_SWAP_PEOPLE "People"
#define PAGE_SWAP_SLOTS "Slots"
#define PAGE_SWAP_CLICKS "Clicks"
#define PAGE_SWAP_SLOT "Slot"
#define PAGE_SIM "Simulator"
#define PAGE_KEYBOARD "Keyboard"
#define PAGE_SOUND "Sound"
#define PAGE_SECURITY "Security"
#define PAGE_PIN "PIN code"
#define PAGE_PIN_WAIT "Require PIN"
#define PAGE_PIN_COPY "Your copy"
#define PAGE_PIN_NEW "New PIN"
#define PAGE_GENERAL "General"
#define PAGE_SCREEN "Screen"
#define PAGE_ABOUT "About"
#define PAGE_EXTRAS "Extras"
#define PAGE_UPDATE "Software update"
#define PAGE_RESET "Reset"
#define PAGE_RESET_ASK "Reset"
#define PAGE_HOME_SCREEN "Add to Home Screen"
#define PAGE_OFFLINE "Offline copy"
#define PAGE_SOUND_TEST "Sound test"
#define PAGE_VERIFY "Verify it"
#define PAGE_PRACTICE "Word list"
#define PAGE_RECORDER "Voice recorder"
#define PAGE_VIDEO "Video"
#define PAGE_RECORDINGS "Recordings"
#define PAGE_RECORDING "Recording"
#define PAGE_ANY "Any text"
#define PAGE_STORY "Your story"
#define PAGE_TYPE "Your own text"
#define PAGE_WORD "Change a word"
#define PAGE_COUNT "How many words?"
#define PAGE_WORDS "Your words"
#define PAGE_MNEM "Mnemonic phrase"
#define PAGE_ADDRESS "Address"
#define PAGE_ADDRESS_BACK "Whole address"
#define PAGE_HIDORDER "Your order"
#define PAGE_HIDSTORY "The story"
#define PAGE_HIDKEEP "The order"
#define PAGE_HIDTYPE "The story"
#define PAGE_HIDOPEN "The order"
#define PAGE_SENDCHECK "Check it"
#define PAGE_PUCKPAY "Sign on the puck"
#define PAGE_PUCKSEED "Play to my puck"
#define PAGE_REPLACE "Start another"
#define PAGE_ON_PUCK "On the puck"
#define PAGE_ON_PHONE "On my phone"
#define PAGE_LETTERS "Letters"
#define PAGE_READY "Sign a transaction"
#define PAGE_PAPER "Write on paper"
/* in the middle of something: the screensaver never moves their circles */
#define MENU_MIDDLE_N 32
static const char *const MENU_MIDDLE[MENU_MIDDLE_N] = { "Create a wallet", "I have a wallet", "On the puck", "On my phone", "Any text", "Your story", "Your own text", "Change a word", "How many words?", "Your words", "Mnemonic phrase", "Letters", "Write on paper", "Hidden wallet", "Your order", "The story", "The order", "The story", "The order", "Passphrase", "Send", "Check it", "Sign on the puck", "Play to my puck", "Sign a transaction", "Start another", "Remove", "Private key", "Your copy", "New PIN", "Reset", "Reset" };
#define MENU_SETTINGS_INSIDE 0.42f
#define MENU_APP_ADDRESS "jonemo.com"
#define MENU_APP_CREATE "https://jonemo.com/#create"
#define MENU_PHONE_SCAN "Scan this code"
#define MENU_PHONE_BRING "Write it down, then bring it here"
#define MENU_PHONE_SOUND "Seed by sound"
#define MENU_PHONE_TYPE "Type the words"
/* Settings > General > Reset, and a wallet's own Delete */
#define MENU_RESET_MEMORY_LABEL "The puck's memory"
#define MENU_RESET_MEMORY_ASK "Erase the puck's memory"
#define MENU_RESET_MEMORY_SAYS "All your settings will reset, and the phrase will be erased from the puck's memory. The SD card isn't touched."
#define MENU_RESET_MEMORY_MORE "All your settings will reset, and every phrase will be erased from the puck's memory. The SD card isn't touched."
#define MENU_RESET_MEMORY_BARE "All your settings will reset. There is no phrase in the puck's memory. The SD card isn't touched."
#define MENU_RESET_CARD_LABEL "The SD card"
#define MENU_RESET_CARD_NONE "No SD card in"
#define MENU_RESET_CARD_ASK "Erase the SD card"
#define MENU_RESET_CARD_SAYS "Everything on the SD card will be deleted: your recordings%s, and the backup with your seed, if there is one. The puck's memory isn't touched."
#define MENU_RESET_BOTH_ASK "Erase the puck's memory and the SD card"
#define MENU_RESET_BOTH_SAYS "Your seed, your settings, and everything on the SD card will be deleted. Without your phrase written down, your coins will be lost."
#define MENU_RESET_BOTH_MORE "Every seed, your settings, and everything on the SD card will be deleted. Without your phrases written down, your coins will be lost."
#define MENU_RESET_BOTH_BARE "Your settings and everything on the SD card will be deleted. No seed is on the puck, but one may be on the card."
#define MENU_RESET_SEED_ASK "Delete %s"
#define MENU_RESET_SEED_SAYS "Its seed will be deleted from the puck's memory. Without your phrase written down, its coins will be lost."
#define MENU_RESET_BUTTON "Reset"
#define MENU_RESET_HOLD "Hold for %d sec"
#define MENU_RESET_IN "Resetting in"
#define MENU_RESET_NOW "Resetting"
#define MENU_RESET_CANCEL "Press to cancel reset"
#define MENU_RESET_LOSE "You will need your original words, or you will not be able to restore your coins."
#define MENU_RESET_LOSE_MORE "You will need the original words of every wallet, or you will not be able to restore your coins."
#define MENU_RESET_LOSE_CARD "The backup on the card will be deleted too. Without another copy of your words, you will not be able to restore your coins."
#define MENU_RESET_DONE "Erased"
#define MENU_RESET_RESTARTS "Restarting"
#define MENU_RESET_FAILED "Not erased"
#define MENU_RESET_FAILED_CARD "The SD card could not be erased. Check it is in properly and try again."
#define MENU_RESET_FAILED_MEMORY "The puck's memory could not be erased. Try again."
#define MENU_RESET_CARD_DONE "The SD card is empty now."
/* Settings > Security > PIN code, and the pages that ask for it */
#define MENU_PIN_ON "On"
#define MENU_PIN_OFF "Off"
#define MENU_PIN_WAIT "after it goes to sleep"
#define MENU_PIN_WAIT_DARK "after the screen goes dark"
#define MENU_PIN_ALWAYS "The PIN is always asked for before signing"
#define MENU_PIN_LONGER "A longer time needs your PIN"
#define MENU_PIN_WHY "It keeps out whoever picks the puck up. Someone with a computer can still get in."
#define MENU_PIN_SET "Set a PIN"
#define MENU_PIN_NONE_KEPT "Forget on restart is on, so no seed is kept here and there is nothing to lock."
#define MENU_PIN_FIRST "Would you like to set up a PIN code?"
#define MENU_PIN_FIRST_NO "Not now"
#define MENU_PIN_YOURS "Your PIN"
#define MENU_PIN_LOCKED "Locked"
#define MENU_PIN_NEW "New PIN"
#define MENU_PIN_AGAIN "Once more"
#define MENU_PIN_DIFFER "Not the same.\nNew PIN"
#define MENU_PIN_FORGOT "Forgot?"
#define MENU_PIN_OK "OK"
#define MENU_PIN_LEAST "Type at least %d digits"
#define MENU_PIN_SOME "%d of at least %d"
#define MENU_PIN_HAVE "%d digits"
#define MENU_PIN_MOST_THERE "%d digits, the most"
#define MENU_PIN_HARDENS "Hardening your PIN"
#define MENU_PIN_CHECKS "Checking your PIN"
#define MENU_PIN_EASY "Easy to guess"
#define MENU_PIN_EASY_SAYS "This is one of the first that anyone tries."
#define MENU_PIN_EASY_NO "Pick another"
#define MENU_PIN_EASY_YES "Use it"
#define MENU_PIN_DONE "Your PIN is on"
#define MENU_PIN_DONE_SAYS "If you forget it, the puck can only be reset, and only your written words bring the wallet back."
#define MENU_PIN_CHANGED "New PIN set"
#define MENU_PIN_CHANGED_SAYS "If you forget it, the puck can only be reset, and only your written words bring the wallet back."
#define MENU_PIN_FAILED "Not changed"
#define MENU_PIN_FAILED_SAYS "Jonemo could not write it down. Everything is as it was. Try again."
#define MENU_PIN_WRONG "Not that one"
#define MENU_PIN_NEXT "Next try in %s"
#define MENU_PIN_LEFT "%d tries left"
#define MENU_PIN_LEFT_ONE "1 try left"
#define MENU_PIN_LAST "After that, the wallet kept here is erased."
#define MENU_PIN_PLUGGED "Keep it plugged in"
#define MENU_PIN_SAME "Same one again"
#define MENU_PIN_FORGOT_LONG "Forgot PIN"
#define MENU_PIN_RESTART "Restart first"
#define MENU_PIN_RESTART_SAYS "There is not enough memory free to check it now. After a restart there is. This did not count as a try."
#define MENU_PIN_RESTART_BUTTON "Restart"
#define MENU_PIN_FAULT "Not checked"
#define MENU_PIN_FAULT_SAYS "Jonemo could not write the try down, so it did not look. This did not count."
#define MENU_PIN_GONE "Erased"
#define MENU_PIN_GONE_SAYS "That was the tenth wrong PIN. The wallet is gone from the puck. Only your written words bring it back."
#define MENU_PIN_UNREAD "The lock can't be read"
#define MENU_PIN_UNREAD_SAYS "Nothing was erased. Get the newest version, or reset the puck in Settings, General."
#define MENU_PIN_TURN_OFF "Turn the PIN off?"
#define MENU_PIN_TURN_OFF_SAYS "The seed then lies on the puck unlocked, as before."
#define MENU_PIN_TURN_OFF_BUTTON "Turn off"
#define MENU_PIN_TURNED_OFF "The PIN is off"
#define MENU_PIN_FORGET_TOO "This turns the PIN off too."
#define MENU_COPY_SUB "Ten wrong PINs erase the wallet. Where is your copy?"
#define MENU_COPY_SUB_OF "Ten wrong PINs erase the wallets. Where is the copy of %s?"
#define MENU_COPY_ASKS "Word %d?"
#define MENU_COPY_ASKS_TEXT "Word %d of your text?"
#define MENU_COPY_WITH_PASS "Its passphrase has to be there too."
#define MENU_COPY_WRONG "Not that word"
#define MENU_COPY_WRONG_SAYS "Look at your paper once more, or select Show my words and write them down."
#define MENU_COPY_RIGHT "Your copy is good"
#define MENU_COPY_RIGHT_SAYS "It brings %s back if anything happens to the puck."
#define MENU_COPY_SKIP "Go on without a copy?"
#define MENU_COPY_SKIP_SAYS "If the puck gets lost, breaks or is erased, the coins in %s are gone for good."
#define MENU_COPY_NONE "%s has no copy yet"
#define MENU_COPY_NONE_SHORT "No copy yet"
#define MENU_COPY_CARD_NONE "No SD card"
#define MENU_COPY_CARD_NONE_SAYS "Put one in, and it goes on by itself."
#define MENU_COPY_CARD_WAIT_IN "Waiting for an SD card"
#define MENU_COPY_CARD_WAIT_OTHER "Waiting for another card"
#define MENU_COPY_CARD_WAIT_OUT "Waiting for the card to come out"
#define MENU_COPY_CARD_OTHER "Not this card"
#define MENU_COPY_CARD_OTHER_SAYS "It holds the copy of another wallet. Use another one."
#define MENU_COPY_CARD_FAILED "Not written"
#define MENU_COPY_CARD_FAILED_SAYS "The copy on the SD card could not be read back. Try another card."
#define MENU_COPY_CARD_OUT "Now take the card out"
#define MENU_COPY_CARD_OUT_SAYS "The words on it can be read by anyone. Keep it as safe as paper."
#define MENU_PIN_WAITS_N 5
static const struct { uint16_t s; const char *name; } MENU_PIN_WAITS[] = { { 0, "Immediately" }, { 30, "30 seconds" }, { 60, "1 minute" }, { 120, "2 minutes" }, { 300, "5 minutes" } };
#define MENU_ABOUT_VERSION "Version"
#define MENU_ABOUT_SIGNED "Signed"
#define MENU_ABOUT_RELEASED "Released"
#define MENU_ABOUT_WHY "Why is Jonemo safe?"
#define MENU_ABOUT_MEMORY "Memory"
#define MENU_ABOUT_STORAGE "Storage"
#define MENU_ABOUT_FREE "%s / %s free"
#define MENU_ABOUT_CARD "SD card"
#define MENU_ABOUT_NONE "None"
#define MENU_ABOUT_STRANGE "Can't be read"
#define MENU_CODE_WIFI "Scan with your phone's camera\nand join. Then its page opens"
#define MENU_CODE_WIFI_BIG "Scan with your phone's camera\nto join Jonemo"
#define MENU_CODE_PAGE "Pick your Wi-Fi on the phone"
#define MENU_CODE_PAGE_LOW "No page there? Scan with the camera"
#define MENU_CODE_PAGE_BIG "Now scan this with the camera"
#define MENU_CODE_PAGE_BIG_LOW "or type 192.168.4.1"
#define MENU_CODE_AGAIN "Scan with the camera to try again"
#define MENU_CODE_WIFI_AGAIN "Try again there, or scan with the camera"
#define MENU_CODE_IN_APP "That is the puck's Wi-Fi. Scan it with your phone's camera."
#define MENU_CODE_WATCH "In Jonemo:\nScan watch key"
#define MENU_CODE_WATCH_LOW "Under I have a wallet"
#define MENU_CODE_SIGNED "In Jonemo on your phone\nselect Scan signed transaction"
#define MENU_CODE_SIGNED_LOW "Then tap Send it"
#define MENU_CODE_LISTEN "Scan its lock, then play"
#define MENU_CODE_SOUND_TEST "Scan its key, then play"
#define MENU_CHECK_OPEN "It came unlocked: others may have heard it"
#define MENU_CHECK_BIG_FEE "The fee is over a tenth of the amount"
#define MENU_CHECK_ALL_BACK "All of it comes back to you"
#define MENU_CHECK_UNKNOWN "It also pays an address I can't read"
#define MENU_WIPE_FORGET_MORE "This deletes every seed kept on the puck. They work until it restarts or is unplugged. After that, your paper is the only copy."
#define MENU_WIPE_REC " (%d of them)"
#define MENU_WIPE_REC_ONE " (1)"
#define MENU_MANY_WALLET "Wallet"
#define MENU_MANY_ADDED "is open"
#define MENU_MANY_OPEN "Open"
#define MENU_MANY_DELETE "Delete %s?"
#define MENU_MANY_WIPED "Deleted"
#define MENU_MANY_NOW "%s is open now."
#define MENU_MANY_SUB "The one you have stays open too"
static const uint8_t MENU_MANY_LOOKS[] = { 1, 4, 3, 0, 7, 5 };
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
#define MENU_UPD_NEWEST "the latest"
#define MENU_UPD_OFFER "New update"
#define MENU_UPD_VERSION "Version"
#define MENU_UPD_LOADING "Downloading"
#define MENU_UPD_LOADED "Downloaded"
#define MENU_UPD_INSTALLS "Installing in"
#define MENU_UPD_RESTARTS "Restarting"
#define MENU_UPD_OF "of"
#define MENU_UPD_MB "MB"
#define MENU_UPD_SPEED_KB "@ %d KB/s"
#define MENU_UPD_TIME_LEFT "about %s remaining"
#define MENU_UPD_MINUTE "minute"
#define MENU_UPD_MINUTES "minutes"
#define MENU_UPD_SECONDS "seconds"
#define MENU_UPD_SOON "%s is almost ready"
#define MENU_UPD_AGAIN "Jonemo looks again by himself in a minute"
#define MENU_UPD_SWIPE "Swipe up to cancel"
#define MENU_UPD_PLUGGED "Keep it plugged in"
#define MENU_UPD_STOP "Cancel the update?"
#define MENU_UPD_STOP_OFFER "Update later?"
#define MENU_UPD_KEEP "Keep updating"
#define MENU_UPD_NOW "Update now"
#define MENU_UPD_CANCEL "Not now"
#define MENU_UPD_LATER "Later"
#define MENU_UPD_SKIP "Skip this version"
#define MENU_UPD_INSTALL "Install"
#define MENU_UPD_CLOSES "It closes your open wallet"
#define MENU_UPD_ITSELF "Auto update"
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
static const char *const MENU_CLOCK_WORDS[5] = { "Year", "Month", "Day", "Hour", "Minute" };
static const char *const MENU_MONTHS[12] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };
static const char *const MENU_MONTHS_WHOLE[12] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
#define MENU_CLOCK_ZONE "Time zone GMT"
#define MENU_CLOCK_SUMMER "Summer time"
#define MENU_CLOCK_HAND "Set by hand"
#define MENU_CLOCK_LATER "Wi-Fi sets the time"
static const char *const MENU_TIMING_WORDS[3] = { "Dim", "Screen off", "QR on" };
