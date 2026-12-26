#include "display.c"
static int64_t us; int64_t esp_timer_get_time(void){ return us+=100; }
static uint16_t model[360*360];                       /* what the glass should show, as LVGL draws it */
static uint16_t pat; static int which;
static uint16_t f_(int x,int y){ return which==0 ? (uint16_t)(x*131+y*7919+pat) : (uint16_t)((x/7)^(y/5))*257+pat; }
static void pt(uint16_t *px,int st,int x1,int y1,int x2,int y2){ for(int y=y1;y<=y2;y++) for(int x=x1;x<=x2;x++) px[(y-y1)*st+x-x1]=f_(x,y); if(rand()%9==0) usleep(rand()%200); }
static void mall(void){ for(int y=0;y<360;y++) for(int x=0;x<360;x++) model[y*360+x]=f_(x,y); }
static int bad(const char *w,int a){ sent_all(); drain(); int n=0; float r=a*3.14159265f/180; int c=(int)lrintf(cosf(r)*65536), s=(int)lrintf(sinf(r)*65536);
 for(int Y=0;Y<360;Y++) for(int X=0;X<360;X++){ uint16_t v=gram[Y*360+X]; v=v<<8|v>>8; int fx,fy; if(a%90==0){ if(a==0){fx=X;fy=Y;} else if(a==90){ fx=Y; fy=359-X; } else if(a==180){fx=359-X;fy=359-Y;} else {fx=359-Y;fy=X;} } else { int dx=X-180,dy=Y-180; fx=((dx*c+dy*s)>>16)+180; fy=((-dx*s+dy*c)>>16)+180; if(hypot(dx,dy)>176||(dx*dx+dy*dy)<0) continue; 
    int ok=0; for(int i=-1;i<=1;i++) for(int j=-1;j<=1;j++) { int p=fx+i,q=fy+j; if(p>=0&&p<360&&q>=0&&q<360&&model[q*360+p]==v) ok=1; } if(!ok) n++; continue; }
   if(model[fy*360+fx]!=v) n++; }
 if(n) printf("BAD %s angle %d: %d pixels\n",w,a,n); return n; }
static void boxc(lv_event_t *e){}
int main(int argc,char**argv){ srand(argc>1?atoi(argv[1]):1); slow=argc>2?atoi(argv[2]):0; lv_init(); lv_display_t *d=display_start(1); static const int A[]={90,0,270,180,45,90,200,270,0,90}; int tot=0;
 lv_obj_t *scr=lv_screen_active(); lv_obj_remove_flag(scr,LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_style_bg_color(scr,lv_color_hex(0x204060),0); lv_obj_t *o[4]; for(int i=0;i<4;i++){ o[i]=lv_obj_create(scr); lv_obj_remove_style_all(o[i]); lv_obj_set_style_bg_opa(o[i],255,0); lv_obj_set_style_bg_color(o[i],lv_color_hex(0x3050c0*(i+3)),0); lv_obj_set_size(o[i],40+i*33,50+i*21); }
 for(int k=0;k<10;k++){ display_set_angle(A[k]); 
  for(int i=0;i<12;i++){ pat=rand(); which=rand()&1; display_paint(pt); mall(); if(i%4==3) tot+=bad("paint",A[k]); }
  lv_obj_invalidate(scr);
  for(int i=0;i<60;i++){ for(int j=0;j<4;j++) if(rand()%3) lv_obj_set_pos(o[j],rand()%420-60,rand()%420-60); lv_tick_inc(20); lv_refr_now(d);
   if(i%6==5||A[k]%90){ /* the truth: LVGL draws the same screen into a plain picture */ lv_draw_buf_t b; lv_draw_buf_init(&b,360,360,LV_COLOR_FORMAT_RGB565,720,model,sizeof model); lv_snapshot_take_to_draw_buf(scr,LV_COLOR_FORMAT_RGB565,&b); tot+=bad("lvgl",A[k]); }
  }
  if(k==3) display_panel_init(2);
 }
 printf("seed %s: %d wrong pixels, frames %u, %zu KB in %d sends\n",argc>1?argv[1]:"1",tot,(unsigned)frames,sent_b/1024,sent_n); return tot!=0; }
