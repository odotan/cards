/* crash.h - when the puck had to start again by itself: why, and where in the code, for Settings > General > About. Never what was on the
   screen: that can be a word of the phrase. */
#pragma once
#include <stdbool.h>
void crash_start(void);                  /* first thing after the settings are read: what did the last run leave? */
void crash_watch(void);                  /* the main loop goes round: called each time, and in long work. 12 s without it, and the puck starts again */
void crash_long(bool on);               /* the main loop is away for something that can take long, like erasing a card */
void crash_place(const void *code);      /* the code that put up the screen shown now */
void crash_stop(const char *what) __attribute__((noreturn));   /* something never answered: start again and say so */
bool crash_was(void);                    /* the run before ended in one, and not by a power dip or on purpose */
bool crash_fresh(void);                  /* did this run begin with one? */
const char *crash_last(void);            /* one or two lines for About, or NULL */
