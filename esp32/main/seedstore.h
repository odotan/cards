/* seedstore.h - keeping seeds inside the puck's own flash (NVS), only when the user picks Keep on the puck. There can be SEEDS of them, each with a place of its own; the first is where the only one always was. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#define SEEDS 6
bool puck_seed_save(int k, const char *words, const char *pass);
bool puck_seed_read(int k, char *words, size_t wcap, char *pass, size_t pcap);
bool puck_seed_exists(int k);                                /* k -1: any of them */
/* Deletes seed k for good, or all of them with -1. The others are never touched, not even for a moment: what is deleted is written over with zeros where it lies in the flash, every older copy of it too. */
bool puck_seed_wipe(int k);
bool puck_seed_left(int k);                                  /* anything of it at all: a passphrase without its words too, where the power went in between */
/* Whatever was erased, here or in pinstore.c, is written over with zeros */
bool puck_seed_scrub(void);
/* Settings > Security > Reset: erases every setting and every seed. */
bool puck_settings_reset(void);
