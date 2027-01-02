/* speech_place.h: where the speech files lie in the 16 MB of the JC3636W518. Nothing of the partition table changes for them: an app slot has 6 MB and Jonemo fills little more than half of one, so they lie in the ends of both slots
   and in the 3.9 MB after the settings that no partition covers. A new version is written from the start of its slot and stops at its own end, so they stay where they are.
   The model and the language model are one row of pages of 64 KB, which the chip shows as one piece of memory (hear.c). So long as speech is built in, Jonemo's own program may have SPEECH_APP_MOST bytes (CMakeLists.txt checks it) */
#pragma once
#include <stdint.h>
#include "sdkconfig.h"
#define SPEECH_PAGE 0x10000
#define SPEECH_PAGES(n) (((n) + SPEECH_PAGE - 1) / SPEECH_PAGE)
#define SPEECH_SLOT0 0x10000                                /* partitions.csv */
#define SPEECH_SLOT1 0x610000
#define SPEECH_SLOT 0x600000
#define SPEECH_REST 0xC20000
#define SPEECH_END 0x1000000
#define SPEECH_TAIL 0x260000                                /* so much at the end of each slot */
#define SPEECH_APP_MOST (SPEECH_SLOT - SPEECH_TAIL)
/* What a new version may have at most, in a slot of that size: it never reaches the speech files */
#if CONFIG_IDF_TARGET_ESP32S3
#define APP_MOST(slot) ((slot) < SPEECH_APP_MOST ? (slot) : SPEECH_APP_MOST)
#else
#define APP_MOST(slot) (slot)
#endif
/* The address in the flash of byte at of that row */
static inline uint32_t speech_at(uint32_t at) { return at < SPEECH_TAIL ? SPEECH_SLOT0 + SPEECH_APP_MOST + at : at < 2 * SPEECH_TAIL ? SPEECH_SLOT1 + SPEECH_APP_MOST + at - SPEECH_TAIL : SPEECH_REST + at - 2 * SPEECH_TAIL; }
/* A file for the USB cable that brings Jonemo and all of this at once may not reach the settings, so it ends before them. What belongs behind them lies packed in it: in the room for the next version, and its last bit at the end of
   Jonemo's own, under a mark that says so. The first start moves it to its place (speech_get.c, tools/speech_pack.py), and both rooms are as they always are */
#define SPEECH_PACK_LOW 0x360000                            /* from here on in the first slot; Jonemo's own program ends before it in such a file */
#define SPEECH_MARK (SPEECH_SLOT0 + SPEECH_APP_MOST - 0x1000)
#define SPEECH_MARK_SAYS "JONEMO SPEECH 1"
static inline uint32_t speech_packed_at(uint32_t at) { return at < SPEECH_APP_MOST ? SPEECH_SLOT1 + at : SPEECH_SLOT0 + SPEECH_PACK_LOW + at - SPEECH_APP_MOST; }
