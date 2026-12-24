# Check the outside code yourself

```sh
# trezor-crypto
git clone --depth 1 --branch core/v2.13.2 https://github.com/trezor/trezor-firmware /tmp/trezor
git -C /tmp/trezor rev-parse HEAD      # ac0b9396ef4f54b5d546758159ab7bb6aeb2529b
for f in components/trezor_crypto/*.[ch] components/trezor_crypto/*.table; do cmp "$f" "/tmp/trezor/crypto/$(basename "$f")"; done

# ggwave
git clone --depth 1 --branch ggwave-v0.4.2 https://github.com/ggerganov/ggwave /tmp/ggwave
git -C /tmp/ggwave rev-parse HEAD      # 268003b4b9520d27afb67cc00c76d5abe9c4b4d3
cmp components/ggwave/src/ggwave.cpp /tmp/ggwave/src/ggwave.cpp
cmp components/ggwave/include/ggwave/ggwave.h /tmp/ggwave/include/ggwave/ggwave.h

# every copied file against the list
(cd components && sha256sum -c ../external/HASHES.sha256)

# LVGL (fetched and checked by the script)
./tools/fetch-lvgl.sh
```

No output from `cmp` means the files are the same.

To check the firmware file itself, build it (see README) and compare: `sha256sum build/puck.bin`.
Builds are not yet bit-for-bit reproducible across machines (the toolchain stamps build paths), so for
now compare your own build with the one you flash.
