#!/bin/bash
# builds and walks the versions named, side by side; STEPS as a list of "..." for another walk
rm -f /tmp/qb4*; for v in $@; do M=shim.keep; [ $v = m ] && M=shim.monkey; case $v in 425) S=src;; h) S=src425h;; m) S=src425h;; 427) S=src426;; *) S=src$v;; esac; (SHIM=$M SLOT=$S bash /home/user/qb.sh /tmp/v$v v$v > /tmp/qb$v 2>&1; bash /home/user/qr.sh v$v 300 >/dev/null 2>&1; echo finished >> /tmp/qb$v) & done; wait
