#!/usr/bin/env bash



set -euo pipefail
source "$(dirname "$0")/env.sh"

QEMU="${QEMU:-$LFH_WORKROOT/qemu-local/usr/bin/qemu-system-x86_64}"
IMG="$LFH_WORKROOT/test-disk.img"
TIMEOUT="${TIMEOUT:-30}"

[[ -x "$QEMU" ]] || { echo "No QEMU: $QEMU" >&2; exit 1; }
[[ -f "$LFS/boot/vmlinuz-lfh" ]] || { echo "No kernel" >&2; exit 1; }


truncate -s 4G "$IMG"
mke2fs -q -F -t ext4 -d "$LFS" -L LFH_ROOT "$IMG"

exec timeout "$TIMEOUT" "$QEMU" \
  -m 2048 \
  -kernel "$LFS/boot/vmlinuz-lfh" \
  -append 'root=/dev/sda rw console=ttyS0 init=/usr/sbin/lfh-init' \
  -drive file="$IMG",format=raw,if=ide,index=0 \
  -nographic -serial mon:stdio
