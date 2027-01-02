#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "sdkconfig.h"
/* newer.c: looks for a new version of the software on GitHub, over the Wi-Fi at home, and loads it beside the one that runs. Only a version signed with our key
   (core/release.c) is loaded, and only one with a higher number. The puck changes over when newer_switch() is called; one that doesn't start is left again by itself. */
typedef enum { NEWER_IDLE, NEWER_LOOKING, NEWER_LATEST, NEWER_FOUND, NEWER_LOADING, NEWER_READY, NEWER_FAILED, NEWER_SOON } newer_state;
/* NEWER_SOON: a newer one is there and isn't signed yet. Look again in NEWER_AGAIN_MS, NEWER_AGAINS times at most */
#if CONFIG_PUCK_AWAY
#define NEWER_AGAIN_MS 600000                              /* every look is a restart there */
#else
#define NEWER_AGAIN_MS 60000
#endif
#define NEWER_AGAINS 15
/* The steps that the page shows by themselves, in the order they run. Each good one is set only once its step has come out well; the odd ones are being done */
typedef enum { NEWER_NO_STEP, NEWER_SIGN_CHECKS, NEWER_SIGN_GOOD, NEWER_COPY_CHECKS, NEWER_COPY_GOOD, NEWER_SWAPS, NEWER_SWAPPED, NEWER_RESTARTS } newer_step;
typedef struct { volatile newer_state state; volatile int got, put, total; char version[24]; char msg[128]; volatile bool held, whole, writes, turns; volatile uint8_t step, again; } newer_t;   /* step: a newer_step; again: so often a download has begun anew with nothing of it there yet; turns: there isn't room for all of it, so it comes and is written in turns, and its signature is checked after that; whole: all of it comes into the memory first, and then, writes, it goes into the flash, put so far;  held: the program it takes the place of is gone already, so it can't be called off any more (only where there is no room for two) */
const newer_t *newer(void);
typedef enum { NEWER_FETCHING, NEWER_CLEARING, NEWER_WRITING, NEWER_TIMES } newer_time;   /* where the time of the last download went, a new version or the speech files: the settings upd_ms_f, upd_ms_c and upd_ms_w, ms, for upd_kb */
bool newer_busy(void);                                      /* it is on the network or writing now, for a new version */
bool newer_online(void);                                    /* or for the addresses */
#ifndef NEWER_ON
#define NEWER_ON 1                                          /* 0: Software update takes a file only, and nothing looks for a new version */
#endif
typedef enum { NEWER_LOOK, NEWER_TAKE, NEWER_SUMS, NEWER_SPEECH, NEWER_SEND } newer_how;   /* only look; take it if there is one; or on the same line, with nothing looked for: what is on the wallet's addresses (amounts.h), or the files that speech needs (speech_get.h), or a payment made here (sender.h) */
const char *newer_fetch(const char *file, int size, int from, int to, bool (*take)(const uint8_t *b, int at, int n, void *arg), void *arg, volatile int *got);   /* on that line: bytes from to to of a file of release/ of exactly that size, 64 KB by 64 KB, at counted from from; got goes on while it comes. NULL: all of it came; else why not */
int64_t newer_spent(newer_time k, int64_t since);           /* for who writes them: how long it took, and the time now, us */
float newer_done(int got);                                   /* how much of the work is behind it, in bytes of the file: got says only what has come, and what comes is cleared for and written too, each counted by the time it takes */
#define NEWER_NOTES 1024                                    /* so many bytes at the end of each file of release/ say what the rest of it is, signed (tools/sign-release.mjs) */
const char *newer_hand(const char *notes, int size);        /* a file from a phone: its notes, and how long the rest is. NULL: it may come; else what is wrong, for the screen. newer_hand_over always ends it */
const char *newer_hand_version(void);
const char *newer_hand_take(const uint8_t *b, int n);
const char *newer_hand_ends(volatile int *put);             /* checked, written, and the next to start */
void newer_hand_over(void);
void newer_times(bool begin);                               /* before the first file, and once all are there: keeps where the time went */
bool newer_left(const char *version);                       /* it was changed over to twice and is not the one that runs: it isn't put on by itself again */
bool newer_start(newer_how how);                            /* on a task of its own */
void newer_stop(void);                                      /* lets go soon; what was loaded so far is thrown away, and what had come whole is kept */
void newer_code(char *to, int n, int err);              /* the numbers a failed update shows, as they stand now: signal, least and largest free memory of the chip itself in KB, buffer in KB, lines opened, what stopped it and its number, and err */
void newer_seen(newer_step k);                              /* the screen: this step is on the glass now. Only then does its time begin */
void newer_shows(void (*f)(void));                          /* before newer_switch: draws the step that is on, for when there is no task and the screen would stand still */
bool newer_switch(void);                                    /* NEWER_READY: checks it and restarts into it by itself, within a few seconds, while the screen goes on. NEWER_FAILED: it could not */
void newer_started(void);                                   /* this version runs well: it stays. Told once, some seconds after the start */
bool newer_proven(void);                                    /* it did so before */

/* The small puck has 4 MB, too little for two whole versions beside each other. So it holds two programs (partitions.4mb.csv): the main one, with no Wi-Fi in it, and the updater (updater/), small and with
   nothing but this. Whatever needs Wi-Fi, the main one notes and restarts into the updater; the updater does it, writes the new main program in the place of the old one, and restarts back.
   The power may go at any moment: "upd_dirty" is noted before the first byte is written and taken back once all of it is there and checked, and the updater starts first until then */
enum { AWAY_NOTHING, AWAY_FILE, AWAY_WIFI, AWAY_LOOK, AWAY_GLANCE, AWAY_ASK, AWAY_TAKE, AWAY_SUMS };   /* what it goes there for: a file from a phone; which Wi-Fi; to look; the same with the screen dark, and back at once; to offer the one that was found; to take it; what is on the addresses, with the screen dark, and back at once. An updater of before 1.1.524, which only a cable can replace, doesn't know that one: "away_sums" is noted by one that does */
bool newer_away(int what);                                  /* the main program: false: there is no updater */
const char *newer_have(void);                               /* the version of the main program */
int64_t newer_when(void);                                   /* when the one in newer()->version was signed, the same way; 0: not known */
int64_t newer_signed(void);                                 /* when the version that runs was signed, seconds since 1970, UTC; 0: not known here */
#if UPDATER
bool newer_whole(void);                                     /* the main program is there, and it isn't one that failed to start twice */
bool newer_dirty(void);                                     /* it was only half written */
void newer_dirt(bool on);
void newer_home(bool dark);                                 /* restarts into it, and tells it what was found */
#endif
