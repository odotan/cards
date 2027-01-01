#pragma once
/* update.h - not in the offline build: the puck's own small network and the pages on it, for a phone beside it. Two uses: telling the puck which Wi-Fi to join (main/net.c, main/newer.c), and giving it a file by hand. */
typedef enum { UPD_OFF, UPD_WAIT_JOIN, UPD_JOINED, UPD_RECEIVING, UPD_WRITING, UPD_DONE, UPD_FAILED,
               UPD_TRYING, UPD_NET_BAD, UPD_NET_OK } update_state;   /* the last three: joining the network that was picked on the phone, it didn't work (msg), and it is saved */
typedef struct {
    volatile update_state state;
    volatile int got, total;          /* bytes of the new version received so far, or while it is written, written, and in all */
    char ssid[24], pass[16];          /* the puck's own Wi-Fi network, made new each time */
    char new_version[33];
    char msg[180];                    /* why it failed */
    char net[33];                     /* the network picked on the phone */
} update_status_t;
#include <stdbool.h>
bool update_start(bool wifi);         /* starts the puck's own network and its pages; wifi: the one that asks for the Wi-Fi to join, and a phone opens it by itself */
void update_stop(void);               /* Wi-Fi off */
const update_status_t *update_status(void);
#define UPDATE_URL "http://192.168.4.1/"
