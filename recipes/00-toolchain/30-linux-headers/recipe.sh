#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="linux-headers"
VERSION="7.1.8"
SOURCE="linux-7.1.8.tar.xz"
MD5="807584f564568b40162e9e4a72bf191f"
PHASE="00-toolchain"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/linux-7.1.8"
}

src_build() {
    make mrproper
    make headers
    find usr/include -type f ! -name '*.h' -delete
}

src_install() {
    mkdir -p "$LFS/usr"
    cp -rv usr/include "$LFS/usr/"
}
