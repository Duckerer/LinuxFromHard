#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="gcc"
VERSION="16.2.0"
SOURCE="gcc-16.2.0.tar.xz"
MD5="19b777fb19ea4982731392481306f0d3"
PHASE="00-toolchain"
DEPS=(binutils gmp mpfr mpc)
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE"  "$MD5"
    lfh_unpack "gmp-6.3.0.tar.xz"  "956dc04e864001a9c22429f761f2c283"
    lfh_unpack "mpfr-4.2.2.tar.xz" "7c32c39b8b6e3ae85f25156228156061"
    lfh_unpack "mpc-1.4.1.tar.xz"  "40c5fba305125279ea46041160e81daf"

    cd "$BUILD_WORK/$NAME-$VERSION"
    rm -rf gmp mpfr mpc
    mv ../gmp-6.3.0 gmp
    mv ../mpfr-4.2.2 mpfr
    mv ../mpc-1.4.1 mpc


    sed -e '/m64=/s/lib64/lib/' -i.orig gcc/config/i386/t-linux64

    rm -rf build
    mkdir -p build
    cd build
}

src_build() {
    ../configure \
        --target="$LFS_TGT" \
        --prefix="$LFS/tools" \
        --with-glibc-version=2.44 \
        --with-sysroot="$LFS" \
        --with-newlib \
        --without-headers \
        --enable-default-pie \
        --enable-default-ssp \
        --disable-fixincludes \
        --disable-nls \
        --disable-shared \
        --disable-multilib \
        --disable-threads \
        --disable-libatomic \
        --disable-libgomp \
        --disable-libquadmath \
        --disable-libssp \
        --disable-libvtv \
        --disable-libstdcxx \
        --enable-languages=c,c++
    lfh_make
}

src_install() {
    lfh_make install


    local incdir
    incdir="$("$LFS_TGT-gcc" -print-file-name=include)"
    cat ../gcc/limitx.h ../gcc/glimits.h ../gcc/limity.h > "$incdir/limits.h"
}
