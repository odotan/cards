A=/mnt/project-files/phrase-to-seed; P=/mnt/project-files/puck-firmware
for x in styles11:styles menu:menu settings:settings; do node $P/tools/${x%%:*}_data.mjs $A > /tmp/x.h && test -s /tmp/x.h && cp /tmp/x.h $P/core/${x##*:}_defaults.h; done; cp $P/core/styles_defaults.h /tmp/sty11/
node $P/tools/guide_data.mjs $A/shared/guide.js $A/js/circle-guide.js > /tmp/x.h && test -s /tmp/x.h && cp /tmp/x.h $P/core/guide_data.h
