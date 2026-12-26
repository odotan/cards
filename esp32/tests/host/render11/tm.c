#include "pvh.c"
#include <time.h>
static double now(void){ struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t); return t.tv_sec*1e3+t.tv_nsec/1e6; }
#define T(n,x) { double a=now(); for(int q=0;q<20;q++){ x; } printf("%-22s %.3f ms\n",n,(now()-a)/20); }
int main(void){ start(); screen_settings(NULL); run(4000); float x,y; (void)x;(void)y;
 T("map_lay settings", map_lay(mm_items,mm_n,mm_title,mm_foot,false)); printf("steps %d every %d\n",lay.fall.steps,lay.fall.n);
 T("snapshot", screen_picture(lv_screen_active()));
 screen_display(NULL); run(4000); T("map_lay display", map_lay(mm_items,mm_n,mm_title,mm_foot,false));
 load_seed("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about",""); addr_pick=0xffff; screen_addresses(NULL); run(4000); T("map_lay 16 coins", map_lay(mm_items,mm_n,mm_title,mm_foot,false));
 screen_new(NULL); run(4000); T("map_lay count", map_lay(mm_items,mm_n,mm_title,mm_foot,false));
 screen_home(); run(4000); T("map_lay home", map_lay(mm_items,mm_n,mm_title,mm_foot,true));
 screen_settings(NULL); run(4000); T("full redraw", { lv_obj_invalidate(lv_screen_active()); lv_refr_now(NULL); });
 came=came_arc(); film_open(&came); fm.s=.4f; film_pose(); T("film frame back", { lv_obj_invalidate(fm.scr); lv_refr_now(NULL); });
 fm.back=false; fm.c.x=330;fm.c.y=230;fm.c.r=80; fm.s=.3f; film_pose(); T("film frame in", { lv_obj_invalidate(fm.scr); lv_refr_now(NULL); }); return 0; }
