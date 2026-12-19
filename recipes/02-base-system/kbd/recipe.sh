

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="kbd"
VERSION="2.10.0"
SOURCE="kbd-2.10.0.tar.xz"
MD5="77ff950dfa4c34fdf41125547bfa831a"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/kbd-2.10.0"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls --without-pam
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
