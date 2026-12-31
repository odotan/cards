#pragma once
#include <stdbool.h>
#include <stddef.h>
/* cardcopy.c: the text of one wallet's copy on an SD card. Lines that start with # say what it is; then either the words and under them the passphrase, or one line that pin.c locked (card_shut) */
typedef enum { COPY_OPEN, COPY_PIN, COPY_PASSWORD, COPY_BROKEN } copy_lock;   /* BROKEN: neither, or made by a newer Jonemo */
#define COPY_NAME 32
#define COPY_DAY 12                                         /* 2026-12-31 */
#define COPY_TEXT 1700
bool copy_make(char *out, size_t cap, const char *name, const char *day, const char *body);   /* day: "" when the time isn't known */
bool copy_plain(char *out, size_t cap, const char *words, const char *pass);                  /* the body of one that isn't locked */
copy_lock copy_about(const char *text, char name[COPY_NAME], char day[COPY_DAY]);             /* name, day: "" where it says none */
bool copy_read(const char *text, char *words, size_t wcap, char *pass, size_t pcap);           /* of one that isn't locked */
