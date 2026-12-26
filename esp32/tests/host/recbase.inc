#include "pvh.c"
void rec_feed(const int32_t *raw, int n); bool rec_work(void); bool rec_read_on(void); static bool pumps = true;
static void pump(int ms) {                                   /* the microphone, the card and the headphones: a made-up voice */
    static float owe, ph, env, to; static int hold; if (!pumps) return;
    if (rec_on()) { owe += ms * 24; int32_t raw[256]; while (owe >= 256) { owe -= 256; if (--hold <= 0) { hold = 6 + rand() % 14; to = rand() % 4 ? .25f + (rand() % 100) / 140.0f : .02f; } for (int i = 0; i < 256; i++) { env += (to - env) * .002f; ph += .06f + .02f * env; raw[i] = (int32_t)(9000 * env * (sinf(ph) + .5f * sinf(2.1f * ph))); } rec_feed(raw, 256); } rec_work(); }
    static float play; if (rec_playing()) { rec_read_on(); play += ms * 48; while (play >= 480) { play -= 480; int16_t b[960] = { 0 }; rec_mix(b, 480); } } else if (rec_sounds()) { int16_t b[960]; rec_mix(b, 480); rec_read_on(); } }
static void run_p(int ms) { for (int t = 0; t < ms; t += 10) { pump(10); run(10); } }
#define run run_p
