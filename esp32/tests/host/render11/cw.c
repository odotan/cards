#include "pvh.c"
static void tapat(float x,float y){ ft_x=x; ft_y=y; ft_down=true; run(60); ft_down=false; run(120); }
int main(void){ start(); load_seed("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about",""); screen_addresses(NULL); run(3500); for(int i=0;i<mm_n;i++) if(!strncmp(mm_items[i].label,"More",4)){ tapat(mm[i].x,mm[i].y); break; } run(3500); shot0("cw0");
 const int n=mm_n; for(int i=0;i<n;i++) if(!mm[i].home) { tapat(mm[i].x,mm[i].y); } run(1500); shot0("cw1"); return 0; }
