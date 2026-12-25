#include "pvh.c"
static void drag(int x0,int y0,int x1,int y1,int ms,bool up){ ft_x=x0;ft_y=y0;ft_down=true;run(30); for(int i=1;i<=ms/20;i++){ft_x=x0+(x1-x0)*i*20/ms;ft_y=y0+(y1-y0)*i*20/ms;run(20);} if(up){ft_down=false;run(20);} }
static void say(const char*n){ printf("%-22s coin %d #%d  dx %.2f dy %.2f  timer %s\n",n,addr_coin,addr_index+1,cr_dx,cr_dy,cr_timer?"yes":"no"); }
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true;
 screen_home(); run(3000); tapm("Addresses"); tapm("BTC"); run(800); shot0("pc0"); drag(230,150,125,152,300,false); shot0("pc1"); drag(125,152,230,150,300,true); run(1200); drag(180,220,180,105,300,false); shot0("pc2"); }
