

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="expat"
VERSION="2.8.3"
SOURCE="expat-2.8.3.tar.xz"
MD5="1747f5a57b191f0373baeb5adc8078ca"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/expat-2.8.3"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --without-docbook
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
