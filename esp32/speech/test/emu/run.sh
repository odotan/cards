#!/bin/bash
# run.sh oido_v2a.tnm oido_v2.tlm clips.bin [out]: needs ESP-IDF's environment and qemu-system-xtensa (QEMU=)
set -e; D=$(cd "$(dirname "$0")" && pwd); O=${4:-/tmp/speech-emu}; mkdir -p $O; cd $D
idf.py -B $O/b -D SDKCONFIG=$O/b/sdkconfig -D SDKCONFIG_DEFAULTS="../../../sdkconfig.defaults;../../sdkconfig.defaults;sdkconfig.defaults" -D IDF_TARGET=esp32s3 build > $O/build.log 2>&1 || { grep -E "error" $O/build.log | head; exit 1; }
F=$((0x4C0000)); head -c $F "$1" > $O/m1; tail -c +$((F + 1)) "$1" > $O/m2
python -m esptool --chip esp32s3 merge_bin --fill-flash-size 16MB -o $O/flash.bin --flash_mode dio --flash_size 16MB --flash_freq 80m 0x0 $O/b/bootloader/bootloader.bin 0x8000 $O/b/partition_table/partition-table.bin 0xd000 $O/b/ota_data_initial.bin 0x10000 $O/b/jonemo-speech-emu.bin 0x150000 $O/m1 0x610000 "$3" 0xC20000 $O/m2 0xEC0000 "$2" > $O/merge.log 2>&1
(timeout ${SECS:-100} ${QEMU:-qemu-system-xtensa} -nographic -machine esp32s3 -m 8M -global driver=ssi_psram,property=is_octal,value=true -drive file=$O/flash.bin,if=mtd,format=raw ${ICOUNT:+-icount shift=0} > $O/out.txt 2>&1 & Q=$!; while kill -0 $Q 2>/dev/null; do grep -qE "^DONE|Guru|abort" $O/out.txt && { sleep 1; kill $Q; }; sleep 1; done) 2>/dev/null || true
grep -vE "^(ESP-ROM|Build|load|SPIWP|mode|entry|clock|rst)" $O/out.txt | grep -aE "ready|SAID|least|hear|room|Guru|abort|DONE|Back|E \(" | head -40
