

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="vim"
VERSION="9.2.1025"
SOURCE="vim-9.2.1025.tar.gz"
MD5="060c9c0d7e2bdb5e5d80daad596cae02"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/vim-9.2.1025"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --with-features=huge --disable-nls --disable-gui --without-x --without-wayland --disable-selinux
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
