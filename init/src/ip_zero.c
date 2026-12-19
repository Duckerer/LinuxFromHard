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
#define SYS3(n,a,b,c) ({ long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c) : "rcx","r11","memory"); r; })

#define NR_write 1
#define NR_ioctl 16
#define NR_socket 41
#define NR_close 3
#define AF_INET 2
#define SOCK_DGRAM 2
#define IFREQ_SZ 40
#define SIOCGIFCONF 0x8912u
#define SIOCGIFADDR 0x8915u
#define SIOCSIFADDR 0x8916u
#define SIOCGIFFLAGS 0x8913u
#define SIOCSIFFLAGS 0x8914u
#define SIOCGIFHWADDR 0x8927u
#define SIOCGIFNETMASK 0x891Bu
#define SIOCADDRT 0x890Bu
#define IFF_UP 1

static int seq(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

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

static void putip(u32 a)
{
    u8 *p = (u8 *)&a;
    for (int i = 0; i < 4; ++i) {
        u32 v = p[i];
        char t[4];
        unsigned long k = 0;
        do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v);
        while (k) SYS3(NR_write, 1, (long)&t[--k], 1);
        if (i < 3) SYS3(NR_write, 1, (long)".", 1);
    }
}

static u32 parseip(const char *s)
{
    u32 v = 0;
    for (int part = 0; part < 4; ++part) {
        u32 x = 0;
        while (*s >= '0' && *s <= '9') x = x * 10u + (u32)(*s++ - '0');
        v |= x << (part * 8);
        if (part < 3) ++s;
    }
    return v;
}

static void put16(u8 *p, u16 v) { p[0] = (u8)v; p[1] = (u8)(v >> 8); }
static void put32(u8 *p, u32 v)
{
    p[0] = (u8)v; p[1] = (u8)(v >> 8); p[2] = (u8)(v >> 16); p[3] = (u8)(v >> 24);
}
static u32 get32(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static void setname(u8 *req, const char *name)
{
    for (unsigned i = 0; i < 16; ++i) req[i] = 0;
    unsigned i = 0;
    while (name[i] && i < 15) { req[i] = (u8)name[i]; ++i; }
}

static void setaddr(u8 *req, u32 ip)
{
    put16(req + 16, AF_INET);
    put32(req + 20, ip);
}

static long io(int fd, unsigned long req, void *arg) { return SYS3(NR_ioctl, fd, req, (long)arg); }

static int show_addrs(int fd)
{
    static u8 list[8192];
    u8 cf[16];
    for (unsigned i = 0; i < 16; ++i) cf[i] = 0;
    put32(cf, sizeof(list));
    *(u64 *)(cf + 8) = (u64)list;
    if (io(fd, SIOCGIFCONF, cf) < 0) { put("lfh-ip: SIOCGIFCONF failed\r\n"); return 1; }
    int used = (int)get32(cf);
    for (int off = 0; off + IFREQ_SZ <= used; off += IFREQ_SZ) {
        u8 req[IFREQ_SZ];
        for (unsigned i = 0; i < IFREQ_SZ; ++i) req[i] = list[off + i];
        u8 hw[IFREQ_SZ], mask[IFREQ_SZ], flags[IFREQ_SZ];
        for (unsigned i = 0; i < IFREQ_SZ; ++i) hw[i] = mask[i] = flags[i] = 0;
        for (unsigned i = 0; i < 16; ++i) hw[i] = mask[i] = flags[i] = req[i];
        put((const char *)req);
        put("  HW ");
        if (io(fd, SIOCGIFHWADDR, hw) == 0)
            for (int i = 0; i < 6; ++i) {
                u8 b = hw[18 + i];
                char t[3];
                t[0] = "0123456789abcdef"[b >> 4];
                t[1] = "0123456789abcdef"[b & 15];
                t[2] = 0;
                put(t);
                if (i < 5) put(":");
            }
        else put("?");
        put("  inet ");
        putip(get32(req + 20));
        if (io(fd, SIOCGIFNETMASK, mask) == 0) { put("/"); putip(get32(mask + 20)); }
        put("  ");
        if (io(fd, SIOCGIFFLAGS, flags) == 0 && (*(u16 *)(flags + 16) & IFF_UP)) put("UP");
        else put("DOWN");
        put("\r\n");
    }
    return 0;
}

static int cmd_up(int fd, const char *name, int up)
{
    u8 req[IFREQ_SZ];
    for (unsigned i = 0; i < IFREQ_SZ; ++i) req[i] = 0;
    setname(req, name);
    if (io(fd, SIOCGIFFLAGS, req) < 0) { put("lfh-ip: no such interface\r\n"); return 1; }
    u16 f = *(u16 *)(req + 16);
    if (up) f |= IFF_UP; else f &= (u16)~IFF_UP;
    *(u16 *)(req + 16) = f;
    if (io(fd, SIOCSIFFLAGS, req) < 0) { put("lfh-ip: SIOCSIFFLAGS failed\r\n"); return 1; }
    return 0;
}

static int cmd_addr_add(int fd, const char *ip, const char *name)
{
    u8 req[IFREQ_SZ];
    for (unsigned i = 0; i < IFREQ_SZ; ++i) req[i] = 0;
    setname(req, name);
    setaddr(req, parseip(ip));
    if (io(fd, SIOCSIFADDR, req) < 0) { put("lfh-ip: SIOCSIFADDR failed\r\n"); return 1; }
    return 0;
}

static int cmd_route(int fd, const char *dst, const char *gw)
{
    u8 rt[80];
    for (unsigned i = 0; i < sizeof(rt); ++i) rt[i] = 0;
    u32 d = seq(dst, "default") ? 0u : parseip(dst);
    setaddr(rt + 8, d);
    if (gw && gw[0]) { setaddr(rt + 24, parseip(gw)); put16(rt + 56, 3); }
    else put16(rt + 56, 1);
    if (io(fd, SIOCADDRT, rt) < 0) { put("lfh-ip: SIOCADDRT failed\r\n"); return 1; }
    return 0;
}

int lfh_main(int argc, char **argv)
{
    if (argc < 2) { put("usage: lfh-ip addr|up IF|down IF|addr add IP IF|route add DST [GW]\r\n"); return 2; }
    int fd = (int)SYS3(NR_socket, AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) { put("lfh-ip: no socket\r\n"); return 1; }
    int rc = 0;
    if (seq(argv[1], "addr") && argc == 2) rc = show_addrs(fd);
    else if (seq(argv[1], "up") && argc == 3) rc = cmd_up(fd, argv[2], 1);
    else if (seq(argv[1], "down") && argc == 3) rc = cmd_up(fd, argv[2], 0);
    else if (seq(argv[1], "addr") && argc == 5 && seq(argv[2], "add")) rc = cmd_addr_add(fd, argv[3], argv[4]);
    else if (seq(argv[1], "route") && argc >= 4 && seq(argv[2], "add"))
        rc = cmd_route(fd, argv[3], argc > 4 ? argv[4] : "");
    else { put("usage: lfh-ip addr|up IF|down IF|addr add IP IF|route add DST [GW]\r\n"); rc = 2; }
    SYS1(NR_close, fd);
    return rc;
}
