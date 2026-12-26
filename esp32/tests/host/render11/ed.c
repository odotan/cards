#include "pvh.c"
int main(void){ start(); screen_home(); run(2500); shot0("ed-1home"); screen_settings(NULL); run(2500); shot0("ed-2set"); screen_display(NULL); run(2500); shot0("ed-3disp"); screen_addresses(NULL); run(4000); shot0("ed-4coins"); addr_coin=0; address_show(); run(2500); shot0("ed-5btc"); screen_set_saver(NULL); run(2500); shot0("ed-6saver"); return 0; }
