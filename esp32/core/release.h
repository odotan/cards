#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* release.c: what the puck reads about a new version, before it loads any of it (latest-jc3636w518.json, or the one of its own board), and whether that is really ours.
   {"board": "jc3636w518", "version": "1.1.679", "file": "jonemo-jc3636w518-1.1.679.bin", "sha256": "64 hex digits", "sig": "128 hex digits", "signed": "2026-12-30T04:05:12Z", "signed_sig": "128 hex digits"}
   sig: Ed25519 over release_text(), made with the key whose public half is in core/release_key.h. The file itself is checked against sha256 once it is here.
   signed: when that was, UTC; signed_sig: the same key over the same text and that time, since sig itself has to stay what the versions out there know. */
#ifdef ESP_PLATFORM
#include "sdkconfig.h"
#endif
/* Which board this is: the maker's own model number, in the name of its files and in what is signed, so that no board takes another's. RELEASE_FILE: what a file of ours is called; RELEASE_KEPT: what its releases on GitHub begin with */
#if !defined(RELEASE_BOARD) && CONFIG_IDF_TARGET_ESP32C3
#define RELEASE_BOARD "small"                               /* ESP32-2424S012; its files keep the name that those out there look for */
#endif
#ifndef RELEASE_BOARD
#define RELEASE_BOARD "jc3636w518"                          /* Guition JC3636W518 (main/board.h); up to 1.1.678 it was called big */
#define RELEASE_FILE "jonemo-" RELEASE_BOARD "-%s.bin"
#define RELEASE_KEPT "device"
#else
#define RELEASE_FILE "jonemo-" RELEASE_BOARD "-v%s.bin"
#define RELEASE_KEPT RELEASE_BOARD
#endif
#define RELEASE_APP_WHOLE 0x10000                            /* where the program starts in our one file (partitions.csv; and partitions.4mb.csv, which has two programs) */
#define RELEASE_APP_SMALL 0x190000
typedef struct { char version[24], file[64]; uint8_t sha[32], sig[64], when_sig[64]; char when[24]; bool has_sig, no_sig; } release_t;   /* no_sig: none is there, or an empty one: it is still being signed */
bool release_read(const char *json, release_t *r);          /* false: it isn't one, or a name in it is not what we give our files */
long release_number(const char *version);                   /* "1.1.453" as one number that grows; 0 if it can't be read */
void release_words(long number, char *out, size_t cap);      /* the version such a number stands for, written out */
bool release_newer(const char *version, const char *than);
int  release_text(const release_t *r, char *out, size_t cap);   /* the words that are signed */
bool release_key_there(void);                               /* a key is built in; without one no version is ever taken by itself */
bool release_ours(const release_t *r);                      /* signed with our key */
bool release_signed_by(const release_t *r, const uint8_t key[32]);
int64_t release_when(const release_t *r);                   /* when it was signed, seconds since 1970, UTC; 0: it doesn't say, or our key didn't say so */
int64_t release_when_by(const release_t *r, const uint8_t key[32]);
