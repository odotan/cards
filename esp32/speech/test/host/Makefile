T = /tmp/speech_get_test
get: get.c ../../../main/speech_get.c
	mkdir -p $(T)/main $(T)/speech/main && cp ../../../main/speech_get.[ch] ../../../main/speech_files.h $(T)/main/ && cp ../../main/place.h $(T)/speech/main/
	gcc -g -O1 -w -fsanitize=address,undefined -Istub -I$(T) -I../../../core -o $(T)/get get.c -lcrypto && $(T)/get
