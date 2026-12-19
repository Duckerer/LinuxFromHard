

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="coreutils"
VERSION="9.11"
SOURCE="coreutils-9.11.tar.xz"
MD5="e52e9857e4aa9ae38ef32f8ed6a27604"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/coreutils-9.11"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
