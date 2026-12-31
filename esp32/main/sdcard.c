/*
 * sdcard.c - the SD card (SD-MMC, 1 bit) and the copies of wallets on it (core/cardcopy.c has what stands in one).
 * A copy goes on a card only when the user asks. The one on paper stays the real backup.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <strings.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdmmc_host.h"
#include "esp_log.h"
#include "esp_attr.h"
#include "memzero.h"
#include "board.h"
#include "sdcard.h"
#include "crash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define MOUNT "/sdcard"
#define DIR_  MOUNT "/JONEMO"
static sdmmc_card_t *card;
#define FILE_ DIR_ "/SEED.TXT"                             /* up to 1.1.555 there was one copy, in here: still read */
#define OLD_  MOUNT "/PUCK/SEED.TXT"                       /* where it was before 1.1.458: still read too */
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

/* The copies: each wallet in a file of its own. One is written under another name, read back from the card and only then given its own, so a card that is pulled out or a power that goes harms none of those that are there */
#define COPIES DIR_ "/WALLETS"
#define NEW_ COPIES "/NEW.TMP"
static char io[512];                                        /* what is read and written goes through here and not through memory of the system, so it can be wiped */
static void path_of(char p[64], const char *file) { if (file[0] == '/') snprintf(p, 64, "%s", strchr(file + 1, '/') ? OLD_ : FILE_); else snprintf(p, 64, COPIES "/%s", file); }
static bool get(const char *path, char *text, size_t cap) {
    FILE *f = fopen(path, "r"); if (!f) return false; setvbuf(f, io, _IOFBF, sizeof io); const size_t n = fread(text, 1, cap - 1, f); const bool ok = !ferror(f); text[n] = 0; fclose(f); memzero(io, sizeof io); return ok && n;
}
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
static bool ours(const char *n) { const size_t k = strlen(n); return n[0] != '.' && k > 4 && k < CARD_FILE && !strcasecmp(n + k - 4, ".TXT"); }
static int numbered(const char *n) { int v = 0, end = 0; return sscanf(n, "WALLET%2d.TXT%n", &v, &end) == 1 && !n[end] ? v : 100; }
static int by_number(const void *a, const void *b) { const char *const x = ((const card_copy *)a)->file, *const y = ((const card_copy *)b)->file; const int d = numbered(x) - numbered(y); return d ? d : strcmp(x, y); }
int card_copies(card_copy *c, int most) {
    int n = 0; if (!mounted) return 0; static const char *const old[] = { "/SEED.TXT", "/PUCK/SEED.TXT" }; struct stat st; char p[64];
    for (int i = 0; i < 2 && n < most; i++) { path_of(p, old[i]); if (!stat(p, &st)) snprintf(c[n++].file, CARD_FILE, "%s", old[i]); }
    const int first = n; DIR *const d = opendir(COPIES); if (d) { struct dirent *e; while (n < most && (e = readdir(d))) if (e->d_type != DT_DIR && ours(e->d_name)) snprintf(c[n++].file, CARD_FILE, "%s", e->d_name); closedir(d); }
    qsort(c + first, (size_t)(n - first), sizeof *c, by_number); static EXT_RAM_BSS_ATTR char text[COPY_TEXT];
    for (int i = 0; i < n; i++) { path_of(p, c[i].file); c[i].name[0] = c[i].day[0] = 0; c[i].lock = get(p, text, sizeof text) ? copy_about(text, c[i].name, c[i].day) : COPY_BROKEN; } memzero(text, sizeof text); return n;
}
bool card_copy_read(const card_copy *c, char *text, size_t cap) { char p[64]; path_of(p, c->file); return mounted && get(p, text, cap); }
bool card_copy_add(const char *text) {
    if (!mounted) return false; mkdir(DIR_, 0775); mkdir(COPIES, 0775); if (!wipe_one(NEW_)) return false; char to[64]; struct stat st; int k = 1; do snprintf(to, sizeof to, COPIES "/WALLET%02d.TXT", k); while (!stat(to, &st) && ++k < 100); if (k == 100) return false;
    FILE *const f = fopen(NEW_, "w"); if (!f) return false; setvbuf(f, io, _IOFBF, sizeof io); bool ok = fputs(text, f) >= 0 && fflush(f) == 0 && fsync(fileno(f)) == 0; ok &= fclose(f) == 0; memzero(io, sizeof io);
    static EXT_RAM_BSS_ATTR char back[COPY_TEXT]; ok = ok && get(NEW_, back, sizeof back) && !strcmp(back, text); memzero(back, sizeof back); ok = ok && !rename(NEW_, to); if (!ok) wipe_one(NEW_); return ok;
}
bool card_copy_wipe(const card_copy *c) { char p[64]; path_of(p, c->file); return mounted && wipe_one(p); }
bool card_copies_any(void) { static EXT_RAM_BSS_ATTR card_copy one; return card_copies(&one, 1) > 0; }

/* A fresh FAT file system on the whole card (after every copy has been overwritten). */
bool sd_format(void) {
    TAKE(); if (!mounted || !card) { GIVE(); return false; }
    static EXT_RAM_BSS_ATTR card_copy all[8]; for (int n; (n = card_copies(all, 8)) > 0;) { bool gone = true; for (int i = 0; i < n; i++) gone &= card_copy_wipe(&all[i]); if (!gone) break; } wipe_one(NEW_); crash_long(true);                    /* a big card takes a while */
    const bool ok = esp_vfs_fat_sdcard_format(MOUNT, card) == ESP_OK; crash_long(false); GIVE(); return ok;
}
