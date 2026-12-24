/* seal_test: the puck's locked sound against the app's format (js/sound.js), via Node's Web Crypto.
   seal_test close <keyhex> <noncehex> <Mhex>  -> E as hex
   seal_test open  <keyhex> <Ehex>             -> M as hex, or OTHER_KEY / BAD
   seal_test sound <keyhex> <Ehex>             -> E cut into sound frames and fed to sound_add: the text, or the error
   seal_test key   <keyhex>                    -> CARDS:KEY1:... */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "puck_wallet.h"
void random_buffer(uint8_t *b, size_t n) { for (size_t i = 0; i < n; i++) b[i] = (uint8_t)rand(); }
void tc_fault_handler(const char *m) { fprintf(stderr, "fault %s\n", m); abort(); }
static int unhex(const char *h, uint8_t *o) { int n = (int)strlen(h) / 2; for (int i = 0; i < n; i++) sscanf(h + 2 * i, "%2hhx", &o[i]); return n; }
static void phex(const uint8_t *b, int n) { for (int i = 0; i < n; i++) printf("%02x", b[i]); printf("\n"); }
int main(int c, char **v) {
    static uint8_t a[20000], b[20000], k[32]; static char t[20000];
    if (c < 3) return 2;
    unhex(v[2], k); seal_set_key(k);
    if (!strcmp(v[1], "key")) { seal_key_text(t, sizeof t); puts(t); return 0; }
    if (!strcmp(v[1], "close")) { uint8_t nn[12]; unhex(v[3], nn); int ml = unhex(v[4], a); phex(b, (int)seal_close(a, ml, nn, b, sizeof b)); return 0; }
    int n = unhex(v[3], a);
    if (!strcmp(v[1], "open")) { int r = seal_open(a, n, b, sizeof b); if (r == SEAL_OTHER_KEY) puts("OTHER_KEY"); else if (r < 0) puts("BAD"); else phex(b, r); return 0; }
    if (!strcmp(v[1], "peek")) { int r = (int)seal_peek(a, n, b); phex(b, r > 16 ? r - 16 : 0); return 0; }
    /* sound: cut into frames of up to 124 bytes, as the app's soundFrames does, and join on the puck's side */
    sound_joiner j; sound_reset(&j);
    int count = (n + 123) / 124, r = 0;
    for (int i = count - 1; i >= 0; i--) {                     /* out of order on purpose */
        uint8_t f[128]; int l = (i == count - 1) ? n - i * 124 : 124;
        f[0] = 0xC4; f[1] = 7; f[2] = (uint8_t)i; f[3] = (uint8_t)count; memcpy(f + 4, a + i * 124, l);
        r = sound_add(&j, f, (size_t)l + 4, t, sizeof t);
    }
    if (r == 1) printf("%s%s\n", sound_was_sealed ? "LOCKED " : "PLAIN ", t); else printf("ERR %d\n", r);
    return 0;
}
