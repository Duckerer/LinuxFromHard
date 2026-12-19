# Linux From Hard — Manual Installation

Default target: `/dev/sda`. For another target disk, replace it in all
commands and update `/dev/sda1` in the LFHC record.

> Commands below destroy data on the target disk.
> `/dev/sda` is the target virtual disk; `/dev/sr0` is the ISO.

## 0. Boot the Live ISO

On the host:

```bash
qemu-system-x86_64 -m 2048 -enable-kvm -cpu host \
  -cdrom iso/out/lfh-0.0.1-dev-x86_64.iso \
  -drive file=/tmp/lfh-target.img,format=raw,if=ide,index=0 \
  -boot d -nographic -serial mon:stdio
```

Exit QEMU: `Ctrl-A`, then `x`.

In the live shell:

```bash
cat /proc/partitions
cat /MANUAL_INSTALL.md
```

## 1. Disk and Image Geometry

```bash
TARGET=/dev/sda
ROOTFS=/live/rootfs.ext4.xz
PART_LBA=32768

DEVNAME=${TARGET##*/}
ROOT_BYTES=$(cat /live/rootfs.size)
ROOT_SECTORS=$(( ROOT_BYTES / 512 ))
DISK_SECTORS=$(cat "/sys/block/$DEVNAME/size")

echo "rootfs bytes  : $ROOT_BYTES"
echo "rootfs sectors: $ROOT_SECTORS"
echo "disk sectors  : $DISK_SECTORS"
```

Alignment check:

```bash
[ $(( ROOT_BYTES % 512 )) -eq 0 ] && echo ROOT_ALIGNED
```

Disk capacity check:

```bash
[ "$DISK_SECTORS" -gt $(( PART_LBA + ROOT_SECTORS )) ] && echo GEOMETRY_OK
```

Required markers: `ROOT_ALIGNED`, `GEOMETRY_OK`.

## 2. Wipe the Beginning of the Target Disk

Erase 16 MiB: MBR, stage2, LFHC record, stage3, and the beginning of the kernel.

```bash
dd if=/dev/zero of="$TARGET" bs=1M count=16 status=progress
sync
```

## 3. Build the MBR from Parts

Extract the first 446 bytes of the bootloader. The partition table and
`55 AA` signature are built separately.

```bash
dd if=/boot/stage1.bin of=/tmp/mbr_code.bin bs=1 count=446 status=none
[ "$(stat -c %s /tmp/mbr_code.bin)" -eq 446 ] && echo MBR_CODE_OK
```

32-bit little-endian helper:

```bash
le32() {
  local n=$1
  printf "$(printf '\\x%02x\\x%02x\\x%02x\\x%02x' \
    $((n & 255)) $(((n >> 8) & 255)) \
    $(((n >> 16) & 255)) $(((n >> 24) & 255)))"
}
```

Assemble the 512-byte sector:

- `0..445` — stage1 code;
- `446..461` — one partition entry (16 bytes);
- `462..509` — 48 zero bytes;
- `510..511` — signature `55 AA`.

```bash
{
  cat /tmp/mbr_code.bin
  printf '\x80\x00\x00\x00\x83\x00\x00\x00'
  le32 "$PART_LBA"
  le32 "$ROOT_SECTORS"
  dd if=/dev/zero bs=1 count=48 status=none
  printf '\x55\xaa'
} > /tmp/mbr.bin

[ "$(stat -c %s /tmp/mbr.bin)" -eq 512 ] && echo MBR_SIZE_OK
```

Partition entry check: `80 00 00 00 83 00 00 00`, followed by partition LBA
in little-endian (`00 80 00 00` for 32768), then partition size in
little-endian:

```bash
od -An -tx1 -j 446 -N 16 /tmp/mbr.bin
od -An -tx1 -j 510 -N 2 /tmp/mbr.bin
```

Expected output of the second command: `55 aa`.

Write the MBR to LBA 0:

```bash
dd if=/tmp/mbr.bin of="$TARGET" bs=512 seek=0 count=1 conv=notrunc
dd if="$TARGET" bs=512 count=1 status=none | od -An -tx1 -j 510 -N 2
```

