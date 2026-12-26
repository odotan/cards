/* he wakes up, from main/show.c, on a computer: wake_host [stop at step]: for every step (60 a second) the lines he is drawn with, as "line n x y ...", and "face lid lidR mouth"; stop: a touch then */
#include <stdio.h>
#include <stdlib.h>
#include SHOW_C
typedef struct { float a, b, c, d, x, y; } mat; struct him_pic { mat m, was[8]; int n; }; static him_pic P = { .m = { 1, 0, 0, 1, 0, 0 } };
static void mul(him_pic *p, float a, float b, float c, float d, float x, float y) { const mat m = p->m; p->m = (mat){ m.a * a + m.c * b, m.b * a + m.d * b, m.a * c + m.c * d, m.b * c + m.d * d, m.a * x + m.c * y + m.x, m.b * x + m.d * y + m.y }; }
void him_push(him_pic *p) { p->was[p->n++] = p->m; } void him_pop(him_pic *p) { p->m = p->was[--p->n]; }
void him_shift(him_pic *p, float x, float y) { mul(p, 1, 0, 0, 1, x, y); } void him_turn(him_pic *p, float a) { mul(p, cosf(a), sinf(a), -sinf(a), cosf(a), 0, 0); } void him_scale(him_pic *p, float x, float y) { mul(p, x, 0, 0, y, 0, 0); }
void him_alpha(him_pic *p, float a) { (void)p; (void)a; }
void him_line(him_pic *p, const float (*at)[2], int n, float w, int c) { const mat m = p->m; (void)c; printf("line %.4f", w); for (int i = 0; i < n; i++) printf(" %.4f %.4f", m.a * at[i][0] + m.c * at[i][1] + m.x, m.b * at[i][0] + m.d * at[i][1] + m.y); putchar('\n'); }
void him_brush(him_pic *p, const float (*at)[2], int n, float a, float b, int c) { (void)p; (void)at; (void)n; (void)a; (void)b; (void)c; }
void him_fill(him_pic *p, const float (*at)[2], int n, int c) { float s = 0; for (int i = 0; i < n; i++) s += at[i][0] + at[i][1]; if (s != s) exit(3); (void)p; (void)c; }
void him_disc(him_pic *p, float x, float y, float r, int c) { (void)p; (void)x; (void)y; (void)r; (void)c; }
int him_curve(float (*out)[2], int most, const float a[2], const float b[2], const float c[2], const float d[2]) { (void)most; (void)b; (void)c; (void)d; out[0][0] = a[0]; out[0][1] = a[1]; return 1; }
void him_face(him_pic *p, float cx, float cy, float e, const him_pose *q, him_has h, bool edge) { (void)p; (void)cx; (void)edge; printf("face %.4f %.4f %.4f %.4f %.4f %.4f %d\n", cy, e, q->lid, q->lidR, q->mw, q->mo, h.mouth); }
void him_dress(him_pic *p, float cx, float y, float c, unsigned on, float ey, float e, him_has h, float raise, float grow) { (void)p; (void)cx; (void)y; (void)c; (void)on; (void)ey; (void)e; (void)h; (void)raise; (void)grow; }
float him_seat(him_has h, unsigned on) { (void)h; (void)on; return 2; }
static float chance(void) { static uint32_t s = 7; s = s * 1103515245u + 12345u; return (s >> 8 & 0xFFFF) / 65536.0f; }
int main(int n, char **v) {
    const int stop = n > 1 ? atoi(v[1]) : -1; show_parts may = { .face = { true, true, true, true }, .hand = true, .wear = 31 }; show_look look = { .fall_s = .5f, .random = chance };
    show_open(may, &look); show_wake(true, (him_has){ 0 }); for (int i = 0; i < 230; i++) { show_step(1 / 60.0f); if (i == stop) show_glance(40, 40); printf("step %d waking %d hand %d y %.3f\n", i, show_waking(), on(P_HAND), R.y.x); show_draw(&P, false, 0, 0, 1); }
    return 0;
}
