/*
 * Puck firmware - the offline signer for the Phrase to seed wallet.
 *
 * It hears the payment from the online phone as sound, shows what the payment does, and on a long press signs it and
 * shows the signed payment as QR codes for the phone to scan and send. The offline build (sdkconfig.offline) has no
 * Wi-Fi or Bluetooth code at all. The other one joins a Wi-Fi only to look for a new version and take it (newer.c),
 * and has a small network of its own while one of two screens is open (update.c); the rest of the time Wi-Fi is off.
 */
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "bootloader_random.h"
#include "esp_log.h"
#include "lvgl.h"
#include "display.h"
#include "touch.h"
#include "sdcard.h"
#include "crash.h"
#include "safe.h"
#include "ui.h"
#include "boardver.h"
#include "hear.h"
#include "version.h"
#include "release.h"
#include "puck_wallet.h"
#include "boards.h"
#include <string.h>
#include "version.h"
#include "release.h"
#include "clock.h"
#include "esp_ota_ops.h"
#if CONFIG_PUCK_DEV_UPDATE || CONFIG_PUCK_AWAY
#include "newer.h"
#include "pinwork.h"
#endif

/* trezor-crypto asks the platform for random bytes (signing itself is deterministic, RFC 6979). */
/* With the radio off the chip has no noise of its own to draw from, so its noise source is on meanwhile; two may ask at once, the screen and what works beside it. */
void random_buffer(uint8_t *buf, size_t len) {
    static StaticSemaphore_t room; static SemaphoreHandle_t one; if (!one) one = xSemaphoreCreateMutexStatic(&room); xSemaphoreTake(one, portMAX_DELAY);
#if CONFIG_PUCK_DEV_UPDATE || CONFIG_PUCK_AWAY
    const bool quiet = !newer_online();
#else
    const bool quiet = true;
#endif
    if (quiet) bootloader_random_enable(); esp_fill_random(buf, len); if (quiet) bootloader_random_disable(); xSemaphoreGive(one);
}

/* trezor-crypto calls this if it detects a fault (for example a glitch during a check): stop at once. */
void tc_fault_handler(const char *msg) { ESP_LOGE("puck", "crypto fault: %s", msg); abort(); }

static uint32_t ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }

/* The panel's angle, from his choice under Settings > Screen > Rotation. The small one's first files, to 1.1.460, kept it as "rot", from the panel's own way
   up: that is taken over once, so that the picture stays the way he had it. */
static int rotation(void) {
    int chosen = setting_int(board->turn_key, -1), before;
    if (chosen < 0 && strcmp(board->turn_key, "rot") && (before = setting_int("rot", -1)) >= 0) setting_save_int(board->turn_key, chosen = (before + 360 - board->turned) % 360);
    return board_angle(chosen < 0 ? 0 : chosen);
}

void app_main(void) {
    ESP_LOGI("puck", "Jonemo firmware v%s", PUCK_VERSION);
    settings_load();                                      /* which screen settings and microphone, if chosen */
#if !UPDATER
    safe_start();                                         /* it keeps crashing: back to the version before, or a page that offers to reset the settings */
#endif
    board_find();                                         /* what it runs on: boards.c */
    clock_start();                                        /* from the time saved last or the hour of this build */
    crash_start();                                        /* why the last run ended, and from here on a watch on this one */
    if (hear_fell() && crash_fresh()) setting_save_int("hear_one", (int)release_number(PUCK_VERSION));   /* it stopped while both cores were reading what was spoken: in this version only one does from now on */
    lv_init();
    lv_tick_set_cb(ms);
    display_start(setting_screen() ? setting_screen() : 1);
    display_set_angle(rotation());
    display_backlight(setting_brightness()); if (ui_dark()) display_sleep(2);   /* the light chosen last time; a start in the dark is asleep, so that a touch brings that light */
    settings_button_start();                              /* BOOT held 3 s: set up again */
    touch_start();
    payment_memory(signed_load, signed_save);
    big_room_start();                                     /* before anything else can lie in the middle of it */
    sd_mount();
#if !UPDATER
    if (safe_asks()) ui_safe(); else
#endif
    if (!board_has(HAS_VERSIONS) || (setting_screen() && setting_mic())) ui_start();
    else ui_setup();                                      /* first start: pick the screen and microphone by sight */
    bool kept = false; const uint32_t began = ms();
#if UPDATER
    kept = true; esp_ota_mark_app_valid_cancel_rollback();   /* it has to be the one that starts from the moment it writes over the other */
#elif CONFIG_PUCK_AWAY
    if (newer_proven()) esp_ota_mark_app_valid_cancel_rollback();
#endif
    for (;;) {
        if (!kept && ms() - began > 8000) { kept = true;    /* it has run for a while: keep this version (a restart before this goes back to the one before) */
#if CONFIG_PUCK_DEV_UPDATE || CONFIG_PUCK_AWAY
            newer_started();
#else
            esp_ota_mark_app_valid_cancel_rollback();
#endif
        }
        crash_watch(); ui_poll();
#if !UPDATER
        safe_poll(ms());
#endif
        uint32_t wait = lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(wait < 1 ? 1 : wait > 30 ? 30 : wait));
    }
}
