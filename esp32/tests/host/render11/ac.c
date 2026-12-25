#include "pvh.c"
static void list(const char*t){ printf("%-22s",t); for(int i=0;i<mm_n;i++) printf(" %s",mm_items[i].label); printf("\n"); }
static void tp(int x,int y){ ft_x=x; ft_y=y; ft_down=true; run(60); ft_down=false; run(1500); }
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true;
 screen_home(); run(3000); tapm("Addresses"); list("start"); shot0("ac0"); tapm("Add coins"); list("add coins");
 tp(mm[1].x,mm[1].y); tp(mm[4].x,mm[4].y); tp(mm[5].x,mm[5].y); tp(mm[5].x,mm[5].y); shot0("ac1"); tp(150,338); run(2500); list("Back, none added");
 tapm("Add coins"); tp(mm[1].x,mm[1].y); tp(mm[4].x,mm[4].y); tp(212,338); run(2500); list("Add, two more"); shot0("ac2");
 addr_pick=0; settings_read(); printf("after a restart: %x\n",addr_pick);
 for(int k=0;k<9;k++){ bool has=false; for(int i=0;i<mm_n;i++) has|=!strcmp(mm_items[i].label,"Add coins"); if(!has) break; tapm("Add coins"); for(int i=0;i<mm_n-1&&i<5;i++) tp(mm[i].x,mm[i].y); tp(212,338); run(2500);} list("all"); shot0("ac3"); return 0; }
