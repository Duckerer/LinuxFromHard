#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="tar"
VERSION="1.35"
SOURCE="tar-1.35.tar.xz"
MD5="a2d8042658cfd8ea939e6d911eaf4152"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/tar-1.35"
}

src_build() {


    FORCE_UNSAFE_CONFIGURE=1 ./configure --prefix="$LFS/tools" --disable-nls --disable-acl
    lfh_make
}

src_install() {
    lfh_make install
}
