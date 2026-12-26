// sound_loop.cpp - plays the payment frames the way a phone would (ggwave, 48 kHz, 1024-sample frames)
// and hears them the way the puck does (24 kHz, 512-sample frames), through a little noise.
// Checks that every frame comes back and the payment text is rebuilt exactly.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include "ggwave/ggwave.h"
#include "puck_wallet.h"
extern "C" int    seal_open(const uint8_t *e, size_t n, uint8_t *m, size_t cap) { return -1; }   /* locked sound has its own test */
extern "C" void tc_fault_handler(const char *m) { abort(); }
extern "C" void random_buffer(uint8_t *b, size_t n) { for (size_t i = 0; i < n; i++) b[i] = rand(); }

int main(int argc, char **argv) {
    const char *text = argv[1];
    int proto = argc > 2 ? atoi(argv[2]) : GGWAVE_PROTOCOL_AUDIBLE_FAST;
    static uint8_t frames[SOUND_MAX_FRAMES][4 + SOUND_FRAME_DATA]; size_t lens[SOUND_MAX_FRAMES];
    int n = sound_frames(text, 0x33, frames, lens, SOUND_MAX_FRAMES);
    ggwave_setLogFile(NULL);
    auto tp = GGWave::getDefaultParameters();
    tp.payloadLength = -1; tp.sampleRateOut = 48000; tp.sampleRateInp = 48000; tp.sampleRate = 48000; tp.samplesPerFrame = 1024;
    tp.sampleFormatOut = GGWAVE_SAMPLE_FORMAT_I16; tp.operatingMode = GGWAVE_OPERATING_MODE_TX;
    GGWave tx(tp);
    std::vector<int16_t> audio(48000 / 2, 0);                     // half a second of silence first
    for (int i = 0; i < n; i++) {
        tx.init((int)lens[i], (const char *)frames[i], (GGWave::TxProtocolId)proto, 25);
        int bytes = tx.encode();
        const int16_t *w = (const int16_t *)tx.txWaveform();
        audio.insert(audio.end(), w, w + bytes / 2);
        audio.insert(audio.end(), 48000 / 4, 0);                  // a quarter second between frames
    }
    // to 24 kHz (average pairs) with some noise, as the puck's microphone would hear it
    std::vector<int16_t> heard(audio.size() / 2);
    for (size_t i = 0; i < heard.size(); i++) {
        int v = (audio[2 * i] + audio[2 * i + 1]) / 2 / 2 + (rand() % 600 - 300);
        heard[i] = (int16_t)v;
    }
    auto rp = GGWave::getDefaultParameters();
    rp.payloadLength = -1; rp.sampleRateInp = 24000; rp.sampleRateOut = 24000; rp.sampleRate = 24000; rp.samplesPerFrame = 512;
    rp.sampleFormatInp = GGWAVE_SAMPLE_FORMAT_I16; rp.sampleFormatOut = GGWAVE_SAMPLE_FORMAT_I16; rp.operatingMode = GGWAVE_OPERATING_MODE_RX;
    GGWave::Protocols::rx().disableAll();
    GGWave::Protocols::rx().toggle(GGWAVE_PROTOCOL_AUDIBLE_FAST, true);
    GGWave::Protocols::rx().toggle(GGWAVE_PROTOCOL_AUDIBLE_FASTEST, true);
    GGWave rx(rp);
    printf("ggwave takes %d bytes\n", rx.heapSize());
    {   // a message that breaks off after its start: it goes on recording for as long as the longest could take, and must stay inside its memory
        std::vector<int16_t> cut(heard.begin(), heard.begin() + std::min(heard.size(), (size_t)24000 * 3 / 2)); while (cut.size() < 24000 * 60) cut.push_back(rand() % 600 - 300);
        GGWave::TxRxData d; for (size_t i = 0; i + 512 <= cut.size(); i += 512) { rx.decode(cut.data() + i, 512 * 2); rx.rxTakeData(d); }
    }
    static sound_joiner j; sound_reset(&j);
    static char out[16384]; int result = 0, got = 0;
    GGWave::TxRxData d;
    for (size_t i = 0; i + 512 <= heard.size(); i += 512) {
        rx.decode(heard.data() + i, 512 * 2);
        int len = rx.rxTakeData(d);
        if (len > 0) { got++; int r = sound_add(&j, d.data(), len, out, sizeof out); if (r == 1) result = 1; }
    }
    printf("%d frames sent, %d heard, %.1f seconds of sound, %s\n", n, got, audio.size() / 48000.0,
           result && !strcmp(out, text) ? "text rebuilt exactly" : "FAILED");
    return result && !strcmp(out, text) ? 0 : 1;
}
