#!/usr/bin/env bash
source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"
NAME="ncurses"
VERSION="6.6"
SOURCE="ncurses-6.6.tar.gz"
MD5="dd45bf6854430af403452a7a6a40652c"
PHASE="02-base-system"
DEPS=()
JOBS=0
unset TERMINFO TERMINFO_DIRS
src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/ncurses-6.6"
}
src_build() {
    CC="$LFS_TGT-gcc" ./configure --prefix=/usr --host="$LFS_TGT" \
        --with-shared --without-debug --enable-widec --disable-nls
    lfh_make
}
src_install() {
    lfh_make DESTDIR="$LFS" install
    cd "$LFS/usr/lib"
    ln -sfn libncursesw.so libncurses.so
    ln -sfn libncursesw.so libtinfo.so
}
