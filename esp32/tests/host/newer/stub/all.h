/* what main/newer.c needs of the chip, for load.c */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define pdMS_TO_TICKS(x) (x)
#define pdPASS 1
#define portNUM_PROCESSORS 2
#define portMUX_INITIALIZER_UNLOCKED 0
#define portENTER_CRITICAL(x)
#define portEXIT_CRITICAL(x)
#define MALLOC_CAP_SPIRAM 0
#define MALLOC_CAP_INTERNAL 1
#define ESP_OK 0
#define ESP_FAIL -1
#define heap_caps_get_minimum_free_size(c) 0
#define heap_caps_get_largest_free_block(c) 0
size_t heap_caps_get_free_size(int c);
#define ESP_LOGI(...)
typedef int portMUX_TYPE; typedef uint32_t TickType_t; typedef int esp_err_t;
void vTaskDelay(int ms); void vTaskDelete(void *x); TickType_t xTaskGetTickCount(void); int xTaskCreatePinnedToCore(void (*f)(void *), const char *n, int s, void *a, int p, void *h, int c); int64_t esp_timer_get_time(void); void *heap_caps_malloc(size_t n, int c);
typedef struct { uint32_t address, size; } esp_partition_t; esp_err_t esp_partition_erase_range(const esp_partition_t *p, size_t at, size_t n); esp_err_t esp_partition_write(const esp_partition_t *p, size_t at, const void *b, size_t n);
#define ESP_APP_DESC_MAGIC_WORD 0xABCD5432u
typedef struct { uint32_t magic_word, a[3]; char version[32], project_name[32]; uint8_t rest[176]; } esp_app_desc_t; typedef int esp_ota_img_states_t; enum { ESP_OTA_IMG_PENDING_VERIFY = 1 };
const esp_partition_t *esp_ota_get_next_update_partition(void *x), *esp_ota_get_running_partition(void); esp_err_t esp_ota_get_partition_description(const esp_partition_t *p, esp_app_desc_t *d); esp_err_t esp_ota_get_state_partition(const esp_partition_t *p, esp_ota_img_states_t *s); esp_err_t esp_ota_set_boot_partition(const esp_partition_t *p); void esp_restart(void); int esp_ota_mark_app_valid_cancel_rollback(void);
typedef struct { uint32_t offset, size; } esp_partition_pos_t; typedef struct { int x; } esp_image_metadata_t; enum { ESP_IMAGE_VERIFY }; esp_err_t esp_image_verify(int how, const esp_partition_pos_t *p, esp_image_metadata_t *m);
typedef void *esp_http_client_handle_t; enum { HTTP_EVENT_ON_HEADER, HTTP_METHOD_POST }; typedef struct { int event_id; char *header_key, *header_value; } esp_http_client_event_t;
typedef struct { const char *url, *user_agent; int method, timeout_ms, buffer_size, buffer_size_tx; void *crt_bundle_attach; bool disable_auto_redirect; esp_err_t (*event_handler)(esp_http_client_event_t *e); } esp_http_client_config_t; extern int esp_crt_bundle_attach;
enum { HTTP_TRANSPORT_OVER_TCP = 1, HTTP_TRANSPORT_OVER_SSL }; int esp_http_client_set_redirection(void *h), esp_http_client_get_transport_type(void *h); esp_http_client_handle_t esp_http_client_init(const esp_http_client_config_t *c); void esp_http_client_set_header(void *h, const char *k, const char *v); int esp_http_client_open(void *h, int n); int64_t esp_http_client_fetch_headers(void *h); int esp_http_client_get_status_code(void *h); int esp_http_client_read(void *h, char *b, int n); int esp_http_client_write(void *h, const char *b, int n); void esp_http_client_close(void *h); void esp_http_client_cleanup(void *h);
