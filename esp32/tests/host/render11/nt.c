#include "pvh.c"
static void drag(int x0,int y0,int x1,int y1,int ms,bool up){ ft_x=x0;ft_y=y0;ft_down=true;run(30); for(int i=1;i<=ms/20;i++){ft_x=x0+(x1-x0)*i*20/ms;ft_y=y0+(y1-y0)*i*20/ms;run(20);} if(up){ft_down=false;run(20);} }
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); 
 static pay_summary p; memset(&p,0,sizeof p); p.coin=&COINS[COIN_BTC]; p.n_sends=1; strcpy(p.sends[0].address,"bc1qxy2kgdygjrsqtzq2n0yrf2493p83kkfjhx0wlh"); p.sends[0].amount=1250000; p.fee=2100; p.change=340000;
 for(int k=0;k<4;k++){ p.warn_big_fee=k==0; p.warn_all_change=k==1; p.warn_unknown_output=k==2; heard_locked=k!=3; screen_check(&p); run(600);
  lv_obj_t*s=lv_screen_active(); for(uint32_t i=0;i<lv_obj_get_child_count(s);i++) if(lv_obj_get_scroll_bottom(lv_obj_get_child(s,i))>20) lv_obj_scroll_to_y(lv_obj_get_child(s,i),2000,LV_ANIM_OFF); run(200); char n[20]; snprintf(n,20,"nt%d",k); shot0(n);} }
