typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long isize;

__asm__(".global _start\n"
    "_start:\n"
    "  xorl %ebp,%ebp\n"
    "  movq (%rsp),%rdi\n"
    "  leaq 8(%rsp),%rsi\n"
    "  leaq 16(%rsp,%rdi,8),%rdx\n"
    "  andq $-16,%rsp\n"
    "  call main\n"
    "  movl %eax,%edi\n"
    "  movl $231,%eax\n"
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
#define NR_dup2 33
#define NR_fork 57
#define NR_execve 59
#define NR_exit 60
#define NR_wait4 61
#define NR_chdir 80
#define NR_getcwd 79
#define NR_pipe2 293
#define AT_FDCWD (-100)
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 0100
#define O_TRUNC 01000
#define O_APPEND 02000
#define O_CLOEXEC 02000000

#define MAX_ARG 32
#define MAX_LINE 512
#define MAX_CMD 8

static const char *search[] = { "/bin", "/usr/bin", "/sbin", "/usr/sbin", 0 };
static char *envp[] = {
    "PATH=/bin:/usr/bin:/sbin:/usr/sbin",
    "HOME=/root",
    "TERM=linux",
    0
};

struct cmd {
    char *argv[MAX_ARG];
    char *in;
    char *out;
    int append;
};

static unsigned long slen(const char *s)
{
    unsigned long n = 0;
    while (s[n]) ++n;
    return n;
}

static int seq(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

static void copy(void *d, const void *s, unsigned long n)
{
    __asm__ volatile("cld; rep movsb" : "+D"(d), "+S"(s), "+c"(n) :: "memory");
}

static void zero(void *d, unsigned long n)
{
    __asm__ volatile("cld; rep stosb" : "+D"(d), "+c"(n) : "a"(0) : "memory");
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

static long read_retry(int fd, void *buf, unsigned long n)
{
    long r;
    do { r = SYS3(NR_read, fd, (long)buf, (long)n); } while (r == -4);
    return r;
}

static long wait_retry(long pid, int *st)
{
    long r;
    do { r = SYS4(NR_wait4, pid, (long)st, 0, 0); } while (r == -4);
    return r;
}

static void join(const char *dir, const char *name, char *o)
{
    copy(o, dir, slen(dir) + 1);
    char *p = o + slen(o);
    *p++ = '/';
    copy(p, name, slen(name) + 1);
}

static void cmd_pwd(void)
{
    char buf[256];
    long n = SYS2(NR_getcwd, (long)buf, sizeof(buf));
    if (n > 0) { out(buf); out("\r\n"); }
}

static void cmd_echo(char **av)
{
    for (int i = 1; av[i]; ++i) {
        if (i > 1) out(" ");
        out(av[i]);
    }
    out("\r\n");
}

static int child_builtin(struct cmd *c)
{
    if (seq(c->argv[0], "echo")) { cmd_echo(c->argv); return 1; }
    if (seq(c->argv[0], "pwd")) { cmd_pwd(); return 1; }
    if (seq(c->argv[0], "cd")) {
        SYS1(NR_chdir, (long)(c->argv[1] ? c->argv[1] : "/root"));
        return 1;
    }
    return 0;
}

static void redirect(struct cmd *c)
{
    if (c->in) {
        int fd = (int)SYS4(NR_openat, AT_FDCWD, (long)c->in, O_RDONLY, 0644);
        if (fd >= 0 && fd != 0) { SYS2(NR_dup2, fd, 0); SYS1(NR_close, fd); }
    }
    if (c->out) {
        int flags = O_WRONLY | O_CREAT | (c->append ? O_APPEND : O_TRUNC);
        int fd = (int)SYS4(NR_openat, AT_FDCWD, (long)c->out, flags, 0644);
        if (fd >= 0 && fd != 1) { SYS2(NR_dup2, fd, 1); SYS1(NR_close, fd); }
    }
}

static void external(struct cmd *c)
{
    char full[256];
    if (c->argv[0][0] == '/') {
        SYS3(NR_execve, (long)c->argv[0], (long)c->argv, (long)envp);
    } else {
        for (int i = 0; search[i]; ++i) {
            join(search[i], c->argv[0], full);
            SYS3(NR_execve, (long)full, (long)c->argv, (long)envp);
        }
    }
    out("lfh-sh: not found: ");
    out(c->argv[0]);
    out("\r\n");
}

static int parse_seg(char *p, struct cmd *c)
{
    zero(c, sizeof(*c));
    int ac = 0;
    while (*p) {
        while (*p == ' ' || *p == '\t') ++p;
        if (!*p) break;
        if (*p == '<') {
            ++p;
            while (*p == ' ' || *p == '\t') ++p;
            c->in = p;
        } else if (*p == '>') {
            ++p;
            if (*p == '>') { c->append = 1; ++p; }
            while (*p == ' ' || *p == '\t') ++p;
            c->out = p;
        } else {
            if (ac < MAX_ARG - 1) c->argv[ac++] = p;
        }
        while (*p && *p != ' ' && *p != '\t') ++p;
        if (*p) *p++ = 0;
    }
    c->argv[ac] = 0;
    return ac;
}

static void pipeline(struct cmd *cmds, int n)
{
    int pipe_fds[MAX_CMD][2];
    long pids[MAX_CMD];
    int prev = -1;

    for (int i = 0; i < n; ++i) {
        if (i < n - 1 && SYS2(NR_pipe2, (long)pipe_fds[i], O_CLOEXEC) < 0) {
            out("lfh-sh: pipe failed\r\n");
            if (prev >= 0) SYS1(NR_close, prev);
            return;
        }
        long pid = SYS0(NR_fork);
        if (pid == 0) {
            if (prev >= 0) { SYS2(NR_dup2, prev, 0); SYS1(NR_close, prev); }
            if (i < n - 1) {
                SYS2(NR_dup2, pipe_fds[i][1], 1);
                SYS1(NR_close, pipe_fds[i][0]);
                SYS1(NR_close, pipe_fds[i][1]);
            }
            redirect(&cmds[i]);
            if (!child_builtin(&cmds[i])) external(&cmds[i]);
            SYS1(NR_exit, 0);
        }
        pids[i] = pid;
        if (prev >= 0) SYS1(NR_close, prev);
        if (i < n - 1) {
            SYS1(NR_close, pipe_fds[i][1]);
            prev = pipe_fds[i][0];
        }
    }
    if (prev >= 0) SYS1(NR_close, prev);

    int status = 0;
    for (int i = 0; i < n; ++i) wait_retry(pids[i], &status);
}

int main(void)
{
    char line[MAX_LINE], buf[MAX_LINE];
    struct cmd cmds[MAX_CMD];

    for (;;) {
        out("lfh-sh# ");
        int n = 0;
        for (;;) {
            char c;
            long r = read_retry(0, &c, 1);
            if (r <= 0) return 0;
            if (c == '\n') { line[n] = 0; break; }
            if (c == '\r') continue;
            if (n < MAX_LINE - 1) line[n++] = c;
        }
        copy(buf, line, slen(line) + 1);

        int nc = 0;
        char *p = buf;
        while (*p && nc < MAX_CMD) {
            char *seg = p;
            while (*p && *p != '|') ++p;
            if (*p == '|') { *p = 0; ++p; }
            parse_seg(seg, &cmds[nc]);
            ++nc;
        }
        if (!nc || !cmds[0].argv[0]) continue;
        if (nc == 1 && !cmds[0].in && !cmds[0].out && seq(cmds[0].argv[0], "exit"))
            return 0;
        pipeline(cmds, nc);
    }
    return 0;
}
