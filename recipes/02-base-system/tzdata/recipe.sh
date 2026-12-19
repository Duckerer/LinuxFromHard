#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="tzdata"
VERSION="0"
SOURCE="tzdata2026c.tar.gz"
MD5="bff7174205cefab793e3b24271ef2f45"
PHASE="02-base-system"
DEPS=()
JOBS=0
src_prepare() {
    lfh_unpack "$SOURCE"
    cd "$BUILD_WORK"
    touch tzselect.ksh
}
src_build() {
    lfh_make
}
src_install() {
    lfh_make DESTDIR="$LFS" install
}
