#!/bin/bash
# lb11.sh: a 1.1 puck build kept off GitHub, after the revert to 1.1.343-9 (Ofir 2026-12-25 07:04).
# 1.1.343-13 on: the styles and menus come from the app's shared/styles.js and shared/menu.js (Ofir 07:38).
# version.h and CHANGELOG are set by hand.
set -e
P=/mnt/project-files/puck-firmware; A=${A:-/home/claude/cards}   # A=/mnt/project-files/phrase-to-seed to read an app release not yet pushed
V=$(grep -o '"[0-9.-]*"' $P/main/version.h | tr -d '"')
node $P/tools/styles11_data.mjs $A > /tmp/lb11-sty.h && test -s /tmp/lb11-sty.h && mv /tmp/lb11-sty.h $P/core/styles_defaults.h
node $P/tools/menu_data.mjs $A > /tmp/lb11-menu.h && test -s /tmp/lb11-menu.h && mv /tmp/lb11-menu.h $P/core/menu_defaults.h
node $P/tools/settings_data.mjs $A > /tmp/lb11-set.h && test -s /tmp/lb11-set.h && mv /tmp/lb11-set.h $P/core/settings_defaults.h
node $P/tools/guide_data.mjs $A/shared/guide.js $A/js/circle-guide.js > /tmp/lb11-guide.h && test -s /tmp/lb11-guide.h && mv /tmp/lb11-guide.h $P/core/guide_data.h
rm -rf /home/user/pb/src/main /home/user/pb/src/core && (cd $P && tar cf - main core components/trezor_crypto components/ggwave CMakeLists.txt partitions.csv sdkconfig.defaults) | (cd /home/user/pb/src && tar xf -)
(cd /home/user/pb/src && export IDF_TOOLS_PATH=/home/user/idf/tools IDF_PATH=/home/user/idf/esp-idf IDF_COMPONENT_MANAGER=0 && . $IDF_PATH/export.sh >/dev/null 2>&1 && idf.py -B build-005 -D SDKCONFIG=build-005/sdkconfig build > /tmp/lb11.log 2>&1; grep -q "Project build complete" /tmp/lb11.log && cd build-005 && python -m esptool --chip esp32s3 merge_bin -o $P/release/puck-v$V.bin @flash_args >/dev/null 2>&1)
(cd $P/release && sha256sum puck-v$V.bin > puck-v$V.bin.sha256)
echo "$V $(cut -d' ' -f1 $P/release/puck-v$V.bin.sha256)"
