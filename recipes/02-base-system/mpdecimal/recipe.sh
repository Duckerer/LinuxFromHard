

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="mpdecimal"
VERSION="4.0.1"
SOURCE="mpdecimal-4.0.1.tar.gz"
MD5="3d4412579b1edc1047efab151889cca9"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/mpdecimal-4.0.1"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
