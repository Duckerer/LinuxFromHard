#!/usr/bin/env bash


set -euo pipefail
source "$(dirname "$0")/env.sh"

for d in sources lfh proc sys dev run; do
    mkdir -p "$LFS/$d"
done

try_mount() {
    if ! "$@" 2>/dev/null; then
        echo "[chroot] failed to mount: $*" >&2
    fi
}

try_mount mount --bind "$SOURCES_DIR" "$LFS/sources"
try_mount mount --bind "$PROJECT_ROOT" "$LFS/lfh"
try_mount mount --bind /proc "$LFS/proc"
try_mount mount --bind /sys  "$LFS/sys"
try_mount mount --bind /dev  "$LFS/dev"
try_mount mount --bind /run  "$LFS/run"



cp -L /usr/lib/libcap.so.2 "$LFS/tools/lib/" 2>/dev/null || true

if (( $# == 0 )); then
    set -- /tools/bin/bash --login
fi

exec chroot "$LFS" /tools/bin/env -i \
    HOME=/root \
    TERM="${TERM:-linux}" \
    PATH=/bin:/usr/bin:/sbin:/usr/sbin:/tools/bin \
    LD_LIBRARY_PATH=/tools/lib:/usr/lib \
    LFH_IN_CHROOT=1 \
    LFS=/ \
    "$@"
