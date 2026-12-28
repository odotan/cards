#pragma once
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { SOUND_PROGRESS, SOUND_DONE, SOUND_BAD, SOUND_OTHER_KEY } sound_event_kind;
typedef struct { sound_event_kind kind; int have, count; char *text; int id; } sound_event;   /* text: malloc'd or NULL, the UI frees it; id: the message id */
bool sound_start(void *queue);
int  sound_start_fail(void);   /* after a failed start: 1 the microphone would not open, 2 no memory to listen */   /* starts listening; events go to this FreeRTOS queue */
void sound_stop(void);
void sound_partial(bool on);
int  sound_levels(uint16_t *out, int n);   /* the listening screen's live wave: how loud each of the last n steps was, 0 to 32767; answers how many there were in all */   /* sound test: progress events also carry the text so far (malloc'd) */
#include <stdint.h>
bool mic_monitor_open(int kind);   /* setup: 1 = I2S microphone, 2 = PDM */
void mic_monitor_close(void);
bool mic_rec_open(int kind);       /* the voice recorder: only while nothing else has the microphone */
int  mic_rec_read(int32_t *out, int n);   /* up to n samples, 16 bits and a little more; 0 if none came */
int  mic_probe(int kind);          /* the hiss level heard on input kind (1 or 2), 0 if nothing real */
int  mic_auto(void);              /* 1 or 2 when only one input has a microphone, else 0 */
int  mic_monitor_read(void);       /* how loud the newest frame is, 0 to 32767; -1 if there is none */
void mic_pitch_start(int mic);   /* Sing: listen on the other core, reading a note after a note */
int  mic_pitch_now(int *hz);     /* the newest one: loudness 0..100, and its pitch, 0 if none; never waits */
void mic_pitch_stop(void);
int  mic_pitch(int *hz);           /* loudness 0..100; *hz the pitch of a hum or note, 0 if none */
#ifdef __cplusplus
}
#endif
