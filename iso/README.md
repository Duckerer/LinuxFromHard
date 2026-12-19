# ISO Build

Details: [docs/ISO_BUILD.md](../docs/ISO_BUILD.md).

## Structure

```
iso/
├── README.md        this file
├── root/            ISO tree (boot, live, rootfs, MANUAL_INSTALL.md)
└── out/             ISO and checksums (not in git)
```

## Steps

1. Update rootfs: `./scripts/install-own.sh`.
2. Build ISO: `./scripts/build-iso.sh`.
3. Verify `iso/out/lfh-0.0.1-dev-x86_64.iso.sha256`.
4. Test ISO boot and installation in QEMU.
