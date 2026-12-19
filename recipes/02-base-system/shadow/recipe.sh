

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="shadow"
VERSION="4.20.2"
SOURCE="shadow-4.20.2.tar.xz"
MD5="f52e717bd330818c67bd57c897ec5a8e"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/shadow-4.20.2"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-shared --disable-nls --disable-logind --without-libpam
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
