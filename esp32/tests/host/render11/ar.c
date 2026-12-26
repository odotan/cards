#include "pvh.c"
static int bad; static void ok(const char *n, bool c){ if(!c) bad++; printf("%s %s\n", c?"ok ":"BAD", n); }
static void swipe(int x,int y0,int y1){ ft_x=x; ft_y=y0; ft_down=true; run(60); for(int i=1;i<=6;i++){ ft_y=y0+(y1-y0)*i/6; run(17);} ft_down=false; run(60);} 
static lv_obj_t *was;
int main(void){ start(); screen_home(); run(2500);
 screen_settings(NULL); run(3000); shot0("ar-set"); was=lv_screen_active(); swipe(180,338,250); run(1500); ok("marbles: up from the arc goes back", lv_screen_active()!=was); shot0("ar-home");
 screen_settings(NULL); run(3000); tapm("Display"); run(2500); shot0("ar-disp"); tapm("Brightness"); run(2500); shot0("ar-bri"); was=lv_screen_active(); swipe(180,338,250); run(1800); ok("a page of its own: up goes back", lv_screen_active()!=was); shot0("ar-disp2");
 screen_settings(NULL); run(2500); tapm("Extras"); run(2500); shot0("ar-ex"); tapm("About"); run(2500); shot0("ar-about"); was=lv_screen_active(); swipe(180,335,240); run(1800); ok("About: up goes back", lv_screen_active()!=was);
 addr_coin=0; screen_address(NULL); run(1500); shot0("ar-addr"); 
 printf("%d bad\n",bad); return 0; }
