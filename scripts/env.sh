#!/usr/bin/env bash






set -uo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

source "$PROJECT_ROOT/config/build.conf"


LFS="${LFS:-$LFS_PARENT/rootfs}"
LFS="${LFS%/}"


if [[ -n "${LFH_IN_CHROOT:-}" && ( -z "$LFS" || "$LFS" == "/" ) ]]; then
  LFS=""
elif [[ -z "$LFS" || "$LFS" == "/" ]]; then
  printf '\033[0;31m[FATAL]\033[0m LFS is empty or /. Set LFS=/mnt/lfh/rootfs\n' >&2
  return 1 2>/dev/null || exit 1
fi


LFS_TGT="${TARGET_ARCH}-${TARGET_VENDOR}-${TARGET_OS}"


SOURCES_DIR="$LFH_WORKROOT/sources"
BUILD_DIR="$LFH_WORKROOT"
BUILD_WORK="$LFH_WORKROOT/work"

LOGS_DIR="$PROJECT_ROOT/build/logs"


if [[ -n "${LFH_IN_CHROOT:-}" ]]; then
    SOURCES_DIR="/sources"
    BUILD_DIR="/build"
    BUILD_WORK="/build/work"
fi
PATCHES_DIR="$PROJECT_ROOT/patches"
RECIPES_DIR="$PROJECT_ROOT/recipes"


LFH_DESTDIR="${LFH_DESTDIR:-$LFS}"


MAKEFLAGS="${MAKEFLAGS:--j${MAKEFLAGS_JOBS}}"


CFLAGS="${CFLAGS:--O2 -pipe -fstack-protector-strong -fno-plt}"
CXXFLAGS="${CXXFLAGS:-$CFLAGS}"
LDFLAGS="${LDFLAGS:--Wl,-O1,--sort-common,--as-needed,-z,relro,-z,now}"


export PATH="$LFS/tools/bin:$PATH"

export PROJECT_ROOT LFH_WORKROOT LFS LFS_TGT SOURCES_DIR BUILD_DIR BUILD_WORK LOGS_DIR
export PATCHES_DIR RECIPES_DIR LFH_DESTDIR MAKEFLAGS CFLAGS CXXFLAGS LDFLAGS





lfh_log() {
  printf '[lfh] %s\n' "$*"
  if [[ -n "${LOGFILE:-}" ]]; then
    printf '[lfh] %s\n' "$*" >> "$LOGFILE"
  fi
}

lfh_die() {
  printf '\033[0;31m[ERROR]\033[0m %s\n' "$*" >&2
  if [[ -n "${LOGFILE:-}" ]]; then
    printf '[ERROR] %s\n' "$*" >> "$LOGFILE"
  fi
  exit 1
}



lfh_unpack() {
  local file="${1:?need archive name}" expected="${2:-}"
  local path="$SOURCES_DIR/$file"

  [[ -f "$path" ]] || lfh_die "source not found: $path"

  if [[ -n "$expected" ]]; then
    local actual
    actual="$(md5sum "$path" | awk '{print $1}')"
    if [[ "$actual" != "$expected" ]]; then
      lfh_die "MD5 mismatch for $file: $actual (expected $expected)"
    fi
  fi

  mkdir -p "$BUILD_WORK"



  local top=""
  case "$file" in
    *.tar.*) top="${file%.tar.*}" ;;
    *.tgz)   top="${file%.tgz}" ;;
    *.zip)   top="${file%.zip}" ;;
  esac
  if [[ -n "$top" && -d "$BUILD_WORK/$top" ]]; then
    rm -rf "$BUILD_WORK/$top"
  fi

  tar --no-same-owner -xf "$path" -C "$BUILD_WORK"
  lfh_log "unpacked $file"
}


lfh_patch() {
  local patch="${1:?need patch path}"
  [[ -f "$patch" ]] || lfh_die "patch not found: $patch"
  lfh_log "applying patch $patch"
  patch -Np1 -i "$patch" || lfh_die "patch failed to apply: $patch"
}


lfh_make() {
  local jobs="${JOBS:-0}"
  if [[ "$jobs" -gt 0 ]]; then
    make -j"$jobs" "$@"
  else
    make "$@"
  fi
}


lfh_snapshot() {
  local tag="${1:?need tag}"
  local dir="$LFS_PARENT/snapshots"
  mkdir -p "$dir"
  local out="$dir/${tag}-$(date +%Y%m%d-%H%M%S).tar"
  lfh_log "creating snapshot $out"
  tar -C "$LFS" -cpf "$out" .
}


lfh_print_env() {
  cat <<EOF
PROJECT_ROOT = $PROJECT_ROOT
LFS          = $LFS
LFS_TGT      = $LFS_TGT
SOURCES      = $SOURCES_DIR
BUILD_WORK   = $BUILD_WORK
LOGS_DIR     = $LOGS_DIR
MAKEFLAGS    = $MAKEFLAGS
CFLAGS       = $CFLAGS
EOF
}
