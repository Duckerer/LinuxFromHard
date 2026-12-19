

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="gettext"
VERSION="1.0"
SOURCE="gettext-1.0.tar.xz"
MD5="dc8b2911535929cec1e263706b0a13a1"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/gettext-1.0"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
