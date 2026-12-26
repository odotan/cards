#!/bin/sh
# the eye check for the acts given, on a copy of the page that also tells where his eyes are
cd "$(dirname "$0")"; W=${W:-/home/user/show}; sed 's/FACE\.draw(x, 0, y, e, q,/window.__e={e,y,n,lean:B.lean.x,lid:q.lid,lidR:q.lidR,hat:hat.is}; &/' ../saver-show-preview.html > $W/hook.html
cp eyes.cjs h.cjs $W/; cd $W; for a in "$@"; do PG=$W/hook.html timeout 100 node eyes.cjs "$a" & done; wait
