typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef long i64;

__asm__(".global _start\n"
    "_start:\n"
    "  xorl %ebp,%ebp\n"
    "  movq (%rsp),%rdi\n"
    "  leaq 8(%rsp),%rsi\n"
    "  leaq 16(%rsp,%rdi,8),%rdx\n"
    "  andq $-16,%rsp\n"
    "  call lfh_main\n"
    "  movq %rax,%rdi\n"
    "  movq $231,%rax\n"
    "  syscall\n"
    "  hlt\n");

#define SYS0(n) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n) : "rcx","r11","memory"); r; })
#define SYS1(n,a) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a) : "rcx","r11","memory"); r; })
#define SYS2(n,a,b) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b) : "rcx","r11","memory"); r; })
#define SYS3(n,a,b,c) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c) : "rcx","r11","memory"); r; })
#define SYS4(n,a,b,c,d) ({ long r; register long r10 __asm__("r10")=(d); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10) : "rcx","r11","memory"); r; })
#define SYS5(n,a,b,c,d,e) ({ long r; register long r10 __asm__("r10")=(d); register long r8 __asm__("r8")=(e); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10),"r"(r8) : "rcx","r11","memory"); r; })

#define NR_read 0
#define NR_write 1
#define NR_close 3
#define NR_fstat 5
#define NR_lseek 8
#define NR_ioctl 16
#define NR_nanosleep 35
#define NR_getpid 39
#define NR_fork 57
#define NR_execve 59
#define NR_exit 60
#define NR_wait4 61
#define NR_kill 62
#define NR_uname 63
#define NR_fsync 74
#define NR_truncate 76
#define NR_ftruncate 77
#define NR_chdir 80
#define NR_rename 82
#define NR_mkdir 83
#define NR_rmdir 84
#define NR_link 86
#define NR_unlink 87
#define NR_chmod 90
#define NR_chown 92
#define NR_getuid 102
#define NR_getgid 104
#define NR_setuid 105
#define NR_setgid 106
#define NR_geteuid 107
#define NR_getegid 108
#define NR_setgroups 116
#define NR_clock_gettime 228
#define NR_statfs 137
#define NR_sync 162
#define NR_mount 165
#define NR_umount2 166
#define NR_reboot 169
#define NR_sethostname 170
#define NR_getdents64 217
#define NR_openat 257
#define NR_fchownat 260
#define NR_newfstatat 262
#define NR_unlinkat 263
#define NR_linkat 265
#define NR_symlinkat 266
#define NR_readlinkat 267
#define NR_fchmodat 268
#define NR_dup2 33
#define NR_pipe2 293
#define NR_copy_file_range 326

#define AT_FDCWD (-100)
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_CREAT 0100
#define O_EXCL 0200
#define O_TRUNC 01000
#define O_APPEND 02000
#define O_DIRECTORY 0200000
#define O_CLOEXEC 02000000
#define TCGETS 0x5401
#define TCSETS 0x5402
#define LFLAG_ECHO 0000010

struct termios_min {
    u32 iflag, oflag, cflag, lflag;
    u8 line;
    u8 cc[32];
    u32 ispeed, ospeed;
};
#define AT_SYMLINK_NOFOLLOW 0x100
#define AT_REMOVEDIR 0x200
#define AF_UNIX 1
#define DT_DIR 4
#define DT_LNK 10
#define S_IFMT 0170000
#define S_IFDIR 0040000
#define S_IFLNK 0120000
#define S_IFREG 0100000
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)

struct kstat {
    u64 st_dev;
    u64 st_ino;
    u64 st_nlink;
    u32 st_mode;
    u32 st_uid;
    u32 st_gid;
    u32 pad0;
    u64 st_rdev;
    i64 st_size;
    i64 st_blksize;
    i64 st_blocks;
    i64 st_atime;
    i64 st_atime_ns;
    i64 st_mtime;
    i64 st_mtime_ns;
    i64 st_ctime;
    i64 st_ctime_ns;
    i64 unused[3];
};

struct dirent64 {
    u64 ino;
    i64 off;
    u16 reclen;
    u8 type;
    char name[];
};

struct linux_utsname {
    char sysname[65];
    char nodename[65];
    char release[65];
    char version[65];
    char machine[65];
    char domainname[65];
};

struct timespec {
    i64 tv_sec;
    i64 tv_nsec;
};

struct statfs64 {
    i64 f_type;
    i64 f_bsize;
    u64 f_blocks;
    u64 f_bfree;
    u64 f_bavail;
    u64 f_files;
    u64 f_ffree;
    i64 f_fsid;
    i64 f_namelen;
    i64 f_frsize;
    i64 f_flags;
    i64 f_spare[4];
};

void *memset(void *d, int c, u64 n)
{
    u8 *p = d;
    while (n--) *p++ = (u8)c;
    return d;
}

void *memcpy(void *d, const void *s, u64 n)
{
    u8 *a = d;
    const u8 *b = s;
    while (n--) *a++ = *b++;
    return d;
}

void *memmove(void *d, const void *s, u64 n)
{
    u8 *a = d;
    const u8 *b = s;
    if (a < b) while (n--) *a++ = *b++;
    else { a += n; b += n; while (n--) *--a = *--b; }
    return d;
}

int memcmp(const void *a, const void *b, u64 n)
{
    const u8 *x = a, *y = b;
    while (n--) { if (*x != *y) return *x - *y; ++x; ++y; }
    return 0;
}

static unsigned long slen(const char *s) { unsigned long n = 0; while (s[n]) ++n; return n; }
static int seq(const char *a, const char *b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }
static int starts(const char *a, const char *b) { while (*b) { if (*a != *b) return 0; ++a; ++b; } return 1; }
static void scopy(char *d, const char *s) { while (*s) *d++ = *s++; *d = 0; }
static void sadd(char *d, const char *s) { while (*d) ++d; while (*s) *d++ = *s++; *d = 0; }
static const char *base(const char *p) { const char *r = p; while (*p) { if (*p == '/') r = p + 1; ++p; } return r; }

static void outn(const char *s, unsigned long n)
{
    while (n) {
        long w = SYS3(NR_write, 1, (long)s, (long)n);
        if (w <= 0) return;
        s += w;
        n -= (unsigned long)w;
    }
}

static void out(const char *s) { outn(s, slen(s)); }
static void outs(const char *a, const char *b) { out(a); out(b); }

static void putu(u64 v)
{
    char t[24];
    unsigned long k = 0;
    do { t[k++] = (char)('0' + (v % 10)); v /= 10; } while (v);
    while (k) { char c = t[--k]; outn(&c, 1); }
}

static u64 parseu(const char *s)
{
    u64 v = 0;
    while (*s >= '0' && *s <= '9') v = v * 10 + (u64)(*s++ - '0');
    return v;
}

static int xopen(const char *p, int flags, int mode)
{
    return (int)SYS4(NR_openat, AT_FDCWD, (long)p, flags, mode);
}

static int allwrite(int fd, const char *s, unsigned long n)
{
    while (n) {
        long w = SYS3(NR_write, fd, (long)s, (long)n);
        if (w <= 0) return -1;
        s += w;
        n -= (unsigned long)w;
    }
    return 0;
}

static long readfile(const char *path, char *buf, unsigned long cap)
{
    int fd = xopen(path, O_RDONLY, 0);
    if (fd < 0) return -1;
    unsigned long total = 0;
    while (total < cap) {
        long n = SYS3(NR_read, fd, (long)(buf + total), (long)(cap - total));
        if (n <= 0) break;
        total += (unsigned long)n;
    }
    SYS1(NR_close, fd);
    return (long)total;
}

