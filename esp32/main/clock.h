#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <time.h>
/* clock.c: the time of day. The puck has no battery and no clock chip, so it can't know the time after it was off. It starts from the later of two: the time it saved
   last, and the hour this software was made (main/version.h PUCK_BUILT). So it is never before its own software, and at most as late as it was off. clock_known() says whether it was set since the
   power came on: who needs the right time asks then. */
void clock_start(void);                                     /* after settings_load() */
float clock_now_part(struct tm *t);                         /* the same, and how much of this second has gone, 0 to 1 */
void clock_now(struct tm *t);                               /* as it shows: in the time zone */
void clock_soon(int s, struct tm *t);                       /* in so many seconds, as it shows */
void clock_shows(int64_t utc, struct tm *t);                /* any other time, as this clock shows it */
int64_t clock_built(void);                                  /* when this software was made, UTC */
int64_t clock_utc(void);                                    /* now, UTC */
extern const int16_t clock_zones[]; extern const int clock_zones_n;   /* every time zone there is, in minutes from GMT */
int clock_zone(void);                                       /* which of them the device is in */
void clock_zone_to(int i);                                  /* one zone for all of it: the clock's faces, the recorder's names, About */
bool clock_summer(void);                                    /* summer time: an hour more */
void clock_summer_to(bool on);
int clock_zone_name(char *b, size_t n);                     /* "GMT+2", with the hour of summer time in it */
void clock_taken(void);                                    /* somebody saw it and went on */
void clock_set(const struct tm *t);                         /* by hand */
int clock_first(void);                                      /* the year this software was made: no clock is earlier */
#define CLOCK_LAST 2037                                     /* the last whole year that fits where the time is saved */
bool clock_known(void);
bool clock_half(void);                                     /* 12 hours with AM and PM, where it is off 24 */
void clock_half_to(bool on);
bool clock_auto(void);                                     /* the time is taken from a server whenever one answers; off, only a hand sets it */
void clock_auto_to(bool on);
int clock_hour(char *b, size_t n, int hour);               /* an hour as a wheel has it then: "14", or "2", with AM or PM beside the wheel */
int clock_hm(char *b, size_t n, const struct tm *t);       /* a time of day: "14:07", or "2:07 PM" */
bool clock_sure(void);                                     /* a server has said what time it is since the power came on */
int64_t clock_moved(void);                                  /* by how many seconds all settings of it since the power came on moved it, for what was named by it before (main/recorder.c) */
void clock_set_http(const char *date);                      /* from a web server's answer: "Sat, 26 Dec 2026 15:20:11 GMT" */
void clock_keep(bool now);                                  /* saves it now and then, or now: the flash is written seldom */
