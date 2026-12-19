# lfh-core

Custom user utility set for Linux From Hard. One static C binary without libc,
with a custom `_start` and direct syscalls. The applet is selected by symlink
name (`lfh-cat`, `lfh-echo`, …) or by the first argument
`lfh-core <applet> ...`.

## Applets

`echo`, `cat`, `true`, `false`, `pwd`, `env`, `sleep`, `uname`, `hostname`,
`mkdir`, `rmdir`, `rm`, `cp`, `mv`, `touch`, `ln`, `chmod`, `chown`, `head`,
`tail`, `wc`, `sort`, `uniq`, `grep`, `seq`, `id`, `whoami`, `yes`, `tty`,
`clear`, `mount`, `umount`, `df`, `free`, `uptime`, `sync`, `reboot`,
`poweroff`, `basename`, `dirname`, `useradd`, `passwd`, `login`.

`lfh-useradd` and `lfh-passwd` support `--root DIR` for manual installation.
`lfh-login` reads `/etc/passwd` and `/etc/shadow`, verifies `$lfh1$` hashes,
drops groups and uid/gid via `setgroups`/`setgid`/`setuid`, and executes the
user's shell.

## Build

```bash
make
make test
```

Installation into rootfs uses symlinks such as
`ln -s /usr/bin/lfh-core /usr/bin/lfh-echo`.
