#include "lfhlibc.h"

long lfh_read(int fd, void *buf, size_t n)
{
    return sys3(SYS_read, fd, (long)buf, (long)n);
}

long lfh_write(int fd, const void *buf, size_t n)
{
    return sys3(SYS_write, fd, (long)buf, (long)n);
}

int lfh_openat(int dirfd, const char *path, int flags, unsigned mode)
{
    return (int)sys4(SYS_openat, dirfd, (long)path, flags, mode);
}

int lfh_close(int fd) { return (int)sys1(SYS_close, fd); }

long lfh_lseek(int fd, long off, int whence)
{
    return sys3(SYS_lseek, fd, off, whence);
}

int lfh_ioctl(int fd, unsigned long req, void *arg)
{
    return (int)sys3(SYS_ioctl, fd, (long)req, (long)arg);
}

long lfh_getdents64(int fd, void *buf, size_t n)
{
    return sys3(SYS_getdents64, fd, (long)buf, (long)n);
}

int lfh_mkdir(const char *path, unsigned mode)
{
    return (int)sys2(SYS_mkdir, (long)path, mode);
}

int lfh_rmdir(const char *path) { return (int)sys1(SYS_rmdir, (long)path); }
int lfh_unlink(const char *path) { return (int)sys1(SYS_unlink, (long)path); }
int lfh_chdir(const char *path) { return (int)sys1(SYS_chdir, (long)path); }

long lfh_getcwd(char *buf, size_t n)
{
    return sys2(SYS_getcwd, (long)buf, (long)n);
}

long lfh_fork(void) { return sys0(SYS_fork); }

long lfh_execve(const char *path, char *const argv[], char *const envp[])
{
    return sys3(SYS_execve, (long)path, (long)argv, (long)envp);
}

long lfh_wait4(long pid, int *status, int options, void *rusage)
{
    return sys4(SYS_wait4, pid, (long)status, options, (long)rusage);
}

void lfh_exit(int code)
{
    sys1(SYS_exit, code);
    for (;;) { }
}

void lfh_exit_group(int code)
{
    sys1(SYS_exit_group, code);
    for (;;) { }
}

long lfh_reboot(void) { return sys4(SYS_reboot, 0xFEE1DEADu, 672274793u, 0, 0); }

int lfh_mount(const char *src, const char *dst, const char *type,
              unsigned long flags, const void *data)
{
    return (int)sys5(SYS_mount, (long)src, (long)dst, (long)type,
                     (long)flags, (long)data);
}

int lfh_mprotect(void *addr, size_t len, int prot)
{
    return (int)sys3(SYS_mprotect, (long)addr, (long)len, prot);
}

int lfh_setsid(void) { return (int)sys0(SYS_setsid); }
int lfh_pipe2(int fds[2], int flags) { return (int)sys2(SYS_pipe2, (long)fds, flags); }
int lfh_dup2(int oldfd, int newfd) { return (int)sys2(SYS_dup2, oldfd, newfd); }
int lfh_dup3(int oldfd, int newfd, int flags)
{
    return (int)sys3(SYS_dup3, oldfd, newfd, flags);
}

long lfh_read_eintr(int fd, void *buf, size_t n)
{
    long r;
    do { r = lfh_read(fd, buf, n); } while (r == -4);
    return r;
}

long lfh_wait4_eintr(long pid, int *status, int options, void *rusage)
{
    long r;
    do { r = lfh_wait4(pid, status, options, rusage); } while (r == -4);
    return r;
}
