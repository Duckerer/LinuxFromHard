#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="iproute2"
VERSION="7.1.0"
SOURCE="iproute2-7.1.0.tar.xz"
MD5="4f322144fb9a0877c5f9ef71b2f11180"
PHASE="02-base-system"
DEPS=()
JOBS=0
src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/iproute2-7.1.0"
}
src_build() {
    lfh_make CC="$LFS_TGT-gcc"
    lfh_make DESTDIR="$LFS" install
}
src_install() {
    :
}
