/*
 * touch_path.h - what the finger did, handed on whole.
 * The chip is asked every 8 ms on the other core; LVGL looks when it has time, and just as a new screen is being pulled in that can be a tenth of a second
 * later. A swipe that began at the very edge, or was over by then, used to lose its start and its end ("oh, it sort of does", Ofir 2026-12-26 10:28).
 * So the first point of a touch always comes first, and the last one before the finger is said to be up.
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef struct { volatile uint32_t first, last; volatile uint32_t n; volatile bool down; uint32_t seen, told; bool open; } touch_path;   /* n: which touch it is; a point is 1 << 31 | x << 12 | y */
static inline void touch_path_put(touch_path *t, uint32_t v) {   /* what the chip says now, 0: no finger */
    if (!v) { t->down = false; return; }
    if (!t->down) { t->first = v; t->last = v; t->down = true; t->n++; } else t->last = v;
}
static inline uint32_t touch_path_get(touch_path *t) {       /* what LVGL is to hear next */
    const uint32_t n = t->n;
    if (t->open && t->seen != n) { t->open = false; return 0; }   /* another touch began since: the old one ends first */
    if (!t->open) { if (t->seen == n) return 0; t->seen = n; t->open = true; return t->told = t->first; }
    const bool down = t->down; const uint32_t v = t->last; if (t->n != n) { t->open = false; return 0; }
    if (!down && v == t->told) { t->open = false; return 0; }
    return t->told = v;
}
