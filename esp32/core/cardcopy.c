#include "cardcopy.h"
#include <stdio.h>
#include <string.h>
#include "pin.h"
static const char NAME[] = "# Jonemo wallet: ", DAY[] = "# Saved: ";
static const char *body_of(const char *t) { for (;;) { t += strspn(t, "\r\n"); if (*t != '#') return t; t = strchr(t, '\n'); if (!t) return ""; } }
static void after(const char *text, const char *what, char *out, size_t cap) {
    out[0] = 0; const char *const end = body_of(text), *p = strstr(text, what); if (!p || p >= end || (p > text && p[-1] != '\n')) return;
    p += strlen(what); const size_t n = strcspn(p, "\r\n"); if (n >= cap) return; for (size_t i = 0; i < n; i++) if (p[i] < ' ' || p[i] > '~') return;
    memcpy(out, p, n); out[n] = 0;
}
bool copy_make(char *out, size_t cap, const char *name, const char *day, const char *body) {
    const int n = snprintf(out, cap, "%s%s\n%s%s%s%s", NAME, name, day[0] ? DAY : "", day, day[0] ? "\n" : "", body); return n > 0 && (size_t)n < cap;
}
bool copy_plain(char *out, size_t cap, const char *words, const char *pass) {
    const int n = snprintf(out, cap, "# Not locked: whoever has these words has the coins. Keep this card as safe as the paper.\n%s\n%s\n", words, pass ? pass : ""); return n > 0 && (size_t)n < cap;
}
copy_lock copy_about(const char *text, char name[COPY_NAME], char day[COPY_DAY]) {
    after(text, NAME, name, COPY_NAME); after(text, DAY, day, COPY_DAY); card_kind k; const char *p = body_of(text); if (card_locked(p, &k)) return k == CARD_PIN ? COPY_PIN : COPY_PASSWORD;
    int words = 0; while (*p && *p != '\r' && *p != '\n') { const size_t n = strspn(p, "abcdefghijklmnopqrstuvwxyz"); if (!n) return COPY_BROKEN; words++; p += n; p += strspn(p, " \t"); }
    return words >= 12 && words <= 24 && words % 3 == 0 ? COPY_OPEN : COPY_BROKEN;
}
bool copy_read(const char *text, char *words, size_t wcap, char *pass, size_t pcap) {   /* every sign of the passphrase counts, a space at its end too: only the end of the line goes */
    const char *p = body_of(text); size_t n = strcspn(p, "\r\n"), m = n; while (m && (p[m - 1] == ' ' || p[m - 1] == '\t')) m--; words[0] = pass[0] = 0; if (!m || m >= wcap) return false;
    const char *q = p + n; if (*q == '\r') q++; if (*q == '\n') q++; const size_t k = strcspn(q, "\r\n"); if (k >= pcap) return false;
    memcpy(words, p, m); words[m] = 0; memcpy(pass, q, k); pass[k] = 0; return true;
}
