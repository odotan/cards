/* pinwork.h - looking at a PIN takes about two seconds and most of the outside memory: here it is done beside the screen, by the other half of the chip, so that the ring goes on filling. */
#pragma once
#include "pin.h"
extern const pin_host PIN_HOST;
typedef void (*pin_job)(void *x);
bool pin_work_start(pin_job job, void *x);                  /* one at a time; false: not now. What x points to has to stay until pin_work_busy() is false */
bool pin_work_busy(void);
float pin_work_done(void);                                  /* how much of it, 0 to 1 */
