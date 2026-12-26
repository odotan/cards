main/him.c against the web app's js/circle-face.js, on a computer. L: a host build of LVGL with its lv_conf.h and an esp_heap_caps.h stub.

    node poses.mjs poses.txt && node web.mjs poses.txt web.rgb <folder with @napi-rs/canvas>
    gcc -O2 $L -I../../../main -I../../../core puck.c ../../../main/him.c ../../../main/dome.c liblvgl.a -lm -o puck && ./puck poses.txt puck.rgb
    python3 compare.py poses.txt web.rgb puck.rgb sheet.png all-dark-47 'turn*'

speed.c (add main/film.c, leave out him.c, which it includes): the time beside film_rows. shake.c: pictures at random, with -fsanitize=address,undefined.
