/* him.c's rows in whole numbers (him_whole.inc) beside those with points: the same pictures, drawn by both. Builds: him.c with -DWHOLE=0, and once more with -DWHOLE=1 and every him_ named whole_ (-include whole_names.h) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "him.h"
him_pic *whole_new(bool); void whole_begin(him_pic *, lv_color_t, lv_color_t), whole_shift(him_pic *, float, float), whole_turn(him_pic *, float), whole_scale(him_pic *, float, float), whole_alpha(him_pic *, float), whole_line(him_pic *, const float (*)[2], int, float, int), whole_brush(him_pic *, const float (*)[2], int, float, float, int),
    whole_fill(him_pic *, const float (*)[2], int, int), whole_disc(him_pic *, float, float, float, int), whole_face(him_pic *, float, float, float, const him_pose *, him_has, bool), whole_dressed(him_pic *, float, float, float, unsigned, him_has, const him_pose *), whole_finish(him_pic *), whole_rows(const him_pic *, uint16_t *, int, int, int, int, int);
static float some(float a, float b) { return a + (b - a) * (rand() / (float)RAND_MAX); }
static uint16_t a[360 * 360], b[360 * 360]; static long off[64], all; static int most;
static void see(int k, bool say) {
    int worst = 0, n = 0; for (int i = 0; i < 360 * 360; i++) if (a[i] != b[i]) { const int d = LV_MAX(LV_MAX(abs((a[i] >> 11) - (b[i] >> 11)), abs((a[i] >> 5 & 63) - (b[i] >> 5 & 63)) / 2), abs((a[i] & 31) - (b[i] & 31))); off[d]++; worst = LV_MAX(worst, d); n++; }
    all += 360 * 360; if (worst > most) most = worst; if (say && worst > 2) printf("  picture %d: %d pixels, the most %d of 31\n", k, n, worst);
}
#define BOTH(f, ...) do { him_##f(p, ##__VA_ARGS__); whole_##f(q, ##__VA_ARGS__); } while (0)
int main(int c, char **v) {
    him_pic *p = him_new(true), *q = whole_new(true);
    for (int k = 0; k < 3000; k++) {                        /* as he is on the screens: his eyes and what else he has, large and small, looking about, shutting them */
        srand(k); const lv_color_t x = lv_color_hex(0xC8D3EA), y = lv_color_hex(0x1C2840); BOTH(begin, k & 1 ? x : y, k & 1 ? y : x); him_pose s = HIM_REST; s.lid = s.lidR = k % 3 ? some(0, 1) : 0; if (k % 5 == 0) s.lidR = some(0, 1); s.px = some(-1, 1); s.py = some(-1, 1); s.pr *= some(.6f, 1.3f); s.mo = k % 7 ? 0 : some(0, 1); s.mc = some(-1, 1);
        const him_has h = { k % 4 == 1, k % 4 == 2, k % 4 >= 2, k % 4 > 0 }; const float X = some(100, 260), Y = some(60, 300), e = some(8, 62); if (k % 9 == 0) { BOTH(shift, X, Y); const float t = some(-.4f, .4f); const unsigned on = rand() & 31; BOTH(turn, t); BOTH(dressed, 0, 0, e, on, h, &s); BOTH(face, 0, 0, e, &s, h, false); } else BOTH(face, X, Y, e, &s, h, k & 2); BOTH(finish);
        for (int i = 0; i < 360 * 360; i++) a[i] = b[i] = (uint16_t)(i * 7); him_rows(p, a, 360, 0, 0, 359, 359); whole_rows(q, b, 360, 0, 0, 359, 359); see(k, true);
    }
    printf("he: of %ld pixels off by one step of 31: %ld, by two: %ld, by more: ", all, off[0] + off[1], off[2]); { long n = 0; for (int i = 3; i < 64; i++) n += off[i]; printf("%ld; the most %d\n", n, most); }
    memset(off, 0, sizeof off); all = most = 0;
    for (int k = 0; k < 400; k++) {                         /* and anything at all, as shake.c */
        srand(k); BOTH(begin, lv_color_hex(k & 1 ? 0xC8D3EA : 0x1C2840), lv_color_hex(k & 1 ? 0x1C2840 : 0xC8D3EA)); const float X = some(0, 360), Y = some(0, 360), t = some(-4, 4), sx = some(-2, 2), sy = some(.01f, 2), al = some(.2f, 1.2f); BOTH(shift, X, Y); BOTH(turn, t); BOTH(scale, sx, sy); BOTH(alpha, al);
        float at[200][2]; const int n = rand() % 200; for (int i = 0; i < n; i++) { at[i][0] = some(-60, 60); at[i][1] = some(-60, 60); } const float w = some(0, 20), w1 = some(0, 9), w2 = some(0, 9), r = some(0, 200), o = some(-400, 400); BOTH(line, at, n, w, HIM_INK); BOTH(fill, at, n % 60, HIM_PAGE); BOTH(brush, at, n % 9, w1, w2, 0x1234); BOTH(disc, o, 0, r, HIM_PAGE); BOTH(finish);
        for (int i = 0; i < 360 * 360; i++) a[i] = b[i] = (uint16_t)(i * 7); him_rows(p, a, 360, 0, 0, 359, 359); whole_rows(q, b, 360, 0, 0, 359, 359); see(k, false);
    }
    printf("anything: of %ld off by one: %ld, by two: %ld, the most %d\n", all, off[0] + off[1], off[2], most); return 0;
}
