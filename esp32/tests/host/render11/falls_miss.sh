#!/bin/bash
# how many of the small one's screens find their circles ready
cd /home/user/hr; P=/home/claude/cards/esp32; K=obj/s bash host.sh walk_x.c walks -DCONFIG_IDF_TARGET_ESP32C3=1 </dev/null; cp -p obj/s/* obj/f/
sed 's/    if (f \&\& ready(c, n, f)) return;/    { extern int printf(const char *, ...); const bool ok = f \&\& ready(c, n, f); printf("\\nREADY %d falls %d of %d r %d %d e %d\\n", ok, ok ? f->steps : 0, n, (int)(c[0].r*8192), n>1?(int)(c[1].r*8192):0, (int)(c[0].edge*8192)); if (ok) return; }/' $P/main/circles.c > /tmp/falls/circles.c
O=obj/f/$(echo $P/main/circles.c | tr '/' '_').o; gcc -O1 -g -w -DLV_CONF_INCLUDE_SIMPLE -DCONFIG_IDF_TARGET_ESP32C3=1 -I. -Istubs -I$P/main -I$P/core -I/home/user/pb/src/components/lvgl -I/home/user/pb/src/components/lvgl/src -c /tmp/falls/circles.c -o $O && sleep 1 && touch $O && K=obj/f bash host.sh walk_x.c fallm -DCONFIG_IDF_TARGET_ESP32C3=1 </dev/null
A=1 timeout 250 ./fallm > /tmp/falls/miss 2>&1; tail -1 /tmp/falls/miss; grep -h "^READY" /tmp/falls/miss | sort | uniq -c | sort -rn | head -${1:-40}
