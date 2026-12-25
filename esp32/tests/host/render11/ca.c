#include "pvh.c"
static void drag(int x0,int y0,int x1,int y1,int ms,bool up){ ft_x=x0;ft_y=y0;ft_down=true;run(30); for(int i=1;i<=ms/20;i++){ft_x=x0+(x1-x0)*i*20/ms;ft_y=y0+(y1-y0)*i*20/ms;run(20);} if(up){ft_down=false;run(20);} }
static void say(const char*n){ printf("%-22s coin %d #%d  dx %.2f dy %.2f  timer %s\n",n,addr_coin,addr_index+1,cr_dx,cr_dy,cr_timer?"yes":"no"); }
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true;
 screen_home(); run(3000); tapm("Addresses"); tapm("BTC"); run(800); say("open"); shot0("ca0");
 drag(180,150,140,152,200,false); shot0("ca1"); drag(140,152,90,150,200,true); run(80); shot0("ca2"); run(1200); say("swiped left"); shot0("ca3");
 drag(180,150,200,152,200,false); run(20); drag(200,152,260,150,150,true); run(1200); say("swiped right"); 
 drag(180,150,260,150,200,true); run(1200); say("right at #1, stays");
 drag(180,200,180,150,200,false); shot0("ca4"); drag(180,150,180,110,150,false); shot0("ca5"); ft_down=false; run(1200); say("swiped up"); shot0("ca6");
 drag(180,120,180,220,200,true); run(1200); say("swiped down");
 drag(180,120,180,220,200,true); run(1200); say("swiped down again"); shot0("ca7");
 ft_x=330;ft_y=150;ft_down=true;run(60);ft_down=false;run(1200); say("tap at the right"); shot0("ca8");
 ft_x=180;ft_y=40;ft_down=true;run(60);ft_down=false;run(1200); say("tap at the top");
 ft_x=mm[0].x;ft_y=mm[0].y;ft_down=true;run(60);ft_down=false;run(1500); shot0("ca9"); 
 ft_x=180;ft_y=336;ft_down=true;run(60);ft_down=false;run(1500); say("Back from the question"); shot0("ca10"); printf("eye at %.0f %.0f\n",mm[0].x,mm[0].y);
 ft_x=180;ft_y=336;ft_down=true;run(60);ft_down=false;run(250); shot0("ca11"); run(2000); shot0("ca12"); printf("screen gone: %s\n",cr_scr?"no":"yes"); }
