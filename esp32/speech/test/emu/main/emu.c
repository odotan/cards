#include "driver/i2s_common.h"
#include "driver/i2s_pdm.h"
#include "driver/i2s_std.h"
#include "driver/gpio.h"
static esp_err_t said(void *to, size_t want, size_t *got);
#define i2s_channel_read(rx, to, want, got, wait) said(to, want, got)
#define i2s_new_channel(...) (rx = (void *)1, ESP_OK)
#define i2s_channel_init_std_mode(...) ESP_OK
#define i2s_channel_init_pdm_rx_mode(...) ESP_OK
#define i2s_channel_enable(...) ESP_OK
#define i2s_channel_disable(...)
#define i2s_del_channel(...)
#include "../../../main/hear.c"
#define CLIPS 0x610000                                      /* the slot that isn't running: how many, then for each: the kind, how many numbers, the numbers (24,000 a second, 16 bits) */
static const uint32_t *clip; static const int16_t *pcm24; static uint32_t left;
static esp_err_t said(void *to, size_t want, size_t *got) { int32_t *b = to; uint32_t n = want / 4; if (n > left) { n = left; enough = true; } for (uint32_t i = 0; i < n; i++) b[i] = (int32_t)(pcm24[i] / 4) << 16; pcm24 += n; left -= n; *got = n * 4; return ESP_OK; }
void app_main(void) {
    void *screen = heap_caps_malloc(360 * 360 * 4 + 60000, MALLOC_CAP_SPIRAM); void *strips = heap_caps_malloc(90000, MALLOC_CAP_INTERNAL); printf("room taken for the screen: %p %p\n", screen, strips);
    const void *p; spi_flash_mmap_handle_t h; ESP_ERROR_CHECK(spi_flash_mmap(CLIPS, 0x300000, SPI_FLASH_MMAP_DATA, &p, &h)); clip = p; const uint32_t many_ = *clip++; const int64_t t0 = esp_timer_get_time();
    hear_begin(1); while (hear_now() == HEAR_THINKS) vTaskDelay(10); printf("ready: %d after %d ms\n", hear_now(), (int)((esp_timer_get_time() - t0) / 1000));
    for (uint32_t i = 0; i < many_; i++) {
        const uint32_t k = *clip++, n = *clip++; pcm24 = (const int16_t *)clip; left = n - 2048; clip += (n + 1) / 2; uint32_t c0 = esp_cpu_get_cycle_count(); (void)c0;
        hear_listen(k); while (hear_now() == HEAR_LISTENS || hear_now() == HEAR_THINKS) vTaskDelay(10); printf("SAID %d %.2f s in %.2f s: %s\n", hear_now(), hear_spoke(), hear_took(), hear_text());
    }
    printf("least left: %u outside, %u inside\nDONE\n", (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM), (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL));
}
