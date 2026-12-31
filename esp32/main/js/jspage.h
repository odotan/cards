#pragma once
#include <stdbool.h>
#include <stdint.h>
/* jspage.cpp: one of the web app's own pages (js/circle-avatar.js) running on a puck, from the C++ that tools/js2cpp.mjs makes of its script. The script and its drawing have a task each, on a core each, so
   the interface never waits for them: it takes the newest finished picture, and tells where the finger is. One page at a time. */
#ifdef __cplusplus
extern "C" {
#endif
bool jspage_open(const char *file, const char *page, int side);  /* file: what the script puts on window, "CIRCLE_AVATAR"; page: which of its screens; side: the glass, in points. false: no memory for it */
bool jspage_kept(const char *file);                          /* a page of that file has written something down */
void jspage_stage(int who, int parts, bool head);            /* for the page "stage", before it opens: 1 the avatar he made, 2 somebody new; a bit for each part he has on, shared/menu.js parts; head: only his head */
void jspage_room(float y, float k);                          /* and any time: how far under the middle he stands, in points of 360, and how big */
int jspage_has(void);                                        /* a bit for each part the avatar he made has at all, as the last "stage" saw it */
void jspage_finger(int what, float x, float y);              /* 0 down, 1 on its way, 2 up; in points */
const uint16_t *jspage_picture(bool *fresh);                 /* the newest one, whole until the next call; NULL: none yet. fresh: it wasn't there the last time */
bool jspage_full(void);                                      /* it had to give up: there is no memory for it */
void jspage_keep(void);                                      /* writes down what the page wants kept, if there is something new; from the interface's own task, now and then */
void jspage_close(void);                                     /* the page is left: what it wants kept is written, and all its memory is free again */
#ifdef __cplusplus
}
#endif
