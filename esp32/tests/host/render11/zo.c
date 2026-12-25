#include "pvh.c"
static void tap(int px,int py){ ft_x=px; ft_y=py; ft_down=true; run(60); ft_down=false; run(30); }
int main(void){ start(); char b[20]; int n=0;
 for(int j=0;j<300;j++) run(10);
 for(int i=0;i<mm_n;i++) if(!strcmp(mm_items[i].label,"Settings")){ tap((int)mm[i].x,(int)mm[i].y); break; }
 for(int f=0;f<6;f++){ snprintf(b,20,"zo%d",n++); shot0(b); run(130);} run(2500);
 tap(180,340); for(int f=0;f<6;f++){ snprintf(b,20,"zo%d",n++); shot0(b); run(130);} }
