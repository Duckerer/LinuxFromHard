

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="lz4"
VERSION="1.10.0"
SOURCE="lz4-1.10.0.tar.gz"
MD5="dead9f5f1966d9ae56e1e32761e4e675"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/lz4-1.10.0"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" 
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
