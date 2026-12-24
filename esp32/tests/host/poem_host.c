/* poem_host.c - the puck's poem code on this computer, for poem-against-app.mjs.
   poem_host make N  : N poems for each length, one JSON line each: length, bits, text, seed words
   poem_host seed L  : the seed words of the poem text read from stdin, for L words */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "poem.h"
void tc_fault_handler(const char *msg) { fprintf(stderr, "crypto fault: %s\n", msg); abort(); }
void random_buffer(uint8_t *buf, size_t len) { FILE *f = fopen("/dev/urandom", "rb"); if (!f || fread(buf, 1, len, f) != len) exit(2); fclose(f); }
static uint32_t rnd(void) { uint32_t x; FILE *f = fopen("/dev/urandom", "rb"); if (!f || fread(&x, 4, 1, f) != 1) exit(2); fclose(f); return x; }
static void json(const char *s) { putchar('"'); for (; *s; s++) { if (*s == '"' || *s == '\\') putchar('\\'); putchar(*s); } putchar('"'); }
int main(int argc, char **argv) {
    if (argc == 3 && !strcmp(argv[1], "make")) {
        int n = atoi(argv[2]); static const int L[5] = { 12, 15, 18, 21, 24 };
        for (int k = 0; k < 5; k++) for (int i = 0; i < n; i++) {
            char text[2048], words[400];
            double bits = poem_make(L[k], rnd, text, sizeof text);
            if (bits < 0 || !phrase_seed_words(text, L[k], words, sizeof words)) return 1;
            printf("{\"length\":%d,\"bits\":%.4f,\"text\":", L[k], bits); json(text); printf(",\"words\":"); json(words); printf("}\n");
        }
        return 0;
    }
    if (argc == 3 && !strcmp(argv[1], "seed")) {
        static char text[8192]; size_t n = fread(text, 1, sizeof text - 1, stdin); text[n] = 0;
        char words[400];
        if (!phrase_seed_words(text, atoi(argv[2]), words, sizeof words)) return 1;
        puts(words);
        return 0;
    }
    return 1;
}