static int cp_file(const char *src, const char *dst, int flags, int mode)
{
    int in = xopen(src, O_RDONLY, 0);
    if (in < 0) { outs("lfh: cannot open ", src); out("\r\n"); return 1; }
    int outfd = xopen(dst, flags, mode);
    if (outfd < 0) { outs("lfh: cannot create ", dst); out("\r\n"); SYS1(NR_close, in); return 1; }
    static char buf[65536];
    int rc = 0;
    for (;;) {
        long n = SYS3(NR_read, in, (long)buf, sizeof(buf));
        if (n < 0) { rc = 1; break; }
        if (!n) break;
        if (allwrite(outfd, buf, (unsigned long)n)) { rc = 1; break; }
    }
    SYS1(NR_close, in);
    SYS1(NR_close, outfd);
    return rc;
}

static int mkdir_p(const char *path)
{
    char tmp[512];
    unsigned long n = 0;
    const char *p = path;
    if (*p == '/') { tmp[n++] = '/'; ++p; }
    while (*p) {
        if (*p == '/') { tmp[n] = 0; if (n > 1) SYS2(NR_mkdir, (long)tmp, 0755); }
        if (n < sizeof(tmp) - 1) tmp[n++] = *p;
        ++p;
    }
    tmp[n] = 0;
    long r = SYS2(NR_mkdir, (long)tmp, 0755);
    return (r < 0 && r != -17) ? 1 : 0;
}

static int rm_rf(const char *path, int force)
{
    struct kstat st;
    if (SYS4(NR_newfstatat, AT_FDCWD, (long)path, (long)&st, AT_SYMLINK_NOFOLLOW) < 0) {
        if (!force) { outs("lfh-rm: cannot stat ", path); out("\r\n"); }
        return force ? 0 : 1;
    }
    if (S_ISDIR(st.st_mode)) {
        int fd = xopen(path, O_RDONLY | O_DIRECTORY, 0);
        if (fd < 0) return 1;
        static char buf[16384];
        int rc = 0;
        for (;;) {
            long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
            if (n <= 0) break;
            long off = 0;
            while (off < n) {
                struct dirent64 *d = (struct dirent64 *)(buf + off);
                if (!seq(d->name, ".") && !seq(d->name, "..")) {
                    char child[512];
                    scopy(child, path);
                    sadd(child, "/");
                    sadd(child, d->name);
                    if (rm_rf(child, 1)) rc = 1;
                }
                if (!d->reclen) break;
                off += d->reclen;
            }
        }
        SYS1(NR_close, fd);
        if (SYS1(NR_rmdir, (long)path) < 0) rc = 1;
        return rc;
    }
    return SYS1(NR_unlink, (long)path) < 0 ? 1 : 0;
}

static int app_echo(int argc, char **argv)
{
    int nl = 1, i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1]) {
        if (seq(argv[i], "-n")) nl = 0;
        else if (seq(argv[i], "-e")) { }
        else break;
        ++i;
    }
    for (int j = i; j < argc; ++j) {
        if (j > i) outn(" ", 1);
        const char *s = argv[j];
        while (*s) {
            if (*s == '\\') {
                ++s;
                if (!*s) break;
                if (*s == 'n') outn("\n", 1);
                else if (*s == 't') outn("\t", 1);
                else if (*s == 'r') outn("\r", 1);
                else if (*s == '\\') outn("\\", 1);
                else if (*s == 'c') return 0;
                else { outn(s - 1, 1); --s; }
            } else outn(s, 1);
            ++s;
        }
    }
    if (nl) outn("\r\n", 2);
    return 0;
}

static int app_cat(int argc, char **argv)
{
    int rc = 0;
    static char buf[16384];
    if (argc < 2) {
        for (;;) { long n = SYS3(NR_read, 0, (long)buf, sizeof(buf)); if (n <= 0) break; if (allwrite(1, buf, (unsigned long)n)) return 1; }
        return 0;
    }
    for (int i = 1; i < argc; ++i) {
        int fd = xopen(argv[i], O_RDONLY, 0);
        if (fd < 0) { outs("lfh-cat: cannot open ", argv[i]); out("\r\n"); rc = 1; continue; }
        for (;;) {
            long n = SYS3(NR_read, fd, (long)buf, sizeof(buf));
            if (n < 0) { rc = 1; break; }
            if (!n) break;
            if (allwrite(1, buf, (unsigned long)n)) { rc = 1; break; }
        }
        SYS1(NR_close, fd);
    }
    return rc;
}

static int app_pwd(void)
{
    char buf[512];
    long r = SYS2(79, (long)buf, sizeof(buf));
    if (r > 0) { out(buf); out("\r\n"); return 0; }
    return 1;
}

static int app_env(int argc, char **argv, char **envp)
{
    if (argc > 1) {
        SYS3(NR_execve, (long)argv[1], (long)(argv + 1), (long)envp);
        outs("lfh-env: cannot run ", argv[1]); out("\r\n");
        return 127;
    }
    while (*envp) { out(*envp++); out("\r\n"); }
    return 0;
}

static int app_sleep(int argc, char **argv)
{
    if (argc < 2) { out("usage: lfh-sleep SECONDS\r\n"); return 2; }
    struct timespec ts;
    ts.tv_sec = (i64)parseu(argv[1]);
    ts.tv_nsec = 0;
    SYS2(NR_nanosleep, (long)&ts, 0);
    return 0;
}

static int app_uname(int argc, char **argv)
{
    struct linux_utsname u;
    if (SYS1(NR_uname, (long)&u) < 0) return 1;
    int all = 0, sys = 0, node = 0, rel = 0, ver = 0, mach = 0;
    if (argc == 1) sys = 1;
    for (int i = 1; i < argc; ++i) {
        if (seq(argv[i], "-a")) all = 1;
        else if (seq(argv[i], "-n")) node = 1;
        else if (seq(argv[i], "-r")) rel = 1;
        else if (seq(argv[i], "-v")) ver = 1;
        else if (seq(argv[i], "-m")) mach = 1;
        else if (seq(argv[i], "-s")) sys = 1;
    }
    if (all) { out(u.sysname); outn(" ",1); out(u.nodename); outn(" ",1); out(u.release); outn(" ",1); out(u.version); outn(" ",1); out(u.machine); out("\r\n"); return 0; }
    if (sys) { out(u.sysname); out("\r\n"); }
    if (node) { out(u.nodename); out("\r\n"); }
    if (rel) { out(u.release); out("\r\n"); }
    if (ver) { out(u.version); out("\r\n"); }
    if (mach) { out(u.machine); out("\r\n"); }
    return 0;
}

static int app_hostname(int argc, char **argv)
{
    if (argc > 1) {
        long r = SYS2(NR_sethostname, (long)argv[1], (long)slen(argv[1]));
        if (r < 0) { out("lfh-hostname: sethostname failed\r\n"); return 1; }
        return 0;
    }
    struct linux_utsname u;
    if (SYS1(NR_uname, (long)&u) < 0) return 1;
    out(u.nodename); out("\r\n");
    return 0;
}

static int app_mkdir(int argc, char **argv)
{
    int parents = 0, rc = 0;
    for (int i = 1; i < argc; ++i) {
        if (seq(argv[i], "-p")) { parents = 1; continue; }
        if (parents) { if (mkdir_p(argv[i])) rc = 1; }
        else if (SYS2(NR_mkdir, (long)argv[i], 0755) < 0) { outs("lfh-mkdir: cannot create ", argv[i]); out("\r\n"); rc = 1; }
    }
    return rc;
}

static int app_rmdir(int argc, char **argv)
{
    int rc = 0;
    for (int i = 1; i < argc; ++i) if (SYS1(NR_rmdir, (long)argv[i]) < 0) rc = 1;
    return rc;
}

static int app_rm(int argc, char **argv)
{
    int force = 0, rec = 0, rc = 0;
    for (int i = 1; i < argc; ++i) {
        if (argv[i][0] == '-' && argv[i][1]) {
            for (const char *p = argv[i] + 1; *p; ++p) {
                if (*p == 'f') force = 1;
                else if (*p == 'r' || *p == 'R') rec = 1;
            }
            continue;
        }
        if (rec) { if (rm_rf(argv[i], force)) rc = 1; }
        else if (SYS1(NR_unlink, (long)argv[i]) < 0) { if (!force) rc = 1; }
    }
    return rc;
}

