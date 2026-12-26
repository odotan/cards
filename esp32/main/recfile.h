#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
/* recfile.c: the voice recorder's files on the SD card (Ofir 2026-12-26 10:02: "make a voice recorder"). Plain WAV, 24,000 samples a second, 16 bits, one channel, 173 MB an hour, so any
   computer or phone plays them. The sound begins at byte 512, where the card writes and reads fastest; what stands between the usual WAV head and it is a JUNK part, which players skip, and
   holds what a list needs: the colour, the loudest sample and the shape of the wave. A name is the moment it began, 20261226-101502.WAV, with a Q while the clock wasn't sure of the time. */
#define REC_RATE 24000
#define REC_HEAD 512
#define REC_BARS 40                                         /* the shape: that many loudest values, 0 to 255 */
#define REC_NAME 28
#ifndef REC_ROOT
#define REC_ROOT "/sdcard/JONEMO"
#endif
#define REC_DIR REC_ROOT "/REC"
enum { REC_IS_FULL = 1, REC_IS_CUT = 2, REC_IS_LONG = 4 };  /* why it ended, or what is wrong with it: the card was full; a piece is missing, the card was too slow; it reached the longest one */
typedef struct {
    char name[REC_NAME]; struct tm when; bool unsure;       /* unsure: the time wasn't set when it began */
    uint32_t samples; uint8_t tint, flags; uint16_t peak; bool shaped; uint8_t shape[REC_BARS];   /* shaped: false after a power cut, until somebody makes it (rec_shape) */
} rec_info;

void rec_name(char out[REC_NAME], const struct tm *t, bool unsure);   /* a name that no file has yet */
bool rec_name_read(const char *name, struct tm *t, bool *unsure);     /* false: not one of ours */
void rec_path(char out[64], const char *name);
bool rec_head_write(FILE *f, const rec_info *r);           /* at the front of the file; leaves it standing at its end */
bool rec_read(const char *name, rec_info *r);              /* what the file says; a head that is shorter than its sound, as after a power cut, is mended here */
bool rec_shape(rec_info *r);                               /* listens to a short piece at every place and writes the shape in the head */
int  rec_index(void);                                       /* reads the folder; answers how many there are */
int  rec_count(void);                                       /* as of the last rec_index */
const char *rec_at(int i);                                  /* the newest first; NULL past the end */
bool rec_delete(const char *name);
bool rec_move(char name[REC_NAME], int64_t by);            /* the clock was set: by seconds later than it said. The file gets its true time, and name its new name */
