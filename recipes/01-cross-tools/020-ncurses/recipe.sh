#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="ncurses"
VERSION="6.6"
SOURCE="ncurses-6.6.tar.gz"
MD5="dd45bf6854430af403452a7a6a40652c"
PHASE="01-cross-tools"
DEPS=()
JOBS=0



unset TERMINFO TERMINFO_DIRS

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/ncurses-6.6"
}

src_build() {
    ./configure --prefix="$LFS/tools" --with-shared --without-debug --without-ada --enable-overwrite --with-build-cc=gcc --disable-nls
    lfh_make
}

src_install() {
    lfh_make install
}
