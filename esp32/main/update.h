#pragma once
/* update.h - development build only: Update software over Wi-Fi. */
typedef enum { UPD_OFF, UPD_WAIT_JOIN, UPD_JOINED, UPD_RECEIVING, UPD_DONE, UPD_FAILED } update_state;
typedef struct {
    volatile update_state state;
    volatile int got, total;          /* bytes of the new version received so far, and in all */
    char ssid[24], pass[16];          /* the puck's own Wi-Fi network, made new each time */
    char new_version[33];
    char msg[96];                     /* why it failed */
} update_status_t;
#include <stdbool.h>
bool update_start(void);              /* starts the puck's Wi-Fi network and its update page */
void update_stop(void);               /* Wi-Fi off */
const update_status_t *update_status(void);
#define UPDATE_URL "http://192.168.4.1/"
