/* spin.c: the wheel of Spin a seed flicked with no chip: gcc -O1 -I../../main -I../../core spin.c -lm -o /tmp/spin && /tmp/spin
   A finger is a list of places and moments, as the touch chip gives them, 60 a second or fewer, some of them left out */
#include <stdio.h>
#include <stdlib.h>
#include "spin_wheel.h"
static int bad; static double now; static float hz = 60;
#define SEE(c, ...) do { if (!(c)) { bad++; printf("BAD "); printf(__VA_ARGS__); puts(""); } } while (0)
static bool rest(spin_wheel *w, float s) { bool r = false; for (float t = 0; t < s; t += .016f) { now += .016; r |= spin_step(w, .016f, now); } return r; }
/* a finger on the ring r from the middle, at deg, that goes way pixels along it in s seconds, and off after late */
static void flick(spin_wheel *w, float r, float deg, float way, float s, float late) {
    float a = deg / 57.29578f, x = r * cosf(a), y = r * sinf(a); spin_down(w, now); const int n = (int)fmaxf(1, roundf(s * hz));
    for (int i = 1; i <= n; i++) { a = deg / 57.29578f + way / r * i / n; const float X = roundf(r * cosf(a)), Y = roundf(r * sinf(a)); now += s / n; spin_step(w, s / n, now); if (X != x || Y != y) spin_move(w, spin_way(x, y, X - x, Y - y), now); x = X; y = Y; }
    for (float t = 0; t < late; t += .016f) { now += .016; spin_step(w, .016f, now); } now += .01; spin_up(w, now);
}
int main(void) {
    spin_wheel w; const float rs[] = { 60, 90, 120, 160 }, ways[] = { 12, 30, 60, 110 }, times[] = { .016f, .033f, .05f, .09f, .15f };
    for (hz = 20; hz <= 120; hz += 20) for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) for (int k = 0; k < 5; k++) for (int side = -1; side <= 1; side += 2) for (int deg = 0; deg < 360; deg += 45) {
        w = (spin_wheel){ 0 }; const float way = ways[j], s = times[k], f = way / rs[i] * 57.29578f / fmaxf(s, .03f); flick(&w, rs[i], deg, side * way, s, 0); const float one = fabsf(w.v);
        SEE(w.turns && (w.v > 0) == (side > 0), "%g Hz r %g way %g in %g s: it turns that way (%g)", hz, rs[i], way, s, w.v); if (f > 500 && way <= rs[i]) SEE(one > 1.5f * f && one < 5 * f, "%g Hz r %g way %g in %g s: %g of a finger's %g", hz, rs[i], way, s, one, f);
        float was = one; for (int q = 0; q < 5; q++) { rest(&w, .15f); const float left = fabsf(w.v); SEE(left > .85f * was - 30, "it keeps its speed between"); flick(&w, rs[i], deg, side * way, s, 0); was = fabsf(w.v); SEE(was > left + .8f * one || was >= STY_SPIN_MOST, "%g Hz r %g way %g in %g s: hit %d adds: %g, %g, one %g", hz, rs[i], way, s, q, left, was, one); }
        if (way >= 30 && s <= .05f) SEE(was > 1.5f * STY_SPIN_BLUR1, "six hits: too fast to see: %g", was);
    }
    hz = 60; w = (spin_wheel){ 0 }; for (int i = 0; i < 6; i++) { flick(&w, 120, 90, 60, .05f, 0); rest(&w, .15f); } const float fast = w.v;
    spin_down(&w, now); rest(&w, .1f); SEE(w.v > .99f * fast, "a finger that lands on it doesn't slow it"); spin_up(&w, now); SEE(w.v > .99f * fast, "nor one that only touches"); spin_down(&w, now); rest(&w, 2.5f); SEE(fabsf(w.v) < 8, "one that rests stops it: %g", w.v); spin_up(&w, now); SEE(rest(&w, .1f) && !w.turns, "and then it counts");
    for (int i = 0; i < 4; i++) { flick(&w, 120, 90, 60, .05f, 0); rest(&w, .1f); } const float one = w.v; flick(&w, 120, 90, -60, .05f, 0); SEE(w.v < one * .8f, "a hit against it slows it: %g, %g", one, w.v); for (int i = 0; i < 6; i++) flick(&w, 120, 90, -60, .05f, 0); SEE(w.v < 0, "and turns it round");
    w = (spin_wheel){ 0 }; flick(&w, 120, 0, 120, 1.5f, 0); SEE(fabsf(w.ang - 57.3f) < 6, "slowly it goes with the finger: %g", w.ang); w = (spin_wheel){ 0 }; flick(&w, 120, 0, 120, 1, .4f); SEE(fabsf(w.v) < 1 && rest(&w, .1f), "held at the end it stays, and counts: %g", w.v);
    w = (spin_wheel){ 0 }; flick(&w, 120, 0, 200, .1f, 0); float t = 0; while (!rest(&w, .016f) && t < 60) t += .016f; SEE(t > 5 && t < 20, "one flick runs %g s", t); w = (spin_wheel){ 0 }; for (int i = 0; i < 40; i++) flick(&w, 120, 0, 200, .05f, 0); SEE(w.v <= STY_SPIN_MOST, "never more than the most"); t = 0; while (!rest(&w, .016f) && t < 60) t += .016f; SEE(t < 30, "and it still comes to rest: %g s", t);
    printf("%d BAD\n", bad); return bad != 0;
}
