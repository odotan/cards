#!/bin/bash
# build-small.sh: the small Jonemo's file (ESP32-C3), from the same source. IDF=... holds esp-idf/, tools/ and venv/. Out comes $OUT, one file for 0x0.
set -e; cd "$(dirname "$0")/.."; IDF=${IDF:-/home/user/idf}; B=${B:-/home/user/small-build}; V=$(grep -o '"[0-9.-]*"' main/version.h | head -1 | tr -d '"'); OUT=${OUT:-$PWD/release/jonemo-small-v$V.bin}
export IDF_PYTHON_ENV_PATH=$IDF/venv IDF_PATH=$IDF/esp-idf IDF_TOOLS_PATH=$IDF/tools IDF_COMPONENT_MANAGER=0 IDF_PYTHON_CHECK_CONSTRAINTS=no ESP_ROM_ELF_DIR=$IDF/tools/ ESP_IDF_VERSION=5.4 PATH=$IDF/venv/bin:$IDF/tools/riscv32-esp-elf/bin:$PATH
for f in sdkconfig.defaults sdkconfig.defaults.esp32c3; do [ $f -nt $B/sdkconfig ] && rm -f $B/sdkconfig; done                  # changed settings count
python $IDF_PATH/tools/idf.py -B $B -D IDF_TARGET=esp32c3 -D SDKCONFIG=$B/sdkconfig -D "SDKCONFIG_DEFAULTS=${DEFAULTS:-sdkconfig.defaults;sdkconfig.defaults.esp32c3}" build > $B.log 2>&1 || { grep -nE "error|Error|undefined" $B.log | head -${ERR:-40}; tail -5 $B.log; exit 1; }
mkdir -p "$(dirname "$OUT")"; (cd $B && python -m esptool --chip esp32c3 merge_bin -o "$OUT" @flash_args) | tail -1
(cd "$(dirname "$OUT")" && sha256sum "$(basename "$OUT")" > "$(basename "$OUT").sha256")
