

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="pcre2"
VERSION="10.47"
SOURCE="pcre2-10.47.tar.bz2"
MD5="aded5840ab5a7d772dd4e16fc294b665"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/pcre2-10.47"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls --enable-pcre2-16 --enable-pcre2-32
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
