# Linux From Hard Roadmap

Each phase ends with an artifact and a checkpoint (`$LFS` snapshot).

## Phase 0 — Foundation ✅

- [x] Repository structure
- [x] LFS 13.1-systemd versions config
- [x] Package list with URLs and MD5 (`config/packages.conf`)
- [x] Host check, source download, and recipe scaffold scripts
- [x] Architecture and manual installation design

## Phase 1 — Host and Isolation

- [ ] Install missing tools (`texinfo`, `xorriso`, `pigz`…) and run
  `./scripts/check-host.sh` without errors.
- [ ] Create user `lfs` and directory `$LFS` (`docs/HOST_SETUP.md`).
- [ ] Allocate a separate partition/disk for `$LFS` and mount it.
- [ ] Configure build environment (`LFS`, `LFS_TGT`, `MAKEFLAGS`).
- [ ] Download sources and verify MD5: `./scripts/fetch-sources.sh`.
- [ ] Check versions against security advisories.
- [ ] Checkpoint: `snapshot ch1` (empty rootfs + sources).

## Phase 2 — Cross Toolchain (book chapter 5)

- [ ] Pass 1: binutils, gcc, Linux API headers, glibc, libstdc++.
- [ ] Pass 1 (helper tools): m4, ncurses, bash, coreutils, diffutils, file,
      findutils, gawk, grep, gzip, make, patch, sed, tar, xz.
- [ ] Pass 2: binutils, gcc, libstdc++, gettext, bison, flex, libtool,
      gperf, elfutils, util-linux.
- [ ] Verify: `ldd`, `readelf`, `hello world` built by the cross compiler.
- [ ] Checkpoint: `snapshot ch2` (`/tools` complete).

## Phase 3 — Base System (chapter 6)

- [ ] Recipes for ~70 packages in dependency order (see `recipes/02-base-system/`).
- [ ] Each recipe logs to `build/logs/`, build runs in `build/`.
- [ ] MD5 and patch provenance checks.
- [ ] Checkpoint: `snapshot ch3`.

## Phase 4 — Configuration (chapters 7–8)

- [ ] `/etc`: fstab, hostname, hosts, resolv.conf, timezone, locale,
      `/etc/lfh/init.conf`, `nsswitch.conf`, `/etc/profile`.
- [ ] `lfh-init` (PID 1), `lfh-devd`, `lfh-svcs`.
- [ ] Users and groups.
- [ ] Kernel 7.1.8 with custom `.config`.
- [ ] `lfh-boot`: MBR in assembly + stage2/stage3 in C/ASM.
- [ ] Checkpoint: `snapshot ch4` (bootable system).

## Phase 5 — First Boot

- [ ] Boot the system (QEMU first, then hardware).
- [ ] Verify network, `lfh-init`, users, permissions, `sudo`/`su`.
- [ ] Verify `set +e` is removed from the pipeline.
- [ ] Fix the reference rootfs for the ISO.

## Phase 6 — Manual Installation

Guide: `docs/MANUAL_INSTALL.md`, on live ISO: `/MANUAL_INSTALL.md`.

- [x] Live ISO boots into root-shell `/bin/bash`.
- [x] Manual write of MBR, LFHC config, stage2/stage3, kernel, and `rootfs.ext4` with `dd`/`printf`.
- [ ] GPT layout via manual commands.
- [ ] UEFI bootloader variant.

## Phase 7 — Installation ISO

- [ ] `lfh-mkinitramfs`: cpio image builder from custom binaries.
- [ ] Kernel build with embedded or separate initramfs.
- [ ] `lfh-boot` for BIOS (MBR) and UEFI variant.
- [ ] `xorriso`: hybrid ISO build.
- [ ] ISO checksum verification.
- [ ] ISO boot in QEMU and installation to a virtual disk.

## Phase 8 — Package Manager `pain` and BLFS

- [ ] Package format: `name-version-release~pain.x86_64.pkg.tar.zst`.
- [ ] `pain`: install/remove/query/verify, installed file database.
- [ ] System rebuild through custom recipes.
- [ ] BLFS: network, Xorg/Wayland, desktop environment.
- [ ] Package mirror/repository.

## Phase 9 — Release and Support

- [ ] Distribution versioning, CHANGELOG.
- [ ] Reproducible build (`SOURCE_DATE_EPOCH`).
- [ ] User and developer documentation.
- [ ] Test bench, bug tracking, security advisory handling.
- [ ] Publish ISO and sources.

---

## Principles

1. System components are built from sources; installation is performed manually with commands.
2. Every step is reproducible and verifiable.
3. External build tools (xorriso, etc.) are documented explicitly.
