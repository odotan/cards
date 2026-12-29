/* hear.h: the microphone and the recognizer (components/tinyasr), each in a task of its own on the second core. What was said is in the memory only while the page is open. */
#pragma once
#include <stdbool.h>
#define HEAR_S 20                                           /* so long at a time: what the memory has room for */
#define HEAR_TEXT 2000
typedef enum { HEAR_ANY, HEAR_SEED, HEAR_STORY, HEAR_KINDS } hear_kind;   /* any words, the 2,048 of a mnemonic, or those of a story */
typedef enum { HEAR_IDLE, HEAR_LISTENS, HEAR_THINKS, HEAR_DONE, HEAR_NOTHING, HEAR_NO_MIC, HEAR_NO_MEMORY, HEAR_NO_MODEL } hear_state;
bool hear_begin(int mic);                                   /* finds the model beside the program and gets the memory. mic: 1 or 2, boardver.h; 0: looks which one is there. false: hear_now() says why */
void hear_listen(hear_kind kind);
void hear_enough(void);                                     /* the speaking is over: now it reads */
void hear_drop(void);                                       /* what is being said is thrown away */
hear_state hear_now(void);
const char *hear_text(void);                                /* HEAR_DONE */
float hear_loud(void);                                      /* 0 to 1, now */
float hear_spoke(void); float hear_took(void);              /* seconds */
