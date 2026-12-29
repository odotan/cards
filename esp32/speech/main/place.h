/* place.h: where the speech test lies in the flash of the big puck, for the program itself and for the page that brings it (main/speech_get.c).
   The program goes into the app slot that isn't running, the model into the rest of that slot and on into the part after the settings that nothing uses. Every part begins on a page of 64 KB. */
#pragma once
#define PLACE_MODEL 0x140000                                /* from the start of the slot: the program has to be smaller */
#define PLACE_FIRST (0x600000 - PLACE_MODEL)                /* so much of the model fits behind it */
#define PLACE_REST 0xC20000                                 /* there it goes on: after nvs in partitions.csv */
#define PLACE_MODEL_SIZE 7705504
#define PLACE_PIECES 7698832                                /* in the model file: where the letters of its pieces begin */
#define PLACE_LM 0x2A0000                                   /* the language model, from PLACE_REST on */
#define PLACE_LM_SIZE 1288852
#define PLACE_END 0x1000000
_Static_assert(PLACE_MODEL_SIZE - PLACE_FIRST <= PLACE_LM && PLACE_REST + PLACE_LM + PLACE_LM_SIZE <= PLACE_END, "the model doesn't fit");
