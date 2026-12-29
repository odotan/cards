#pragma once
#include "lvgl.h"
/* keyboard.c: the one keyboard for the round glass, for every page where letters are typed, with its line of text over it. The web app's is js/circle-keyboard.js; the layout and the sizes of both are
   shared/styles.js typing. A letter counts when the finger is lifted; until then it slides to the next one. */
typedef struct {
    const char *title, *hint; lv_color_t ink, paper, ok[2];  /* hint: what stands there before anything is typed; ok: the check's circle and its mark. The words have to stay */
    void (*ball)(lv_layer_t *l, const lv_area_t *at, lv_color_t c, lv_opa_t opa);   /* draws that circle as the page's others */
    void (*done)(const char *text);                          /* the check was tapped, or NULL */
} keyboard;
lv_obj_t *keyboard_make(lv_obj_t *screen, const keyboard *k);
const char *keyboard_text(lv_obj_t *o);                      /* what is typed. It is wiped when the page goes */
