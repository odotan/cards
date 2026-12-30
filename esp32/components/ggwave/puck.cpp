// ggwave.cpp as it is, with less memory. As it comes it keeps room for 2048 frames of sound, 4.2 MB, more than half of what there is. What Jonemo listens to (main/audio_rx.cpp) is at most
// 6 frames for every 3 bytes, and ggwave takes messages of 140 bytes with 56 to mend them: 2 * 16 + 6 * ((140 + 56) / 3 + 1) = 428. Its own sum (GGWave::decode_variable, "max recieve duration")
// counts with 1 byte whatever it listens to, which makes 1214, and it writes the last frame at the end of those. So sound_hear shortens that number as soon as a message begins, to SOUND_LONGEST
// (puck.h). A message whose end goes by unheard is then given up after 9 seconds too, and not after 26.
// And the memory is its own from the start of the program to the end: nothing else can have taken it, or broken it into pieces, when somebody wants to sign.
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <vector>
#include <functional>
#include <memory>
#include <cstdio>
#define private public                                      // for sound_hear, below
#include "ggwave/ggwave.h"
#undef private
#include "puck.h"
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#else
#define EXT_RAM_BSS_ATTR
#endif
alignas(16) static EXT_RAM_BSS_ATTR uint8_t room[SOUND_ROOM]; static bool taken; static size_t most;
static void *room_take(size_t n) { if (n > most) most = n; if (taken || n > sizeof room) return NULL; taken = true; memset(room, 0, n); return room; }
static void room_give(void *p) { if (p == room) taken = false; }
void *sound_room(size_t *n) { *n = sizeof room; return room_take(sizeof room); }   // for something else, while nobody listens for sounds: main/hear.c
void sound_room_back(void *p) { room_give(p); }
void sound_forget(void) { if (taken) return; memset(room, 0, sizeof room); __asm__ __volatile__("" : : "r"(room) : "memory"); }   // the last part keeps the compiler from leaving it out
bool sound_room_free(void) { return !taken; }
size_t sound_room_most(void) { return most; }
#define kMaxRecordedFrames SOUND_LONGEST
#define calloc(n, one) room_take((size_t)(n) * (one))
#define free(p) room_give(p)
#include "src/ggwave.cpp"
#undef free
#undef calloc
bool sound_hear(GGWave &g, const int16_t *pcm, int n) {
    const bool ok = g.decode(pcm, (uint32_t)(n * sizeof *pcm));
    if (g.m_rx.receiving && g.m_rx.framesToRecord > SOUND_LONGEST) g.m_rx.recvDuration_frames = g.m_rx.framesToRecord = g.m_rx.framesLeftToRecord = SOUND_LONGEST;   // it has just begun: nothing is written down yet
    return ok;
}
