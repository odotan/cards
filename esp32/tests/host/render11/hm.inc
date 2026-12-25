static void shot0(const char*n);
static void pr(const char*t){ for(int i=0;i<mm_n;i++) if(mm[i].home) printf("%s home %s x%.1f y%.1f r%.1f to%.0f top %.1f size %d %d\n",t,mm_items[i].label,mm[i].x,mm[i].y,mm[i].r,mm[i].r_to,mm[i].y-mm[i].r,(int)lv_obj_get_width(mm[i].b),(int)lv_obj_get_y(mm[i].b)); }
int main(void){ lv_init(); static lv_color_t buf[360*360]; lv_display_t *d=lv_display_create(360,360); lv_display_set_flush_cb(d,flush); lv_display_set_buffers(d,buf,NULL,360*LINES*2,LV_DISPLAY_RENDER_MODE_PARTIAL);
 lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read); ui_start(); char n[20]; for(int i=0;i<40;i++){ run(200); pr("t"); if(i>=8&&i<20){snprintf(n,20,"hm%d",i); shot0(n);} } return 0; }
