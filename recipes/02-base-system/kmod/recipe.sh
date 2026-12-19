

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="kmod"
VERSION="34.2"
SOURCE="kmod-34.2.tar.xz"
MD5="36f2cc483745e81ede3406fa55e1065a"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/kmod-34.2"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls --with-zlib
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
