#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "cardcopy.h"
bool sd_mount(void);
bool sd_ok(void);
bool sd_check(void);                                        /* asks the card itself: one that was put in after the start is found, one that was taken out is let go */
typedef enum { SD_LOOKING, SD_NONE, SD_STRANGE, SD_THERE } sd_state;
void sd_room_watch(bool on);                                /* on: a task of its own looks again and again whether a card is there and how much of it is free, since a big card can take seconds to say so */
sd_state sd_room(uint64_t *left, uint64_t *all);            /* what it found last */
bool sd_strange(void);                                      /* there is a card, but not one that can be read: it isn't FAT32 */
/* The copies of wallets on it, each in a file of its own in JONEMO/WALLETS; first the one that older versions wrote (JONEMO/SEED.TXT), if it is there. What stands in one: core/cardcopy.h */
#define CARD_FILE 28
#define CARD_COPIES 6                                       /* so many go on one card, as many as the puck keeps */
typedef struct { char file[CARD_FILE], name[COPY_NAME], day[COPY_DAY]; copy_lock lock; } card_copy;
int card_copies(card_copy *c, int most);
bool card_copies_any(void);
bool card_copy_read(const card_copy *c, char *text, size_t cap);
bool card_copy_add(const char *text);                       /* never over another one. True once it was read back the same */
bool card_copy_wipe(const card_copy *c);                    /* overwritten with zeros, then deleted. True if it is gone */
bool sd_format(void);
