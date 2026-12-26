#include "pvh.c"
int main(void){ start(); screen_splash(); char b[20]; int n=0; uint32_t t0=lv_tick_get(); bool home=false; for(int i=0;i<150;i++){ run(40); snprintf(b,20,"sp%03d",n++); shot0(b); if(!home&&mm_scr==lv_screen_active()&&mm_n>1){ home=true; printf("Home at %u ms\n",(unsigned)(lv_tick_get()-t0)); } } return 0; }
