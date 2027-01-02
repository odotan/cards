#pragma once
#include <stdbool.h>
#include <stddef.h>
/* net.c: the puck's Wi-Fi, all of it in one place (not in the offline build: sdkconfig.offline). It is off, and its memory given back, whenever nobody asked for it.
   Two uses: the puck's own small network, for a phone beside it (main/update.c), and the network at home, only to look for a new version of the software (main/newer.c). */
typedef struct { char name[33]; int strength; bool open; } net_seen_t;   /* strength in dBm, nearer to 0 is stronger */
typedef enum { NET_JOINED, NET_NO_SUCH, NET_WRONG_PASSWORD, NET_NO_ANSWER, NET_NO_ADDRESS, NET_NOT_ON } net_result;   /* NO_ADDRESS: the network let it in, but its router gave no address. NOT_ON: the radio itself did not start, net_fault() says why */

const char *net_fault(void);                                /* why the last start failed, for the screen and for About; NULL: it did not */
bool net_step(const char *what, int e);                     /* e: an esp_err_t. True when it is ESP_OK; otherwise it is kept as the fault */
bool net_known(char *name, size_t cap);                     /* a network was saved; its name, if name isn't NULL */
bool net_save(const char *name, const char *pass);          /* it let us in: that one from now on, and its password is kept with the last ten */
bool net_kept(int i, char *name, size_t cap, char *pass, size_t cap2);   /* the kept ones, the last one first; false: there is no i-th */
bool net_pass(const char *name, char *pass, size_t cap);    /* the password kept for it */
void net_forget(void);                                      /* the one it joins; the others stay */

bool net_own(const char *name, const char *pass);           /* starts the puck's own network, for one phone; it can look round and join another meanwhile */
bool net_connected(void);                                  /* it has joined a network and has an address there */
int net_why(void);                                          /* the last no of a network, by its number (wifi_err_reason_t); 0: there was none */
extern volatile bool net_phone_here;                        /* a phone is on it */
int net_look(net_seen_t *out, int max);                     /* the networks round here, the strongest first; waits about 2 s. After net_own() */
net_result net_join(const char *name, const char *pass, int ms);   /* waits until it has an address, or for ms; name NULL: the saved one */
void net_off(void);                                         /* everything off, and the memory given back */

/* The same for a page that goes on meanwhile: asked for, and looked at a few times a second. Each turns Wi-Fi on and off again by itself */
typedef enum { NET_ASK_NONE, NET_ASK_BUSY, NET_ASK_SEEN, NET_ASK_JOINED, NET_ASK_WRONG, NET_ASK_NO_SUCH, NET_ASK_NO_ANSWER, NET_ASK_FAULT } net_ask_state;
void net_ask_look(void);                                    /* which networks are round here: NET_ASK_SEEN, then net_ask_seen() */
void net_ask_join(const char *name, const char *pass);      /* joins it once and saves it: NET_ASK_JOINED, or why not */
net_ask_state net_asked(void);
int net_ask_seen(net_seen_t *out, int max);
void net_ask_stop(void);                                    /* nobody waits for it any more */
