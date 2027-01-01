/*
 * line.h - the fellow who is one line, and the stories he acts out (task 18).
 *
 * One stroke from rim to rim: the ground, and in it he himself, whatever he meets and the sky. A poem is written on the spot, funny on
 * purpose, and he acts it out line by line. The same as the web app's Developer > One line: js/line.js moves and draws him there, line.c here;
 * the stories, their words and drawings and the numbers come from the app's shared/ folder through core/line_data.h. His poems are made
 * from numbers of their own and never meet a phrase, a key or a seed.
 */
#pragma once
#include <stdint.h>
#include <stdbool.h>

bool line_open(bool light);                                 /* takes its memory (about 100 KB, light: half of it); false: there isn't enough. light: for a slower chip */
void line_close(void);                                      /* and gives it back */
void line_story(void);                                      /* a new poem, from the start */
bool line_step(float dt);                                   /* seconds; true when the line of the poem has changed */
bool line_over(void);                                       /* the story has ended */
const char *line_words(void);                               /* the line of the poem that he acts, NULL between stories */
typedef struct { int16_t x1, y1, x2, y2; } line_area;
int  line_shape(line_area *out);                            /* works out the picture of this moment, on the page of 360; out: up to 15 places that are not as they were */
void line_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2, const uint16_t *ink);   /* puts the part x1, y1 to x2, y2 of it at px. ink[0..16]: from the page's color to his */
/* where the rows of a line of the poem break: the least rows in which each has room, about equally full. width: how wide a piece of text is. Gives how many, 0 when it doesn't fit; at: where each next one begins */
int  line_rows(const char *s, int (*width)(const char *s, int n), int at[3]);
