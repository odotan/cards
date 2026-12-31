/* hear_test.c: main/hear.c on a computer, with a recording in place of the microphone. hear_test model lm clip.pcm ... : clips of 16,000 numbers a second, 16 bits, a pause between them. WORDS=1: only the words of a mnemonic can have been said. SLOW=.5: the reading takes about half as long as the sound that is worked out; SLOW=-.2, built with COUNT: as long as getting the weights takes at 30 MB a second from the flash and 70 from the quicker memory, and a fifth of the sound; .6 of what it reads */
#include <stdio.h>
#include <time.h>
#include <pthread.h>
#include "../../../main/hear.c"
/* TWO=1: somebody helps, as on the chip; NEAR=2000: so many KB of the model in the quicker memory; COUNT: how much was read from the flash */
static volatile bool two_on; static void *second(void *x) { while (two_on) ears_help(x); return x; }
#ifdef COUNT
long ears_flash, ears_near_; const uint8_t *ears_f0, *ears_f1, *ears_f2, *ears_f3;
#endif
extern const char *const BIP39_WORDLIST_ENGLISH[2048];
static uint8_t *file(const char *n, size_t *len) { FILE *f = fopen(n, "rb"); if (!f) exit(2); fseek(f, 0, 2); *len = ftell(f); rewind(f); uint8_t *p = aligned_alloc(16, (*len + 31) & ~15); if (fread(p, 1, *len, f) != *len) exit(2); fclose(f); return p; }
int main(int c, char **v) {
    size_t a, b; uint8_t *m = file(v[1], &a), *l = file(v[2], &b); begin_(); H.ring = calloc(2, RING); H.pcm = calloc(2, PIECE + STEP); H.sure = calloc(2, TEXT); H.unsure = H.sure + TEXT; H.room = aligned_alloc(16, (ears_room() + 15) & ~15); H.fast = aligned_alloc(16, EARS_FAST); H.e = ears_open(m, a, l, b, H.room, H.fast); if (!H.e) return 1; static word_list only = { BIP39_WORDLIST_ENGLISH, 2048 }; if (getenv("WORDS")) ears_only(H.e, &only, malloc(words_room()));
    #ifdef COUNT
    ears_f0 = m; ears_f1 = m + a; ears_f2 = l; ears_f3 = l + b;
#endif
    size_t en; uint8_t *const list = file(getenv("LIST") ? getenv("LIST") : "../../../components/ears/english.words", &en); H.told = calloc(1, TEXT); H.words = calloc(WORDS, sizeof *H.words); H.alike = malloc(ears_like_room()); if (!getenv("PLAIN") && !getenv("WORDS") && !ears_alike(H.e, list, en, H.alike, a_word, NULL)) exit(3);
    if (getenv("NEAR")) { const size_t q = atoi(getenv("NEAR")) * 1024; M.t.near_kb = (int)(ears_near(H.e, aligned_alloc(16, q), q) / 1024); } pthread_t t2; if (getenv("TWO")) { two_on = true; ears_shared(H.e, aligned_alloc(16, EARS_FAST)); pthread_create(&t2, NULL, second, H.e); } ears_ready(H.e);
    static int32_t raw[24000 * 120]; int n = 0; for (int i = 0; i < 24000; i++) raw[n++] = rand() % 21 - 10;
    for (int k = 3; k < c; k++) { size_t w; int16_t *p = (int16_t *)file(v[k], &w); const int s = (int)w / 2; for (int i = 0; i < s * 3 / 2 && n < 24000 * 118; i++) { const float at = i / 1.5f; const int j = (int)at; raw[n++] = (int32_t)(p[j] + (j + 1 < s ? (p[j + 1] - p[j]) * (at - j) : 0)) + rand() % 21 - 10; } for (int i = 0; i < 24000 && n < 24000 * 119; i++) raw[n++] = rand() % 21 - 10; free(p); }
    static char all[4000], sure[600], un[600]; H.now = HEAR_LISTENS; int at = 0;
    while (1) {
        for (int i = 0; i < 12 && at + 512 <= n; i++, at += 512) sound_in(raw + at, 512); if (at + 512 > n) { hear_enough(); H.closed = true; }
        const int had = H.read; if (round_() && getenv("SLOW") && H.read != had) { float took = .15f + ears_did(H.e) * .08f * atof(getenv("SLOW"));
#ifdef COUNT
            static long f0, n0; if (atof(getenv("SLOW")) < 0) took = (ears_flash - f0) / 30e6f + (ears_near_ - n0) / 70e6f - ears_did(H.e) * .08f * atof(getenv("SLOW")); f0 = ears_flash; n0 = ears_near_; static float sum; static int looks; sum += took; if (!(++looks % 10)) fprintf(stderr, "a look %.2f s, %d frames\n", sum / looks, ears_did(H.e));
#endif
            for (int i = 0; i < (int)(took * 24000 / 512) && at + 512 <= n; i++, at += 512) sound_in(raw + at, 512); }
        if (hear_take(sure, sizeof sure, un, sizeof un)) { if (sure[0]) { if (all[0]) strcat(all, " "); strcat(all, sure); } printf("%5.1f s  %s [%s]\n", at / 24000.0, all, un); for (hear_word q; hear_alike(&q);) { printf("LIKE %s:", q.word); for (int i = 0; i < q.n; i++) printf(" %s", q.like[i]); printf("\n"); } }
        if (H.closed && GET(H.in) - H.out < STEP && H.first < 0) break;
    }
    if (two_on) { two_on = false; pthread_join(t2, NULL); } const hear_times q = hear_measured(); fprintf(stderr, "looks %d, %d ms each, %d at most, sound %d%% model %d%% words %d%%, helped %d%%, near %d KB\n", q.looks, q.look_ms, q.most_ms, q.sound, q.model, q.words, q.helped, q.near_kb);
#ifdef COUNT
    fprintf(stderr, "flash per look %.2f MB, near %.2f\n", ears_flash / 1e6 / (q.looks ? q.looks : 1), ears_near_ / 1e6 / (q.looks ? q.looks : 1));
#endif
    printf("ALL %s\n", all); return 0;
}
