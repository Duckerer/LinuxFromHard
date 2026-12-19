#!/usr/bin/env bash

set -euo pipefail
source "$(dirname "$0")/env.sh"

make_recipe() {
    local name="$1" extra="${2:-}" envpre="${3:-}"
    local ver="" src="" md5=""
    while IFS='|' read -r n v u m; do
        if [[ "$n" == "$name" ]]; then
            ver="$v"; src="${u##*/}"; md5="$m"; break
        fi
    done < "$PROJECT_ROOT/config/packages.conf"
    [[ -n "$ver" ]] || { echo "no package $name" >&2; return 1; }

    local dir="$RECIPES_DIR/01-cross-tools/$name"
    mkdir -p "$dir"
    cat > "$dir/recipe.sh" <<EOF


source "\$(cd "\$(dirname "\${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="$name"
VERSION="$ver"
SOURCE="$src"
MD5="$md5"
PHASE="01-cross-tools"
DEPS=()
JOBS=0


unset TERMINFO TERMINFO_DIRS

src_prepare() {
    lfh_unpack "\$SOURCE" "\$MD5"
    cd "\$BUILD_WORK/${name}-${ver}"
}

src_build() {
    ${envpre}./configure --prefix="\$LFS/tools" ${extra}
    lfh_make
}

src_install() {
    lfh_make install
}
EOF
    chmod +x "$dir/recipe.sh"
    echo "created: $dir/recipe.sh"
}

make_recipe m4        "--disable-nls"
make_recipe ncurses   "--with-shared --without-debug --without-ada --enable-overwrite --with-build-cc=gcc --disable-nls"
make_recipe bash      "--without-bash-malloc --disable-nls"
make_recipe coreutils "--disable-nls" "FORCE_UNSAFE_CONFIGURE=1 "
make_recipe diffutils "--disable-nls"
make_recipe file      ""
make_recipe findutils "--disable-nls"
make_recipe gawk      "--disable-nls"
make_recipe grep      "--disable-nls"
make_recipe gzip      "--disable-nls"
make_recipe make      "--disable-nls"
make_recipe patch     ""
make_recipe sed       "--disable-nls"
make_recipe tar       "--disable-nls --disable-acl" "FORCE_UNSAFE_CONFIGURE=1 "
make_recipe xz        "--disable-nls"
make_recipe gettext   "--disable-shared --disable-nls"
make_recipe bison     "--disable-nls"
make_recipe flex      "--disable-nls"
make_recipe libtool   "--disable-nls"
make_recipe gperf     ""
