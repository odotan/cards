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

```sh
# esptool-js, used by the update page
curl -sLO https://registry.npmjs.org/esptool-js/-/esptool-js-0.7.1.tgz
openssl dgst -sha512 -binary esptool-js-0.7.1.tgz | base64   # vw1isT5ROHgpRmMG3y6B81dceeZ7O1WhF1x05qFbAlH8N0N/pOQqODzJLA+36lCbOXCw06iA4CWctyrQQ7VeSA==
tar xzf esptool-js-0.7.1.tgz
for f in bundle.js LICENSE package.json; do cmp package/$f flash/esptool-js-0.7.1/$f; done
npm audit signatures   # in a project with esptool-js@0.7.1 installed: checks npm's signature and provenance
git ls-remote https://github.com/espressif/esptool-js 'refs/tags/v0.7.1^{}'   # d5b779b0314bdec367125f4c7e3c6d2206b14311
```

No output from `cmp` means the files are the same.

To check the firmware file itself, build it (see README) and compare: `sha256sum build/puck.bin`.
Builds are not yet bit-for-bit reproducible across machines (the toolchain stamps build paths), so for
now compare your own build with the one you flash.
