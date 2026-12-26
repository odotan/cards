#include "pvh.c"
static void drag(int x0,int y0,int x1,int y1,int ms,bool up){ ft_x=x0;ft_y=y0;ft_down=true;run(30); for(int i=1;i<=ms/20;i++){ft_x=x0+(x1-x0)*i*20/ms;ft_y=y0+(y1-y0)*i*20/ms;run(20);} if(up){ft_down=false;run(20);} }
static int bad; static void say(const char*n,int want){ bool ok=addr_index+1==want&&ap_y==0; if(!ok)bad++; printf("%s %-26s coin %d #%d y %d timer %s\n",ok?"ok ":"BAD",n,addr_coin,addr_index+1,ap_y,ap_scr?"yes":"no"); }
static void tapat(int x,int y,int after){ ft_x=x;ft_y=y;ft_down=true;run(60);ft_down=false;run(after); }
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true;
 screen_home(); run(3000); tapm("Addresses"); run(1500); shot0("ca12"); tapm("BTC"); run(1200); say("open",1); shot0("ca0");
 drag(180,250,180,200,200,false); shot0("ca1"); drag(180,200,180,120,200,true); run(80); shot0("ca2"); run(1200); say("swiped up",2); shot0("ca3");
 drag(180,250,180,235,60,false); drag(180,235,180,190,60,true); run(1200); say("a quick flick up",3);
 drag(180,120,180,220,200,true); run(1200); say("swiped down",2); drag(180,120,180,220,200,true); run(1200); say("again",1); drag(180,120,180,220,200,true); run(1200); say("at #1, stays",1);
 drag(120,150,240,155,200,true); run(1200); say("sideways does nothing",1);
 tapat(180,180+STY_ADR_DOWN_Y,1200); say("tap on the arrow",2); tapat(180,180+STY_ADR_UP_Y,1200); say("tap on the arrow up",1);
 tapat(180,130,600); say("tap on the code: nothing",1); shot0("ca4"); drag(180,250,180,150,200,true); run(1200); say("up",2);
 tapat(mm[0].x,mm[0].y,1500); shot0("ca9"); tapat(180,336,1500); say("back from the question",2); shot0("ca10");
 tapat(180,336,2500); printf("screen gone: %s, %d bad\n",ap_scr?"no":"yes",bad); return bad; }
