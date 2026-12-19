#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="gperf"
VERSION="3.3"
SOURCE="gperf-3.3.tar.gz"
MD5="31753b021ea78a21f154bf9eecb8b079"
PHASE="01-cross-tools"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/gperf-3.3"
}

src_build() {
    ./configure --prefix="$LFS/tools"
    lfh_make
}

src_install() {
    lfh_make install
}
