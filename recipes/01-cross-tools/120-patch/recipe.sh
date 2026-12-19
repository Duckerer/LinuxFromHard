#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="patch"
VERSION="2.8"
SOURCE="patch-2.8.tar.xz"
MD5="149327a021d41c8f88d034eab41c039f"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/patch-2.8"
}

src_build() {
    ./configure --prefix="$LFS/tools"
    lfh_make
}

src_install() {
    lfh_make install
}