static int app_cp(int argc, char **argv)
{
    int rec = 0, i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1]) {
        for (const char *p = argv[i] + 1; *p; ++p) if (*p == 'r' || *p == 'R' || *p == 'a') rec = 1;
        ++i;
    }
    if (argc - i < 2) { out("usage: lfh-cp [-r] SRC... DST\r\n"); return 2; }
    const char *dst = argv[argc - 1];
    struct kstat dstst;
    int dst_is_dir = SYS4(NR_newfstatat, AT_FDCWD, (long)dst, (long)&dstst, 0) == 0 && S_ISDIR(dstst.st_mode);
    int rc = 0;
    for (int j = i; j < argc - 1; ++j) {
        char target[512];
        if (dst_is_dir) {
            scopy(target, dst);
            sadd(target, "/");
            sadd(target, base(argv[j]));
        } else scopy(target, dst);
        struct kstat st;
        if (SYS4(NR_newfstatat, AT_FDCWD, (long)argv[j], (long)&st, 0) < 0) { rc = 1; continue; }
        if (S_ISDIR(st.st_mode)) {
            if (!rec) { outs("lfh-cp: is a directory: ", argv[j]); out("\r\n"); rc = 1; continue; }
            mkdir_p(target);
            int fd = xopen(argv[j], O_RDONLY | O_DIRECTORY, 0);
            if (fd < 0) { rc = 1; continue; }
            static char buf[16384];
            for (;;) {
                long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
                if (n <= 0) break;
                long off = 0;
                while (off < n) {
                    struct dirent64 *d = (struct dirent64 *)(buf + off);
                    if (!seq(d->name, ".") && !seq(d->name, "..")) {
                        char src2[512], dst2[512];
                        scopy(src2, argv[j]); sadd(src2, "/"); sadd(src2, d->name);
                        scopy(dst2, target); sadd(dst2, "/"); sadd(dst2, d->name);
                        struct kstat st2;
                        if (SYS4(NR_newfstatat, AT_FDCWD, (long)src2, (long)&st2, 0) == 0) {
                            if (S_ISDIR(st2.st_mode)) {
                                mkdir_p(dst2);
                                char *av[4] = { argv[0], src2, dst2, 0 };
                                if (app_cp(3, av)) rc = 1;
                            } else if (S_ISLNK(st2.st_mode)) {
                                char lb[512];
                                long l = SYS4(NR_readlinkat, AT_FDCWD, (long)src2, (long)lb, sizeof(lb) - 1);
                                if (l >= 0) { lb[l] = 0; SYS2(NR_symlinkat, (long)lb, (long)dst2); }
                            } else if (cp_file(src2, dst2, O_WRONLY | O_CREAT | O_TRUNC, (int)(st2.st_mode & 0777))) rc = 1;
                        }
                    }
                    if (!d->reclen) break;
                    off += d->reclen;
                }
            }
            SYS1(NR_close, fd);
        } else if (S_ISLNK(st.st_mode)) {
            char lb[512];
            long l = SYS4(NR_readlinkat, AT_FDCWD, (long)argv[j], (long)lb, sizeof(lb) - 1);
            if (l >= 0) { lb[l] = 0; SYS1(NR_unlink, (long)target); if (SYS2(NR_symlinkat, (long)lb, (long)target) < 0) rc = 1; }
        } else if (cp_file(argv[j], target, O_WRONLY | O_CREAT | O_TRUNC, (int)(st.st_mode & 0777))) rc = 1;
    }
    return rc;
}

static int app_mv(int argc, char **argv)
{
    if (argc < 3) { out("usage: lfh-mv SRC... DST\r\n"); return 2; }
    const char *dst = argv[argc - 1];
    struct kstat dstst;
    int dst_is_dir = SYS4(NR_newfstatat, AT_FDCWD, (long)dst, (long)&dstst, 0) == 0 && S_ISDIR(dstst.st_mode);
    int rc = 0;
    for (int i = 1; i < argc - 1; ++i) {
        char target[512];
        if (dst_is_dir) { scopy(target, dst); sadd(target, "/"); sadd(target, base(argv[i])); }
        else scopy(target, dst);
        if (SYS2(NR_rename, (long)argv[i], (long)target) < 0) {
            char *av[4] = { argv[0], argv[i], target, 0 };
            if (app_cp(3, av)) { rc = 1; continue; }
            struct kstat st;
            if (SYS4(NR_newfstatat, AT_FDCWD, (long)argv[i], (long)&st, AT_SYMLINK_NOFOLLOW) == 0 && S_ISDIR(st.st_mode)) rm_rf(argv[i], 1);
            else SYS1(NR_unlink, (long)argv[i]);
        }
    }
    return rc;
}

static int app_touch(int argc, char **argv)
{
    int rc = 0;
    for (int i = 1; i < argc; ++i) {
        int fd = xopen(argv[i], O_WRONLY | O_CREAT, 0644);
        if (fd < 0) rc = 1;
        else SYS1(NR_close, fd);
    }
    return rc;
}

static int app_ln(int argc, char **argv)
{
    int sym = 0, i = 1;
    while (i < argc && seq(argv[i], "-s")) { sym = 1; ++i; }
    if (argc - i < 2) { out("usage: lfh-ln [-s] SRC DST\r\n"); return 2; }
    if (sym) return SYS2(NR_symlinkat, (long)argv[i], (long)argv[i + 1]) < 0 ? 1 : 0;
    return SYS2(NR_link, (long)argv[i], (long)argv[i + 1]) < 0 ? 1 : 0;
}

static int app_chmod(int argc, char **argv)
{
    if (argc < 3) { out("usage: lfh-chmod MODE FILE...\r\n"); return 2; }
    u32 mode = 0;
    const char *m = argv[1];
    if (*m >= '0' && *m <= '7') {
        while (*m >= '0' && *m <= '7') mode = (mode << 3) | (u32)(*m++ - '0');
    } else {
        u32 who = 0;
        for (const char *p = m; *p; ++p) {
            if (*p == 'u') who |= 0700;
            if (*p == 'g') who |= 0070;
            if (*p == 'o') who |= 0007;
        }
        if (!who) who = 0777;
        if (starts(m, "777")) mode = 0777;
        else if (starts(m, "755")) mode = 0755;
        else if (starts(m, "644")) mode = 0644;
        else mode = 0755;
        mode &= who ? who : mode;
    }
    int rc = 0;
    for (int i = 2; i < argc; ++i)
        if (SYS4(NR_fchmodat, AT_FDCWD, (long)argv[i], mode, 0) < 0) rc = 1;
    return rc;
}

static int app_chown(int argc, char **argv)
{
    if (argc < 3) { out("usage: lfh-chown UID[:GID] FILE...\r\n"); return 2; }
    u64 uid = (u64)-1, gid = (u64)-1;
    const char *s = argv[1];
    int any = 0;
    if (*s >= '0' && *s <= '9') { uid = parseu(s); any = 1; while (*s >= '0' && *s <= '9') ++s; }
    if (*s == ':') { ++s; if (*s >= '0' && *s <= '9') { gid = parseu(s); any = 1; } }
    if (!any) return 1;
    int rc = 0;
    for (int i = 2; i < argc; ++i)
        if (SYS5(NR_fchownat, AT_FDCWD, (long)argv[i], (long)uid, (long)gid, 0) < 0) rc = 1;
    return rc;
}

