

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="attr"
VERSION="2.6.0"
SOURCE="attr-2.6.0.tar.gz"
MD5="910a09c3ae0a211569d180586371cf7e"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/attr-2.6.0"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
