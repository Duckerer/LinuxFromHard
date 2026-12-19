#!/usr/bin/env bash




set -euo pipefail
source "$(dirname "$0")/env.sh"

phase="${1:?specify phase: 00-toolchain | 01-cross-tools | ...}"
dir="$RECIPES_DIR/$phase"
[[ -d "$dir" ]] || { echo "No such phase directory: $dir" >&2; exit 1; }

mapfile -t recipes < <(find "$dir" -mindepth 2 -maxdepth 2 -name recipe.sh -print | sort)

if (( ${#recipes[@]} == 0 )); then
  echo "No recipes in phase $phase" >&2
  exit 1
fi

echo "Phase $phase: ${#recipes[@]} recipes"


start_after="${START_AFTER:-}"
skip=0
[[ -n "$start_after" ]] && skip=1

for r in "${recipes[@]}"; do
  name="$(basename "$(dirname "$r")")"
  if (( skip )); then
    [[ "$name" == "$start_after" ]] && skip=0
    continue
  fi
  echo ">>> $name"
  "$PROJECT_ROOT/scripts/build-package.sh" "$r"
done

echo "Phase $phase complete"
