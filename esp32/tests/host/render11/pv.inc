static float fake_loud, fake_t;
int main(int c, char **v){ start(); int m = atoi(v[1]);
 if (m==0) { tapm("Settings"); tapm("Colors"); tapm("Palettes"); shot0("p0"); tapm("Dracula"); shot0("p1"); 
   for(int k=0;k<3;k++){ for(int i=0;i<mm_n;i++) if(mm[i].home||row_is_back(&mm_menu_items[i])){ ft_x=180; ft_y=330; ft_down=true; run(60); ft_down=false; run(60); run(2600); break;} char b[8]; snprintf(b,8,"p%d",k+2); shot0(b);} }
 if (m==1) { /* Welcome drag: does anything but the finger move */
   float x0=mm[0].x,y0=mm[0].y; float mx=0; ft_x=180; ft_y=330; ft_down=true; run(50); for(int i=0;i<40;i++){ ft_y-=6; run(16); for(int k=0;k<mm_n;k++){} float d=fabsf(mm[0].x-x0)+fabsf(mm[0].y-y0); if(d>mx) mx=d; } shot0("w0"); ft_down=false; run(50); shot0("w1"); run(1500); printf("welcome drag moved marble 0 by %.1f px\n",mx);
   /* lift a marble to the top and let go */
   int k=0; for(int i=0;i<mm_n;i++) if(!strcmp(mm_menu_items[i].label,"Settings")) k=i; ft_x=mm[k].x; ft_y=mm[k].y; float bx=mm[k].x,by=mm[k].y; ft_down=true; run(80); for(int i=0;i<30;i++){ ft_y+= (110-by)/30; run(16);} run(300); printf("held at y %.0f (was %.0f)\n",mm[k].y,by); shot0("m0"); ft_down=false; for(int i=0;i<12;i++){ run(150); printf(" %.0f",mm[k].y);} printf("\n"); shot0("m1");
   run(3000); float a=mm[k].x,b=mm[k].y; run(1000); printf("rest drift %.2f\n",fabsf(mm[k].x-a)+fabsf(mm[k].y-b)); }
 if (m==2) { screen_game(NULL); shot0("g0"); run(800); shot0("g1"); run(6000); shot0("g2"); float s[40][2]; int n=gm_n; for(int i=0;i<n;i++){s[i][0]=lv_obj_get_x(gm[i].o);s[i][1]=lv_obj_get_y(gm[i].o);} int ch=0; for(int t=0;t<300;t++){ run(16); for(int i=0;i<n;i++) if(lv_obj_get_x(gm[i].o)!=s[i][0]||lv_obj_get_y(gm[i].o)!=s[i][1]){ch++; s[i][0]=lv_obj_get_x(gm[i].o);s[i][1]=lv_obj_get_y(gm[i].o);} } printf("game: %d marbles, %d moves in 5 s after settling\n",n,ch);
   ft_x=180; ft_y=120; ft_down=true; run(900); ft_down=false; run(1500); shot0("g3"); }
 if (m==3) { fake_quiet=1; screen_sing(NULL); run(300); shot0("s0"); run(5200); shot0("s1"); int x=lv_obj_get_x(sg_dust[0]); run(1000); printf("dust quiet moved %d\n",(int)lv_obj_get_x(sg_dust[0])-x); fake_quiet=0; run(900); shot0("s2"); run(1500); shot0("s3"); fake_quiet=1; run(4000); shot0("s4"); }
 if (m==4) { shot0("v-home"); tapm("Create"); shot0("v-create"); tapm("On this puck"); tapm("Any text"); tapm("Make me"); run(1500); shot0("v-poem"); screen_home(); run(2500); tapm("Settings"); shot0("v-set"); tapm("Colors"); tapm("Palettes"); shot0("v-pal"); }
 if (m==5) { uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", "", seed); hd_from_seed(&master, seed, 64); have_seed = true; watch_key(NULL); run(1500); shot0("v-watch"); menu_arg = 12; tw_start(15); run(1500); shot0("v-type"); }
 if (m==6) { tapm("Settings"); tapm("Display"); shot0("f-display"); tapm("Flat look"); shot0("f-off"); ft_x=236; ft_y=170; ft_down=true; run(60); ft_down=false; run(500); shot0("f-on"); printf("saved flat=%d live %d\n", setting_int("flat",-1), flat);
   ft_x=180; ft_y=330; ft_down=true; run(60); ft_down=false; run(2500); shot0("f-display2"); }
}
