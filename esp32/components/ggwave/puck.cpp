// ggwave.cpp as it is, with room for as much sound as the longest message the puck listens for can take, in place of 2048 frames, which took
// 4.2 MB, more than half of the puck's memory. Its own sum for the longest one (GGWave::decode_variable, "max recieve duration") with the
// protocols that main/audio_rx.cpp listens to, of at most 6 frames a piece: 2 * 16 + 6 * ((140 + 56) / 1 + 1) = 1214.
#include "ggwave/ggwave.h"
#define kMaxRecordedFrames 1216
#include "src/ggwave.cpp"
