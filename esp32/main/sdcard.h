#pragma once
#include <stdbool.h>
#include <stddef.h>
bool sd_mount(void);
bool sd_ok(void);
bool sd_check(void);                                        /* asks the card itself: one that was put in after the start is found, one that was taken out is let go */
bool sd_strange(void);                                      /* there is a card, but not one that can be read: it isn't FAT32 */
/* The seed file /sdcard/PUCK/SEED.TXT: one line of BIP-39 words, then an optional passphrase line. */
bool seed_file_read(char *words, size_t wcap, char *pass, size_t pcap);
bool seed_file_write(const char *words, const char *pass);
/* Overwrite the seed file with zeros, flush it to the card, then delete it. True if no seed file is left. */
bool seed_file_wipe(void);
bool seed_file_exists(void);
bool sd_format(void);
