#pragma once
#include <stdbool.h>
/* light.h - for the two that draw on a screen: display.c and display_strips.c. What the rest asks for is in display.h. */
void light_start(int pin);           /* dark at first */
void light_up(void);                 /* the first picture is on the glass */
bool light_is_up(void);
void frame_start(void);
void frame_end(void);
void frame_took(uint32_t busy_us);                          /* the same for one that was timed elsewhere */
