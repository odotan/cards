#include <sys/stat.h>
/* physics: throws and drops, heights over time, by the clock */
static void step16(void){ lv_tick_inc(16); fake_us+=16000; lv_timer_handler(); }
static int alive(void){ return mm_timer!=NULL; }
static void only(int k){ for(int i=0;i<mm_n;i++) if(i!=k&&!mm[i].home){ mm[i].t0=1<<29; mm[i].x=-900-200*i; mm[i].y=-900; lv_obj_add_flag(mm[i].b,LV_OBJ_FLAG_HIDDEN);} }
int main(int c,char**v){ start();
 for(int G=1;G<=5;G+=2){ set_fall=(int[]){0,160,100,50,30,10}[G]; set_elastic=5; screen_settings(NULL); run(4000); int k=0; only(k); mm_ball*b=&mm[k]; b->r=40;
  b->x=180;b->y=250;b->vx=0;b->vy=-900;b->thrown=b->may_out=true;b->glide=.6f;b->in=true; mm_frame=1000; mm_still=0;mm_clock(); if(!mm_timer) mm_timer=lv_timer_create(mm_play,16,NULL);
  printf("throw G%d:",G); for(int i=0;i<40;i++){ step16(); printf(" %.0f",b->y);} printf("\n"); }
 /* bounce heights: a drop on the middle of the arc */
 for(int E=0;E<=10;E+=E==9?1:E==5?4:5){ set_fall=100; set_elastic=E; screen_settings(NULL); run(4000); only(0); mm_ball*b=&mm[0]; b->r=40; float fl=DOME_TOP-4-b->r;
  b->x=180;b->y=fl-150;b->vx=b->vy=0;b->thrown=b->may_out=false;b->in=true; mm_frame=1000; mm_still=0; mm_clock(); mm_e0=NAN; if(!mm_timer) mm_timer=lv_timer_create(mm_play,16,NULL);
  printf("E%.1f bounce/drop:",E/10.f); float top=1e9,pv=0; int nb=0; int t=0; float py=b->y; bool up=false;
  for(;t<(E==10?12000:1500)&&alive();t++){ step16(); if(b->vy<0){up=true; if(b->y<top)top=b->y;} else if(up){ if(nb<5||nb%60==0) printf(" %.2f",(fl-top)/150); nb++; up=false; top=1e9; } }
  printf("  | %d bounces, %s after %.1f s at x %.1f y %.1f (floor %.0f)\n",nb,alive()?"still going":"rest",t*.016,b->x,b->y,fl); }
 /* whole screens: how long till rest at each setting, and never stopped in the air */
 for(int G=1;G<=5;G++) for(int E=0;E<=9;E+=3){ set_fall=(int[]){0,160,100,50,30,10}[G]; set_elastic=E; screen_addresses(NULL); run(5000); for(int i=0;i<mm_n;i++) if(!mm[i].home){ mm[i].y-=60+i*3; mm[i].in=true; } mm_let_fall(); mm_still=0; mm_clock(); if(!mm_timer) mm_timer=lv_timer_create(mm_play,16,NULL);
  int t=0; while(alive()&&t<1500){step16();t++;} float mx=0; float x0[MM_MAX],y0[MM_MAX]; int air=0; for(int i=0;i<mm_n;i++) if(!mm[i].home&&!mm[i].lay) air++; for(int i=0;i<mm_n;i++){x0[i]=mm[i].x;y0[i]=mm[i].y;} mm_brake=true; mm_let_fall(); for(int j=0;j<30;j++)step16(); for(int i=0;i<mm_n;i++) mx=fmaxf(mx,hypotf(mm[i].x-x0[i],mm[i].y-y0[i])); printf("G%d E.%d rest %.1f s, in the air %d, moves after %.1f px\n",G,E,t*.016,air,mx); }
 /* hard throws out of every side come back */
 int lost=0; float far=0; for(int G=1;G<=5;G++) for(int a=0;a<360;a+=15){ set_fall=(int[]){0,160,100,50,30,10}[G]; set_elastic=5; screen_settings(NULL); run(3000); mm_ball*b=&mm[0]; b->vx=3000*cosf(a*.01745f); b->vy=3000*sinf(a*.01745f); b->thrown=b->may_out=true; b->glide=.7f; mm_still=0; mm_clock(); if(!mm_timer) mm_timer=lv_timer_create(mm_play,16,NULL);
  int t=0; while(alive()&&t<1500){step16();t++; far=fmaxf(far,hypotf(b->x-180,b->y-180));} if(alive()||hypotf(b->x-180,b->y-180)>180-b->r+3) {lost++; printf("lost G%d a%d t%.1f %.0f %.0f v %.0f %.0f lay%d\n",G,a,t*.016,b->x,b->y,b->vx,b->vy,b->lay);} }
 printf("throws not back: %d, farthest %.0f px\n",lost,far);
 return 0; }
