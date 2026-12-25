set -e
cd /home/user/hr
for f in $(find /home/user/pb/src/components/lvgl/src -name "*.c"); do o=obj/$(echo $f | sed "s|/home/user/pb/src/components/lvgl/src/||; s|/|_|g").o; [ -f $o ] || echo "$f $o"; done | xargs -P 16 -n 2 sh -c 'gcc -O1 -w -DLV_CONF_INCLUDE_SIMPLE -I/home/user/hr -I/home/user/pb/src/components/lvgl -c $0 -o $1'
ar rcs liblvgl.a obj/*.o
