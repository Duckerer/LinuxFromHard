#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="libpipeline"
VERSION="1.5.8"
SOURCE="libpipeline-1.5.8.tar.gz"
MD5="17ac6969b2015386bcb5d278a08a40b5"
PHASE="02-base-system"
DEPS=()
JOBS=0
src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/libpipeline-1.5.8"
}
src_build() {
    CC="$LFS_TGT-gcc" ./configure --prefix=/usr --host="$LFS_TGT" --disable-static
    lfh_make
}
src_install() {
    lfh_make DESTDIR="$LFS" install
}
