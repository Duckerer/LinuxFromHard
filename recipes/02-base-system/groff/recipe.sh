

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="groff"
VERSION="1.24.1"
SOURCE="groff-1.24.1.tar.gz"
MD5="d9d996af3d05ebab934380be708ea584"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/groff-1.24.1"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls --with-uchardet=no --without-x --without-urw-fonts
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
