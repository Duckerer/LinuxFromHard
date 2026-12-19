# Building the Installation ISO

ISO is a live system with the kernel, bootloader, and root shell. Installation
is performed manually with commands from `docs/MANUAL_INSTALL.md`
(on the ISO: `/MANUAL_INSTALL.md`).

## 1. ISO boot layout

ISO boots via El Torito (BIOS). The following data is patched into the image:

```
offset 2048      stage2.bin (CD LBA 1)
offset 5*2048    LFHC config record (root=/dev/sr0, opts=ro, console=ttyS0, init=...)
offset 9*2048    stage3.bin (CD LBA 9)
end of ISO       vmlinuz-lfh (LBA stored in config at offset 80)
```

`stage1.bin` is loaded by BIOS as the El Torito boot image and reads stage2
from LBA 1 (CD sectors are 2048 bytes). stage2 reads config, stage3, and the
kernel via INT 13h, copies the kernel above 1 MiB through protected mode, and
transfers control to stage3. stage3 skips ATA (config flag) and starts Linux
in long mode.

The live root is the ISO9660 image with Rock Ridge (`root=/dev/sr0`). It
contains a minimal live userland (bash, coreutils, util-linux, xz, own static
tools), `/live/rootfs.ext4.xz` (compressed ext4 image used for manual disk
installation), `/live/rootfs.size` (uncompressed image size), `/boot/*`, and
`/MANUAL_INSTALL.md`.

## 2. Boot process

`lfh-init` mounts `proc/sys/devtmpfs` and tmpfs on `/run`, `/tmp`, `/var/log`,
then starts `lfh-devd`, `lfh-logd`, `lfh-svcs`. `lfh-svcs` starts `/bin/bash`
on the serial port.

Installation commands: `cat /proc/partitions`, `dd`, `printf`, `tr`, `od`,
`head`, `cmp`, `awk`, `losetup`, `xz`, `sync`, `lfh-reboot`.

## 3. Build

```bash
./scripts/install-own.sh      # update lfh-* binaries in rootfs
./scripts/build-iso.sh        # build iso/root and ISO + sha256
```

## 4. QEMU test

```bash
qemu-img create -f raw /tmp/lfh-target.img 3G
qemu-system-x86_64 -m 2048 -enable-kvm -cpu host \
  -cdrom iso/out/lfh-0.0.1-dev-x86_64.iso \
  -drive file=/tmp/lfh-target.img,format=raw,if=ide,index=0 \
  -boot d -nographic -serial mon:stdio
```

Run the commands from `/MANUAL_INSTALL.md` inside the live shell, then
`lfh-reboot`. After that, `/tmp/lfh-target.img` boots without the ISO:
`lfh-init` → `lfh-svcs` → `lfh-login` → user shell.

## 5. Checklist

- [x] ISO boots via custom stage1/stage2/stage3.
- [x] Live `/bin/bash` shell is available on serial.
- [x] Manual commands from `MANUAL_INSTALL.md` install the system to disk.
- [x] Installed system boots without ISO.
- [x] `sha256sum` verified against `.sha256`.
