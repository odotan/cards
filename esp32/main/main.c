/*
 * Puck firmware - the offline signer for the Phrase to seed wallet.
 *
 * The offline build (sdkconfig.offline) never goes online: no Wi-Fi or Bluetooth code is built in.
 * The development build adds Update software (update.c): the puck's own Wi-Fi network, on only while
 * that screen is open, for loading new versions without USB. It reads the seed from its
 * SD card, hears the payment from the online phone as sound, shows what the payment does, and on
 * a long press signs it and shows the signed payment as QR codes for the phone to scan and send.
 */
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "esp_log.h"
#include "lvgl.h"
#include "display.h"
#include "touch.h"
#include "sdcard.h"
#include "crash.h"
#include "ui.h"
#include "boardver.h"
#include "version.h"
#include "clock.h"
#include "esp_ota_ops.h"

/* trezor-crypto asks the platform for random bytes (signing itself is deterministic, RFC 6979). */
void random_buffer(uint8_t *buf, size_t len) { esp_fill_random(buf, len); }

/* trezor-crypto calls this if it detects a fault (for example a glitch during a check): stop at once. */
void tc_fault_handler(const char *msg) { ESP_LOGE("puck", "crypto fault: %s", msg); abort(); }

static uint32_t ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }

void app_main(void) {
    ESP_LOGI("puck", "Puck firmware v%s", PUCK_VERSION);
    settings_load();                                      /* which screen settings and microphone, if chosen */
    clock_start();                                        /* from the time saved last or the hour of this build */
    crash_start();                                        /* why the last run ended, and from here on a watch on this one */
    lv_init();
    lv_tick_set_cb(ms);
    display_start(setting_screen() ? setting_screen() : 1);
    display_set_angle((setting_int("rot", 0) + 90) % 360);  /* the screen angle from Settings: 0 is the panel turned 90 */
    display_backlight(setting_brightness());          /* the light chosen last time */
    settings_button_start();                              /* BOOT held 3 s: set up again */
    touch_start();
    sd_mount();
    if (setting_screen() && setting_mic()) ui_start();
    else ui_setup();                                      /* first start: pick the screen and microphone by sight */
    esp_ota_mark_app_valid_cancel_rollback();             /* it started: keep this version (else the bootloader goes back) */
    for (;;) {
        crash_watch(); ui_poll();
        uint32_t wait = lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(wait < 1 ? 1 : wait > 30 ? 30 : wait));
    }
}
