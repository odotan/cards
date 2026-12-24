# trezor-crypto by SatoshiLabs and contributors, MIT licence, from github.com/trezor/trezor-firmware
# at tag core/v2.13.2 (folder crypto/). Only the files the puck needs, copied unchanged;
# see external/SOURCES.md and external/HASHES.sha256.
idf_component_register(
    SRCS bignum.c ecdsa.c secp256k1.c sha2.c sha3.c ripemd160.c hmac.c hmac_drbg.c rfc6979.c memzero.c
         rand.c pbkdf2.c bip39.c bip39_english.c base58.c segwit_addr.c address.c hasher.c blake256.c
         blake2b.c script.c consteq.c cash_addr.c
         ed25519-donna/ed25519.c ed25519-donna/curve25519-donna-32bit.c ed25519-donna/curve25519-donna-helpers.c
         ed25519-donna/curve25519-donna-scalarmult-base.c ed25519-donna/ed25519-donna-32bit-tables.c
         ed25519-donna/ed25519-donna-basepoint-table.c ed25519-donna/ed25519-donna-impl-base.c ed25519-donna/modm-donna-32bit.c
    INCLUDE_DIRS "." "ed25519-donna")
target_compile_definitions(${COMPONENT_LIB} PUBLIC USE_KECCAK=1 USE_ETHEREUM=1 RAND_PLATFORM_INDEPENDENT=1 USE_PRECOMPUTED_CP=1)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-function -Wno-unused-variable -O2)
# Wi-Fi's own crypto (wpa_supplicant, development build) also has a function named hmac_sha256: give
# trezor-crypto's another name at compile time, without changing its files.
target_compile_definitions(${COMPONENT_LIB} PUBLIC hmac_sha256=tc_hmac_sha256)
