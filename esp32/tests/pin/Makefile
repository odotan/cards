# The PIN on this computer: make pin card fall. FW: the firmware's folder (for trezor_crypto and the styles); NOBLE: the npm package @noble/hashes 1.4.0, unpacked. Needs Mbed TLS (libmbedtls-dev)
FW ?= ../..
NOBLE ?= noble
OUT ?= .
TC = $(FW)/components/trezor_crypto
CFLAGS = -g -O2 -Wall -D_GNU_SOURCE -DRAND_PLATFORM_INDEPENDENT=1 -DUSE_KECCAK=1 -Wno-misleading-indentation -Wno-clobbered -I../../core -I../../main -I../../components/scrypt -I$(TC)
SRC = pin_test.c fake/nvs.c ../../main/pinstore.c ../../core/pin.c ../../core/pin_tries.c ../../components/scrypt/crypto_scrypt_smix.c $(addprefix $(TC)/, sha2.c hmac.c pbkdf2.c memzero.c rand.c)
FALL = ../../main/circles.c ../../core/pin_deal.c $(TC)/memzero.c
FFLAGS = $(CFLAGS) -Istub -include styles_defaults.h -I$(FW)/core
$(OUT)/pin_test: $(SRC) ../../core/pin.h ../../main/pinstore.h
	$(CC) $(CFLAGS) -fsanitize=address,undefined -Ifake -o $@ $(SRC) -lmbedcrypto
pin: $(OUT)/pin_test
	$(OUT)/pin_test
card: $(OUT)/pin_test
	node card-test.mjs $(OUT)/pin_test $(NOBLE)
fall: fall_test.c $(FALL)
	$(CC) $(FFLAGS) -o $(OUT)/fall_test fall_test.c $(FALL) -lm
	$(OUT)/fall_test 1000 1
.PHONY: pin card fall
