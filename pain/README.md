# pain — package manager

Static C/ASM binary without libc, with a custom `_start` and direct syscalls.

## Commands

```
pain [--root=PATH] list
pain [--root=PATH] info <name-version>
pain [--root=PATH] verify <name-version>
pain [--root=PATH] install <stage-dir>
pain [--root=PATH] remove <name-version>
```

Package format in a staging directory:

```
stage/
├── PKGINFO     name=... / version=... / file=/path (one per line)
└── usr/...     files
```

On `install`, files are copied to `<root>`, CRC32 is calculated, and database
entries are written:

```
<root>/var/lib/pain/pkgs/<name>-<version>/
├── PKGINFO
└── MTREE       <crc32hex>  /path
```

`verify` recalculates CRC32 and reports `OK` or `MISMATCH`.
`remove` deletes files listed by `file=` and removes the database entry.

## Build

```bash
make CC=x86_64-lfh-linux-gnu-gcc
make test
```

`--root=` allows testing without modifying the real system, for example
`--root=/tmp/pain-test`.
