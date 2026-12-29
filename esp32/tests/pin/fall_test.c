/* How the numbers of the PIN page fall and lie, many times over: how many piles are good, how long they take, and whether any number likes a place. make fall; ./fall_test 1000 1 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include "pin.h"
#include "circles.h"
#include "styles_defaults.h"
#include "esp_heap_caps.h"
void random_buffer(uint8_t *b, size_t n) { static int f; if (!f) f = open("/dev/urandom", O_RDONLY); if (read(f, b, n) != (ssize_t)n) abort(); }
int main(int c, char **a) {
    const int N = c > 1 ? atoi(a[1]) : 1000; const bool bare = c < 3 || atoi(a[2]); int bad = 0;
    for (int ok = 0; ok < 2; ok++) {
        int good = 0, row = 0, worst = 0, first[PIN_KEYS] = { 0 }, half[PIN_KEYS] = { 0 }; float longest = 0;
        for (int t = 0; t < N; t++) {
            pin_deal d; pin_deal_new(&d, ok); circle_at k[PIN_KEYS]; memset(k, 0, sizeof k); float x[PIN_KEYS], y[PIN_KEYS]; for (int i = 0; i < d.n; i++) { k[i].r = d.r[i]; k[i].bare = bare; }
            circle_fall f; circle_at two[2] = { { .r = STY_PIN_ACT_R, .x = STY_PIN_ACT_X, .y = STY_PIN_ACT_Y }, { .r = STY_PIN_ACT_R, .x = -STY_PIN_ACT_X, .y = STY_PIN_ACT_Y } }; circles_deal(k, d.n, d.in, two, 1 + ok, &f); for (int i = 0; i < d.n; i++) { x[i] = k[i].x; y[i] = k[i].y; half[d.number[i]] += x[i] > 0; } first[d.number[0]]++;
            longest = fmaxf(longest, f.steps / 60.0f / STY_PIN_FAST); heap_caps_free(f.xy); float r[PIN_KEYS]; memcpy(r, d.r, sizeof r); for (int i = 0; i < 1 + ok; i++) { x[d.n + i] = two[i].x; y[d.n + i] = two[i].y; r[d.n + i] = two[i].r; } if (pin_pile_good(x, y, r, d.n + 1 + ok)) { good++; row = 0; } else if (++row > worst) worst = row;
        }
        const int n = 10; float chi = 0; for (int i = 0; i < n; i++) chi += (first[i] - (float)N / n) * (first[i] - (float)N / n) / ((float)N / n);
        printf("%s: %d of %d piles good, at most %d bad ones in a row, still after %.2f s at most; the first to fall, chi squared %.1f (above 30: not fair); right half:", ok ? "with OK" : "six digits", good, N, worst, longest, chi);
        for (int i = 0; i < n; i++) printf(" %.2f", half[i] / (float)N); puts(""); bad |= chi > 30 || longest > 2 || good < N * .7f;
    }
    return bad;
}
