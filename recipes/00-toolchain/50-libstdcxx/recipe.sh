#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="libstdcxx"
VERSION="16.2.0"
SOURCE="gcc-16.2.0.tar.xz"
MD5="19b777fb19ea4982731392481306f0d3"
PHASE="00-toolchain"
DEPS=(gcc glibc)
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    mkdir -p "$BUILD_WORK/gcc-16.2.0/build-cxx"
    cd "$BUILD_WORK/gcc-16.2.0/build-cxx"
}

src_build() {
    ../libstdc++-v3/configure \
        --host="$LFS_TGT" \
        --build="$(../config.guess)" \
        --prefix=/usr \
        --disable-multilib \
        --disable-nls \
        --disable-libstdcxx-pch \
        --with-gxx-include-dir="/tools/$LFS_TGT/include/c++/16.2.0"
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
