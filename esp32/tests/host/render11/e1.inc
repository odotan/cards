static void only(int k){ for(int i=0;i<mm_n;i++) if(i!=k&&!mm[i].home){ mm[i].t0=1<<29; mm[i].x=-900-200*i; mm[i].y=-900; mm[i].vx=mm[i].vy=0; } }
int main(void){ start(); set_attract=3; set_elastic=10; set_sleep_s=set_dim_on=0; screen_settings(NULL); run(4000); only(0); mm_ball*b=&mm[0]; b->r=40; float fl=DOME_TOP-4-b->r;
 b->x=180;b->y=fl-150;b->vx=b->vy=0;b->thrown=b->may_out=false;b->in=true; mm_frame=1000; mm_still=0; mm_clock(); mm_e0=NAN; if(!mm_timer) mm_timer=lv_timer_create(mm_play,16,NULL);
 for(int t=0;t<120;t++){ lv_tick_inc(16); lv_timer_handler(); if(t%6==0) printf("%d y %.2f vy %.1f vx %.2f e0 %.0f E %.0f\n",t,b->y,b->vy,b->vx,mm_e0,b->r*b->r/2000*(b->vy*b->vy/2-mo_gravity()*b->y)); } return 0; }
