#include "pvh.c"
static void tapat(float x,float y){ ft_x=x; ft_y=y; ft_down=true; run(60); ft_down=false; run(30); }
static void tapl(const char *l){ for(int i=0;i<mm_n;i++) if(!strncmp(mm_items[i].label,l,strlen(l))){ float x=mm[i].x,y=mm[i].y; const float d=hypotf(x-180,y-180); if(d>150){ x=180+(x-180)*150/d; y=180+(y-180)*150/d; if(hypotf(x-mm[i].x,y-mm[i].y)>mm[i].r) printf("miss %s\n",l);} tapat(x,y); return;} printf("no %s\n",l); }
static void film(const char *n, int ms, int every){ char b[60]; for(int t=0,k=0;t<ms;t+=every,k++){ run(every); snprintf(b,60,"%s%02d",n,k); shot0(b);} }
static int sn; static void go(const char*l){ tapl(l); run(3600); char b[40]; snprintf(b,40,"mp-%02d",sn++); shot0(b); }
static void up(void){ if(!arc.o){ puts("no arc"); return;} tapat(arc.at.x,arc.at.y); run(3600); }
int main(int c,char**v){ start(); setvbuf(stdout,0,_IONBF,0); if(c>1) circle_size=atoi(v[1]);
 for(int i=1;i<c-1;i++) ; 
 for(int i=2;i<c;i++){ if(!strcmp(v[i],"^")) up(); else if(v[i][0]=='~'){ tapl(v[i]+1); film("mpf",3000,200);} else if(!strcmp(v[i],"^~")){ tapat(arc.at.x,arc.at.y); film("mpb",3000,200);} else if(!strcmp(v[i],".")) {char b[40]; snprintf(b,40,"mp-%02d",sn++); shot0(b);} else go(v[i]); } return 0; }
