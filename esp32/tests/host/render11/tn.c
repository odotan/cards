#include "pvh.c"
#include "tn.inc"
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true; addr_pick=0x2f;
 screen_home(); run(3000); tapm("Addresses"); list("start");
 /* others rolling and settling against it, long and with shoves, never go in */
 for(int r=0;r<40;r++){ for(int i=0;i<mm_n;i++) if(!mm[i].home){ mm[i].vx=lv_rand(0,3000)-1500; mm[i].vy=-(float)lv_rand(0,2500);} mm_still=0; mm_clock(); if(!mm_timer) mm_timer=lv_timer_create(mm_play,16,NULL); run(700);} list("28 s of shoving");
 int t=at("Other coins"); grab(t); moveto(180,150,10); ft_down=false; run(1500); list("Other coins itself dragged");
 int k=at("XRP"); grab(k); moveto(mm[k].x,120,8); ft_down=false; run(2000); list("XRP dragged elsewhere");
 gif=0; st(8); t=at("Other coins"); k=at("DOGE"); grab(k); moveto(mm[k].x,130,8); t=at("Other coins"); moveto(mm[t].x,mm[t].y,12); st(4); ft_down=false; st(28); list("DOGE let go over it"); 
 k=at("XRP"); gif=-1-0*gif; int g0=0; for(int i=0;;i++){char n[99]; snprintf(n,99,"shots/anim-tg-%03d.ppm",i); (void)n; if(i>200) break;} grab(k); moveto(60,130,6); ft_down=false; run(1500); gif=60; st(6); t=at("Other coins"); k=at("SOL"); grab(k); moveto(180,110,8); t=at("Other coins"); moveto(LV_CLAMP(90,mm[t].x,270),110,6); t=at("Other coins"); st(8); for(int i=0;i<4;i++){ t=at("Other coins"); float dx=mm[t].x-ft_x, dy=mm[t].y-ft_y, d=sqrtf(dx*dx+dy*dy); ft_x+=dx/d*14; ft_y+=dy/d*14; run(16); fr(); } ft_down=false; for(int i=0;i<60;i++){ run(16); if(i&1) fr(); } int g=gif; gif=-1; list("SOL thrown at it"); printf("gif frames %d\n",g);
 run(1500); shot0("tn1"); if((k=at("ETH"))>=0){ grab(k); moveto(180,140,8); st(4); for(int i=0;i<4;i++){ ft_x+= mm[at("Other coins")].x>180?-14:14; run(16);} ft_down=false; run(2500); list("ETH thrown the other way"); } k=at("BTC"); grab(k); moveto(mm[k].x-10,mm[k].y-10,3); ft_down=false; run(1500);
 for(const char*const*q=(const char*const[]){"ETH","XRP","SOL","BTC",NULL};*q;q++){ k=at(*q); if(k<0) continue; grab(k); moveto(180,130,8); t=at("Other coins"); moveto(mm[t].x,mm[t].y,10); ft_down=false; run(2500);} list("all of them: the last stays");
 tapm("Other coins"); list("Other coins"); ft_x=150; ft_y=338; ft_down=true; run(60); ft_down=false; run(2500); list("back"); 
 k=0; ft_x=mm[k].x; ft_y=mm[k].y; ft_down=true; run(60); ft_down=false; run(2500); shot0("tn2"); printf("tap opens %s\n", APP_COINS[addr_coin].id);
 addr_pick=0xffff; screen_home(); run(3000); tapm("Addresses"); shot0("tn3"); list("16"); tapm("Other coins"); shot0("tn4"); return 0; }
