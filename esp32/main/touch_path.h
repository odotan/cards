/*
 * touch_path.h - what the finger did, handed on whole.
 * The chip is asked every 8 ms on the other core; LVGL looks when it has time, and just as a new screen is being pulled in that can be a tenth of a second
 * later. A swipe that began at the very edge, or was over by then, used to lose its start and its end.
 * So the first point of a touch always comes first, and the last one before the finger is said to be up.
 */
#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef struct { volatile uint32_t first, last; volatile uint32_t n; volatile bool down; uint8_t close; uint32_t seen, told; bool open; } touch_path;   /* n: which touch it is; a point is 1 << 31 | x << 12 | y */
/* The chip's five bytes: how many fingers, and where the first one is. A chip that is just waking up answers with nonsense, 15 fingers beside the glass: that is no finger */
static inline uint32_t touch_read(const uint8_t *b, int w, int h) {
    const uint32_t n = b[0] & 0x0f, x = (uint32_t)(b[1] & 0x0f) << 8 | b[2], y = (uint32_t)(b[3] & 0x0f) << 8 | b[4];
    return n && n <= 5 && x <= (uint32_t)w && y <= (uint32_t)h ? 1u << 31 | x << 12 | y : 0;
}
/* While the light is down a finger counts from the second time that it is seen within so many looks, so one wrong reading never brings anything up. Not only from the second in a row: a chip that is just waking up leaves some looks without an answer, and a short tap was lost that way */
#define TOUCH_LOOKS 12
static inline uint32_t touch_sure(touch_path *t, uint32_t v, bool rests) {
    const bool first = v && !t->close; if (v) t->close = TOUCH_LOOKS; else if (t->close) t->close--; return first && rests && !t->down ? 0 : v;
}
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
