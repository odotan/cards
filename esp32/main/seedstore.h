/* seedstore.h - keeping the seed inside the puck's own flash (NVS), only when the user picks Keep on the puck. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
bool puck_seed_save(const char *words, const char *pass);
bool puck_seed_read(char *words, size_t wcap, char *pass, size_t pcap);
bool puck_seed_exists(void);
/* Deletes the seed for good: copies the settings aside, erases the whole NVS area in the flash (a real erase, so
   no old copy stays behind in a stale page), and writes the settings back. */
bool puck_seed_wipe(void);
/* Factory reset: erases every setting, keeping the seed if keep_seed. */
bool puck_settings_reset(bool keep_seed);
