#include "pvh.c"
/* the Face page and what he wears: each part alone and together, on the page and on Home */
int main(void){ start(); char b[20]; const int sets[8][8]={{0},{0,0,0,0,0,0,1,0},{0,0,0,0,0,1,0,0},{0,0,0,0,0,0,0,1},{0,0,0,0,0,1,1,0},{0,0,0,0,0,0,1,1},{0,0,0,0,0,1,1,1},{1,1,1,1,1,1,1,1}};
 for(int i=0;i<8;i++){ for(int k=0;k<8;k++) face_set[k]=sets[i][k]; eyes_asleep=false; eye_sleep=0; lv_display_trigger_activity(NULL); screen_face(NULL); for(int q=0;q<13;q++){ lv_display_trigger_activity(NULL); eyes_asleep=false; eye_blink=0; run(100);} snprintf(b,20,"su%d",i); shot0(b); screen_home(); run(2500); snprintf(b,20,"su%d",i+8); shot0(b); }
 for(int k=0;k<8;k++) face_set[k]=0; screen_face(NULL); run(1200); ft_x=230; ft_y=240; ft_down=true; run(60); ft_down=false; run(100); printf("tie by touch: %d, others %d\n", face_set[F_TIE], face_set[F_SHIRT]+face_set[F_JACKET]+face_set[F_SMILE]);
 for(int k=0;k<8;k++) face_set[k]=1; him_tell("Payment signed", MOOD_GOOD); screen_home(); for(int i=0;i<200 && !bar_o;i++) run(20); run(600); shot0("su16"); }
