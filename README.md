# Linux From Hard

> Install me if you can LOL xD

Distribution based on LFS 13.1 sources with custom system components.
Technical prefix: `lfh`.

| Component | Instead of | Our implementation |
| --- | --- | --- |
| Bootloader | GRUB | `lfh-boot` (MBR in ASM + stage2/stage3 in C/ASM) |
| Init / PID 1 | systemd | `lfh-init` |
| /dev manager | udev | `lfh-devd` |
| Kernel log | journald | `lfh-logd` |
| Services | systemd units | `lfh-svcs` |
| Installation | Calamares etc. | manual commands (`docs/MANUAL_INSTALL.md`) |
| Package manager | pacman/apt | `pain` |
| User utilities | coreutils etc. | `lfh-core` + `lfh-sh`/`lfh-ls`/`lfh-cat`/`lfh-ip`/`lfh-ping` + `sudo`/`su` |
| libc | glibc wrappers | `lfhlibc` (minimal, direct syscalls) |

External component: Linux kernel (drivers).

## Rules

- First-party code is written in C and x86-64 assembly. Bash is used for
  `make`, recipes, and ISO build scripts.
- User interface is text-based: terminal, no X11/Wayland/GTK/Qt.
- C/ASM files contain one comment: the pancake recipe in `bootloader/stage1.S`.
  All other C/ASM files have no comments.

## Status

| Stage | Status |
| --- | --- |
| Structure, configs, documentation | ✅ |
| Installation | ✅ manual `dd`/`printf`/`od` commands |
| Cross toolchain (glibc/gcc/binutils) | ✅ pass 1 + pass 2 built |
| Kernel 7.1.8 with custom `.config` | ✅ |
| Custom bootloader `lfh-boot` | ✅ MBR → stage2 → stage3 (ATA PIO + long mode) → Linux; CD/El Torito loads kernel via BIOS/PM |
| Custom init `lfh-init` | ✅ PID 1, `lfh-devd`, `lfh-logd`, `lfh-svcs`, shell |
| Custom user system | ✅ `lfh-useradd`, `lfh-passwd`, `lfh-login`, `lfh-sudo`/`sudo`, `lfh-su`/`su` (setuid, uid/gid, `$lfh1$` hashes) |
| Custom utilities `lfh-core` | ✅ ~40 applets: echo/cat/cp/mv/rm/ls/grep/wc/sort/df/free/mount/id/… |
| Custom utilities `lfh-sh`/`lfh-cat`/`lfh-ls`/`lfh-ip`/`lfh-ping` | ✅ direct syscalls, no libc |
| Booting in QEMU | ✅ from written disk, without `-kernel` |
| Live ISO boot | ✅ ISO9660 root, `/bin/bash` root shell on serial port |
| Install from ISO to disk | ✅ manual commands from `MANUAL_INSTALL.md`, installed disk boots to `lfh-sh` |
| Base system (bootstrap-rootfs) | ⚠️ built; phase 02 recipes fixed |
| `pain` (C/ASM, no libc) | ✅ list/info/verify/install/seal/check |
| Installation ISO | ✅ `iso/out/lfh-0.0.1-dev-x86_64.iso` (~133 MB) |

## Quick start

```bash
cd "/path/to/Linux From Hard"
./scripts/check-host.sh
./scripts/fetch-sources.sh                 # 82+ archives, MD5 verified
./scripts/install-own.sh                   # build and install custom components into rootfs
./scripts/build-iso.sh                     # build live ISO
```

`$LFS` defaults to `$HOME/Projects/lfh-work/rootfs`.

Live ISO boots into a root shell. Installation uses manual `dd`, `printf`,
`tr`, and `od` commands. Guide: [`docs/MANUAL_INSTALL.md`](docs/MANUAL_INSTALL.md),
also available on ISO as `/MANUAL_INSTALL.md`.

```bash
qemu-img create -f raw /tmp/lfh-target.img 3G
qemu-system-x86_64 -m 2048 -enable-kvm -cpu host \
  -cdrom iso/out/lfh-0.0.1-dev-x86_64.iso \
  -drive file=/tmp/lfh-target.img,format=raw,if=ide,index=0 \
  -boot d -nographic -serial mon:stdio
```

## Boot layout

Disk layout (512-byte LBAs):

```
LBA 0      stage1.bin (MBR, 512 bytes, ASM)
LBA 1..8   stage2.bin (C/ASM, real mode)
LBA 9      LFHC config record (root/opts/console/init, 512 bytes)
LBA 16..23 stage3.bin (C/ASM, long mode, boot_params/e820)
LBA 24..   vmlinuz-lfh (bzImage)
LBA 32768  ext4 rootfs (/dev/sda1)
```

For CD/El Torito: stage2 is at ISO system area offset 2048, config at
5×2048, stage3 at 9×2048; the kernel is appended to the end of the ISO and
its LBA is written into the config record. Stage2 reads and copies the kernel
to high memory through protected mode. Live root is the ISO9660 image itself
(`root=/dev/sr0`).

## Structure

```
.
├── config/          build.conf, packages.conf
├── docs/            architecture, build, manual install, ISO, roadmap
├── scripts/         env, checks, downloads, recipe runner, ISO build
├── recipes/         00-toolchain … 03-final-system
├── bootloader/      lfh-boot: stage1.S (MBR, ASM), stage2/stage3 (C/ASM)
├── init/            lfh-init, lfh-devd, lfh-logd, lfh-svcs, lfh-sh, utilities
├── userland/        lfh-core: utilities, login, passwords
├── privileged/      lfh-sudo/su: setuid-root helper (C, no libc)
├── pain/            package manager (C/ASM, no libc)
├── libc/            lfhlibc: minimal libc with direct syscalls
├── iso/             live ISO build
├── patches/         LFS patches and custom patches
├── sources/         source archives (not in git)
└── build/           objects, logs, rootfs (not in git)
```

## Links

- LFS 13.1: <https://www.linuxfromscratch.org/lfs/view/13.1-systemd/>
- Advisories: <https://www.linuxfromscratch.org/lfs/advisories/>
- Patches: <https://www.linuxfromscratch.org/patches/downloads/>
