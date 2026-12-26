#include "pvh.c"
int main(void){ start(); int n=0; char b[20];
 for(int ms=0;ms<60000&&!eye_blink;ms+=10) run(10);
 for(int i=0;i<9;i++){ snprintf(b,20,"ey%d",n++); shot0(b); printf("blink %.2f sleep %.2f\n",eyes_lid,eye_sleep); run(40); }
 eye_blink=0; run(400); eye_next=lv_tick_get()+900000;
 eyes_asleep=true; for(int i=0;i<6;i++){ snprintf(b,20,"ey%d",n++); shot0(b); eyes_asleep=true; for(int j=0;j<30;j++){run(10); eyes_asleep=true;} printf("lid %.2f\n",eyes_lid);} 
 snprintf(b,20,"ey%d",n++); shot0(b); eyes_asleep=false; run(400); printf("awake %.2f\n",eyes_lid); }
