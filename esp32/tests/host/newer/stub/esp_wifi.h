#pragma once
typedef struct { int rssi; } wifi_ap_record_t;
static inline int esp_wifi_sta_get_ap_info(wifi_ap_record_t *a) { return 1; }
