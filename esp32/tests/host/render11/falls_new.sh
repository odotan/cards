#!/bin/bash
# falls_new.sh: main/circles_ready.inc made anew: the small one's walk through every screen, with the full sums and a note of each fall; then falls_make.py
cd /home/user/hr; P=/home/claude/cards/esp32; mkdir -p obj/f /tmp/falls; K=obj/s bash host.sh walk_x.c walks -DCONFIG_IDF_TARGET_ESP32C3=1 </dev/null; cp -p obj/s/* obj/f/
python3 - <<'P'
s=open('/home/claude/cards/esp32/main/circles.c').read()
s=s.replace('#include "settings_defaults.h"\n','#include "settings_defaults.h"\n#include <stdio.h>\n#undef ROOMY\n#define ROOMY 1\n',1)
a="settle_all(c, n, f); memcpy(old->out, c, n * sizeof *c); old->f = *f; old->used = ++clock;"; assert a in s
s=s.replace(a,a+' { extern uint32_t lv_tick_get(void); static int64_t t = -1; static int32_t k; const int64_t now = lv_tick_get(); if (t == now) k++; else k = 0; t = now; static FILE *o; if (!o) o = fopen(getenv("FALLS"), "wb"); const int32_t h[4] = { n, f->n, f->steps, k }; fwrite(h, 4, 4, o); fwrite(old->in, sizeof *c, n, o); fwrite(old->out, sizeof *c, n, o); fwrite(f->xy, 8, (size_t)f->n * f->steps, o); fflush(o); }')
open('/tmp/falls/circles.c','w').write(s)
P
O=obj/f/$(echo $P/main/circles.c | tr '/' '_').o; gcc -O1 -g -w -DLV_CONF_INCLUDE_SIMPLE -DCONFIG_IDF_TARGET_ESP32C3=1 -I. -Istubs -I$P/main -I$P/core -I/home/user/pb/src/components/lvgl -I/home/user/pb/src/components/lvgl/src -c /tmp/falls/circles.c -o $O && sleep 1 && touch $O && K=obj/f bash host.sh ${1:-walk_x.c} fallx -DCONFIG_IDF_TARGET_ESP32C3=1 </dev/null
FALLS=/tmp/falls/a.bin A=1 timeout 250 ./fallx > /tmp/falls/out 2>&1; tail -1 /tmp/falls/out; ls -la /tmp/falls
