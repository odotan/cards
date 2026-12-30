T = /tmp/speech_get_test
M = ../../../main
get: get.c $(M)/speech_get.c
	mkdir -p $(T)/main && cp $(M)/speech_get.[ch] $(M)/speech_files.h $(M)/speech_place.h ../../../core/release.h $(M)/version.h $(T)/main/
	gcc -g -O1 -w -fsanitize=address,undefined -Istub -I$(T) -I../../../core -o $(T)/get get.c -lcrypto && $(T)/get $(PACKED)
