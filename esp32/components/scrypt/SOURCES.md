# scrypt
The memory-hard core of scrypt (SMix), by the author of scrypt. Unchanged copies.
- Original repository: https://github.com/Tarsnap/scrypt, release tag 1.3.3
- lib/crypto/crypto_scrypt_smix.c, lib/crypto/crypto_scrypt_smix.h, libcperciva/util/sysendian.h, COPYRIGHT (BSD, 2 clauses)
- The three source files are byte for byte the same in tag 1.3.2 and in Debian's and Ubuntu's source package of 1.3.2 (scrypt_1.3.2.orig.tar.xz).
- HASHES.sha256 holds the SHA-256 of each file: `sha256sum -c HASHES.sha256`.
- The PBKDF2-SHA256 before and after it is trezor-crypto's, as everywhere else here. tests/pin checks the whole against RFC 7914's own examples.
