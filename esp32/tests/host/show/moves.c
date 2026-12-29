/* moves out.bin parts seed steps events: main/show.c plays by itself; one record of doubles for every step, as show_test.mjs makes of the web app's show. With shapes.txt as a sixth word he is
   drawn every 97 steps, by a pencil that writes down what it is told */
#include <stdio.h>
#include <stdlib.h>
#include SHOW_C
#include "seat.h"                                          /* where his hat rests, from main/him.c itself (show_test.mjs takes it out of there) */
typedef struct { float a, b, c, d, x, y; } mat; struct him_pic { mat m, was[6]; int n; float al; FILE *f; }; static him_pic P = { .m = { 1, 0, 0, 1, 0, 0 }, .al = 1 };
static void mul(him_pic *p, float a, float b, float c, float d, float x, float y) { const mat m = p->m; p->m = (mat){ m.a * a + m.c * b, m.b * a + m.d * b, m.a * c + m.c * d, m.b * c + m.d * d, m.a * x + m.c * y + m.x, m.b * x + m.d * y + m.y }; }
void him_push(him_pic *p) { p->was[p->n++] = p->m; }
void him_pop(him_pic *p) { p->m = p->was[--p->n]; }
void him_shift(him_pic *p, float x, float y) { mul(p, 1, 0, 0, 1, x, y); }
void him_turn(him_pic *p, float a) { mul(p, cosf(a), sinf(a), -sinf(a), cosf(a), 0, 0); }
void him_scale(him_pic *p, float x, float y) { mul(p, x, 0, 0, y, 0, 0); }
void him_alpha(him_pic *p, float a) { p->al = a; }
static void put_shape(him_pic *p, const char *what, const float (*at)[2], int n, float w, int c) {
    const mat m = p->m; fprintf(p->f, "%s %d %.5g %.5g", what, c, w * sqrtf(fabsf(m.a * m.d - m.b * m.c)), p->al); for (int i = 0; i < n; i++) fprintf(p->f, " %.5g %.5g", m.a * at[i][0] + m.c * at[i][1] + m.x, m.b * at[i][0] + m.d * at[i][1] + m.y); fputc('\n', p->f);
}
void him_line(him_pic *p, const float (*at)[2], int n, float w, int c) { put_shape(p, "line", at, n, w, c); }
void him_fill(him_pic *p, const float (*at)[2], int n, int c) { put_shape(p, "fill", at, n, 0, c); }
void him_disc(him_pic *p, float x, float y, float r, int c) { put_shape(p, "disc", (const float[1][2]){ { x, y } }, 1, r, c); }
void him_face(him_pic *p, float cx, float cy, float e, const him_pose *q, him_has h, bool edge) {
    const mat m = p->m; const float *v = (const float *)q; fprintf(p->f, "face %d %d %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g", h.brow | h.lash << 1 | h.nose << 2 | h.mouth << 3, edge, m.a, m.b, m.c, m.d, m.x, m.y, cx, cy, e);
    for (int i = 0; i < 16; i++) fprintf(p->f, " %.5g", v[i]); fputc('\n', p->f);
}
void him_dress(him_pic *p, float cx, float y, float c, unsigned on, float ey, float e, him_has h, float raise, float grow) {
    const mat m = p->m; fprintf(p->f, "dress %u %d %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g %.5g\n", on, h.brow | h.lash << 1 | h.nose << 2 | h.mouth << 3, m.a, m.b, m.c, m.d, m.x, m.y, cx, y, c, ey, e, raise, grow);
}
static uint32_t seed; static float chance(void) { seed += 0x6D2B79F5u; uint32_t t = (seed ^ seed >> 15) * (1u | seed); t = (t + (t ^ t >> 7) * (61u | t)) ^ t; return ((t ^ t >> 14) >> 8) / 16777216.0f; }   /* mulberry32, 24 bits of it */
static void events(int i) {                                 /* the same list as in show_test.mjs */
    if (i % 350) return; const int n = i / 350;
    switch (n % 13) { case 1: show_glance(80, -60); break; case 2: show_nod(); break; case 3: show_sleep(true); break; case 4: show_sleep(false); break; case 5: show_wake(false, (him_has){ 0 }); break; case 6: show_begin(); break;
        case 7: show_goto(n / 13 * 5 % 10); break; case 8: show_day(!style.day, false); break; case 9: show_goto(1 + (n / 13 * 5 + 3) % 9); break; case 10: show_glance(-50, 40); break; case 11: show_wake(true, (him_has){ 0 }); break; case 12: show_begin(); break; }
}
static void lights(int seconds, float dim_s, float off_s) {   /* the light, touched now and then; also as in show_test.mjs. Now and then the show begins anew and says that the light is on */
    show_light l; light_init(&l, 20, dim_s, off_s); l.sure_s = 1;
    for (int i = 1; i <= seconds * 60; i++) {
        light_tick(&l, .0167f); if (i % 1900 == 0) light_ended(&l); int t = -1; if (i % 1000 == 0 || i % 1310 == 0 || i % 9000 == 30) t = light_touch(&l); if (i % 3000 == 100) light_keep(&l, !l.kept); if (i % 1700 == 0) light_stay(&l);
        if (i % 20000 == 0) { light_play(&l); light_hello(&l, 2.2f, 5); }
        fprintf(P.f, "light %d %d %d %d %d %d %d %d %d %d %.5g %.5g %.5g\n", l.level, l.kept, l.mine, l.offer, l.quiet, l.fresh, l.woken, l.shows, light_playing(&l), t, l.idle, l.dark, l.slept);
    }
}
static float any(uint32_t *s) { *s = *s * 1664525u + 1013904223u; return (float)(*s >> 8) / 16777216.0f; }
static int hands(int shows, uint32_t s) {                   /* shows cut off at any moment, by all that a touch, the light and the next show can do: his hands are gone when nothing holds them, in their own size, and only his waking up has the arms */
    const show_look k = { .fall_s = .5f, .random = chance }; const show_parts all = { { true, true, true, true }, true, HIM_HAIR | HIM_TIE | HIM_BUDS | HIM_HAT | HIM_PHONES }; int bad = 0; seed = s;
    for (int n = 0; n < abs(shows); n++) {   /* below 0: so many left alone, twenty minutes each */
        show_open(all, &k); show_begin(); if (any(&s) < .5f) show_goto((int)(any(&s) * LAST)); float free[2] = { 0, 0 }, out = 0; int what = -1;
        for (int cuts = shows < 0 ? 1 : 2 + (int)(any(&s) * 12); cuts > 0; cuts--) {
            for (int i = shows < 0 ? 72000 : (int)(powf(any(&s), 2) * 60 * 14); i > 0; i--) {
                show_step(.0167f); int j = 0; out = home && !waking ? out + .0167f : 0;
                EACH_HAND(H) { free[j] = H->at.f || arms.on ? 0 : free[j] + .0167f; if ((free[j] > 2.5f && H->y.x <= 262) || (arms.on && !waking) || (out > 1 && on(P_HAND))) { if (bad++ < 5) printf("BAD show %d after %d in act %d: hand %d at %g %g, size %g, arms %d waking %d home %d\n", n, what, now, H->side, H->x.x, H->y.x, H->k.x, arms.on, waking, home); return bad; } j++; }
            }
            switch (what = (int)(any(&s) * 11)) { case 0: show_glance(80, -60); break; case 1: case 2: show_nod(); break; case 3: show_sleep(true); break; case 4: show_sleep(false); break; case 5: show_wake(false, (him_has){ 0 }); break; case 6: case 7: show_wake(true, (him_has){ .mouth = true }); break;
                case 8: show_begin(); break; case 9: show_goto((int)(any(&s) * (LAST + 1))); break; case 10: show_mouthless(); break; }
        }
    }
    return bad;
}
int main(int argc, char **v) {
    if (argc == 3) { const int bad = hands(atoi(v[1]), (uint32_t)atoi(v[2])); printf("%d BAD\n", bad); return bad > 0; }
    if (argc == 5) { P.f = fopen(v[1], "w"); lights(atoi(v[2]), (float)atoi(v[3]), (float)atoi(v[4])); fclose(P.f); return 0; }
    const int parts = atoi(v[2]), steps = atoi(v[4]), ev = atoi(v[5]); seed = (uint32_t)atoi(v[3]); FILE *o = fopen(v[1], "wb"); P.f = argc > 6 ? fopen(v[6], "w") : NULL;
    const show_look k = { .fall_s = 0.5f, .marbles = { 1, 2, 3, 4, 5 }, .deep = { 11, 12, 13, 14, 15 }, .random = chance };
    #define PART(p) (parts >> (p) & 1)                        /* by their place in show.c's list */
    show_open((show_parts){ { PART(P_BROW), PART(P_LASH), PART(P_NOSE), PART(P_MOUTH) }, PART(P_HAND), (PART(P_HAIR) ? HIM_HAIR : 0) | (PART(P_TIE) ? HIM_TIE : 0) | (PART(P_BUDS) ? HIM_BUDS : 0) | (PART(P_HAT) ? HIM_HAT : 0) | (PART(P_PHONES) ? HIM_PHONES : 0) }, &k); show_begin();
    for (int i = 1; i <= steps; i++) {
        if (ev) events(i); show_step(.0167f); double r[200] = { 0 }; int n = 0;
        #define OUT(x) r[n++] = (double)(x)
        OUT(now); OUT(stage); OUT(rounds); OUT(got & ~1u); OUT(hat.is); OUT(phones); OUT(balls); OUT(ball.on); OUT(bubble.on); OUT(juggle.J != NULL); OUT(day); OUT(tm); OUT(fmodf(twirl, PI));
        for (int j = 0; j < F_N; j++) { OUT(F.all[j].x); OUT(F.all[j].v); OUT(F.all[j].to); } for (int j = 0; j < B_N; j++) { OUT(B.all[j].x); OUT(B.all[j].v); OUT(B.all[j].to); }
        EACH_HAND(H) { OUT(H->x.x); OUT(H->y.x); OUT(H->r.x); OUT(H->curl.x); OUT(H->point.x); OUT(H->k.x); }
        if (hat.is != H_GONE) { OUT(hat.x); OUT(hat.y); OUT(hat.r); } else n += 3; if (ball.on) { OUT(ball.x); OUT(ball.y); } else n += 2; OUT(bubble.on ? bubble.r : 0);
        for (int j = 0; j < 20; j++) if (j < balls) { OUT(slot[order[j]].x); OUT(slot[order[j]].y); } else n += 2;
        fwrite(r, sizeof r, 1, o);
        if (P.f && i % 97 == 0) { fprintf(P.f, "at %d\n", i); show_draw(&P, i % 2, 20, -30, .8f); if (P.n) return 2; } else if (!P.f) { static him_pose q; pose(&q); }
    }
    fclose(o); if (P.f) fclose(P.f); return 0;
}
