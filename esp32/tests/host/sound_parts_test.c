/* Checked sound parts (0xC5): a damaged part is dropped alone, the good ones are kept, and the next play
   only has to bring that one part. Old 0xC4 frames still work. cc ... sound_parts_test.c, see Makefile */
#include <stdio.h>
#include <string.h>
#include "puck_wallet.h"
static uint8_t fr[64][4 + SOUND_FRAME_DATA]; static size_t ln[64];
int main(void) {
    char text[2048], out[2048]; int fails = 0;
    strcpy(text, "CARDS:SIGN1:BTC:");
    for (int i = 0; i < 600; i++) text[16 + i] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567"[(i * 7) % 32];
    text[616] = 0;
    for (int checked = 0; checked < 2; checked++) {
        static sound_joiner j; sound_reset(&j);
        int n = checked ? sound_frames_checked(text, 7, fr, ln, 64) : sound_frames(text, 7, fr, ln, 64);
        int r = 0;
        if (checked) {
            fr[1][10] ^= 1;                                                /* part 2 arrives damaged on the first play */
            for (int i = 0; i < n; i++) r = sound_add(&j, fr[i], ln[i], out, sizeof out);
            int had = j.have;
            fr[1][10] ^= 1;
            printf("%s first play: %d of %d parts kept, damaged part refused\n", had == n - 1 ? "ok  " : "FAIL", had, n); fails += had != n - 1;
            r = sound_add(&j, fr[1], ln[1], out, sizeof out);             /* second play: only that part is needed */
        } else for (int i = 0; i < n; i++) r = sound_add(&j, fr[i], ln[i], out, sizeof out);
        int ok = r == 1 && !strcmp(out, text);
        printf("%s %s frames: %d parts, whole message checked and the same text\n", ok ? "ok  " : "FAIL", checked ? "0xC5" : "0xC4", n); fails += !ok;
    }
    return fails;
}
