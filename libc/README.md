# lfhlibc — minimal libc

Architecture: x86-64. Direct `syscall` via `sys0..sys5`; `rcx`/`r11` are
clobbered; the fourth argument is passed in `r10`.

## Contents

- `include/lfhlibc.h` — types, syscall numbers, `sys0..sys5` macros,
  `lfh_failed()` error check (range `-4095..-1`), prototypes.
- `src/start.S` — `_start`: argc/argv/envp from stack, `call main`,
  `exit_group` via syscall 231.
- `src/mem.c` — `lfh_memcpy/memset/memmove/memcmp` using `rep movsb`/`rep stosb`;
  `memmove` copies backward with `std` on overlap. Also `strlen/strcmp/strncmp`.
  Global aliases `memcpy/memset/memmove/memcmp` are provided because GCC emits them.
- `src/sys.c` — syscalls used by components: read/write/openat/close/lseek/ioctl/
  getdents64/mkdir/rmdir/unlink/chdir/getcwd/fork/execve/wait4/exit/
  exit_group/reboot/mount/mprotect.

## Flags

```
-nostdlib -static -ffreestanding -fno-builtin
-fno-stack-protector -fno-asynchronous-unwind-tables
-fno-pic -no-pie -Wl,--gc-sections -Wl,-z,noexecstack -Wl,-e,_start
```

Stack protector is disabled: TLS (`fs:0x28`) is not configured.

## Build and test

```bash
make CC=x86_64-lfh-linux-gnu-gcc AR=x86_64-lfh-linux-gnu-ar
x86_64-lfh-linux-gnu-gcc ... -Iinclude test.c liblfhc.a -o test-bin
./test-bin   # LIBC_OK
```

## Not implemented

- Signals: `rt_sigaction` requires `SA_RESTORER` and asm `rt_sigreturn`.
- `clone`: requires an asm wrapper with a proper child stack.
- `setsid`/`ioctl(TIOCSCTTY)` are not included in `lfhlibc`; `lfh-core`
  applets use direct syscalls.
