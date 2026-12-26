#define main render_main
#include "render12.c"
#undef main
static void run(int ms) { for (int t = 0; t < ms; t += 10) { lv_tick_inc(10); fake_us += 10000; lv_timer_handler(); } }
static void tapm(const char *l) { for (int i=0;i<mm_n;i++) if(!strncmp(mm_items[i].label,l,strlen(l))) { float x=mm[i].x, y=mm[i].rim?mm[i].y:mm[i].y-mm[i].r*.4f; const float d=hypotf(x-180,y-180); if(d>150){ x=180+(x-180)*150/d; y=180+(y-180)*150/d; } ft_x=x; ft_y=y; ft_down=true; run(60); ft_down=false; run(3700); return;} printf("no %s\n",l); }
static void shot0(const char *n) { char b[80]; snprintf(b,sizeof b,"anim-%s",n); shot(b); }
static void start(void){ lv_init(); static lv_color_t buf[360*360]; lv_display_t *d=lv_display_create(360,360); lv_display_set_flush_cb(d,flush); lv_display_set_buffers(d,buf,NULL,sizeof buf,LV_DISPLAY_RENDER_MODE_PARTIAL);
 lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read); ui_start(); run(6000); screen_home(); run(3000); }
#include "sv.inc"
