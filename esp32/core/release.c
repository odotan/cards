#include <stdio.h>
#include <string.h>
#include "release.h"
#include "release_key.h"
#include "ed25519-donna/ed25519.h"

static const uint8_t KEY[32] = RELEASE_KEY;

/* The value of one of the few words we look for, as it stands between its quotes: no escapes, nothing nested. Anything else is refused */
static bool word_of(const char *json, const char *name, char *out, size_t cap) {
    char k[24]; snprintf(k, sizeof k, "\"%s\"", name); const char *p = strstr(json, k); if (!p) return false;
    p += strlen(k); while (*p == ' ') p++; if (*p++ != ':') return false; while (*p == ' ') p++; if (*p++ != '"') return false;
    size_t n = 0; for (; p[n] && p[n] != '"'; n++) if (p[n] == '\\' || (unsigned char)p[n] < 0x20 || n + 1 >= cap) return false;
    if (p[n] != '"' || !n) return false;
    memcpy(out, p, n); out[n] = 0; return true;
}
static bool bytes_of(const char *hex, uint8_t *out, size_t n) {
    if (strlen(hex) != 2 * n) return false;
    for (size_t i = 0; i < 2 * n; i++) { const char c = hex[i]; const int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; if (v < 0) return false; if (i & 1) out[i / 2] |= (uint8_t)v; else out[i / 2] = (uint8_t)(v << 4); }
    return true;
}
long release_number(const char *v) {
    long n[3] = { 0 }; for (int i = 0; i < 3; i++) { int d = 0; for (; *v >= '0' && *v <= '9'; v++) { if (++d > 5) return 0; n[i] = n[i] * 10 + (*v - '0'); } if (!d || *v != (i < 2 ? '.' : 0)) return 0; if (i < 2) v++; }
    if (n[0] > 200 || n[1] > 999 || n[2] > 9999) return 0;
    return n[0] * 10000000 + n[1] * 10000 + n[2];   /* fits the 32 bits a long has on the puck */
}
void release_words(long n, char *out, size_t cap) { snprintf(out, cap, "%ld.%ld.%ld", n / 10000000, n / 10000 % 1000, n % 10000); }
bool release_newer(const char *v, const char *than) { const long a = release_number(v), b = release_number(than); return a > 0 && b > 0 && a > b; }
bool release_read(const char *json, release_t *r) {
    memset(r, 0, sizeof *r); char h[130], name[64];
    if (!word_of(json, "version", r->version, sizeof r->version) || !release_number(r->version)) return false;
    snprintf(name, sizeof name, "jonemo-" RELEASE_BOARD "-v%s.bin", r->version);   /* our files have one form of name, so no name can lead anywhere else */
    if (!word_of(json, "file", r->file, sizeof r->file) || strcmp(r->file, name)) return false;
    if (!word_of(json, "sha256", h, sizeof h) || !bytes_of(h, r->sha, 32)) return false;
    const char *q = strstr(json, "\"sig\""); r->no_sig = !q; if (q) { q += 5; while (*q == ' ' || *q == ':') q++; r->no_sig = q[0] == '"' && q[1] == '"'; }
    r->has_sig = word_of(json, "sig", h, sizeof h) && bytes_of(h, r->sig, 64);
    if (!word_of(json, "signed", r->when, sizeof r->when) || !word_of(json, "signed_sig", h, sizeof h) || !bytes_of(h, r->when_sig, 64)) r->when[0] = 0; return true;
}
int release_text(const release_t *r, char *out, size_t cap) {
    char h[65]; for (int i = 0; i < 32; i++) snprintf(h + 2 * i, 3, "%02x", r->sha[i]);
    const int n = snprintf(out, cap, "Jonemo software\n" RELEASE_BOARD "\n%s\n%s\n", r->version, h); return n > 0 && (size_t)n < cap ? n : 0;
}
bool release_key_there(void) { uint8_t any = 0; for (int i = 0; i < 32; i++) any |= KEY[i]; return any != 0; }
bool release_signed_by(const release_t *r, const uint8_t key[32]) { char t[128]; const int n = release_text(r, t, sizeof t); return n && r->has_sig && ed25519_sign_open((const uint8_t *)t, (size_t)n, key, r->sig) == 0; }
bool release_ours(const release_t *r) { return release_key_there() && release_signed_by(r, KEY); }
static int64_t seconds_of(const char *t) {                  /* "2026-12-30T04:05:12Z", exactly so; 0: it is none */
    static const char form[] = "dddd-dd-ddTdd:dd:ddZ"; int v[6] = { 0 }, k = 0; if (strlen(t) != sizeof form - 1) return 0;
    for (int i = 0; form[i]; i++) if (form[i] == 'd') { if (t[i] < '0' || t[i] > '9') return 0; v[k] = v[k] * 10 + (t[i] - '0'); } else { if (t[i] != form[i]) return 0; k++; }
    static const uint8_t days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; const bool leap = v[0] % 4 == 0 && (v[0] % 100 || v[0] % 400 == 0); if (v[0] < 2026 || v[1] < 1 || v[1] > 12 || v[2] < 1 || v[2] > days[v[1] - 1] + (leap && v[1] == 2) || v[3] > 23 || v[4] > 59 || v[5] > 59) return 0;
    const int y = v[1] <= 2 ? v[0] - 1 : v[0]; const int64_t d = 365LL * y + y / 4 - y / 100 + y / 400 + (153 * (v[1] + (v[1] > 2 ? -3 : 9)) + 2) / 5 + v[2] - 1 - 719468; return d * 86400 + v[3] * 3600 + v[4] * 60 + v[5];
}
int64_t release_when_by(const release_t *r, const uint8_t key[32]) {
    char t[160]; int n = release_text(r, t, sizeof t); if (!n || !r->when[0]) return 0; const int m = snprintf(t + n, sizeof t - n, "signed %s\n", r->when); if (m <= 0 || (size_t)m >= sizeof t - n) return 0;
    return ed25519_sign_open((const uint8_t *)t, (size_t)(n + m), key, r->when_sig) == 0 ? seconds_of(r->when) : 0;
}
int64_t release_when(const release_t *r) { return release_key_there() ? release_when_by(r, KEY) : 0; }
