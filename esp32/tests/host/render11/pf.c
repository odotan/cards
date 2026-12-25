#include "pvh.c"
#include <time.h>
static long px_n, bb_n, fr_n, fl_n; static lv_area_t bb; static int bbh;
static void cflush(lv_display_t *d, const lv_area_t *a, uint8_t *p) { if(!bbh){bb=*a;bbh=1;} else {bb.x1=LV_MIN(bb.x1,a->x1);bb.y1=LV_MIN(bb.y1,a->y1);bb.x2=LV_MAX(bb.x2,a->x2);bb.y2=LV_MAX(bb.y2,a->y2);}
 px_n+=lv_area_get_size(a); fl_n++; if(lv_display_flush_is_last(d)){ fr_n++; bb_n+=lv_area_get_size(&bb); bbh=0; } lv_display_flush_ready(d); }
static double cpu(void){ struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t); return t.tv_sec*1e3+t.tv_nsec/1e6; }
static void meas(const char*n,int ms){ px_n=bb_n=fr_n=fl_n=0; double t=cpu(); for(int i=0;i<ms;i++){ lv_tick_inc(1); fake_us+=1000; lv_timer_handler(); } t=cpu()-t; if(fr_n) printf("%-22s %3ld frames, changed %3ld%%, box round it %3ld%% of the screen, %.2f ms host CPU a frame, %.1f sends\n",n,fr_n,px_n*100/fr_n/129600,bb_n*100/fr_n/129600,t/fr_n,(double)fl_n/fr_n); }
int main(void){ start(); lv_display_t*d=lv_display_get_default(); static uint8_t b[360*60*2]; lv_display_set_buffers(d,b,NULL,sizeof b,LV_DISPLAY_RENDER_MODE_PARTIAL); lv_display_set_flush_cb(d,cflush);
 flat=getenv("FLAT")!=NULL; screen_home(); meas("home, full redraw+drop",1500); screen_settings(NULL); run(1500); 
 ft_x=mm[0].x; ft_y=mm[0].y; ft_down=true; run(60); for(int i=0;i<20;i++){ ft_y-=5; run(16);} ft_down=false; meas("settings, one dropped",700);
 screen_settings(NULL); meas("settings opening",1200);
 screen_game(NULL); meas("game, 12 falling",1500); run(3000); ft_x=100; ft_y=300; ft_down=true; run(30); px_n=0; for(int k=0;k<40;k++){ ft_x=100+k*4; run(10);} meas("game, finger resting",300); ft_down=false; screen_sing(NULL); meas("sing",3000); return 0; }
