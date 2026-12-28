#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "recfile.h"
/* recorder.c: the voice recorder: from the microphone to the card, and from the card to the headphones. It never starts by itself: rec_start() has one caller, the press on Record. */
typedef enum { REC_FINE, REC_NO_MIC, REC_NO_MEMORY, REC_NO_FILE, REC_ROOM_OUT, REC_GONE, REC_TOO_LONG } rec_why;   /* the last three ended a recording: the card is full, it doesn't answer any more, twelve hours */
bool rec_start(int mic);                                    /* the card is there already (sd_check). false: rec_ended() says why */
void rec_stop(void);                                        /* comes back once the file is whole. Nothing happens if it isn't recording */
bool rec_on(void);
rec_why rec_ended(void);                                    /* why it isn't recording any more, or didn't start */
const char *rec_last(void);                                 /* the name of the one made last, NULL if there is none */
float rec_seconds(void);
int rec_left(void);                                         /* how many seconds the card has room for; -1 while it isn't known */
int rec_live(uint16_t *out, int n);                         /* how loud it was, 0 to 32767, in each of the last n steps of 80 ms, the newest last; answers how many steps there were so far */
uint8_t rec_tint(void);                                     /* the colour that the one being made has: a count */
void rec_tint_next(void);                                   /* looks up the newest one's colour, for the next */
void rec_clock(void);                                       /* the clock may have been set: those made since the power came on get their true time */

bool rec_play(const rec_info *r, uint32_t from);           /* on the headphone jack, from that sample on */
void rec_pause(void);
void rec_seek(uint32_t to);
void rec_shut(void);                                        /* the page is left */
bool rec_playing(void);
uint32_t rec_at_sample(void);                               /* how far it is */
bool rec_sounds(void); void rec_mix(int16_t *stereo, int frames);   /* click.c: adds it to frames at 48,000 a second */
