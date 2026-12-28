#include "net.h"
#include <string.h>
#include "nvs.h"
/* The one Wi-Fi network Jonemo knows. Apart from net.c, because the small Jonemo's main program shows its name and has no Wi-Fi in it */
bool net_known(char *name, size_t cap) {
    char n[33] = ""; size_t len = sizeof n; nvs_handle_t h; if (nvs_open("net", NVS_READONLY, &h) != ESP_OK) return false;
    const bool ok = nvs_get_str(h, "ssid", n, &len) == ESP_OK && n[0]; nvs_close(h); if (ok && name) strlcpy(name, n, cap); return ok;
}
bool net_save(const char *name, const char *pass) {
    nvs_handle_t h; if (nvs_open("net", NVS_READWRITE, &h) != ESP_OK) return false;
    const bool ok = nvs_set_str(h, "ssid", name) == ESP_OK && nvs_set_str(h, "pass", pass) == ESP_OK && nvs_commit(h) == ESP_OK; nvs_close(h); return ok;
}
void net_forget(void) { nvs_handle_t h; if (nvs_open("net", NVS_READWRITE, &h) != ESP_OK) return; nvs_erase_all(h); nvs_commit(h); nvs_close(h); }
