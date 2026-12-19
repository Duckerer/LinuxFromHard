

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="e2fsprogs"
VERSION="1.47.4"
SOURCE="e2fsprogs-1.47.4.tar.gz"
MD5="733a93bc688314834ff2d10530ff4dc4"
PHASE="02-base-system"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/e2fsprogs-1.47.4"
}

src_build() {
    CC="$LFS_TGT-gcc" CXX="$LFS_TGT-g++" \
        ./configure --prefix=/usr --host="$LFS_TGT" --enable-elf-shlibs --disable-nls --disable-uuidd --disable-fsck --enable-libuuid --enable-libblkid --disable-fuse2fs --without-fuse3
    lfh_make
}

src_install() {
    lfh_make DESTDIR="$LFS" install
}
