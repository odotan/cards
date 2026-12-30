/* hear_test.c: main/hear.c on a computer, with a recording in place of the microphone. hear_test model lm clip.pcm ... : clips of 16,000 numbers a second, 16 bits, a pause between them. WORDS=1: only the words of a mnemonic can have been said. SLOW=.5: the reading takes as long as on the chip, about half as long as the sound that is worked out; .6 of what it reads */
#include <stdio.h>
#include <time.h>
#include <pthread.h>
#include "../../../main/hear.c"
/* TWO=1: shared by two, as on the chip */
static struct { void (*w)(void *, int); void *a; } two_; static void *second(void *x) { two_.w(two_.a, 1); return x; } static void both_(void (*w)(void *, int), void *a) { pthread_t t; two_.w = w; two_.a = a; pthread_create(&t, NULL, second, NULL); w(a, 0); pthread_join(t, NULL); }
extern const char *const BIP39_WORDLIST_ENGLISH[2048];
static uint8_t *file(const char *n, size_t *len) { FILE *f = fopen(n, "rb"); if (!f) exit(2); fseek(f, 0, 2); *len = ftell(f); rewind(f); uint8_t *p = aligned_alloc(16, (*len + 31) & ~15); if (fread(p, 1, *len, f) != *len) exit(2); fclose(f); return p; }
int main(int c, char **v) {
    size_t a, b; uint8_t *m = file(v[1], &a), *l = file(v[2], &b); begin_(); H.ring = calloc(2, RING); H.pcm = calloc(2, PIECE + STEP); H.sure = calloc(2, TEXT); H.unsure = H.sure + TEXT; H.room = aligned_alloc(16, (ears_room() + 15) & ~15); H.fast = aligned_alloc(16, EARS_FAST); H.e = ears_open(m, a, l, b, H.room, H.fast); if (!H.e) return 1; static word_list only = { BIP39_WORDLIST_ENGLISH, 2048 }; if (getenv("WORDS")) ears_only(H.e, &only, malloc(words_room()));
    if (getenv("TWO")) ears_shared(H.e, both_, aligned_alloc(16, EARS_FAST)); static int32_t raw[24000 * 120]; int n = 0; for (int i = 0; i < 24000; i++) raw[n++] = rand() % 21 - 10;
    for (int k = 3; k < c; k++) { size_t w; int16_t *p = (int16_t *)file(v[k], &w); const int s = (int)w / 2; for (int i = 0; i < s * 3 / 2 && n < 24000 * 118; i++) { const float at = i / 1.5f; const int j = (int)at; raw[n++] = (int32_t)(p[j] + (j + 1 < s ? (p[j + 1] - p[j]) * (at - j) : 0)) + rand() % 21 - 10; } for (int i = 0; i < 24000 && n < 24000 * 119; i++) raw[n++] = rand() % 21 - 10; free(p); }
    static char all[4000], sure[600], un[600]; H.now = HEAR_LISTENS; int at = 0;
    while (1) {
        for (int i = 0; i < 12 && at + 512 <= n; i++, at += 512) sound_in(raw + at, 512); if (at + 512 > n) { hear_enough(); H.closed = true; }
        const int had = H.read; if (round_() && getenv("SLOW") && H.read != had) { const float took = .15f + ears_did(H.e) * .08f * atof(getenv("SLOW")); for (int i = 0; i < (int)(took * 24000 / 512) && at + 512 <= n; i++, at += 512) sound_in(raw + at, 512); }
        if (hear_take(sure, sizeof sure, un, sizeof un)) { if (sure[0]) { if (all[0]) strcat(all, " "); strcat(all, sure); } printf("%5.1f s  %s [%s]\n", at / 24000.0, all, un); }
        if (H.closed && GET(H.in) - H.out < STEP && H.first < 0) break;
    }
    printf("ALL %s\n", all); return 0;
}
