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
    void (*pulls)(bool on);                                  /* there is a text to move about in, or not any more: the pad can come up over the keys, or it can't. NULL: never */
    void (*holds)(bool on);                                  /* the space bar is held, as on a phone: the page brings the pad up over the keys, and the finger, still down, moves the place of the next letter in every direction; let go, the keys come back. NULL: nothing happens */
    const char *tip; void (*slid)(void);                     /* tip: that the space bar, held or slid along, moves the place, or NULL. slid: it did, for the first time; NULL: it had before, so the bar needs no arrows */
    char *text; size_t room;                                 /* the page's own place for what is typed, room with its end. It starts with what stands there, and it stays when the page goes: wiping it is the page's */
    int least;                                               /* letters before the circle does something; 0: none at all will do too */
    bool hides;                                              /* a password: dots, until its eye is tapped */
    void (*done)(void);                                      /* the circle was tapped */
    bool keyed;                                              /* a large text: the page's act is a key in the last row, with its word, because the area at the foot is the pad all the time */
    bool plain;                                              /* words of a language: the letter that is likelier next is easier to hit. Never for a password */
    bool moves;                                              /* with fits: and the letters that can come next get larger */
    int (*fits)(const char *typed, uint16_t next[26], const char *words[3]);   /* how many words fit; next: how many of them go on with that letter; words: the first three, one that is typed whole before the others */
    void (*take)(const char *word); void (*list)(void);        /* with fits: a word was picked; all of them are asked for */
    const char *(*had)(int k);           /* with fits: the word that was taken for place k, from 0, or NULL behind the last. The rows over the keys then show the places beside the one that is typed, and turn under a finger. ready is asked after every change, and done is what the page's button does */
    bool (*stands)(void); const char *(*wrong)(void);        /* with had: the word that is typed whole stands in its place already, so it isn't offered; and what is said there, where nothing is to be offered, or NULL */
    int all, (*place)(void); void (*turn)(int k);            /* with had: how many places there are, the one that is typed now, and that it is to be k from here on, up to the first one without a word */
    const char *(*alike)(const char *text, int from, int to, int k);   /* another word, the k-th of at most three, that sounds like the one from one letter to another, or NULL: there is none. A tap on such a word picks it and offers them. NULL: nobody asks */
    void (*took)(const char *text, int from, int to, int k);   /* with alike: that one takes its place, right now */
    void (*speak)(void);                                     /* the microphone beside the text was tapped; NULL: there is none */
} keyboard;
lv_obj_t *keyboard_make(lv_obj_t *screen, const keyboard *k);
void keyboard_go(lv_obj_t *o);                             /* the circle was tapped */
void keyboard_again(lv_obj_t *o, const char *title);   /* the page has changed the text */
/* That circle pulled up: up, 0 to 1, how far. The keys make place for more and larger rows of the text, and a finger that swipes on it, in any direction, moves the place of the next letter: from here on, and then px of 360 at a time */
void keyboard_pad(lv_obj_t *o, float up);
void keyboard_swipe_from(lv_obj_t *o); void keyboard_swipe(lv_obj_t *o, float x, float y);
/* Spoken in place of typed: the keys go away and what is heard stands there large, until it is turned off again. false: no memory for it */
bool keyboard_hears(lv_obj_t *o, const char *title);          /* title: over it; another one while it goes on, or NULL: the keys come back. The words have to stay */
#define KEYBOARD_TAIL 320
#define KEYBOARD_WORD 24                                     /* no word that sounds like another is longer, with its end */
/* What came since the last time: words that stay, which go into the text where its caret stood, and all of those that may still change, paler behind them. false: the text has no more room */
bool keyboard_heard(lv_obj_t *o, const char *sure, const char *unsure);
void keyboard_wrong(lv_obj_t *o, const char *what);          /* what was typed was not it: the text swings from side to side, and what says so stands in the title's place for a while */
void keyboard_says(lv_obj_t *o, const char *what);           /* in the title's place for a while; NULL: that no more letters fit */
int keyboard_where(lv_obj_t *o);                             /* in front of which letter the next one goes */
void keyboard_at(lv_obj_t *o, int letter);                   /* the next one goes in front of that letter */
void keyboard_pick(lv_obj_t *o, int from, int to);           /* the word from one letter to another is picked: what is typed or spoken next takes its place, erase takes it away, and a tap or a finger that moves the place only lets go of it */
int keyboard_from(lv_obj_t *o);                              /* where the picked word begins, or keyboard_where without one */
