#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="openssl"
VERSION="4.0.1"
SOURCE="openssl-4.0.1.tar.gz"
MD5="07e316afe26b61e72206b81706b497bb"
PHASE="02-base-system"
DEPS=()
JOBS=0
src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/openssl-4.0.1"
}
src_build() {
    CC="$LFS_TGT-gcc" ./config --prefix=/usr --openssldir=/etc/ssl \
        --libdir=lib shared zlib linux-x86_64
    lfh_make
}
src_install() {
    lfh_make DESTDIR="$LFS" install
}
