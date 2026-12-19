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
#define SYS3(n,a,b,c) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c) : "rcx","r11","memory"); r; })
#define SYS4(n,a,b,c,d) ({ long r; register long r10 __asm__("r10")=(d); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10) : "rcx","r11","memory"); r; })

#define NR_read 0
#define NR_write 1
#define NR_openat 257
#define NR_close 3
#define NR_fork 57
#define NR_execve 59
#define NR_wait4 61
#define NR_exit 60
#define NR_setsid 112
#define NR_ioctl 16
#define AT_FDCWD (-100)
#define O_RDONLY 0

#define MAX_SVC 32
#define MAX_ARG 16

struct svc {
    char name[64];
    char *argv[MAX_ARG];
    long pid;
};

static struct svc services[MAX_SVC];
static int nservices = 0;

static char *envp[] = {
    "PATH=/bin:/usr/bin:/sbin:/usr/sbin",
    "HOME=/root",
    "TERM=linux",
    0
};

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

static void say(const char *a, const char *b)
{
    out("[lfh-svcs] ");
    out(a);
    out(": ");
    out(b);
    out("\r\n");
}

static void start(struct svc *s)
{
    long pid = SYS0(NR_fork);
    if (pid == 0) {
        SYS0(NR_setsid);
        SYS3(NR_ioctl, 0, 0x540E, 0);
        SYS3(NR_execve, (long)s->argv[0], (long)s->argv, (long)envp);
        SYS1(NR_exit, 127);
    }
    s->pid = pid;
    say("start", s->name);
}

int lfh_main(int argc, char **argv)
{
    (void)argc; (void)argv;
    int fd = (int)SYS4(NR_openat, AT_FDCWD, (long)"/etc/lfh/services", O_RDONLY, 0);
    if (fd < 0) { say("no services file", "/etc/lfh/services"); return 1; }

    static char buf[16384];
    long nread = SYS3(NR_read, fd, (long)buf, sizeof(buf) - 1);
    SYS1(NR_close, fd);
    if (nread <= 0) return 1;
    buf[nread] = 0;

    char *cur = buf;
    while (*cur && nservices < MAX_SVC) {
        char *end = cur;
        while (*end && *end != '\n') ++end;
        char save = *end;
        if (save) *end = 0;

        char *eq = cur;
        while (*eq && *eq != '=') ++eq;
        if (*eq) {
            struct svc *s = &services[nservices];
            int k = 0;
            while (cur + k < eq && k < 63) { s->name[k] = cur[k]; ++k; }
            s->name[k] = 0;
            *eq = 0;
            char *p = eq + 1;
            int a = 0;
            while (*p && a < MAX_ARG - 1) {
                while (*p == ' ' || *p == '\t') ++p;
                if (!*p) break;
                s->argv[a++] = p;
                while (*p && *p != ' ' && *p != '\t') ++p;
                if (*p) *p++ = 0;
            }
            s->argv[a] = 0;
            if (a > 0) { start(s); ++nservices; }
        }
        if (save) *end = '\n';
        cur = end + (save ? 1 : 0);
    }

    for (;;) {
        int status = 0;
        long pid = SYS4(NR_wait4, -1, (long)&status, 0, 0);
        if (pid <= 0) continue;
        for (int i = 0; i < nservices; ++i) {
            if (services[i].pid == pid) {
                say("restart", services[i].name);
                start(&services[i]);
                break;
            }
        }
    }
    return 0;
}
