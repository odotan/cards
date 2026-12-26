/* recfile.c - see recfile.h */
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "esp_attr.h"
#include "recfile.h"

static void put32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> 8 * i); }
static uint32_t get32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
#define JUNK 36                                             /* where it begins, right after the format */
#define OURS (JUNK + 8)                                     /* "JNMO", a version, the colour, the flags, the loudest sample, whether there is a shape, the shape */
static void head_make(uint8_t h[REC_HEAD], const rec_info *r) {
    memset(h, 0, REC_HEAD); const uint32_t bytes = 2 * r->samples;
    memcpy(h, "RIFF", 4); put32(h + 4, REC_HEAD - 8 + bytes); memcpy(h + 8, "WAVEfmt ", 8); put32(h + 16, 16); h[20] = 1; h[22] = 1; put32(h + 24, REC_RATE); put32(h + 28, 2 * REC_RATE); h[32] = 2; h[34] = 16;
    memcpy(h + JUNK, "JUNK", 4); put32(h + JUNK + 4, REC_HEAD - 8 - OURS);
    uint8_t *o = h + OURS; memcpy(o, "JNMO", 4); o[4] = 1; o[5] = r->tint; o[6] = r->flags; o[7] = r->shaped; o[8] = (uint8_t)r->peak; o[9] = (uint8_t)(r->peak >> 8); memcpy(o + 10, r->shape, REC_BARS);
    memcpy(h + REC_HEAD - 8, "data", 4); put32(h + REC_HEAD - 4, bytes);
}
bool rec_head_write(FILE *f, const rec_info *r) {
    static EXT_RAM_BSS_ATTR uint8_t h[REC_HEAD]; head_make(h, r);
    return fseek(f, 0, SEEK_SET) == 0 && fwrite(h, 1, REC_HEAD, f) == REC_HEAD && fseek(f, 0, SEEK_END) == 0;
}

/* ---- names ---- */
void rec_path(char out[64], const char *name) { snprintf(out, 64, "%s/%s", REC_DIR, name); }
bool rec_name_read(const char *n, struct tm *t, bool *unsure) {
    struct tm q = { .tm_isdst = -1 }; if (strlen(n) < 19 || strlen(n) >= REC_NAME) return false;
    for (int i = 0; i < 15; i++) if (i == 8 ? n[i] != '-' : n[i] < '0' || n[i] > '9') return false;
    #define NUM(at, len) ({ int v = 0; for (int i = at; i < (at) + (len); i++) v = 10 * v + n[i] - '0'; v; })
    q.tm_year = NUM(0, 4) - 1900; q.tm_mon = NUM(4, 2) - 1; q.tm_mday = NUM(6, 2); q.tm_hour = NUM(9, 2); q.tm_min = NUM(11, 2); q.tm_sec = NUM(13, 2);
    if (q.tm_year < 70 || q.tm_mon < 0 || q.tm_mon > 11 || q.tm_mday < 1 || q.tm_mday > 31 || q.tm_hour > 23 || q.tm_min > 59 || q.tm_sec > 60) return false;
    const char *p = n + 15; const bool Q = *p == 'Q'; p += Q; if (*p == '-') { p++; if (*p < '0' || *p > '9') return false; while (*p >= '0' && *p <= '9') p++; }
    if (strcmp(p, ".WAV") && strcmp(p, ".wav")) return false;
    if (t) *t = q; if (unsure) *unsure = Q; return true;
}
static bool there(const char *name) { char p[64]; struct stat st; rec_path(p, name); return stat(p, &st) == 0; }
void rec_name(char out[REC_NAME], const struct tm *t, bool unsure) {
    char d[24]; strftime(d, sizeof d, "%Y%m%d-%H%M%S", t);
    for (int k = 1; k < 100; k++) { if (k == 1) snprintf(out, REC_NAME, "%.15s%s.WAV", d, unsure ? "Q" : ""); else snprintf(out, REC_NAME, "%.15s%s-%d.WAV", d, unsure ? "Q" : "", k); if (!there(out)) return; }
}

