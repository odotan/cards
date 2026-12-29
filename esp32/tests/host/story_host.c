/* story_host.c - Jonemo's story code on this computer, for story-check.mjs.
   story_host make N : N stories for each length, one JSON line each: length, bits, text, seed words
   story_host seed L : the seed words of the text read from stdin, for L words
   story_host fits   : for the story on stdin, each place of it: where it stands, and all the words that fit there, one line each
   story_host put    : the story on stdin with a random other word in each place in turn, one line each: where, the word, the text */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "story.h"
#include "phrase.h"
void tc_fault_handler(const char *msg) { fprintf(stderr, "crypto fault: %s\n", msg); abort(); }
void random_buffer(uint8_t *buf, size_t len) { FILE *f = fopen("/dev/urandom", "rb"); if (!f || fread(buf, 1, len, f) != len) exit(2); fclose(f); }
static uint32_t rnd(void) { uint32_t x; random_buffer((uint8_t *)&x, 4); return x; }
int main(int argc, char **argv) {
    char text[2048], words[400], w[40];
    if (argc == 3 && !strcmp(argv[1], "make")) {
        static const int L[5] = { 12, 15, 18, 21, 24 };
        for (int k = 0; k < 5; k++) for (int i = 0; i < atoi(argv[2]); i++) {
            const double bits = story_make(L[k], rnd, text, sizeof text); if (bits < 0 || !phrase_seed_words(text, L[k], words, sizeof words)) return 1;
            printf("{\"length\":%d,\"bits\":%.4f,\"text\":\"%s\",\"words\":\"%s\"}\n", L[k], bits, text, words);
        }
        return 0;
    }
    const size_t n = fread(text, 1, sizeof text - 1, stdin); text[n] = 0;
    if (argc == 3 && !strcmp(argv[1], "seed")) { if (!phrase_seed_words(text, atoi(argv[2]), words, sizeof words)) return 1; puts(words); return 0; }
    story s; if (argc < 2 || !story_read(text, &s)) { puts("not a story"); return 1; }
    if (!strcmp(argv[1], "fits")) { for (int i = 0; i < s.places; i++) { printf("%d %d", s.place[i].at, s.place[i].len); for (int k = 0; k < story_count(&s.place[i]); k++) if (story_word(&s, &s.place[i], k, w, sizeof w)) printf("|%s", w); puts(""); } return 0; }
    if (!strcmp(argv[1], "put")) { for (int i = 0; i < s.places; i++) { int k; do k = (int)(rnd() % (uint32_t)story_count(&s.place[i])); while (!story_word(&s, &s.place[i], k, w, sizeof w)); char t[2048]; strcpy(t, text); if (!story_put(t, sizeof t, &s.place[i], w)) return 1; printf("%d|%s|%s\n", s.place[i].at, w, t); } return 0; }
    return 1;
}
