#!/bin/bash
# main/safe.c on a computer: three crashes, the way back, and that it never goes round in circles
cd "$(dirname "$0")" && P=../../.. && D=$(mktemp -d) && cp $P/main/safe.[ch] stubs/* "$D" && gcc -O1 -w -I"$D" -I$P/main -I$P/core -I$P/components/trezor_crypto safe_test.c $P/core/release.c -Wl,--unresolved-symbols=ignore-all -o "$D/t" && "$D/t"; r=$?; rm -r "$D"; exit $r
