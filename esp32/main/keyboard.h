#pragma once
#include "lvgl.h"
/* keyboard.c: the one keyboard for the round glass, on every page where something is typed, with what is typed over it. The web app has the phone's. The layout and the sizes: shared/styles.js typing.
   A letter counts when the finger is lifted; until then it slides to the next one, and it stands over the finger, where it can be seen. An X beside the text takes all of it away. The place of the next letter moves with a tap on the text, or with a finger along the space bar.
   What goes on is the page's own circle at the bottom: ready says when it can, keyboard_go does it
   Where only words of a list can be typed (fits), only the letters that lead to one can be pressed, and the words that still fit stand in place of the space bar */
typedef struct {
    const char *title, *hint;                                /* over the text while there is room, and what stands there before anything is typed. All words have to stay */
    lv_color_t ink, paper;
    const char *word;                                        /* on the circle that goes on */
    void (*ready)(bool on);                                  /* that circle has something to do now, or not any more */
    const char *tip; void (*slid)(void);                     /* tip: that a finger along the space bar moves the place, or NULL. slid: it did, for the first time; NULL: it had before, so the bar needs no arrows */
    char *text; size_t room;                                 /* the page's own place for what is typed, room with its end. It starts with what stands there, and it stays when the page goes: wiping it is the page's */
    int least;                                               /* letters before the circle does something; 0: none at all will do too */
    bool hides;                                              /* a password: dots, until its eye is tapped */
    void (*done)(void);                                      /* the circle was tapped */
    bool plain;                                              /* words of a language: the letter that is likelier next is easier to hit. Never for a password */
    bool moves;                                              /* and the keys themselves get wider and narrower */
    int (*fits)(const char *typed, uint16_t next[26], const char *words[3]);   /* how many words fit; next: how many of them go on with that letter; words: the first three, one that is typed whole before the others */
    void (*take)(const char *word); void (*list)(void); void (*undo)(void);    /* with fits: a word was picked; all of them are asked for; erase, with nothing typed */
    const char *before;                                      /* with fits: the word before, pale beside it */
} keyboard;
lv_obj_t *keyboard_make(lv_obj_t *screen, const keyboard *k);
void keyboard_go(lv_obj_t *o);                             /* the circle was tapped */
void keyboard_again(lv_obj_t *o, const char *title, const char *before);   /* the page has changed the text */
void keyboard_at(lv_obj_t *o, int letter);                   /* the next one goes in front of that letter */
