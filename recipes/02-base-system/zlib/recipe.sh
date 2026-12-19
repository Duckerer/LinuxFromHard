

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="zlib"
VERSION="1.3.2"
SOURCE="zlib-1.3.2.tar.gz"
MD5="a1e6c958597af3c67d162995a342138a"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/zlib-1.3.2"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