/* ---- one file ---- */
bool rec_read(const char *name, rec_info *r) {
    memset(r, 0, sizeof *r); if (!rec_name_read(name, &r->when, &r->unsure)) return false; snprintf(r->name, sizeof r->name, "%s", name);
    char p[64]; struct stat st; rec_path(p, name); if (stat(p, &st) != 0 || st.st_size < REC_HEAD) return false;
    static EXT_RAM_BSS_ATTR uint8_t h[REC_HEAD]; FILE *f = fopen(p, "rb"); if (!f) return false; const bool ok = fread(h, 1, REC_HEAD, f) == REC_HEAD; fclose(f);
    if (!ok || memcmp(h, "RIFF", 4) || memcmp(h + 8, "WAVE", 4) || memcmp(h + OURS, "JNMO", 4) || memcmp(h + REC_HEAD - 8, "data", 4)) return false;
    const uint8_t *o = h + OURS; r->tint = o[5]; r->flags = o[6]; r->shaped = o[7]; r->peak = (uint16_t)(o[8] | o[9] << 8); memcpy(r->shape, o + 10, REC_BARS);
    const uint32_t bytes = get32(h + REC_HEAD - 4), real = ((uint32_t)st.st_size - REC_HEAD) & ~1u; r->samples = real / 2;
    if (bytes != real) { r->shaped = false; f = fopen(p, "r+b"); if (f) { rec_head_write(f, r); fflush(f); fclose(f); } }   /* the power went in the middle: the head is put right, once */
    return r->samples > 0;
}
bool rec_shape(rec_info *r) {
    if (r->shaped) return true;
    char p[64]; rec_path(p, r->name); FILE *f = fopen(p, "r+b"); if (!f) return false; static EXT_RAM_BSS_ATTR int16_t b[1024]; int most[REC_BARS], peak = 1;
    for (int k = 0; k < REC_BARS; k++) {
        most[k] = 0; const uint32_t part = r->samples / REC_BARS;
        for (int j = 0; j < 3; j++) {                       /* three short pieces of each part */
            const uint32_t at = (uint32_t)(((uint64_t)r->samples * k) / REC_BARS) + part * j / 3; if (fseek(f, REC_HEAD + 2L * at, SEEK_SET)) break;
            const int n = (int)fread(b, 2, 1024, f); for (int i = 0; i < n; i++) { const int a = abs(b[i]); if (a > most[k]) most[k] = a; }
        }
        if (most[k] > peak) peak = most[k];
    }
    if (peak > 32767) peak = 32767; if (r->peak < peak) r->peak = (uint16_t)peak; for (int k = 0; k < REC_BARS; k++) r->shape[k] = (uint8_t)(most[k] * 255 / peak); r->shaped = true;
    const bool ok = rec_head_write(f, r) && fflush(f) == 0; fclose(f); return ok;
}
bool rec_delete(const char *name) { if (!rec_name_read(name, NULL, NULL)) return false; char p[64]; rec_path(p, name); return remove(p) == 0; }
bool rec_move(char name[REC_NAME], int64_t by) {
    struct tm t; bool q; if (!rec_name_read(name, &t, &q)) return false; const time_t s = mktime(&t) + (time_t)by; localtime_r(&s, &t);
    char to[REC_NAME], a[64], b[64]; rec_name(to, &t, false); rec_path(a, name); rec_path(b, to); if (rename(a, b) != 0) return false; strcpy(name, to); return true;
}

/* ---- the folder ---- */
#define MOST 2000                                           /* more than that, and the oldest are left out of the list; they stay on the card */
static char (*list)[REC_NAME]; static int list_n, list_room;
static int newer_first(const void *a, const void *b) { const int c = strncmp(b, a, 15); return c ? c : (int)strlen(b) - (int)strlen(a); }   /* a name begins with its time; of two in one second the longer one is the later */
int rec_index(void) {
    list_n = 0; DIR *d = opendir(REC_DIR); if (!d) return 0; struct dirent *e;
    while ((e = readdir(d))) {
        if (!rec_name_read(e->d_name, NULL, NULL)) continue;
        if (list_n == list_room) { if (list_room >= MOST) { int old = 0; for (int i = 1; i < list_n; i++) if (newer_first(list[old], list[i]) < 0) old = i; if (newer_first(list[old], e->d_name) > 0) strcpy(list[old], e->d_name); continue; }
            void *p = realloc(list, (size_t)(list_room + 100) * REC_NAME); if (!p) break; list = p; list_room += 100; }
        strcpy(list[list_n++], e->d_name);
    }
    closedir(d); if (list_n) qsort(list, (size_t)list_n, REC_NAME, newer_first); return list_n;
}
int rec_count(void) { return list_n; }
const char *rec_at(int i) { return i >= 0 && i < list_n ? list[i] : NULL; }
