#include "pvh.c"
static void drg(int x0,int y0,int x1,int y1,int ms,bool up){ ft_x=x0;ft_y=y0;ft_down=true;run(30); int n=ms/10; for(int i=1;i<=n;i++){ft_x=x0+(x1-x0)*i/n;ft_y=y0+(y1-y0)*i/n;run(10);} if(up){ft_down=false;run(60);} }
int main(int c,char**v){ const char*T=v[1]; char n[40]; start();
#define S(k) snprintf(n,40,"car-%s-%s",T,k); shot0(n)
 screen_set_saver(NULL); run(2500); S("saver"); printf("%d %d %d %d\n",set_sleep_s,set_dim_s,set_off_s,set_qr_s);
 drg(180,80,163,80,100,false); S("saver-drag"); ft_x=100; run(100); S("saver-drag2"); ft_down=false; run(400); S("saver-after"); printf("%d %d %d %d\n",set_sleep_s,set_dim_s,set_off_s,set_qr_s);
 ft_x=230;ft_y=138;ft_down=true;run(30);ft_down=false;run(500); S("saver-tap"); printf("%d %d %d %d\n",set_sleep_s,set_dim_s,set_off_s,set_qr_s);
 drg(180,80,330,80,200,true); run(500); drg(100,80,330,80,200,true); run(500); S("saver-zero"); printf("%d\n",set_sleep_s);
 screen_interaction(NULL); run(500); screen_fall(NULL); run(4000); S("fall"); screen_pull(NULL); run(4000); S("pull"); screen_elastic(NULL); run(4000); S("elastic");
 screen_angle(NULL); run(2500); S("angle");
 story_start(12); { story st; story_read(story_text, &st); pe_p = st.place[1]; pe_len = pe_p.len; const char *ls = story_text; for (const char *g = strstr(ls, "  "); g && g < story_text + pe_p.at; g = strstr(ls, "  ")) ls = g + 2; const size_t ll = strstr(ls, "  ") ? (size_t)(strstr(ls, "  ") - ls) : strlen(ls); snprintf(pe_line, sizeof pe_line, "%.*s", (int)ll, ls); pe_in = (int)(story_text + pe_p.at - ls); pe_open(); } run(2500); S("story");
 drg(180,150,180,120,100,false); S("story-drag"); ft_down=false; run(1500); S("story-after");
 return 0; }
