

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="bc"
VERSION="7.0.3"
SOURCE="bc-7.0.3.tar.xz"
MD5="ad4db5a0eb4fdbb3f6813be4b6b3da74"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/bc-7.0.3"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" 
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
