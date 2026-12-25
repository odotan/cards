#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct { int x1,y1,x2,y2; } lv_area_t;
#define LV_MIN(a,b) ((a)<(b)?(a):(b))
#define LV_MAX(a,b) ((a)>(b)?(a):(b))
#define IRAM_ATTR
#define LCD_W 360
#define LCD_H 360
#define portMAX_DELAY 0
#define xSemaphoreTake(a,b)
static int lv_area_get_width(const lv_area_t*a){return a->x2-a->x1+1;} static int lv_area_get_height(const lv_area_t*a){return a->y2-a->y1+1;}
static uint16_t framebuf[360*360], *frame=framebuf, sb[2][360*60], *strip[2]={sb[0],sb[1]}, panel[360*360]; static int strip_free[2], strip_lines=40, angle_deg, strip_k; static int32_t rot_c, rot_s; static long sent;
static void send_rect(int x1,int y1,int x2,int y2,const uint16_t*p){ if((x1&1)||!(x2&1)||(y1&1)||!(y2&1)||x1<0||x2>359||y1<0||y2>359){printf("bad rect %d %d %d %d\n",x1,y1,x2,y2);exit(1);} for(int y=y1;y<=y2;y++)for(int x=x1;x<=x2;x++){uint16_t v=*p++;panel[y*360+x]=(uint16_t)(v<<8|v>>8);} sent+=(x2-x1+1)*(y2-y1+1);}
static uint16_t *next_strip(void){return strip[strip_k];} static void send_strip(int a,int b,int c,int d){send_rect(a,b,c,d,strip[strip_k]);strip_k^=1;}
#include "/tmp/rt.inc"
static uint16_t want(int px,int py){ int dy=py-180; int64_t fx=((int64_t)-180*rot_c+(int64_t)dy*rot_s)+(180<<16)+(1<<15)+(int64_t)px*rot_c, fy=((int64_t)180*rot_s+(int64_t)dy*rot_c)+(180<<16)+(1<<15)-(int64_t)px*rot_s; int sx=in_box(fx>>16,0,359),sy=in_box(fy>>16,0,359); return frame[sy*360+sx]; }
int main(void){ for(int i=0;i<360*360;i++)frame[i]=rand();
 int as[3]={90,180,270}; for(int k=0;k<3;k++){angle_deg=as[k]; memset(panel,0,sizeof panel); static uint16_t px[360*60];
  for(int rep=0;rep<400;rep++){ lv_area_t f; if(rep<6)f=(lv_area_t){0,rep*60,359,rep*60+59}; else {int w=(rand()%180+1)*2,h=(rand()%30+1)*2; f.x1=(rand()%((360-w)/2+1))*2;f.y1=(rand()%((360-h)/2+1))*2;f.x2=f.x1+w-1;f.y2=f.y1+h-1; for(int y=f.y1;y<=f.y2;y++)for(int x=f.x1;x<=f.x2;x++)frame[y*360+x]=rand();}
   uint16_t*o=px; for(int y=f.y1;y<=f.y2;y++)for(int x=f.x1;x<=f.x2;x++)*o++=frame[y*360+x]; send_quarter(&f,px); }
  int bad=0; for(int y=0;y<360;y++)for(int x=0;x<360;x++){ uint16_t w=as[k]==90?frame[(359-x)*360+y]:as[k]==180?frame[(359-y)*360+359-x]:frame[x*360+359-y]; bad+=w!=panel[y*360+x]; } printf("%d: %d wrong\n",as[k],bad); }
 for(int d=5;d<360;d+=5){ if(d%90==0)continue; float r=d*3.14159265f/180; rot_c=lrintf(cosf(r)*65536);rot_s=lrintf(sinf(r)*65536); lv_area_t all={0,0,359,359}; send_turned(&all); int bad=0;
  for(int rep=0;rep<12;rep++){ lv_area_t f; int w=(rand()%60+1)*2,h=(rand()%60+1)*2; f.x1=(rand()%((360-w)/2+1))*2;f.y1=(rand()%((360-h)/2+1))*2;f.x2=f.x1+w-1;f.y2=f.y1+h-1; for(int y=f.y1;y<=f.y2;y++)for(int x=f.x1;x<=f.x2;x++)frame[y*360+x]=rand(); send_turned(&f);} 
  for(int y=0;y<360;y++)for(int x=0;x<360;x++)if((x-179.5)*(x-179.5)+(y-179.5)*(y-179.5)<=180.5*180.5)bad+=want(x,y)!=panel[y*360+x]; if(bad)printf("angle %d: %d wrong\n",d,bad); } printf("angles done\n"); }
