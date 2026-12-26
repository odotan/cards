#include "pvh.c"
static int bad; static void ok(const char *n, bool c){ if(!c) bad++; printf("%s %s\n", c?"ok ":"BAD", n); }
static void tapat(int x,int y){ ft_x=x; ft_y=y; ft_down=true; run(60); ft_down=false; run(60); run(900);} 
static mm_ball *the_dome_ball(void){ for(int i=0;i<mm_n;i++) if(!strcmp(mm_items[i].label,"Dome")) return &mm[i]; return NULL; }
int main(void){ start(); screen_home(); run(2500); shot0("dm-home"); screen_settings(NULL); run(3000); shot0("dm-set"); tapm("Display"); run(2500); shot0("dm-d2"); mm_ball *b=the_dome_ball(); ok("Dome is there", b!=NULL); if(!b) return 1;
 for (int k=0;k<4;k++){ char n[20]; b=the_dome_ball(); tapat((int)(b->x+(k-1.5f)*STY_PICK_STEP),(int)(b->y+b->r*STY_PICK_Y)); ok("tap picks", set_dome==k && dome_k==k); snprintf(n,20,"dm-p%d",k); shot0(n);} 
 for(int i=0;i<mm_n;i++) if(!strcmp(mm_items[i].label,"Flat look")) { tapat(mm[i].x,mm[i].y); break; } ok("flat: none", flat&&dome_k==0); shot0("dm-flat"); b=the_dome_ball(); tapat(b->x+20,b->y); ok("a tap then changes nothing", set_dome==3&&dome_k==0);
 for(int i=0;i<mm_n;i++) if(!strcmp(mm_items[i].label,"Flat look")) { tapat(mm[i].x,mm[i].y); break; } ok("back", !flat&&dome_k==3); shot0("dm-back");
 for(int k=1;k<4;k++){ char n[20]; set_dome=k; screen_home(); run(2500); snprintf(n,20,"dm-h%d",k); shot0(n);} 
 screen_qr("Watch key","zpub6rFR7y4Q2AijBEqTUquhVz398htDFrtymD9xYYfG1m4wAcvPhXNfE3EfH1r1ADqtfSdVCToUG868RvUUkgDKf31mGDtKsAYz2oz2AGutZYs",NULL); run(800); ok("no dome over a full code", dome_k==0); shot0("dm-qr"); screen_home(); run(800); ok("and back", dome_k==3);
 printf("%d bad\n",bad); return 0; }
