#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="flex"
VERSION="2.6.4"
SOURCE="flex-2.6.4.tar.gz"
MD5="2882e3179748cc9f9c23ec593d6adc8d"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/flex-2.6.4"
}

src_build() {
    ./configure --prefix="$LFS/tools" --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
