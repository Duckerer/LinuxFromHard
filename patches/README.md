# Patches

Patch directory for sources. Patches are applied from this directory via
`lfh_patch "$PATCHES_DIR/.../file.patch"`.

## Structure

```
patches/
├── lfs-13.1/        patches recommended by LFS 13.1
│   └── <package>/   <short-description>-<version>.patch
└── lfh/             custom patches
    └── <package>/   <short-description>-<version>.patch
```

## Sources

- Official LFS patches: <https://www.linuxfromscratch.org/patches/downloads/>
- Chapter 3.4 patches:
  <https://www.linuxfromscratch.org/lfs/view/13.1-systemd/chapter03/patches.html>

## Rules

1. Use descriptive filenames: `fix-gcc-16-build.patch`, not `patch1.diff`.
2. State the reason and source of each patch in the recipe.
3. Recheck patches after updating a package version.
4. Apply patches through `lfh_patch "$PATCHES_DIR/.../file.patch"`, which runs
   `patch -Np1` and stops the build on failure.
