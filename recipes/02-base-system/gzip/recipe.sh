

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="gzip"
VERSION="1.14"
SOURCE="gzip-1.14.tar.xz"
MD5="4bf5a10f287501ee8e8ebe00ef62b2c2"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/gzip-1.14"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
