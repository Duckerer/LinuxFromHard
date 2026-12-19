

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="libxcrypt"
VERSION="4.5.2"
SOURCE="libxcrypt-4.5.2.tar.xz"
MD5="25e888919ddcd153a07daa95224fa436"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/libxcrypt-4.5.2"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --enable-hashes=all --enable-obsolete-api=no
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