static int app_wc(int argc, char **argv)
{
    int lines = 0, words = 0;
    static char buf[65536];
    u64 nl = 0, nw = 0, nc = 0;
    int i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1]) {
        for (const char *p = argv[i] + 1; *p; ++p) {
            if (*p == 'l') lines = 1;
            else if (*p == 'w') words = 1;
            else if (*p == 'c') { }
        }
        ++i;
    }
    const char *file = i < argc ? argv[i] : 0;
    int fd = 0;
    if (file) {
        fd = xopen(file, O_RDONLY, 0);
        if (fd < 0) return 1;
    }
    int inword = 0;
    for (;;) {
        long n = SYS3(NR_read, fd, (long)buf, sizeof(buf));
        if (n <= 0) break;
        nc += (u64)n;
        for (long j = 0; j < n; ++j) {
            char c = buf[j];
            if (c == '\n') ++nl;
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') inword = 0;
            else if (!inword) { inword = 1; ++nw; }
        }
    }
    if (file) SYS1(NR_close, fd);
    if (!lines && !words) { putu(nl); outn(" ",1); putu(nw); outn(" ",1); putu(nc); out("\r\n"); }
    else {
        if (lines) putu(nl);
        if (lines && words) outn(" ",1);
        if (words) putu(nw);
        out("\r\n");
    }
    if (file) { out(" "); out(file); out("\r\n"); }
    return 0;
}

static int lines_show(int argc, char **argv, int tail)
{
    int nlines = 10, i = 1;
    if (argc > i && seq(argv[i], "-n")) { nlines = (int)parseu(argv[i + 1]); i += 2; }
    if (argc <= i) return 2;
    int fd = xopen(argv[i], O_RDONLY, 0);
    if (fd < 0) return 1;
    static char buf[1048576];
    unsigned long total = 0;
    for (;;) {
        long n = SYS3(NR_read, fd, (long)(buf + total), (long)(sizeof(buf) - total));
        if (n <= 0) break;
        total += (unsigned long)n;
        if (total >= sizeof(buf)) break;
    }
    SYS1(NR_close, fd);
    unsigned long start = 0, end = total;
    if (tail) {
        int count = 0;
        unsigned long p = total;
        while (p > 0 && count < nlines) {
            --p;
            if (buf[p] == '\n') { ++count; if (count == nlines) { start = p + 1; break; } }
        }
        if (total && start == 0 && count < nlines) start = 0;
    } else {
        int count = 0;
        for (unsigned long p = 0; p < total; ++p) if (buf[p] == '\n') { ++count; if (count == nlines) { end = p + 1; break; } }
    }
    outn(buf + start, end - start);
    return 0;
}

static int app_sort(int argc, char **argv)
{
    int rev = 0, i = 1;
    if (argc > 1 && seq(argv[1], "-r")) { rev = 1; i = 2; }
    static char buf[524288];
    unsigned long total = 0;
    int fd = 0;
    if (argc > i) {
        fd = xopen(argv[i], O_RDONLY, 0);
        if (fd < 0) return 1;
    }
    for (;;) {
        long n = SYS3(NR_read, fd, (long)(buf + total), (long)(sizeof(buf) - total));
        if (n <= 0) break;
        total += (unsigned long)n;
        if (total >= sizeof(buf)) break;
    }
    if (argc > i) SYS1(NR_close, fd);
    buf[total] = 0;
    static char *lines[8192];
    int nl = 0;
    char *p = buf;
    while (*p && nl < 8192) {
        lines[nl++] = p;
        char *e = p;
        while (*e && *e != '\n') ++e;
        if (*e) *e++ = 0;
        p = e;
    }
    for (int a = 1; a < nl; ++a) {
        char *key = lines[a];
        int b = a - 1;
        while (b >= 0) {
            int cmp = 0;
            const char *x = lines[b], *y = key;
            while (*x && *x == *y) { ++x; ++y; }
            cmp = (int)(u8)*x - (int)(u8)*y;
            if (rev) cmp = -cmp;
            if (cmp <= 0) break;
            lines[b + 1] = lines[b];
            --b;
        }
        lines[b + 1] = key;
    }
    for (int a = 0; a < nl; ++a) { out(lines[a]); out("\r\n"); }
    return 0;
}

static int app_uniq(int argc, char **argv)
{
    int count = 0, i = 1;
    if (argc > 1 && seq(argv[1], "-c")) { count = 1; i = 2; }
    static char buf[524288];
    int fd = 0;
    if (argc > i) { fd = xopen(argv[i], O_RDONLY, 0); if (fd < 0) return 1; }
    unsigned long total = 0;
    for (;;) {
        long n = SYS3(NR_read, fd, (long)(buf + total), (long)(sizeof(buf) - 1 - total));
        if (n <= 0) break;
        total += (unsigned long)n;
        if (total >= sizeof(buf) - 1) break;
    }
    if (argc > i) SYS1(NR_close, fd);
    buf[total] = 0;
    char *p = buf, *prev = 0;
    int cnt = 0;
    while (*p) {
        char *s = p;
        while (*p && *p != '\n') ++p;
        if (*p) *p++ = 0;
        if (prev && seq(prev, s)) ++cnt;
        else {
            if (prev) { if (count) { putu((u64)cnt); outn(" ",1); } out(prev); out("\r\n"); }
            prev = s; cnt = 1;
        }
    }
    if (prev) { if (count) { putu((u64)cnt); outn(" ",1); } out(prev); out("\r\n"); }
    return 0;
}

static int app_grep(int argc, char **argv)
{
    int inv = 0, num = 0, icase = 0, files = 0;
    int i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1]) {
        for (const char *p = argv[i] + 1; *p; ++p) {
            if (*p == 'v') inv = 1;
            else if (*p == 'n') num = 1;
            else if (*p == 'i') icase = 1;
            else if (*p == 'c' || *p == 'q') { }
        }
        ++i;
    }
    if (i >= argc) { out("usage: lfh-grep [-inv] PATTERN [FILE...]\r\n"); return 2; }
    const char *pat = argv[i++];
    char pl[256];
    unsigned long pn = slen(pat);
    if (pn > sizeof(pl) - 1) pn = sizeof(pl) - 1;
    for (unsigned long k = 0; k < pn; ++k) {
        char c = pat[k];
        if (icase && c >= 'A' && c <= 'Z') c = (char)(c + 32);
        pl[k] = c;
    }
    pl[pn] = 0;
    if (i >= argc) { argv = argv; files = 0; }
    else files = argc - i;
    int found = 0, rc = 1;
    int start = files ? i : 1;
    int count = files ? files : 1;
    for (int f = 0; f < count; ++f) {
        int fd = 0;
        const char *fname = 0;
        if (files) { fname = argv[start + f]; fd = xopen(fname, O_RDONLY, 0); if (fd < 0) { rc = 2; continue; } }
        static char buf[65536];
        static char line[8192];
        unsigned long ln = 0;
        long lineno = 0;
        for (;;) {
            long n = SYS3(NR_read, fd, (long)buf, sizeof(buf));
            if (n <= 0) break;
            for (long k = 0; k < n; ++k) {
                char c = buf[k];
                if (c != '\n') { if (ln < sizeof(line) - 1) line[ln++] = c; continue; }
                line[ln] = 0;
                ++lineno;
                char hay[8192];
                const char *hp = line;
                if (icase) {
                    for (unsigned long q = 0; q < ln; ++q) {
                        char ch = line[q];
                        if (ch >= 'A' && ch <= 'Z') ch = (char)(ch + 32);
                        hay[q] = ch;
                    }
                    hay[ln] = 0;
                    hp = hay;
                }
                int match = 0;
                if (pn == 0) match = 1;
                else {
                    for (unsigned long q = 0; q + pn <= ln; ++q) {
                        if (memcmp(hp + q, pl, pn) == 0) { match = 1; break; }
                    }
                }
                if (inv) match = !match;
                if (match) {
                    found = 1; rc = 0;
                    if (files > 1) { out(fname); outn(":",1); }
                    if (num) { putu((u64)lineno); outn(":",1); }
                    out(line); out("\r\n");
                }
                ln = 0;
            }
        }
        if (ln) {
            line[ln] = 0;
            ++lineno;
            int match = 0;
            if (icase) {
                char hay[8192];
                for (unsigned long q = 0; q < ln; ++q) {
                    char ch = line[q];
                    if (ch >= 'A' && ch <= 'Z') ch = (char)(ch + 32);
                    hay[q] = ch;
                }
                hay[ln] = 0;
                for (unsigned long q = 0; q + pn <= ln; ++q) if (memcmp(hay + q, pl, pn) == 0) { match = 1; break; }
            } else {
                for (unsigned long q = 0; q + pn <= ln; ++q) if (memcmp(line + q, pl, pn) == 0) { match = 1; break; }
            }
            if (inv) match = !match;
            if (match) { found = 1; rc = 0; if (num) { putu((u64)lineno); outn(":",1); } out(line); out("\r\n"); }
        }
        if (files) SYS1(NR_close, fd);
    }
    (void)found;
    return rc;
}

