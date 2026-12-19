typedef unsigned char u8;
typedef unsigned long long u64;

__asm__(".global _start\n"
    "_start:\n"
    "  xorl %ebp,%ebp\n"
    "  movq (%rsp),%rdi\n"
    "  leaq 8(%rsp),%rsi\n"
    "  andq $-16,%rsp\n"
    "  call lfh_main\n"
    "  movq %rax,%rdi\n"
    "  movq $60,%rax\n"
    "  syscall\n"
    "  hlt\n");

#define SYS0(n) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n) : "rcx","r11","memory"); r; })
#define SYS1(n,a) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a) : "rcx","r11","memory"); r; })
#define SYS3(n,a,b,c) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c) : "rcx","r11","memory"); r; })
#define SYS4(n,a,b,c,d) ({ long r; register long r10 __asm__("r10")=(d); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10) : "rcx","r11","memory"); r; })

#define NR_read 0
#define NR_write 1
#define NR_openat 257
#define NR_close 3
#define AT_FDCWD (-100)
#define O_RDONLY 0

static unsigned long slen(const char *s)
{
    unsigned long n = 0;
    while (s[n]) ++n;
    return n;
}

static void putn(const char *s, unsigned long n)
{
    while (n) {
        long w = SYS3(NR_write, 1, (long)s, n);
        if (w <= 0) return;
        s += w;
        n -= (unsigned long)w;
    }
}

static void put(const char *s) { putn(s, slen(s)); }

static int show(const char *path)
{
    int fd = 0;
    if (!(path[0] == '-' && path[1] == 0)) {
        fd = (int)SYS4(NR_openat, AT_FDCWD, (long)path, O_RDONLY, 0);
        if (fd < 0) { put("lfh-cat: cannot open "); put(path); put("\r\n"); return 1; }
    }
    static char buf[8192];
    for (;;) {
        long n = SYS3(NR_read, fd, (long)buf, sizeof(buf));
        if (n < 0) { put("lfh-cat: read error "); put(path); put("\r\n"); if (fd) SYS1(NR_close, fd); return 1; }
        if (!n) break;
        putn(buf, (unsigned long)n);
    }
    if (fd) SYS1(NR_close, fd);
    return 0;
}

int lfh_main(int argc, char **argv)
{
    if (argc < 2) return show("-");
    int rc = 0;
    for (int i = 1; i < argc; ++i) if (show(argv[i])) rc = 1;
    return rc;
}
