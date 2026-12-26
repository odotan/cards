#include "rows.h"
#include "styles_defaults.h"
#include <math.h>
#include <string.h>

float rows_half(float y, float high, float R) { const float h = fabsf(y) + high, r = STY_TEXT_EDGE * R; return h >= r ? 0 : sqrtf(r * r - h * h); }

int rows_fit(const float *w, int n, float space, const rows_at *o, uint8_t out[ROWS_MAX]) {
    if (n < 1) return 0;
    if (n > ROWS_WORDS) n = ROWS_WORDS;
    float sum[ROWS_WORDS + 1], best = 9; int best_rows = 0; sum[0] = 0; for (int i = 0; i < n; i++) sum[i + 1] = sum[i] + w[i];
    #define WIDE(a, b) (sum[b] - sum[a] + ((b) - (a) - 1) * space)                  /* the words a to b - 1 on one row */
    for (int rows = 1; rows <= n && rows <= ROWS_MAX; rows++) {
        float cost[2][ROWS_WORDS + 1]; int8_t from[ROWS_MAX][ROWS_WORDS + 1]; const float mean = WIDE(0, n) / rows;
        for (int b = 0; b <= n; b++) cost[0][b] = INFINITY;
        cost[0][0] = 0;
        for (int i = 0; i < rows; i++) {
            const float *const was = cost[i & 1]; float *const c = cost[(i + 1) & 1], y = o->y + i * o->lh; if (o->low < o->down) y = y < o->low ? o->low : y > o->down ? o->down : y;
            const float room = fminf(o->most, 2 * rows_half(y, o->high, o->R));
            for (int b = 0; b <= n; b++) { c[b] = INFINITY; from[i][b] = -1; }
            for (int b = i + 1; b <= n; b++) for (int a = b - 1; a >= i; a--) {
                const float l = WIDE(a, b); if (l > room && !(b - a == 1 && rows == n)) break;
                const float v = was[a] + (l - mean) * (l - mean); if (v < c[b]) { c[b] = v; from[i][b] = (int8_t)a; }
            }
        }
        if (isinf(cost[rows & 1][n])) continue;
        uint8_t is[ROWS_MAX]; float lo = INFINITY, hi = 0; for (int i = rows - 1, b = n; i >= 0; i--) { const int a = from[i][b]; const float l = WIDE(a, b); lo = fminf(lo, l); hi = fmaxf(hi, l); is[i] = (uint8_t)(b - a); b = a; }
        const float uneven = hi > 0 ? 1 - lo / hi : 0; if (!best_rows || uneven < best - .08f) { best = uneven; best_rows = rows; memcpy(out, is, sizeof is); }
        if (best <= STY_TEXT_EVEN || rows >= best_rows + STY_TEXT_MORE) break;       /* a row more only where it makes them clearly more alike */
    }
    #undef WIDE
    if (!best_rows) { best_rows = n < ROWS_MAX ? n : ROWS_MAX; memset(out, 1, best_rows); if (n > ROWS_MAX) out[ROWS_MAX - 1] = (uint8_t)(n - ROWS_MAX + 1); }
    return best_rows;
}
