#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <time.h>
/* clock.c: the time of day. The puck has no battery and no clock chip, so it can't know the time after it was off. It starts from the later of two: the time it saved
   last, and the hour this software was made (main/version.h PUCK_BUILT). So it is never before its own software, and at most as late as it was off. clock_known() says whether it was set since the
   power came on: who needs the right time asks then. */
void clock_start(void);                                     /* after settings_load() */
void clock_now(struct tm *t);                               /* as it shows: UTC, and what it was set from that by hand */
void clock_shows(int64_t utc, struct tm *t);                /* any other time, as this clock shows it */
int64_t clock_built(void);                                  /* when this software was made, UTC */
bool clock_utc(void);                                       /* nobody has set it: it shows UTC, and the page says so */
void clock_taken(void);                                    /* somebody saw it and went on */
void clock_set(const struct tm *t);                         /* by hand */
int clock_first(void);                                      /* the year this software was made: no clock is earlier */
#define CLOCK_LAST 2037                                     /* the last whole year that fits where the time is saved */
bool clock_known(void);
int64_t clock_moved(void);                                  /* by how many seconds all settings of it since the power came on moved it, for what was named by it before (main/recorder.c) */
void clock_set_http(const char *date);                      /* from a web server's answer: "Sat, 26 Dec 2026 15:20:11 GMT" */
void clock_keep(bool now);                                  /* saves it now and then, or now: the flash is written seldom */
