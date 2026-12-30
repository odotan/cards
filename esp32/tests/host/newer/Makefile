T = /tmp/newer_test
M = ../../../main
load: load.c $(M)/newer.c
	mkdir -p $(T)/main && cp $(M)/newer.[ch] $(T)/main/
	gcc -g -O1 -w -fsanitize=address,undefined -DCONFIG_IDF_TARGET_ESP32S3=1 -DCONFIG_SPIRAM=1 -Istub -I$(T) -I../../../core -I$(M) -I../../../components/trezor_crypto -o $(T)/load load.c ../../../components/trezor_crypto/sha2.c ../../../components/trezor_crypto/memzero.c && $(T)/load
