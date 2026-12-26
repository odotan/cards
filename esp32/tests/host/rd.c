#include "pvh.c"
/* The pages to read under Security: every page still, one half turned, a turn by swipe, by tap, and back. shots rd-* */
static int bad; static void ok(const char*n,bool y){ if(!y)bad++; printf("%s %s\n",y?"ok ":"BAD",n); }
static void drag(int x0,int x1,int y,bool up){ ft_x=x0;ft_y=y;ft_down=true;run(30); for(int i=1;i<=10;i++){ft_x=x0+(x1-x0)*i/10;run(16);} if(up){ft_down=false;run(500);} }
int main(void){ char n[30]; start(); screen_home(); run(2500); screen_settings(NULL); run(2500); tapm("Security"); run(3500); shot0("rd-security"); 
 for(int k=0;k<2;k++){ const char*w=k?"wh":"ph"; tapm(k?"Why it is safe":"Phrase or seed?"); run(2500); ok("the page is up",rg.s==lv_screen_active()&&rg.n>=5); printf("%d pages\n",rg.n);
  for(int i=0;i<rg.n;i++){ ok("at its page",rg.i==i); run(700); snprintf(n,30,"rd-%s%d",w,i); shot0(n); if(i==1){ drag(250,150,180,false); snprintf(n,30,"rd-%st",w); shot0(n); ft_x=250; run(60); ft_down=false; run(500); ok("let go back where it was: stays",rg.i==1&&rg.dx==0&&!rg.side); }
    if(i<rg.n-1){ if(i&1){ ft_x=335;ft_y=170;ft_down=true;run(60);ft_down=false;run(500);} else drag(280,120,170,true); } }
  drag(280,80,170,true); ok("no page after the last",rg.i==rg.n-1&&!rg.side); drag(80,280,170,true); ok("back one",rg.i==rg.n-2);
  drag(280,120,170,false); ft_down=false; run(60); ft_x=180;ft_y=340;ft_down=true;run(60);ft_down=false;run(2500); ok("Back in the middle of a turn",lv_screen_active()!=rg.s); }
 printf("%d BAD\n",bad); return bad; }
