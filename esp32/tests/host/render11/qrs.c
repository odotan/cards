#include "pvh.c"
int main(void){ start(); uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about","",seed); hd_from_seed(&master,seed,64); have_seed=true;
 FILE*f=fopen("shots/qr-list.txt","w"); for(int c=0;c<AC_COUNT;c++) for(int k=0;k<2;k++){ addr_coin=c; addr_index=k; card_show(LV_SCR_LOAD_ANIM_NONE); run(1500); char n[40]; snprintf(n,40,"anim-qr-%d-%d",c,k); shot0(n+5); fprintf(f,"%d-%d %s\n",c,k,addr_text);} fclose(f); return 0; }
