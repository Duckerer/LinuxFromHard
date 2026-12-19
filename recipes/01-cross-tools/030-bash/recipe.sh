#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="bash"
VERSION="5.3"
SOURCE="bash-5.3.tar.gz"
MD5="977c8c0c5ae6309191e7768e28ebc951"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/bash-5.3"
}

src_build() {
    ./configure --prefix="$LFS/tools" --without-bash-malloc --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
