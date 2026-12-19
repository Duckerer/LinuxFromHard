#!/usr/bin/env bash

source "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="linux"
VERSION="7.1.8"
SOURCE="linux-7.1.8.tar.xz"
MD5="807584f564568b40162e9e4a72bf191f"
PHASE="03-final-system"
DEPS=()
JOBS=0

export ARCH=x86_64
unset CROSS_COMPILE

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/linux-7.1.8"
    make mrproper
    make defconfig


    cat >> .config <<'EOF'
CONFIG_DEVTMPFS=y
CONFIG_DEVTMPFS_MOUNT=y
CONFIG_DEV_KMSG=y
CONFIG_TMPFS=y
CONFIG_SQUASHFS=y
CONFIG_BLK_DEV_LOOP=y
CONFIG_EXT4_FS=y
CONFIG_VT=y
CONFIG_VT_CONSOLE=y
CONFIG_SERIAL_8250=y
CONFIG_SERIAL_8250_CONSOLE=y
CONFIG_NETDEVICES=y
CONFIG_E1000=y
CONFIG_VIRTIO_NET=y
CONFIG_VIRTIO_BLK=y
CONFIG_ATA=y
CONFIG_SATA_AHCI=y
CONFIG_USB=y
CONFIG_USB_XHCI_HCD=y
CONFIG_USB_STORAGE=y
CONFIG_FB=y
CONFIG_FB_VESA=y
CONFIG_FRAMEBUFFER_CONSOLE=y
EOF
    make olddefconfig
}

src_build() {
    lfh_make
}

src_install() {
    lfh_make INSTALL_MOD_PATH="$LFS" modules_install
    mkdir -p "$LFS/boot"
    cp -v arch/x86/boot/bzImage "$LFS/boot/vmlinuz-lfh"
    cp -v System.map "$LFS/boot/System.map-lfh" 2>/dev/null || true
}
