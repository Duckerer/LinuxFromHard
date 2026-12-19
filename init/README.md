# lfh-init — PID 1

Static C/ASM binary without libc.

## Behavior

1. Mounts `proc`, `sysfs`, `devtmpfs`, and `tmpfs` via direct syscalls.
2. Reads `/etc/lfh/init.conf` (format `name=/path args ...`).
3. Starts services with `fork` + `execve` and stores their PIDs.
4. Waits in a `wait4` loop: when a service exits, it is restarted and a message
   is written to the console.
5. The package also includes `lfh-devd`, `lfh-logd`, and `lfh-svcs`.

## Build

```bash
make
```

## Config

```
# /etc/lfh/init.conf
devd=/usr/sbin/lfh-devd
logd=/usr/sbin/lfh-logd
svcs=/usr/sbin/lfh-svcs
```

Comments start with `#`. Empty lines are ignored.

Sources use direct syscalls, a custom `_start`, and a custom linker script.
