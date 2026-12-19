#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/env.sh"

make -C "$PROJECT_ROOT/bootloader" >/dev/null
make -C "$PROJECT_ROOT/init" >/dev/null
make -C "$PROJECT_ROOT/pain" >/dev/null
make -C "$PROJECT_ROOT/userland" >/dev/null
make -C "$PROJECT_ROOT/privileged" >/dev/null

install -d "$LFS/usr/sbin" "$LFS/usr/bin" "$LFS/boot" "$LFS/etc/lfh"

for b in lfh-init lfh-logd lfh-svcs lfh-devd lfh-sh lfh-ls lfh-cat lfh-ip lfh-ping; do
  install -m 0755 "$PROJECT_ROOT/init/$b" "$LFS/usr/sbin/$b"
done
install -m 0755 "$PROJECT_ROOT/pain/pain" "$LFS/usr/sbin/pain"
install -m 0755 "$PROJECT_ROOT/userland/lfh-core" "$LFS/usr/bin/lfh-core"
install -m 4755 "$PROJECT_ROOT/privileged/lfh-priv" "$LFS/usr/bin/lfh-sudo"
ln -sfn lfh-sudo "$LFS/usr/bin/lfh-su"
ln -sfn lfh-sudo "$LFS/usr/bin/sudo"
ln -sfn lfh-sudo "$LFS/usr/bin/su"

for a in echo cat true false pwd env sleep uname hostname mkdir rmdir rm cp mv touch ln chmod chown head tail wc sort uniq grep seq id whoami yes tty clear mount umount df free uptime sync reboot poweroff basename dirname useradd passwd login; do
  ln -sfn lfh-core "$LFS/usr/bin/lfh-$a"
done
ln -sfn ../bin/lfh-core "$LFS/usr/sbin/lfh-login"
chmod 0600 "$LFS/etc/shadow"

install -m 0644 "$PROJECT_ROOT/bootloader/stage1.bin" "$LFS/boot/stage1.bin"
install -m 0644 "$PROJECT_ROOT/bootloader/stage2.bin" "$LFS/boot/stage2.bin"
install -m 0644 "$PROJECT_ROOT/bootloader/stage3.bin" "$LFS/boot/stage3.bin"

if [[ -f "$LFS/boot/vmlinuz-lfh" ]]; then
  chmod 0644 "$LFS/boot/vmlinuz-lfh"
fi

cat > "$LFS/etc/lfh/init.conf" <<'EOF'
devd=/usr/sbin/lfh-devd
logd=/usr/sbin/lfh-logd
svcs=/usr/sbin/lfh-svcs
EOF

cat > "$LFS/boot/lfh.cfg" <<'EOF'
root=/dev/sda1
opts=rw
console=ttyS0,115200
init=/usr/sbin/lfh-init
EOF

mkdir -p "$LFS/etc/lfh"
printf 'getty=/usr/sbin/lfh-login\n' > "$LFS/etc/lfh/services"

for l in bzcmp bzegrep bzfgrep bzless; do
  if [[ -L "$LFS/usr/bin/$l" ]]; then
    case "$l" in
      bzcmp) t=bzdiff ;;
      bzegrep) t=bzgrep ;;
      bzfgrep) t=bzgrep ;;
      bzless) t=bzmore ;;
    esac
    ln -sfn "$t" "$LFS/usr/bin/$l"
  fi
done
if [[ -L "$LFS/usr/lib/modules/7.1.8/build" ]]; then rm -f "$LFS/usr/lib/modules/7.1.8/build"; fi

echo "own components installed into $LFS"
