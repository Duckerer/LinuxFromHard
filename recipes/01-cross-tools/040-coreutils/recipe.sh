#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="coreutils"
VERSION="9.11"
SOURCE="coreutils-9.11.tar.xz"
MD5="e52e9857e4aa9ae38ef32f8ed6a27604"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/coreutils-9.11"
}

src_build() {
    FORCE_UNSAFE_CONFIGURE=1 ./configure --prefix="$LFS/tools" --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
