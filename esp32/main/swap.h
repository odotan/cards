#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "dome.h"
#include "styles_defaults.h"
/* swap.c: the swap wheel, Extras > Swap wheel (task 20; Ofir 2026-12-26 07:58: "drag and drop these coins, or who are going to be actually people, onto the slots, and then do a spin... like the
   Wheel of Fortune", 19:22: "Yes."). SAMPLES ONLY: no real coin moves, nothing is signed, and the screen says so. The rules, the same as the first part of the web app's js/circle-swap.js, and
   the picture of the wheel; the pages are in ui.c. Numbers: shared/styles.js swap. Slots stand still and people sit in them; the tray inside turns and carries what lies before each slot to other
   slots, one click being one slot; what lands before a slot is split equally between the people in it. */
#define SWAP_PEOPLE STY_TRAY_NAMES_N
#define SWAP_SLOTS STY_TRAY_MOST
typedef struct { uint8_t n, clicks; int8_t who[SWAP_PEOPLE], coin[SWAP_SLOTS]; uint8_t step[SWAP_SLOTS]; } swap_wheel;   /* n: how many slots; clicks: how far Spin moves it, 0 for any number; who: each person's slot, -1 for none; coin, step: what lies before each slot, coin -1 for nothing */
const char *swap_name(int person);
int  swap_coin(int c);                                       /* sample coin c among the app's coins (coins.h) */
void swap_make(swap_wheel *w, int n);
int  swap_in(const swap_wheel *w, int slot);                 /* how many people are in it */
void swap_set_slots(swap_wheel *w, int n);
void swap_seat(swap_wheel *w, int person, int slot);         /* -1: off the wheel. Whoever sat alone takes what lay before them along, if the new place has nothing yet */
int  swap_emptiest(const swap_wheel *w);                     /* where a tap puts someone */
int  swap_from(int n, int slot, int clicks);                 /* whose thing lies before it after so many clicks */
void swap_landed(swap_wheel *w, int clicks);                 /* now it is theirs */
void swap_amount(int c, int step, int people, char *b, size_t size);   /* each one's part, in three figures */
int  swap_any(int n, uint32_t chance);                       /* how far a spin left to chance goes: every slot as likely as any other */
int  swap_pushed(float at, float speed, int n, uint32_t chance);   /* where a push that ran on ends; speed: clicks a second */
float swap_time(int clicks);                                 /* how long a spin takes, seconds */
float swap_at(float p0, float p1, float t, float T);         /* where the tray is t into it */
uint32_t swap_hue(int i, int n, bool ink);                   /* the color of slot i where the palette hasn't enough, or its writing's */
/* ---------- the picture ---------- */
typedef struct { float k, s; bool flat, right; int16_t slot; } swap_ray;   /* where two slots meet: k: how far across for one down; s: how steep; slot: the one after it, clockwise */
typedef struct { float cx, cy, r0, r1; int n, rays, ups; float turn, step; const uint16_t *color; swap_ray *ray; bool seams; dome_rim rim; } swap_ring;   /* one ring of slots; ray: first the ups that go up, from left to right, then the ones that go down */
void swap_ring_set(swap_ring *q, float cx, float cy, float r0, float r1, int n, float turn, const uint16_t *color, swap_ray *room, int dome);   /* turn: how far slot 0's middle is from the top, clockwise, in radians; room: for SWAP_RAYS(n) */
#define SWAP_RAYS(n) ((n) + 4)                                /* four can lie nearly flat, and those are in it twice */
void swap_ring_row(const swap_ring *q, uint16_t *px, int x1, int x2, int y, uint16_t ground);   /* px: where the row's pixel 0 is or would be */
void swap_disc_row(float cx, float cy, float r, uint16_t *px, int x1, int x2, int y, uint16_t c);
