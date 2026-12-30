/*
 * sdcard.c - the SD card (SD-MMC, 1 bit) and the seed file on it.
 * The card holds the seed so it can be taken out and kept somewhere safe; the puck itself keeps
 * nothing in its own flash. The written copy on paper stays the real backup.
 */
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdmmc_host.h"
#include "esp_log.h"
#include "memzero.h"
#include "board.h"
#include "sdcard.h"
#include "crash.h"

#define MOUNT "/sdcard"
#define DIR   MOUNT "/JONEMO"
static sdmmc_card_t *card;
#define FILE_ DIR "/SEED.TXT"
#define OLD_  MOUNT "/PUCK/SEED.TXT"                       /* where it was before 1.1.458: still read, and wiped with the other */
static const char *TAG = "sd";
static bool mounted, strange;

bool sd_mount(void) {
    if (mounted) return true;
    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.max_freq_khz = SDMMC_FREQ_DEFAULT;
    sdmmc_slot_config_t slot = SDMMC_SLOT_CONFIG_DEFAULT();
    slot.width = 1;
    slot.clk = SD_PIN_CLK; slot.cmd = SD_PIN_CMD; slot.d0 = SD_PIN_D0;
    slot.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;
    esp_vfs_fat_sdmmc_mount_config_t mc = { .format_if_mount_failed = false, .max_files = 3, .allocation_unit_size = 16 * 1024 };
    esp_err_t e = esp_vfs_fat_sdmmc_mount(MOUNT, &host, &slot, &mc, &card);
    strange = e == ESP_FAIL;                               /* it answered, but its file system isn't one that is known here */
    if (e != ESP_OK) { ESP_LOGW(TAG, "no SD card (%s)", esp_err_to_name(e)); return false; }
    mounted = true;
    return true;
}

bool sd_ok(void) { return mounted; }
bool sd_strange(void) { return strange; }
bool sd_check(void) {
    if (mounted && sdmmc_get_status(card) == ESP_OK) return true;
    if (mounted) { esp_vfs_fat_sdcard_unmount(MOUNT, card); mounted = false; card = NULL; }
    return sd_mount();
}

static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r' || s[n - 1] == ' ' || s[n - 1] == '\t')) s[--n] = 0;
}

static char io[512];                                        /* what is read and written goes through here and not through memory of the system, so it can be wiped */
bool seed_file_read(char *words, size_t wcap, char *pass, size_t pcap) {
    if (!mounted) return false;
    FILE *f = fopen(FILE_, "r"); if (!f) f = fopen(OLD_, "r");
    if (!f) return false;
    setvbuf(f, io, _IOFBF, sizeof io); char line[400]; int got = 0;
    words[0] = 0; pass[0] = 0;
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '#') continue;
        trim(line);
        if (got == 0 && line[0]) { snprintf(words, wcap, "%s", line); got = 1; }
        else if (got == 1) { snprintf(pass, pcap, "%s", line); got = 2; break; }
    }
    memzero(line, sizeof line);
    fclose(f); memzero(io, sizeof io);
    return got >= 1;
}

bool seed_file_write(const char *words, const char *pass) {
    if (!mounted) return false;
    mkdir(DIR, 0775);
    FILE *f = fopen(FILE_, "w");
    if (!f) return false;
    setvbuf(f, io, _IOFBF, sizeof io); fprintf(f, "# Jonemo seed (BIP-39 words). Keep the copy you wrote on paper too.\n%s\n%s\n", words, pass ? pass : "");
    bool ok = fflush(f) == 0;
    fclose(f); memzero(io, sizeof io);
    return ok;
}

bool seed_file_exists(void) { struct stat st; return mounted && (stat(FILE_, &st) == 0 || stat(OLD_, &st) == 0); }

static bool wipe_one(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) return true;                 /* nothing there */
    FILE *f = fopen(path, "r+");
    if (f) {
        static const uint8_t z[256] = { 0 };
        for (long left = st.st_size; left > 0; left -= (long)sizeof z) fwrite(z, 1, left < (long)sizeof z ? (size_t)left : sizeof z, f);
        fflush(f); fsync(fileno(f));
        fclose(f);
    }
    remove(path);
    return stat(path, &st) != 0;
}
bool seed_file_wipe(void) { if (!mounted) return false; const bool a = wipe_one(FILE_), b = wipe_one(OLD_); return a && b; }

/* A fresh FAT file system on the whole card (after the seed file has been overwritten). */
bool sd_format(void) {
    if (!mounted || !card) return false;
    seed_file_wipe(); crash_long(true);                    /* a big card takes a while */
    const bool ok = esp_vfs_fat_sdcard_format(MOUNT, card) == ESP_OK; crash_long(false); return ok;
}
