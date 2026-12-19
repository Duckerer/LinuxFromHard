

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="findutils"
VERSION="4.11.0"
SOURCE="findutils-4.11.0.tar.xz"
MD5="512c6875ed84034dca240c4bc9380b96"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/findutils-4.11.0"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
