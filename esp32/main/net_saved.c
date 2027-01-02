#include "net.h"
#include <stdlib.h>
#include <string.h>
#include "nvs.h"
/* The Wi-Fi networks Jonemo knows: the one it joins, "ssid" and "pass", and every one that it was ever let into, "all", the last one first. Apart from net.c, because the small puck's main program shows its name and has no Wi-Fi in it */
#define NETS 10                                             /* so many passwords are kept; the one that was used longest ago goes first */
typedef struct { char name[33], pass[65]; } kept_t;
static int all_read(nvs_handle_t h, kept_t *k) {            /* how many there are; a version that knew one only left no list */
    size_t n = NETS * sizeof *k; memset(k, 0, n); if (nvs_get_blob(h, "all", k, &n) == ESP_OK) return (int)(n / sizeof *k);
    size_t a = sizeof k->name, b = sizeof k->pass; if (nvs_get_str(h, "ssid", k->name, &a) != ESP_OK || !k->name[0]) return 0; if (nvs_get_str(h, "pass", k->pass, &b) != ESP_OK) k->pass[0] = 0; return 1;
}
static void drop(kept_t *k) { if (k) memset(k, 0, NETS * sizeof *k); free(k); }
bool net_known(char *name, size_t cap) {
    char n[33] = ""; size_t len = sizeof n; nvs_handle_t h; if (nvs_open("net", NVS_READONLY, &h) != ESP_OK) return false;
    const bool ok = nvs_get_str(h, "ssid", n, &len) == ESP_OK && n[0]; nvs_close(h); if (ok && name) strlcpy(name, n, cap); return ok;
}
bool net_kept(int i, char *name, size_t cap, char *pass, size_t cap2) {
    nvs_handle_t h; if (i < 0 || nvs_open("net", NVS_READONLY, &h) != ESP_OK) return false; kept_t *const k = malloc(NETS * sizeof *k); const int n = k ? all_read(h, k) : 0; nvs_close(h);
    if (i < n) { strlcpy(name, k[i].name, cap); if (pass) strlcpy(pass, k[i].pass, cap2); } drop(k); return i < n;
}
bool net_pass(const char *name, char *pass, size_t cap) { char n[33]; for (int i = 0; net_kept(i, n, sizeof n, pass, cap); i++) if (!strcmp(n, name)) return true; if (cap) pass[0] = 0; return false; }
bool net_save(const char *name, const char *pass) {
    nvs_handle_t h; if (nvs_open("net", NVS_READWRITE, &h) != ESP_OK) return false; kept_t *const k = malloc(NETS * sizeof *k);
    if (k) {                                                /* to the front of the list, with the password that it took now */
        int n = all_read(h, k), at = 0; while (at < n && strcmp(k[at].name, name)) at++; if (at == n && n < NETS) n++; if (at >= NETS) at = NETS - 1;
        memmove(k + 1, k, at * sizeof *k); memset(k, 0, sizeof *k); strlcpy(k->name, name, sizeof k->name); strlcpy(k->pass, pass, sizeof k->pass); nvs_set_blob(h, "all", k, n * sizeof *k); drop(k);
    }
    const bool ok = nvs_set_str(h, "ssid", name) == ESP_OK && nvs_set_str(h, "pass", pass) == ESP_OK && nvs_commit(h) == ESP_OK; nvs_close(h); return ok;
}
void net_forget(void) {                                     /* the one it joins, with its password; the others stay, each to be joined again from the list */
    nvs_handle_t h; if (nvs_open("net", NVS_READWRITE, &h) != ESP_OK) return; char was[33] = ""; size_t a = sizeof was; if (nvs_get_str(h, "ssid", was, &a) != ESP_OK) was[0] = 0; kept_t *const k = malloc(NETS * sizeof *k); int n = k ? all_read(h, k) : 0;
    for (int i = 0; i < n; i++) if (!strcmp(k[i].name, was)) { memmove(k + i, k + i + 1, (n - i - 1) * sizeof *k); n--; break; } nvs_erase_all(h); if (n > 0) nvs_set_blob(h, "all", k, n * sizeof *k); drop(k); nvs_commit(h); nvs_close(h);
}
