/* him_whole.inc - him.c's rows once more, in whole numbers (whole.h), for a board whose chip has no others. Function by function the same as there, and the same picture:
   tests/host/him/whole.c compares them. */
typedef struct __attribute__((packed, aligned(4))) { fix cx, cy, r, ax, bx, px, py, pr, mid, bend, half, all, shown, end_y, side, steep, rim, high, low, u1, inv, pinv, past; int64_t near2, line2; uint16_t ball, pupil, ink; bool lid, inside; } whole_eye;
/* near(): 2 r goes in once for a shape, as inv, in 2^24ths */
static inline fix inv_of(fix r) { return r > 98304 ? (fix)((1u << 31) / (uint32_t)(r >> 8)) : 0; }   /* 2^24 / 2r, r in 65536ths */
static inline fix FAST_CODE wnear(fix r, fix inv, fix dx, fix dy) {
    const int64_t d2 = (int64_t)dx * dx + (int64_t)dy * dy; fix c;
    if (r > 98304) { const int64_t e = ((int64_t)r * r - d2) >> 16; if (e > r) return FIX1; if (e < -r) return 0; c = 32768 + (fix)((e * inv) >> 24); }
    else c = r + 32768 - root_of(d2);
    return c < 0 ? 0 : c > FIX1 ? FIX1 : c;
}
static inline void FAST_CODE wlay(const shape *s, uint16_t *px, const uint16_t *was, int x, fix v) {
    if (v <= 983) return;
    const uint16_t c = s->solid ? s->colour : was[x]; const uint32_t w = (uint32_t)(v * s->opa + 32768) >> 16; px[x] = w >= 32 ? c : blend(px[x], c, w);
}
static inline void FAST_CODE wlay_all(const shape *s, uint16_t *px, const uint16_t *was, int a, int b, fix v) {
    if (v < 0) v = -v;
    if (v > FIX1) v = FIX1;
    if (v * s->opa < 2064384) { for (int x = a; x <= b; x++) wlay(s, px, was, x, v); return; }
    if (s->solid) { const uint16_t c = s->colour; for (int x = a; x <= b; x++) px[x] = c; } else if (b >= a) memcpy(px + a, was + a, 2 * (size_t)(b - a + 1));
}
static inline void FAST_CODE wtouch(uint32_t *on, fix *v, int a, int b) { for (int x = a; x <= b; x++) { const uint32_t m = 1u << (x & 31); if (!(on[x >> 5] & m)) { on[x >> 5] |= m; v[x] = 0; } } }
static bool FAST_CODE wacross(fix cx, fix r, fix dy, int l, int r0, int *a, int *b, int *c, int *d) {
    const int64_t dy2 = (int64_t)dy * dy, o2 = (int64_t)(r + 32768) * (r + 32768) - dy2; if (o2 <= 0) return false; const fix o = root_of(o2), q = r - 32768; const int64_t i2 = q > 0 ? (int64_t)q * q - dy2 : -1;
    *a = LV_MAX(l, fix_down(cx - o)); *b = LV_MIN(r0, fix_down(cx + o)); if (*a > *b) return false;
    if (i2 > 0) { const fix i = root_of(i2); *c = LV_MAX(*a, fix_up(cx - i - 32768)); *d = LV_MIN(*b, fix_down(cx + i - 32768)); } else *c = *b + 1, *d = *b;
    if (*c > *d) { *c = *b + 1; *d = *b; }
    return true;
}
static void FAST_CODE wfill_row(const him_pic *p, const shape *s, uint16_t *px, const uint16_t *was, int l, int r, int y) {
    const int a = LV_MAX(l, (int)s->x1), b = LV_MIN(r, (int)s->x2), top = y * 32, low = top + 32; if (a > b) return;
    static fix sum[W + 2]; uint32_t on[(W + 2 + 31) / 32] = { 0 }; const fix xl = 0, xr = W * FIX1; bool any = false;   /* one core only: it needs no room of its own on the stack */
    struct { fix x, dy, r, inv, most; int a, b; } dots[24]; int n = 0;
    for (int i = s->at, last = s->at + s->n - 1; i < last; ) {
        const int c = i / CHUNK, e = LV_MIN(last, (c + 1) * CHUNK); if (p->far[c][0] >= low || p->far[c][1] <= top) { i = e; continue; }
        for (const point *q = p->pt + i; i < e; i++, q++) {
            if (q[0].y == q[1].y || (q[0].y <= top && q[1].y <= top) || (q[0].y >= low && q[1].y >= low) || q[0].x == NONE || q[1].x == NONE) continue;
            const bool up = q[0].y > q[1].y; const point *const f = q + up, *const g = q + !up; fix ax = f->x * 2048, bx = g->x * 2048, h;
            if (f->y < top || g->y > low) { const int64_t k = (int64_t)(((g->x - f->x) * 65536) / (g->y - f->y)); if (g->y > low) bx = ax + (fix)(((low - f->y) * k) >> 5); if (f->y < top) ax += (fix)(((top - f->y) * k) >> 5); }
            h = (LV_MIN(g->y, low) - LV_MAX(f->y, top)) * (up ? -2048 : 2048); any = true; if (ax > bx) { const fix t = ax; ax = bx; bx = t; } ax = ax < xl ? xl : ax > xr ? xr : ax; bx = bx < xl ? xl : bx > xr ? xr : bx;
            const int m = ax >> 16, j = bx >> 16; wtouch(on, sum, m, j + 1);
            if (j <= m || (j == m + 1 && (bx & 65535) < 7)) { const fix d = fmul((ax >> 1) + (bx >> 1) - m * FIX1, h); sum[m] += h - d; sum[m + 1] += d; continue; }
            const fix per = (h * 16384) / ((bx - ax) >> 2); fix done = 0, had = 0;
            for (int x = m; x <= j; x++) { const fix u = x == m ? ax & 65535 : 0, v = x == j ? bx & 65535 : FIX1, d = fmul(v - u, per), z = done + fmul(d, FIX1 - ((u + v) >> 1)); sum[x] += z - had; had = z; done += d; }
            sum[j + 1] += h - had;
        }
    }
    for (const point *q = p->pt + s->at + s->n, *const e = q + 2 * s->dots; q < e && n < 24; q += 2) {
        const int d = q->y - top - 16, z = q[1].x + 16; if (d >= z || d <= -z) continue;
        const fix R = q[1].x * 2048, x = q->x * 2048, dy = d * 2048; const int u = LV_MAX(a, fix_down(x - R - 32768)), v = LV_MIN(b, fix_down(x + R + 32768)); if (u > v) continue;
        wtouch(on, sum, u, v); dots[n].x = x; dots[n].dy = dy; dots[n].r = R; dots[n].inv = inv_of(R); dots[n].most = R < 32768 ? 4 * fmul(R, R) : FIX1; dots[n].a = u; dots[n++].b = v;
    }
    if (!any && !n) return;
    fix t = 0; int from = 0;
    for (int w = 0; w <= b >> 5; w++) for (uint32_t m = on[w]; m; m &= m - 1) {
        const int x = w * 32 + __builtin_ctz(m); if (x > b) break;
        if (x > from && x > a && (t > 983 || t < -983)) wlay_all(s, px, was, LV_MAX(a, from), x - 1, t);
        t += sum[x]; from = x + 1; if (x < a) continue;
        fix z = t < 0 ? -t : t;
        for (int i = 0; i < n; i++) if (z < FIX1 && x >= dots[i].a && x <= dots[i].b) { const fix v = wnear(dots[i].r, dots[i].inv, x * FIX1 + 32768 - dots[i].x, dots[i].dy), q = LV_MIN(dots[i].most, v); if (q > z) z = q; }
        wlay(s, px, was, x, z > FIX1 ? FIX1 : z);
    }
    if (t > 983 || t < -983) wlay_all(s, px, was, LV_MAX(a, from), b, t);
}
static void FAST_CODE wdisc_row(uint16_t *px, const uint16_t *was, int l, int r, fix cx, fix cy, fix R, fix inv, uint16_t colour, bool solid, uint32_t opa, int y) {
    const fix dy = y * FIX1 + 32768 - cy; int a, b, c, d; if (!wacross(cx, R, dy, l, r, &a, &b, &c, &d)) return; const fix most = R < 32768 ? 4 * fmul(R, R) : FIX1;
    for (int x = a; x <= b; x++) {
        if (x == c) {                                       /* all of it from here to d */
            if (opa >= 32) { if (solid) for (; x <= d; x++) px[x] = colour; else { memcpy(px + c, was + c, 2 * (size_t)(d - c + 1)); x = d + 1; } }
            else for (; x <= d; x++) px[x] = blend(px[x], solid ? colour : was[x], opa);
            if (x > b) break;
        }
        const fix v = wnear(R, inv, x * FIX1 + 32768 - cx, dy); px[x] = blend(px[x], solid ? colour : was[x], (uint32_t)(LV_MIN(most, v) * (fix)opa + 32768) >> 16);
    }
}
static inline fix wone(fix v) { return v < 0 ? 0 : v > FIX1 ? FIX1 : v; }
static inline uint32_t w32(fix v) { return (uint32_t)(32 * v + 32768) >> 16; }
static void FAST_CODE weye_row(const whole_eye *q, uint16_t *px, const uint16_t *was, int l, int r, uint32_t opa, int y) {
    const fix R = q->r, dy = y * FIX1 + 32768 - q->cy; int a, b, c, d; if (!wacross(q->cx, R, dy, l, r, &a, &b, &c, &d)) return;
    if (!q->lid && q->rim <= 0 && opa >= 32) {
        const fix X = q->cx + q->px, Y = q->cy + q->py; wdisc_row(px, was, l, r, q->cx, q->cy, R, q->inv, q->ball, true, 32, y);
        if (q->inside) { wdisc_row(px, was, l, r, X, Y, q->pr, q->pinv, q->pupil, true, 32, y); return; }
        const fix pY = y * FIX1 + 32768 - Y; for (int x = a; x <= b; x++) { const fix n = wnear(q->pr, q->pinv, x * FIX1 + 32768 - X, pY); if (n > 0) px[x] = blend(px[x], q->pupil, w32(LV_MIN(n, wnear(R, q->inv, x * FIX1 + 32768 - q->cx, dy)))); } return;
    }
    const fix vy = fmul(dy, q->ax), uy = fmul(dy, q->bx);
    for (int x = a; x <= b; x++) {
        const fix dx = x * FIX1 + 32768 - q->cx, v = (fix)(((int64_t)(vy - fmul(dx, q->bx)) * q->u1) >> 24), in = x >= c && x <= d ? FIX1 : wnear(R, q->inv, dx, dy); if (in <= 0) continue;
        const fix ex = dx - q->px, ey = dy - q->py; uint16_t w;
        if (q->lid && v < q->high) w = was[x];
        else {
            w = q->ball; if ((int64_t)ex * ex + (int64_t)ey * ey < q->near2) { const fix n = wnear(q->pr, q->pinv, ex, ey); w = n >= FIX1 ? q->pupil : blend(w, q->pupil, w32(n)); }
            if (q->lid && v < q->low) {
                const fix u = (fix)(((int64_t)(fmul(dx, q->ax) + uy) * q->u1) >> 24), edge = q->mid + fmul(q->bend, fmul(u, u)), slope = 2 * fmul(q->bend, u), k = (fix)((1u << 29) / root32((uint32_t)(FIX1 + fmul(slope, slope)) << 10)), above = fmul(fmul(edge - v, k), R), foot = u + fmul(fmul(v - edge, slope), fmul(k, k)), past = LV_ABS(u) - q->past;
                fix off = LV_ABS(above); if (LV_ABS(foot) > q->past) { const fix e = v - q->end_y; off = fmul(R, root_of((int64_t)past * past + (int64_t)e * e)); }
                const fix hid = LV_MAX(q->all, wone(above + 32768)); if (hid > 0) w = blend(w, was[x], w32(hid));
                const fix on = fmul(q->shown, wone(q->half - off + 32768)); if (on > 0) w = blend(w, q->ink, w32(on));
            } else if (q->all > 0) w = blend(w, was[x], w32(q->all));
        }
        if (q->rim > 0) { const int64_t d2 = (int64_t)dx * dx + (int64_t)dy * dy; if (d2 > q->line2) { const fix g = root_of(d2), k = fmul(wone(g - R + q->rim + 32768), wone((fix)(((int64_t)(fmul(v, R) - fmul(q->side, g)) * q->steep) >> 16) + 32768)); if (k > 0) w = blend(w, q->ink, w32(k)); } }
        px[x] = in >= FIX1 && opa >= 32 ? w : blend(px[x], w, (uint32_t)((fix)opa * in + 32768) >> 16);
    }
}
static void whole_from(whole_eye *to, const eye *q) {       /* once, when the picture is made */
    whole_eye w = { .cx = fix_of(q->cx), .cy = fix_of(q->cy), .r = fix_of(q->r), .ax = fix_of(q->ax), .bx = fix_of(q->bx), .px = fix_of(q->px), .py = fix_of(q->py), .pr = fix_of(q->pr * q->r), .mid = fix_of(q->mid), .bend = fix_of(q->bend), .half = fix_of(q->half),
        .all = fix_of(q->all), .shown = fix_of(q->shown), .end_y = fix_of(q->end_y), .side = fix_of(q->side), .steep = fix_of(LV_MIN(q->steep, 1000)), .rim = fix_of(q->rim), .high = fix_of(q->high), .low = fix_of(q->low), .u1 = (fix)((1u << 24) / q->r + .5f), .past = fix_of(STY_LID_LINE_END), .ball = q->ball, .pupil = q->pupil, .ink = q->ink, .lid = q->lid };
    const float pr = q->pr * q->r, line = LV_MAX(0, q->r - q->rim - .5f); w.inside = sqrtf(q->px * q->px + q->py * q->py) + pr < q->r - .5f; w.inv = inv_of(w.r); w.pinv = inv_of(w.pr); const fix n = fix_of(pr + .6f), e = fix_of(line); w.near2 = (int64_t)n * n; w.line2 = (int64_t)e * e; *to = w;
}
