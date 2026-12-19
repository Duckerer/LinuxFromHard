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

#define SYS0(n) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n) : "rcx","r11","memory"); r; })
#define SYS1(n,a) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a) : "rcx","r11","memory"); r; })
#define SYS2(n,a,b) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b) : "rcx","r11","memory"); r; })
#define SYS3(n,a,b,c) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c) : "rcx","r11","memory"); r; })
#define SYS4(n,a,b,c,d) ({ long r; register long r10 __asm__("r10")=(d); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10) : "rcx","r11","memory"); r; })

#define NR_read 0
#define NR_write 1
#define NR_openat 257
#define NR_close 3
#define NR_wait4 61
#define NR_mkdir 83
#define NR_exit 60
#define AT_FDCWD (-100)
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 0100
#define O_APPEND 02000

int lfh_main(int argc, char **argv)
{
    (void)argc; (void)argv;
    SYS2(NR_mkdir, (long)"/var/log", 0755);

    int dbg = (int)SYS4(NR_openat, AT_FDCWD, (long)"/tmp/logd-debug", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (dbg >= 0) { SYS3(NR_write, dbg, (long)"start\n", 6); SYS1(NR_close, dbg); }
    int src = (int)SYS4(NR_openat, AT_FDCWD, (long)"/dev/kmsg", O_RDONLY, 0);
    if (src < 0) {
        dbg = (int)SYS4(NR_openat, AT_FDCWD, (long)"/tmp/logd-debug", O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (dbg >= 0) { SYS3(NR_write, dbg, (long)"no-kmsg\n", 8); SYS1(NR_close, dbg); }
        for (;;) SYS0(29);
    }

    int dst = (int)SYS4(NR_openat, AT_FDCWD, (long)"/var/log/lfh-kmsg.log",
                        O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (dst < 0) {
        SYS2(NR_mkdir, (long)"/var/log", 0755);
        dst = (int)SYS4(NR_openat, AT_FDCWD, (long)"/var/log/lfh-kmsg.log",
                        O_WRONLY | O_CREAT | O_APPEND, 0644);
    }
    if (dst < 0) {
        dst = (int)SYS4(NR_openat, AT_FDCWD, (long)"/tmp/lfh-kmsg.log",
                        O_WRONLY | O_CREAT | O_APPEND, 0644);
    }
    if (dst < 0) {
        SYS1(NR_close, src);
        return 1;
    }

    static char buf[2048];
    for (;;) {
        long n = SYS3(NR_read, src, (long)buf, sizeof(buf));
        if (n <= 0) {
            int status = 0;
            SYS4(NR_wait4, -1, (long)&status, 1, 0);
            continue;
        }
        long done = 0;
        while (done < n) {
            long w = SYS3(NR_write, dst, (long)(buf + done), (long)(n - done));
            if (w <= 0) break;
            done += w;
        }
    }
    return 0;
}
