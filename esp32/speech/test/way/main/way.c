#include <stdio.h>
#include <stdlib.h>
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "nvs.h"
static int count(void) { int32_t v = 0; nvs_handle_t h; nvs_open("way", NVS_READWRITE, &h); nvs_get_i32(h, "n", &v); nvs_set_i32(h, "n", v + 1); nvs_commit(h); nvs_close(h); return v; }
void app_main(void) {
    nvs_flash_init(); const esp_partition_t *own = esp_ota_get_running_partition(), *other = esp_ota_get_next_update_partition(NULL); esp_ota_img_states_t st = 99; esp_ota_get_state_partition(own, &st); const int n = count(); printf("WAY %d %s state %d\n", n, own->label, st);
    if (own->subtype == ESP_PARTITION_SUBTYPE_APP_OTA_0) {  /* Jonemo: speech_get.c speech_go() */
        if (st == ESP_OTA_IMG_PENDING_VERIFY || st == ESP_OTA_IMG_UNDEFINED) { esp_ota_mark_app_valid_cancel_rollback(); } if (n >= 8) { printf("DONE\n"); for (;;) { } }
        printf("goes: %s\n", esp_err_to_name(esp_ota_set_boot_partition(other))); esp_restart();
    }
    switch (n / 2 % 4) {                                    /* the speech test: start.c away(), a crash, a power cut, away() again */
    case 0: case 3: esp_ota_mark_app_invalid_rollback_and_reboot(); printf("BAD it came back\n"); break;
    case 1: abort(); default: esp_restart();
    }
}
