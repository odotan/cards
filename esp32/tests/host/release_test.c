/* release_test KEYHEX < latest.json : what core/release.c makes of it */
#include <stdio.h>
#include <string.h>
#include "release.h"
#include <stdlib.h>
void random_buffer(uint8_t *b, size_t n) { memset(b, 7, n); }   /* only signing asks for these */
void tc_fault_handler(const char *m) { abort(); }
int main(int n, char **a) {
    static char b[4096]; b[fread(b, 1, sizeof b - 1, stdin)] = 0; release_t r; uint8_t k[32]; for (int i = 0; i < 32; i++) { unsigned v; sscanf(a[1] + 2 * i, "%2x", &v); k[i] = v; }
    if (!release_read(b, &r)) { puts("refused"); return 0; }
    printf("%s %s %s %s\n", r.version, r.has_sig ? "sig" : r.no_sig ? "waits" : "nosig", release_signed_by(&r, k) ? "ours" : "notours", release_ours(&r) ? "builtin" : "nobuiltin"); return 0;
}
