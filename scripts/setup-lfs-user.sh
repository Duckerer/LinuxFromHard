#!/usr/bin/env bash









set -euo pipefail
source "$(dirname "$0")/env.sh"

RED=$'\033[0;31m'; GREEN=$'\033[0;32m'; YELLOW=$'\033[1;33m'; NC=$'\033[0m'

if [[ "${1:-}" != "--confirm" ]]; then
  cat <<EOF
${YELLOW}ACTION PLAN (nothing changes without --confirm):${NC}

  1. Create group:        $LFS_BUILD_USER
  2. Create user:         $LFS_BUILD_USER  (shell=/bin/bash, empty home)
  3. Create directory:    $LFS_PARENT
  4. Create structure:    \$LFS = $LFS
  5. Set ownership:       $LFS_BUILD_USER:$LFS_BUILD_USER for directories above
  6. chmod 1777 for       \$LFS/tmp

After completion set a password manually:
  sudo passwd $LFS_BUILD_USER

Continue:
  sudo $0 --confirm
EOF
  exit 0
fi

if (( EUID != 0 )); then
  printf '%sRoot privileges required (sudo).%s\n' "$RED" "$NC" >&2
  exit 1
fi

echo "${GREEN}== Creating group/user ==${NC}"
if getent group "$LFS_BUILD_USER" >/dev/null; then
  echo "Group $LFS_BUILD_USER already exists - skipping"
else
  groupadd "$LFS_BUILD_USER"
fi

if id -u "$LFS_BUILD_USER" >/dev/null 2>&1; then
  echo "User $LFS_BUILD_USER already exists - skipping"
else
  useradd -s /bin/bash -g "$LFS_BUILD_USER" -m -k /dev/null "$LFS_BUILD_USER"
  echo "Set password: passwd $LFS_BUILD_USER"
fi

echo "${GREEN}== Creating directories ==${NC}"
mkdir -p "$LFS_PARENT"
for d in bin boot etc home lib lib64 media mnt opt proc root run sbin srv sys tmp usr var tools; do
  mkdir -p "$LFS/$d"
done
chmod 1777 "$LFS/tmp"

echo "${GREEN}== Setting ownership ==${NC}"
chown -R "$LFS_BUILD_USER:$LFS_BUILD_USER" "$LFS_PARENT"
chown -R "$LFS_BUILD_USER:$LFS_BUILD_USER" "$PROJECT_ROOT"

echo "${GREEN}== Done ==${NC}"
echo "LFS     = $LFS"
echo "Owner   = $(stat -c '%U:%G' "$LFS")"
echo "Next: docs/HOST_SETUP.md and ./scripts/fetch-sources.sh"
