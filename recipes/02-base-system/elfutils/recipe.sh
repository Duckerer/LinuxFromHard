

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="elfutils"
VERSION="0.195"
SOURCE="elfutils-0.195.tar.bz2"
MD5="3e8ef51c43beceddbbb74879549cf72c"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/elfutils-0.195"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls --program-prefix= --with-zlib --with-lzma --without-bzlib --disable-libdebuginfod --disable-debuginfod --without-libarchive
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
