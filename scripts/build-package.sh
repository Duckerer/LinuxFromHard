#!/usr/bin/env bash






set -euo pipefail
source "$(dirname "$0")/env.sh"

RED=$'\033[0;31m'; GREEN=$'\033[0;32m'; NC=$'\033[0m'

if (( $# != 1 )); then
  echo "Usage: $0 <package-name|path-to-recipe.sh>" >&2
  exit 2
fi

arg="$1"


if [[ "$arg" == *.sh ]]; then
  recipe="$arg"
  [[ "$recipe" = /* ]] || recipe="$PROJECT_ROOT/$recipe"
else
  recipe=""
  while IFS= read -r candidate; do
    recipe="$candidate"
    break
  done < <(find "$RECIPES_DIR" -mindepth 3 -maxdepth 3 -type f -name recipe.sh \
            -path "*/$arg/*" -print 2>/dev/null | sort)
  if [[ -z "$recipe" ]]; then
    printf '%sRecipe not found: %s%s\n' "$RED" "$arg" "$NC" >&2
    exit 1
  fi
fi

[[ -f "$recipe" ]] || { echo "No such file: $recipe" >&2; exit 1; }



source "$recipe"

: "${NAME:="$(basename "$(dirname "$recipe")")"}"
: "${PHASE:="unknown"}"
: "${VERSION:="0"}"

mkdir -p "$BUILD_WORK" "$LOGS_DIR"
LOGFILE="$LOGS_DIR/${PHASE}-${NAME}.log"
export LOGFILE
: > "$LOGFILE"



if [[ -n "${LFH_IN_CHROOT:-}" ]]; then
    exec > "$LOGFILE" 2>&1
else
    exec > >(tee -a "$LOGFILE") 2>&1
fi

echo "=================================================================="
echo " LFH: building $NAME-$VERSION"
echo " Recipe : $recipe"
echo " Log    : $LOGFILE"
echo " LFS    : $LFS"
echo " Time   : $(date -Is)"
echo "=================================================================="

for fn in src_prepare src_build src_install; do
  if ! declare -F "$fn" >/dev/null; then
    lfh_die "recipe does not implement function $fn"
  fi
done

start="$(date +%s)"

lfh_log "--- src_prepare ---"
src_prepare
lfh_log "--- src_build ---"
src_build
lfh_log "--- src_install ---"
src_install

if declare -F src_check >/dev/null; then
  lfh_log "--- src_check ---"
  src_check
fi

end="$(date +%s)"
echo "=================================================================="
printf '%s[ OK ]%s %s-%s built in %d s\n' "$GREEN" "$NC" "$NAME" "$VERSION" "$((end-start))"
echo " Log: $LOGFILE"
echo "=================================================================="
