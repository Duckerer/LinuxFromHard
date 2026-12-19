# Build Flow

Map of LFS book chapters to the project build pipeline. Recipes live in
`recipes/`, logs in `build/logs/`, unpacked sources in `build/work/`.

## 0. Environment

Scripts start with:

```bash
source "$(dirname "$0")/env.sh"
```

`env.sh` defines:

- `LFS` — target system root;
- `LFS_TGT` — cross-compiler triplet;
- `MAKEFLAGS=-j14`;
- `SOURCES_DIR`, `BUILD_DIR`, `LOGS_DIR`;
- optimization/hardening flags.

If `LFS` is empty or `/`, the build stops immediately.

## 1. Chapter 5 — Cross Toolchain

Built from user `lfs` on the host with prefix `$LFS/tools`.

### Pass 1

| # | Package | Purpose |
| --- | --- | --- |
| 1 | binutils | assembler and linker for cross target |
| 2 | gcc | cross compiler (C only) |
| 3 | Linux API headers | headers for glibc |
| 4 | glibc | system libc |
| 5 | libstdc++ | C++ runtime for cross compiler |

Key options: `--with-sysroot=$LFS`, `--target=$LFS_TGT`, `--disable-nls`,
`--disable-multilib`. Kernel header path is passed via `CPPFLAGS`.

### Helper utilities

m4, ncurses, bash, coreutils, diffutils, file, findutils, gawk, grep, gzip,
make, patch, sed, tar, xz. Built with `--prefix=$LFS/tools`.

### Pass 2

binutils, gcc (`--with-native-system-header-dir=/include`,
`--enable-languages=c,c++`), libstdc++, gettext, bison, flex, libtool, gperf,
elfutils, util-linux.

Checkpoint: build a `hello world` with the cross compiler and verify
`file a.out` reports `x86_64-lfh-linux-gnu`.

## 2. Chapter 6 — Base System

Built in chroot as `root` inside rootfs:

```bash
sudo chroot "$LFS" /tools/bin/env -i \
  HOME=/root TERM="$TERM" PS1='\u:\w\$ ' \
  PATH=/bin:/usr/bin:/sbin:/usr/sbin:/tools/bin \
  /tools/bin/bash --login +h
```

Packages install into `/usr`.

Build order groups:

1. Foundation: linux headers, man-pages, glibc, libxcrypt, zlib, zstd, bzip2,
   xz, file, gettext, libffi, ncurses, readline, openssl, pcre2.
2. Languages: Perl, Python 3.14 + modules (flit-core, packaging, markupsafe,
   jinja2, setuptools, wheel).
3. User utilities: coreutils, diffutils, gawk, findutils, grep, gzip, make,
   patch, sed, tar, bash, bc, binutils (native), bison, flex, groff, less, m4,
   man-db, pkgconf, texinfo, vim.
4. System services: attr, acl, libcap, shadow, e2fsprogs, kmod, libpipeline,
   procps, psmisc, util-linux, elfutils, iproute2, inetutils, kbd, lz4,
   mpdecimal, sqlite, tcl, expect, dejagnu. systemd, udev, and dbus are not
   built; their functions are provided by `lfh-init`, `lfh-devd`, `lfh-svcs`.
5. Bootloader: `lfh-boot`.

Recipe order: unpack → apply patches → `configure` → `make` → `make check`
(where required) → `make install` → log.

## 3. Chapter 7 — System Configuration

Created manually or by custom scripts:

- `/etc/fstab`;
- `/etc/hostname`, `/etc/hosts`, `/etc/resolv.conf`;
- `/etc/localtime`, `/etc/timezone`;
- `/etc/locale.conf`, `/etc/locale.gen`, `/etc/inputrc`, `/etc/profile`;
- `/etc/passwd`, `/etc/group`, `/etc/shadow`;
- `/etc/lfh/init.conf` — service list for `lfh-init`;
- `/etc/sysctl.d`, `/etc/lfh/rules.d`, `/etc/tmpfiles.d`.

Merged-/usr symlinks: `/bin -> usr/bin`, `/sbin -> usr/bin`,
`/lib -> usr/lib`, `/lib64 -> usr/lib`, created after packages are installed.

## 4. Chapter 8 — Kernel and Bootloader

- Kernel `.config`: `make defconfig` plus custom options (GPT, EFI, ext4/btrfs,
  squashfs, loop, tmpfs, cgroups, namespaces, network stack).
- `make -j14` and `make modules_install`.
- `lfh-boot`: `stage1.bin` (MBR), `stage2.bin`, `stage3.bin` built in
  `bootloader/`; written to disk manually with commands from `MANUAL_INSTALL.md`.
- NVRAM registration: `efibootmgr` on the host when UEFI support is added.

## 5. Chapter 9 — First Boot

QEMU first, then hardware:

```bash
qemu-system-x86_64 -m 4096 -enable-kvm \
  -drive file=lfs-disk.qcow2,format=qcow2 \
  -bios /usr/share/ovmf/x64/OVMF.fd
```

Checks:

- `uname -a`, `ldd --version`, `/usr/sbin/lfh-init` runs as PID 1;
- service state via `lfh-svcs`;
- network: `lfh-ip addr`, `lfh-ping`;
- users, permissions, locale, time.

## 6. Logging and Rollback

Each recipe writes `build/logs/<phase>-<name>.log`. On error:

1. Read the tail of the log.
2. Remove unpacked source (`rm -rf build/work/<name>`).
3. Fix the recipe or patch.
4. Rebuild only that package.

Snapshots after chapters 5, 6, and 8 allow rollback without full rebuild.

## 7. Common Errors

| Symptom | Cause | Fix |
| --- | --- | --- |
| `cannot find -lc` | wrong `--target`/`sysroot` | verify `LFS_TGT` and `LFS` |
| `%` expansions in `sed` fail | GNU vs host `sed` | use `/tools/bin/sed` |
| `makeinfo` not found | `texinfo` missing | install host `texinfo` |
| build fills `/tmp` | tmpfs size limit | set `TMPDIR` to disk |
| `make -j` breaks package | Makefile race | set `JOBS=1` in recipe |
| chroot: `/tools/bin/bash: No such file` | wrong `$LFS` | see section 0 |
