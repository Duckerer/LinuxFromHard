typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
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

#define SYS1(n,a) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a) : "rcx","r11","memory"); r; })
#define SYS2(n,a,b) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b) : "rcx","r11","memory"); r; })
#define SYS3(n,a,b,c) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c) : "rcx","r11","memory"); r; })
#define SYS4(n,a,b,c,d) ({ long r; register long r10 __asm__("r10")=(d); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10) : "rcx","r11","memory"); r; })

#define NR_write 1
#define NR_nanosleep 35
#define NR_unlink 87
#define NR_mknodat 259
#define NR_symlinkat 266
#define AT_FDCWD (-100)
#define S_IFCHR 0020000
#define S_IFBLK 0060000

static unsigned long slen(const char *s)
{
    unsigned long n = 0;
    while (s[n]) ++n;
    return n;
}

static void out(const char *s)
{
    long done = 0, len = (long)slen(s);
    while (done < len) {
        long n = SYS3(NR_write, 1, (long)(s + done), (long)(len - done));
        if (n <= 0) break;
        done += n;
    }
}

static void linkdev(const char *target, const char *link)
{
    SYS1(NR_unlink, (long)link);
    SYS2(NR_symlinkat, (long)target, (long)link);
}

static void node(int major, int minor, int mode, const char *path)
{
    u64 dev = ((u64)major << 8) | ((u64)minor & 0xff) | (((u64)minor & ~0xffULL) << 12);
    SYS4(NR_mknodat, AT_FDCWD, (long)path, (mode | 0666), (long)dev);
}

int lfh_main(int argc, char **argv)
{
    (void)argc; (void)argv;
    node(1, 3, S_IFCHR, "/dev/null");
    node(1, 5, S_IFCHR, "/dev/zero");
    node(1, 7, S_IFCHR, "/dev/full");
    node(1, 8, S_IFCHR, "/dev/random");
    node(1, 9, S_IFCHR, "/dev/urandom");
    node(5, 0, S_IFCHR, "/dev/tty");
    node(4, 0, S_IFCHR, "/dev/tty0");
    node(5, 1, S_IFCHR, "/dev/console");
    node(1, 1, S_IFCHR, "/dev/mem");
    node(1, 2, S_IFCHR, "/dev/kmem");
    linkdev("/proc/self/fd", "/dev/fd");
    linkdev("/proc/self/fd/0", "/dev/stdin");
    linkdev("/proc/self/fd/1", "/dev/stdout");
    linkdev("/proc/self/fd/2", "/dev/stderr");
    linkdev("/proc/kcore", "/dev/core");
    out("[lfh-devd] device nodes ready\r\n");
    for (;;) {
        u64 ts[2] = { 3600, 0 };
        SYS2(NR_nanosleep, (long)ts, 0);
    }
    return 0;
}
