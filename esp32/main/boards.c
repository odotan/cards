/* boards.c - see boards.h */
#include <stdio.h>
#include <string.h>
#include "boards.h"
#ifdef ESP_PLATFORM
#include "esp_flash.h"
#include "esp_log.h"
#if CONFIG_SPIRAM
#include "esp_psram.h"
#endif
#endif

/* The first of a family is the one taken when nothing fits: its pins are the only ones known there. */
static const board_t BOARDS[] = {
#if CONFIG_IDF_TARGET_ESP32C3
    { .name = "ESP32-2424S012", .has = 0, .w = 240, .h = 240, .turned = 270, .turn_key = "turn",   /* Ofir 2026-12-26 19:06: "the default zero rotation should be what is now 270" */
      .touch = { .sda = 4, .scl = 5, .sig = 0, .rst = 1, .addr = 0x15 }, .boot = 9, .light = 3, .flash_mb = 4, .outside_mb = 0 },
#else
    { .name = "Guition JC3636W518", .has = HAS_MIC | HAS_EARPHONES | HAS_CARD | HAS_OUTSIDE | HAS_TWO_CORES | HAS_VERSIONS, .w = 360, .h = 360, .turned = 90, .turn_key = "rot",
      .touch = { .sda = 7, .scl = 8, .sig = 41, .rst = 40, .addr = 0x15 }, .boot = 0, .light = 15, .flash_mb = 16, .outside_mb = 8 },
    /* to come, once they are here to try: his 1.47 inch 172 x 320 (JD9853, touch AXS5106L) and his round 1.5 inch 466 x 466 AMOLED with the knob */
#endif
};
const board_t *board = &BOARDS[0];
static bool fits = true; static int touch_id;

void board_find(void) {
#ifdef ESP_PLATFORM
    uint32_t flash = 0, outside = 0; esp_flash_get_physical_size(NULL, &flash); flash >>= 20;
#if CONFIG_SPIRAM
    outside = (uint32_t)(esp_psram_get_size() >> 20);
#endif
    fits = false;
    for (size_t i = 0; i < sizeof BOARDS / sizeof BOARDS[0] && !fits; i++) if (BOARDS[i].flash_mb == flash && BOARDS[i].outside_mb == outside) { board = &BOARDS[i]; fits = true; }
    ESP_LOGI("board", "%s%s: %u MB flash, %u MB outside memory", board->name, fits ? "" : " (the nearest)", (unsigned)flash, (unsigned)outside);
#endif
}
void board_touch_id(int id) { touch_id = id; }
int board_angle(int chosen) { return (chosen + board->turned) % 360; }
const char *board_about(char *b, size_t n) {
    snprintf(b, n, "%s%s", board->name, !fits ? "\nIts memory is of another size" : touch_id < 0 ? "\nNo answer from the touch chip" : ""); return b;
}
bool board_asks(void) { return !board_has(HAS_VERSIONS) || !fits || touch_id < 0; }

/* What an entry of a menu needs. One that isn't here needs nothing. */
static const struct { const char *id; uint32_t needs; } NEEDS[] = {
    { "sign", HAS_MIC }, { "phone_sound", HAS_MIC }, { "sing", HAS_MIC }, { "recorder", HAS_MIC | HAS_CARD }, { "sound", HAS_MIC }, { "microphone", HAS_MIC }, { "sound_test_puck", HAS_MIC }, { "setup_again", HAS_VERSIONS },
    { "export_sd", HAS_CARD }, { "erase_sd", HAS_CARD }, { "delete_all", HAS_CARD }, { "load_sd", HAS_CARD },
    { "ipod", HAS_EARPHONES }, { "dome", HAS_OUTSIDE }, { "shading", HAS_OUTSIDE }, { "saver", HAS_OUTSIDE },
};
bool board_can(const char *id) {
    for (size_t i = 0; i < sizeof NEEDS / sizeof NEEDS[0]; i++) if (!strcmp(NEEDS[i].id, id)) return board_has(NEEDS[i].needs);
    return true;
}
