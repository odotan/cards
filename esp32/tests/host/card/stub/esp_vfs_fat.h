#pragma once
#include <stdint.h>
#include <stdbool.h>
typedef int esp_err_t;
#define ESP_OK 0
#define ESP_FAIL -1
#define ESP_ERR_TIMEOUT 0x107
typedef struct { int id; } sdmmc_card_t;
typedef struct { int max_freq_khz; } sdmmc_host_t;
typedef struct { int width, clk, cmd, d0, flags; } sdmmc_slot_config_t;
typedef struct { bool format_if_mount_failed; int max_files, allocation_unit_size; } esp_vfs_fat_sdmmc_mount_config_t;
#define SDMMC_HOST_DEFAULT() { 0 }
#define SDMMC_SLOT_CONFIG_DEFAULT() { 0 }
#define SDMMC_FREQ_DEFAULT 20000
#define SDMMC_SLOT_FLAG_INTERNAL_PULLUP 1
static sdmmc_card_t the_card;
static esp_err_t esp_vfs_fat_sdmmc_mount(const char *p, sdmmc_host_t *h, sdmmc_slot_config_t *s, esp_vfs_fat_sdmmc_mount_config_t *m, sdmmc_card_t **c) { if (card_odd) return ESP_FAIL; if (!card_in) return ESP_ERR_TIMEOUT; *c = &the_card; return ESP_OK; }
static esp_err_t sdmmc_get_status(sdmmc_card_t *c) { return card_in ? ESP_OK : ESP_ERR_TIMEOUT; }
static void esp_vfs_fat_sdcard_unmount(const char *p, sdmmc_card_t *c) {}
static esp_err_t esp_vfs_fat_info(const char *p, uint64_t *a, uint64_t *b) { return ESP_FAIL; }
static esp_err_t esp_vfs_fat_sdcard_format(const char *p, sdmmc_card_t *c) { return ESP_OK; }
static const char *esp_err_to_name(esp_err_t e) { return "none"; }
