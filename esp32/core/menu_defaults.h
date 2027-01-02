/* menu_defaults.h - made by tools/menu_data.mjs from the app's shared/menu.js. Do not edit by hand. */
/* SHA-256 of shared/menu.js: bdab37fb9beb9184be3f253b149de1a2394b8aaa05c19474e763fb2c186b4092 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "sign_icons.h"
#include "lang.h"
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
typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; const char *pick[4]; uint8_t pick_n, r; const char *why, *says[4]; float edge; bool arc; uint8_t sign; bool away, acts, box; uint8_t row; const char *under; } menu_look;      /* under: it is about that switch, and pale while that one is off; arc: it lies in the bottom arc, on a screen that has nothing to go back to; pick: the words of a picker, in its marble of radius r, and the line that stands there while it can not be chosen; ci: the place in the shared order; inv: the inverse look; state: a toggle's words for off and on, shown under its name */
typedef struct { const char *key, *title; uint8_t n; const menu_look *items; bool alike; float inside; bool leads, steps; } menu_screen;
/* what an avatar can wear at his neck, by its number in js/avatar-parts.js */
#define MENU_NECKS { "None", "Bow tie", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Flowers", "Pearls" }
static const menu_look MENU_I_home[] = { { "create", "Create a seed phrase", 0, 0 }, { "have", "I have a seed phrase", 1, 0 }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_create[] = { { "on_puck", "On this device", 2, 0 }, { "on_phone", "On another device", 1, 1 } };
static const menu_look MENU_I_ways[] = { { "any", "Any text", 2, 0 }, { "spin", "Spin a seed phrase", 1, 0 }, { "mnem", "Mnemonic phrase", 5, 1 } };
static const menu_look MENU_I_any[] = { { "story", "Generate a poem or story", 0, 0 }, { "type", "Enter my own", 3, 1 }, { "hidden", "Hidden wallet", 7, 0, .away = true } };
static const menu_look MENU_I_count[] = { { "twelve", "12 words", 5, 0, .r = 54 }, { "twentyfour", "24 words", 1, 1, .r = 49 }, { "eighteen", "18 words", 4, 0, .r = 32 }, { "fifteen", "15 words", 6, 1, .r = 32 }, { "twentyone", "21 words", 3, 0, .r = 32 } };
static const menu_look MENU_I_have[] = { { "type_words", "Type 12 to 24 words", 3, 0 }, { "type_text", "Type my own text", 2, 0 }, { "watch", "Scan watch key", 1, 1, .away = true }, { "hidden", "Hidden wallet", 7, 0, .away = true }, { "sound", "Receive by sound", 5, 1 }, { "hear_watch", "Receive watch key", 1, 1 }, { "sd", "Load from SD", 4, 0 } };
static const menu_look MENU_I_wallets[] = { { "delete_wallet", "Delete the open one", 1, 1 }, { "add_wallet", "Add another wallet", 0, 1 } };
static const menu_look MENU_I_another[] = { { "create", "Create a seed phrase", 1, 0, .edge = 1.14f }, { "have", "I have a seed phrase", 1, 1, .edge = 1.14f } };
static const menu_look MENU_I_address[] = { { "send", "Send", 0, 0 }, { "copy", "Copy", 5, 0, .away = true, .acts = true }, { "share", "Share", 4, 0, .away = true, .acts = true }, { "key", "Other side", 1, 0 } };
static const menu_look MENU_I_home_watch[] = { { "addresses", "My coins", 5, 0 }, { "forget", "Forget watch key", 1, 0 }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_home_kept[] = { { "watch_key", "Show my watch key to another device", 4, 0 }, { "sign", "Sign a transaction from another device", 0, 0 }, { "wipe", "Wipe the device", 1, 0 }, { "addresses", "My coins", 5, 0 }, { "settings", "Settings", 2, 0, .arc = true } };
static const menu_look MENU_I_settings[] = { { "general", "General", 8, 0 }, { "security", "Security", 7, 1 }, { "screen", "Display", 0, 1 }, { "avatars", "Avatar", 1, 1 }, { "wifi", "Wi-Fi", 5, 0 } };
static const menu_look MENU_I_general[] = { { "update", "Software update", 2, 1 }, { "about", "About", 0, 0 }, { "clock", "Date & Time", 3, 1 }, { "language", "Language", 5, 0 }, { "home_screen", "Add to Home Screen", 3, 0, .away = true }, { "advanced", "Advanced", 8, 0 }, { "restart", "Restart", 1, 1 }, { "testing", "Developer", 4, 1 } };
static const menu_look MENU_I_screen[] = { { "flat", "Flat look", 7, 1, { "Off", "On" }, .acts = true }, { "light", "Invert colors", 7, 1, { "Off", "On" }, .acts = true }, { "hand", "Mirror", 7, 1, { "Off", "On" }, .acts = true }, { "face", "Screensaver", 1, 0 }, { "timing", "Brightness", 0, 0 }, { "colors", "Colors", 5, 0 }, { "page_face", "On every page", 4, 1 }, { "rotation", "Rotation", 3, 1 }, { "guide", "Show tips", 6, 0, { "Off", "On" }, .acts = true } };
static const menu_look MENU_I_pin[] = { { "pin_wait", "Require PIN", 0, 0 }, { "pin_change", "Change it", 3, 1 }, { "pin_off", "Turn it off", 1, 0 } };
static const menu_look MENU_I_pin_copy[] = { { "copy_paper", "On paper", 0, 0 }, { "copy_card", "SD card", 4, 0 }, { "copy_show", "Show my words", 1, 1 }, { "copy_skip", "Skip for now", 6, 1 } };
static const menu_look MENU_I_backup[] = { { "copy_now", "Copy it now", 5, 0 }, { "card_list", "SD card", 4, 0 } };
static const menu_look MENU_I_card_wallets[] = { { "card_add", "Add this wallet", 4, 0 } };
static const menu_look MENU_I_card_wallet[] = { { "card_open", "Open it", 1, 0 }, { "card_erase", "Erase it", 6, 0 } };
static const menu_look MENU_I_card_lock[] = { { "lock_password", "Password", 1, 0 }, { "lock_pin", "PIN", 3, 0 }, { "lock_open", "Not locked", 5, 0 } };
static const menu_look MENU_I_face[] = { { "show_face", "Show avatar", 5, 0, { "Off", "On" }, .acts = true, .box = true }, { "show_clock", "Show clock", 5, 0, { "Off", "On" }, .acts = true, .box = true }, { "show_secs", "Seconds", 5, 0, { "Off", "On" }, .acts = true, .box = true } };
static const menu_look MENU_I_avatars[] = { { "parts", "Parts", 3, 0 }, { "avatar", "Create another avatar", 4, 1 } };
static const menu_look MENU_I_page_face[] = { { "page_eyes", "Eyes", 4, 1, { "Off", "On" }, .acts = true, .box = true }, { "page_clock", "Clock", 4, 1, { "Off", "On" }, .acts = true, .box = true } };
#define MENU_CHECKS_PARTS { { "", "Eyes", NULL, -1, 1 }, { "brow", "Eyebrows", NULL, 1, 0 }, { "mouth", "Mouth", NULL, 3, 0 }, { "", "Beard", NULL, 4, 0 }, { "lash", "Eyelashes", NULL, -1, 0 }, { "nose", "Nose", NULL, 2, 0 }, { "", "Cheeks", NULL, 5, 0 }, { "", "Glasses", NULL, 7, 0 }, { "hair", "Hair", NULL, 0, 0 }, { "hands", "Hands", NULL, 12, 0 }, { "", "Holding", NULL, 15, 0 }, { "tie", "Neck", "Tie", 11, 0 }, { "", "Shirt", NULL, 10, 0 }, { "", "Pants", NULL, 13, 0 }, { "", "Shoes", NULL, 14, 0 }, { "ears", "Ears", NULL, 6, 0 }, { "hat", "Hat", NULL, 9, 0 }, { "headphones", "Headphones", NULL, 8, 0 } }   /* a page of check marks: each box's setting, its words, its words for Jonemo, its place in an avatar's number, always on */
#define MENU_CHECKS_PARTS_N 18
static const menu_look MENU_I_sound[] = { { "microphone", "Microphone", 0, 0 }, { "sound_test_puck", "Sound test", 4, 1 }, { "setup_again", "Set up again", 5, 0 }, { "speech", "Speech", 7, 1 } };
static const menu_look MENU_I_security[] = { { "pin", "PIN code", 0, 0 }, { "backup", "Backup", 0, 1 }, { "forget", "Save seed phrase\nto device memory", 5, 0, { "Off", "On" }, .acts = true }, { "keep_card", "Save seed phrase\nto SD card", 5, 1, { "Off", "On" }, .acts = true }, { "add_wallet", "Add another wallet", 3, 0 }, { "reset", "Reset", 1, 1 } };
static const menu_look MENU_I_update[] = { { "upd_look", "Auto check", 0, 0, { "Off", "On" }, .acts = true, .row = 2 }, { "upd_auto", "Auto update", 5, 1, { "Off", "On" }, .acts = true, .row = 2 }, { "look_now", "Check now", 0, 0, .r = 54 }, { "whats_new", "What's new", 4, 0, .r = 40 }, { "from_file", "From a file", 3, 1, .r = 38 } };
static const menu_look MENU_I_palettes[] = { { "random", "Random", 0, 0, .sign = SIGN_AGAIN, .acts = true }, { "mine", "My own", 1, 1 } };
static const menu_look MENU_I_advanced[] = { { "bar_on", "Bottom bar", 7, 1, { "Off", "On" }, .acts = true, .row = 1 }, { "bar_look", "Solid", 7, 1, { "On", "Off" }, .acts = true, .under = "bar_on" }, { "bar_fades", "Fades", 7, 1, { "Off", "On" }, .acts = true, .box = true, .under = "bar_on" }, { "letters", "Capitals", 7, 1, { "Off", "On" }, .acts = true, .row = 1 }, { "tapzoom", "Double-tap zoom", 5, 1, .away = true, .acts = true, .row = 1 }, { "keys_move", "Growing keys", 7, 1, { "Off", "On" }, .acts = true, .row = 1 }, { "fps", "Frame rate", 7, 0, { "Off", "On" }, .acts = true, .row = 1 }, { "view_size", "Size on screen", 0, 1, .away = true, .acts = true, .row = 1 }, { "crash_send", "Send crash reports", 7, 1, { "Off", "On" }, .acts = true, .row = 1 }, { "upd_no_pin", "Update without PIN", 7, 1, { "Off", "On" }, .acts = true, .row = 1 }, { "show_tests", "Developer options", 7, 1, { "Off", "On" }, .acts = true, .row = 1 } };
static const menu_look MENU_I_testing[] = { { "swap", "Swap tray", 0, 0 }, { "recorder", "Voice recorder", 1, 1 }, { "link", "Face to face", 2, 1, .away = true }, { "line", "Line stories", 2, 0 }, { "simulator", "Simulator", 3, 1 }, { "load_times", "Update times", 5, 1 }, { "sound", "Sound", 4, 1 }, { "game", "Game", 1, 0 }, { "ipod", "Music", 3, 0 }, { "video", "Video", 0, 1, .away = true }, { "sing", "Sing", 5, 0 } };
static const menu_look MENU_I_speech[] = { { "speak", "Speak", 7, 1 }, { "speech_check", "Speed check", 0, 1 } };
static const menu_look MENU_I_recorder[] = { { "record", "Record", 1, 1 }, { "recordings", "Recordings", 0, 1, .edge = 1.22f } };
static const menu_screen MENU_SCREENS[] = { { "home", "Jonemo", 3, MENU_I_home, true, 0.205f, false, false }, { "create", "Create a seed phrase", 2, MENU_I_create }, { "ways", "Create a seed phrase", 3, MENU_I_ways }, { "any", "Any text", 3, MENU_I_any }, { "count", "Mnemonic phrase", 5, MENU_I_count, false, 0.000f, true, false }, { "have", "I have a seed phrase", 7, MENU_I_have, false, 0.000f, true, false }, { "wallets", "Wallets", 2, MENU_I_wallets }, { "wallet_name", "Name", 0, NULL }, { "another", "Another wallet", 2, MENU_I_another }, { "address", "", 4, MENU_I_address }, { "home_watch", "Jonemo", 3, MENU_I_home_watch, false, 0.000f, true, false }, { "home_kept", "Jonemo", 5, MENU_I_home_kept, false, 0.000f, true, false }, { "settings", "Settings", 5, MENU_I_settings, false, 0.420f, false, false }, { "general", "General", 8, MENU_I_general, false, 0.000f, false, true }, { "screen", "Display", 9, MENU_I_screen, false, 0.000f, false, true }, { "pin", "PIN code", 3, MENU_I_pin }, { "pin_copy", "Your copy", 4, MENU_I_pin_copy }, { "backup", "Backup", 2, MENU_I_backup }, { "card_wallets", "On this card", 1, MENU_I_card_wallets }, { "card_wallet", "Copy", 2, MENU_I_card_wallet }, { "card_lock", "Lock this copy?", 3, MENU_I_card_lock }, { "reset", "Reset", 0, NULL }, { "face", "Screensaver", 3, MENU_I_face }, { "clocks", "Clock", 0, NULL }, { "avatars", "Avatar", 2, MENU_I_avatars }, { "page_face", "On every page", 2, MENU_I_page_face }, { "parts", "Parts", 0, NULL }, { "clock", "Date & Time", 0, NULL }, { "timing", "Brightness", 0, NULL }, { "sound", "Sound", 4, MENU_I_sound }, { "security", "Security", 6, MENU_I_security }, { "update", "Software update", 5, MENU_I_update, false, 0.170f, true, false }, { "palettes", "Colors", 2, MENU_I_palettes }, { "advanced", "Advanced", 11, MENU_I_advanced }, { "testing", "Developer", 11, MENU_I_testing, false, 0.000f, false, true }, { "speech", "Speech", 2, MENU_I_speech }, { "recorder", "Voice recorder", 2, MENU_I_recorder }, { "keyboard", "Keyboard", 0, NULL }, { "sim", "Simulator", 0, NULL }, { "avatar", "Create another avatar", 0, NULL }, { "swap", "Swap trays", 0, NULL } };
#define MENU_SCREENS_N 41
/* the screens without Back in the bottom arc and why: */
/*   setup_language: The first setup's language: the page before it found out how the screen is wired */
/*   setup_clock: The first setup's clock: what is before it found out how the screen and the microphone are wired, and nobody goes back into that */
/*   setup_mic: The first setup's microphone: the page before it found out how the screen is wired */
/*   home: Home: nothing is behind it. It said Welcome there until 1.1.421;  */
/*   splash: The opening: it goes on to Home by itself */
/*   screen_setup: First start: the puck needs to know which screen setting shows a picture before anything else can be seen */
/*   steps: First start: the first of the first steps. The setup before it is done, and the way back is what they teach next; its circle goes on */
/*   lock: The page that asks for the PIN at a start and after a pause: nothing is behind it before the right one */
/*   restarting: After a reset: the puck is restarting */
/*   game: The game needs the whole glass: a long press goes back to Developer, as its pop-up says */
/*   sing: The game needs the whole glass: a long press goes back to Developer, as its pop-up says */
/*   ipod: The wheel needs the whole glass:  A long press goes back to Developer, as its pop-up says; MENU goes back too */
/*   line: His line runs from rim to rim and the words of the poem stand under it: a long press goes back to Developer, as its pop-up says */
#define MENU_NO_BACK_N 13
static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { "setup_language", "setup_clock", "setup_mic", "home", "splash", "screen_setup", "steps", "lock", "restarting", "game", "sing", "ipod", "line" };
#define MENU_TESTING 1   /* whether Advanced has the page Testing */
#define MENU_GAME_POPUP LT("Long press to exit")
#define MENU_KEYBOARD_SPACE LT("space")
enum { MENU_SIM_GRAVITY, MENU_SIM_BOUNCE, MENU_SIM_GLIDE, MENU_SIM_ATTRACT, MENU_SIM_REACH, MENU_SIM_GAP, MENU_SIM_SIZE, MENU_SIM_EDGE_SIZE, MENU_SIM_EDGE_DEEP, MENU_SIM_EDGE_GAP, MENU_SIM_GLASS, MENU_SIM_N };
static const char *const MENU_SIM_NAMES[] = { "Gravity", "Bounce", "Glide", "Attraction", "Pull reach", "Gap", "Size", "Edge size", "Edge depth", "Edge gap", "Glass" };
#define MENU_SIM_DEMO { "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight" }
#define MENU_SIM_LEAST 0.120f
#define MENU_SIM_RESET LT("Defaults")
#define MENU_SWIPES_CIRCLES LT("Circles open\na new screen")
#define MENU_SWIPES_TAP LT("Tap one to go on")
#define MENU_SWIPES_DOWN LT("Swipe down from the top\nfor Settings")
#define MENU_SWIPES_TRY LT("Try it")
#define MENU_SWIPES_HERE LT("These are your settings")
#define MENU_SWIPES_ON LT("Swipe up to go back")
#define MENU_PAGE_KINDS { "Digital", "Analog" }
#define MENU_PAGE_KINDS_N 2
#define MENU_PAGE_SIZE LT("Size")
#define MENU_PAGE_SIZES { "Small", "Medium", "Large" }
#define MENU_PAGE_SIZES_N 3
#define MENU_FACE_UNSET LT("Set Date & Time first")
#define MENU_FACE_GLIDE LT("Seconds")
#define MENU_FACE_GLIDES { "Jump", "Glide" }
#define MENU_FACE_GLIDES_N 2
#define MENU_FACE_PREVIEW LT("Preview")
#define MENU_FACE_AFTER LT("Start after")
#define MENU_TIMING_LIGHT LT("Screen\nbrightness")
#define MENU_TIMING_LIGHT_UNIT LT("%")
#define MENU_TIMING_UNIT LT("seconds")
#define MENU_TIMING_NEVER LT("Never")
#define MENU_SHOW_WAKE LT("Swipe up to unlock")
#define MENU_FACE_WHO { "Jonemo", "My avatar", "Random" }
#define MENU_FACE_WHO_N 3
#define MENU_CLOCKS { "Hands", "Classic", "Orbit", "Digits", "Juggler", "Random" }
#define MENU_CLOCKS_N 6
#define MENU_CLOCK_SECS { "No seconds", "Ball", "Fill", "Hand" }
#define MENU_CLOCK_SECS_N 4
#define MENU_CLOCK_SECS_IS LT("Seconds: %s")
#define MENU_PAGE_WHO { "Jonemo", "My avatar" }
#define MENU_PAGE_WHO_N 2
#define MENU_SHOW_BULB_LOW LT("Stays dimmed, never locks")
#define MENU_SHOW_BULB_HIGH LT("Stays bright, never locks")
#define MENU_SHOW_BULB_DIMMED LT("Stays dimmed")
#define MENU_SHOW_BULB_BRIGHT LT("Stays bright")
#define MENU_SHOW_BULB_DIMS_LOCKS LT("Dims in %s, locks in %s")
#define MENU_SHOW_BULB_OFF_LOCKS LT("Off in %s, locks in %s")
#define MENU_SHOW_BULB_DIMS LT("Dims in %s")
#define MENU_SHOW_BULB_OFF LT("Turns off in %s")
#define MENU_SHOW_BULB_LOCKS LT("Locks in %s")
#define MENU_SHOW_SECS LT("%d sec")
#define MENU_SHOW_MINS LT("%d min")
#define MENU_SHOW_RESTS LT("The light dims by itself")
#define MENU_SHOW_GOES LT("The light goes off by itself")
#define MENU_SHOW_KEEPS LT("The light stays on")
/* what the bottom arc calls the page Back leads to */
#define PAGE_HOME LT("Home")
#define PAGE_CREATE LT("Create a seed phrase")
#define PAGE_HAVE LT("I have a seed phrase")
#define PAGE_SETTINGS LT("Settings")
#define PAGE_WALLET LT("Your wallet")
#define PAGE_ADDRESSES LT("My coins")
#define PAGE_KEYASK LT("Private key")
#define PAGE_SEND LT("Send")
#define PAGE_HIDDEN LT("Hidden wallet")
#define PAGE_PASSPHRASE LT("Passphrase")
#define PAGE_MYWORDS LT("Your words")
#define PAGE_REMOVE LT("Remove")
#define PAGE_ANOTHER LT("Another wallet")
#define PAGE_WALLETS LT("Wallets")
#define PAGE_ADVANCED LT("Advanced")
#define PAGE_TESTING LT("Developer")
#define PAGE_WALLET_NAME LT("Name")
#define PAGE_WATCH_KEY LT("Watch key")
#define PAGE_FACE LT("Screensaver")
#define PAGE_AVATARS LT("Avatar")
#define PAGE_CLOCKS LT("Clock")
#define PAGE_PAGE_FACE LT("On every page")
#define PAGE_PALETTES LT("Colors")
#define PAGE_MYCOL LT("My colors")
#define PAGE_GLOBE LT("Color globe")
#define PAGE_SWAPS LT("Trays")
#define PAGE_SWAP LT("Swap tray")
#define PAGE_SWAP_PEOPLE LT("People")
#define PAGE_SWAP_SLOTS LT("Slots")
#define PAGE_SWAP_CLICKS LT("Clicks")
#define PAGE_SWAP_SLOT LT("Slot")
#define PAGE_SIM LT("Simulator")
#define PAGE_KEYBOARD LT("Keyboard")
#define PAGE_SOUND LT("Sound")
#define PAGE_SECURITY LT("Security")
#define PAGE_PIN LT("PIN code")
#define PAGE_PIN_WAIT LT("Require PIN")
#define PAGE_PIN_COPY LT("Your copy")
#define PAGE_BACKUP LT("Backup")
#define PAGE_CARD_WALLETS LT("On this card")
#define PAGE_CARD_WALLET LT("Copy")
#define PAGE_CARD_LOCK LT("Lock this copy?")
#define PAGE_PIN_NEW LT("New PIN")
#define PAGE_GENERAL LT("General")
#define PAGE_SCREEN LT("Display")
#define PAGE_ABOUT LT("About")
#define PAGE_UPDATE LT("Software update")
#define PAGE_RESET LT("Reset")
#define PAGE_RESET_WARN LT("Reset")
#define PAGE_RESET_ASK LT("Reset")
#define PAGE_HOME_SCREEN LT("Add to Home Screen")
#define PAGE_LANGUAGE LT("Language")
#define PAGE_NEWLANGUAGE LT("Language")
#define PAGE_OFFLINE LT("Offline copy")
#define PAGE_SOUND_TEST LT("Sound test")
#define PAGE_VERIFY LT("Verify it")
#define PAGE_RECORDER LT("Voice recorder")
#define PAGE_LINK LT("Face to face")
#define PAGE_LINK_ON LT("Face to face")
#define PAGE_LINK_DONE LT("Face to face")
#define PAGE_VIDEO LT("Video")
#define PAGE_RECORDINGS LT("Recordings")
#define PAGE_RECORDING LT("Recording")
#define PAGE_ANY LT("Any text")
#define PAGE_STORY LT("Story")
#define PAGE_POEM LT("Poem")
#define PAGE_TYPE LT("Your own text")
#define PAGE_COUNT LT("How many words?")
#define PAGE_SPIN_COUNT LT("How many words?")
#define PAGE_SPIN LT("Spin a seed phrase")
#define PAGE_HEAR LT("Receive by sound")
#define PAGE_HEARD LT("Seed phrase heard")
#define PAGE_WORDS LT("Your words")
#define PAGE_MNEM LT("Mnemonic phrase")
#define PAGE_ADDRESS LT("Address")
#define PAGE_ADDRESS_BACK LT("Whole address")
#define PAGE_HIDORDER LT("Your order")
#define PAGE_HIDSTORY LT("The story")
#define PAGE_HIDKEEP LT("The order")
#define PAGE_HIDTYPE LT("The story")
#define PAGE_HIDOPEN LT("The order")
#define PAGE_SENDCHECK LT("Check it")
#define PAGE_PUCKPAY LT("Sign on the device")
#define PAGE_PUCKSEED LT("Play to my device")
#define PAGE_PLAYTO LT("Play an address")
#define PAGE_PLAYOUT LT("Play to a device")
#define PAGE_REPLACE LT("Start another")
#define PAGE_ON_PUCK LT("On this device")
#define PAGE_ON_PHONE LT("On another device")
#define PAGE_LETTERS LT("Letters")
#define PAGE_READY LT("Sign a transaction")
#define PAGE_PAPER LT("Write on paper")
/* in the middle of something: the screensaver never moves their circles */
#define MENU_MIDDLE_N 40
static const char *const MENU_MIDDLE[MENU_MIDDLE_N] = { "Create a seed phrase", "I have a seed phrase", "On this device", "On another device", "Any text", "Story", "Poem", "Your own text", "How many words?", "How many words?", "Spin a seed phrase", "Receive by sound", "Seed phrase heard", "Your words", "Mnemonic phrase", "Letters", "Write on paper", "Hidden wallet", "Your order", "The story", "The order", "The story", "The order", "Passphrase", "Send", "Check it", "Sign on the device", "Play to my device", "Play an address", "Play to a device", "Sign a transaction", "Start another", "Remove", "Private key", "Your copy", "Lock this copy?", "New PIN", "Reset", "Reset", "Reset" };
#define MENU_SETTINGS_INSIDE 0.42f
#define MENU_APP_ADDRESS "jonemo.com"
#define MENU_APP_CREATE "https://jonemo.com/#create"
#define MENU_APP_TO LT("https://jonemo.com/#to:")
#define MENU_PHONE_SCAN LT("Scan this code")
#define MENU_PHONE_BRING LT("Write it down, then bring it here")
#define MENU_PHONE_SOUND LT("Receive by sound")
#define MENU_PHONE_TYPE LT("Type the words")
/* Settings > Security > Reset, and a wallet's own Delete */
#define MENU_RESET_MEMORY_LABEL LT("The device's memory")
#define MENU_RESET_MEMORY_ASK LT("Erase the memory?")
#define MENU_RESET_MEMORY_SAYS LT("Your settings and seed phrase will be deleted. Only your paper or a copy on a card brings it back.")
#define MENU_RESET_MEMORY_MORE LT("Your settings and every seed phrase will be deleted. Only your paper or copies on a card bring them back.")
#define MENU_RESET_MEMORY_BARE LT("Your settings will be deleted. No seed phrase is on the device.")
#define MENU_RESET_MEMORY_LINE LT("Your seed phrase goes too.")
#define MENU_RESET_MEMORY_BARE_LINE LT("All your settings go.")
#define MENU_RESET_CARD_LABEL LT("The SD card")
#define MENU_RESET_CARD_NONE LT("No SD card in")
#define MENU_RESET_CARD_ASK LT("Erase the SD card?")
#define MENU_RESET_CARD_SAYS LT("Everything on it will be deleted: recordings%s and every copy of a wallet.")
#define MENU_RESET_CARD_LINE LT("Everything on it goes.")
#define MENU_RESET_BOTH_ASK LT("Erase device memory and SD card?")
#define MENU_RESET_BOTH_SAYS LT("Your seed phrase will be deleted from both. Only your paper brings it back.")
#define MENU_RESET_BOTH_MORE LT("Your seed phrases will be deleted from both. Only your paper brings them back.")
#define MENU_RESET_BOTH_BARE LT("Everything on both will be deleted, even a seed phrase on the card.")
#define MENU_RESET_BOTH_LINE LT("Everything on both goes.")
#define MENU_RESET_SEED_ASK LT("Delete %s?")
#define MENU_RESET_SEED_SAYS LT("Its seed phrase will be deleted from the device. Only your paper or a copy on a card brings it back.")
#define MENU_RESET_SEED_LINE LT("Its seed phrase goes too.")
#define MENU_RESET_BUTTON LT("Reset")
#define MENU_RESET_HOLD LT("Hold for %d sec")
#define MENU_RESET_KEEP LT("Hold")
#define MENU_RESET_IN LT("Resetting in")
#define MENU_RESET_NOW LT("Resetting")
#define MENU_RESET_CANCEL LT("Press to cancel reset")
#define MENU_RESET_LOSE LT("You will need your original words, or you will not be able to restore your coins.")
#define MENU_RESET_LOSE_MORE LT("You will need the original words of every wallet, or you will not be able to restore your coins.")
#define MENU_RESET_LOSE_CARD LT("The backup on the card will be deleted too. Without another copy of your words, you will not be able to restore your coins.")
#define MENU_RESET_DONE LT("Erased")
#define MENU_RESET_RESTARTS LT("Restarting")
#define MENU_RESET_FAILED LT("Not erased")
#define MENU_RESET_FAILED_CARD LT("The SD card could not be erased. Check it is in properly and try again.")
#define MENU_RESET_FAILED_MEMORY LT("The device's memory could not be erased. Try again.")
#define MENU_RESET_CARD_DONE LT("The SD card is empty now.")
/* Settings > Security > PIN code, and the pages that ask for it */
#define MENU_PIN_ON LT("On")
#define MENU_PIN_OFF LT("Off")
#define MENU_PIN_WAIT LT("after it goes to sleep")
#define MENU_PIN_WAIT_DARK LT("after the screen goes dark")
#define MENU_PIN_ALWAYS LT("Signing always asks for it")
#define MENU_PIN_LONGER LT("Longer needs your PIN")
#define MENU_PIN_WHY LT("It keeps out whoever picks the device up. Someone with a computer can still get in.")
#define MENU_PIN_SET LT("Set a PIN")
#define MENU_PIN_NONE_KEPT LT("Save seed phrase to device memory is off, so none is kept here and there is nothing to lock.")
#define MENU_PIN_FIRST LT("Would you like to set up a PIN code?")
#define MENU_PIN_FIRST_NO LT("Not now")
#define MENU_PIN_YOURS LT("Your PIN")
#define MENU_PIN_INSTALLS LT("Your PIN installs %s")
#define MENU_PIN_LOCKED LT("Locked")
#define MENU_PIN_NEW LT("New PIN")
#define MENU_PIN_AGAIN LT("Confirm your PIN")
#define MENU_PIN_AGAIN_SAYS LT("Enter the same PIN again")
#define MENU_PIN_DIFFER LT("Not the same.\nNew PIN")
#define MENU_PIN_FORGOT LT("Forgot your PIN?")
#define MENU_PIN_OK "OK"
#define MENU_PIN_LEAST LT("Type at least %d digits")
#define MENU_PIN_SOME LT("%d of at least %d")
#define MENU_PIN_HAVE LT("%d digits.\nTap OK, or add more")
#define MENU_PIN_MOST_THERE LT("%d digits, that's the most")
#define MENU_PIN_HARDENS LT("Hardening your PIN")
#define MENU_PIN_CHECKS LT("Checking your PIN")
#define MENU_PIN_EASY LT("Easy to guess")
#define MENU_PIN_EASY_SAYS LT("This is one of the first that anyone tries.")
#define MENU_PIN_EASY_NO LT("Pick another")
#define MENU_PIN_EASY_YES LT("Use it")
#define MENU_PIN_DONE LT("Your PIN is on")
#define MENU_PIN_DONE_SAYS LT("If you forget it, you have to reset the device. Then only your backup can restore your coins.")
#define MENU_PIN_CHANGED LT("New PIN set")
#define MENU_PIN_CHANGED_SAYS LT("If you forget it, you have to reset the device. Then only your backup can restore your coins.")
#define MENU_PIN_FAILED LT("Not changed")
#define MENU_PIN_FAILED_SAYS LT("Jonemo could not write it down. Everything is as it was. Try again.")
#define MENU_PIN_WRONG LT("Not that one")
#define MENU_PIN_NEXT LT("Next try in %s")
#define MENU_PIN_LEFT LT("%d tries left")
#define MENU_PIN_LEFT_ONE LT("1 try left")
#define MENU_PIN_WRONG_LEFT LT("Not that one, %d left")
#define MENU_PIN_LAST LT("After that, the seed phrase kept here is erased.")
#define MENU_PIN_PLUGGED LT("Keep it plugged in")
#define MENU_PIN_SAME LT("Same one again")
#define MENU_PIN_FORGOT_LONG LT("Forgot PIN")
#define MENU_PIN_NO_ROOM LT("Not enough memory")
#define MENU_PIN_NO_ROOM_SAYS LT("Wait a moment and try again. If this stays, turn the device off and on.")
#define MENU_PIN_NO_ROOM_BUTTON LT("Try again")
#define MENU_PIN_FAULT LT("Not checked")
#define MENU_PIN_FAULT_SAYS LT("Jonemo could not write the try down, so it did not look. This did not count.")
#define MENU_PIN_GONE LT("Erased")
#define MENU_PIN_GONE_SAYS LT("That was the tenth wrong PIN. The seed phrase is gone from the device. Only your written words bring it back.")
#define MENU_PIN_UNREAD LT("The lock can't be read")
#define MENU_PIN_UNREAD_SAYS LT("Nothing was erased. Get the newest version, or reset the device in Settings, Security.")
#define MENU_PIN_TURN_OFF LT("Turn the PIN off?")
#define MENU_PIN_TURN_OFF_SAYS LT("The seed phrase then lies on the device unlocked, as before.")
#define MENU_PIN_TURN_OFF_BUTTON LT("Turn off")
#define MENU_PIN_TURNED_OFF LT("The PIN is off")
#define MENU_PIN_FORGET_TOO LT("This turns the PIN off too.")
#define MENU_COPY_SUB LT("10 wrong PINs erase the seed phrase from this device. Where would you like to keep a copy?")
#define MENU_COPY_SUB_OF LT("10 wrong PINs erase the wallets from this device. Where would you like to keep a copy of %s?")
#define MENU_COPY_ASKS LT("What is word %d?")
#define MENU_COPY_ASKS_TEXT LT("Fill in the blank:\n\"%s _____\"")
#define MENU_COPY_TEST LT("Check your copy")
#define MENU_COPY_SKIPS LT("Skip the check")
#define MENU_COPY_ACTS LT(" skip continue ok okay cancel ignore next back done yes no enter exit close open save send start stop delete remove erase reset confirm accept agree approve return select undo retry repeat update finish forget hold wait tap swipe press push pull go ")
#define MENU_COPY_TEST_SKIP LT("Skip the check?")
#define MENU_COPY_TEST_SKIP_SAYS LT("One mistake loses everything.")
#define MENU_COPY_TEXT LT("Your text")
#define MENU_COPY_TEXT_SAYS LT("Write it exactly like this")
#define MENU_COPY_WITH_PASS LT("Its passphrase has to be there too.")
#define MENU_COPY_WRONG LT("Not that word")
#define MENU_COPY_WRONG_SAYS LT("Compare your paper once more. Then there are three new questions.")
#define MENU_COPY_RIGHT LT("Your copy is good")
#define MENU_COPY_RIGHT_SAYS LT("It brings %s back if anything happens to the device.")
#define MENU_COPY_SKIP LT("Skip the copy?")
#define MENU_COPY_SKIP_SAYS LT("Lost device, lost coins.")
#define MENU_COPY_NONE LT("%s has no copy yet")
#define MENU_COPY_NONE_SHORT LT("No copy yet")
#define MENU_COPY_CARD_NONE LT("No SD card")
#define MENU_COPY_CARD_PUT LT("Put in an SD card")
#define MENU_COPY_CARD_NONE_SAYS LT("Put one in, and it goes on by itself.")
#define MENU_COPY_CARD_WAIT_IN LT("Waiting for an SD card")
#define MENU_COPY_CARD_WAIT_OTHER LT("Waiting for another card")
#define MENU_COPY_CARD_WAIT_OUT LT("Waiting for the card")
#define MENU_COPY_CARD_OTHER LT("This card is full")
#define MENU_COPY_CARD_OTHER_SAYS LT("It already holds %d wallets. Use another one.")
#define MENU_COPY_CARD_FAILED LT("Not written")
#define MENU_COPY_CARD_FAILED_SAYS LT("The copy on the SD card could not be read back. Try another card.")
#define MENU_COPY_CARD_OUT LT("Now take the card out")
#define MENU_COPY_CARD_OUT_SAYS LT("The words on it can be read by anyone. Keep it as safe as paper.")
#define MENU_CARD_ONE LT("1 wallet")
#define MENU_CARD_MANY LT("%d wallets")
#define MENU_CARD_OLDER LT("Older copy")
#define MENU_CARD_IS_OPEN LT("not locked")
#define MENU_CARD_IS_PIN LT("locked")
#define MENU_CARD_IS_PASSWORD LT("locked")
#define MENU_CARD_IS_BROKEN LT("can't be read")
#define MENU_CARD_SUB_OPEN LT("not locked")
#define MENU_CARD_SUB_PIN LT("locked with a PIN")
#define MENU_CARD_SUB_PASSWORD LT("locked with a password")
#define MENU_CARD_SUB_BROKEN LT("can't be read")
#define MENU_CARD_SAVED LT("saved %s")
#define MENU_CARD_IN_PASSWORD LT("Its password")
#define MENU_CARD_IN_PASSWORD_WRONG LT("Not that password")
#define MENU_CARD_IN_PIN LT("Its PIN")
#define MENU_CARD_IN_PIN_WRONG LT("Not that PIN")
#define MENU_CARD_IN_OPENING LT("Opening the copy")
#define MENU_CARD_IN_SAME LT("This copy is good")
#define MENU_CARD_IN_SAME_SAYS LT("It holds the wallet that is open now.")
#define MENU_CARD_IN_BROKEN LT("Can't open it")
#define MENU_CARD_IN_BROKEN_SAYS LT("This copy is damaged, or a newer Jonemo wrote it.")
#define MENU_CARD_IN_ERASE_ASK LT("Erase %s?")
#define MENU_CARD_IN_ERASE_SAYS LT("Only this copy goes.")
#define MENU_CARD_IN_ERASED_NOT LT("Not erased")
#define MENU_CARD_IN_ERASED_NOT_SAYS LT("The card may be locked. Look at the small switch on its side.")
#define MENU_LOCK_WHICH LT("Password or PIN?")
#define MENU_LOCK_PASSWORD LT("With a password")
#define MENU_LOCK_PASSWORD_SAYS LT("More secure if you lose the card. If you forget the password, only your paper helps.")
#define MENU_LOCK_PIN LT("With a PIN")
#define MENU_LOCK_PIN_SAYS LT("A computer can guess a PIN fast. A long password is safer. If you forget it, only your paper helps.")
#define MENU_LOCK_OPEN LT("Not locked")
#define MENU_LOCK_OPEN_SAYS LT("Whoever has this card has your coins. It works even if you forget your PIN.")
#define MENU_LOCK_DONT LT("Don't lock")
#define MENU_LOCK_LOCK LT("Lock it")
#define MENU_LOCK_TYPE LT("Password")
#define MENU_LOCK_LEAST LT("At least %d letters")
#define MENU_LOCK_AGAIN LT("The same once more")
#define MENU_LOCK_DIFFER LT("Not the same. Again")
#define MENU_LOCK_PIN_NEW LT("PIN for this card")
#define MENU_LOCK_PIN_AGAIN LT("The same PIN again")
#define MENU_LOCK_PIN_DIFFER LT("Not the same.\nPIN for this card")
#define MENU_LOCK_LOCKING LT("Locking the copy")
#define MENU_LOCK_DONE LT("It's on the card")
#define MENU_LOCK_DONE_PASSWORD LT("Write its password on paper too. Without it, this copy can't be opened.")
#define MENU_LOCK_DONE_PIN LT("Write its PIN on paper too. Without it, this copy can't be opened.")
#define MENU_LOCK_DONE_OPEN LT("Take the card out and keep it as safe as your paper.")
#define MENU_LOCK_THERE LT("It's there already")
#define MENU_LOCK_THERE_SAYS LT("This card has a copy of this wallet that isn't locked.")
#define MENU_LOCK_NOT_DONE LT("Not written")
#define MENU_LOCK_NOT_DONE_SAYS LT("The card could not be written. Check that it is in properly and try again.")
#define MENU_LOCK_IS_LOCKED LT("This copy is locked")
#define MENU_LOCK_IS_LOCKED_SAYS LT("If you forget its password, it can't bring your coins back.")
#define MENU_LOCK_PAPER LT("My paper")
#define MENU_LOCK_ADD_OPEN LT("Add one not locked")
#define MENU_LOCK_SUB LT("With a password, it's more secure, even if someone finds the card")
#define MENU_PIN_WAITS_N 5
static const struct { uint16_t s; const char *name; } MENU_PIN_WAITS[] = { { 0, "Immediately" }, { 30, "30 seconds" }, { 60, "1 minute" }, { 120, "2 minutes" }, { 300, "5 minutes" } };
#define MENU_ABOUT_VERSION LT("Version")
#define MENU_ABOUT_SIGNED LT("Signed")
#define MENU_ABOUT_RELEASED LT("Released")
#define MENU_ABOUT_WHY LT("Why is Jonemo safe?")
#define MENU_ABOUT_MEMORY LT("Memory")
#define MENU_ABOUT_STORAGE LT("Storage")
#define MENU_ABOUT_USED LT("used of")
#define MENU_ABOUT_CARD LT("SD card")
#define MENU_ABOUT_NONE LT("None")
#define MENU_ABOUT_STRANGE LT("Can't be read")
#define MENU_CODE_WIFI LT("Scan with your phone's camera\nand join. Then its page opens")
#define MENU_CODE_WIFI_BIG LT("Scan with your phone's camera\nto join Jonemo")
#define MENU_CODE_PAGE LT("Pick your Wi-Fi on the phone")
#define MENU_CODE_PAGE_LOW LT("No page there? Scan with the camera")
#define MENU_CODE_PAGE_BIG LT("Now scan this with the camera")
#define MENU_CODE_PAGE_BIG_LOW LT("or type 192.168.4.1")
#define MENU_CODE_AGAIN LT("Scan with the camera to try again")
#define MENU_CODE_WIFI_AGAIN LT("Try again there, or scan with the camera")
#define MENU_CODE_IN_APP LT("That is the device's Wi-Fi. Scan it with your phone's camera.")
#define MENU_CODE_WATCH LT("In the other Jonemo\ntap I have a seed phrase")
#define MENU_CODE_WATCH_LOW LT("then Scan watch key")
#define MENU_CODE_SIGNED LT("In Jonemo on the other device\nselect Scan signed transaction")
#define MENU_CODE_SIGNED_LOW LT("Then tap Send it")
#define MENU_CODE_LISTEN LT("Scan its lock, then play")
#define MENU_CODE_LISTEN_SEED LT("Your phone plays the sound:\nscan it, no need to speak")
#define MENU_CODE_LISTEN_SEED_WEB LT("Scan this with the other phone.\nThen it plays the sound.")
#define MENU_CODE_SOUND_TEST LT("Scan its key, then play")
#define MENU_CHECK_OPEN LT("It came unlocked: others may have heard it")
#define MENU_CHECK_BIG_FEE LT("The fee is over a tenth of the amount")
#define MENU_CHECK_ALL_BACK LT("All of it comes back to you")
#define MENU_CHECK_UNKNOWN LT("It also pays an address I can't read")
#define MENU_WIPE_FORGET_MORE LT("This deletes every seed phrase kept on the device. They work until it restarts or is unplugged. After that, your paper is the only copy.")
#define MENU_WIPE_REC LT(" (%d of them)")
#define MENU_WIPE_REC_ONE LT(" (1)")
#define MENU_MANY_WALLET LT("Wallet")
#define MENU_MANY_ADDED LT("is open")
#define MENU_MANY_OPEN LT("Open")
#define MENU_MANY_DELETE LT("Delete %s?")
#define MENU_MANY_WIPED LT("Deleted")
#define MENU_MANY_NOW LT("%s is open now.")
#define MENU_MANY_NAME LT("Name")
#define MENU_MANY_SUB LT("The one you have stays open too")
static const uint8_t MENU_MANY_LOOKS[] = { 1, 4, 3, 0, 7, 5 };
#define MENU_SWAP_SAMPLES LT("Sample coins only. Nothing real moves.")
#define MENU_SWAP_NEW_WHEEL LT("New tray")
#define MENU_SWAP_ADD_PEOPLE LT("Add people")
#define MENU_SWAP_PEOPLE LT("People")
#define MENU_SWAP_REMOVE LT("Drop to remove")
#define MENU_SWAP_SPIN LT("Spin")
#define MENU_SWAP_SPIN_NOTE LT("samples")
#define MENU_SWAP_TAP LT("Tap to add")
#define MENU_SWAP_ALL_ON LT("Everyone is on the tray")
#define MENU_SWAP_SLOTS LT("slots")
#define MENU_SWAP_CLICK LT("click")
#define MENU_SWAP_CLICKS LT("clicks")
#define MENU_SWAP_ANY LT("Any")
#define MENU_SWAP_ANY_NOTE LT("clicks")
#define MENU_SWAP_ASK_SLOTS LT("How many slots?")
#define MENU_SWAP_ASK_CLICKS LT("Spin moves it by")
#define MENU_SWAP_PUSH LT("Or swipe the tray yourself")
#define MENU_SWAP_CHANCE LT("It lands where it lands")
#define MENU_SWAP_PUT_IN LT("Put in")
#define MENU_SWAP_EMPTY LT("Nobody here yet")
#define MENU_SWAP_ALONE LT("Gets all that lands here")
#define MENU_SWAP_SPLIT LT("split what lands here")
#define MENU_SWAP_NONE LT("None")
#define MENU_SWAP_EACH LT("each")
#define MENU_SWAP_PERSON LT("person")
#define MENU_SWAP_COIN LT("Coin")
#define MENU_SWAP_AMOUNT LT("Amount")
#define MENU_SWAP_ASK LT("Spin?")
#define MENU_SWAP_ANY_CLICKS LT("any number")
#define MENU_SWAP_YES LT("Yes")
#define MENU_SWAP_NO LT("Not yet")
#define MENU_SWAP_DONE LT("Done")
#define MENU_SWAP_DELETE_TRAY LT("Drop to delete")
#define MENU_SWAP_FULL LT("Six is the most")
#define MENU_SWAP_HELP_1 LT("Drag people to any slot. Two in one slot split what lands there")
#define MENU_SWAP_HELP_2 LT("Tap a slot to choose its coin")
#define MENU_SWAP_HELP_3 LT("Swipe up or down for more slots or clicks")
#define MENU_SWAP_HELP_4 LT("Swipe it around, or press Spin. It asks first")
/* the voice recorder: its words, and the colors of its recordings, by their place in the shared order */
static const uint8_t MENU_REC_TINTS[8] = { 5, 3, 4, 0, 8, 7, 6, 1 };
#define MENU_REC_RECORDING LT("Recording")
#define MENU_REC_STOP LT("Stop")
#define MENU_REC_SAVED LT("Saved")
#define MENU_REC_LIST LT("Recordings")
#define MENU_REC_OLDER LT("Older")
#define MENU_REC_TODAY LT("Today")
#define MENU_REC_PLAY LT("Play")
#define MENU_REC_PAUSE LT("Pause")
#define MENU_REC_DELETE LT("Delete")
#define MENU_REC_ASK LT("Set the time?")
#define MENU_REC_NOT_NOW LT("Not now")
#define MENU_REC_SET_TIME LT("Set time")
#define MENU_REC_SET LT("Set")
#define MENU_REC_IT_IS LT("It's")
#define MENU_REC_SURE LT("Delete this?")
#define MENU_REC_GONE LT("You can't get it back")
#define MENU_REC_PLAYS LT("Plays in the headphones")
#define MENU_REC_UNSURE LT("The time may be off")
#define MENU_REC_FULL LT("The SD card is full")
#define MENU_REC_CUT LT("A piece is missing")
#define MENU_REC_LONG LT("It stopped at 12 hours")
#define MENU_REC_NEARLY LT("SD card nearly full")
#define MENU_REC_NO_CARD LT("No SD card")
#define MENU_REC_NO_CARD_SAY LT("Put one in, then press Record.")
#define MENU_REC_STRANGE LT("Can't read the SD card")
#define MENU_REC_STRANGE_SAY LT("It has to be FAT32. A computer can format it.")
#define MENU_REC_NO_ROOM LT("The SD card is full")
#define MENU_REC_NO_ROOM_SAY LT("Delete some recordings, or put another card in.")
#define MENU_REC_OUT LT("The SD card is out")
#define MENU_REC_OUT_SAY LT("What was recorded before that is on it.")
#define MENU_REC_NO_MIC LT("No microphone")
#define MENU_REC_NO_MIC_SAY LT("The microphone did not start. Try again.")
#define MENU_REC_NOT_MADE LT("It can't record")
#define MENU_REC_NOT_MADE_SAY LT("The SD card takes no new file.")
#define MENU_REC_EMPTY LT("Nothing here yet")
#define MENU_REC_EMPTY_SAY LT("Press Record to make one.")
#define MENU_REC_NOT_DELETED LT("Not deleted")
#define MENU_REC_NOT_DELETED_SAY LT("The SD card may be locked. Try again.")
#define MENU_UPD_HAVE LT("You have")
#define MENU_UPD_CAN_GET LT("You can get")
#define MENU_UPD_NEWEST LT("The latest version as of\nthe last check")
#define MENU_UPD_PUT_OFF LT("Put off until")
#define MENU_UPD_OFFER LT("New update")
#define MENU_UPD_VERSION LT("Version")
#define MENU_UPD_LOADING LT("Downloading")
#define MENU_UPD_CHECKS LT("Checking downloaded signature")
#define MENU_UPD_VALID LT("Signature valid")
#define MENU_UPD_WRITES LT("Writing")
#define MENU_UPD_BOTH LT("Downloading and writing")
#define MENU_UPD_COPY LT("Checking written signature")
#define MENU_UPD_SWAPS LT("Switching")
#define MENU_UPD_SWAPPED LT("Switched")
#define MENU_UPD_LOADED LT("Downloaded")
#define MENU_UPD_INSTALLS LT("Switching to v%s in")
#define MENU_UPD_TRIES LT("Trying again")
#define MENU_UPD_RESTARTS LT("Restarting")
#define MENU_UPD_OF LT("of")
#define MENU_UPD_MB "MB"
#define MENU_UPD_SPEED_KB LT("@ %d KB/s")
#define MENU_UPD_SPEED_B LT("@ %d B/s")
#define MENU_UPD_TIME_LEFT LT("about %s remaining")
#define MENU_UPD_MINUTE LT("minute")
#define MENU_UPD_MINUTES LT("minutes")
#define MENU_UPD_SECONDS LT("seconds")
#define MENU_UPD_SOON LT("%s is almost ready")
#define MENU_UPD_AGAIN LT("Jonemo looks again by himself in a minute")
#define MENU_UPD_SWIPE LT("Swipe up\nto cancel")
#define MENU_UPD_RELEASED LT("Released")
#define MENU_UPD_PLUGGED LT("Keep it plugged in")
#define MENU_UPD_STOP LT("Cancel the update?")
#define MENU_UPD_STOP_OFFER LT("Update later?")
#define MENU_UPD_KEEP LT("Keep updating")
#define MENU_UPD_NOW LT("Update now")
#define MENU_UPD_CANCEL LT("Cancel update")
#define MENU_UPD_LATER LT("Later")
#define MENU_UPD_SKIP LT("Skip this version")
#define MENU_UPD_INSTALL LT("Update")
#define MENU_UPD_CLOSES LT("It closes your open wallet")
#define MENU_UPD_ITSELF LT("Auto update")
#define MENU_LINE_NEXT LT("Tap for another story")
#define MENU_SING_HOW LT("Hum high to rise, low to sink")
#define MENU_POD_MENU LT("MENU")
#define MENU_POD_HOW LT("Tap to choose")
#define MENU_POD_ONLY LT("%s is just a menu here")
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
#define MENU_CLOCK_GMT "GMT"
#define MENU_CLOCK_SUMMER LT("Summer time")
#define MENU_CLOCK_FULL LT("24-hour")
#define MENU_CLOCK_AUTO LT("Set Automatically")
#define MENU_CLOCK_DATE LT("Date")
static const char *const MENU_TIMING_WORDS[3] = { "Dim screen\nafter", "Turn off\nscreen after", "Turn off\nQR after" };
