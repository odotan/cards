#include "pvh.c"
/* the Face page and what he wears: each part alone and together, on the page and on Home; the bar with news over his clothes; and who had earphones, earbuds, a shirt or a jacket until 1.1.427 */
static void awake(int ms){ for(int q=0;q<ms/100;q++){ lv_display_trigger_activity(NULL); eyes_asleep=false; eye_blink=0; run(100);} }
int main(void){ start(); char b[20]; int bad=0; wake_first=false;
 const int sets[9][F_N]={{0},{[F_PHONES]=1},{[F_HAT]=1},{[F_TIE]=1},{[F_PHONES]=1,[F_TIE]=1,[F_HAT]=1},{1,1,1,1,1,1,1},{[F_MOUTH]=1,[F_TIE]=1},{[F_BROW]=1,[F_HAT]=1},{[F_LASH]=1,[F_HAT]=1}};
 for(int i=0;i<9;i++){ for(int k=0;k<F_N;k++) face_set[k]=sets[i][k]; eyes_asleep=false; eye_sleep=0; screen_face(NULL); awake(1300); snprintf(b,20,"su%d",i); shot0(b); screen_home(); awake(2500); snprintf(b,20,"su%d",i+20); shot0(b); }
 for(int i=0;i<F_N;i++) face_set[i]=0;
 screen_face(NULL); awake(1300); lv_obj_t *p=NULL; for(uint32_t i=0;i<lv_obj_get_child_count(lv_screen_active());i++){ lv_obj_t*o=lv_obj_get_child(lv_screen_active(),i); if(lv_obj_get_child_count(o)==MENU_CHECKS_FACE_N) p=o; }
 for(int i=0;p&&i<MENU_CHECKS_FACE_N;i++){ lv_area_t a; lv_obj_get_coords(lv_obj_get_child(p,i),&a); ft_x=a.x1+30; ft_y=(a.y1+a.y2)/2; ft_down=true; run(60); ft_down=false; run(200); const int k=face_key(face_box[i].key); if(k==F_N||!face_set[k]) { bad++; printf("BAD tap %s\n",face_box[i].label); } }
 him_tell("Payment signed", MOOD_GOOD); screen_home(); for(int i=0;i<200 && !bar_o;i++) run(20); run(600); shot0("su16");
 static const char *const old[4]={"shirt","jacket","earphones","earbuds"}; for(int m=0;m<3;m++){ for(int i=0;i<F_N;i++) setting_erase(FACE_KEY[i]); setting_save_int("face_v",m?0:426); for(int i=0;i<6;i++) if(m!=2||i<6) setting_save_int(FACE_KEY[i],m==1?(i==F_BROW||i==F_MOUTH):i==F_LASH); for(int i=0;i<4;i++) setting_save_int(old[i],m!=1&&i==3-m/2); for(int i=0;i<F_N;i++) face_set[i]=0; face_load();
  int left=0; for(int i=0;i<4;i++) left+=setting_int(old[i],-1)>=0; const bool ok=!left&&(m==1?!face_set[F_BROW]&&!face_set[F_MOUTH]&&!face_set[F_PHONES]:face_set[F_LASH]&&face_set[F_PHONES]&&!face_set[F_TIE]); if(!ok) bad++; printf("%s carried over %d: lash %d headphones %d left %d\n",ok?"ok ":"BAD",m,face_set[F_LASH],face_set[F_PHONES],left); face_load(); if(m!=1&&!face_set[F_PHONES]) { bad++; puts("BAD second start"); } }
 printf("%d bad\n",bad); return bad; }
