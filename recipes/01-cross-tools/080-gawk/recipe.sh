#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="gawk"
VERSION="5.4.1"
SOURCE="gawk-5.4.1.tar.xz"
MD5="d379c2110e7a3e15347dd5559a41ad64"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/gawk-5.4.1"
}

src_build() {
    ./configure --prefix="$LFS/tools" --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
