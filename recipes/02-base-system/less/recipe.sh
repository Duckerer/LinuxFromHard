

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="less"
VERSION="704"
SOURCE="less-704.tar.gz"
MD5="c4c9eea5b1862783b078c67ca67c9185"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/less-704"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" 
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
