#include <stdint.h>
#pragma once
void touch_start(void);   /* makes the LVGL pointer for the CST816 touch chip */
int touch_bus_scan(uint8_t *found, int cap);   /* addresses that answer on the touch chip's I2C wires */
