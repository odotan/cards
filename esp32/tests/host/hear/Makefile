# make hear CLIPS="a.pcm b.pcm": what main/hear.c writes down while they are spoken
R = ../../../release/speech
hear_test: hear_test.c ../../../main/hear.c ../../../main/hear.h ../../../components/ears/*.c ../../../main/sound_down.c
	gcc -O2 -g -Wall -Wno-misleading-indentation -Wno-maybe-uninitialized -Wno-unused-function  -I../../../main -I../../../components/ears -I../../../components/ears/include -o $@ hear_test.c ../../../components/ears/ears.c ../../../components/ears/ears_math.c ../../../components/ears/ears_words.c ../../../components/ears/ears_like.c ../../../components/trezor_crypto/bip39_english.c -I../../../components/trezor_crypto ../../../main/sound_down.c -lm -lpthread
hear: hear_test
	ASAN_OPTIONS=detect_leaks=0 ./hear_test $(R)/oido_v2a.tnm $(R)/oido_v2.tlm $(CLIPS)
