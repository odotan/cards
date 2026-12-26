#pragma once
#include <stdbool.h>
/* newer.c: looks for a new version of the software on GitHub, over the Wi-Fi at home, and loads it beside the one that runs. Only a version signed with our key
   (core/release.c) is loaded, and only one with a higher number. The puck changes over when newer_switch() is called; one that doesn't start is left again by itself. */
typedef enum { NEWER_IDLE, NEWER_LOOKING, NEWER_LATEST, NEWER_FOUND, NEWER_LOADING, NEWER_READY, NEWER_FAILED } newer_state;
typedef struct { volatile newer_state state; volatile int got, total; char version[24]; char msg[80]; } newer_t;
const newer_t *newer(void);
bool newer_busy(void);                                      /* it is on the network or writing now */
#ifndef NEWER_ON
#define NEWER_ON 0                                          /* 0: written, but not in use yet: Update software takes a file only, as before */
#endif
typedef enum { NEWER_LOOK, NEWER_TAKE, NEWER_SELF } newer_how;   /* only look; take it if there is one; the same, but by itself, so not one that was left again twice */
bool newer_start(newer_how how);                            /* on a task of its own */
void newer_stop(void);                                      /* lets go soon; what was loaded so far is thrown away */
void newer_switch(void);                                    /* NEWER_READY: restarts into it. Does not come back */
void newer_started(void);                                   /* this version runs well: it stays. Told once, some seconds after the start */
