#pragma once
#include "lvgl.h"
#include <stdbool.h>
/* quick.c: the quick button at the top of Home, a part for things you want at hand. Once in a visit it comes by itself, when he has spoken and his smile has gone down; after that a touch at the top of
   Home brings it. A tap on the sign inverts the colours. Held, a circle comes down from the top, as the bottom arc turned over, with the other choices on it: slide to one and let go, or let go
   and tap one. Left alone it goes. js/circle-quick.js is the web app's; shared/styles.js quick has the sizes and times, shared/menu.js quick the words and choices. */
typedef struct { bool (*rest)(void); void (*go)(const char *id); const lv_image_dsc_t *(*sign)(lv_color_t ink, float z); } quick_api;   /* rest: nothing moves on Home, and he is quiet; go: a choice; sign: the sign of Invert colours as it is now, for writing in that ink */
void quick_make(lv_obj_t *home, lv_color_t bg, lv_color_t ink, const quick_api *api);   /* on Home, when that is made; it goes with it */
void quick_visit(void);                                     /* a new visit: it comes by itself once more */
