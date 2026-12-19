# Host System Setup

Host: Omarchy/Arch. The build runs inside a separate `$LFS` tree without
modifying the host system.

## 1. Check and Missing Packages

Run the check:

```bash
cd "/path/to/Linux From Hard"
./scripts/check-host.sh
```

The Arch package is named `texinfo`, while its executable is `makeinfo`
(also `texi2any`, `info`, `install-info`). `scripts/check-host.sh` checks
`makeinfo`. Recommended tools `squashfs-tools`, `qemu`, and `shellcheck` may
not be installed.

Install on Arch/Omarchy:

```bash
sudo pacman -Syu
sudo pacman -S texinfo gperf meson pigz xorriso squashfs-tools shellcheck
```

Verify again:

```bash
./scripts/check-host.sh
```

Host GCC 16.2.1 and binutils 2.47 correspond closely to LFS 13.1
(GCC 16.2.0, binutils 2.47).

## 2. Disk Space

Minimum: ~30 GB; recommended: 60–80 GB.

**Option A: separate partition**

```bash
lsblk -f
sudo fdisk /dev/sdX        # create partition, type 83
sudo mkfs.ext4 -L LFH_BUILD /dev/sdX3
sudo mkdir -p /mnt/lfh
sudo mount /dev/sdX3 /mnt/lfh
```

**Option B: directory on existing filesystem**

```bash
sudo mkdir -p /mnt/lfh
```

Add the mount to host `/etc/fstab` if the partition is permanent.

## 3. User `lfs`

```bash
sudo groupadd lfs
sudo useradd -s /bin/bash -g lfs -m -k /dev/null lfs
sudo passwd lfs

sudo chown -R lfs:lfs /mnt/lfh
sudo chown -R lfs:lfs "/path/to/Linux From Hard"
```

Project directory must be writable by `lfs` for logs and build files.
The `lfs` user does not need sudo.

## 4. Build Environment

`scripts/env.sh` defines the build environment:

```bash
export LFS=/mnt/lfh/rootfs
source "/path/to/Linux From Hard/scripts/env.sh"
echo "$LFS"
echo "$LFS_TGT"    # x86_64-lfh-linux-gnu
echo "$MAKEFLAGS"  # -j14
```

Create rootfs structure:

```bash
sudo -u lfs mkdir -pv "$LFS"/{bin,boot,etc,home,lib,lib64,media,mnt,opt,proc,root,run,sbin,srv,sys,tmp,usr,var,tools}
sudo -u lfs chmod 1777 "$LFS/tmp"
```

Merged-/usr symlinks are created later during configuration.

## 5. Source Download

```bash
cd "/path/to/Linux From Hard"
./scripts/fetch-sources.sh
```

The script reads `config/packages.conf`, downloads missing archives into
`sources/`, and verifies MD5. Total size is ~628 MB.

## 6. Checkpoint

Create a snapshot outside `$LFS`:

```bash
sudo -u lfs tar -C "$LFS" -cpf /mnt/lfh/snapshot-ch1.tar .
```

## 7. Constraints

- Do not run `make install` as root outside `$LFS`.
- Do not use host `$HOME` as build work directory.
- Do not install packages into `$LFS` before the designated phase.
- Do not put `$LFS/tools` into host `PATH`.
- Do not start a build if `$LFS` is empty or `/`.

## 8. Time Estimates

On 16 cores:

| Stage | Time |
| --- | --- |
| Source download | 5–20 min |
| Cross toolchain (chapter 5) | 30–60 min |
| Base system (chapter 6) | 1–3 h |
| Configuration and kernel (chapters 7–8) | 20–40 min |

GCC and glibc are the longest builds; `make -j14` reduces build time.
