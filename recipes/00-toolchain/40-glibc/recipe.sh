#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="glibc"
VERSION="2.44"
SOURCE="glibc-2.44.tar.xz"
MD5="7677da43ef759c68e005f5d4c37986a6"
PHASE="00-toolchain"
DEPS=(binutils gcc linux-headers)
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/$NAME-$VERSION"



    lfh_patch "$PATCHES_DIR/lfs-13.1/glibc/glibc-fhs-1.patch"
    lfh_patch "$PATCHES_DIR/lfs-13.1/glibc/glibc-2.44-upstream_fixes-1.patch"


    if [[ "$TARGET_ARCH" == "x86_64" ]]; then
        mkdir -p "$LFS/lib64"
        ln -sfv ../usr/lib/ld-linux-x86-64.so.2 "$LFS/lib64"
        ln -sfv ../usr/lib/ld-linux-x86-64.so.2 "$LFS/lib64/ld-lsb-x86-64.so.3"
    fi

    rm -rf build
    mkdir -p build
    cd build
    echo "rootsbindir=/usr/sbin" > configparms
}

src_build() {


    CXX= ../configure \
        --prefix=/usr \
        --host="$LFS_TGT" \
        --build="$(../scripts/config.guess)" \
        --disable-nscd \
        libc_cv_slibdir=/usr/lib \
        --enable-kernel=5.10
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install


    sed '/RTLDLIST=/s@/usr@@g' -i "$LFS/usr/bin/ldd"
}
