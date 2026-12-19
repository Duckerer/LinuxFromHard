#!/usr/bin/env bash





set -euo pipefail
source "$(dirname "$0")/env.sh"

if (( $# < 1 || $# > 2 )); then
  echo "Usage: $0 <package-name> [phase]" >&2
  echo "Phases: 00-toolchain | 01-cross-tools | 02-base-system | 03-final-system" >&2
  exit 2
fi

name="$1"
phase="${2:-02-base-system}"

version=""
url=""
md5=""

while IFS='|' read -r n v u m || [[ -n "$n" ]]; do
  [[ -z "$n" || "$n" == \#* ]] && continue
  n="${n//[[:space:]]/}"
  if [[ "$n" == "$name" ]]; then
    version="${v//[[:space:]]/}"
    url="${u//[[:space:]]/}"
    md5="${m//[[:space:]]/}"
    break
  fi
done < "$PROJECT_ROOT/config/packages.conf"

if [[ -z "$version" ]]; then
  echo "Package '$name' not found in config/packages.conf" >&2
  echo "Add it there first (name|version|URL|MD5)." >&2
  exit 1
fi

filename="${url##*/}"
dir="$RECIPES_DIR/$phase/$name"
target="$dir/recipe.sh"

if [[ -e "$target" ]]; then
  echo "Recipe already exists: $target" >&2
  exit 1
fi

mkdir -p "$dir"

cat > "$target" <<EOF




source "\$(cd "\$(dirname "\${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="$name"
VERSION="$version"
SOURCE="$filename"
MD5="$md5"
PHASE="$phase"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "\$SOURCE" "\$MD5"
    cd "\$BUILD_WORK/${name}-${version}"

}

src_build() {
    ./configure --prefix=/usr
    lfh_make
}

src_install() {
    lfh_make install DESTDIR="\$LFH_DESTDIR"
}

src_check() {

    :
}
EOF

chmod +x "$target"
echo "Created recipe: $target"
echo "Verify configure options against LFS 13.1!"
