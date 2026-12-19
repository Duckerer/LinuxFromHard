# Target System Architecture

Composition, boot chain, and manual installation of the target system.

## 1. Base stack (LFS 13.1 sources, custom system components)

| Component | Version | Note |
| --- | --- | --- |
| Linux kernel | 7.1.8 | drivers |
| glibc | 2.44 | system libc built from sources |
| GCC / libstdc++ | 16.2.0 | cross and native builds |
| binutils | 2.47 | assembler and linker |
| `lfh-boot` | custom | bootloader: MBR in ASM + stage2/stage3 in C/ASM |
| `lfh-init` | custom | PID 1 |
| `lfh-devd` / `lfh-svcs` | custom | /dev and services |
| `lfh-login` / `lfh-useradd` / `lfh-passwd` | custom | users, passwords, login, uid/gid switch |
| Installation | manual | live ISO + `dd`/`printf` commands |
| `pain` | custom | package manager |
| Python | 3.14.7 | build tooling dependency |

Target triplet: `x86_64-lfh-linux-gnu` (formed as
`$(uname -m)-lfh-linux-gnu` in `scripts/env.sh`).

## 1.1. Implementation language

First-party code is C and x86-64 assembly. Python, Rust, Go, and scripting
engines are not used in system components. Bash is used for `make`, recipes,
and ISO build scripts.

## 2. Filesystem

Merged-/usr layout (as in LFS >= 11):

```
/ -> /usr
/bin -> usr/bin
/sbin -> usr/bin
/lib -> usr/lib
/lib64 -> usr/lib
```

### Disk layout

Current layout: MBR, one Linux partition (`0x83`) starting at LBA 32768 with
size equal to `rootfs.ext4`. GPT and UEFI are not implemented.

## 3. Boot chain

```
BIOS
        │
        ▼
lfh-boot stage1: 512 bytes, MBR, x86-16 assembly
        │  INT 13h AH=42h reads stage2 from LBA 1..8
        ▼
lfh-boot stage2: C/ASM in real mode at 0x8000
        │  searches for LFHC record (HDD: LBA 9; CD: LBA 5),
        │  reads stage3 (HDD: LBA 16..23; CD: LBA 9),
        │  HDD path: passes control to stage3,
        │  CD path: reads kernel via BIOS and copies it to high memory
        ▼
lfh-boot stage3: ATA PIO (HDD path), boot_params/e820, cmdline from LFHC
        │  custom PML4/PDPT/PD (4KiB, identity 0..128MB) and GDT,
        │  EFER.LME + CR4.PAE + CR0.PG, switch to long mode,
        │  jump to kernel+0x200 with RSI=boot_params
        │  vmlinuz-7.1.8-lfh, initramfs is not used
        ▼
/usr/sbin/lfh-init (custom static PID 1)
        │  mounts proc/sys/dev/run/tmp/var/log, reads /etc/lfh/init.conf
        ▼
lfh-devd / lfh-logd / lfh-svcs / lfh-login -> shell
```

initramfs is not used. Rootfs drivers are built into the kernel. Kernel
parameters are stored in the binary LFHC record: `root=`, `opts`, `console=`,
`init=`. Custom utilities `lfh-cat`, `lfh-ls`, `lfh-ip`, `lfh-ping` and the
multicall binary `lfh-core` use direct syscalls without libc.

### Disk layout

```
LBA 0      stage1.bin (MBR)
LBA 1..8   stage2.bin
LBA 9      LFHC config record
LBA 16..23 stage3.bin
LBA 24..   vmlinuz-lfh
LBA 32768  ext4 rootfs (/dev/sda1)
```

Live ISO uses El Torito: stage1 is loaded by BIOS, stage2 is in the ISO system
area at offset 2048, config at 5×2048, stage3 at 9×2048; the kernel is
appended to the end of the ISO and the live root is the ISO9660 filesystem
(`root=/dev/sr0`).

## 4. Build model

### Layer isolation

1. **Host** — tools and sources.
2. **`$LFS/tools`** — cross toolchain used during build.
3. **`$LFS` (rootfs)** — target system built in chroot.
4. **live ISO** — ISO9660 image with rootfs and `/live/rootfs.ext4` for manual installation.

Layers are separated by `LFS`, `LFS_TGT`, and `PATH` in `scripts/env.sh`.

### Reproducibility

- All versions and URLs are fixed in `config/packages.conf`.
- MD5 is verified before unpacking.
- `SOURCE_DATE_EPOCH` is fixed for release builds.
- Each build writes a log to `build/logs/<phase>-<name>.log`.
- Patches are stored in `patches/` and applied explicitly by name.

## 5. Manual installation

Live ISO boots into a root `/bin/bash` shell. The ISO contains
`/live/rootfs.ext4`, bootloader, kernel, and `/MANUAL_INSTALL.md`.
Installation to disk uses commands:

- `dd` writes `stage1.bin` to MBR;
- `printf`/`tr` build the LFHC kernel configuration record;
- `printf`/`dd` write the partition entry (LBA 32768, size from `stat`);
- `dd` writes stage2/stage3, kernel, and `rootfs.ext4`;
- `sync`, then reboot.

Guide: [MANUAL_INSTALL.md](MANUAL_INSTALL.md).

## 6. Components

| Component | Implementation |
| --- | --- |
| Cross toolchain | GCC, glibc, binutils in two passes |
| Bootloader | MBR + stage2/stage3, BIOS INT 13h, long mode, ATA PIO |
| Installation | manual, commands for MBR, LFHC, LBA, and ext4 image |
| Init and services | `lfh-init`, `lfh-devd`, `lfh-logd`, `lfh-svcs` |
| Users | `lfh-useradd`, `lfh-passwd`, `lfh-login`, `lfh-sudo`/`su` |
| Packages | LFHPKG01 format, file database, CRC32 |
| Build | fixed versions, MD5, logs, `SOURCE_DATE_EPOCH` |

## 7. Limitations

- Boot: BIOS/MBR. GPT and UEFI are not implemented.
- Base system is built as bootstrap-rootfs.
- Binary packages from other distributions are not used inside rootfs
  (except host build helper utilities).
