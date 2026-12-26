#include "pvh.c"
/* his face on Home with each mix of eyebrows, lashes, nose and mouth, awake and asleep */
int main(void){ start(); char b[20]; int n=0;
 const int sets[6][4]={{1,1,0,0},{0,0,0,0},{1,1,1,0},{1,1,1,1},{0,1,0,1},{1,0,1,0}};
 for(int i=0;i<6;i++){ for(int k=0;k<4;k++) face_set[k]=sets[i][k];
  eyes_asleep=false; eye_sleep=0; screen_home(); for(int j=0;j<250;j++) run(10); eye_next=lv_tick_get()+900000;
  snprintf(b,20,"fc%d",n++); shot0(b);
  for(int j=0;j<150;j++){ eyes_asleep=true; run(10);} snprintf(b,20,"fc%d",n++); shot0(b); printf("%d r %d at %d lid %.2f sleep %.2f\n",i,eye_r,eye_at,eyes_lid,eye_sleep); eyes_asleep=false; run(900); }
}
