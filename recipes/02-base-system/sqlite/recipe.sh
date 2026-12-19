

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="sqlite"
VERSION="3530400"
SOURCE="sqlite-autoconf-3530400.tar.gz"
MD5="ee54db5a5b04e77d4883ce0c051a1eba"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/sqlite-autoconf-3530400"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --enable-fts5
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
