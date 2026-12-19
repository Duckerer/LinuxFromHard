#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="xz"
VERSION="5.8.3"
SOURCE="xz-5.8.3.tar.xz"
MD5="a02753f34e5546d20213b87f876a0933"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/xz-5.8.3"
}

src_build() {
    ./configure --prefix="$LFS/tools" --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
