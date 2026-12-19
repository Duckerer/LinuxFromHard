#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="libtool"
VERSION="2.6.2"
SOURCE="libtool-2.6.2.tar.xz"
MD5="87743862e6cabfb9e76651bc64e31e5c"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/libtool-2.6.2"
}

src_build() {
    ./configure --prefix="$LFS/tools" --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
