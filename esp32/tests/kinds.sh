#!/bin/bash
# devrule.sh UI.C...: on the devices a circle leads on to another screen or back; what acts where it stands is a sign (act_sign). Every circle made by hand names what it does, and that has to be one of these
KNOWN="qr_next use_seed_once save_heard_seed words_saved pe_use story_written make_keep ft_done key_show export_now forget_yes ck_next wipe_leave flow_ready flow_show_watch flow_wipe_ask listen_pay flow_wipe mic_chosen myc_open tw_list_use swp_slots swp_clicks listen_seed_phone type_phone rd_page rc_not_now rc_set_time bc screen_chosen cb go net_drop screen_net_new rc_stop rd_yes"
grep -ohE "(small_round|round_main|side_next|side_circle|rec_round|pill)\(s,.*" "$@" | grep -oE "(small_round|round_main|side_next|side_circle|rec_round|pill)\(s,[^;]*" | while read -r l; do
  hit=; for k in $KNOWN; do case " ${l//[^a-z_A-Z0-9]/ } " in *" $k "*) hit=1; break;; esac; done; [ $hit ] || echo "BAD ${l:0:140}"; done; echo "$(grep -ohE "act_sign\(s," "$@" | wc -l) signs"
