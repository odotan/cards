#pragma once
#include <stdbool.h>
#include <stdint.h>
/* jspage.cpp: one of the web app's own pages (js/circle-avatar.js) running on a puck, from the C++ that tools/js2cpp.mjs makes of its script. The script and its drawing have a task each, on a core each, so
   the interface never waits for them: it takes the newest finished picture, and tells where the finger is. One page at a time. */
#ifdef __cplusplus
extern "C" {
#endif
bool jspage_open(const char *file, const char *page, int side);  /* file: what the script puts on window, "CIRCLE_AVATAR"; page: which of its screens; side: the glass, in points. false: no memory for it */
typedef struct { int kind; uint32_t rgb; float size; } jspage_look;
bool jspage_eyes(jspage_look *e);                            /* the eyes of the avatar he made, read from what the page "avatar" has kept: which kind of js/avatar-parts.js, their colour, 0 to 1. false: he has made none */
void jspage_used(bool yes);                                  /* any time: the avatar he made is the one on the screensaver, and the page "avatar" shows its check mark pale */
bool jspage_uses(void);                                      /* once after a tap on that check mark: he is to be the one from now on */
bool jspage_kept(const char *file);                          /* a page of that file has written something down */
typedef struct {                                             /* the page "stage", js/avatar-stage.js: who: 0 Jonemo, 1 the avatar he made, 2 somebody new, under 0 nobody; parts: a bit for each that those two have on, shared/menu.js parts; on: does Jonemo have that one */
    int who, parts, clock, seconds; bool glide; bool (*on)(const char *part); const uint16_t *ground; uint32_t ink[2], paper; bool pair, behind;   /* paper, pair: with no ground, still these colors of its own; clock: 0 none, 1 with hands, 2 with digits, 3 any; seconds: how, 0 none, and whether they glide or jump; ground: the page under a clock and Jonemo, side by side points, or NULL for a plain one; ink: with a ground, the color of what is written on it, and the quieter one; behind: somebody plays over it, so it takes its time and leaves him the cores */
} jspage_who;
void jspage_stage(const jspage_who *w);                      /* before it opens, and any time after that: it shows the new one from then on */
void jspage_room(float x, float y, float k);                 /* any time: how far beside and under the middle he stands, in points of 360, and how big */
bool jspage_hand(int *how, float *from, float *s);           /* behind, with seconds that glide: they are not in the picture, and whoever shows it draws them over it: how as in jspage_who, where the line begins, in points of 360, and the seconds as they are now. false: nothing of that kind */
bool jspage_juggles(void);                                   /* whoever stands in the clock juggles its digits now: then he stands low */
int jspage_has(void);                                        /* a bit for each part the avatar he made has at all, as the last "stage" saw it */
void jspage_finger(int what, float x, float y);              /* 0 down, 1 on its way, 2 up; in points */
const uint16_t *jspage_picture(bool *fresh);                 /* the newest one, whole until the next call; NULL: none yet. fresh: it wasn't there the last time */
bool jspage_new(int box[4]);                                 /* where the picture that jspage_picture gave last differs from the one it gave before: x1, y1, x2, y2. false: nowhere */
bool jspage_full(void);                                      /* it had to give up: there is no memory for it */
typedef struct { float script, draw, waits, glass, every; } jspage_pace;    /* ms a picture, smoothed over about twenty: the script, the drawing, how long the script then waits before it goes on, what the interface needs to paint and send all that it does meanwhile, and from one picture on the glass to the next */
void jspage_took(jspage_pace *p);                            /* of the page that is open, or was last */
void jspage_keep(void);                                      /* writes down what the page wants kept, if there is something new; from the interface's own task, now and then */
bool jspage_still(void);                                     /* it stops where it is and gives back all its memory but its last picture, which jspage_picture goes on giving; jspage_open starts it again. false: there was nothing to stop */
bool jspage_stands(void);                                    /* it was told to, and has not been opened since */
void jspage_close(void);                                     /* the page is left: what it wants kept is written, and all its memory is free again */
#ifdef __cplusplus
}
#endif
