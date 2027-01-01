#include "roam.h"
#include <math.h>
#include "esp_random.h"
#include "styles_defaults.h"
static float rnd(float a, float b) { return a + (b - a) * (float)(esp_random() / 4294967296.0); }
static void goes(roam_ball *b, float way) { const float v = b->much * rnd(STY_ROAM_SPEED0, STY_ROAM_SPEED1); b->vx = v * cosf(way); b->vy = v * sinf(way); }
void roam_put(roam_ball *b, float x, float y, float r, float much) { *b = (roam_ball){ .x = x, .y = y, .r = r, .much = much }; goes(b, rnd(0, 6.2832f)); }
/* n: the way back in from what it touches. What went on into it turns round, and a bit more or less; never along the edge, where it would hang */
static void off(roam_ball *b, float nx, float ny) {
    const float in = b->vx * nx + b->vy * ny; if (in >= 0) return; const float out = atan2f(ny, nx);
    float to = atan2f(b->vy - 2 * in * ny, b->vx - 2 * in * nx) + rnd(-STY_ROAM_TURN, STY_ROAM_TURN) - out; to = fmaxf(-STY_ROAM_WIDEST, fminf(STY_ROAM_WIDEST, remainderf(to, 6.2832f))); goes(b, out + to);
}
static void inside(roam_ball *b, float top, float low) {
    const float d = hypotf(b->x, b->y), R = STY_ROAM_RIM - b->r; if (d > R && d > 0) { const float nx = -b->x / d, ny = -b->y / d; b->x = -nx * R; b->y = -ny * R; off(b, nx, ny); }
    if (b->y + b->r > low) { b->y = low - b->r; off(b, 0, -1); } if (b->y - b->r < top) { b->y = top + b->r; off(b, 0, 1); }
}
void roam_step(roam_ball *b, int n, float dt, float top, float low) {
    for (int i = 0; i < n; i++) if (!b[i].still && !b[i].gone) { b[i].x += b[i].vx * dt; b[i].y += b[i].vy * dt; inside(&b[i], top, low); }
    for (int p = 0; p < n; p++) for (int q = p + 1; q < n; q++) {
        roam_ball *const a[2] = { &b[p], &b[q] }; if (a[0]->gone || a[1]->gone) continue; const float dx = a[1]->x - a[0]->x, dy = a[1]->y - a[0]->y, d = hypotf(dx, dy), in = a[0]->r + a[1]->r + STY_ROAM_GAP - d; if (in <= 0 || d <= 0) continue; const float nx = dx / d, ny = dy / d, all = a[0]->still || a[1]->still ? 1 : .5f;
        for (int i = 0; i < 2; i++) if (!a[i]->still) { const float s = i ? 1 : -1; a[i]->x += s * nx * in * all; a[i]->y += s * ny * in * all; off(a[i], s * nx, s * ny); inside(a[i], top, low); }
    }
}
void roam_away(roam_ball *b, float top, float low) {
    const float x = b->x, y = b->y; for (int i = 0; i < 40; i++) { b->y = rnd(top + b->r, low - b->r); const float w = sqrtf(fmaxf(0, (STY_ROAM_RIM - b->r) * (STY_ROAM_RIM - b->r) - b->y * b->y)); b->x = rnd(-w, w); if (hypotf(b->x - x, b->y - y) > STY_ROAM_AWAY) break; }
    goes(b, rnd(0, 6.2832f));
}
float roam_beside(float x, float y, float out, float r, float edge, const roam_box *b, int n) {
    float best = 1e9f, got = -1.5708f; for (int i = 0; i < 48; i++) {
        const float u = (i + 1) / 2 * (i & 1 ? 1 : -1) * 6.2832f / 48, a = -1.5708f + u, X = x + out * cosf(a), Y = y + out * sinf(a); float bad = .1f * fabsf(u) / 3.1416f + .6f * fmaxf(0, sinf(a)) + 20 * fmaxf(0, hypotf(X, Y) + r - edge) / r;
        for (int k = 0; k < n; k++) { const float dx = fmaxf(0, fmaxf(b[k].x0 - X, X - b[k].x1)), dy = fmaxf(0, fmaxf(b[k].y0 - Y, Y - b[k].y1)); bad += 2 * fmaxf(0, r + 2 - hypotf(dx, dy)) / r; } if (bad < best) { best = bad; got = a; }
    } return got;
}
