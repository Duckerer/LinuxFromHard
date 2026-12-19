

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="tar"
VERSION="1.35"
SOURCE="tar-1.35.tar.xz"
MD5="a2d8042658cfd8ea939e6d911eaf4152"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/tar-1.35"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --disable-nls --disable-acl
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
