#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* amounts.c: what is on an address, for the page of an open coin. Looked up at the same sites as the web app does (shared/amounts.js), over the Wi-Fi that Jonemo knows; a coin has up to five,
   which are asked one after the other until one gives an answer. Where none did its place says so, and with no Wi-Fi, and for a coin that nobody can tell of, there is no amount and its place stays empty. What was asked and answered is kept in memory alone, never in the flash, over a restart but not without power.
   The JC3636W518 asks while the page is up. The ESP32-C3 has no Wi-Fi in its main program: that notes what it wants, and the updater asks while the screen is dark (main/newer.h) */
bool amounts_can(int coin);                                 /* coin: core/coins.h */
void amounts_want(int coin, const char *address);           /* it is in front: asked about unless that was just done */
bool amounts_get(int coin, const char *address, char *b, size_t n, bool *fresh);   /* false: not known. fresh: seen in the last AMOUNTS_FRESH_S */
int amounts_missing(int coin, const char *address);         /* 0: known, or never asked about; 1: on its way; 2: nobody gave an answer, and nothing is known from before */
bool amounts_due(void);                                     /* one is wanted that nobody has asked about yet */
void amounts_drop(void);                                    /* nobody could be asked: nothing is wanted for now; what is known stays */
void amounts_forget(void);                                  /* nothing is known any more: a wallet is gone */
uint32_t amounts_turn(void);                                /* another number each time one has come */
void amounts_put(int coin, const char *address, const char *text);    /* the answer; NULL: none came */
bool amounts_read(int coin, int nth, const char *says, char *b, size_t n);   /* the amount in what the coin's nth site answered, in whole coins, up to eight digits after the point */
void amounts_ask(volatile bool *stop, int wait_ms);         /* on the Wi-Fi now: asks about all that is wanted, and about what comes in the next wait_ms */
#define AMOUNTS_FRESH_S 600
#define AMOUNTS_EACH_S 300                                  /* asked again after so long, while it is in front; */
#define AMOUNTS_AGAIN_S 30                                  /* and after so long when no answer came */
