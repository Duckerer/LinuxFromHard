

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="readline"
VERSION="8.3"
SOURCE="readline-8.3.tar.gz"
MD5="25a73bfb2a3ad7146c5e9d4408d9f6cd"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/readline-8.3"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
