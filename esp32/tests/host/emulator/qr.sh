#!/bin/bash
# qr.sh <name> <real seconds> [tag]: runs that firmware in the emulator, 4 ns an instruction, until its walk is done. The first start has to be without the outside memory's mode, or the emulator falls over.
cd /home/user/qb; n=$1$3; cp $1.bin run-$n.bin; rm -f $n.txt; Q="/home/user/qemu2/qemu/bin/qemu-system-xtensa -nographic -M esp32s3 -m 8M -drive file=run-$n.bin,if=mtd,format=raw"
timeout 9 $Q -serial file:$n.pre -monitor none < /dev/null > /dev/null 2>&1
$Q -global driver=ssi_psram,property=is_octal,value=true -icount ${SH:-2} -serial file:$n.txt -monitor none < /dev/null > $n.err 2>&1 & p=$!
for i in $(seq $2); do sleep 1; grep -q "WALK DONE" $n.txt 2>/dev/null && break; done; kill $p 2>/dev/null; rm -f run-$n.bin