static int app_seq(int argc, char **argv)
{
    if (argc < 2) { out("usage: lfh-seq LAST | FIRST LAST\r\n"); return 2; }
    u64 first = 1, last = 1;
    if (argc == 2) last = parseu(argv[1]);
    else { first = parseu(argv[1]); last = parseu(argv[2]); }
    for (u64 v = first; v <= last; ++v) { putu(v); out("\r\n"); if (v == (u64)-1) break; }
    return 0;
}

static int app_id(void)
{
    out("uid="); putu((u64)SYS0(NR_getuid));
    out(" gid="); putu((u64)SYS0(NR_getgid));
    out(" euid="); putu((u64)SYS0(NR_geteuid));
    out(" egid="); putu((u64)SYS0(NR_getegid));
    out("\r\n");
    return 0;
}

static int app_whoami(void)
{
    u64 uid = (u64)SYS0(NR_geteuid);
    if (uid == 0) { out("root\r\n"); return 0; }
    putu(uid); out("\r\n");
    return 0;
}

static int app_yes(void)
{
    for (;;) if (allwrite(1, "y\r\n", 3)) return 1;
}

static int app_tty(void)
{
    char lb[512];
    long n = SYS4(NR_readlinkat, AT_FDCWD, (long)"/proc/self/fd/0", (long)lb, sizeof(lb) - 1);
    if (n <= 0) { out("not a tty\r\n"); return 1; }
    lb[n] = 0;
    int ok = starts(lb, "/dev/tty") || starts(lb, "/dev/pts/") || starts(lb, "/dev/console");
    out(ok ? lb : "not a tty");
    out("\r\n");
    return ok ? 0 : 1;
}

static int app_clear(void)
{
    out("\033[2J\033[H");
    return 0;
}

static int app_mount(int argc, char **argv)
{
    if (argc < 3) { out("usage: lfh-mount SRC DST [FSTYPE] [FLAGS]\r\n"); return 2; }
    const char *fstype = argc > 3 ? argv[3] : "";
    unsigned long flags = 0;
    if (argc > 4) { flags = (unsigned long)parseu(argv[4]); }
    long r = SYS5(NR_mount, (long)argv[1], (long)argv[2], (long)fstype, (long)flags, 0);
    if (r < 0) { out("lfh-mount: mount failed\r\n"); return 1; }
    return 0;
}

static int app_umount(int argc, char **argv)
{
    if (argc < 2) return 2;
    unsigned long flags = argc > 2 ? (unsigned long)parseu(argv[2]) : 0;
    return SYS2(NR_umount2, (long)argv[1], (long)flags) < 0 ? 1 : 0;
}

static int app_df(void)
{
    struct statfs64 s;
    if (SYS2(NR_statfs, (long)"/", (long)&s) < 0) return 1;
    u64 bsize = (u64)(s.f_bsize > 0 ? s.f_bsize : 512);
    u64 total = s.f_blocks * bsize / 1024;
    u64 freeb = s.f_bfree * bsize / 1024;
    u64 avail = s.f_bavail * bsize / 1024;
    out("Filesystem     1K-blocks     Used    Avail  Mounted on\r\n");
    out("/               "); putu(total); outn(" ",1); putu(total - freeb); outn(" ",1); putu(avail); out("    /\r\n");
    return 0;
}

static int app_free(void)
{
    static char buf[8192];
    long n = readfile("/proc/meminfo", buf, sizeof(buf) - 1);
    if (n <= 0) return 1;
    buf[n] = 0;
    out("              total        used        free\r\n");
    const char *names[] = { "MemTotal:", "MemFree:", "MemAvailable:", "SwapTotal:", "SwapFree:" };
    for (unsigned k = 0; k < sizeof(names) / sizeof(names[0]); ++k) {
        const char *p = buf;
        while (*p) {
            const char *e = p;
            while (*e && *e != '\n') ++e;
            if (starts(p, names[k])) {
                out(names[k]);
                outn(" ",1);
                const char *q = p + slen(names[k]);
                while (*q == ' ' || *q == '\t') ++q;
                while (q < e && *q != ' ') outn(q++, 1);
                out(" kB\r\n");
                break;
            }
            p = *e ? e + 1 : e;
        }
    }
    return 0;
}

static int app_uptime(void)
{
    static char buf[256];
    long n = readfile("/proc/uptime", buf, sizeof(buf) - 1);
    if (n <= 0) return 1;
    buf[n] = 0;
    out("up "); out(buf); out("\r\n");
    return 0;
}

static int app_sync(void)
{
    SYS0(NR_sync);
    return 0;
}

static void do_reboot(int poweroff)
{
    const u64 magic1 = 0xfee1deadULL;
    const u64 magic2 = 672274793ULL;
    if (poweroff) SYS4(NR_reboot, (long)magic1, (long)magic2, 0x4321fedc, 0);
    else SYS4(NR_reboot, (long)magic1, (long)magic2, 0x1234567, 0);
}

struct sha256_ctx {
    u32 h[8];
    u64 len;
    u8 buf[64];
    unsigned long idx;
};

static const u32 sha_k[64] = {
    0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,
    0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
    0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,
    0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
    0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,
    0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
    0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,
    0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
    0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,
    0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
    0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,
    0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
    0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,
    0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
    0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,
    0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
};

static u32 ror32(u32 x, int n) { return (x >> n) | (x << (32 - n)); }

