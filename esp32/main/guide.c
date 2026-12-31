/* guide.c: see guide.h. The same steps in the same order as js/circle-guide.js; docs/guide/build/tests/same.cjs runs both and compares them. */
#include "guide.h"
#include "guide_data.h"
#include <math.h>
#include <string.h>
typedef struct { float x, v, to, w, z; } spring;
enum { UP, ROOM, MOUTH, OPEN, NOD, SPRINGS };
static spring sp[SPRINGS] = { { 0, 0, 0, GD_SPRING_UP }, { 0, 0, 0, GD_SPRING_ROOM }, { 0, 0, 0, GD_SPRING_MOUTH }, { 0, 0, 0, GD_SPRING_OPEN }, { 0, 0, 0, GD_SPRING_NOD } };
#define QUEUE 16
static struct { guide_now now; const guide_api *api; int screen; uint32_t t, wait, idle; uint8_t queue[QUEUE]; int at, n; bool home, from_home, low, still, told_back, told_pad; } g = { .now = { .line = -1 }, .screen = -1 };
#define L GD_LINE[g.now.line]

static void add(int id) { if (g.n < QUEUE) g.queue[g.n++] = (uint8_t)id; }
static bool pulls(void) { return g.home && g.api->pulls && g.api->pulls(); }
static void fill(void) {                                    /* what he says on this screen, in order */
    g.at = g.n = 0; if (g.screen < 0) return;
    if (pulls()) { add(GD_PULL); add(GD_UP); } add(GD_SCREEN[g.screen].line); if (!g.home && g.from_home && !g.low && !g.told_back) add(GD_BACK);
    const int k = GD_SCREEN[g.screen].tips; if (k < 0) return;
    for (int i = 0; i < GD_TIPS[k].n; i++) { const int id = GD_TIPS[k].first + i; if (g.api->has && g.api->has(GD_LINE[id].circle)) add(id); }
}
static void phase(int p) { g.now.phase = p; g.t = g.now.t = 0; }
static void say(int id) {
    g.wait = sp[UP].to > 0 ? GD_AGAIN_MS : GD_UP_MS; g.now.line = id; g.now.shown = 0; g.now.ink = 0; sp[UP].to = sp[ROOM].to = 1; phase(GUIDE_UP); if (id == GD_BACK) g.told_back = true; if (id == GD_PAD) g.told_pad = true;
}
static void down(void) { sp[UP].to = sp[ROOM].to = sp[MOUTH].to = sp[OPEN].to = 0; g.at = g.n = 0; phase(GUIDE_DOWN); }
static void next(void) { if (g.at < g.n) say(g.queue[g.at++]); else down(); }
static float opening(void) {                                /* how far his mouth is open now */
    for (int i = L.syl; i < L.syl + L.syls; i++) if (g.t >= GD_SYL[i].at && g.t < (uint32_t)GD_SYL[i].at + GD_SYL[i].len) { const float q = (float)(g.t - GD_SYL[i].at) / GD_SYL[i].len * 1.06f; return GD_SYL[i].open / 100.0f * sinf(3.14159265f * fminf(1, q)); }
    return 0;
}
static bool rest(void) { for (int i = 0; i < SPRINGS; i++) if (sp[i].x != sp[i].to || sp[i].v != 0) return false; return true; }
static uint32_t stand(void) { const uint32_t s = L.stay < 0 ? (g.at < g.n ? GD_TIP_STAY_MS : GD_STAY_MS) : L.stay; return g.at < g.n && g.now.line != GD_PULL && s > GD_TIP_STAY_MS ? GD_TIP_STAY_MS : s; }

