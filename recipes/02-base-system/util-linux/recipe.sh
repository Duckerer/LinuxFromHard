

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="util-linux"
VERSION="2.42.2"
SOURCE="util-linux-2.42.2.tar.xz"
MD5="1d70131b70abda3dec3b37e282a20c96"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/util-linux-2.42.2"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-static --disable-nls --disable-wall --disable-tip --disable-makeinstall-chown --without-python --without-systemd --with-zlib --with-ncursesw
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
