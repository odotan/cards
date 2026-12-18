# How to verify the outside libraries

Don't trust, verify. Every file under `external/` should be traceable to an
original open-source repository, a release tag and a commit. These steps let
anyone check that, without trusting this project.

You need: a terminal with `sha256sum` (or `shasum -a 256` on a Mac), `curl`,
`tar`, and for steps 3 and 4, Node.js with npm.

## 1. Check the files here against the hash list

    cd external
    sha256sum -c HASHES.sha256

Every line should end in `OK`. On a Mac: `shasum -a 256 -c HASHES.sha256`.

## 2. Check the hash list against the official npm releases

For each library in SOURCES.md, download the release tarball it names, check its
integrity, and compare the files:

    curl -sO https://registry.npmjs.org/@noble/hashes/-/hashes-1.4.0.tgz
    openssl dgst -sha512 -binary hashes-1.4.0.tgz | base64
    # must print the "npm tarball integrity" from SOURCES.md, without "sha512-"
    mkdir hashes && tar -xzf hashes-1.4.0.tgz -C hashes
    cd hashes/package && sha256sum esm/sha256.js LICENSE package.json
    # each hash must match the line for that file in HASHES.sha256

Repeat for the other five tarballs listed in SOURCES.md. The integrity string
is also shown by `npm view @noble/hashes@1.4.0 dist.integrity`.

## 3. Check that npm signed the releases and recorded where they were built

    mkdir check && cd check && npm init -y
    npm install --ignore-scripts @noble/hashes@1.4.0 @noble/curves@1.4.0 \
      @scure/base@1.1.7 @scure/bip39@1.3.0 @scure/bip32@1.4.0 @paulmillr/qr@0.3.0
    npm audit signatures

It should report verified registry signatures and verified attestations for
all six. The attestation (npm provenance) is a signed statement that the
package was built by GitHub Actions, in the library's own repository, from the
release tag and commit listed in SOURCES.md. You can read it at the
attestations link given for each library.

## 4. Tie the release back to the source code (strongest check)

The `.js` files in an npm release are built from the TypeScript source in the
repository. To check that the build matches the source:

    git clone https://github.com/paulmillr/noble-hashes
    cd noble-hashes
    git checkout 1.4.0
    git rev-parse HEAD        # must equal the commit in SOURCES.md
    git tag -v 1.4.0          # checks the author's signature on the tag, if it has one
    npm ci && npm run build
    sha256sum esm/sha256.js   # compare with HASHES.sha256

Repeat for each library with its own repository, tag and commit from SOURCES.md.
If a rebuilt file differs from the npm copy, that difference is worth reporting.

## 5. Check that the page uses only these files

Open `index.html`. The import map lists, for each library name, the exact file
under `external/` that the browser loads. `js/libraries.js` is the only file
that imports them. No file is fetched from anywhere else.
