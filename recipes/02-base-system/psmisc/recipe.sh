

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="psmisc"
VERSION="23.7"
SOURCE="psmisc-23.7.tar.xz"
MD5="53eae841735189a896d614cba440eb10"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/psmisc-23.7"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" 
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
