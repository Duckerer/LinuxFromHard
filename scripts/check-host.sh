#!/usr/bin/env bash



set -uo pipefail
source "$(dirname "$0")/env.sh"

RED=$'\033[0;31m'; GREEN=$'\033[0;32m'; YELLOW=$'\033[1;33m'; NC=$'\033[0m'
failures=0
missing_tools=()

ok()   { printf '%s[ OK ]%s %s\n' "$GREEN" "$NC" "$*"; }
warn() { printf '%s[WARN]%s %s\n' "$YELLOW" "$NC" "$*"; }
bad()  { printf '%s[FAIL]%s %s\n' "$RED" "$NC" "$*"; failures=$((failures+1)); }

echo "=============================================="
echo " Linux From Hard — host check"
echo "=============================================="
printf 'Project  : %s\n' "$PROJECT_ROOT"
printf 'Target LFS: %s\n' "$LFS"
printf 'Book     : %s\n\n' "$LFS_BOOK_VERSION"


if [[ -r /etc/os-release ]]; then

  . /etc/os-release
  ok "OS: ${PRETTY_NAME:-$NAME}"
else
  warn "/etc/os-release not found"
fi


case "$(uname -m)" in
  x86_64|aarch64) ok "Architecture: $(uname -m)" ;;
  *) bad "Unsupported architecture: $(uname -m)" ;;
esac


ok "Kernel: $(uname -r)"


probe="$LFS_PARENT"
while [[ ! -d "$probe" && "$probe" != "/" ]]; do
  probe="$(dirname "$probe")"
done
if [[ -d "$probe" ]]; then
  avail_bytes="$(df -PB1 "$probe" | awk 'NR==2 {print $4}')"
  avail_gib=$((avail_bytes / 1024 / 1024 / 1024))
  if (( avail_gib >= MIN_DISK_GB )); then
    ok "Free: ${avail_gib} GB (required >= ${MIN_DISK_GB}) on $probe"
  else
    bad "Low disk space: ${avail_gib} GB on $probe (required >= ${MIN_DISK_GB})"
  fi
else
  warn "Could not determine free space for $LFS_PARENT"
fi


echo
echo "Required tools:"
for tool in "${REQUIRED_TOOLS[@]}"; do
  if command -v "$tool" >/dev/null 2>&1; then
    ver="$("$tool" --version 2>/dev/null | head -1 || true)"
    ok "$(printf '%-16s' "$tool") ${ver:0:60}"
  else
    missing_tools+=("$tool")
    bad "$(printf '%-16s' "$tool") MISSING"
  fi
done


echo
echo "Recommended tools:"
for tool in "${OPTIONAL_TOOLS[@]}"; do
  if command -v "$tool" >/dev/null 2>&1; then
    ok "$tool"
  else
    warn "$tool not found (optional)"
  fi
done


echo
for f in config/build.conf config/packages.conf; do
  if [[ -s "$PROJECT_ROOT/$f" ]]; then
    ok "File $f"
  else
    bad "File $f is missing or empty"
  fi
done


echo
echo "=============================================="
if (( failures == 0 )); then
  echo "${GREEN}All checks passed. Continue with docs/HOST_SETUP.md${NC}"
  exit 0
else
  echo "${RED}Problems found: $failures${NC}"
  if (( ${#missing_tools[@]} > 0 )); then
    echo "Missing binaries: ${missing_tools[*]}"
  fi
  echo "Example: sudo pacman -S texinfo xorriso pigz gperf meson squashfs-tools"
  exit 1
fi
