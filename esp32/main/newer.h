#pragma once
#include <stdbool.h>
/* newer.c: looks for a new version of the software on GitHub, over the Wi-Fi at home, and loads it beside the one that runs. Only a version signed with our key
   (core/release.c) is loaded, and only one with a higher number. The puck changes over when newer_switch() is called; one that doesn't start is left again by itself. */
typedef enum { NEWER_IDLE, NEWER_LOOKING, NEWER_LATEST, NEWER_FOUND, NEWER_LOADING, NEWER_READY, NEWER_FAILED, NEWER_SOON } newer_state;
/* NEWER_SOON: a newer one is there and isn't signed yet. Look again in NEWER_AGAIN_MS, NEWER_AGAINS times at most */
#define NEWER_AGAIN_MS 60000
#define NEWER_AGAINS 15
typedef struct { volatile newer_state state; volatile int got, total; char version[24]; char msg[80]; } newer_t;
const newer_t *newer(void);
bool newer_busy(void);                                      /* it is on the network or writing now */
#ifndef NEWER_ON
#define NEWER_ON 1                                          /* 0: Update software takes a file only, and nothing looks for a new version */
#endif
typedef enum { NEWER_LOOK, NEWER_TAKE } newer_how;         /* only look; take it if there is one */
bool newer_left(const char *version);                       /* it was changed over to twice and is not the one that runs: it isn't put on by itself again */
bool newer_start(newer_how how);                            /* on a task of its own */
void newer_stop(void);                                      /* lets go soon; what was loaded so far is thrown away, and what had come whole is kept */
bool newer_switch(void);                                    /* NEWER_READY: checks it and restarts into it by itself, within a few seconds, while the screen goes on. NEWER_FAILED: it could not */
void newer_started(void);                                   /* this version runs well: it stays. Told once, some seconds after the start */
