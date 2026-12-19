

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="libffi"
VERSION="3.8.0"
SOURCE="libffi-3.8.0.tar.gz"
MD5="96fe46f2a7bb82559b35a268a2c000ba"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/libffi-3.8.0"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
