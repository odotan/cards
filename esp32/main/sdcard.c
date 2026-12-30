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
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define MOUNT "/sdcard"
#define DIR   MOUNT "/JONEMO"
static sdmmc_card_t *card;
#define FILE_ DIR "/SEED.TXT"
#define OLD_  MOUNT "/PUCK/SEED.TXT"                       /* where it was before 1.1.458: still read, and wiped with the other */
static const char *TAG = "sd";
static bool mounted, strange;
static SemaphoreHandle_t one;                               /* who puts the card on or off, or asks how much is free: one at a time */
#define TAKE() do { if (!one) one = xSemaphoreCreateRecursiveMutex(); xSemaphoreTakeRecursive(one, portMAX_DELAY); } while (0)
#define GIVE() xSemaphoreGiveRecursive(one)

static bool mount(void) {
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
bool sd_mount(void) { TAKE(); const bool ok = mount(); GIVE(); return ok; }
static bool check(void) {
    if (mounted && sdmmc_get_status(card) == ESP_OK) return true;
    if (mounted) { esp_vfs_fat_sdcard_unmount(MOUNT, card); mounted = false; card = NULL; }
    return mount();
}
bool sd_check(void) { TAKE(); const bool ok = check(); GIVE(); return ok; }

/* How much of it is free, for About. The task ends by itself soon after nobody asks any more */
static volatile bool wanted, looks; static volatile sd_state room_is; static uint64_t room_left, room_all; static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
static void room_task(void *arg) {
    for (;;) {
        uint64_t all = 0, left = 0; TAKE(); const bool there = check(); const sd_state is = there ? esp_vfs_fat_info(MOUNT, &all, &left) == ESP_OK ? SD_THERE : SD_STRANGE : strange ? SD_STRANGE : SD_NONE; GIVE();
        portENTER_CRITICAL(&mux); room_left = left; room_all = all; room_is = is; portEXIT_CRITICAL(&mux); for (int i = 0; i < 10 && wanted; i++) vTaskDelay(pdMS_TO_TICKS(100));
        portENTER_CRITICAL(&mux); const bool ends = !wanted; if (ends) looks = false; portEXIT_CRITICAL(&mux); if (ends) { vTaskDelete(NULL); return; }
    }
}
void sd_room_watch(bool on) {
    portENTER_CRITICAL(&mux); wanted = on; const bool begins = on && !looks; if (begins) { looks = true; room_is = SD_LOOKING; } portEXIT_CRITICAL(&mux);
    if (begins && xTaskCreate(room_task, "sdroom", 4096, NULL, 1, NULL) != pdPASS) looks = false;
}
sd_state sd_room(uint64_t *left, uint64_t *all) { portENTER_CRITICAL(&mux); const sd_state is = room_is; *left = room_left; *all = room_all; portEXIT_CRITICAL(&mux); return is; }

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
    TAKE(); if (!mounted || !card) { GIVE(); return false; }
    seed_file_wipe(); crash_long(true);                    /* a big card takes a while */
    const bool ok = esp_vfs_fat_sdcard_format(MOUNT, card) == ESP_OK; crash_long(false); GIVE(); return ok;
}
