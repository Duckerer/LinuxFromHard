#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="binutils-pass2"
VERSION="2.47"
SOURCE="binutils-2.47.tar.xz"
MD5="d772acfbd55a81644e9fe7b8189cd2a5"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    mkdir -p "$BUILD_WORK/binutils-2.47/build"
    cd "$BUILD_WORK/binutils-2.47/build"
}

src_build() {
    ../configure \
        --prefix="$LFS/tools" \
        --with-sysroot="$LFS" \
        --target="$LFS_TGT" \
        --disable-nls \
        --enable-gprofng=no \
        --disable-werror \
        --disable-multilib
    lfh_make
}

src_install() {
    lfh_make install


    lfh_make -C ld clean
    lfh_make -C ld LIB_PATH=/usr/lib:/lib
    cp -v ld/ld-new "$LFS/tools/bin"
}
