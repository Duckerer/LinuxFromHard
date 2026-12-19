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

static unsigned long slen(const char *s);
static int seq(const char *a, const char *b);

#define NR_read 0
#define NR_write 1
#define NR_close 3
#define NR_ioctl 16
#define NR_nanosleep 35
#define NR_getpid 39
#define NR_execve 59
#define NR_chdir 80
#define NR_getuid 102
#define NR_setuid 105
#define NR_setgid 106
#define NR_geteuid 107
#define NR_setgroups 116
#define NR_openat 257
#define NR_exit_group 231
#define AT_FDCWD (-100)
#define O_RDONLY 0
#define TCGETS 0x5401
#define TCSETS 0x5402
#define LFLAG_ECHO 0000010

struct termios_min {
    u32 iflag, oflag, cflag, lflag;
    u8 line;
    u8 cc[32];
    u32 ispeed, ospeed;
};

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

static unsigned long slen(const char *s) { unsigned long n = 0; while (s[n]) ++n; return n; }
static int seq(const char *a, const char *b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }
static void scopy(char *d, const char *s) { while (*s) *d++ = *s++; *d = 0; }
static void sadd(char *d, const char *s) { while (*d) ++d; while (*s) *d++ = *s++; *d = 0; }
static const char *base(const char *p) { const char *r = p; while (*p) { if (*p == '/') r = p + 1; ++p; } return r; }

