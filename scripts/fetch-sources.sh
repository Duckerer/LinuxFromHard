#!/usr/bin/env bash








set -euo pipefail
source "$(dirname "$0")/env.sh"

RED=$'\033[0;31m'; GREEN=$'\033[0;32m'; YELLOW=$'\033[1;33m'; NC=$'\033[0m'

CONF="$PROJECT_ROOT/config/packages.conf"


MIRROR_LFS="https://ftp.lfs-matrix.net/pub/lfs/lfs-packages/13.1"
CHECK_ONLY=0
FORCE=0
ONLY_PACKAGE=""

while (( $# )); do
  case "$1" in
    --check-only) CHECK_ONLY=1 ;;
    --force)      FORCE=1 ;;
    --package)    shift; ONLY_PACKAGE="${1:?}" ;;
    -h|--help)    sed -n '2,8p' "$0"; exit 0 ;;
    *) printf 'Unknown argument: %s\n' "$1" >&2; exit 2 ;;
  esac
  shift
done

mkdir -p "$SOURCES_DIR" "$LOGS_DIR"

total=0
ok=0
missing=0
badmd5=0
downloaded=0
failed_dl=0



download_one() {
  local url="$1" dest="$2" tmp="$2.part" attempt mirror
  mirror="$MIRROR_LFS/${url##*/}"
  for candidate in "$url" "$mirror"; do
    for attempt in 1 2; do
      if wget --tries=2 --timeout=30 --progress=dot:giga -O "$tmp" "$candidate"; then
        mv "$tmp" "$dest"
        return 0
      fi
      rm -f "$tmp"
    done
  done
  return 1
}

printf 'Source: %s\nDirectory: %s\n\n' "$CONF" "$SOURCES_DIR"

while IFS='|' read -r name version url md5 || [[ -n "$name" ]]; do

  [[ -z "$name" || "$name" == \#* ]] && continue

  name="${name//[[:space:]]/}"
  version="${version//[[:space:]]/}"
  url="${url//[[:space:]]/}"
  md5="${md5//[[:space:]]/}"

  if [[ -n "$ONLY_PACKAGE" && "$name" != "$ONLY_PACKAGE" ]]; then
    continue
  fi

  total=$((total+1))
  filename="${url##*/}"
  path="$SOURCES_DIR/$filename"

  if [[ ! -f "$path" ]]; then
    missing=$((missing+1))
    if (( CHECK_ONLY )); then
      printf '%s[MISS]%s %-22s %s\n' "$YELLOW" "$NC" "$name" "$filename"
      continue
    fi
    printf '%s[GET ]%s %s\n' "$GREEN" "$NC" "$url"
    if download_one "$url" "$path"; then
      downloaded=$((downloaded+1))
    else
      failed_dl=$((failed_dl+1))
      printf '%s[DLERR]%s not downloaded: %s\n' "$RED" "$NC" "$filename"
      continue
    fi
  elif (( FORCE )); then
    printf '%s[GET ]%s re-downloading %s\n' "$GREEN" "$NC" "$filename"
    if download_one "$url" "$path"; then
      downloaded=$((downloaded+1))
    else
      failed_dl=$((failed_dl+1))
      printf '%s[DLERR]%s not downloaded: %s\n' "$RED" "$NC" "$filename"
      continue
    fi
  fi

  actual="$(md5sum "$path" | awk '{print $1}')"
  if [[ "$actual" == "$md5" ]]; then
    ok=$((ok+1))
    printf '%s[ OK ]%s %-22s %s\n' "$GREEN" "$NC" "$name" "$version"
  else
    badmd5=$((badmd5+1))
    printf '%s[BAD ]%s %-22s MD5 %s != expected %s\n' "$RED" "$NC" "$name" "$actual" "$md5"
  fi
done < "$CONF"

echo
printf 'Total packages: %d | downloaded: %d | OK: %d | missing: %d | bad MD5: %d\n' \
  "$total" "$downloaded" "$ok" "$failed_dl" "$badmd5"

if (( failed_dl > 0 )); then
  echo "⚠  Failed to download $failed_dl archives - check log and network." >&2
  exit 1
fi
if (( badmd5 > 0 )); then
  echo "⚠  MD5 mismatch - check https://www.linuxfromscratch.org/lfs/advisories/" >&2
  exit 1
fi
if (( CHECK_ONLY && missing > 0 )); then
  echo "⚠  Missing archives. Run without --check-only." >&2
  exit 1
fi

echo "Done. Sources are in $SOURCES_DIR"
