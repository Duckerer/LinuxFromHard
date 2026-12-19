

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="inetutils"
VERSION="2.8"
SOURCE="inetutils-2.8.tar.gz"
MD5="f0f9ad13045a67da9c882148f9efae6b"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/inetutils-2.8"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls --disable-ftp --disable-telnet --disable-rsh --disable-talk --disable-nslookup
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
