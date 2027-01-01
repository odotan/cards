# Build the puck's wallet core for this computer: make, then node test-against-app.mjs
TC = ../../components/trezor_crypto
SRC = puck_host.c ../../core/keys.c ../../core/payment.c ../../core/solana.c ../../core/xrp.c ../../core/tron.c ../../core/lang.c ../../core/parts.c ../../core/coins.c \
  $(addprefix $(TC)/, cash_addr.c $(addprefix ed25519-donna/, ed25519.c curve25519-donna-32bit.c curve25519-donna-helpers.c curve25519-donna-scalarmult-base.c ed25519-donna-32bit-tables.c ed25519-donna-basepoint-table.c ed25519-donna-impl-base.c modm-donna-32bit.c) bignum.c ecdsa.c secp256k1.c sha2.c sha3.c ripemd160.c hmac.c hmac_drbg.c rfc6979.c \
  memzero.c rand.c pbkdf2.c bip39.c bip39_english.c base58.c segwit_addr.c address.c hasher.c blake256.c blake2b.c script.c consteq.c)
CFLAGS = -O2 -Wall -Wno-unused-function -I../../core -I$(TC) -I$(TC)/ed25519-donna -DUSE_KECCAK=1 -DUSE_ETHEREUM=1 -DRAND_PLATFORM_INDEPENDENT=1 -DUSE_PRECOMPUTED_CP=1
OUT ?= puck_host
$(OUT): $(SRC) ../../core/*.h
	$(CC) $(CFLAGS) -o $@ $(SRC)
clean:
	rm -f $(OUT)

# The sound test: phone-style ggwave out, puck-style ggwave in.
#   make sound OUT2=/tmp/sound_loop ; /tmp/sound_loop "CARDS:SIGN1:BTC:..." [protocol 0/1/2]
G = ../../components/ggwave
OUT2 ?= sound_loop
CSRC = ../../core/parts.c ../../core/keys.c $(addprefix $(TC)/, sha2.c memzero.c bignum.c ecdsa.c secp256k1.c sha3.c ripemd160.c hmac.c hmac_drbg.c \
  rfc6979.c rand.c pbkdf2.c bip39.c bip39_english.c base58.c segwit_addr.c address.c hasher.c blake256.c blake2b.c consteq.c)
sound: sound_loop.cpp $(CSRC)
	mkdir -p $(OUT2)-obj
	for f in $(CSRC); do $(CC) $(CFLAGS) -c $$f -o $(OUT2)-obj/$$(basename $$f .c).o; done
	$(CXX) -O2 -I$(G) -I$(G)/include -I$(G)/src -I../../core -o $(OUT2) sound_loop.cpp $(G)/puck.cpp $(OUT2)-obj/*.o

# Locked sound against the app's format (Web Crypto AES-256-GCM), using ESP-IDF's own mbedtls sources:
#   make seal OUT3=/tmp/seal_test IDF_PATH=... ; node seal-against-app.mjs /tmp/seal_test
OUT3 ?= seal_test
MB = $(IDF_PATH)/components/mbedtls/mbedtls
SSRC = seal_test.c ../../core/seal.c ../../core/keys.c ../../core/parts.c \
  $(addprefix $(MB)/library/, aes.c gcm.c cipher.c cipher_wrap.c platform_util.c constant_time.c block_cipher.c ccm.c chacha20.c chachapoly.c poly1305.c \
  camellia.c aria.c des.c nist_kw.c aesni.c aesce.c) \
  $(addprefix $(TC)/, memzero.c consteq.c sha2.c sha3.c ripemd160.c hmac.c hmac_drbg.c bignum.c ecdsa.c secp256k1.c \
  rfc6979.c rand.c pbkdf2.c bip39.c bip39_english.c base58.c segwit_addr.c address.c hasher.c blake256.c blake2b.c)
seal: $(SSRC)
	$(CC) $(CFLAGS) -I$(MB)/include -I$(MB)/library -o $(OUT3) $(SSRC)

# The story of a new wallet and the step from any text to the seed, for story-check.mjs.
OUT3 ?= story_host
YSRC = story_host.c ../../core/story.c ../../core/phrase.c $(addprefix $(TC)/, sha2.c memzero.c pbkdf2.c hmac.c bip39.c bip39_english.c consteq.c rand.c)
story: $(YSRC) ../../core/story.h ../../core/story_data.h ../../core/phrase.h
	$(CC) $(CFLAGS) -o $(OUT3) $(YSRC) -lm

# The web app's own frames, as sound, heard and opened by the puck: phrase-to-seed-tools/puck12/seed-by-sound.mjs
heard: sound_heard.cpp $(SSRC)
	mkdir -p $(OUT2)-obj
	for f in $(filter-out seal_test.c,$(SSRC)); do $(CC) $(CFLAGS) -I$(MB)/include -I$(MB)/library -c $$f -o $(OUT2)-obj/$$(basename $$f .c).o; done
	$(CXX) -O2 -I$(G) -I$(G)/include -I$(G)/src -I../../core -o $(OUT2) sound_heard.cpp $(G)/puck.cpp $(OUT2)-obj/*.o

# A new version's description and signature, against Node's own Ed25519: make release OUT4=/tmp/release_test ; node release-check.mjs /tmp/release_test
OUT4 ?= release_test
RSRC = release_test.c ../../core/release.c $(addprefix $(TC)/, sha2.c sha3.c memzero.c consteq.c rand.c $(addprefix ed25519-donna/, ed25519.c curve25519-donna-32bit.c curve25519-donna-helpers.c curve25519-donna-scalarmult-base.c ed25519-donna-32bit-tables.c ed25519-donna-basepoint-table.c ed25519-donna-impl-base.c modm-donna-32bit.c))
release: $(RSRC) ../../core/release.h ../../core/release_key.h
	$(CC) $(CFLAGS) -o $(OUT4) $(RSRC)
