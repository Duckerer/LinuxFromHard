#!/usr/bin/env bash




source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="package-name"
VERSION="0.0.0"
SOURCE="package-0.0.0.tar.xz"
MD5=""
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/${NAME}-${VERSION}"




}

src_build() {
    ./configure \
        --prefix=/usr \
        --disable-static

    lfh_make
}

src_install() {
    lfh_make install DESTDIR="$LFH_DESTDIR"
}

src_check() {


    :
}








