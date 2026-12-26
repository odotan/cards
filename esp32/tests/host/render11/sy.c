#include "pvh.c"
/* the bar: his news on Home, a marble in its way, and the parts heard while the puck listens */
static int n; static void sh(void){ char b[20]; snprintf(b,20,"sy%d",n++); shot0(b); }
int main(void){ start(); for(int j=0;j<200;j++) run(10);
 him_tell("Payment signed", MOOD_GOOD); screen_home(); run(60); for(int i=0;i<200 && !bar_o;i++) run(20); sh(); run(80); sh(); run(80); sh(); run(500); sh(); run(1900); sh(); run(700); printf("shut %d news '%s' mood %d r %d\n", bar_o==NULL, news, face_mood, eye_r); sh();
 him_tell("Wallet ready", MOOD_GOOD); screen_home(); run(1500); for(int i=0;i<200 && !bar_o;i++) run(20); run(300); printf("open %.2f\n",bar_open); mm[0].x=180; mm[0].y=60; run(100); printf("a marble there: want %d\n", bar_want); sh();
 run(1500); screen_listen(false); run(900); sh(); sound_event e={0}; e.kind=SOUND_PROGRESS; e.have=1; e.count=4; xQueueSend(sound_q,&e,0); ui_poll(); run(500); sh();
 e.have=3; xQueueSend(sound_q,&e,0); ui_poll(); run(500); sh(); e.kind=SOUND_BAD; xQueueSend(sound_q,&e,0); ui_poll(); run(400); sh();
 for(int k=0;k<4;k++) face_set[k]=1; screen_listen(false); run(500); e.kind=SOUND_PROGRESS; xQueueSend(sound_q,&e,0); ui_poll(); run(500); sh(); cancel_listen(NULL); run(500); sh(); }
