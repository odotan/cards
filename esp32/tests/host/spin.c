/* spin.c: the wheel of Spin a seed thrown with no chip: gcc -O1 -I../../main -I../../core spin.c -lm -o /tmp/spin && /tmp/spin
   A finger is a list of places and moments, as the touch chip gives them, 60 a second or fewer */
#include <stdio.h>
#include <stdlib.h>
#include "spin_wheel.h"
static int bad; static double now;
#define SEE(c, ...) do { if (!(c)) { bad++; printf("BAD "); printf(__VA_ARGS__); puts(""); } } while (0)
/* a finger on the ring r from the middle, at deg, that goes way pixels along it in s seconds */
static void throws(spin_wheel *w, float r, float deg, float way, float s, float hz, float chance) {
    float a = deg / 57.29578f, x = r * cosf(a), y = r * sinf(a); spin_down(w, now); const int n = (int)fmaxf(1, roundf(s * hz));
    for (int i = 1; i <= n; i++) { a = deg / 57.29578f + way / r * i / n; const float X = roundf(r * cosf(a)), Y = roundf(r * sinf(a)); now += s / n; spin_step(w, s / n, now); if (X != x || Y != y) spin_move(w, spin_way(x, y, X - x, Y - y), now); x = X; y = Y; }
    now += .01; spin_up(w, now, chance);
}
static spin_says rests(spin_wheel *w, float *t) { spin_says is = SPIN_GOES; for (*t = 0; is == SPIN_GOES && *t < 90; *t += .016f) { now += .016; is = spin_step(w, .016f, now); } return is; }
int main(void) {
    float t; for (int hz = 20; hz <= 120; hz += 20) for (int r = 90; r <= 160; r += 35) for (int side = -1; side <= 1; side += 2) for (int deg = 0; deg < 360; deg += 45) {
        spin_wheel w = { 0 }; throws(&w, r, deg, side * 110, .07f, hz, .5f); const float from = w.ang; const spin_says is = rests(&w, &t); const float far = fabsf(w.ang - from) / 360;
        SEE(is == SPIN_STOPS && (w.ang > from) == (side > 0), "%d Hz r %d at %d: it goes that way and stops", hz, r, deg); SEE(far >= STY_SPIN_TURNS0 && far <= STY_SPIN_TURNS1 + 1.2f, "%d Hz r %d at %d: %g turns", hz, r, deg, far); SEE(t < 25, "%g s", t);
    }
    spin_wheel w = { 0 }; throws(&w, 140, 0, 40, 2, 60, .5f); SEE(rests(&w, &t) == SPIN_BACK && fabsf(w.ang) < 1, "a slow one goes back and counts for nothing: %g", w.ang);
    int had[STY_SPIN_N] = { 0 }; const int many = 200 * STY_SPIN_N; for (int i = 0; i < many; i++) { w = (spin_wheel){ 0 }; throws(&w, 140, 90, 90, .06f, 60, (i + .5f) / many); rests(&w, &t); had[((int)lrintf(w.ang / 360 * STY_SPIN_N) % STY_SPIN_N + STY_SPIN_N) % STY_SPIN_N]++; }
    int least = many, most = 0; for (int i = 0; i < STY_SPIN_N; i++) { least = had[i] < least ? had[i] : least; most = had[i] > most ? had[i] : most; } SEE(least > 180 && most < 220, "the same throw, any chance: each number as often, %d to %d of 200", least, most);
    printf("%d BAD\n", bad); return bad != 0;
}
