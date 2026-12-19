#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/env.sh"

ISO_ROOT="$PROJECT_ROOT/iso/root"
ISO_OUT="$PROJECT_ROOT/iso/out"
BOOT_SRC="$PROJECT_ROOT/bootloader"
KERNEL="$LFS/boot/vmlinuz-lfh"

mkdir -p "$ISO_OUT"
rm -rf "$ISO_ROOT"
mkdir -p "$ISO_ROOT"/{boot,etc/lfh,live,usr/bin,usr/sbin,usr/lib,usr/share/terminfo/l,usr/share/terminfo/x,lib64,dev,proc,sys,run,tmp,var/log,var/tmp,home,root}
chmod 1777 "$ISO_ROOT/tmp" "$ISO_ROOT/var/tmp"

ln -s usr/bin "$ISO_ROOT/bin"
ln -s usr/sbin "$ISO_ROOT/sbin"
ln -s usr/lib "$ISO_ROOT/lib"
ln -s ../usr/lib/ld-linux-x86-64.so.2 "$ISO_ROOT/lib64/ld-linux-x86-64.so.2"

for b in bash cat stat dd tr od head cmp sync mkdir ls wc gawk xz; do
  cp -L "$LFS/usr/bin/$b" "$ISO_ROOT/usr/bin/$b"
done
ln -s gawk "$ISO_ROOT/usr/bin/awk"
cp -L "$LFS/usr/sbin/losetup" "$ISO_ROOT/usr/sbin/losetup"

for l in libc.so.6 libm.so.6 libncursesw.so.6 libsmartcols.so.1 liblzma.so.5 ld-linux-x86-64.so.2; do
  cp -L "$LFS/usr/lib/$l" "$ISO_ROOT/usr/lib/$l"
done
cp "$LFS/etc/ld.so.cache" "$ISO_ROOT/etc/ld.so.cache"
cp "$LFS/etc/ld.so.conf" "$ISO_ROOT/etc/ld.so.conf"
cp "$LFS/usr/share/terminfo/l/linux" "$ISO_ROOT/usr/share/terminfo/l/linux"
cp -L "$LFS/usr/share/terminfo/x/xterm" "$ISO_ROOT/usr/share/terminfo/x/xterm" 2>/dev/null || true
cp -L "$LFS/usr/share/terminfo/x/xterm-256color" "$ISO_ROOT/usr/share/terminfo/x/xterm-256color" 2>/dev/null || true

for b in lfh-init lfh-devd lfh-logd lfh-svcs; do
  cp "$LFS/usr/sbin/$b" "$ISO_ROOT/usr/sbin/$b"
done
cp "$LFS/usr/bin/lfh-core" "$ISO_ROOT/usr/bin/lfh-core"
for a in echo cat true false pwd env sleep uname hostname mkdir rmdir rm cp mv touch ln chmod chown head tail wc sort uniq grep seq id whoami yes tty clear mount umount df free uptime sync reboot poweroff basename dirname useradd passwd login; do
  ln -s lfh-core "$ISO_ROOT/usr/bin/lfh-$a"
done

cp "$BOOT_SRC/stage1.bin" "$BOOT_SRC/stage2.bin" "$BOOT_SRC/stage3.bin" "$ISO_ROOT/boot/"
cp "$KERNEL" "$ISO_ROOT/boot/vmlinuz-lfh"
cat > "$ISO_ROOT/boot/lfh.cfg" <<'EOF'
root=/dev/sda1
opts=rw
console=ttyS0,115200
init=/usr/sbin/lfh-init
EOF

ROOT_STAGE="$PROJECT_ROOT/build/rootfs-root"
rm -rf "$ROOT_STAGE"
mkdir -p "$ROOT_STAGE"
tar -C "$LFS" --exclude=./tools -cf - . | tar -C "$ROOT_STAGE" -xpf -
chmod 4755 "$ROOT_STAGE/usr/bin/lfh-sudo"

