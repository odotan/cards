#pragma once
/* puck.cpp: what is ours around ggwave */
#include <stddef.h>
#include <stdint.h>
#ifndef __cplusplus
void *sound_room(size_t *n);                                /* the memory below, for something else while nobody listens for sounds; NULL: somebody does */
void sound_room_back(void *p);
#else
extern "C" { void *sound_room(size_t *n); void sound_room_back(void *p); }
class GGWave;
#define SOUND_LONGEST 440                                   /* frames of the longest message, with its start and its end */
#define SOUND_ROOM 960000                                   /* bytes, for one listening at a time */
bool sound_hear(GGWave &g, const int16_t *pcm, int n);      /* in place of its decode: at most one frame at a time */
void sound_forget(void);                                    /* all that it heard is gone from its memory: only once nobody listens any more */
bool sound_room_free(void);
size_t sound_room_most(void);                               /* the most that was asked for, for the tests */
#endif