static void sha256_block(struct sha256_ctx *c, const u8 *p)
{
    u32 w[64];
    for (int i = 0; i < 16; ++i)
        w[i] = ((u32)p[i * 4] << 24) | ((u32)p[i * 4 + 1] << 16) |
               ((u32)p[i * 4 + 2] << 8) | (u32)p[i * 4 + 3];
    for (int i = 16; i < 64; ++i) {
        u32 s0 = ror32(w[i - 15], 7) ^ ror32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        u32 s1 = ror32(w[i - 2], 17) ^ ror32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    u32 a = c->h[0], b = c->h[1], cc = c->h[2], d = c->h[3];
    u32 e = c->h[4], f = c->h[5], g = c->h[6], h = c->h[7];
    for (int i = 0; i < 64; ++i) {
        u32 s1 = ror32(e, 6) ^ ror32(e, 11) ^ ror32(e, 25);
        u32 ch = (e & f) ^ ((~e) & g);
        u32 t1 = h + s1 + ch + sha_k[i] + w[i];
        u32 s0 = ror32(a, 2) ^ ror32(a, 13) ^ ror32(a, 22);
        u32 maj = (a & b) ^ (a & cc) ^ (b & cc);
        u32 t2 = s0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = cc; cc = b; b = a; a = t1 + t2;
    }
    c->h[0] += a; c->h[1] += b; c->h[2] += cc; c->h[3] += d;
    c->h[4] += e; c->h[5] += f; c->h[6] += g; c->h[7] += h;
}

static void sha256_init(struct sha256_ctx *c)
{
    c->h[0] = 0x6a09e667u; c->h[1] = 0xbb67ae85u;
    c->h[2] = 0x3c6ef372u; c->h[3] = 0xa54ff53au;
    c->h[4] = 0x510e527fu; c->h[5] = 0x9b05688cu;
    c->h[6] = 0x1f83d9abu; c->h[7] = 0x5be0cd19u;
    c->len = 0;
    c->idx = 0;
}

static void sha256_update(struct sha256_ctx *c, const u8 *p, unsigned long n)
{
    c->len += n;
    while (n) {
        unsigned long take = 64 - c->idx;
        if (take > n) take = n;
        for (unsigned long i = 0; i < take; ++i) c->buf[c->idx + i] = p[i];
        c->idx += take;
        p += take;
        n -= take;
        if (c->idx == 64) { sha256_block(c, c->buf); c->idx = 0; }
    }
}

static void sha256_final(struct sha256_ctx *c, u8 out[32])
{
    u64 bits = c->len * 8;
    u8 pad = 0x80;
    sha256_update(c, &pad, 1);
    u8 zero = 0;
    while (c->idx != 56) sha256_update(c, &zero, 1);
    u8 lenb[8];
    for (int i = 0; i < 8; ++i) lenb[i] = (u8)(bits >> (56 - i * 8));
    sha256_update(c, lenb, 8);
    for (int i = 0; i < 8; ++i) {
        out[i * 4] = (u8)(c->h[i] >> 24);
        out[i * 4 + 1] = (u8)(c->h[i] >> 16);
        out[i * 4 + 2] = (u8)(c->h[i] >> 8);
        out[i * 4 + 3] = (u8)c->h[i];
    }
}

static void hex_encode(const u8 *p, unsigned long n, char *out)
{
    const char *h = "0123456789abcdef";
    for (unsigned long i = 0; i < n; ++i) {
        out[i * 2] = h[p[i] >> 4];
        out[i * 2 + 1] = h[p[i] & 15];
    }
    out[n * 2] = 0;
}

static void pw_hash(const char *pass, const char *salt, char out[65])
{
    u8 h[32];
    struct sha256_ctx c;
    sha256_init(&c);
    sha256_update(&c, (const u8 *)pass, slen(pass));
    sha256_update(&c, (const u8 *)salt, slen(salt));
    sha256_final(&c, h);
    for (int i = 0; i < 4096; ++i) {
        sha256_init(&c);
        sha256_update(&c, h, 32);
        sha256_update(&c, (const u8 *)pass, slen(pass));
        sha256_update(&c, (const u8 *)salt, slen(salt));
        sha256_final(&c, h);
    }
    hex_encode(h, 32, out);
}

static void root_path(char *out, const char *root, const char *p)
{
    if (!root || !*root || seq(root, "/")) { scopy(out, p); return; }
    scopy(out, root);
    unsigned long n = slen(out);
    while (n > 1 && out[n - 1] == '/') out[--n] = 0;
    if (*p == '/') sadd(out, p);
    else { sadd(out, "/"); sadd(out, p); }
}

static unsigned long read_file_buf(const char *path, char *buf, unsigned long cap)
{
    buf[0] = 0;
    long n = readfile(path, buf, cap - 1);
    if (n < 0) return 0;
    buf[n] = 0;
    return (unsigned long)n;
}

static int write_file_buf(const char *path, const char *buf, unsigned long len, int mode)
{
    int fd = xopen(path, O_WRONLY | O_CREAT | O_TRUNC, mode);
    if (fd < 0) return -1;
    int rc = allwrite(fd, buf, len);
    SYS1(NR_close, fd);
    return rc;
}

static int field_get(const char *line, int idx, char *out, unsigned long cap)
{
    const char *p = line;
    for (int i = 0; i < idx; ++i) {
        while (*p && *p != ':' && *p != '\n') ++p;
        if (*p != ':') return -1;
        ++p;
    }
    unsigned long n = 0;
    while (*p && *p != ':' && *p != '\n') {
        if (n < cap - 1) out[n++] = *p;
        ++p;
    }
    out[n] = 0;
    return 0;
}

static int find_user_line(const char *buf, const char *user, char *out, unsigned long cap)
{
    const char *p = buf;
    while (*p) {
        const char *e = p;
        while (*e && *e != '\n') ++e;
        unsigned long ul = slen(user);
        if ((unsigned long)(e - p) >= ul + 1 && !memcmp(p, user, ul) && p[ul] == ':') {
            unsigned long n = (unsigned long)(e - p);
            if (n >= cap) n = cap - 1;
            for (unsigned long i = 0; i < n; ++i) out[i] = p[i];
            out[n] = 0;
            return 0;
        }
        p = *e ? e + 1 : e;
    }
    return -1;
}

static int read_tty_line(int fd, char *buf, unsigned long cap, int hidden)
{
    struct termios_min t, saved;
    int restore = 0;
    if (hidden && SYS3(NR_ioctl, fd, TCGETS, (long)&saved) == 0) {
        t = saved;
        t.lflag &= ~LFLAG_ECHO;
        SYS3(NR_ioctl, fd, TCSETS, (long)&t);
        restore = 1;
    }
    unsigned long n = 0;
    for (;;) {
        u8 c = 0;
        long r = SYS3(NR_read, fd, (long)&c, 1);
        if (r <= 0) break;
        if (c == '\n' || c == '\r') break;
        if (c == 0x7f || c == 0x08) { if (n) --n; continue; }
        if (n + 1 < cap) buf[n++] = (char)c;
    }
    buf[n] = 0;
    if (restore) SYS3(NR_ioctl, fd, TCSETS, (long)&saved);
    return (int)n;
}

static void make_salt(char out[33])
{
    u8 rnd[16];
    int fd = xopen("/dev/urandom", O_RDONLY, 0);
    unsigned long got = 0;
    if (fd >= 0) {
        long n = SYS3(NR_read, fd, (long)rnd, 16);
        SYS1(NR_close, fd);
        if (n > 0) got = (unsigned long)n;
    }
    u64 seed = (u64)SYS0(NR_getpid) ^ 0x9e3779b97f4a7c15ULL;
    for (unsigned long i = got; i < 16; ++i) {
        seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
        rnd[i] = (u8)(seed >> 33);
    }
    hex_encode(rnd, 16, out);
}

static int app_useradd(int argc, char **argv)
{
    const char *root = "";
    long uid_opt = -1, gid_opt = -1;
    const char *home_opt = 0, *shell_opt = 0, *name = 0;
    for (int i = 1; i < argc; ++i) {
        if (seq(argv[i], "--root") && i + 1 < argc) root = argv[++i];
        else if (seq(argv[i], "-u") && i + 1 < argc) uid_opt = (long)parseu(argv[++i]);
        else if (seq(argv[i], "-g") && i + 1 < argc) gid_opt = (long)parseu(argv[++i]);
        else if (seq(argv[i], "-h") && i + 1 < argc) home_opt = argv[++i];
        else if (seq(argv[i], "-s") && i + 1 < argc) shell_opt = argv[++i];
        else if (argv[i][0] != '-') name = argv[i];
        else { out("lfh-useradd: bad option\r\n"); return 2; }
    }
    if (!name || !*name) { out("usage: lfh-useradd [--root DIR] [-u UID] [-g GID] [-h HOME] [-s SHELL] NAME\r\n"); return 2; }
    char ppath[512], gpath[512], spath[512];
    root_path(ppath, root, "/etc/passwd");
    root_path(gpath, root, "/etc/group");
    root_path(spath, root, "/etc/shadow");
    static char pbuf[32768], gbuf[32768], sbuf[32768];
    unsigned long plen = read_file_buf(ppath, pbuf, sizeof(pbuf));
    unsigned long glen = read_file_buf(gpath, gbuf, sizeof(gbuf));
    unsigned long slen0 = read_file_buf(spath, sbuf, sizeof(sbuf));
    char line[512];
    if (find_user_line(pbuf, name, line, sizeof(line)) == 0) {
        outs("lfh-useradd: user exists: ", name); out("\r\n");
        return 1;
    }
    long maxuid = 999;
    const char *p = pbuf;
    while (*p) {
        const char *e = p;
        while (*e && *e != '\n') ++e;
        if (e > p) {
            char tmp[512], uf[64];
            unsigned long n = (unsigned long)(e - p);
            if (n >= sizeof(tmp)) n = sizeof(tmp) - 1;
            for (unsigned long i = 0; i < n; ++i) tmp[i] = p[i];
            tmp[n] = 0;
            if (field_get(tmp, 2, uf, sizeof(uf)) == 0) {
                long v = (long)parseu(uf);
                if (v > maxuid) maxuid = v;
            }
        }
        p = *e ? e + 1 : e;
    }
    long uid = uid_opt >= 0 ? uid_opt : maxuid + 1;
    long gid = gid_opt >= 0 ? gid_opt : uid;
    char home[256], shell[256];
    if (home_opt) scopy(home, home_opt);
    else { scopy(home, "/home/"); sadd(home, name); }
    if (shell_opt) scopy(shell, shell_opt);
    else scopy(shell, "/bin/bash");

    char fullhome[512];
    root_path(fullhome, root, home);
    mkdir_p(fullhome);
    SYS5(NR_fchownat, AT_FDCWD, (long)fullhome, (long)uid, (long)gid, 0);

    if (plen && pbuf[plen - 1] != '\n') pbuf[plen++] = '\n';
    pbuf[plen] = 0;
    char add[512];
    char *q = add;
    scopy(q, name); q += slen(q);
    *q++ = ':'; *q++ = 'x'; *q++ = ':';
    scopy(q, ""); q += 0;
    char num[32];
    unsigned long k = 0; long v = uid;
    do { num[k++] = (char)('0' + (v % 10)); v /= 10; } while (v);
    while (k) *q++ = num[--k];
    *q++ = ':';
    k = 0; v = gid;
    do { num[k++] = (char)('0' + (v % 10)); v /= 10; } while (v);
    while (k) *q++ = num[--k];
    *q++ = ':'; *q++ = ':';
    scopy(q, home); q += slen(q);
    *q++ = ':';
    scopy(q, shell); q += slen(q);
    *q++ = '\n'; *q = 0;
    unsigned long alen = slen(add);
    for (unsigned long i = 0; i < alen; ++i) pbuf[plen++] = add[i];
    pbuf[plen] = 0;
    if (write_file_buf(ppath, pbuf, plen, 0644)) { out("lfh-useradd: cannot write passwd\r\n"); return 1; }

    if (glen && gbuf[glen - 1] != '\n') gbuf[glen++] = '\n';
    q = add;
    scopy(q, name); q += slen(q);
    *q++ = ':'; *q++ = 'x'; *q++ = ':';
    k = 0; v = gid;
    do { num[k++] = (char)('0' + (v % 10)); v /= 10; } while (v);
    while (k) *q++ = num[--k];
    *q++ = ':'; *q++ = '\n'; *q = 0;
    alen = slen(add);
    for (unsigned long i = 0; i < alen; ++i) gbuf[glen++] = add[i];
    gbuf[glen] = 0;
    if (write_file_buf(gpath, gbuf, glen, 0644)) { out("lfh-useradd: cannot write group\r\n"); return 1; }

    if (slen0 && sbuf[slen0 - 1] != '\n') sbuf[slen0++] = '\n';
    q = add;
    scopy(q, name); q += slen(q);
    *q++ = ':'; *q++ = '!'; *q++ = ':';
    *q++ = '1'; *q++ = '9'; *q++ = '0'; *q++ = '0'; *q++ = '0';
    *q++ = ':'; *q++ = '0'; *q++ = ':';
    *q++ = '9'; *q++ = '9'; *q++ = '9'; *q++ = '9'; *q++ = '9';
    *q++ = ':'; *q++ = '7'; *q++ = ':'; *q++ = ':'; *q++ = ':'; *q++ = '\n'; *q = 0;
    alen = slen(add);
    for (unsigned long i = 0; i < alen; ++i) sbuf[slen0++] = add[i];
    sbuf[slen0] = 0;
    if (write_file_buf(spath, sbuf, slen0, 0600)) { out("lfh-useradd: cannot write shadow\r\n"); return 1; }
    out("[lfh-useradd] added "); out(name); out(" uid="); putu((u64)uid); out(" gid="); putu((u64)gid);
    out(" home="); out(home); out("\r\n");
    return 0;
}

static int set_shadow_hash(const char *user, const char *hash, const char *root)
{
    char spath[512];
    root_path(spath, root, "/etc/shadow");
    static char in[32768], outb[32768];
    unsigned long len = read_file_buf(spath, in, sizeof(in));
    unsigned long pos = 0, ol = 0;
    int found = 0;
    while (pos < len) {
        unsigned long st = pos;
        while (pos < len && in[pos] != '\n') ++pos;
        unsigned long en = pos;
        if (pos < len) ++pos;
        const char *line = in + st;
        unsigned long ul = slen(user);
        if (en - st >= ul + 1 && !memcmp(line, user, ul) && line[ul] == ':') {
            const char *c1 = line + ul + 1;
            const char *e2 = c1;
            while (e2 < in + en && *e2 != ':') ++e2;
            for (unsigned long i = 0; i < ul && ol < sizeof(outb) - 1; ++i) outb[ol++] = user[i];
            outb[ol++] = ':';
            for (unsigned long i = 0; hash[i] && ol < sizeof(outb) - 1; ++i) outb[ol++] = hash[i];
            for (const char *p = e2; p < in + en && ol < sizeof(outb) - 1; ++p) outb[ol++] = *p;
            outb[ol++] = '\n';
            found = 1;
        } else {
            for (unsigned long i = st; i < en && ol < sizeof(outb) - 1; ++i) outb[ol++] = in[i];
            outb[ol++] = '\n';
        }
    }
    if (!found) return -1;
    return write_file_buf(spath, outb, ol, 0600);
}

static int app_passwd(int argc, char **argv)
{
    const char *root = "";
    const char *name = 0;
    for (int i = 1; i < argc; ++i) {
        if (seq(argv[i], "--root") && i + 1 < argc) root = argv[++i];
        else if (argv[i][0] != '-') name = argv[i];
        else { out("lfh-passwd: bad option\r\n"); return 2; }
    }
    if (!name) name = "root";
    char ppath[512];
    root_path(ppath, root, "/etc/passwd");
    static char pbuf[32768];
    read_file_buf(ppath, pbuf, sizeof(pbuf));
    char line[512];
    if (find_user_line(pbuf, name, line, sizeof(line)) != 0) {
        outs("lfh-passwd: no such user: ", name); out("\r\n");
        return 1;
    }
    char p1[256], p2[256];
    out("New password: ");
    read_tty_line(0, p1, sizeof(p1), 1);
    out("\r\nRetype new password: ");
    read_tty_line(0, p2, sizeof(p2), 1);
    out("\r\n");
    if (!seq(p1, p2)) { out("lfh-passwd: passwords do not match\r\n"); return 1; }
    if (!*p1) { out("lfh-passwd: empty password rejected\r\n"); return 1; }
    char salt[33], hh[65], hash[128];
    make_salt(salt);
    pw_hash(p1, salt, hh);
    hash[0] = 0;
    scopy(hash, "$lfh1$");
    sadd(hash, salt);
    sadd(hash, "$");
    sadd(hash, hh);
    if (set_shadow_hash(name, hash, root)) { out("lfh-passwd: cannot update shadow\r\n"); return 1; }
    out("[lfh-passwd] password updated for "); out(name); out("\r\n");
    return 0;
}

static int verify_password(const char *pass, const char *hash)
{
    if (!starts(hash, "$lfh1$")) return 0;
    const char *salt = hash + 6;
    const char *dollar = salt;
    while (*dollar && *dollar != '$') ++dollar;
    if (*dollar != '$') return 0;
    char sal[65], calc[65];
    unsigned long sl = (unsigned long)(dollar - salt);
    if (sl >= sizeof(sal)) return 0;
    for (unsigned long i = 0; i < sl; ++i) sal[i] = salt[i];
    sal[sl] = 0;
    pw_hash(pass, sal, calc);
    return seq(calc, dollar + 1);
}

static int app_login(int argc, char **argv)
{
    const char *root = "";
    for (int i = 1; i < argc; ++i) {
        if (seq(argv[i], "--root") && i + 1 < argc) root = argv[++i];
    }
    char ppath[512], spath[512];
    root_path(ppath, root, "/etc/passwd");
    root_path(spath, root, "/etc/shadow");
    static char pbuf[32768], sbuf[32768];
    for (int attempt = 0; attempt < 3; ++attempt) {
        char user[128], pass[256];
        out("lfh login: ");
        if (read_tty_line(0, user, sizeof(user), 0) <= 0) {
            out("\r\n");
            u64 ts[2] = { 1, 0 };
            SYS2(NR_nanosleep, (long)ts, 0);
            return 1;
        }
        out("\r\n");
        if (!user[0]) continue;
        out("Password: ");
        read_tty_line(0, pass, sizeof(pass), 1);
        out("\r\n");
        read_file_buf(ppath, pbuf, sizeof(pbuf));
        read_file_buf(spath, sbuf, sizeof(sbuf));
        char uline[512], sline[512];
        if (find_user_line(pbuf, user, uline, sizeof(uline)) != 0 ||
            find_user_line(sbuf, user, sline, sizeof(sline)) != 0) {
            out("Login incorrect\r\n");
            u64 ts[2] = { 1, 0 };
            SYS2(NR_nanosleep, (long)ts, 0);
            continue;
        }
        char uf[64], uidf[32], gidf[32], homf[256], shf[256], hash[512];
        field_get(uline, 2, uidf, sizeof(uidf));
        field_get(uline, 3, gidf, sizeof(gidf));
        field_get(uline, 5, homf, sizeof(homf));
        field_get(uline, 6, shf, sizeof(shf));
        field_get(sline, 1, hash, sizeof(hash));
        (void)uf;
        if (!verify_password(pass, hash)) {
            out("Login incorrect\r\n");
            u64 ts[2] = { 1, 0 };
            SYS2(NR_nanosleep, (long)ts, 0);
            continue;
        }
        u64 uid = parseu(uidf);
        u64 gid = parseu(gidf);
        SYS2(NR_setgroups, 0, 0);
        SYS1(NR_setgid, (long)gid);
        SYS1(NR_setuid, (long)uid);
        if (SYS1(NR_chdir, (long)homf) < 0) SYS1(NR_chdir, (long)"/");
        static char ehome[300], euser[160], elog[160], eshell[300];
        scopy(ehome, "HOME="); sadd(ehome, homf);
        scopy(euser, "USER="); sadd(euser, user);
        scopy(elog, "LOGNAME="); sadd(elog, user);
        scopy(eshell, "SHELL="); sadd(eshell, shf);
        char *envp[] = {
            ehome, euser, elog, eshell,
            "PATH=/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin",
            "TERM=linux",
            0
        };
        char *av[2] = { shf, 0 };
        SYS3(NR_execve, (long)shf, (long)av, (long)envp);
        outs("lfh-login: cannot execute ", shf); out("\r\n");
        return 1;
    }
    return 1;
}

static const char *applets[] = {
    "echo", "cat", "true", "false", "pwd", "env", "sleep", "uname", "hostname",
    "mkdir", "rmdir", "rm", "cp", "mv", "touch", "ln", "chmod", "chown", "head",
    "tail", "wc", "sort", "uniq", "grep", "seq", "id", "whoami", "yes", "tty",
    "clear", "mount", "umount", "df", "free", "uptime", "sync", "reboot", "poweroff",
    "basename", "dirname", "login", "useradd", "passwd", 0
};

static int run_applet(const char *name, int argc, char **argv, char **envp)
{
    if (seq(name, "echo")) return app_echo(argc, argv);
    if (seq(name, "cat")) return app_cat(argc, argv);
    if (seq(name, "true")) return 0;
    if (seq(name, "false")) return 1;
    if (seq(name, "pwd")) return app_pwd();
    if (seq(name, "env")) return app_env(argc, argv, envp);
    if (seq(name, "sleep")) return app_sleep(argc, argv);
    if (seq(name, "uname")) return app_uname(argc, argv);
    if (seq(name, "hostname")) return app_hostname(argc, argv);
    if (seq(name, "mkdir")) return app_mkdir(argc, argv);
    if (seq(name, "rmdir")) return app_rmdir(argc, argv);
    if (seq(name, "rm")) return app_rm(argc, argv);
    if (seq(name, "cp")) return app_cp(argc, argv);
    if (seq(name, "mv")) return app_mv(argc, argv);
    if (seq(name, "touch")) return app_touch(argc, argv);
    if (seq(name, "ln")) return app_ln(argc, argv);
    if (seq(name, "chmod")) return app_chmod(argc, argv);
    if (seq(name, "chown")) return app_chown(argc, argv);
    if (seq(name, "head")) return lines_show(argc, argv, 0);
    if (seq(name, "tail")) return lines_show(argc, argv, 1);
    if (seq(name, "wc")) return app_wc(argc, argv);
    if (seq(name, "sort")) return app_sort(argc, argv);
    if (seq(name, "uniq")) return app_uniq(argc, argv);
    if (seq(name, "grep")) return app_grep(argc, argv);
    if (seq(name, "seq")) return app_seq(argc, argv);
    if (seq(name, "id")) return app_id();
    if (seq(name, "whoami")) return app_whoami();
    if (seq(name, "yes")) return app_yes();
    if (seq(name, "tty")) return app_tty();
    if (seq(name, "clear")) return app_clear();
    if (seq(name, "mount")) return app_mount(argc, argv);
    if (seq(name, "umount")) return app_umount(argc, argv);
    if (seq(name, "df")) return app_df();
    if (seq(name, "free")) return app_free();
    if (seq(name, "uptime")) return app_uptime();
    if (seq(name, "sync")) return app_sync();
    if (seq(name, "reboot")) { do_reboot(0); return 1; }
    if (seq(name, "poweroff")) { do_reboot(1); return 1; }
    if (seq(name, "login")) return app_login(argc, argv);
    if (seq(name, "useradd")) return app_useradd(argc, argv);
    if (seq(name, "passwd")) return app_passwd(argc, argv);
    if (seq(name, "basename")) {
        if (argc < 2) return 2;
        const char *b = base(argv[1]);
        if (!*b) b = "/";
        out(b); out("\r\n");
        return 0;
    }
    if (seq(name, "dirname")) {
        if (argc < 2) return 2;
        char tmp[512];
        scopy(tmp, argv[1]);
        unsigned long n = slen(tmp);
        while (n > 1 && tmp[n - 1] == '/') tmp[--n] = 0;
        while (n > 0 && tmp[n - 1] != '/') --n;
        if (n == 0) outn(".", 1);
        else { while (n > 1 && tmp[n - 1] == '/') --n; outn(tmp, n); }
        out("\r\n");
        return 0;
    }
    return -1;
}

int lfh_main(int argc, char **argv, char **envp)
{
    if (argc < 1 || !argv || !argv[0]) return 2;
    const char *n = base(argv[0]);
    if (seq(n, "lfh-core") || seq(n, "lfh-coreutils")) {
        if (argc < 2) {
            out("lfh-core: applets:");
            for (int i = 0; applets[i]; ++i) { outn(" ", 1); out(applets[i]); }
            out("\r\n");
            return 2;
        }
        n = argv[1];
        argv[1] = argv[0];
        ++argv;
        --argc;
    } else if (starts(n, "lfh-")) {
        n += 4;
    }
    if (seq(n, "lfh-core") || seq(n, "lfh-coreutils")) n += 4;
    int rc = run_applet(n, argc, argv, envp);
    if (rc < 0) { outs("lfh-core: unknown applet: ", n); out("\r\n"); return 2; }
    return rc;
}
