static void list(const char*t){ printf("%-34s",t); for(int i=0;i<mm_n;i++) printf(" %s",mm_items[i].label); printf("  coins=%x\n",addr_pick); }
static int at(const char*l){ for(int i=0;i<mm_n;i++) if(!strcmp(mm_items[i].label,l)) return i; return -1; }
static int gif=-1; static void fr(void){ if(gif>=0){ char n[20]; snprintf(n,20,"tg-%03d",gif++); shot0(n);} }
static void st(int n){ for(int i=0;i<n;i++){ run(32); fr(); } }
static void grab(int k){ ft_x=mm[k].x; ft_y=mm[k].y; ft_down=true; st(2); }
static void moveto(float x,float y,int n){ float a=ft_x,b=ft_y; for(int i=1;i<=n;i++){ ft_x=a+(x-a)*i/n; ft_y=b+(y-b)*i/n; st(1);} }
