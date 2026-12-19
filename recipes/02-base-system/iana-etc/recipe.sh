#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="iana-etc"
VERSION="20260805"
SOURCE="iana-etc-20260805.tar.gz"
MD5="f6d2619cfac3a68f91392e28fe4067c3"
PHASE="02-base-system"
DEPS=()
JOBS=0
src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/iana-etc-20260805"
}
src_build() {
    cp -v services protocols "$LFS/etc/"
}
src_install() {
    :
}
