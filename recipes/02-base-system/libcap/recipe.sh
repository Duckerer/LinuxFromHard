

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="libcap"
VERSION="2.78"
SOURCE="libcap-2.78.tar.xz"
MD5="0ff11419aa4813c0a0f84fe67bf3b39e"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/libcap-2.78"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" prefix=/usr lib=lib
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
