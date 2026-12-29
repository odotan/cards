/* Made by tools/sign_icons.mjs from the app's shared/styles.js sign_icons. Each sign: points x, y on a square of 24, times ten; 255 ends a line, and a second one the sign */
#pragma once
#include <stdint.h>
typedef enum { SIGN_NONE, SIGN_AGAIN, SIGN_PLAY, SIGN_STOP, SIGN_PAUSE, SIGN_SAVE, SIGN_ADD, SIGN_TAKE, SIGN_REMOVE, SIGN_CHECK, SIGN_ERASE, SIGN_COPY, SIGN_SHIFT, SIGN_WRITE, SIGN_WEB } sign_icon;
static const uint8_t SIGN_AGAIN_AT[] = { 195, 120, 193, 136, 188, 151, 181, 164, 170, 176, 157, 185, 143, 191, 128, 195, 112, 195, 96, 191, 82, 185, 69, 175, 59, 164, 51, 150, 47, 135, 45, 119, 47, 104, 52, 89, 60, 75, 70, 64, 83, 55, 98, 48, 113, 45, 129, 46, 144, 49, 158, 56, 171, 65, 255, 195, 35, 195, 75, 155, 75, 255, 255 };
static const uint8_t SIGN_PLAY_AT[] = { 80, 55, 80, 185, 185, 120, 80, 55, 255, 255 };
static const uint8_t SIGN_STOP_AT[] = { 85, 65, 155, 65, 169, 71, 175, 85, 175, 155, 169, 169, 155, 175, 85, 175, 71, 169, 65, 155, 65, 85, 71, 71, 85, 65, 85, 65, 255, 255 };
static const uint8_t SIGN_PAUSE_AT[] = { 90, 60, 90, 180, 255, 150, 60, 150, 180, 255, 255 };
static const uint8_t SIGN_SAVE_AT[] = { 120, 35, 120, 150, 255, 82, 112, 120, 150, 158, 112, 255, 50, 195, 190, 195, 255, 255 };
static const uint8_t SIGN_ADD_AT[] = { 120, 55, 120, 185, 255, 55, 120, 185, 120, 255, 255 };
static const uint8_t SIGN_TAKE_AT[] = { 55, 120, 185, 120, 255, 255 };
static const uint8_t SIGN_REMOVE_AT[] = { 70, 70, 170, 170, 255, 170, 70, 70, 170, 255, 255 };
static const uint8_t SIGN_CHECK_AT[] = { 50, 125, 95, 170, 190, 75, 255, 255 };
static const uint8_t SIGN_ERASE_AT[] = { 90, 65, 180, 65, 194, 71, 200, 85, 200, 155, 194, 169, 180, 175, 90, 175, 35, 120, 90, 65, 255, 115, 97, 161, 143, 255, 161, 97, 115, 143, 255, 255 };
static const uint8_t SIGN_COPY_AT[] = { 110, 85, 170, 85, 183, 88, 192, 98, 195, 110, 195, 170, 192, 183, 183, 192, 170, 195, 110, 195, 98, 192, 88, 183, 85, 170, 85, 110, 88, 98, 97, 88, 110, 85, 110, 85, 255, 155, 85, 155, 65, 149, 51, 135, 45, 65, 45, 51, 51, 45, 65, 45, 135, 51, 149, 65, 155, 85, 155, 255, 255 };
static const uint8_t SIGN_SHIFT_AT[] = { 120, 40, 200, 120, 155, 120, 155, 190, 85, 190, 85, 120, 40, 120, 120, 40, 255, 255 };
static const uint8_t SIGN_WRITE_AT[] = { 45, 195, 55, 155, 160, 50, 172, 44, 185, 46, 194, 55, 196, 68, 190, 80, 85, 185, 45, 195, 255, 140, 70, 170, 100, 255, 255 };
static const uint8_t SIGN_WEB_AT[] = { 120, 40, 136, 42, 151, 46, 164, 53, 177, 63, 187, 76, 194, 89, 198, 104, 200, 120, 198, 136, 194, 151, 187, 164, 177, 177, 164, 187, 151, 194, 136, 198, 120, 200, 104, 198, 89, 194, 76, 187, 63, 177, 53, 164, 46, 151, 42, 136, 40, 120, 42, 104, 46, 89, 53, 76, 63, 63, 76, 53, 89, 46, 104, 42, 120, 40, 120, 40, 255, 40, 120, 200, 120, 255, 120, 40, 130, 42, 139, 46, 148, 53, 155, 63, 162, 76, 166, 89, 169, 104, 170, 120, 169, 136, 166, 151, 162, 164, 155, 177, 148, 187, 139, 194, 130, 198, 120, 200, 110, 198, 101, 194, 92, 187, 85, 177, 78, 164, 74, 151, 71, 136, 70, 120, 71, 104, 74, 89, 78, 76, 85, 63, 92, 53, 101, 46, 110, 42, 120, 40, 120, 40, 255, 255 };
static const uint8_t *const SIGN_AT[] = { 0, SIGN_AGAIN_AT, SIGN_PLAY_AT, SIGN_STOP_AT, SIGN_PAUSE_AT, SIGN_SAVE_AT, SIGN_ADD_AT, SIGN_TAKE_AT, SIGN_REMOVE_AT, SIGN_CHECK_AT, SIGN_ERASE_AT, SIGN_COPY_AT, SIGN_SHIFT_AT, SIGN_WRITE_AT, SIGN_WEB_AT };
