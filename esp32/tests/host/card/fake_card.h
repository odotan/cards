/* A card for main/sdcard.c on a computer: a folder of its own for each run. card_in, card_odd: one is there, and one that can't be read; card_bad: what is written reads back wrong; card_cut: after so many steps that change the card the power goes (card_off) */
#pragma once
#include <dirent.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
int card_in, card_odd, card_bad, card_cut, card_steps; jmp_buf card_off;
static const char *card_at(const char *p) { static char b[4][200]; static int i; static char dir[80]; if (!dir[0]) { snprintf(dir, sizeof dir, "/tmp/card-%d", (int)getpid()); mkdir(dir, 0775); } i = (i + 1) % 4; snprintf(b[i], sizeof b[i], "%s%s", dir, !strncmp(p, "/sdcard", 7) ? p + 7 : p); return b[i]; }
static void card_step(void) { card_steps++; if (card_cut && !--card_cut) longjmp(card_off, 1); }
static FILE *card_fopen(const char *p, const char *m) { if (m[0] == 'w') card_step(); return fopen(card_at(p), m); }
static int card_fputs(const char *t, FILE *f) { char *const s = strdup(t); if (card_bad) s[strlen(s) / 2] ^= 1; const size_t n = strlen(s) / 2; int ok = fwrite(s, 1, n, f) == n; fflush(f); card_step(); ok &= fwrite(s + n, 1, strlen(s) - n, f) == strlen(s) - n; free(s); return ok ? 1 : EOF; }
static int card_stat(const char *p, struct stat *s) { return stat(card_at(p), s); }
static int card_mkdir(const char *p, mode_t m) { card_step(); return mkdir(card_at(p), m); }
static int card_remove(const char *p) { card_step(); return remove(card_at(p)); }
static int card_rename(const char *a, const char *b) { struct stat s; card_step(); return stat(card_at(b), &s) ? rename(card_at(a), card_at(b)) : -1; }   /* as FAT: never over another one */
static DIR *card_opendir(const char *p) { return opendir(card_at(p)); }
void card_empty(void) { char c[120]; snprintf(c, sizeof c, "rm -rf %s", card_at("/JONEMO")); if (system(c)) {} snprintf(c, sizeof c, "rm -rf %s", card_at("/PUCK")); if (system(c)) {} }
void card_put_file(const char *p, const char *text) { mkdir(card_at("/sdcard/JONEMO"), 0775); mkdir(card_at("/sdcard/JONEMO/WALLETS"), 0775); mkdir(card_at("/sdcard/PUCK"), 0775); FILE *f = fopen(card_at(p), "w"); fputs(text, f); fclose(f); }
bool card_get_file(const char *p, char *b, size_t n) { FILE *f = fopen(card_at(p), "r"); if (!f) return false; b[fread(b, 1, n - 1, f)] = 0; fclose(f); return true; }
#define fopen card_fopen
#define fputs card_fputs
#define stat(a, b) card_stat(a, b)
#define mkdir card_mkdir
#define remove card_remove
#define rename card_rename
#define opendir card_opendir
#include SDCARD_C   /* a copy of main/sdcard.c beside no other board.h: -DSDCARD_C=... */
#undef fopen
#undef fputs
#undef stat
#undef mkdir
#undef remove
#undef rename
#undef opendir
#undef TAG
#undef TAKE
#undef GIVE
#undef MOUNT
#undef COPIES
#undef NEW_
#undef OLD_
#undef FILE_
#undef DIR_
