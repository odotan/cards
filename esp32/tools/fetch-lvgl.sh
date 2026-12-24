#!/bin/sh
# Fetches LVGL (graphics library, MIT licence) at one exact commit and checks it.
# Too big to keep in this repo (about 19 MB of source), so it is fetched, never trusted blindly:
# git checks the commit id, and this script checks the SHA-256 of every source file against
# external/LVGL-v9.2.2.sha256, made from the same commit.
set -eu
cd "$(dirname "$0")/.."
TAG=v9.2.2
COMMIT=7f07a129e8d77f4984fff8e623fd5be18ff42e74
DEST=components/lvgl
if [ ! -d "$DEST/.git" ]; then
  git clone --quiet --depth 1 --branch "$TAG" https://github.com/lvgl/lvgl "$DEST"
fi
HEAD=$(git -C "$DEST" rev-parse HEAD)
[ "$HEAD" = "$COMMIT" ] || { echo "LVGL is at $HEAD, expected $COMMIT"; exit 1; }
(cd "$DEST" && sha256sum --quiet -c ../../external/LVGL-v9.2.2.sha256)
echo "LVGL $TAG ($COMMIT) fetched and checked."