## 4. LFHC Kernel Configuration Record (LBA 9)

512-byte sector format:

```
0..7     LFHC 01 48 00 00
8..23    root  (16 bytes, zero-padded)
24..31   opts  (8 bytes, zero-padded)
32..47   console (16 bytes, zero-padded)
48..79   init  (32 bytes, zero-padded)
80..83   kernel_lba (0 for HDD path)
84..87   zero
88       cd_flag (0 for HDD path)
89..511  zero
```

Create a zeroed buffer and write each field at its offset:

```bash
dd if=/dev/zero of=/tmp/lfhcfg.bin bs=512 count=1 status=none

printf 'LFHC\001\110\000\000' | dd of=/tmp/lfhcfg.bin bs=1 seek=0  conv=notrunc status=none
printf '/dev/sda1'          | dd of=/tmp/lfhcfg.bin bs=1 seek=8  conv=notrunc status=none
printf 'rw'                 | dd of=/tmp/lfhcfg.bin bs=1 seek=24 conv=notrunc status=none
printf 'ttyS0,115200'       | dd of=/tmp/lfhcfg.bin bs=1 seek=32 conv=notrunc status=none
printf '/usr/sbin/lfh-init' | dd of=/tmp/lfhcfg.bin bs=1 seek=48 conv=notrunc status=none
```

Checks:

```bash
[ "$(stat -c %s /tmp/lfhcfg.bin)" -eq 512 ] && echo CFG_SIZE_OK
od -An -tx1 -N 8 /tmp/lfhcfg.bin
od -An -tc -j 8 -N 16 /tmp/lfhcfg.bin
od -An -tu1 -j 88 -N 1 /tmp/lfhcfg.bin
```

Expected output: `4c 46 48 43 01 48 00 00`, `/dev/sda1`, `0`.

Write to LBA 9 and verify:

```bash
dd if=/tmp/lfhcfg.bin of="$TARGET" bs=512 seek=9 conv=notrunc
dd if="$TARGET" bs=512 skip=9 count=1 status=none | od -An -tx1 -N 8
```

## 5. Stage2, Stage3, and Kernel

Write at fixed LBAs:

```bash
dd if=/boot/stage2.bin   of="$TARGET" bs=512 seek=1  conv=notrunc
dd if=/boot/stage3.bin   of="$TARGET" bs=512 seek=16 conv=notrunc
dd if=/boot/vmlinuz-lfh  of="$TARGET" bs=512 seek=24 conv=notrunc
```

Byte-for-byte check of stage2 and stage3:

```bash
dd if="$TARGET" bs=512 skip=1 count=8 status=none \
  | head -c "$(stat -c %s /boot/stage2.bin)" \
  | cmp -s - /boot/stage2.bin && echo STAGE2_OK

dd if="$TARGET" bs=512 skip=16 count=8 status=none \
  | head -c "$(stat -c %s /boot/stage3.bin)" \
  | cmp -s - /boot/stage3.bin && echo STAGE3_OK
```

Kernel `HdrS` signature check at offset `0x202` (514):

```bash
dd if="$TARGET" bs=512 skip=24 count=2 status=none \
  | dd bs=1 skip=514 count=4 status=none \
  | od -An -tc
```

Expected output: `H d r S`.

Kernel/partition overlap check:

```bash
KERNEL_BYTES=$(stat -c %s /boot/vmlinuz-lfh)
KERNEL_SECTORS=$(( (KERNEL_BYTES + 511) / 512 ))
echo "kernel end LBA: $(( 24 + KERNEL_SECTORS )) (partition starts at $PART_LBA)"
[ $(( 24 + KERNEL_SECTORS )) -lt "$PART_LBA" ] && echo KERNEL_FITS
```

## 6. Root Filesystem in the Partition

Partition offset is 16 MiB:

```bash
ROOT_SEEK_MB=$(( PART_LBA * 512 / 1048576 ))
[ "$ROOT_SEEK_MB" -eq 16 ] && echo SEEK_OK

xz -dc "$ROOTFS" | dd of="$TARGET" bs=1M seek="$ROOT_SEEK_MB" conv=notrunc status=progress
sync
```

