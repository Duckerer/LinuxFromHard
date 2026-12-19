#!/usr/bin/env bash

set -euo pipefail
source "$(dirname "$0")/env.sh"

make_recipe() {
    local name="$1" extra="${2:-}" phase="${3:-02-base-system}"
    local ver="" src="" md5=""
    while IFS='|' read -r n v u m; do
        if [[ "$n" == "$name" ]]; then
            ver="$v"; src="${u##*/}"; md5="$m"; break
        fi
    done < "$PROJECT_ROOT/config/packages.conf"
    [[ -n "$ver" ]] || { echo "no package $name" >&2; return 1; }

    local dir="$RECIPES_DIR/$phase/$name"
    mkdir -p "$dir"
    cat > "$dir/recipe.sh" <<EOF


source "\$(cd "\$(dirname "\${BASH_SOURCE[0]}")/../../.." && pwd)/scripts/env.sh"

NAME="$name"
VERSION="$ver"
SOURCE="$src"
MD5="$md5"
PHASE="$phase"
DEPS=()
JOBS=0

src_prepare() {
    lfh_unpack "\$SOURCE" "\$MD5"
    cd "\$BUILD_WORK/${name}-${ver}"
}

src_build() {
    CC="\$LFS_TGT-gcc" CXX="\$LFS_TGT-g++" \\
        ./configure --prefix=/usr --host="\$LFS_TGT" $extra
    lfh_make
}

src_install() {
    lfh_make DESTDIR="\$LFS" install
}
EOF
    chmod +x "$dir/recipe.sh"
}


make_recipe zlib        "--disable-static"
make_recipe bzip2       ""
make_recipe xz          "--disable-static --disable-nls"
make_recipe lz4         ""
make_recipe zstd        ""
make_recipe libffi      "--disable-static --disable-nls"
make_recipe readline    "--disable-static --disable-nls"
make_recipe gdbm        "--disable-static --disable-nls --enable-libgdbm-compat"
make_recipe libxcrypt   "--disable-static --enable-hashes=all --enable-obsolete-api=no"
make_recipe pcre2       "--disable-static --disable-nls --enable-pcre2-16 --enable-pcre2-32"
make_recipe libcap      "prefix=/usr lib=lib"
make_recipe attr        "--disable-static --disable-nls"
make_recipe acl         "--disable-static --disable-nls"
make_recipe gperf       ""
make_recipe bison       "--disable-nls"
make_recipe flex        "--disable-nls"
make_recipe libtool     "--disable-static --disable-nls"
make_recipe pkgconf     "--disable-static --disable-nls"
make_recipe coreutils   "--disable-nls"
make_recipe diffutils   "--disable-nls"
make_recipe findutils   "--disable-nls"
make_recipe gawk        "--disable-nls"
make_recipe grep        "--disable-nls"
make_recipe gzip        "--disable-nls"
make_recipe make        "--disable-nls"
make_recipe patch       ""
make_recipe sed         "--disable-nls"
make_recipe tar         "--disable-nls --disable-acl"
make_recipe bash        "--without-bash-malloc --disable-nls"
make_recipe bc          ""
make_recipe file        "--disable-nls"
make_recipe less        ""
make_recipe man-db      "--disable-nls"
make_recipe texinfo     "--disable-nls"
make_recipe kmod        "--disable-static --disable-nls --with-zlib"
make_recipe procps      ""
make_recipe psmisc      ""

make_recipe expat      "--disable-static --without-docbook"
make_recipe gettext    "--disable-static --disable-nls"
make_recipe groff      "--disable-nls"
make_recipe inetutils  "--disable-nls --disable-ftp --disable-telnet --disable-rsh --disable-talk --disable-nslookup"
make_recipe kbd        "--disable-nls"
make_recipe mpdecimal  "--disable-static"
make_recipe shadow     "--disable-shared --disable-nls"
make_recipe sqlite     "--disable-static --enable-fts5 --enable-json1"
make_recipe util-linux "--disable-static --disable-nls --disable-wall --disable-tip --disable-makeinstall-chown --without-python --with-zlib --with-ncursesw"
make_recipe vim        "--with-features=huge --disable-nls --disable-gui --without-x --disable-selinux"
make_recipe elfutils   "--disable-nls --program-prefix= --with-zlib --with-lzma"
make_recipe e2fsprogs  "--enable-elf-shlibs --disable-nls --disable-uuidd --disable-fsck --disable-libuuid --disable-libblkid"

echo "Generated base system recipes: $(ls "$RECIPES_DIR/02-base-system" | wc -l)"
