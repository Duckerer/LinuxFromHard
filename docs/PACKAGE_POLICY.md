# Package Policy and Recipe Contract

Package build pipeline: each package can be rebuilt separately through a recipe
in `recipes/`.

## 1. Naming

Recipes are stored at `recipes/<phase>/<name>/recipe.sh`, where `<phase>`:

| Directory | Stage |
| --- | --- |
| `00-toolchain` | cross toolchain, pass 1 (chapter 5) |
| `01-cross-tools` | helper utilities and pass 2 |
| `02-base-system` | base system in chroot (chapter 6) |
| `03-final-system` | configuration, kernel, `lfh-boot` (chapters 7–8) |

Recipe name matches the package name in `config/packages.conf`.

## 2. Recipe contract

A recipe is a bash script that sources `scripts/env.sh` and implements four
functions:

```bash
#!/usr/bin/env bash
source "$(dirname "$0")/../../scripts/env.sh"

NAME="zlib"
VERSION="1.3.2"
SOURCE="zlib-1.3.2.tar.gz"
MD5="a1e6c958597af3c67d162995a342138a"
PHASE="02-base-system"
DEPS=(glibc)
JOBS=1

src_prepare() {
    lfh_unpack "$SOURCE" "$MD5"
    cd "$BUILD_WORK/$NAME-$VERSION"
}

src_build() {
    ./configure --prefix=/usr
    lfh_make
}

src_install() {
    lfh_make install DESTDIR="$LFH_DESTDIR"
}

src_check() {
    lfh_make check
}
```

Helper functions defined in `scripts/env.sh` / `build-package.sh`:

| Function | Purpose |
| --- | --- |
| `lfh_unpack <file> <md5>` | verify MD5 and unpack into `$BUILD_WORK` |
| `lfh_patch <path>` | `patch -Np1` with result check |
| `lfh_make [args...]` | `make` with `-j` and log output to `$LOGS_DIR` |
| `lfh_log <msg>` | write message to package log |
| `lfh_die <msg>` | exit with error (code != 0) |
| `lfh_snapshot <tag>` | create `$LFS` snapshot (checkpoint) |

## 3. Rules

1. `make install` is performed only through `$LFH_DESTDIR`.
2. Source and build paths come from `env.sh`.
3. Patches are applied only from `patches/` via `lfh_patch`.
4. Errors stop the build: `set -euo pipefail` is enabled everywhere.
5. Each recipe writes a log to `$LOGS_DIR/$PHASE-$NAME.log`.
6. Package version is fixed in `packages.conf`; version updates require
   MD5 recalculation and a CHANGELOG entry.

## 4. Build flags

Base flags from `env.sh`:

```bash
export CFLAGS="-O2 -pipe -fstack-protector-strong -fno-plt"
export CXXFLAGS="$CFLAGS"
export LDFLAGS="-Wl,-O1,--sort-common,--as-needed,-z,relro,-z,now"
```

Cross stages add `--target=$LFS_TGT` and `--with-sysroot=$LFS`.
Final system uses native flags without sysroot.

`-O2` and fixed options provide reproducible builds; `-O3` and
`-march=native` are not used.

## 5. Patches

- Book patches: `patches/lfs-13.1/<package>/`.
- Custom patches: `patches/lfh/<package>/`.
- Filename: `<short-description>-<version>.patch`.
- Recipe notes the reason and source of each patch.
- Recheck patches after updating a package version.

## 6. Checksums

MD5 values are stored in `config/packages.conf` and checked by `fetch-sources.sh`.
If an MD5 mismatch occurs:

1. Do not overwrite the file immediately.
2. Check security advisories in case the version changed due to a vulnerability.
3. If it is a legitimate upstream update, update the version and MD5 in the config.
4. Record the reason in CHANGELOG.

For critical packages (glibc, gcc, openssl, kernel), upstream SHA256 can be
checked additionally.

## 7. Adding a package (from BLFS)

Checklist:

- [ ] Add a line to `config/packages.conf` (name|version|URL|MD5).
- [ ] Check license compatibility with ISO distribution.
- [ ] Choose phase and create `recipes/<phase>/<name>/recipe.sh`.
- [ ] Set `DEPS` and `JOBS`.
- [ ] Add patches if required.
- [ ] Account for the package in the manual `/live/rootfs.ext4` layout
      (see `docs/MANUAL_INSTALL.md`).
- [ ] Rebuild reference rootfs and ISO.
- [ ] Update documentation and CHANGELOG.

## 8. Package Manager `pain`

Package layout:

```
zlib-1.3.2-1~pain.x86_64.pkg.tar.zst
```

Contents:

```
.pain/
├── .PKGINFO        # name, version, release, arch, deps, size
├── .BUILDINFO      # flags, date, recipe, source hash
├── .MTREE          # hashes and attributes of all files
├── .INSTALL        # optional post-install hooks
└── usr/...         # payload
```

`pain` supports: `list`, `info`, `verify`, `remove`, `check`,
`install <stage-dir|packet.lfhp>`, `seal <stage-dir> <out.lfhp>`.
`seal` builds binary package `LFHPKG01`: open header, CRC32, and
`@PKGINFO` + `file=...` records with lengths and data. Only `pain` reads the
package. Dependencies are not resolved automatically; a missing dependency
prints `[pain] unmet dependency: <name> -- install it manually`.
