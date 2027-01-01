#pragma once
#include <stdbool.h>
#include <stdint.h>
/* guide.c: he as the guide (task 11): the order of things when he speaks. His eyes come up, a small mouth comes in, the words appear one by one with it, the mouth goes, the words stand for a
   moment, and he names the next circle or goes back down. What he says, and when each word and syllable comes: core/guide_data.h, made from the app's shared/guide.js. The web app's
   js/circle-guide.js does the same, step for step. No LVGL in here; guide_lv.c draws. */
typedef struct {
    bool (*on)(void);                  /* Settings: is the guide on */
    int (*seen)(int screen);           /* one more opening of this screen (GD_S_...): how often now. Kept in RAM is enough; ui.c may keep it in NVS */
    bool (*has)(int circle);           /* is this circle (GD_C_...) on the screen now */
    bool (*pulls)(void);                                    /* on Home: he says first how to pull Settings down */
    bool (*pad)(void);                                      /* the bottom arc has the pad with the arrows now */
} guide_api;
enum { GUIDE_OFF, GUIDE_IDLE, GUIDE_WAIT, GUIDE_UP, GUIDE_IN, GUIDE_TALK, GUIDE_AFTER, GUIDE_STAND, GUIDE_BETWEEN, GUIDE_DOWN };
typedef struct {
    int phase, line;                   /* line: GD_..., -1 when he says nothing */
    int shown;                         /* how many of the line's words show */
    float ink;                         /* how much of them, 0 to 1 */
    float up, room, mouth, open, nod;  /* his eyes: 0 where the screen has them, 1 at GD_EYES_Y; how far the circles have made room; how much of his mouth there is; how far it is open; px he nods down */
    uint32_t t;                        /* ms in this phase */
    bool held, busy;                   /* held: a code or a bar waits, it is his turn; busy: something still moves */
} guide_now;
void guide_start(const guide_api *a);
void guide_open(int screen, bool home, bool from_home, bool low, bool still);   /* home: it is Home; from_home: it was opened from Home; low: the bottom arc is the screen's own button, not Back; still: without movement */
void guide_close(void);                /* the screen is left */
bool guide_event(int line);            /* GD_EV_...: something happened */
void guide_press(void);                /* any press: he makes way */
bool guide_again(void);                /* a tap on his eyes or on the screen's name */
bool guide_step(uint32_t ms);          /* once a frame; true: something changed, draw again */
const guide_now *guide_is(void);
int guide_look(int *circle);           /* where his eyes go: GD_LOOK_..., -1 when that is not his to say; circle: GD_C_... with GD_LOOK_CIRCLE */
int guide_mood(void);                  /* GD_MOOD_... */
typedef struct { char at[200]; const char *say[2]; } guide_rows;
void guide_say(int line, guide_rows *r);   /* its two rows in the language that was chosen; the first can be empty */
typedef struct { const char *text; uint8_t line; uint16_t at; } guide_word;
int guide_said(const guide_word **w);  /* the words of the line that he is at, and how many; they stay until his next one */
int guide_lines(uint8_t *id, int most);   /* every line he may say on this screen, the one he is at included: how many. For one place for them all */
