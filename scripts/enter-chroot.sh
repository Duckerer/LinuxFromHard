#!/usr/bin/env bash








set -euo pipefail
source "$(dirname "$0")/env.sh"

PROOT="${PROOT_BIN:-$LFH_WORKROOT/proot-src/src/proot}"
if [[ ! -x "$PROOT" ]]; then
    echo "No proot: $PROOT" >&2
    echo "Build it: git clone --depth 1 https://github.com/termux/proot.git $LFH_WORKROOT/proot-src" >&2
    echo "          cd $LFH_WORKROOT/proot-src/src && make LOADER_CFLAGS='-fno-pie -ffreestanding -fno-asynchronous-unwind-tables -fno-unwind-tables'" >&2
    exit 1
fi

if (( $# == 0 )); then
    set -- /tools/bin/bash --login
fi

exec "$PROOT" \
    -0 \
    -r "$LFS" \
    -b /dev/null:/dev/null \
    -b /dev/zero:/dev/zero \
    -b /dev/random:/dev/random \
    -b /dev/urandom:/dev/urandom \
    -b "$SOURCES_DIR:/sources" \
    -b "$PROJECT_ROOT:/lfh" \
    /tools/bin/env -i \
        HOME=/root \
        TERM="${TERM:-linux}" \
        PATH=/bin:/usr/bin:/sbin:/usr/sbin:/tools/bin \
        LD_LIBRARY_PATH=/tools/lib:/usr/lib \
        LFH_IN_CHROOT=1 \
        LFS=/ \
        "$@"
