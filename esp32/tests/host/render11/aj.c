#include "pvh.c"
#include <time.h>
static double cpu(void){ struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t); return t.tv_sec*1e3+t.tv_nsec/1e6; }
static int FT=16;
static void step(int ms){ for(int i=0;i<ms;i++) { lv_tick_inc(1); fake_us+=1000; } lv_timer_handler(); }
/* per 250 ms: total px moved, and how many times a marble turned back on itself */
static void watch(const char*n,int ms){ static int px[MM_MAX],py[MM_MAX],vx[MM_MAX],vy[MM_MAX]; int N=mm_n; memset(vx,0,sizeof vx); memset(vy,0,sizeof vy);
 for(int i=0;i<N;i++){px[i]=lv_obj_get_x(mm[i].b);py[i]=lv_obj_get_y(mm[i].b);} printf("%-16s %2dms:",n,FT); int mv=0,rv=0,at=0; double t0=cpu(); int fr=0;
 for(int t=0;t<ms;t+=FT){ step(FT); fr++; if(!mm_n) break; for(int i=0;i<N;i++){ if(mm[i].home) continue; int x=lv_obj_get_x(mm[i].b),y=lv_obj_get_y(mm[i].b),dx=x-px[i],dy=y-py[i]; px[i]=x;py[i]=y; mv+=abs(dx)+abs(dy); if(dx*vx[i]+dy*vy[i]<0) rv++; if(dx||dy){vx[i]=dx;vy[i]=dy;} }
  if(t/250!=at){ printf(" %d/%d",mv,rv); mv=rv=0; at=t/250; } } printf("  | %.2f ms cpu/frame\n",(cpu()-t0)/fr); }
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true;
 for(int f=0;f<3;f++){ FT=(int[]){16,33,50}[f]; memset(mm_seen,0,sizeof mm_seen); screen_addresses(NULL); watch("fall",3500); 
  addr_coin=0; addr_index=0; card_show(LV_SCR_LOAD_ANIM_NONE); for(int i=0;i<60;i++) step(16); screen_addresses(NULL); watch("back",3500);
  memset(mm_seen,0,sizeof mm_seen); screen_settings(NULL); watch("settings fall",3500); screen_display(NULL); for(int i=0;i<60;i++) step(16); screen_settings(NULL); watch("settings back",3500);
  screen_addresses(NULL); for(int i=0;i<200;i++) step(16); ft_x=mm[8].x; ft_y=mm[8].y; ft_down=true; for(int i=0;i<6;i++) step(FT); for(int i=0;i<20;i++){ft_y-=5; step(16);} watch("addr drag held",700); ft_down=false; watch("addr dropped",3500); }
 return 0; }
