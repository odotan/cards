/*
 * boards.h - the boards this software runs on, and which one it finds itself on (Ofir 2026-12-26 17:41: "make the existing firmware auto
 * detect the properties of the device that it's running on and like operate it accordingly").
 *
 * One source, one file for each family of chips: ESP32-S3 (the big Jonemo) and ESP32-C3 (the small one). boards.c holds the table and is the
 * only place that looks at the hardware to tell the boards apart. Everything above it asks here, never for a board by its name:
 *   board_has(HAS_CARD)     is there a card slot, a microphone, an earphone jack, outside memory
 *   board_can("sing")       does this entry of a menu (its id in shared/menu.js) make sense here; menu_from() leaves the others out
 *   OUTSIDE_MEM             where big things go: the outside memory, or, on a board without one, the chip's own
 *   FAST_CODE               drawing code kept in the chip's own memory where there is room for it; read from the flash on a board without outside memory
 *
 * Every screen is laid out on one round page of 360 by 360 (LCD_W, LCD_H in board.h). A glass with other dots gets that page scaled as it
 * goes out (display_strips.c), so there is one layout and every board looks alike.
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "sdkconfig.h"
#include "esp_heap_caps.h"

enum { HAS_MIC = 1, HAS_EARPHONES = 2, HAS_CARD = 4, HAS_OUTSIDE = 8, HAS_TWO_CORES = 16, HAS_VERSIONS = 32 };   /* VERSIONS: the seller made it with two screens and two microphones, which the first start asks about */

typedef struct {
    const char *name;
    uint32_t has;
    uint16_t w, h;                                          /* the glass, in dots */
    uint16_t turned;                                        /* how far the panel is turned in its case: what Rotation 0 is, in degrees */
    const char *turn_key;                                   /* what his choice under Rotation is kept as */
    struct { int8_t sda, scl, sig, rst; uint8_t addr; } touch;
    int8_t boot, light;                                     /* the BOOT button; the screen's light, high for on */
    uint32_t flash_mb, outside_mb;                          /* what tells it from the others of its family */
} board_t;

extern const board_t *board;                                /* never NULL: until board_find(), the first of this family */
void board_find(void);                                      /* once, first thing at the start: reads the chip, its flash and its memory */
void board_touch_id(int id);                                /* touch.c: the number the touch chip gave, -1 if it never answered */
int  board_angle(int chosen);                               /* the panel's angle for his choice under Rotation */
const char *board_about(char *b, size_t n);                 /* for About: its name, and whether all that belongs to it answered */
bool board_asks(void);                                      /* that is worth a line there: one of the newer boards, or something didn't answer as it should */
static inline bool board_has(uint32_t what) { return (board->has & what) == what; }
bool board_can(const char *id);

#ifndef ESP_PLATFORM
#define FAST_CODE
#elif CONFIG_SPIRAM
#include "esp_attr.h"
#define FAST_CODE IRAM_ATTR
#else
#define FAST_CODE
#endif
#if CONFIG_SPIRAM || !defined(ESP_PLATFORM)
#define OUTSIDE_MEM MALLOC_CAP_SPIRAM
#define ROOMY 1                                             /* built for a board with outside memory */
#else
#define OUTSIDE_MEM MALLOC_CAP_8BIT
#define ROOMY 0
#endif
