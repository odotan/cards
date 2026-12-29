/* guide_data.h - made by docs/guide/build/guide_data.mjs from the app's shared/guide.js. Do not edit by hand. */
/* SHA-256 of shared/guide.js: c4101d01414402c5608075757c6cfd90307d58fdd690d740e003cac311e6dbaa */
#pragma once
#include <stdbool.h>
#include <stdint.h>
enum { GD_LOOK_YOU, GD_LOOK_CIRCLES, GD_LOOK_CIRCLE, GD_LOOK_PAGE, GD_LOOK_ACT, GD_LOOK_BACK };
enum { GD_MOOD_NONE, GD_MOOD_CARE, GD_MOOD_GLAD, GD_MOOD_HUH };
/* what he can say: a screen's own line, one for something that happens, and one for each circle he names */
enum { GD_HOME, GD_GO_ON, GD_CREATE, GD_ON_PUCK, GD_ON_PHONE, GD_HAVE, GD_ANY, GD_TYPE, GD_STORY, GD_COUNT, GD_SPIN, GD_WORDS, GD_NUMBER, GD_COUNT_PAPER, GD_LETTERS, GD_PLAY_SEED, GD_READY, GD_LISTEN, GD_CHECK, GD_SIGNED, GD_SENT_ASK, GD_WATCH_KEY, GD_ADDRESSES, GD_ADDRESS, GD_WIPE, GD_SAVER, GD_SOUND_TEST, GD_MIC_SETUP, GD_RESET, GD_BACK, GD_SWIPE, GD_PAD, GD_EV_QUIET, GD_EV_MISSED, GD_EV_OTHER_KEY, GD_EV_NOT_PAYMENT, GD_EV_NOT_SEED, GD_EV_NO_MIC, GD_EV_WRONG_WORDS, GD_EV_WORDS_OK, GD_EV_NO_CARD, GD_EV_LET_GO, GD_TIP_HOME_CREATE, GD_TIP_HOME_HAVE, GD_TIP_HOME_SETTINGS, GD_TIP_HOME_KEPT_SIGN, GD_TIP_HOME_KEPT_ADDRESSES, GD_TIP_HOME_KEPT_WATCH_KEY, GD_TIP_HOME_KEPT_SETTINGS, GD_TIP_HOME_KEPT_WIPE, GD_TIP_CREATE_ON_PUCK, GD_TIP_CREATE_ON_PHONE, GD_TIP_ON_PUCK_ANY, GD_TIP_ON_PUCK_SPIN, GD_TIP_ON_PUCK_MNEM, GD_TIP_ON_PHONE_SOUND, GD_TIP_ON_PHONE_TYPE, GD_TIP_HAVE_TYPE_TEXT, GD_TIP_HAVE_TYPE_WORDS, GD_TIP_HAVE_SOUND, GD_LINES };
#define GD_IS_EVENT(l) ((l) >= GD_EV_QUIET && (l) <= GD_EV_LET_GO)
/* the circles he can name */
enum { GD_C_CREATE, GD_C_HAVE, GD_C_SETTINGS, GD_C_SIGN, GD_C_ADDRESSES, GD_C_WATCH_KEY, GD_C_WIPE, GD_C_ON_PUCK, GD_C_ON_PHONE, GD_C_ANY, GD_C_SPIN, GD_C_MNEM, GD_C_SOUND, GD_C_TYPE, GD_C_TYPE_TEXT, GD_C_TYPE_WORDS, GD_CIRCLES };
static const char *const GD_CIRCLE_ID[GD_CIRCLES] = { "create", "have", "settings", "sign", "addresses", "watch_key", "wipe", "on_puck", "on_phone", "any", "spin", "mnem", "sound", "type", "type_text", "type_words" };   /* their ids in shared/menu.js */
/* the screens where he speaks: the function in ui.c that makes each, its line, and whose circles he goes on to name */
enum { GD_S_SCREEN_HOME, GD_S_SCREEN_HOME_A_SEED_IS_KEPT, GD_S_SCREEN_CREATE, GD_S_SCREEN_CREATE_PUCK, GD_S_SCREEN_CREATE_PHONE, GD_S_SCREEN_HAVE, GD_S_SCREEN_ANY_TEXT, GD_S_SCREEN_FREE_TEXT, GD_S_SCREEN_STORY, GD_S_SCREEN_NEW, GD_S_SCREEN_SPIN, GD_S_SCREEN_WORDS, GD_S_SCREEN_WORDS_ITS_NUMBER, GD_S_SCREEN_TYPE_COUNT, GD_S_SCREEN_TYPE, GD_S_SCREEN_LISTEN_A_SEED, GD_S_FLOW_READY, GD_S_SCREEN_LISTEN_A_PAYMENT, GD_S_SCREEN_CHECK, GD_S_SCREEN_QR_SIGNED, GD_S_SENT_, GD_S_WATCH_KEY, GD_S_SCREEN_ADDRESSES, GD_S_SCREEN_ADDRESS, GD_S_SCREEN_WIPE, GD_S_SCREEN_SET_SAVER, GD_S_SCREEN_SOUND_TEST, GD_S_SCREEN_MIC_SETUP, GD_S_FACTORY_RESET, GD_SCREENS };
static const struct { uint8_t line; int8_t tips; } GD_SCREEN[GD_SCREENS] = {
    /* screen_home */ { GD_HOME, 0 },
    /* screen_home, a seed is kept */ { GD_GO_ON, 1 },
    /* screen_create */ { GD_CREATE, 2 },
    /* screen_create_puck */ { GD_ON_PUCK, 3 },
    /* screen_create_phone */ { GD_ON_PHONE, 4 },
    /* screen_have */ { GD_HAVE, 5 },
    /* screen_any_text */ { GD_ANY, -1 },
    /* screen_free_text */ { GD_TYPE, -1 },
    /* screen_story */ { GD_STORY, -1 },
    /* screen_new */ { GD_COUNT, -1 },
    /* screen_spin */ { GD_SPIN, -1 },
    /* screen_words */ { GD_WORDS, -1 },
    /* screen_words, its number */ { GD_NUMBER, -1 },
    /* screen_type_count */ { GD_COUNT_PAPER, -1 },
    /* screen_type */ { GD_LETTERS, -1 },
    /* screen_listen, a seed */ { GD_PLAY_SEED, -1 },
    /* flow_ready */ { GD_READY, -1 },
    /* screen_listen, a payment */ { GD_LISTEN, -1 },
    /* screen_check */ { GD_CHECK, -1 },
    /* screen_qr, signed */ { GD_SIGNED, -1 },
    /* Sent? */ { GD_SENT_ASK, -1 },
    /* watch_key */ { GD_WATCH_KEY, -1 },
    /* screen_addresses */ { GD_ADDRESSES, -1 },
    /* screen_address */ { GD_ADDRESS, -1 },
    /* screen_wipe */ { GD_WIPE, -1 },
    /* screen_set_saver */ { GD_SAVER, -1 },
    /* screen_sound_test */ { GD_SOUND_TEST, -1 },
    /* screen_mic_setup */ { GD_MIC_SETUP, -1 },
    /* Factory reset */ { GD_RESET, -1 },
};
static const struct { uint8_t first, n; } GD_TIPS[6] = { { GD_TIP_HOME_CREATE, 3 }, { GD_TIP_HOME_KEPT_SIGN, 5 }, { GD_TIP_CREATE_ON_PUCK, 2 }, { GD_TIP_ON_PUCK_ANY, 3 }, { GD_TIP_ON_PHONE_SOUND, 2 }, { GD_TIP_HAVE_TYPE_TEXT, 3 } };
static const struct { const char *text; uint8_t line; uint16_t at; } GD_WORD[] = {
    { "Hey", 0, 0 }, { "there,", 0, 230 }, { "tap", 0, 610 }, { "a", 1, 840 }, { "circle", 1, 1070 }, { "to", 1, 1450 }, { "start.", 1, 1680 }, { "Pick", 0, 0 }, { "any", 0, 200 }, { "circle", 0, 610 }, { "to", 1, 990 }, { "go", 1, 1220 }, { "on.", 1, 1450 }, { "Pick", 0, 0 }, { "where", 0, 200 }, { "to", 0, 430 }, { "make", 1, 660 }, { "your", 1, 890 }, { "words.", 1, 1120 }, { "Pick", 0, 0 }, { "a", 0, 200 }, { "way,", 0, 430 }, { "then", 0, 810 }, { "write", 1, 1040 }, { "it", 1, 1240 }, { "on", 1, 1440 }, { "paper.", 1, 1670 }, { "Scan", 0, 0 }, { "the", 0, 230 }, { "code", 0, 460 }, { "to", 0, 690 }, { "make", 0, 920 }, { "it", 0, 1150 }, { "there,", 1, 1350 }, { "then", 1, 1730 }, { "bring", 1, 1960 }, { "it", 1, 2160 }, { "here.", 1, 2360 }, { "Take", 0, 0 }, { "your", 0, 230 }, { "paper", 0, 460 }, { "and", 1, 870 }, { "pick", 1, 1100 }, { "a", 1, 1300 }, { "way.", 1, 1530 }, { "Make", 0, 0 }, { "a", 0, 230 }, { "story,", 0, 460 }, { "or", 0, 1020 }, { "type", 0, 1250 }, { "your", 1, 1480 }, { "own", 1, 1710 }, { "text.", 1, 1940 }, { "Type", 0, 0 }, { "your", 0, 230 }, { "text,", 0, 460 }, { "then", 0, 840 }, { "write", 1, 1070 }, { "it", 1, 1270 }, { "on", 1, 1470 }, { "paper.", 1, 1700 }, { "Write", 0, 0 }, { "this", 0, 200 }, { "story", 0, 400 }, { "on", 1, 810 }, { "paper.", 1, 1040 }, { "Pick", 0, 0 }, { "how", 0, 200 }, { "many", 0, 430 }, { "words", 0, 840 }, { "you", 1, 1070 }, { "want.", 1, 1300 }, { "Swipe", 0, 0 }, { "round", 0, 200 }, { "to", 0, 430 }, { "spin", 0, 660 }, { "it.", 0, 860 }, { "Every", 1, 1210 }, { "stop", 1, 1800 }, { "counts.", 1, 2030 }, { "Write", 0, 0 }, { "these", 0, 200 }, { "words", 0, 430 }, { "on", 1, 660 }, { "paper,", 1, 890 }, { "in", 1, 1450 }, { "order.", 1, 1650 }, { "Write", 0, 0 }, { "this", 0, 200 }, { "number", 0, 400 }, { "by", 1, 780 }, { "your", 1, 1010 }, { "words.", 1, 1240 }, { "Count", 0, 0 }, { "the", 0, 230 }, { "words", 0, 460 }, { "on", 1, 690 }, { "your", 1, 920 }, { "paper.", 1, 1150 }, { "Type", 0, 0 }, { "the", 0, 230 }, { "first", 0, 460 }, { "letters,", 0, 660 }, { "then", 1, 1220 }, { "tap", 1, 1450 }, { "your", 1, 1680 }, { "word.", 1, 1910 }, { "Scan", 0, 0 }, { "the", 0, 230 }, { "code,", 0, 460 }, { "then", 0, 840 }, { "press", 1, 1070 }, { "Play", 1, 1300 }, { "over", 1, 1530 }, { "there.", 1, 1940 }, { "Create", 0, 0 }, { "the", 0, 230 }, { "transaction", 0, 460 }, { "on", 0, 1020 }, { "your", 1, 1250 }, { "phone,", 1, 1480 }, { "then", 1, 1860 }, { "Listen.", 1, 2090 }, { "Scan", 0, 0 }, { "the", 0, 230 }, { "next", 0, 460 }, { "code", 0, 690 }, { "in", 1, 920 }, { "Jonemo", 1, 1120 }, { "on", 1, 1710 }, { "your", 1, 1940 }, { "phone.", 1, 2170 }, { "Check", 0, 0 }, { "every", 0, 230 }, { "letter,", 0, 820 }, { "then", 1, 1380 }, { "hold", 1, 1610 }, { "to", 1, 1840 }, { "sign.", 1, 2070 }, { "Signed.", 0, 0 }, { "Scan", 0, 350 }, { "the", 0, 580 }, { "code", 0, 810 }, { "in", 1, 1040 }, { "Jonemo", 1, 1240 }, { "on", 1, 1830 }, { "your", 1, 2060 }, { "phone.", 1, 2290 }, { "Has", 0, 0 }, { "the", 0, 230 }, { "app", 0, 460 }, { "sent", 0, 690 }, { "it?", 0, 920 }, { "Then", 1, 1120 }, { "pick", 1, 1350 }, { "what's", 1, 1550 }, { "next.", 1, 1780 }, { "Not", 0, 0 }, { "with", 0, 230 }, { "the", 0, 430 }, { "camera:", 0, 660 }, { "scan", 1, 1250 }, { "it", 1, 1480 }, { "in", 1, 1680 }, { "Jonemo.", 1, 1880 }, { "Pick", 0, 0 }, { "a", 0, 200 }, { "coin", 0, 430 }, { "to", 0, 660 }, { "see", 0, 890 }, { "its", 1, 1120 }, { "address.", 1, 1320 }, { "Show", 0, 0 }, { "this", 0, 230 }, { "code", 0, 430 }, { "to", 1, 660 }, { "get", 1, 890 }, { "paid.", 1, 1120 }, { "Have", 0, 0 }, { "your", 0, 230 }, { "paper", 0, 460 }, { "ready", 0, 870 }, { "before", 1, 1280 }, { "you", 1, 1690 }, { "wipe", 1, 1920 }, { "it.", 1, 2120 }, { "Slide", 0, 0 }, { "the", 0, 200 }, { "numbers", 0, 430 }, { "to", 1, 810 }, { "set", 1, 1040 }, { "the", 1, 1270 }, { "times.", 1, 1500 }, { "Open", 0, 0 }, { "the", 0, 410 }, { "Sound", 0, 640 }, { "test", 0, 870 }, { "on", 1, 1100 }, { "your", 1, 1330 }, { "phone", 1, 1560 }, { "too.", 1, 1790 }, { "Talk,", 0, 0 }, { "and", 0, 380 }, { "keep", 0, 610 }, { "the", 0, 840 }, { "one", 0, 1070 }, { "that", 1, 1300 }, { "shows", 1, 1530 }, { "your", 1, 1760 }, { "voice.", 1, 1990 }, { "This", 0, 0 }, { "deletes", 0, 200 }, { "things.", 0, 610 }, { "Have", 1, 960 }, { "your", 1, 1190 }, { "paper", 1, 1420 }, { "ready.", 1, 1830 }, { "Tap", 0, 0 }, { "my", 0, 230 }, { "smile", 0, 460 }, { "to", 1, 840 }, { "go", 1, 1070 }, { "back.", 1, 1300 }, { "You", 0, 0 }, { "can", 0, 230 }, { "always", 0, 460 }, { "swipe", 0, 870 }, { "up", 0, 1070 }, { "from", 1, 1270 }, { "below", 1, 1500 }, { "to", 1, 1910 }, { "go", 1, 2140 }, { "back.", 1, 2370 }, { "Swipe", 0, 0 }, { "down", 0, 200 }, { "here", 0, 430 }, { "to", 1, 660 }, { "move", 1, 890 }, { "around.", 1, 1120 }, { "I", 0, 0 }, { "can't", 0, 200 }, { "hear", 0, 430 }, { "your", 0, 660 }, { "phone.", 0, 890 }, { "Turn", 1, 1270 }, { "up", 1, 1470 }, { "its", 1, 1670 }, { "sound.", 1, 1870 }, { "I", 0, 0 }, { "missed", 0, 200 }, { "a", 0, 400 }, { "part.", 0, 630 }, { "Play", 1, 1010 }, { "it", 1, 1240 }, { "once", 1, 1440 }, { "more.", 1, 1670 }, { "That", 0, 0 }, { "was", 0, 230 }, { "for", 0, 460 }, { "another", 0, 690 }, { "code.", 1, 1280 }, { "Scan", 1, 1660 }, { "it", 1, 1890 }, { "again.", 1, 2090 }, { "Not", 0, 0 }, { "a", 0, 230 }, { "transaction.", 0, 460 }, { "Try", 1, 1170 }, { "it", 1, 1400 }, { "once", 1, 1600 }, { "more.", 1, 1830 }, { "Those", 0, 0 }, { "aren't", 0, 230 }, { "seed", 0, 640 }, { "words.", 0, 870 }, { "Try", 1, 1250 }, { "it", 1, 1480 }, { "once", 1, 1680 }, { "more.", 1, 1910 }, { "My", 0, 0 }, { "microphone", 0, 230 }, { "is", 0, 790 }, { "off.", 0, 990 }, { "Set", 1, 1370 }, { "it", 1, 1600 }, { "up", 1, 1800 }, { "again.", 1, 2000 }, { "Something", 0, 0 }, { "doesn't", 0, 560 }, { "match.", 0, 790 }, { "Look", 1, 1170 }, { "at", 1, 1400 }, { "your", 1, 1630 }, { "paper.", 1, 1860 }, { "All", 0, 0 }, { "the", 0, 230 }, { "words", 0, 460 }, { "fit.", 0, 690 }, { "Well", 1, 1040 }, { "done.", 1, 1270 }, { "Put", 0, 0 }, { "an", 0, 200 }, { "SD", 0, 430 }, { "card", 0, 660 }, { "in,", 0, 890 }, { "then", 1, 1240 }, { "try", 1, 1470 }, { "again.", 1, 1700 }, { "Hold", 0, 0 }, { "it", 0, 230 }, { "a", 0, 430 }, { "bit", 0, 660 }, { "longer", 0, 860 }, { "to", 1, 1270 }, { "sign.", 1, 1500 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "create", 0, 690 }, { "a", 1, 920 }, { "wallet.", 1, 1150 }, { "Or", 0, 0 }, { "tap", 0, 230 }, { "here", 0, 460 }, { "if", 0, 690 }, { "you", 0, 890 }, { "already", 1, 1120 }, { "have", 1, 1710 }, { "a", 1, 1940 }, { "wallet.", 1, 2170 }, { "Tap", 0, 0 }, { "my", 0, 230 }, { "smile", 0, 460 }, { "or", 0, 840 }, { "swipe", 0, 1070 }, { "up", 0, 1270 }, { "for", 1, 1470 }, { "settings.", 1, 1700 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "sign", 0, 690 }, { "a", 1, 890 }, { "transaction.", 1, 1120 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "for", 0, 460 }, { "addresses,", 0, 690 }, { "to", 1, 1250 }, { "receive", 1, 1480 }, { "coins.", 1, 1890 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "for", 0, 460 }, { "a", 0, 690 }, { "watch", 0, 920 }, { "key,", 0, 1150 }, { "to", 1, 1530 }, { "link", 1, 1760 }, { "your", 1, 1960 }, { "phone.", 1, 2190 }, { "Tap", 0, 0 }, { "my", 0, 230 }, { "smile", 0, 460 }, { "or", 0, 840 }, { "swipe", 0, 1070 }, { "up", 0, 1270 }, { "for", 1, 1470 }, { "settings.", 1, 1700 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "wipe", 0, 690 }, { "Jonemo", 0, 890 }, { "and", 1, 1480 }, { "clear", 1, 1710 }, { "your", 1, 1940 }, { "words.", 1, 2170 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "make", 0, 690 }, { "them", 1, 920 }, { "on", 1, 1150 }, { "Jonemo.", 1, 1380 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "make", 0, 690 }, { "them", 1, 920 }, { "on", 1, 1150 }, { "your", 1, 1380 }, { "phone.", 1, 1610 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "for", 0, 460 }, { "a", 0, 690 }, { "story,", 0, 920 }, { "or", 1, 1480 }, { "a", 1, 1710 }, { "text", 1, 1940 }, { "of", 1, 2170 }, { "your", 1, 2400 }, { "own.", 1, 2630 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "spin", 0, 690 }, { "a", 0, 890 }, { "seed,", 0, 1120 }, { "by", 1, 1500 }, { "swiping.", 1, 1730 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "for", 0, 460 }, { "a", 0, 690 }, { "mnemonic", 0, 920 }, { "phrase,", 1, 1480 }, { "a", 1, 1860 }, { "list", 1, 2090 }, { "of", 1, 2290 }, { "words.", 1, 2520 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "take", 0, 690 }, { "in", 0, 920 }, { "a", 1, 1120 }, { "seed", 1, 1350 }, { "by", 1, 1580 }, { "sound.", 1, 1810 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "type", 0, 690 }, { "the", 1, 920 }, { "words.", 1, 1150 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "type", 0, 690 }, { "text,", 0, 920 }, { "if", 1, 1300 }, { "you", 1, 1500 }, { "have", 1, 1730 }, { "a", 1, 1960 }, { "story.", 1, 2190 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "type", 0, 690 }, { "words,", 0, 920 }, { "if", 1, 1300 }, { "they're", 1, 1500 }, { "on", 1, 1730 }, { "your", 1, 1960 }, { "paper.", 1, 2190 }, { "Tap", 0, 0 }, { "here", 0, 230 }, { "to", 0, 460 }, { "take", 0, 690 }, { "in", 0, 920 }, { "a", 1, 1120 }, { "seed", 1, 1350 }, { "by", 1, 1580 }, { "sound.", 1, 1810 }
};
/* a syllable: when, how long, ms; how far his mouth opens, hundredths of his eye */
static const struct { uint16_t at, len; uint8_t open; } GD_SYL[] = {
    { 0, 180, 36 }, { 230, 180, 36 }, { 610, 180, 52 }, { 840, 180, 52 }, { 1070, 150, 22 }, { 1220, 180, 36 }, { 1450, 180, 50 }, { 1680, 180, 52 }, { 0, 150, 22 }, { 200, 180, 52 }, { 380, 180, 22 }, { 610, 150, 22 }, { 760, 180, 36 }, { 990, 180, 50 }, { 1220, 180, 50 }, { 1450, 180, 50 }, { 0, 150, 22 }, { 200, 180, 36 }, { 430, 180, 50 }, { 660, 180, 52 }, { 890, 180, 22 }, { 1120, 180, 50 }, { 0, 150, 22 }, { 200, 180, 52 }, { 430, 180, 52 }, { 810, 180, 36 }, { 1040, 150, 22 }, { 1240, 150, 22 }, { 1440, 180, 50 }, { 1670, 180, 52 }, { 1850, 180, 36 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 50 }, { 920, 180, 52 }, { 1150, 150, 22 }, { 1350, 180, 36 }, { 1730, 180, 36 }, { 1960, 150, 22 }, { 2160, 150, 22 }, { 2360, 180, 36 }, { 0, 180, 52 }, { 230, 180, 22 }, { 460, 180, 52 }, { 640, 180, 36 }, { 870, 180, 52 }, { 1100, 150, 22 }, { 1300, 180, 52 }, { 1530, 180, 52 }, { 0, 180, 52 }, { 230, 180, 52 }, { 460, 180, 50 }, { 640, 180, 22 }, { 1020, 180, 50 }, { 1250, 180, 22 }, { 1480, 180, 22 }, { 1710, 180, 50 }, { 1940, 180, 36 }, { 0, 180, 22 }, { 230, 180, 22 }, { 460, 180, 36 }, { 840, 180, 36 }, { 1070, 150, 22 }, { 1270, 150, 22 }, { 1470, 180, 50 }, { 1700, 180, 52 }, { 1880, 180, 36 }, { 0, 150, 22 }, { 200, 150, 22 }, { 400, 180, 50 }, { 580, 180, 22 }, { 810, 180, 50 }, { 1040, 180, 52 }, { 1220, 180, 36 }, { 0, 150, 22 }, { 200, 180, 50 }, { 430, 180, 52 }, { 610, 180, 22 }, { 840, 180, 50 }, { 1070, 180, 22 }, { 1300, 180, 52 }, { 0, 150, 22 }, { 200, 180, 50 }, { 430, 180, 50 }, { 660, 150, 22 }, { 860, 150, 22 }, { 1210, 180, 36 }, { 1390, 180, 36 }, { 1570, 180, 22 }, { 1800, 180, 50 }, { 2030, 180, 50 }, { 0, 150, 22 }, { 200, 180, 36 }, { 430, 180, 50 }, { 660, 180, 50 }, { 890, 180, 52 }, { 1070, 180, 36 }, { 1450, 150, 22 }, { 1650, 180, 50 }, { 1830, 180, 36 }, { 0, 150, 22 }, { 200, 150, 22 }, { 400, 150, 30 }, { 550, 180, 36 }, { 780, 180, 22 }, { 1010, 180, 22 }, { 1240, 180, 50 }, { 0, 180, 50 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 50 }, { 920, 180, 22 }, { 1150, 180, 52 }, { 1330, 180, 36 }, { 0, 180, 22 }, { 230, 180, 36 }, { 460, 150, 22 }, { 660, 180, 36 }, { 840, 180, 36 }, { 1220, 180, 36 }, { 1450, 180, 52 }, { 1680, 180, 22 }, { 1910, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 840, 180, 36 }, { 1070, 180, 36 }, { 1300, 180, 52 }, { 1530, 180, 50 }, { 1710, 180, 36 }, { 1940, 180, 36 }, { 0, 180, 36 }, { 230, 180, 36 }, { 460, 180, 52 }, { 640, 180, 52 }, { 820, 150, 22 }, { 1020, 180, 50 }, { 1250, 180, 22 }, { 1480, 180, 50 }, { 1860, 180, 36 }, { 2090, 150, 22 }, { 2240, 180, 36 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 36 }, { 690, 180, 50 }, { 920, 150, 22 }, { 1120, 180, 50 }, { 1300, 180, 36 }, { 1480, 180, 50 }, { 1710, 180, 50 }, { 1940, 180, 22 }, { 2170, 180, 50 }, { 0, 180, 36 }, { 230, 180, 36 }, { 410, 180, 36 }, { 590, 180, 22 }, { 820, 180, 36 }, { 1000, 180, 36 }, { 1380, 180, 36 }, { 1610, 180, 50 }, { 1840, 180, 50 }, { 2070, 150, 22 }, { 0, 150, 22 }, { 350, 180, 52 }, { 580, 180, 36 }, { 810, 180, 50 }, { 1040, 150, 22 }, { 1240, 180, 50 }, { 1420, 180, 36 }, { 1600, 180, 50 }, { 1830, 180, 50 }, { 2060, 180, 22 }, { 2290, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 52 }, { 690, 180, 36 }, { 920, 150, 22 }, { 1120, 180, 36 }, { 1350, 150, 22 }, { 1550, 180, 52 }, { 1780, 180, 36 }, { 0, 180, 50 }, { 230, 150, 22 }, { 430, 180, 36 }, { 660, 180, 52 }, { 840, 180, 36 }, { 1020, 180, 52 }, { 1250, 180, 52 }, { 1480, 150, 22 }, { 1680, 150, 22 }, { 1880, 180, 50 }, { 2060, 180, 36 }, { 2240, 180, 50 }, { 0, 150, 22 }, { 200, 180, 52 }, { 430, 180, 50 }, { 660, 180, 50 }, { 890, 180, 36 }, { 1120, 150, 22 }, { 1320, 180, 52 }, { 1500, 180, 36 }, { 0, 180, 50 }, { 230, 150, 22 }, { 430, 180, 50 }, { 660, 180, 50 }, { 890, 180, 36 }, { 1120, 180, 52 }, { 0, 180, 52 }, { 230, 180, 22 }, { 460, 180, 52 }, { 640, 180, 36 }, { 870, 180, 36 }, { 1050, 180, 22 }, { 1280, 180, 36 }, { 1460, 180, 50 }, { 1690, 180, 22 }, { 1920, 150, 22 }, { 2120, 150, 22 }, { 0, 150, 22 }, { 200, 180, 36 }, { 430, 150, 30 }, { 580, 180, 36 }, { 810, 180, 50 }, { 1040, 180, 36 }, { 1270, 180, 36 }, { 1500, 150, 22 }, { 0, 180, 50 }, { 180, 180, 36 }, { 410, 180, 36 }, { 640, 180, 50 }, { 870, 180, 36 }, { 1100, 180, 50 }, { 1330, 180, 22 }, { 1560, 180, 50 }, { 1790, 180, 50 }, { 0, 180, 52 }, { 380, 180, 52 }, { 610, 180, 36 }, { 840, 180, 36 }, { 1070, 180, 50 }, { 1300, 180, 52 }, { 1530, 180, 50 }, { 1760, 180, 22 }, { 1990, 180, 50 }, { 0, 150, 22 }, { 200, 180, 36 }, { 380, 180, 36 }, { 610, 150, 22 }, { 960, 180, 52 }, { 1190, 180, 22 }, { 1420, 180, 52 }, { 1600, 180, 36 }, { 1830, 180, 36 }, { 2010, 180, 22 }, { 0, 180, 52 }, { 230, 180, 22 }, { 460, 150, 22 }, { 610, 180, 36 }, { 840, 180, 50 }, { 1070, 180, 50 }, { 1300, 180, 52 }, { 0, 180, 22 }, { 230, 180, 52 }, { 460, 180, 52 }, { 640, 180, 52 }, { 870, 150, 22 }, { 1070, 150, 30 }, { 1270, 180, 50 }, { 1500, 180, 36 }, { 1680, 180, 50 }, { 1910, 180, 50 }, { 2140, 180, 50 }, { 2370, 180, 52 }, { 0, 150, 22 }, { 200, 180, 50 }, { 430, 180, 36 }, { 660, 180, 50 }, { 890, 180, 50 }, { 1120, 180, 52 }, { 1300, 180, 50 }, { 0, 150, 22 }, { 200, 180, 52 }, { 430, 180, 36 }, { 660, 180, 22 }, { 890, 180, 50 }, { 1270, 150, 30 }, { 1470, 150, 30 }, { 1670, 150, 22 }, { 1870, 180, 50 }, { 0, 150, 22 }, { 200, 150, 22 }, { 400, 180, 52 }, { 630, 180, 52 }, { 1010, 180, 52 }, { 1240, 150, 22 }, { 1440, 180, 50 }, { 1670, 180, 50 }, { 0, 180, 52 }, { 230, 180, 52 }, { 460, 180, 50 }, { 690, 180, 52 }, { 870, 180, 50 }, { 1050, 180, 36 }, { 1280, 180, 50 }, { 1660, 180, 52 }, { 1890, 150, 22 }, { 2090, 180, 52 }, { 2270, 180, 52 }, { 0, 180, 50 }, { 230, 180, 52 }, { 460, 180, 52 }, { 640, 180, 52 }, { 820, 150, 22 }, { 1170, 180, 22 }, { 1400, 150, 22 }, { 1600, 180, 50 }, { 1830, 180, 50 }, { 0, 180, 50 }, { 230, 180, 52 }, { 410, 180, 36 }, { 640, 180, 36 }, { 870, 180, 50 }, { 1250, 180, 22 }, { 1480, 150, 22 }, { 1680, 180, 50 }, { 1910, 180, 50 }, { 0, 180, 22 }, { 230, 150, 22 }, { 380, 180, 50 }, { 560, 180, 50 }, { 790, 150, 22 }, { 990, 180, 50 }, { 1370, 180, 36 }, { 1600, 150, 22 }, { 1800, 150, 30 }, { 2000, 180, 52 }, { 2180, 180, 52 }, { 0, 180, 50 }, { 180, 180, 36 }, { 360, 150, 22 }, { 560, 180, 50 }, { 790, 180, 52 }, { 1170, 180, 50 }, { 1400, 180, 52 }, { 1630, 180, 22 }, { 1860, 180, 52 }, { 2040, 180, 36 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 150, 22 }, { 1040, 180, 36 }, { 1270, 180, 50 }, { 0, 150, 30 }, { 200, 180, 52 }, { 430, 180, 52 }, { 660, 180, 52 }, { 890, 150, 22 }, { 1240, 180, 36 }, { 1470, 180, 22 }, { 1700, 180, 52 }, { 1880, 180, 52 }, { 0, 180, 50 }, { 230, 150, 22 }, { 430, 180, 52 }, { 660, 150, 22 }, { 860, 180, 50 }, { 1040, 180, 36 }, { 1270, 180, 50 }, { 1500, 150, 22 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 36 }, { 920, 180, 52 }, { 1150, 180, 52 }, { 1330, 180, 36 }, { 0, 180, 50 }, { 230, 180, 52 }, { 460, 180, 36 }, { 690, 150, 22 }, { 890, 180, 22 }, { 1120, 180, 52 }, { 1300, 180, 36 }, { 1480, 180, 22 }, { 1710, 180, 52 }, { 1940, 180, 52 }, { 2170, 180, 52 }, { 2350, 180, 36 }, { 0, 180, 52 }, { 230, 180, 22 }, { 460, 150, 22 }, { 610, 180, 36 }, { 840, 180, 50 }, { 1070, 150, 22 }, { 1270, 150, 30 }, { 1470, 180, 50 }, { 1700, 180, 36 }, { 1880, 150, 22 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 150, 22 }, { 890, 180, 52 }, { 1120, 180, 52 }, { 1300, 180, 52 }, { 1480, 150, 22 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 870, 180, 36 }, { 1250, 180, 50 }, { 1480, 180, 36 }, { 1660, 180, 36 }, { 1890, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 180, 52 }, { 1150, 180, 36 }, { 1530, 180, 50 }, { 1760, 150, 22 }, { 1960, 180, 22 }, { 2190, 180, 50 }, { 0, 180, 52 }, { 230, 180, 22 }, { 460, 150, 22 }, { 610, 180, 36 }, { 840, 180, 50 }, { 1070, 150, 22 }, { 1270, 150, 30 }, { 1470, 180, 50 }, { 1700, 180, 36 }, { 1880, 150, 22 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 150, 22 }, { 890, 180, 50 }, { 1070, 180, 36 }, { 1250, 180, 50 }, { 1480, 180, 52 }, { 1710, 180, 36 }, { 1940, 180, 22 }, { 2170, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 180, 36 }, { 1150, 180, 50 }, { 1380, 180, 50 }, { 1560, 180, 36 }, { 1740, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 180, 36 }, { 1150, 180, 50 }, { 1380, 180, 22 }, { 1610, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 180, 50 }, { 1100, 180, 22 }, { 1480, 180, 50 }, { 1710, 180, 52 }, { 1940, 180, 36 }, { 2170, 180, 50 }, { 2400, 180, 22 }, { 2630, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 150, 22 }, { 890, 180, 52 }, { 1120, 180, 36 }, { 1500, 180, 22 }, { 1730, 150, 22 }, { 1880, 150, 22 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 180, 36 }, { 1100, 180, 50 }, { 1280, 150, 22 }, { 1480, 180, 52 }, { 1860, 180, 52 }, { 2090, 150, 22 }, { 2290, 180, 50 }, { 2520, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 150, 22 }, { 1120, 180, 52 }, { 1350, 180, 36 }, { 1580, 180, 22 }, { 1810, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 22 }, { 920, 180, 36 }, { 1150, 180, 50 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 22 }, { 920, 180, 36 }, { 1300, 150, 22 }, { 1500, 180, 22 }, { 1730, 180, 52 }, { 1960, 180, 52 }, { 2190, 180, 50 }, { 2370, 180, 22 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 22 }, { 920, 180, 50 }, { 1300, 150, 22 }, { 1500, 180, 36 }, { 1730, 180, 50 }, { 1960, 180, 22 }, { 2190, 180, 52 }, { 2370, 180, 36 }, { 0, 180, 52 }, { 230, 180, 36 }, { 460, 180, 50 }, { 690, 180, 52 }, { 920, 150, 22 }, { 1120, 180, 52 }, { 1350, 180, 36 }, { 1580, 180, 22 }, { 1810, 180, 50 }
};
static const struct { const char *say[2]; uint16_t word, words, syl, syls, line2, end; int16_t stay; uint8_t look[2], then, mood; bool before; int8_t circle; } GD_LINE[GD_LINES] = {
    /* home */ { { "Hey there, tap", "a circle to start." }, 0, 7, 0, 8, 840, 2060, -1, { 1, 1 }, 1, 0, false, -1 },
    /* go_on */ { { "Pick any circle", "to go on." }, 7, 6, 8, 8, 990, 1830, -1, { 1, 0 }, 1, 0, false, -1 },
    /* create */ { { "Pick where to", "make your words." }, 13, 6, 16, 6, 660, 1500, -1, { 1, 0 }, 1, 0, false, -1 },
    /* on_puck */ { { "Pick a way, then", "write it on paper." }, 19, 8, 22, 9, 1040, 2230, -1, { 1, 0 }, 1, 0, false, -1 },
    /* on_phone */ { { "Scan the code to make it", "there, then bring it here." }, 27, 11, 31, 11, 1350, 2740, 1600, { 0, 0 }, 0, 0, true, -1 },
    /* have */ { { "Take your paper", "and pick a way." }, 38, 7, 42, 8, 870, 1910, -1, { 0, 1 }, 1, 0, false, -1 },
    /* any */ { { "Make a story, or type", "your own text." }, 45, 8, 50, 9, 1480, 2320, -1, { 1, 1 }, 1, 0, false, -1 },
    /* type */ { { "Type your text, then", "write it on paper." }, 53, 8, 59, 9, 1070, 2260, 1600, { 3, 0 }, 3, 0, true, -1 },
    /* story */ { { "Write this story", "on paper." }, 61, 5, 68, 7, 810, 1600, 1600, { 3, 0 }, 3, 0, true, -1 },
    /* count */ { { "Pick how many words", "you want." }, 66, 6, 75, 7, 1070, 1680, -1, { 1, 0 }, 1, 0, false, -1 },
    /* spin */ { { "Swipe round to spin it.", "Every stop counts." }, 72, 8, 82, 10, 1210, 2410, 1600, { 3, 0 }, 3, 0, true, -1 },
    /* words */ { { "Write these words", "on paper, in order." }, 80, 7, 92, 9, 660, 2210, 1600, { 3, 0 }, 3, 0, true, -1 },
    /* number */ { { "Write this number", "by your words." }, 87, 6, 101, 7, 780, 1620, 1600, { 3, 0 }, 3, 0, true, -1 },
    /* count_paper */ { { "Count the words", "on your paper." }, 93, 6, 108, 7, 690, 1710, -1, { 0, 1 }, 1, 0, false, -1 },
    /* letters */ { { "Type the first letters,", "then tap your word." }, 99, 8, 115, 9, 1220, 2290, 1600, { 3, 3 }, 3, 0, true, -1 },
    /* play_seed */ { { "Scan the code, then", "press Play over there." }, 107, 8, 124, 9, 1070, 2320, 1600, { 0, 0 }, 0, 0, true, -1 },
    /* ready */ { { "Create the transaction on", "your phone, then Listen." }, 115, 8, 133, 11, 1250, 2620, 1600, { 0, 1 }, 1, 0, true, -1 },
    /* listen */ { { "Scan the next code", "in Jonemo on your phone." }, 123, 9, 144, 11, 920, 2550, 1600, { 0, 0 }, 0, 0, true, -1 },
    /* check */ { { "Check every letter,", "then hold to sign." }, 132, 7, 155, 10, 1380, 2420, -1, { 3, 4 }, 4, 0, false, -1 },
    /* signed */ { { "Signed. Scan the code", "in Jonemo on your phone." }, 139, 9, 165, 11, 1040, 2670, 1600, { 0, 0 }, 0, 2, true, -1 },
    /* sent_ask */ { { "Has the app sent it?", "Then pick what's next." }, 148, 9, 176, 9, 1120, 2160, -1, { 0, 1 }, 1, 0, false, -1 },
    /* watch_key */ { { "Not with the camera:", "scan it in Jonemo." }, 157, 8, 185, 12, 1250, 2620, 1600, { 0, 0 }, 0, 0, true, -1 },
    /* addresses */ { { "Pick a coin to see", "its address." }, 165, 7, 197, 8, 1120, 1880, -1, { 1, 0 }, 1, 0, false, -1 },
    /* address */ { { "Show this code", "to get paid." }, 172, 6, 205, 6, 660, 1500, 1600, { 0, 0 }, 0, 0, true, -1 },
    /* wipe */ { { "Have your paper ready", "before you wipe it." }, 178, 8, 211, 11, 1280, 2470, -1, { 0, 1 }, 0, 1, false, -1 },
    /* saver */ { { "Slide the numbers", "to set the times." }, 186, 7, 222, 8, 810, 1850, 1600, { 3, 3 }, 3, 0, true, -1 },
    /* sound_test */ { { "Open the Sound test", "on your phone too." }, 193, 8, 230, 9, 1100, 2170, 1600, { 0, 0 }, 0, 0, true, -1 },
    /* mic_setup */ { { "Talk, and keep the one", "that shows your voice." }, 201, 9, 239, 9, 1300, 2370, 1600, { 0, 3 }, 3, 0, true, -1 },
    /* reset */ { { "This deletes things.", "Have your paper ready." }, 210, 7, 248, 10, 960, 2390, -1, { 0, 1 }, 0, 1, false, -1 },
    /* back */ { { "Tap my smile", "to go back." }, 217, 6, 258, 7, 840, 1680, 1600, { 0, 5 }, 5, 0, false, -1 },
    /* swipe */ { { "You can always swipe up", "from below to go back." }, 223, 10, 265, 12, 1270, 2750, 3000, { 5, 5 }, 5, 0, false, -1 },
    /* pad */ { { "Swipe down here", "to move around." }, 233, 6, 277, 7, 660, 1680, 3000, { 5, 5 }, 5, 0, false, -1 },
    /* quiet */ { { "I can't hear your phone.", "Turn up its sound." }, 239, 9, 284, 9, 1270, 2250, -1, { 0, 0 }, 0, 1, false, -1 },
    /* missed */ { { "I missed a part.", "Play it once more." }, 248, 8, 293, 8, 1010, 2050, -1, { 0, 0 }, 0, 1, false, -1 },
    /* other_key */ { { "That was for another", "code. Scan it again." }, 256, 8, 301, 11, 1280, 2650, -1, { 0, 0 }, 0, 1, false, -1 },
    /* not_payment */ { { "Not a transaction.", "Try it once more." }, 264, 7, 312, 9, 1170, 2210, -1, { 0, 0 }, 0, 3, false, -1 },
    /* not_seed */ { { "Those aren't seed words.", "Try it once more." }, 271, 8, 321, 9, 1250, 2290, -1, { 0, 0 }, 0, 3, false, -1 },
    /* no_mic */ { { "My microphone is off.", "Set it up again." }, 279, 8, 330, 11, 1370, 2560, -1, { 0, 0 }, 0, 1, false, -1 },
    /* wrong_words */ { { "Something doesn't match.", "Look at your paper." }, 287, 7, 341, 10, 1170, 2420, -1, { 0, 0 }, 0, 1, false, -1 },
    /* words_ok */ { { "All the words fit.", "Well done." }, 294, 6, 351, 6, 1040, 1650, -1, { 0, 0 }, 0, 2, false, -1 },
    /* no_card */ { { "Put an SD card in,", "then try again." }, 300, 8, 357, 9, 1240, 2260, -1, { 0, 0 }, 0, 3, false, -1 },
    /* let_go */ { { "Hold it a bit longer", "to sign." }, 308, 7, 366, 8, 1270, 1850, -1, { 0, 0 }, 0, 3, false, -1 },
    /* home.create */ { { "Tap here to create", "a wallet." }, 315, 6, 374, 7, 920, 1710, 1500, { 2, 2 }, 2, 0, false, 0 },
    /* home.have */ { { "Or tap here if you", "already have a wallet." }, 321, 9, 381, 12, 1120, 2730, 1500, { 2, 2 }, 2, 0, false, 1 },
    /* home.settings */ { { "Tap my smile or swipe up", "for settings." }, 330, 8, 393, 10, 1470, 2230, 1500, { 2, 2 }, 2, 0, false, 2 },
    /* home_kept.sign */ { { "Tap here to sign", "a transaction." }, 338, 6, 403, 8, 890, 1830, 1500, { 2, 2 }, 2, 0, false, 3 },
    /* home_kept.addresses */ { { "Tap here for addresses,", "to receive coins." }, 344, 7, 411, 9, 1250, 2270, 1500, { 2, 2 }, 2, 0, false, 4 },
    /* home_kept.watch_key */ { { "Tap here for a watch key,", "to link your phone." }, 351, 10, 420, 10, 1530, 2570, 1500, { 2, 2 }, 2, 0, false, 5 },
    /* home_kept.settings */ { { "Tap my smile or swipe up", "for settings." }, 361, 8, 430, 10, 1470, 2230, 1500, { 2, 2 }, 2, 0, false, 2 },
    /* home_kept.wipe */ { { "Tap here to wipe Jonemo", "and clear your words." }, 369, 9, 440, 11, 1480, 2550, 1500, { 2, 2 }, 2, 0, false, 6 },
    /* create.on_puck */ { { "Tap here to make", "them on Jonemo." }, 378, 7, 451, 9, 920, 2120, 1500, { 2, 2 }, 2, 0, false, 7 },
    /* create.on_phone */ { { "Tap here to make", "them on your phone." }, 385, 8, 460, 8, 920, 1990, 1500, { 2, 2 }, 2, 0, false, 8 },
    /* on_puck.any */ { { "Tap here for a story,", "or a text of your own." }, 393, 11, 468, 12, 1480, 3010, 1500, { 2, 2 }, 2, 0, false, 9 },
    /* on_puck.spin */ { { "Tap here to spin a seed,", "by swiping." }, 404, 8, 480, 9, 1500, 2230, 1500, { 2, 2 }, 2, 0, false, 10 },
    /* on_puck.mnem */ { { "Tap here for a mnemonic", "phrase, a list of words." }, 412, 10, 489, 12, 1480, 2900, 1500, { 2, 2 }, 2, 0, false, 11 },
    /* on_phone.sound */ { { "Tap here to take in", "a seed by sound." }, 422, 9, 501, 9, 1120, 2190, 1500, { 2, 2 }, 2, 0, false, 12 },
    /* on_phone.type */ { { "Tap here to type", "the words." }, 431, 6, 510, 6, 920, 1530, 1500, { 2, 2 }, 2, 0, false, 13 },
    /* have.type_text */ { { "Tap here to type text,", "if you have a story." }, 437, 10, 516, 11, 1300, 2750, 1500, { 2, 2 }, 2, 0, false, 14 },
    /* have.type_words */ { { "Tap here to type words,", "if they're on your paper." }, 447, 10, 527, 11, 1300, 2750, 1500, { 2, 2 }, 2, 0, false, 15 },
    /* have.sound */ { { "Tap here to take in", "a seed by sound." }, 457, 9, 538, 9, 1120, 2190, 1500, { 2, 2 }, 2, 0, false, 12 },
};
#define GD_EYES_Y (-112)
#define GD_EYE_PX 20
#define GD_EYE_LEAST 16
#define GD_CLOSE 1.25f
#define GD_HIGHER { 0, -4, -8, -12, -16 }
#define GD_ASIDE { 0, -6, 6, -12, 12, -18, 18, -24, 24 }
#define GD_LINE_Y0 (-43)
#define GD_LINE_Y1 (-18)
#define GD_UP_MS 500
#define GD_MOUTH_IN_MS 160
#define GD_FADE_MS 160
#define GD_STAY_MS 4000
#define GD_TIP_STAY_MS 1500
#define GD_BETWEEN_MS 220
#define GD_AWAY_MS 300
#define GD_AFTER_MS 120
#define GD_GLAD_MS 700
#define GD_WAIT_MS 300
#define GD_AGAIN_MS 50
#define GD_FIRST 3
#define GD_IDLE_MS 6000
#define GD_MOUTH_Y 1.95f
#define GD_MOUTH_W0 0.95f
#define GD_MOUTH_W1 0.06f
#define GD_MOUTH_CURVE 0.6f
#define GD_MOUTH_OPEN 0.95f
#define GD_MOUTH_LINE 0.22f
#define GD_SPRING_UP 8.5f, 0.74f
#define GD_SPRING_ROOM 11.0f, 1.0f
#define GD_SPRING_MOUTH 20.0f, 0.85f
#define GD_SPRING_OPEN 42.0f, 1.0f
#define GD_SPRING_NOD 17.0f, 0.42f
#define GD_NOD_V 26.0f
#define GD_HAND_SIZE { 34, 29, 25, 21 }
#define GD_HAND_SIZES 4
#define GD_HAND_OFF (5.0f)
#define GD_HAND_IN (7.0f)
#define GD_HAND_FROM (34.0f)
#define GD_HAND_LEAST (-7.0f)
#define GD_HAND_OVER (-2.0f)
#define GD_HAND_TAP_MS 320
#define GD_HAND_AGAIN_MS 300
#define GD_HAND_WORDS 100.0f, -55.0f, -6.0f
#define GD_HAND_FACE 48.0f, -136.0f, -62.0f
#define GD_HAND_HOME_SMILE 34.0f, 146.0f, 176.0f
#define GD_HAND_HOME_SIGN 32.0f, 98.0f, 124.0f
#define GD_HAND_MOVE 9.0f, 0.82f
#define GD_HAND_GROW 14.0f, 0.7f
#define GD_HAND_SMILE_X 34.0f
#define GD_HAND_SMILE_Y 152.0f
#define GD_HAND_SMILE_R 16.0f
#define GD_HOME_Y0 (-112.0f)
#define GD_HOME_Y1 (-87.0f)
#define GD_HAND_HOME_WORDS 118.0f, -128.0f, -72.0f
#define GD_HAND_HOME_FACE 62.0f, -40.0f, 40.0f
#define GD_HAND_UNDER 62.0f
#define GD_SETTING_KEY "guide"
#define GD_SETTING_LABEL "Guide"
#define GD_SETTING_DEFAULT 1
