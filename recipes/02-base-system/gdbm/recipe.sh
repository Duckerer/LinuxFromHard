

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="gdbm"
VERSION="1.26"
SOURCE="gdbm-1.26.tar.gz"
MD5="aaa600665bc89e2febb3c7bd90679115"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/gdbm-1.26"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls --enable-libgdbm-compat
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
