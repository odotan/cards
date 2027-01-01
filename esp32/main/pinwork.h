/* pinwork.h - looking at a PIN takes about two seconds and most of the outside memory: here it is done beside the screen, by the other half of the chip, so that the ring goes on filling. */
#pragma once
#include "pin.h"
extern pin_host PIN_HOST;
typedef void (*pin_job)(void *x);
bool pin_work_start(pin_job job, void *x, int looks, bool trial);   /* one at a time; false: not now. looks: how often it goes through a PIN, trial: with pin_work_fit before, both for pin_work_done. What x points to has to stay until pin_work_busy() is false */
bool pin_work_busy(void);
/* The memory for looking at a PIN, taken once when the power comes on, so that it is always there in one piece however the rest is used. Meanwhile the speech works in it (hear.c).
   NULL: there is none on this board, or somebody still has it after wait ms */
#define BIG_ROOM PIN_WORK_MOST
void big_room_start(void);
void *big_room_take(int wait);
bool big_room_asked(void);                                  /* somebody waits for it: a new version that is on its way (newer.c) lets go of it */
bool big_room_give(void *p);                                /* false: that wasn't it */
bool pin_work_no_room(void);                                /* the last job had no memory, and would have with somebody else's given back: worth another try */
float pin_work_done(void);                                  /* how much of it, 0 to 1: full only once it is over */
