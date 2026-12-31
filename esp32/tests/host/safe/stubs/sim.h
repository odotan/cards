#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef int esp_err_t; 
#define ESP_OK 0
typedef struct { uint32_t address, size; int k; } esp_partition_t; typedef struct { uint32_t offset, size; } esp_partition_pos_t;
typedef struct { char version[32], project_name[32]; } esp_app_desc_t; typedef struct { int x; } esp_image_metadata_t;
enum { ESP_IMAGE_VERIFY_SILENT };
const esp_partition_t *esp_ota_get_next_update_partition(const esp_partition_t *p); const esp_partition_t *esp_ota_get_running_partition(void);
esp_err_t esp_ota_get_partition_description(const esp_partition_t *p, esp_app_desc_t *d); esp_err_t esp_image_verify(int m, const esp_partition_pos_t *a, esp_image_metadata_t *o);
esp_err_t esp_ota_set_boot_partition(const esp_partition_t *p); esp_err_t esp_ota_mark_app_valid_cancel_rollback(void); void esp_restart(void);
