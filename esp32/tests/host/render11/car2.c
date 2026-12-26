#include "pvh.c"
static void drg(int x0,int y0,int x1,int y1,int ms,bool up){ ft_x=x0;ft_y=y0;ft_down=true;run(30); int n=ms/10; for(int i=1;i<=n;i++){ft_x=x0+(x1-x0)*i/n;ft_y=y0+(y1-y0)*i/n;run(10);} if(up){ft_down=false;run(60);} }
static int rgot; static void lg(void*c,int i,char*b,size_t n,const lv_image_dsc_t**p){*p=COIN_LOGO[i%5]?COIN_LOGO[i%5]:NULL;} static void tt(void*c,int i,bool d){rgot=i*10+d;}
int main(int c,char**v){ start(); char w[40];
 tw_start(12); run(2500); shot0("k-type0"); tw_letter('c'-'a'); tw_letter('a'-'a'); run(500); shot0("k-type"); drg(150,TT_Y,150,TT_Y-90,60,true); run(1500); shot0("k-type2"); carousel_line(tw_troll,w,40); printf("%s\n",w);
 tw_open_list(NULL); run(2500); shot0("k-list"); drg(180,164,180,120,100,true); run(1500); shot0("k-list2"); drg(180,164,150,166,60,false); shot0("k-list3"); drg(150,164,60,166,60,true); run(1500); shot0("k-list4"); carousel_line(tw_roller,w,40); printf("%s\n",w);
 display_set_angle(90); screen_angle(NULL); run(2000); drg(180,180,125,180,100,true); run(500); shot0("k-rot"); printf("%d\n",user_angle()); drg(180,180,235,180,100,true); run(500); drg(180,180,235,180,100,true); run(500); printf("%d\n",user_angle());
 drg(180,20,300,90,200,true); printf("rim %d\n",user_angle()); shot0("k-rim"); display_set_angle(90);
 lv_obj_t*s=new_screen(); carousel_make(s,180,100,&(carousel){.n=5,.loop=true,.item=lg,.turned=tt,.ink=LIGHT},0); show(s); run(1500); shot0("k-logos"); drg(180,100,160,100,60,false); shot0("k-logos2"); ft_down=false; run(200); printf("%d\n",rgot); return 0; }
