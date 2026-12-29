/* Two falls as numbers, for draw/fall.cjs */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include "pin.h"
#include "circles.h"
void random_buffer(uint8_t *b, size_t n) { static int f; if (!f) f = open("/dev/urandom", O_RDONLY); if (read(f, b, n) != (ssize_t)n) abort(); }
int main(void) { printf("["); for (int g = 0; g < 2;) { pin_deal d; pin_deal_new(&d, g); circle_at k[PIN_KEYS]; memset(k,0,sizeof k); float x[11], y[11]; for (int i=0;i<d.n;i++){k[i].r=d.r[i];k[i].bare=1;} circle_fall f; circle_at two[2] = { { .r = STY_PIN_ACT_R, .x = STY_PIN_ACT_X, .y = STY_PIN_ACT_Y }, { .r = STY_PIN_ACT_R, .x = -STY_PIN_ACT_X, .y = STY_PIN_ACT_Y } }; circles_deal(k,d.n,d.in,two,1+g,&f); for (int i=0;i<d.n;i++){x[i]=k[i].x;y[i]=k[i].y;} if (!pin_pile_good(x,y,d.r,d.n)) { free(f.xy); continue; }
 printf("%s{\"n\":[", g ? "," : ""); for (int i=0;i<d.n;i++) printf("%s%d", i?",":"", d.number[i]); printf("],\"r\":["); for (int i=0;i<d.n;i++) printf("%s%.4f", i?",":"", d.r[i]); printf("],\"at\":["); for (float t = 0; ; t += 1.6f * 3) { const int s = t >= f.steps - 1 ? f.steps - 1 : (int)t; printf("%s[", t ? "," : ""); for (int i=0;i<d.n;i++) printf("%s%.4f,%.4f", i?",":"", f.xy[(s*f.n+i)*2], f.xy[(s*f.n+i)*2+1]); printf("]"); if (s == f.steps-1) break; } printf("]}"); g++; } puts("]"); }
