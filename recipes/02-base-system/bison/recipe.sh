

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="bison"
VERSION="3.8.2"
SOURCE="bison-3.8.2.tar.xz"
MD5="c28f119f405a2304ff0a7ccdcc629713"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/bison-3.8.2"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
