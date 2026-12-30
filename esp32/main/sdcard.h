#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool sd_mount(void);
bool sd_ok(void);
bool sd_check(void);                                        /* asks the card itself: one that was put in after the start is found, one that was taken out is let go */
typedef enum { SD_LOOKING, SD_NONE, SD_STRANGE, SD_THERE } sd_state;
void sd_room_watch(bool on);                                /* on: a task of its own looks again and again whether a card is there and how much of it is free, since a big card can take seconds to say so */
sd_state sd_room(uint64_t *left, uint64_t *all);            /* what it found last */
bool sd_strange(void);                                      /* there is a card, but not one that can be read: it isn't FAT32 */
/* The seed file /sdcard/PUCK/SEED.TXT: one line of BIP-39 words, then an optional passphrase line. */
bool seed_file_read(char *words, size_t wcap, char *pass, size_t pcap);
bool seed_file_write(const char *words, const char *pass);
/* Overwrite the seed file with zeros, flush it to the card, then delete it. True if no seed file is left. */
bool seed_file_wipe(void);
bool seed_file_exists(void);
bool sd_format(void);