void guide_start(const guide_api *a) { g.api = a; }
void guide_open(int screen, bool home, bool from_home, bool low, bool still) {
    guide_close(); for (int i = 0; i < SPRINGS; i++) sp[i].x = sp[i].v = sp[i].to = 0;
    g.now = (guide_now){ .line = -1 }; g.t = g.idle = 0; g.screen = screen; g.home = home; g.from_home = from_home; g.low = low; g.still = still; g.at = g.n = 0;
    if (screen < 0 || screen >= GD_SCREENS || !g.api || !g.api->on()) return;
    const int n = g.api->seen(screen); g.now.held = GD_LINE[GD_SCREEN[screen].line].before && n <= GD_FIRST;
    if (n <= GD_FIRST) { fill(); phase(GUIDE_WAIT); } else if (pulls()) { add(GD_PULL); add(GD_UP); phase(GUIDE_WAIT); } else phase(GUIDE_IDLE);
}
void guide_close(void) { if (g.now.phase != GUIDE_OFF) down(); g.now.held = false; }
bool guide_event(int line) { if (!g.api || !g.api->on()) return false; g.at = g.n = 0; say(line); g.now.held = true; return true; }
void guide_press(void) { if (g.now.phase == GUIDE_IDLE) g.idle = 0; else if (g.now.phase != GUIDE_OFF && g.now.phase != GUIDE_DOWN) { down(); g.now.held = false; } }
bool guide_again(void) {
    if (!g.api || !g.api->on() || (g.now.phase != GUIDE_OFF && g.now.phase != GUIDE_IDLE && g.now.phase != GUIDE_DOWN)) return false;
    fill(); if (!g.n) return false; phase(GUIDE_WAIT); return true;
}
bool guide_step(uint32_t ms) {
    if ((g.now.phase == GUIDE_OFF) && rest()) { g.now.busy = false; return false; }   /* most of the time: nothing to do */
    const guide_now was = g.now; g.t += ms;
    switch (g.now.phase) {
    case GUIDE_WAIT: if (g.t >= GD_WAIT_MS) next(); break;
    case GUIDE_UP: if (g.t >= g.wait) { phase(GUIDE_IN); sp[MOUTH].to = 1; } break;
    case GUIDE_IN: if (g.t >= GD_MOUTH_IN_MS) { phase(GUIDE_TALK); g.now.ink = 1; } break;
    case GUIDE_AFTER: if (g.t >= (L.mood == GD_MOOD_GLAD ? GD_GLAD_MS : GD_AFTER_MS)) { phase(GUIDE_STAND); sp[MOUTH].to = 0; if (g.at >= g.n && !g.told_pad && !GD_IS_EVENT(g.now.line) && g.api->pad && g.api->pad()) { g.at = g.n = 0; add(GD_PAD); } } break;   /* the first screen with a pad: how it is used, last */
    case GUIDE_STAND: if (g.t >= stand()) { if (g.at < g.n) phase(GUIDE_BETWEEN); else down(); } break;
    case GUIDE_BETWEEN: if (g.t >= GD_BETWEEN_MS) next(); break;
    case GUIDE_DOWN: if (g.t >= GD_AWAY_MS) { phase(GUIDE_OFF); g.now.held = false; g.now.line = -1; g.now.shown = 0; g.idle = 0; } break;
    case GUIDE_IDLE: if ((g.idle += ms) >= GD_IDLE_MS) { fill(); phase(GUIDE_WAIT); g.t = GD_WAIT_MS; } break;
    }
    if (g.now.phase == GUIDE_TALK) {
        int n = 0; while (n < L.words && GD_WORD[L.word + n].at <= g.t) n++;
        if (n != g.now.shown) { g.now.shown = n; sp[NOD].v += GD_NOD_V; }
        sp[OPEN].to = opening(); if (g.t >= L.end) { phase(GUIDE_AFTER); sp[OPEN].to = 0; }
    }
    if (g.now.phase == GUIDE_BETWEEN || g.now.phase == GUIDE_DOWN) g.now.ink = fmaxf(0, g.now.ink - (float)ms / GD_FADE_MS);
    if (g.still) for (int i = 0; i < SPRINGS; i++) { sp[i].x = sp[i].to; sp[i].v = 0; }
    else for (float t = ms / 1000.0f; t > 1e-6f; t -= 1 / 120.0f) {
        const float d = fminf(1 / 120.0f, t);
        for (int i = 0; i < SPRINGS; i++) { spring *s = &sp[i]; s->v += ((s->to - s->x) * s->w * s->w - 2 * s->z * s->w * s->v) * d; s->x += s->v * d; if (fabsf(s->v) < 0.004f && fabsf(s->to - s->x) < 0.0008f) { s->x = s->to; s->v = 0; } }
    }
    g.now.t = g.t; g.now.up = sp[UP].x; g.now.room = sp[ROOM].x; g.now.mouth = sp[MOUTH].x; g.now.open = sp[OPEN].x; g.now.nod = sp[NOD].x;
    g.now.busy = (g.now.phase != GUIDE_OFF && g.now.phase != GUIDE_IDLE) || !rest();
    return was.up != g.now.up || was.room != g.now.room || was.mouth != g.now.mouth || was.open != g.now.open || was.nod != g.now.nod || was.ink != g.now.ink || was.shown != g.now.shown || was.phase != g.now.phase || was.line != g.now.line;
}
const guide_now *guide_is(void) { return &g.now; }
int guide_look(int *circle) {
    if (g.now.line < 0 || g.now.phase == GUIDE_OFF || g.now.phase == GUIDE_IDLE || g.now.phase == GUIDE_DOWN) return -1;
    if (circle) *circle = L.circle;
    return g.now.phase == GUIDE_TALK && g.t >= L.line2 ? L.look[1] : g.now.phase <= GUIDE_TALK ? L.look[0] : L.then;
}
int guide_mood(void) { return g.now.line >= 0 && g.now.phase != GUIDE_DOWN ? L.mood : GD_MOOD_NONE; }
int guide_lines(uint8_t *id, int most) {
    int n = 0; if (GD_IS_EVENT(g.now.line) || g.screen < 0) { if (g.now.line >= 0) id[n++] = (uint8_t)g.now.line; return n; }
    id[n++] = GD_SCREEN[g.screen].line; id[n++] = g.home ? GD_PULL : GD_BACK; if (g.home) id[n++] = GD_UP; if (g.api->pad && g.api->pad()) id[n++] = GD_PAD;
    const int k = GD_SCREEN[g.screen].tips; for (int i = 0; k >= 0 && i < GD_TIPS[k].n && n < most; i++) if (g.api->has && g.api->has(GD_LINE[GD_TIPS[k].first + i].circle)) id[n++] = GD_TIPS[k].first + i;
    return n;
}
