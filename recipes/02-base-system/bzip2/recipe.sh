

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="bzip2"
VERSION="1.0.8"
SOURCE="bzip2-1.0.8.tar.gz"
MD5="67e051268d0c475ea773822f7500d0e5"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/bzip2-1.0.8"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" 
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
