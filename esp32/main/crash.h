/* crash.h - when the puck had to start again by itself: why, and where in the code, for Settings > General > About. Never what was on the
   screen: that can be a word of the phrase. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void crash_start(void);                  /* first thing after the settings are read: what did the last run leave? */
void crash_watch(void);                  /* the main loop goes round: called each time, and in long work. 12 s without it, and the puck starts again */
void crash_long(bool on);               /* the main loop is away for something that can take long, like erasing a card */
void crash_place(const void *code);      /* the code that put up the screen shown now */
void crash_stop(const char *what) __attribute__((noreturn));   /* something never answered: start again and say so */
void crash_page(const char *key);       /* which page that is: its id in shared/menu.js, a word of the code's own */
/* Other tasks that could stand still: each says when it begins a piece of work and when that is done. One that takes over 10 s is taken for stuck, and the device starts again with a note of where */
typedef enum { CRASH_TOUCH, CRASH_PAGE, CRASH_TASKS } crash_task;
void crash_busy(crash_task who, bool on);
/* Settings > General > Advanced > Send crash reports, off at first. A report is the software's version, the page's id, why, the places in the code and the name of the task, how long it had run and how much memory was free:
   nothing of what was on the glass, typed, said or kept, nothing of the Wi-Fi, and no number of the device. It waits in the settings until the device is on Wi-Fi anyway, and goes once (newer.c) */
bool crash_waits(char *b, size_t size); /* the report that waits to be sent */
void crash_went(void);                  /* it has arrived: it doesn't wait any more */
bool crash_was(void);                    /* the run before ended in one, and not by a power dip or on purpose */
bool crash_fresh(void);                  /* did this run begin with one? */
const char *crash_last(void);            /* one or two lines for About, or NULL */
#ifdef __cplusplus
}
#endif
