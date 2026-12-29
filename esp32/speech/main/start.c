/*
 * start.c - the speech test starts, and goes back to Jonemo.
 *
 * This program stands apart because the recognizer needs nearly all of the memory, and because its licence, GPL-3.0, wants the whole program that it is in under the same one (README.md). Whatever
 * happens, the next start is Jonemo's again: this program never says that it runs well, so the bootloader goes back to the one before it, and Jonemo's own entry there is never touched.
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "lvgl.h"
#include "boards.h"
#include "boardver.h"
#include "crash.h"
#include "display.h"
#include "hear.h"
#include "speech.h"
#include "touch.h"
#include "ui.h"

bool ui_lights(void) { return false; }                      /* what touch.c and display.c ask of Jonemo's own program */
static void away(void);
void crash_stop(const char *what) { ESP_LOGE("speech", "%s", what); away(); for (;;) { } }
static uint32_t ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }
static void away(void) {                                    /* back to Jonemo */
    display_backlight(0); esp_ota_mark_app_invalid_rollback_and_reboot(); const esp_partition_t *jonemo = esp_ota_get_next_update_partition(NULL); if (jonemo) esp_ota_set_boot_partition(jonemo); esp_restart();   /* the second way, should the first one come back */
}

void app_main(void) {
    board_find(); settings_load(); lv_init(); lv_tick_set_cb(ms); display_start(setting_screen() ? setting_screen() : 1); display_set_angle(board_angle(setting_int(board->turn_key, 0))); touch_start();
    speech_ui(away); for (lv_indev_t *in = NULL; (in = lv_indev_get_next(in));) speech_touch(in); display_backlight(setting_brightness()); for (int i = 0; i < 5; i++) { lv_timer_handler(); vTaskDelay(pdMS_TO_TICKS(20)); }
    hear_begin(setting_mic());
    for (bool up = false;;) {
        if (!up && hear_now() != HEAR_THINKS) { up = true; speech_ready(); }
        const uint32_t wait = lv_timer_handler(); vTaskDelay(pdMS_TO_TICKS(wait < 1 ? 1 : wait > 30 ? 30 : wait));
    }
}
