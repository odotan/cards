#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <time.h>
/* clock.c: the time of day. The puck has no battery and no clock chip, so it can't know the time after it was off (Ofir 2026-12-26 10:17, 10:18). It starts from the later of two: the time it saved
   last, and the hour this software was made (main/version.h PUCK_BUILT). So it is never before its own software, and at most as late as it was off. clock_known() says whether it was set since the
   power came on: who needs the right time asks then. */
void clock_start(void);                                     /* after settings_load() */
void clock_now(struct tm *t);                               /* local time */
void clock_set(const struct tm *t);                         /* by hand; the year follows by itself */
bool clock_known(void);
int64_t clock_moved(void);                                  /* by how many seconds all settings of it since the power came on moved it, for what was named by it before (main/recorder.c) */
void clock_set_http(const char *date);                      /* from a web server's answer: "Sat, 26 Dec 2026 15:20:11 GMT" */
void clock_keep(bool now);                                  /* saves it now and then, or now: the flash is written seldom */