ext4 magic check (`53 EF`) at superblock offset 1024 + 56 from partition start:

```bash
dd if="$TARGET" bs=512 skip=$(( PART_LBA + 2 )) count=1 status=none \
  | od -An -tx1 -j 56 -N 2
```

Expected output: `53 ef`.

## 7. Mount the Partition via Loop Device

Calculate loop offset and size in bytes:

```bash
mkdir -p /tmp/mnt
LOOP=$(losetup -f)
LOOP_OFFSET=$(( PART_LBA * 512 ))
LOOP_SIZE=$(( ROOT_SECTORS * 512 ))

echo "loop=$LOOP offset=$LOOP_OFFSET size=$LOOP_SIZE"
losetup -o "$LOOP_OFFSET" --sizelimit "$LOOP_SIZE" "$LOOP" "$TARGET"
lfh-mount "$LOOP" /tmp/mnt ext4
```

Check the base rootfs:

```bash
cat /tmp/mnt/etc/passwd
```

The `lfh` entry is added in step 8.

## 8. Create Users and Passwords

Create `lfh` (uid/gid assigned automatically, home `/home/lfh`, shell `/bin/bash`):

```bash
lfh-useradd --root /tmp/mnt -s /bin/bash lfh
```

Set the root password (input is hidden and requested twice):

```bash
lfh-passwd --root /tmp/mnt root
```

Set the password for `lfh`:

```bash
lfh-passwd --root /tmp/mnt lfh
```

Checks:

```bash
cat /tmp/mnt/etc/passwd
cat /tmp/mnt/etc/group
awk -F: '{print $1, substr($2,1,6)}' /tmp/mnt/etc/shadow
ls -ldn /tmp/mnt/etc/shadow /tmp/mnt/home/lfh
```

Expected:

- `/etc/passwd` contains `lfh:x:1000:1000::/home/lfh:/bin/bash`;
- `/etc/group` contains `lfh:x:1000:`;
- `/etc/shadow` hashes for `root` and `lfh` start with `$lfh1$`;
- `/etc/shadow` is `-rw------- root root`;
- `/home/lfh` is owned by `1000:1000`.

## 9. Unmount, Detach Loop, Sync

```bash
lfh-umount /tmp/mnt
losetup -d "$LOOP"
sync
```

Final disk check:

```bash
dd if="$TARGET" bs=512 count=1 status=none | od -An -tx1 -j 510 -N 2
dd if="$TARGET" bs=512 skip=9 count=1 status=none | od -An -tx1 -N 4
```

Expected output: `55 aa` and `4c 46 48 43`.

## 10. Reboot and Login

```bash
lfh-reboot
```

Or exit QEMU (`Ctrl-A`, then `x`) and boot the installed disk without the ISO:

```bash
qemu-system-x86_64 -m 2048 -enable-kvm -cpu host \
  -drive file=/tmp/lfh-target.img,format=raw,if=ide,index=0 \
  -nographic -serial mon:stdio
```

Expected prompt:

```text
lfh login:
```

Log in as `lfh` with its password. Check:

```bash
id
pwd
```

Expected: `uid=1000(lfh) gid=1000(lfh)`, `/home/lfh`.

Privilege check:

```bash
sudo id
su -c id root
```

`sudo` requests the `lfh` password; `su` requests the `root` password.
Expected: `uid=0(root) gid=0(root) groups=0(root)`.

## Disk Map

```
LBA 0       MBR: stage1 (446) + partition entry (16) + zeros (48) + 55AA
LBA 1..8    stage2.bin
LBA 9       LFHC config (512 bytes)
LBA 16..23  stage3.bin
LBA 24..    vmlinuz-lfh
LBA 32768   ext4 rootfs / live/rootfs.ext4.xz (/dev/sda1)
```

## LFHC Map

```
offset  size  field
0       8     LFHC 01 48 00 00
8       16    root
24      8     opts
32      16    console
48      32    init
80      4     kernel_lba (HDD: 0)
84      4     zero
88      1     cd_flag (HDD: 0)
89      423   zero
```
