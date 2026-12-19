#ifndef LFHLIBC_H
#define LFHLIBC_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long size_t;
typedef long ssize_t;

#define SYS_read 0
#define SYS_write 1
#define SYS_open 2
#define SYS_close 3
#define SYS_stat 4
#define SYS_lseek 8
#define SYS_mmap 9
#define SYS_mprotect 10
#define SYS_munmap 11
#define SYS_brk 12
#define SYS_ioctl 16
#define SYS_pread64 17
#define SYS_pwrite64 18
#define SYS_nanosleep 35
#define SYS_getpid 39
#define SYS_mount 165
#define SYS_umount2 166
#define SYS_fork 57
#define SYS_vfork 58
#define SYS_execve 59
#define SYS_exit 60
#define SYS_wait4 61
#define SYS_kill 62
#define SYS_uname 63
#define SYS_getcwd 79
#define SYS_chdir 80
#define SYS_mkdir 83
#define SYS_rmdir 84
#define SYS_unlink 87
#define SYS_reboot 169
#define SYS_dup2 33
#define SYS_setsid 112
#define SYS_getdents64 217
#define SYS_dup3 292
#define SYS_pipe2 293
#define SYS_openat 257
#define SYS_exit_group 231
#define SYS_clock_gettime 228

#define AT_FDCWD (-100)
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_CREAT 0100
#define O_TRUNC 01000
#define O_APPEND 02000
#define O_CLOEXEC 02000000

static inline int lfh_failed(long r)
{
    return (unsigned long)r > (unsigned long)-4096;
}

static inline long sys0(long n)
{
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(n) : "rcx", "r11", "memory");
    return r;
}

static inline long sys1(long n, long a)
{
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(n), "D"(a) : "rcx", "r11", "memory");
    return r;
}

static inline long sys2(long n, long a, long b)
{
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(n), "D"(a), "S"(b) : "rcx", "r11", "memory");
    return r;
}

static inline long sys3(long n, long a, long b, long c)
{
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "0"(n), "D"(a), "S"(b), "d"(c) : "rcx", "r11", "memory");
    return r;
}

static inline long sys4(long n, long a, long b, long c, long d)
{
    long r;
    register long r10 __asm__("r10") = d;
    __asm__ volatile("syscall" : "=a"(r)
                     : "0"(n), "D"(a), "S"(b), "d"(c), "r"(r10)
                     : "rcx", "r11", "memory");
    return r;
}

static inline long sys5(long n, long a, long b, long c, long d, long e)
{
    long r;
    register long r10 __asm__("r10") = d;
    register long r8 __asm__("r8") = e;
    __asm__ volatile("syscall" : "=a"(r)
                     : "0"(n), "D"(a), "S"(b), "d"(c), "r"(r10), "r"(r8)
                     : "rcx", "r11", "memory");
    return r;
}

long lfh_read(int fd, void *buf, size_t n);
long lfh_write(int fd, const void *buf, size_t n);
int lfh_openat(int dirfd, const char *path, int flags, unsigned mode);
int lfh_close(int fd);
long lfh_lseek(int fd, long off, int whence);
int lfh_ioctl(int fd, unsigned long req, void *arg);
long lfh_getdents64(int fd, void *buf, size_t n);
int lfh_mkdir(const char *path, unsigned mode);
int lfh_rmdir(const char *path);
int lfh_unlink(const char *path);
int lfh_chdir(const char *path);
long lfh_getcwd(char *buf, size_t n);
long lfh_fork(void);
long lfh_execve(const char *path, char *const argv[], char *const envp[]);
long lfh_wait4(long pid, int *status, int options, void *rusage);
void lfh_exit(int code) __attribute__((noreturn));
void lfh_exit_group(int code) __attribute__((noreturn));
long lfh_reboot(void);
int lfh_mount(const char *src, const char *dst, const char *type,
              unsigned long flags, const void *data);
int lfh_mprotect(void *addr, size_t len, int prot);
int lfh_setsid(void);
int lfh_dup2(int oldfd, int newfd);
int lfh_dup3(int oldfd, int newfd, int flags);
int lfh_pipe2(int fds[2], int flags);

long lfh_read_eintr(int fd, void *buf, size_t n);
long lfh_wait4_eintr(long pid, int *status, int options, void *rusage);

static inline int lfh_wifexited(int st) { return (st & 0x7F) == 0; }
static inline int lfh_wexitstatus(int st) { return (st >> 8) & 0xFF; }
static inline int lfh_wifsignaled(int st) { return (st & 0x7F) != 0 && (st & 0x7F) != 0x7F; }
static inline int lfh_wtermsig(int st) { return st & 0x7F; }

size_t lfh_strlen(const char *s);
int lfh_strcmp(const char *a, const char *b);
int lfh_strncmp(const char *a, const char *b, size_t n);
void *lfh_memcpy(void *dst, const void *src, size_t n);
void *lfh_memset(void *dst, int c, size_t n);
void *lfh_memmove(void *dst, const void *src, size_t n);
int lfh_memcmp(const void *a, const void *b, size_t n);

#endif
