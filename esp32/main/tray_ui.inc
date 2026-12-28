/* tray_ui.inc: the swap tray's pages, Extras > Swap tray; ui.c takes it in. SAMPLES ONLY: no real coin moves, nothing is signed, and the first page and the button say so.
   The same as the web app's js/circle-swap.js, line for line where it moves: swap.c has the rules and the rings, shared/styles.js swap the numbers, shared/menu.js swap the words. The trays stay until it restarts.
   Lengths are in radii of the glass, from its middle; angles go clockwise, slot 0 at the top. */
#define TAU_ 6.2831853f
#define SWP_RING (STY_TRAY_R - STY_TRAY_RING)
#define SWP_INNER (SWP_RING - STY_TRAY_TRAY)
#define SWP_PEOPLE (STY_TRAY_R - STY_TRAY_RING / 2)
#define SWP_COINS (SWP_RING - STY_TRAY_TRAY / 2)
static EXT_RAM_BSS_ATTR swap_wheel swp_w[STY_TRAY_WHEELS_N]; static int swp_n, swp_i, swp_slot; static uint8_t swp_step = 3;   /* swp_i: the tray that is open, swp_slot: the slot whose page is; swp_step: the amount set last */
typedef struct { float x, y, vx, vy, r, t, calm, k; uint32_t from[2], to[2]; bool has, free, gone; } swp_body;   /* where someone is, turning with the people's ring; free: on the way; from, to, k: they take their slot's color */
typedef struct { float x, y, r; } swp_spot;                  /* and on the screen */
typedef struct { float a, x, y; uint32_t t; } swp_mark;      /* where a finger was */
enum { SW_SET, SW_ASK, SW_SPIN, SW_DONE };                   /* people and coins are put in place; shall it spin; it turns; who got what stands there until somebody says Done */
enum { FG_NONE, FG_IDLE, FG_HELP, FG_NEXT, FG_HUB, FG_PUSH, FG_WAIT, FG_TURN, FG_HOLD };
static struct {
    lv_obj_t *scr, *o, *over, *top, *top_l, *side[2], *dial[2], *under[2]; lv_timer_t *t; uint32_t last; swap_wheel *w;
    int mode; bool scene, busy; float nf, part[2], look, fade, hold, press; int shift;   /* part: how far the people's ring and the tray are turned, in clicks; look: how the slots stand, radians; scene: the circles round it are to be others */
    struct { bool on; int part, dir; float v; } ask; struct { bool on, free; int part; float p0, p1, t, T; } spin; struct { bool on; float t, from[2]; } home;
    float shown; int8_t coin[SWAP_SLOTS]; uint8_t step[SWAP_SLOTS];   /* what landed, as it comes apart */
    int how, held, hover, on, slot, turns; bool turning; float hx, hy, hr, dx, dy, x0, y0, a0; uint32_t t0; swp_mark far[12]; int far_n;   /* the finger */
    bool demo; int demo_i; float demo_t; float quiet, last_step;
    swp_body body[SWAP_PEOPLE]; swp_spot spot[SWAP_PEOPLE]; uint32_t pair[SWAP_SLOTS][2]; uint16_t c[SWAP_SLOTS + 1], tray[SWAP_SLOTS + 1]; swap_ray ray[2 * SWAP_RAYS(SWAP_SLOTS)];
} *swp;
static swap_wheel *swp_now(void) {
    if (!swp_n) { static const int8_t a[4] = { 0, 1, 1, 2 }, c[5][2] = { { 0, 3 }, { 2, 7 }, { 1, 4 }, { 2, 6 }, { 1, 5 } }; swp_n = 2; swap_make(&swp_w[0], 1, 3); swap_make(&swp_w[1], 2, 2); for (int p = 0; p < 4; p++) swp_w[0].who[p] = a[p]; swp_w[1].who[0] = 0; swp_w[1].who[1] = 1; for (int i = 0; i < 5; i++) { swap_wheel *w = &swp_w[i > 2]; const int k = i > 2 ? i - 3 : i; w->coin[k] = c[i][0]; w->step[k] = (uint8_t)c[i][1]; } }
    return &swp_w[LV_MIN(swp_i, swp_n - 1)];
}
static float swp_wrap(float a) { return a - TAU_ * floorf(a / TAU_ + .5f); }
static float swp_near(float v, float to, float rate, float dt) { return v + (to - v) * (1 - expf(-rate * dt)); }
static float swp_st(void) { return TAU_ / swp->nf; }
static void swp_at(float slot, float d, float *x, float *y) { const float a = swp->look + slot * swp_st(); *x = sinf(a) * d; *y = -cosf(a) * d; }
static int swp_slot_at(float x, float y) { const int n = swp->w->n, i = (int)lrintf((atan2f(x, -y) - swp->look) / swp_st() - swp->part[0]); return ((i % n) + n) % n; }
static void swp_spun(float x, float y, float a, float *X, float *Y) { const float c = cosf(a), s = sinf(a); *X = x * c - y * s; *Y = x * s + y * c; }
static float swp_turn(void) { return swp->look + swp->part[0] * swp_st() - TAU_ / 4; }   /* a body's x goes to where slot 0 is */
static void swp_wake(void) { swp->quiet = 0; }
static int swp_seated(const swap_wheel *w) { int k = 0; for (int p = 0; p < SWAP_PEOPLE; p++) k += swap_sits(w, p); return k; }
static void swp_mode(int m) { swp->mode = m; swp->scene = swp->busy = true; }
static void swp_colours(void) {                              /* the palette's, as long as it has enough; then round the whole circle of colors */
    static const uint8_t order[] = STY_TRAY_ORDER; const int n = swp->w->n; int few = 0; uint8_t use[STY_TRAY_ORDER_N]; for (int i = 0; i < STY_TRAY_ORDER_N; i++) if (order[i] < pal_n) use[few++] = order[i];
    for (int i = 0; i < n; i++) for (int v = 0; v < 2; v++) swp->pair[i][v] = n <= few ? mm_place(use[i])[v ^ set_light] : swap_hue(i, n, v ^ set_light);
}
/* ---------- everyone is a marble, with the same fall, bounce and throw as on every other page; the edge of the tray is their floor all the way round ---------- */
static float swp_size(int n) {                               /* how big n people can be in one slot, in as many rows as suit them best */
    const float wd = TAU_ / swp->w->n * SWP_PEOPLE * .97f; float r = 0; for (int q = 1; q <= n; q++) r = LV_MAX(r, LV_MIN(wd / ((n + q - 1) / q), STY_TRAY_RING / q) / 2 - LV_MIN(STY_TRAY_BETWEEN / 2, wd * .08f)); return LV_CLAMP(STY_TRAY_PERSON_LEAST, r, STY_TRAY_PERSON);
}
static void swp_sit(float dt) {                              /* everyone has a body of the right size */
    const float st = swp_st(); swap_wheel *const w = swp->w; swp_body *const B = swp->body;
    if (swp->last_step > 0 && fabsf(swp->last_step - st) > 1e-6f) {   /* more slots or fewer: they go along with their own */
        for (int p = 0; p < SWAP_PEOPLE; p++) if (B[p].has) { swp_body *b = &B[p]; const float a0 = atan2f(b->y, b->x), d = hypotf(b->x, b->y), i = w->who[p], a = b->free ? a0 : i * st + swp_wrap(a0 - i * swp->last_step) * st / swp->last_step; b->x = cosf(a) * d; b->y = sinf(a) * d; } swp_wake();
    } swp->last_step = st;
    uint8_t many[SWAP_SLOTS] = { 0 }, seen[SWAP_SLOTS] = { 0 }; for (int p = 0; p < SWAP_PEOPLE; p++) if (swap_sits(w, p) && !(swp->how == FG_HOLD && swp->held == p) && !B[p].free) many[w->who[p]]++;
    for (int p = 0; p < SWAP_PEOPLE; p++) {
        swp_body *const b = &B[p]; if (!swap_sits(w, p)) { if (b->has && !b->free) { b->has = false; swp_wake(); } continue; }
        const int i = w->who[p], n = many[i], j = seen[i]; const bool held = swp->how == FG_HOLD && swp->held == p; if (!held && !b->free) seen[i]++; const float r = swp_size(LV_MAX(1, n)); const uint32_t *const c = swp->pair[i];
        if (!b->has) { const float a = i * st + (n ? (j - (n - 1) / 2.0f) * LV_MIN((2 * r + STY_TRAY_BETWEEN) / SWP_PEOPLE, st / n) : 0); *b = (swp_body){ .x = cosf(a) * SWP_PEOPLE, .y = sinf(a) * SWP_PEOPLE, .r = r, .k = 1, .from = { c[0], c[1] }, .to = { c[0], c[1] }, .has = true }; swp_wake(); }
        if (fabsf(b->r - r) > 1e-4f) { b->r = fabsf(b->r - r) < .001f ? r : swp_near(b->r, r, STY_TRAY_SETTLE, dt); swp_wake(); }
        if (b->k < 1) { b->k = LV_MIN(1.0f, b->k + dt / .25f); swp->busy = true; }
        if ((b->to[0] != c[0] || b->to[1] != c[1]) && !held) { for (int v = 0; v < 2; v++) { b->from[v] = lv_color_to_u32(mixc(lv_color_hex(b->from[v]), lv_color_hex(b->to[v]), b->k)) & 0xFFFFFF; b->to[v] = c[v]; } b->k = 0; swp->busy = true; }
    }
}
static bool swp_off(float x, float y) { return hypotf(x, y + STY_ARC_TOP + STY_ARC_R - .1f * swp->hold) < STY_ARC_R; }   /* over the circle above */
static int swp_over_slot(float x, float y) { return swp_off(x, y) || hypotf(x, y) > STY_TRAY_R + .12f ? -1 : swp_slot_at(x, y); }
static int swp_lands(const swp_body *b) { const int n = swp->w->n, i = (int)lrintf(atan2f(b->y, b->x) / swp_st()); return ((i % n) + n) % n; }
static void swp_fall(float dt) {
    if (swp->mode >= SW_SPIN) return; swp_body *const B = swp->body; swap_wheel *const w = swp->w; uint8_t L[SWAP_PEOPLE]; int m = 0; bool fast = swp->how == FG_HOLD; for (int p = 0; p < SWAP_PEOPLE; p++) if (B[p].has) { L[m++] = (uint8_t)p; fast |= B[p].free; }
    if (fast) swp->quiet = 0; else if (swp->quiet > STY_TRAY_QUIET_S) return; swp->quiet += dt;
    const float G = mo_gravity() / LCD_R, e = mo_bounce(); const int n = LV_MAX(1, (int)ceilf(dt / .002f)); const float h = dt / n, st = swp_st(), roll = expf(-(STY_MO_REST_DRAG + (swp->quiet > .7f ? 6 : 0)) * 2 * h), slow = 2.5f * G * h + sqrtf(2 * G * .02f), gap = LV_MIN(STY_TRAY_BETWEEN, st * SWP_PEOPLE * .1f);
    float hx = 0, hy = 0; const int held = swp->how == FG_HOLD ? swp->held : -1; if (held >= 0) swp_spun(swp->hx, swp->hy, -swp_turn(), &hx, &hy);
    for (int k = 0; k < n; k++) {
        for (int l = 0; l < m; l++) {
            const int p = L[l]; swp_body *const b = &B[p]; if (p == held) { b->x = hx; b->y = hy; b->vx = b->vy = 0; continue; } if (b->gone) { b->x += b->vx * h; b->y += b->vy * h; continue; }
            float d = LV_MAX(1e-6f, hypotf(b->x, b->y)), nx = b->x / d, ny = b->y / d; b->vx += nx * G * h; b->vy += ny * G * h; b->x += b->vx * h; b->y += b->vy * h; d = LV_MAX(1e-6f, hypotf(b->x, b->y)); nx = b->x / d; ny = b->y / d; const float most = STY_TRAY_R - b->r - gap / 2; bool touch = false;
            if (d > most) {                                  /* the edge, their floor */
                const float over = d - most, v = b->vx * nx + b->vy * ny; if (b->free && v > STY_TRAY_OUT) { float X, Y; swp_spun(b->x, b->y, swp_turn(), &X, &Y); if (swp_off(X, Y)) { b->gone = true; continue; } }   /* thrown at the circle above: out */
                const float back = over > .03f ? LV_MIN(over, 4 * h) : over; b->x -= nx * back; b->y -= ny * back; touch = true; if (v > 0) { const float q = 1 + (v <= slow ? 0 : e); b->vx -= q * v * nx; b->vy -= q * v * ny; }
            }
            if (touch) { b->vx *= roll; b->vy *= roll; }
            if (!b->free) {                                  /* the walls of its slot */
                const float da = swp_wrap(atan2f(b->y, b->x) - w->who[p] * st), room = LV_MAX(0.0f, st / 2 - asinf(LV_MIN(1.0f, (b->r + gap / 2) / LV_MAX(d, .1f))));
                if (fabsf(da) > room) { const float s = da < 0 ? -1 : 1, over = fabsf(da) - room, back = over * d > .03f ? LV_MIN(over, 4 * h / d) : over, tx = -ny * s, ty = nx * s, v = b->vx * tx + b->vy * ty; b->x -= tx * back * d; b->y -= ty * back * d; if (v > 0) { const float q = 1 + (v <= slow ? 0 : e); b->vx -= q * v * tx; b->vy -= q * v * ty; } }
            } else { b->t += h; b->calm = touch ? hypotf(b->vx, b->vy) < STY_TRAY_RESTS ? b->calm + h : 0 : b->calm; }
        }
        for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) {
            swp_body *const a = &B[L[i]], *const c = &B[L[j]]; const bool ha = L[i] == held, hc = L[j] == held; if (!ha && !hc && !a->free && !c->free && w->who[L[i]] != w->who[L[j]]) continue; if (a->gone || c->gone) continue;
            const float dx = c->x - a->x, dy = c->y - a->y, far = a->r + c->r + gap; if (fabsf(dx) > far || fabsf(dy) > far) continue; const float d2 = dx * dx + dy * dy; if (d2 >= far * far) continue;
            const float d = d2 > 0 ? sqrtf(d2) : 1e-4f, x = d2 > 0 ? dx / d : 1, y = d2 > 0 ? dy / d : 0, ia = ha ? 0 : 1 / (a->r * a->r), ic = hc ? 0 : 1 / (c->r * c->r), all = ia + ic, o = LV_MIN((far - d) * .8f, 6 * h), v = (c->vx - a->vx) * x + (c->vy - a->vy) * y;
            a->x -= x * o * ia / all; a->y -= y * o * ia / all; c->x += x * o * ic / all; c->y += y * o * ic / all; if (v < 0) { const float f = -(1 + (-v <= slow ? 0 : e)) * v / all; a->vx -= f * x * ia; a->vy -= f * y * ia; c->vx += f * x * ic; c->vy += f * y * ic; }
        }
    }
    for (int l = 0; l < m; l++) {
        const int p = L[l]; swp_body *const b = &B[p]; if (b->gone) { if (hypotf(b->x, b->y) > 1 + b->r) { b->has = b->free = b->gone = false; swap_seat(w, p, -1); swp->scene = true; } }
        else if (b->free && (b->calm > .06f || b->t > STY_TRAY_FREE_S)) { b->free = false; const int i = swp_lands(b); if (w->who[p] != i) swp_wake(); swap_seat(w, p, i); }
    }
}
static void swp_end_flight(void) { for (int p = 0; p < SWAP_PEOPLE; p++) { swp_body *const b = &swp->body[p]; if (b->has && b->free) { b->free = b->gone = false; b->vx = b->vy = 0; swap_seat(swp->w, p, swp_lands(b)); } } }   /* whoever is still on the way when it is to spin sits where they are */
static void swp_look(void) { const float a = swp_turn(); for (int p = 0; p < SWAP_PEOPLE; p++) { swp_body *const b = &swp->body[p]; if (!b->has) { if (swp->spot[p].r > 0) swp->busy = true; swp->spot[p].r = 0; continue; } swp_spot s = { .r = b->r }; swp_spun(b->x, b->y, a, &s.x, &s.y); if (fabsf(s.x - swp->spot[p].x) + fabsf(s.y - swp->spot[p].y) + fabsf(s.r - swp->spot[p].r) > .0015f) { swp->spot[p] = s; swp->busy = true; } } }
/* ---------- drawn into LVGL's picture, a few rows at a time and all of it straight, so that what comes later lies on top ---------- */
typedef struct { uint16_t *px; int stride, x1, y1, x2, y2; } swp_pic;   /* px: where pixel 0, 0 of the glass is or would be */
static bool swp_pic_of(lv_event_t *e, swp_pic *q) { lv_layer_t *const la = lv_event_get_layer(e); if (!swp || la->color_format != LV_COLOR_FORMAT_RGB565) return false; const lv_area_t *c = &la->_clip_area, *b = &la->buf_area; const int s = la->draw_buf->header.stride / 2; *q = (swp_pic){ (uint16_t *)la->draw_buf->data - b->y1 * s - b->x1, s, c->x1, c->y1, c->x2, c->y2 }; return true; }
static uint32_t swp_mix(uint32_t a, uint32_t b, float t) { return lv_color_to_u32(mixc(lv_color_hex(a), lv_color_hex(b), t)) & 0xFFFFFF; }
static bool swp_seen(const swp_pic *q, float x, float y, float r) { const float X = LCD_R + x * LCD_F, Y = LCD_R + y * LCD_F, R = r * LCD_F + 1; return X + R >= q->x1 && X - R <= q->x2 && Y + R >= q->y1 && Y - R <= q->y2; }
static void swp_mask(const swp_pic *q, const uint8_t *a, int w, int h, float x, float y, float s, uint32_t c, float opa) {   /* a mask, its middle at x, y, s times its size, never more than 1: each pixel is the mean of what lies under it */
    const int W = LV_MIN(120, (int)lrintf(w * s)), H = (int)lrintf(h * s), X0 = (int)lrintf(LCD_R + x * LCD_F - W / 2.0f), Y0 = (int)lrintf(LCD_R + y * LCD_F - H / 2.0f), o = (int)(LV_CLAMP(0.0f, opa, 1.0f) * 256); if (W < 1 || H < 1 || !o || Y0 > q->y2 || Y0 + H <= q->y1 || X0 > q->x2 || X0 + W <= q->x1) return;
    const uint32_t kx = (uint32_t)w * 256 / W, ky = (uint32_t)h * 256 / H, all = kx * ky >> 8; const uint16_t ink = lv_color_to_u16(lv_color_hex(c)); const uint32_t I = (ink | (uint32_t)ink << 16) & 0x07E0F81Fu; uint32_t line[120];
    for (int r = LV_MAX(0, q->y1 - Y0); r < H && Y0 + r <= q->y2; r++) {
        memset(line, 0, (size_t)W * sizeof *line); const uint32_t v0 = (uint32_t)r * ky, v1 = v0 + ky;
        for (uint32_t v = v0 >> 8; v < (uint32_t)h && v << 8 < v1; v++) { const uint32_t wy = LV_MIN(v1, (v + 1) << 8) - LV_MAX(v0, v << 8); const uint8_t *g = a + v * (uint32_t)w; uint32_t u0 = 0; for (int k = 0; k < W; k++, u0 += kx) for (uint32_t u = u0 >> 8; u < (uint32_t)w && u << 8 < u0 + kx; u++) if (g[u]) line[k] += g[u] * ((LV_MIN(u0 + kx, (u + 1) << 8) - LV_MAX(u0, u << 8)) * wy >> 8); }
        uint16_t *const p = q->px + (Y0 + r) * q->stride + X0; for (int k = LV_MAX(0, q->x1 - X0); k < W && X0 + k <= q->x2; k++) if (line[k]) { const uint32_t t = LV_MIN(32u, (line[k] / all * (uint32_t)o + 1024) >> 11); if (!t) continue; uint32_t d = p[k]; d = (d | d << 16) & 0x07E0F81Fu; d = (d * (32 - t) + I * t) >> 5 & 0x07E0F81Fu; p[k] = (uint16_t)(d | d >> 16); }
    }
}
static EXT_RAM_BSS_ATTR struct { film_word w; const lv_font_t *f; char t[36]; uint32_t used; } swp_words[ROOMY ? 40 : 16]; static uint32_t swp_uses;   /* each word is made once, and kept while it is in use */
static void swp_words_free(void) { for (int i = 0; i < (int)(sizeof swp_words / sizeof *swp_words); i++) { heap_caps_free(swp_words[i].w.a); memset(&swp_words[i], 0, sizeof swp_words[i]); } }
static void swp_word(const swp_pic *q, const char *t, float x, float y, float px, float most, uint32_t c, float opa) {   /* px: its letters' size; most: as wide as it may be, and then it is smaller */
    static const lv_font_t *const F[] = { &lv_font_montserrat_12, &lv_font_montserrat_14, &lv_font_montserrat_16, &lv_font_montserrat_18, &lv_font_montserrat_20 }; static const uint8_t S[] = { 12, 14, 16, 18, 20 }; if (!t || !t[0] || LCD_R + (y + px) * LCD_F < q->y1 || LCD_R + (y - px) * LCD_F > q->y2) return;
    float s = px * LCD_F; const float wide = text_w(t, F[0]); if (wide * s / 12 > most * LCD_F) s = most * LCD_F * 12 / wide; int k = 0; while (k < 4 && S[k] < s - .5f) k++;
    int at = 0; const int n = sizeof swp_words / sizeof *swp_words; for (int i = 0; i < n; i++) { if (swp_words[i].f == F[k] && !strcmp(swp_words[i].t, t)) { at = i; break; } if (swp_words[i].used < swp_words[at].used) at = i; }
    if (swp_words[at].f != F[k] || strcmp(swp_words[at].t, t)) { heap_caps_free(swp_words[at].w.a); memset(&swp_words[at], 0, sizeof swp_words[at]); if (!film_mask(&swp_words[at].w, t, (int)strlen(t), F[k])) return; swp_words[at].f = F[k]; snprintf(swp_words[at].t, sizeof swp_words[at].t, "%s", t); }
    swp_words[at].used = ++swp_uses; swp_mask(q, swp_words[at].w.a, swp_words[at].w.w, swp_words[at].w.h, x, y, LV_MIN(1.0f, s / S[k]), c, opa);
}
static void swp_ball(const swp_pic *q, lv_layer_t *la, float x, float y, float r, uint32_t c) {
    if (r <= 0 || !swp_seen(q, x, y, r)) return; const int w = LV_MAX(2, (int)lrintf(2 * r * LCD_F)), X = (int)lrintf(LCD_R + (x - r) * LCD_F), Y = (int)lrintf(LCD_R + (y - r) * LCD_F); const lv_area_t a = { X, Y, X + w - 1, Y + w - 1 };
    if (balls_dome() && w >= 8) { ball_paint(la, &a, w, lv_color_hex(c), LV_OPA_COVER); return; } const uint16_t v = lv_color_to_u16(lv_color_hex(c)); for (int i = LV_MAX(q->y1, Y - 1); i <= LV_MIN(q->y2, Y + w); i++) swap_disc_row(LCD_R + x * LCD_F, LCD_R + y * LCD_F, r * LCD_F, q->px + i * q->stride, q->x1, q->x2, i, v);
}
static void swp_logo(const swp_pic *q, int c, float x, float y, float size, uint32_t ink) { const lv_image_dsc_t *const p = COIN_LOGO[c]; if ((int)p->header.stride == (int)p->header.w) swp_mask(q, p->data, p->header.w, p->header.h, x, y, LV_MIN(1.0f, size * LCD_F / p->header.h), ink, 1); }
static void swp_coin(const swp_pic *q, lv_layer_t *la, float x, float y, float r, int coin, int step) {
    if (!swp_seen(q, x, y, r)) return; const int c = swap_coin(coin); swp_ball(q, la, x, y, r, COIN_FILL[c]); if (r < .085f) { swp_logo(q, c, x, y, r * 1.2f, COIN_INK[c]); return; }
    char b[12]; swap_amount(coin, step, 1, b, sizeof b); swp_logo(q, c, x, y - r * .27f, r * .86f, COIN_INK[c]); swp_word(q, b, x, y + r * .45f, r * .56f, r * 1.4f, COIN_INK[c], 1);
}
static void swp_person(const swp_pic *q, lv_layer_t *la, float x, float y, float r, uint32_t c, uint32_t ink, const char *name, const char *under, float much) {   /* much: how far their part has come in, under their name */
    if (!swp_seen(q, x, y, r)) return; swp_ball(q, la, x, y, r, c); if (r < STY_TRAY_NAME_LEAST) return; if (much < 1) swp_word(q, name, x, y + r * .03f, r * .74f, r * 1.6f, ink, 1 - much); if (much <= 0) return;
    swp_word(q, name, x, y - r * .16f, r * .72f, r * 1.5f, ink, much); swp_word(q, under, x, y + r * .43f, r * .44f, r * 1.3f, ink, much);
}
static void swp_button(const swp_pic *q, lv_layer_t *la, uint32_t paper, uint32_t ink) {   /* the middle: what a tap on it does, or what goes on. In SW_ASK it is the question, and the answers are the circles at the sides */
    const float r = STY_TRAY_HUB_R * (1 - .05f * swp->press); const int n = swap_clicks(swp->w); char much[24]; if (n) snprintf(much, sizeof much, "%d %s", n, n == 1 ? MENU_SWAP_CLICK : MENU_SWAP_CLICKS); else snprintf(much, sizeof much, "%s", MENU_SWAP_ANY_CLICKS);
    const bool flat = swp->mode == SW_ASK || swp->mode == SW_SPIN; const char *const say = swp->mode == SW_ASK ? MENU_SWAP_ASK : swp->mode == SW_SPIN ? "" : swp->mode == SW_DONE ? MENU_SWAP_DONE : MENU_SWAP_SPIN, *const note = swp->mode == SW_ASK ? much : swp->mode == SW_SET ? MENU_SWAP_SPIN_NOTE : "";
    const uint32_t pen = flat ? ink : paper; swp_ball(q, la, 0, 0, r, flat ? paper : swp->press > .5f ? swp_mix(ink, paper, .4f) : ink); swp_word(q, say, 0, note[0] ? -r * .14f : 0, r * .56f, r * 1.5f, pen, 1); swp_word(q, note, 0, r * .36f, r * .33f, r * 1.4f, pen, 1);
}
static void swp_draw(lv_event_t *e) {
    swp_pic q; if (!swp_pic_of(e, &q)) return; lv_layer_t *const la = lv_event_get_layer(e); swap_wheel *const w = swp->w; const int n = w->n, all = (int)ceilf(swp->nf), dome = balls_dome(); const float L = LCD_F, st = swp_st();
    const uint32_t paper = lv_color_to_u32(NAVY) & 0xFFFFFF, ink = lv_color_to_u32(LIGHT) & 0xFFFFFF; const uint16_t ground = lv_color_to_u16(lv_color_hex(swp_mix(paper, 0, .28f))), own = lv_color_to_u16(NAVY); const int over = swp->how == FG_HOLD ? swp->hover : -1;
    for (int k = 0; k < all && k <= SWAP_SLOTS; k++) { const int i = k % n; const lv_color_t c = lv_color_hex(swp->pair[i][0]); swp->c[k] = lv_color_to_u16(i == over ? mixc(c, lv_color_hex(swp->pair[i][1]), .28f) : c); swp->tray[k] = lv_color_to_u16(swp->fade > 0 && swp->shift ? mixc(c, lv_color_hex(swp->pair[swap_from(n, i, -swp->shift)][0]), ease_soft(swp->fade)) : c); }
    swap_ring ring[2]; swap_ring_set(&ring[0], L, L, SWP_RING * L, STY_TRAY_R * L, swp->nf, swp->look + swp->part[0] * st, swp->c, swp->ray, dome); swap_ring_set(&ring[1], L, L, SWP_INNER * L, (SWP_RING - STY_TRAY_GAP) * L, swp->nf, swp->look + swp->part[1] * st, swp->tray, swp->ray + SWAP_RAYS(SWAP_SLOTS), dome);
    dome_rim in; dome_rim_set(&in, L, L, (SWP_INNER - STY_TRAY_GAP) * L, dome_look(paper), dome, 1); if (dome < 1) in.k = 0;
    for (int y = q.y1; y <= q.y2; y++) {
        uint16_t *const px = q.px + y * q.stride; swap_disc_row(L, L, (STY_TRAY_R + .008f) * L, px, q.x1, q.x2, y, ground); for (int k = 0; k < 2; k++) swap_ring_row(&ring[k], px, q.x1, q.x2, y, ground);
        swap_disc_row(L, L, (SWP_INNER - STY_TRAY_GAP) * L, px, q.x1, q.x2, y, own); if (dome > 0) dome_rim_row(&in, px, q.x1, q.x2, y);
    }
    const bool done = swp->mode == SW_DONE; const float cr = LV_MIN(STY_TRAY_COIN, LV_MAX(.01f, SWP_COINS * sinf(LV_MIN(TAU_ / 4, st / 2)) - LV_MIN(.008f, st * .04f))), T1 = STY_TRAY_SPLIT_FROM_MS / 1000.0f, T2 = STY_TRAY_SPLIT_TO_MS / 1000.0f, t = done ? swp->shown : 0; float x, y;
    for (int i = 0; i < n; i++) if (w->coin[i] >= 0) { swp_at(i + swp->part[1], SWP_COINS, &x, &y); swp_coin(&q, la, x, y, cr, w->coin[i], w->step[i]); }
    for (int p = 0; p < SWAP_PEOPLE; p++) {
        const swp_spot *const s = &swp->spot[p]; const swp_body *const b = &swp->body[p]; if (s->r <= 0 || (swp->how == FG_HOLD && swp->held == p) || !swp_seen(&q, s->x, s->y, s->r)) continue; const int i = LV_MAX(0, w->who[p]); char a[12] = ""; const bool got = done && t > T2 && swp->coin[i] >= 0;
        if (got) swap_amount(swp->coin[i], swp->step[i], swap_in(w, i), a, sizeof a); swp_person(&q, la, s->x, s->y, s->r, b->k < 1 ? swp_mix(b->from[1], b->to[1], b->k) : b->to[1], b->k < 1 ? swp_mix(b->from[0], b->to[0], b->k) : b->to[0], swap_name(p), a, got ? ease_soft(LV_MIN(1.0f, (t - T2) / .25f)) : 0);   /* the coin itself lies before them */
    }
    if (done && t > T1 && t < T2 + .05f) for (int p = 0; p < SWAP_PEOPLE; p++) { const swp_spot *const s = &swp->spot[p]; const int i = w->who[p]; if (s->r <= 0 || i < 0 || swp->coin[i] < 0) continue; const float z = ease_soft(LV_MIN(1.0f, (t - T1) / (T2 - T1))); swp_at(i + swp->part[0], SWP_COINS, &x, &y); swp_coin(&q, la, x + (s->x - x) * z, y + (s->y - y) * z, LV_MIN(.07f, cr), swp->coin[i], swp->step[i]); }   /* it comes apart, one part to each */
    swp_button(&q, la, paper, ink); if (swp->mode == SW_SET && !swp->demo) { static const float H[2] = STY_TRAY_HELP; swp_ball(&q, la, H[0], H[1], STY_TRAY_HELP_R, ink); swp_word(&q, "?", H[0], H[1] + .004f, STY_TRAY_HELP_R * 1.25f, 1, paper, 1); }
}
/* A few words on how it works, on the tray itself: by itself the first time, and from the ? */
#define SWP_HELPS 4
static float swp_ease(float v) { return ease_soft(LV_CLAMP(0.0f, v, 1.0f)); }
static void swp_help(lv_event_t *e, const swp_pic *q) {
    lv_layer_t *const la = lv_event_get_layer(e); static const char *const say[SWP_HELPS] = { MENU_SWAP_HELP_1, MENU_SWAP_HELP_2, MENU_SWAP_HELP_3, MENU_SWAP_HELP_4 }; const uint32_t paper = lv_color_to_u32(NAVY) & 0xFFFFFF, ink = lv_color_to_u32(LIGHT) & 0xFFFFFF;
    const float u = swp->demo_t / STY_TRAY_HELP_S, k2 = fmodf(u * 2, 1), px = STY_TRAY_HELP_PX, most = 2 * SWP_RING * .82f * LCD_F * 12 / (px * LCD_F); swp_ball(q, la, 0, 0, SWP_RING - STY_TRAY_GAP, paper);
    char row[6][36]; int rows = 0; row[0][0] = 0; for (const char *s = say[swp->demo_i]; *s && rows < 6;) { const int n = (int)strcspn(s, " "); char b[36]; snprintf(b, sizeof b, "%s%s%.*s", row[rows], row[rows][0] ? " " : "", n, s); if (row[rows][0] && text_w(b, &lv_font_montserrat_12) > most) { if (++rows == 6) break; snprintf(row[rows], sizeof *row, "%.*s", n, s); } else snprintf(row[rows], sizeof *row, "%s", b); s += n; while (*s == ' ') s++; } rows = LV_MIN(6, rows + 1);
    for (int i = 0; i < rows; i++) swp_word(q, row[i], 0, (i - (rows - 1) / 2.0f) * px * 1.35f - .03f, px, 2, ink, 1); for (int i = 0; i < SWP_HELPS; i++) swp_ball(q, la, (i - (SWP_HELPS - 1) / 2.0f) * .05f, SWP_RING - .075f, .012f, i == swp->demo_i ? ink : swp_mix(paper, ink, .3f));
    float x, y; bool on, ghost = false; switch (swp->demo_i) {
        case 0: swp_at(swp_ease((u - .15f) / .5f), SWP_PEOPLE, &x, &y); on = u > .12f && u < .75f; ghost = true; break; case 1: swp_at(.27f, SWP_PEOPLE, &x, &y); on = fabsf(u - .4f) < .07f; break;
        case 2: x = -.83f; y = .12f - .24f * swp_ease((k2 - .15f) / .6f); on = k2 > .12f && k2 < .8f; break; default: swp_at(-1.1f + 1.5f * swp_ease((k2 - .1f) / .4f), SWP_PEOPLE, &x, &y); on = k2 > .08f && k2 < .55f; }
    if (ghost) { int p = 0; for (int i = SWAP_PEOPLE; i--;) if (swp->w->who[i] == 0) p = i; swp_person(q, la, x, y, STY_TRAY_PERSON, swp->pair[0][1], swp->pair[0][0], swap_name(p), NULL, 0); } const float low = ghost ? .06f : 0; if (on) swp_ball(q, la, x, y + low, .035f, swp_mix(ink, paper, .5f));
    hand_put(e, LCD_R + (x + STY_TRAY_HAND * .17f) * LCD_F, LCD_R + (y + low + STY_TRAY_HAND * (on ? 1.2f : 1.4f)) * LCD_F, 0, 1, STY_TRAY_HAND * LCD_F, ink, paper);
}
static void swp_over(lv_event_t *e) {                        /* the one under the finger, over everything */
    swp_pic q; if (!swp_pic_of(e, &q)) return; if (swp->how == FG_HOLD) { const swp_body *const b = &swp->body[swp->held]; swp_person(&q, lv_event_get_layer(e), swp->hx, swp->hy, swp->hr, b->to[1], b->to[0], swap_name(swp->held), NULL, 0); } if (swp->demo) swp_help(e, &q);
}
static void swp_dirty(bool all) { if (all) { lv_obj_invalidate(swp->scr); return; } const int r = (int)ceilf((STY_TRAY_R + .01f) * LCD_F) + 2; const lv_area_t a = { LCD_R - r, LCD_R - r, LCD_R + r, LCD_R + r }; lv_obj_invalidate_area(swp->o, &a); }
/* ---------- it spins. Every spin asks first ---------- */
static void swp_run(int part, float to, float T, bool free) { swp->spin.on = true; swp->spin.part = part; swp->spin.p0 = swp->part[part]; swp->spin.p1 = to; swp->spin.t = 0; swp->spin.T = T; swp->spin.free = free; }
static void swp_ask(int part, int dir, float v) { swp_end_flight(); swp->ask.on = true; swp->ask.part = part; swp->ask.dir = dir; swp->ask.v = v; swp->press = 0; swp_mode(SW_ASK); }   /* by the button v is 0, by a swipe how fast, in turns a second */
static void swp_go(lv_event_t *e) {                          /* yes */
    if (!swp || swp->mode != SW_ASK) return; const int n = swap_clicks(swp->w), slots = swp->w->n, part = swp->ask.part; const float v = swp->ask.v; const int c = n ? n : v > 0 ? swap_swiped(v, slots, esp_random) : swap_any(slots, esp_random);
    swp->home.on = false; swp->part[0] = swp->part[1] = 0; swp_run(part, (float)(swp->ask.dir * c), n || v <= 0 ? swap_time(c) : swap_free_time(c, v * slots), !n && v > 0); swp->ask.on = false; swp_mode(SW_SPIN);
}
static void swp_not(lv_event_t *e) { if (swp && swp->mode == SW_ASK) { swp->ask.on = false; swp_mode(SW_SET); } }
static void swp_faster(float v) {                            /* another swipe while it turns: on top of the pace it has */
    if (swap_clicks(swp->w) || !swp->spin.on || swp->spin.t > swp->spin.T * STY_TRAY_MORE_UNTIL) return; const int n = swp->w->n, part = swp->spin.part; const float h = .004f, now = (swap_at(swp->spin.p0, swp->spin.p1, swp->spin.t + h, swp->spin.T, swp->spin.free) - swap_at(swp->spin.p0, swp->spin.p1, swp->spin.t, swp->spin.T, swp->spin.free)) / h / n;
    float q = LV_CLAMP(-STY_TRAY_FASTEST, now + v, STY_TRAY_FASTEST); if (fabsf(q) < .5f) q = (q ? q : v) < 0 ? -.5f : .5f; const float p0 = swp->part[part], to = roundf(p0) + (q < 0 ? -1 : 1) * swap_swiped(q, n, esp_random); swp_run(part, to, swap_free_time(fabsf(to - p0), q * n), true);
}
static int swp_came(void) { return (int)lrintf(swp->part[0] - swp->part[1]); }
static void swp_theirs(void) {                               /* it is theirs: they stay where they came to, and the tray takes their colors */
    if (swp->mode != SW_DONE) return; const int by = swp_came(), n = swp->w->n; swap_landed(swp->w, -by); swp->look = swp_wrap(swp->look + swp->part[0] * swp_st()); swp->part[0] = swp->part[1] = 0; swp->shift = ((by % n) + n) % n; swp->fade = 1; swp->mode = SW_SET;
}
static void swp_reset(void) { swp_end_flight(); swp_theirs(); }   /* the page is left */
/* ---------- the circles round it: the people above, a number at each side, or the two answers ---------- */
static void swp_light(void (*go)(lv_event_t *)); static void screen_swap_people(lv_event_t *e); static void screen_swap_slot(lv_event_t *e); static void screen_swaps(lv_event_t *e); static void screen_swap(lv_event_t *e);
static void swp_people(lv_event_t *e) { swp_light(screen_swap_people); }
static const char *swp_unit(void) { return swap_clicks(swp->w) == 1 ? MENU_SWAP_CLICK : MENU_SWAP_CLICKS; }
static void swp_num(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { if (!ctx) snprintf(b, n, "%d", i + STY_TRAY_LEAST); else if (i) snprintf(b, n, "%d", i); else snprintf(b, n, "%s", MENU_SWAP_ANY); }
static void swp_turned(void *ctx, int i, bool done) {
    if (!swp) return; swap_wheel *const w = swp->w; if (ctx) w->clicks = (uint8_t)i; else if (i + STY_TRAY_LEAST != w->n) { swap_set_slots(w, i + STY_TRAY_LEAST); swp_colours(); swp_wake(); swp->busy = true; if (swp->dial[1]) carousel_count(swp->dial[1], w->n, swap_clicks(w)); }
    if (swp->under[1] && strcmp(lv_label_get_text(swp->under[1]), swp_unit())) lv_label_set_text(swp->under[1], swp_unit());
}
static void swp_next(lv_event_t *e) { const int k = lv_event_get_current_target(e) == swp->side[1]; if (swp->dial[k] && !carousel_turns(swp->dial[k])) { const int at = carousel_at(swp->dial[k]) + 1; if (at < carousel_n(swp->dial[k])) carousel_roll(swp->dial[k], (float)at, true); } }
static void swp_scene(void) {
    swp->scene = false; lv_obj_t *const s = swp->scr; lv_obj_t **const all[3] = { swp->side, swp->dial, swp->under }; for (int k = 0; k < 3; k++) for (int i = 0; i < 2; i++) if (all[k][i]) { lv_obj_delete(all[k][i]); all[k][i] = NULL; }
    lv_obj_update_flag(swp->top, LV_OBJ_FLAG_HIDDEN, swp->mode != SW_SET); if (swp->mode == SW_SET && swp->hold <= 0) { lv_label_set_text(swp->top_l, swp_seated(swp->w) ? MENU_SWAP_PEOPLE : MENU_SWAP_ADD_PEOPLE); lv_obj_align(swp->top_l, LV_ALIGN_BOTTOM_MID, 0, -(int)lrintf((1 - STY_ARC_TOP) * LCD_F / 2 - lv_font_get_line_height(lv_obj_get_style_text_font(swp->top_l, 0)) / 2)); }
    if (swp->mode == SW_ASK) { swp->side[0] = side_circle(s, true, false, 0, MENU_SWAP_NO, LIGHT, NAVY, swp_not); swp->side[1] = side_circle(s, false, false, 0, MENU_SWAP_YES, LIGHT, NAVY, swp_go); }
    if (swp->mode == SW_SET) for (int k = 0; k < 2; k++) {
        const int x = (int)lrintf(LCD_R + (k ? 1 : -1) * STY_TRAY_DIAL_X * LCD_F), n = swp->w->n; swp->side[k] = side_circle(s, !k, false, 0, "", LIGHT, NAVY, swp_next);
        swp->dial[k] = carousel_make(s, x, (int)lrintf(LCD_R + STY_TRAY_DIAL_Y * LCD_F), &(carousel){ .n = k ? n : STY_TRAY_MOST - STY_TRAY_LEAST + 1, .up = true, .runs = true, .taps = true, .px = (int)lrintf(28 * STY_TRAY_DIAL_SIZE), .wide = (int)lrintf(STY_TRAY_DIAL_WIDE * LCD_F), .item = swp_num, .turned = swp_turned, .ctx = (void *)(intptr_t)k, .ink = NAVY }, k ? swap_clicks(swp->w) : n - STY_TRAY_LEAST);
        lv_obj_t *l = swp->under[k] = lv_label_create(s); lv_label_set_text(l, k ? swp_unit() : MENU_SWAP_SLOTS); lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0); lv_obj_set_style_text_color(l, NAVY, 0); lv_obj_set_style_text_opa(l, 204, 0); lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_flag(l, LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_set_width(l, 60); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_pos(l, x - 30, (int)lrintf(LCD_R + STY_TRAY_DIAL_WORD_Y * LCD_F) - 7);
    }
    lv_obj_move_foreground(swp->over); lv_obj_invalidate(s);
}
static void swp_step_(float dt) {
    if (swp->press > 0 && swp->how != FG_HUB) { swp->press = LV_MAX(0.0f, swp->press - dt / .15f); swp->busy = true; }
    if (swp->nf != swp->w->n) { swp->nf = fabsf(swp->nf - swp->w->n) < .01f ? swp->w->n : swp_near(swp->nf, swp->w->n, 9, dt); swp->busy = true; } if (swp->fade > 0) { swp->fade = LV_MAX(0.0f, swp->fade - dt / (STY_TRAY_FADE_MS / 1000)); swp->busy = true; }
    if (swp->demo) { swp->demo_t += dt; swp->busy = true; lv_display_trigger_activity(NULL); if (swp->demo_t > STY_TRAY_HELP_S) { swp->demo_t = 0; if (++swp->demo_i >= SWP_HELPS) swp->demo = false; } }
    if (swp->mode == SW_SET && !swp->turning) { const float st = swp_st(), to = roundf(swp->look / st) * st; if (fabsf(swp->look - to) > 1e-5f) { swp->look = fabsf(swp->look - to) < 1e-3f ? to : swp_near(swp->look, to, 8, dt); swp->busy = true; } }   /* a slot stands at the top */
    if (swp->home.on) { swp->home.t = LV_MIN(1.0f, swp->home.t + dt / .35f); for (int k = 0; k < 2; k++) swp->part[k] = swp->home.from[k] * (1 - ease_soft(swp->home.t)); if (swp->home.t >= 1) swp->home.on = false; swp->busy = true; }
    if (swp->mode == SW_DONE) { if (swp->shown < 5) lv_display_trigger_activity(NULL); if (swp->shown < STY_TRAY_SPLIT_TO_MS / 1000.0f + .4f) swp->busy = true; swp->shown += dt; }
    if (swp->spin.on) {
        lv_display_trigger_activity(NULL); swp->busy = true; swp->spin.t += dt; swp->part[swp->spin.part] = swap_at(swp->spin.p0, swp->spin.p1, swp->spin.t, swp->spin.T, swp->spin.free);
        if (swp->spin.t >= swp->spin.T) { swp->spin.on = false; const int n = swp->w->n, by = swp_came(); swp->shown = 0; for (int i = 0; i < n; i++) { const int f = swap_from(n, i, -by); swp->coin[i] = swp->w->coin[f]; swp->step[i] = swp->w->step[f]; } click_play(); swp_mode(SW_DONE); }
    }
    swp_sit(dt); swp_fall(dt); swp_look();
}
static void swp_tick(lv_timer_t *t) {
    const float dt = LV_CLAMP(1u, lv_tick_elaps(swp->last), 50u) / 1000.0f, hold = swp->hold; swp->last = lv_tick_get(); if (lv_screen_active() != swp->scr || fm.on) return; swp->hold = LV_CLAMP(0.0f, swp->hold + (swp->how == FG_HOLD ? dt / .2f : -dt / .3f), 1.0f);
    if (swp->hold != hold) {                                  /* the circle above comes nearer, and says what a drop does */
        const float up = ease_soft(swp->hold) * STY_ARC_NEARER * LCD_F; lv_obj_set_y(swp->top, (int)lrintf(LCD_R - (STY_ARC_TOP + STY_ARC_R) * LCD_F - DOME_R + up)); const char *say = swp->hold > .5f ? MENU_SWAP_REMOVE : swp_seated(swp->w) ? MENU_SWAP_PEOPLE : MENU_SWAP_ADD_PEOPLE;
        if (strcmp(lv_label_get_text(swp->top_l), say)) lv_label_set_text(swp->top_l, say); lv_obj_set_style_opa(swp->top_l, (lv_opa_t)(255 * fabsf(2 * swp->hold - 1)), 0); lv_obj_align(swp->top_l, LV_ALIGN_BOTTOM_MID, 0, -(int)lrintf(((1 - STY_ARC_TOP) * LCD_F + up) / 2 - lv_font_get_line_height(lv_obj_get_style_text_font(swp->top_l, 0)) / 2));
    }
    const bool finger = swp->how == FG_HOLD || swp->how == FG_TURN || swp->turns; swp->turns = 0; swp->busy |= finger; swp_step_(dt); if (swp->scene) swp_scene(); if (swp->busy) swp_dirty(swp->demo || swp->hold > 0 || swp->hold != hold); swp->busy = false;
}
/* ---------- a finger on it ---------- */
static int swp_who(float x, float y) { int best = -1; float least = .035f; for (int p = 0; p < SWAP_PEOPLE; p++) { const swp_spot *const s = &swp->spot[p]; if (s->r <= 0) continue; const float d = hypotf(x - s->x, y - s->y) - s->r; if (d < least) { least = d; best = p; } } return best; }
static void swp_mark_(float a, float x, float y) { if (swp->far_n == 12) memmove(swp->far, swp->far + 1, 11 * sizeof *swp->far), swp->far_n--; swp->far[swp->far_n++] = (swp_mark){ a, x, y, lv_tick_get() }; }
static int swp_since(void) { int i = 0; const uint32_t now = lv_tick_get(); while (i < swp->far_n && now - swp->far[i].t >= 100) i++; return i; }   /* the marks of the last tenth of a second */
static float swp_speed(void) { const int i = swp_since(), n = swp->far_n; if (n - i < 2) return 0; float s = 0; for (int k = i + 1; k < n; k++) s += swp->far[k].a; return s / LV_MAX(.016f, (swp->far[n - 1].t - swp->far[i].t) / 1000.0f) / TAU_; }   /* round the middle, turns a second */
static float swp_round(float x, float y) { const float a = atan2f(y, x), d = swp_wrap(a - swp->a0); swp->a0 = a; swp_mark_(d, x, y); return d; }
static void swp_hit(lv_event_t *e) {                         /* beside the tray a finger is the page's: up is Back */
    lv_hit_test_info_t *q = lv_event_get_param(e); const float x = q->point->x / LCD_F - 1, y = q->point->y / LCD_F - 1; static const float H[2] = STY_TRAY_HELP; q->res = swp && (swp->demo || hypotf(x, y) < STY_TRAY_R + .03f || (swp->mode == SW_SET && hypotf(x - H[0], y - H[1]) < STY_TRAY_HELP_R + .04f));
}
static void swp_hold(float x, float y) { const float X = x + swp->dx, Y = y + swp->dy, m = hypotf(X, Y), k = m > .97f ? .97f / m : 1; swp->hx = X * k; swp->hy = Y * k; swp->hover = swp_over_slot(swp->hx, swp->hy); }
static void swp_finger(lv_event_t *e) {
    const lv_event_code_t code = lv_event_get_code(e); lv_indev_t *in = lv_indev_active(); if (!in || !swp) return; lv_point_t p; lv_indev_get_point(in, &p); const float x = p.x / LCD_F - 1, y = p.y / LCD_F - 1; static const float H[2] = STY_TRAY_HELP; const uint32_t now = lv_tick_get(); const float far = hypotf(x - swp->x0, y - swp->y0);
    if (code == LV_EVENT_PRESSED) {
        const float d = hypotf(x, y); swp->x0 = x; swp->y0 = y; swp->t0 = now; swp->far_n = 0; swp->a0 = atan2f(y, x); swp->hover = -1; swp->how = FG_IDLE; if (fm.on) return; if (swp->demo) { swp->how = FG_NEXT; return; } if (swp->mode == SW_SET && hypotf(x - H[0], y - H[1]) < STY_TRAY_HELP_R + .04f) { swp->how = FG_HELP; return; }
        if (d < STY_TRAY_HUB_R + .02f && (swp->mode == SW_SET || swp->mode == SW_DONE)) { swp->press = 1; swp->how = FG_HUB; swp->busy = true; return; } swp_mark_(0, x, y); if (swp->mode == SW_SPIN) { swp->how = FG_PUSH; return; } if (swp->mode != SW_SET || swp->home.on) return;
        swp->on = swp_who(x, y); swp->slot = d > SWP_INNER ? swp_slot_at(x, y) : -1; swp->how = FG_WAIT; return;
    }
    if (code == LV_EVENT_PRESSING) {
        if (swp->how == FG_PUSH) { swp_round(x, y); return; }
        if (swp->how == FG_WAIT) {                            /* on someone, a quick swipe along the ring turns it; anything else takes hold of them */
            if (far < .045f) return; bool turn = swp->on < 0; const float d = LV_MAX(.01f, hypotf(swp->x0, swp->y0));
            if (!turn) { const float along = fabsf(((x - swp->x0) * -swp->y0 + (y - swp->y0) * swp->x0) / d) / far; const bool soon = now - swp->t0 < STY_TRAY_SURE_MS && along > .8f; if (soon && far < STY_TRAY_SURE) return; turn = soon && d > SWP_INNER; }
            if (turn) { swp->how = FG_TURN; swp->turning = true; swp_end_flight(); }
            else { static const float r[2] = STY_TRAY_HELD; const swp_spot *const s = &swp->spot[swp->on]; swp->held = swp->on; swp->body[swp->on].free = swp->body[swp->on].gone = false; swp->dx = s->x - swp->x0; swp->dy = s->y - swp->y0; swp->hr = LV_CLAMP(r[0], s->r, r[1]); swp->how = FG_HOLD; click_play(); }
        }
        if (swp->how == FG_HOLD) { swp_mark_(0, x, y); swp_hold(x, y); return; } if (swp->how != FG_TURN) return;
        const int part = hypotf(swp->x0, swp->y0) > SWP_RING ? 0 : 1, n = swap_clicks(swp->w); const float v = swp->part[part] + swp_round(x, y) / swp_st(); swp->part[part] = n ? LV_CLAMP((float)-n, v, (float)n) : v; return;
    }
    const int how = swp->how; const bool lost = code == LV_EVENT_PRESS_LOST; swp->how = FG_NONE; swp->turning = false; swp->busy = true; swp->turns = 1;
    if (how == FG_NEXT) { if (!lost && swp->demo) { swp->demo_t = 0; if (++swp->demo_i >= SWP_HELPS) { swp->demo = false; lv_obj_invalidate(swp->scr); } } return; }
    if (how == FG_HELP) { if (!lost && hypotf(x - H[0], y - H[1]) < STY_TRAY_HELP_R + .08f) { click_play(); swp->demo = true; swp->demo_i = 0; swp->demo_t = 0; } return; }
    if (how == FG_HUB) { swp->press = .99f; if (!lost && hypotf(x, y) < STY_TRAY_HUB_R + .1f) { click_play(); if (swp->mode == SW_DONE) { swp_theirs(); swp_mode(SW_SET); } else if (swp->mode == SW_SET) swp_ask(0, 1, 0); } return; }
    if (how == FG_PUSH) { const float v = swp_speed(); if (!lost && fabsf(v) > STY_TRAY_FLICK) swp_faster(v); return; }
    if (how == FG_HOLD) {
        const int h = swp->held; swp_body *const b = &swp->body[h]; const int i = swp_since(); float vx = 0, vy = 0; if (!lost && i < swp->far_n) { const float T = LV_MAX(.03f, (now - swp->far[i].t) / 1000.0f); vx = (x - swp->far[i].x) / T; vy = (y - swp->far[i].y) / T; } const float sp = hypotf(vx, vy), f = sp > .3f ? mo_eased(sp) / sp : 0; swp->hover = -1;
        if (!lost && swp_off(swp->hx, swp->hy)) { b->has = false; swap_seat(swp->w, h, -1); swp_wake(); click_play(); return; }
        const float A = -swp_turn(); swp_spun(swp->hx, swp->hy, A, &b->x, &b->y); swp_spun(vx * f, vy * f, A, &b->vx, &b->vy); b->r = swp->hr; b->free = true; b->t = b->calm = 0; swp_wake(); return;   /* let go: it falls to the edge, or flies on */
    }
    if (how == FG_TURN) {                                     /* back to where it was, and it asks; a slow turn is only a look, or somebody could choose where it stops */
        const int part = hypotf(swp->x0, swp->y0) > SWP_RING ? 0 : 1, n = swap_clicks(swp->w); const float v = lost ? 0 : swp_speed(), at = swp->part[part]; swp->home.on = true; swp->home.t = 0; swp->home.from[0] = swp->part[0]; swp->home.from[1] = swp->part[1];
        if (fabsf(v) > STY_TRAY_FLICK || (n && fabsf(at) > .5f)) swp_ask(part, (fabsf(v) > STY_TRAY_FLICK ? v : at) < 0 ? -1 : 1, LV_CLAMP(STY_TRAY_FLICK, fabsf(v), STY_TRAY_FASTEST)); return;
    }
    if (how == FG_WAIT && !lost && swp->slot >= 0 && now - swp->t0 < 600) {   /* a tap on a slot: what is put in there */
        swp_slot = swp->slot; const came_t c = { .how = CAME_IN, .x = p.x, .y = p.y, .r = .1f * LCD_F, .bg = lv_color_hex(swp->pair[swp_slot][0]), .ink = lv_color_hex(swp->pair[swp_slot][1]) }; came_by(&c); swp_reset(); scr_bg = swp->pair[swp_slot][0]; scr_ink = swp->pair[swp_slot][1]; click_play(); screen_swap_slot(NULL);
    }
}
/* ---------- the pages ---------- */
static void swp_page(bool light) { scr_bg = PAL(0, light ? 0 : 1); scr_ink = PAL(0, light ? 1 : 0); }   /* the base pair everywhere but in the slots; the tray's own page is the light one, those round it the dark one */
static void swp_shut(void) { if (!swp) return; swp_reset(); lv_timer_delete(swp->t); heap_caps_free(swp); swp = NULL; swp_words_free(); }
static void swp_gone(lv_event_t *e) { if (swp && lv_event_get_target(e) == swp->scr) swp_shut(); }
static lv_obj_t *circle_above(lv_obj_t *s, const char *word, lv_color_t bg, lv_color_t ink, lv_event_cb_t cb) {   /* the bottom arc turned over, on a page that is no menu */
    lv_obj_t *b = act_base(s, DOME_R, cb, LV_EVENT_CLICKED, false); const arc_to to = { word, bg, ink }; dome_colours(b, &to); lv_obj_add_flag(b, IS_ARC); lv_obj_set_pos(b, LCD_R - DOME_R, (int)lrintf(LCD_R - (STY_ARC_TOP + STY_ARC_R) * LCD_F - DOME_R)); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, word); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_align(l, LV_ALIGN_BOTTOM_MID, 0, -(int)lrintf((1 - STY_ARC_TOP) * LCD_F / 2 - lv_font_get_line_height(&lv_font_montserrat_16) / 2)); return b;
}
static void swp_light(void (*go)(lv_event_t *)) { if (swp && (swp->mode != SW_SET || swp->how)) return; if (swp) swp_reset(); swp_page(false); go(NULL); }
static void swap_leave(lv_event_t *e) { if (swp) swp_reset(); screen_swaps(NULL); }
static void screen_swap(lv_event_t *e) {
    swp_page(true); swap_wheel *const w = swp_now(); lv_obj_t *s = new_screen(); swp_shut(); swp = heap_caps_calloc(1, sizeof *swp, OUTSIDE_MEM); if (!swp) { screen_set_extras(NULL); return; }
    swp->scr = s; swp->w = w; swp->nf = w->n; swp->hover = swp->held = -1; swp_colours(); swp_sit(1); for (int i = 0; i < 40; i++) swp_fall(.016f); swp_look();
    lv_obj_t *o = swp->o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_add_event_cb(o, swp_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, swp_hit, LV_EVENT_HIT_TEST, NULL); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, swp_finger, when[i], NULL);
    lv_obj_add_event_cb(s, swp_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);
    swp->top = circle_above(s, MENU_SWAP_PEOPLE, LIGHT, NAVY, swp_people); swp->top_l = lv_obj_get_child(swp->top, 0); add_back(s, swap_leave);
    lv_obj_t *h = swp->over = lv_obj_create(s); lv_obj_remove_style_all(h); lv_obj_set_size(h, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(h, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(h, LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_add_event_cb(h, swp_over, LV_EVENT_DRAW_MAIN, NULL);
    swp_scene(); if (!setting_int("tray_seen", 0)) { setting_save_int("tray_seen", 1); swp->demo = true; } swp->last = lv_tick_get(); swp->t = lv_timer_create(swp_tick, 16, NULL); show(s);
}
/* Every tray, and a new one in the circle above. One let go into it, or thrown at it, is deleted, as a coin is from Addresses */
static EXT_RAM_BSS_ATTR menu_item swp_items[LV_MAX(STY_TRAY_WAITING_N, STY_TRAY_WHEELS_N) + 2];
static void swp_open(lv_event_t *e) {
    if (menu_arg < 0) { if (swp_n >= STY_TRAY_WHEELS_N) return; int id = 1; for (int i = 0; i < swp_n; i++) if (swp_w[i].id == id) { id++; i = -1; } int at = swp_n++; while (at > 0 && swp_w[at - 1].id > id) { swp_w[at] = swp_w[at - 1]; at--; } swap_make(&swp_w[at], id, 3); swp_i = at; }
    else for (int i = 0; i < swp_n; i++) if (swp_w[i].id == menu_arg) swp_i = i; screen_swap(NULL);
}
static bool swp_away(int id) { for (int i = 0; i < swp_n; i++) if (swp_w[i].id == id) { memmove(&swp_w[i], &swp_w[i + 1], (size_t)(--swp_n - i) * sizeof *swp_w); swp_n = swp_n ? swp_n : -1; click_play(); return true; } return false; }
static void swp_none(lv_event_t *e) {}
static void screen_swaps(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR char name[STY_TRAY_WHEELS_N][12]; if (swp_n < 0) swp_n = 0; else swp_now(); swp_page(false); int n = 0; const uint32_t bg = scr_ink, ink = scr_bg;
    for (int i = 0; i < swp_n; i++) { snprintf(name[i], sizeof name[i], "Tray %d", swp_w[i].id); swp_items[n++] = (menu_item){ name[i], swp_open, swp_w[i].id, .bg = bg, .ink = ink, .r = 62, .drops = true }; }
    const bool full = swp_n >= STY_TRAY_WHEELS_N; swp_items[n++] = (menu_item){ full ? MENU_SWAP_FULL : MENU_SWAP_NEW_WHEEL, full ? swp_none : swp_open, -1, .bg = bg, .ink = ink, .arc = 2, .here = full }; swp_items[n++] = menu_back(screen_set_extras);
    lv_obj_t *s = new_screen(); marble_menu(s, PAGE_SWAPS, swp_items, n, MENU_SWAP_SAMPLES); mm_tunnel = mm[n - 2].b; mm_tunnel_takes = swp_away; mm_drop_word = MENU_SWAP_DELETE_TRAY; lv_obj_move_background(mm_tunnel);
    for (int i = 0; i < swp_n; i++) {                        /* under its name, how many slots and people */
        const int k = swp_seated(&swp_w[i]); lv_obj_t *const b = mm[i].b, *l = lv_label_create(b); lv_obj_set_style_translate_y(lv_obj_get_child(b, 0), -14, 0); lv_label_set_text_fmt(l, "%d %s,\n%d %s", swp_w[i].n, MENU_SWAP_SLOTS, k, k == 1 ? MENU_SWAP_PERSON : "people");
        lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_color(l, lv_color_hex(ink), 0); lv_obj_set_style_text_opa(l, 178, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, 13);
    } show(s);
}
/* People: who isn't on the tray. A tap puts one into the slot with the fewest, and so does a drop into the arc: the same as More coins */
static lv_obj_t *swp_line;
static void swp_line_gone(lv_event_t *e) { if (lv_event_get_target(e) == lv_event_get_user_data(e)) swp_line = NULL; }
static void swp_all_on(lv_obj_t *s) { coins_say(s, MENU_SWAP_ALL_ON); }
static void swp_drop(int k) {
    const int p = swp_items[k].arg; mm[k].held = mm[k].thrown = false; const mm_ball b = mm_take(k); lv_obj_set_user_data(b.b, (void *)(intptr_t)lrintf(b.y - b.r)); swap_wheel *const w = swp_now(); swap_seat(w, p, swap_emptiest(w)); click_play();
    const float v = 144, g = mo_gravity(), far = 2 * LCD_R + 8 - (b.y - b.r), s_ = (sqrtf(v * v + 2 * g * far) - v) / g; lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b.b); lv_anim_set_exec_cb(&a, pick_fall); const int ms = (int)(s_ * 1000); lv_anim_set_values(&a, 0, ms); lv_anim_set_duration(&a, ms); lv_anim_set_completed_cb(&a, pick_landed); lv_anim_start(&a);
    int left = 0; for (int i = 0; i < SWAP_PEOPLE; i++) left += !swap_sits(w, i); if (mm_n < 2) { if (left) { screen_swap_people(NULL); return; } if (swp_line) lv_obj_add_flag(swp_line, LV_OBJ_FLAG_HIDDEN); swp_all_on(mm_scr); } mm_on();
}
static void swp_tap(lv_event_t *e) { for (int i = 0; i < mm_n; i++) if (!mm[i].home && swp_items[i].arg == menu_arg) { swp_drop(i); return; } }
static void screen_swap_people(lv_event_t *e) {
    swp_page(false); swap_wheel *const w = swp_now(); lv_obj_t *s = new_screen(); int n = 0; for (int p = 0; p < SWAP_PEOPLE && n < STY_TRAY_WAITING_N; p++) if (!swap_sits(w, p)) swp_items[n++] = (menu_item){ swap_name(p), swp_tap, p, .bg = scr_ink, .ink = scr_bg, .here = true, .drops = true };
    swp_items[n++] = menu_back(screen_swap); mm_called = PAGE_SWAP_PEOPLE; marble_menu(s, NULL, swp_items, n, NULL); lv_obj_add_event_cb(s, swp_line_gone, LV_EVENT_DELETE, s); swp_line = text(s, MENU_SWAP_TAP, &lv_font_montserrat_16, 260); lv_obj_align(swp_line, LV_ALIGN_CENTER, 0, (int)(STY_COINS_LINE_Y * LCD_R));
    mm_drop_word = MENU_SWAP_ADD_PEOPLE; mm_drops = swp_drop; if (n < 2) { lv_obj_add_flag(swp_line, LV_OBJ_FLAG_HIDDEN); swp_all_on(s); } show(s);
}
/* A slot's page: which coin is put in, and how much. Both go round and round; None is the first of the coins */
static lv_obj_t *swp_car, *swp_code;
static void swp_code_is(void) { char b[8] = ""; const int c = swp_now()->coin[swp_slot]; if (c >= 0) snprintf(b, sizeof b, "%s", APP_COINS[swap_coin(c)].id); for (char *q = b; *q; q++) *q = (char)toupper((unsigned char)*q); lv_label_set_text(swp_code, b); }
static void swp_coin_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { if (i) *pic = COIN_LOGO[swap_coin(i - 1)]; else snprintf(b, n, "%s", MENU_SWAP_NONE); }
static void swp_much_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int c = swp_now()->coin[swp_slot]; swap_amount(c < 0 ? 0 : c, i, 1, b, n); }
static void swp_coin_turned(void *ctx, int i, bool done) { swap_wheel *w = swp_now(); w->coin[swp_slot] = (int8_t)(i - 1); w->step[swp_slot] = swp_step; carousel_set(swp_car, swp_step); swp_code_is(); }
static void swp_much_turned(void *ctx, int i, bool done) { swp_step = (uint8_t)i; swp_now()->step[swp_slot] = swp_step; }
static void screen_swap_slot(lv_event_t *e) {
    swap_wheel *const w = swp_now(); if (w->coin[swp_slot] >= 0) swp_step = w->step[swp_slot]; lv_obj_t *s = new_screen(); menu_heading(s, MENU_SWAP_PUT_IN, MENU_TITLE_Y); char b[80] = ""; const int n = swap_in(w, swp_slot); int k = 0;
    if (n > 4) snprintf(b, sizeof b, "%d people %s", n, MENU_SWAP_SPLIT); else if (!n) snprintf(b, sizeof b, "%s", MENU_SWAP_EMPTY); else { for (int p = 0; p < SWAP_PEOPLE; p++) if (w->who[p] == swp_slot) { const size_t l = strlen(b); snprintf(b + l, sizeof b - l, "%s%s", !k ? "" : k == n - 1 ? " and " : ", ", swap_name(p)); k++; } const size_t l = strlen(b); if (n > 1) snprintf(b + l, sizeof b - l, " %s", MENU_SWAP_SPLIT); else snprintf(b + l, sizeof b - l, " %c%s", tolower((unsigned char)MENU_SWAP_ALONE[0]), &MENU_SWAP_ALONE[1]); }
    lv_obj_t *l = text(s, b, &lv_font_montserrat_14, 250); lv_obj_set_style_text_color(l, MUTED, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, MENU_TITLE_Y + 28);
    wheel_at(s, LCD_R - 6, MENU_SWAP_COIN, " ", &(carousel){ .n = STY_TRAY_COINS_N + 1, .loop = true, .runs = true, .item = swp_coin_item, .turned = swp_coin_turned, .ink = LIGHT }, w->coin[swp_slot] + 1); swp_code = lv_obj_get_child(s, -2);
    swp_car = wheel_at(s, LCD_R - 6 + STY_ROWS_STEP_Y, MENU_SWAP_AMOUNT, NULL, &(carousel){ .n = STY_TRAY_STEPS_N, .loop = true, .runs = true, .item = swp_much_item, .turned = swp_much_turned, .ink = LIGHT }, swp_step); swp_code_is(); add_back(s, screen_swap); show(s);
}