ROOT_IMG="$PROJECT_ROOT/build/rootfs.ext4"
rm -f "$ROOT_IMG"
truncate -s 1G "$ROOT_IMG"
fakeroot -- mke2fs -q -F -t ext4 -d "$ROOT_STAGE" -L LFH_ROOT "$ROOT_IMG"
rm -rf "$ROOT_STAGE"

ROOT_XZ="$ISO_ROOT/live/rootfs.ext4.xz"
rm -f "$ROOT_XZ"
xz -T0 -6 -c "$ROOT_IMG" > "$ROOT_XZ"
stat -c %s "$ROOT_IMG" > "$ISO_ROOT/live/rootfs.size"
rm -f "$ROOT_IMG"

cat > "$ISO_ROOT/etc/lfh/init.conf" <<'EOF'
devd=/usr/sbin/lfh-devd
logd=/usr/sbin/lfh-logd
svcs=/usr/sbin/lfh-svcs
EOF

cat > "$ISO_ROOT/etc/lfh/services" <<'EOF'
getty=/bin/bash
EOF

cp "$PROJECT_ROOT/docs/MANUAL_INSTALL.md" "$ISO_ROOT/MANUAL_INSTALL.md"
printf '%s\n' "Linux From Hard $DISTRO_VERSION" > "$ISO_ROOT/lfh-version"

IMAGE="$ISO_OUT/lfh-${DISTRO_VERSION}-x86_64.iso"
rm -f "$IMAGE"
xorriso -as mkisofs \
    -iso-level 3 \
    -volid "$ISO_LABEL" \
    -publisher "Linux From Hard" \
    -appid "Linux From Hard manual install" \
    -joliet -rock \
    -eltorito-boot boot/stage1.bin \
    -no-emul-boot -boot-load-size 1 \
    -o "$IMAGE" "$ISO_ROOT" >/dev/null 2>&1

dd if="$BOOT_SRC/stage2.bin" of="$IMAGE" bs=1 seek=2048 conv=notrunc status=none
dd if="$BOOT_SRC/stage3.bin" of="$IMAGE" bs=1 seek=$((9 * 2048)) conv=notrunc status=none

SIZE="$(stat -c %s "$IMAGE")"
PAD=$(( (2048 - (SIZE % 2048)) % 2048 ))
if (( PAD > 0 )); then
  truncate -s $((SIZE + PAD)) "$IMAGE"
fi
K_LBA=$(( $(stat -c %s "$IMAGE") / 2048 ))
cat "$KERNEL" >> "$IMAGE"
ENDSZ="$(stat -c %s "$IMAGE")"
ENDPAD=$(( (2048 - (ENDSZ % 2048)) % 2048 ))
if (( ENDPAD > 0 )); then
  truncate -s $((ENDSZ + ENDPAD)) "$IMAGE"
fi

CFG_TMP="$ISO_OUT/.bootcfg.tmp"
{
  printf 'LFHC\x01\x48\x00\x00'
  printf '/dev/sr0\x00\x00\x00\x00\x00\x00\x00\x00'
  printf 'ro\x00\x00\x00\x00\x00\x00'
  printf 'ttyS0,115200\x00\x00\x00\x00'
  printf '/usr/sbin/lfh-init\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00'
  printf "$(printf '\\x%02x\\x%02x\\x%02x\\x%02x' $((K_LBA & 255)) $(((K_LBA >> 8) & 255)) $(((K_LBA >> 16) & 255)) $(((K_LBA >> 24) & 255)))"
  printf '\x00\x00\x00\x00'
  printf '\x01\x00\x00\x00'
  printf '\x00\x00\x00\x00'
} > "$CFG_TMP"
dd if="$CFG_TMP" of="$IMAGE" bs=1 seek=$((5 * 2048)) conv=notrunc status=none
rm -f "$CFG_TMP"

( cd "$ISO_OUT" && sha256sum "$(basename "$IMAGE")" > "$(basename "$IMAGE").sha256" )

echo "ISO ready: $IMAGE"
ls -lh "$IMAGE"