static int memeq(const char *a, const char *b, unsigned long n)
{
    for (unsigned long i = 0; i < n; ++i) if (a[i] != b[i]) return 0;
    return 1;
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

static void err(const char *a, const char *b)
{
    out(a);
    if (b) out(b);
    out("\r\n");
}

static u64 parseu(const char *s)
{
    u64 v = 0;
    while (*s >= '0' && *s <= '9') v = v * 10 + (u64)(*s++ - '0');
    return v;
}

static long readfile(const char *path, char *buf, unsigned long cap)
{
    int fd = (int)SYS4(NR_openat, AT_FDCWD, (long)path, O_RDONLY, 0);
    if (fd < 0) return -1;
    unsigned long total = 0;
    while (total < cap - 1) {
        long n = SYS3(NR_read, fd, (long)(buf + total), (long)(cap - 1 - total));
        if (n <= 0) break;
        total += (unsigned long)n;
    }
    SYS1(NR_close, fd);
    buf[total] = 0;
    return (long)total;
}

static int field_get(const char *line, int idx, char *outb, unsigned long cap)
{
    const char *p = line;
    for (int i = 0; i < idx; ++i) {
        while (*p && *p != ':' && *p != '\n') ++p;
        if (*p != ':') return -1;
        ++p;
    }
    unsigned long n = 0;
    while (*p && *p != ':' && *p != '\n') {
        if (n < cap - 1) outb[n++] = *p;
        ++p;
    }
    outb[n] = 0;
    return 0;
}

static int find_line(const char *buf, int by_uid, const char *name, u64 uid, char *outb, unsigned long cap)
{
    const char *p = buf;
    while (*p) {
        const char *e = p;
        while (*e && *e != '\n') ++e;
        unsigned long n = (unsigned long)(e - p);
        char tmp[1024];
        if (n >= sizeof(tmp)) n = sizeof(tmp) - 1;
        for (unsigned long i = 0; i < n; ++i) tmp[i] = p[i];
        tmp[n] = 0;
        if (by_uid) {
            char uf[32];
            if (field_get(tmp, 2, uf, sizeof(uf)) == 0 && parseu(uf) == uid) {
                unsigned long k = (unsigned long)(e - p);
                if (k >= cap) k = cap - 1;
                for (unsigned long i = 0; i < k; ++i) outb[i] = p[i];
                outb[k] = 0;
                return 0;
            }
        } else {
            char nf[128];
            if (field_get(tmp, 0, nf, sizeof(nf)) == 0 && seq(nf, name)) {
                unsigned long k = (unsigned long)(e - p);
                if (k >= cap) k = cap - 1;
                for (unsigned long i = 0; i < k; ++i) outb[i] = p[i];
                outb[k] = 0;
                return 0;
            }
        }
        p = *e ? e + 1 : e;
    }
    return -1;
}

static int read_hidden(char *buf, unsigned long cap)
{
    struct termios_min t, saved;
    int restore = 0;
    if (SYS3(NR_ioctl, 0, TCGETS, (long)&saved) == 0) {
        t = saved;
        t.lflag &= ~LFLAG_ECHO;
        SYS3(NR_ioctl, 0, TCSETS, (long)&t);
        restore = 1;
    }
    unsigned long n = 0;
    for (;;) {
        u8 c = 0;
        long r = SYS3(NR_read, 0, (long)&c, 1);
        if (r <= 0) break;
        if (c == '\n' || c == '\r') break;
        if (c == 0x7f || c == 0x08) { if (n) --n; continue; }
        if (n + 1 < cap) buf[n++] = (char)c;
    }
    buf[n] = 0;
    if (restore) SYS3(NR_ioctl, 0, TCSETS, (long)&saved);
    return (int)n;
}

static int verify_password(const char *pass, const char *hash)
{
    if (!memeq(hash, "$lfh1$", 6)) return 0;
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
    const char *want = dollar + 1;
    unsigned long wl = slen(want);
    if (wl != slen(calc)) return 0;
    return memeq(calc, want, wl);
}

static int auth_user(const char *username, const char *prompt, int tries)
{
    static char sbuf[32768];
    if (readfile("/etc/shadow", sbuf, sizeof(sbuf)) < 0) {
        out("cannot read /etc/shadow\r\n");
        return 0;
    }
    char line[1024], hash[512];
    if (find_line(sbuf, 0, username, 0, line, sizeof(line)) != 0) {
        out("no such user\r\n");
        return 0;
    }
    if (field_get(line, 1, hash, sizeof(hash)) != 0) return 0;
    for (int i = 0; i < tries; ++i) {
        char pass[256];
        out(prompt);
        read_hidden(pass, sizeof(pass));
        out("\r\n");
        if (verify_password(pass, hash)) return 1;
        out("Authentication failure\r\n");
        u64 ts[2] = { 1, 0 };
        SYS2(NR_nanosleep, (long)ts, 0);
    }
    return 0;
}

static int exec_path(char **av, char **envp)
{
    int has_slash = 0;
    for (const char *p = av[0]; *p; ++p) if (*p == '/') has_slash = 1;
    if (has_slash) {
        SYS3(NR_execve, (long)av[0], (long)av, (long)envp);
        return -1;
    }
    static const char *dirs[] = { "/usr/local/bin", "/usr/bin", "/bin", "/usr/sbin", "/sbin", 0 };
    for (int i = 0; dirs[i]; ++i) {
        char full[512];
        scopy(full, dirs[i]);
        sadd(full, "/");
        sadd(full, av[0]);
        SYS3(NR_execve, (long)full, (long)av, (long)envp);
    }
    return -1;
}

static char *env_root[] = {
    "HOME=/root",
    "USER=root",
    "LOGNAME=root",
    "SHELL=/bin/bash",
    "PATH=/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin",
    "TERM=linux",
    0
};

static int app_sudo(int argc, char **argv, char **envp)
{
    (void)envp;
    if (argc < 2) {
        out("usage: sudo COMMAND [ARGS...]\r\n");
        return 2;
    }
    u64 ruid = (u64)SYS0(NR_getuid);
    if (ruid != 0) {
        static char pbuf[32768], line[1024], name[128], uidf[32];
        if (readfile("/etc/passwd", pbuf, sizeof(pbuf)) < 0) {
            out("lfh-sudo: cannot read /etc/passwd\r\n");
            return 1;
        }
        if (find_line(pbuf, 1, 0, ruid, line, sizeof(line)) != 0) {
            out("lfh-sudo: no user for current uid\r\n");
            return 1;
        }
        if (field_get(line, 0, name, sizeof(name)) != 0) return 1;
        (void)uidf;
        char prompt[200];
        scopy(prompt, "[sudo] password for ");
        sadd(prompt, name);
        sadd(prompt, ": ");
        if (!auth_user(name, prompt, 3)) {
            out("lfh-sudo: authentication failed\r\n");
            return 1;
        }
    }
    SYS2(NR_setgroups, 0, 0);
    SYS1(NR_setgid, 0);
    SYS1(NR_setuid, 0);
    char *av[64];
    int n = 0;
    for (int i = 1; i < argc && n < 63; ++i) av[n++] = argv[i];
    av[n] = 0;
    exec_path(av, env_root);
    err("lfh-sudo: command not found: ", av[0]);
    return 127;
}

static int app_su(int argc, char **argv, char **envp)
{
    (void)envp;
    const char *name = "root";
    const char *cmd = 0;
    int login = 0;
    for (int i = 1; i < argc; ++i) {
        if (seq(argv[i], "-") || seq(argv[i], "-l") || seq(argv[i], "--login")) login = 1;
        else if (seq(argv[i], "-c") && i + 1 < argc) cmd = argv[++i];
        else if (argv[i][0] != '-') name = argv[i];
        else { out("usage: su [-l] [-c COMMAND] [USER]\r\n"); return 2; }
    }
    (void)login;
    static char pbuf[32768], line[1024];
    if (readfile("/etc/passwd", pbuf, sizeof(pbuf)) < 0) {
        out("su: cannot read /etc/passwd\r\n");
        return 1;
    }
    if (find_line(pbuf, 0, name, 0, line, sizeof(line)) != 0) {
        err("su: unknown user: ", name);
        return 1;
    }
    char uidf[32], gidf[32], homf[256], shf[256];
    if (field_get(line, 2, uidf, sizeof(uidf)) != 0 ||
        field_get(line, 3, gidf, sizeof(gidf)) != 0 ||
        field_get(line, 5, homf, sizeof(homf)) != 0 ||
        field_get(line, 6, shf, sizeof(shf)) != 0) {
        out("su: bad passwd entry\r\n");
        return 1;
    }
    u64 uid = parseu(uidf), gid = parseu(gidf);
    u64 ruid = (u64)SYS0(NR_getuid);
    if (ruid != 0 && ruid != uid) {
        if (!auth_user(name, "Password: ", 3)) {
            out("su: authentication failure\r\n");
            return 1;
        }
    }
    SYS2(NR_setgroups, 0, 0);
    SYS1(NR_setgid, (long)gid);
    SYS1(NR_setuid, (long)uid);
    if (SYS1(NR_chdir, (long)homf) < 0) SYS1(NR_chdir, (long)"/");
    static char ehome[300], euser[160], elog[160], eshell[300];
    scopy(ehome, "HOME="); sadd(ehome, homf);
    scopy(euser, "USER="); sadd(euser, name);
    scopy(elog, "LOGNAME="); sadd(elog, name);
    scopy(eshell, "SHELL="); sadd(eshell, shf);
    char *envp2[] = {
        ehome, euser, elog, eshell,
        "PATH=/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin",
        "TERM=linux",
        0
    };
    char *av[4];
    av[0] = shf;
    if (cmd) { av[1] = "-c"; av[2] = (char *)cmd; av[3] = 0; }
    else av[1] = 0;
    SYS3(NR_execve, (long)shf, (long)av, (long)envp2);
    err("su: cannot execute ", shf);
    return 1;
}

int lfh_main(int argc, char **argv, char **envp)
{
    if (argc < 1 || !argv || !argv[0]) return 2;
    const char *n = base(argv[0]);
    if ((n[0] == 'l' && n[1] == 'f' && n[2] == 'h' && n[3] == '-')) n += 4;
    if (seq(n, "sudo")) return app_sudo(argc, argv, envp);
    if (seq(n, "su")) return app_su(argc, argv, envp);
    return 2;
}
