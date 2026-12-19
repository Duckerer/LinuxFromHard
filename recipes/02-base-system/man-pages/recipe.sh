#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="man-pages"
VERSION="0"
SOURCE="man-pages-6.18.tar.xz"
MD5="44915a91e4a28161dc421636a193fb3a"
PHASE="02-base-system"
DEPS=()
JOBS=0
src_prepare() {
    lfh_unpack "$SOURCE"
    cd "$BUILD_WORK/man-pages-6.18"
}
src_build() {
    :
}
src_install() {
    lfh_make -R DESTDIR="$LFS" install
}
