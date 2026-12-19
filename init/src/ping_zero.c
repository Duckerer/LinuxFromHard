typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef long long i64;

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
#define SYS5(n,a,b,c,d,e) ({ long r; register long r10 __asm__("r10")=(d); register long r8 __asm__("r8")=(e); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10),"r"(r8) : "rcx","r11","memory"); r; })
#define SYS6(n,a,b,c,d,e,f) ({ long r; register long r10 __asm__("r10")=(d); register long r8 __asm__("r8")=(e); register long r9 __asm__("r9")=(f); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10),"r"(r8),"r"(r9) : "rcx","r11","memory"); r; })

#define NR_write 1
#define NR_socket 41
#define NR_close 3
#define NR_sendto 44
#define NR_recvfrom 45
#define NR_setsockopt 54
#define AF_INET 2
#define SOCK_RAW 3
#define IPPROTO_ICMP 1
#define SOL_SOCKET 1
#define SO_RCVTIMEO 20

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

static void putu(u32 v)
{
    char t[16];
    unsigned long k = 0;
    do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (k) SYS3(NR_write, 1, (long)&t[--k], 1);
}

static void putip(const u8 *p)
{
    for (int i = 0; i < 4; ++i) {
        putu(p[i]);
        if (i < 3) put(".");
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

static void put16(u8 *p, u16 v) { p[0] = (u8)(v >> 8); p[1] = (u8)v; }
static u16 get16(const u8 *p) { return (u16)((u16)p[0] << 8 | p[1]); }

static u16 csum(const u8 *p, unsigned n)
{
    u32 s = 0;
    for (unsigned i = 0; i + 1 < n; i += 2) s += ((u32)p[i] << 8) | p[i + 1];
    if (n & 1) s += (u32)p[n - 1] << 8;
    while (s >> 16) s = (s & 0xFFFFu) + (s >> 16);
    return (u16)~s;
}

int lfh_main(int argc, char **argv)
{
    if (argc != 2) { put("usage: lfh-ping IP\r\n"); return 2; }
    u32 dest = parseip(argv[1]);
    int fd = (int)SYS3(NR_socket, AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (fd < 0) { put("lfh-ping: raw socket denied\r\n"); return 1; }
    i64 tv[2] = { 2, 0 };
    SYS5(NR_setsockopt, fd, SOL_SOCKET, SO_RCVTIMEO, (long)tv, (long)sizeof(tv));

    u8 sin[16];
    for (unsigned i = 0; i < 16; ++i) sin[i] = 0;
    sin[0] = (u8)AF_INET; sin[1] = 0;
    for (int i = 0; i < 4; ++i) sin[4 + i] = (u8)(dest >> (i * 8));

    u16 id = (u16)SYS0(39);
    int got = 0;
    for (u16 seq = 1; seq <= 3; ++seq) {
        u8 pkt[32];
        for (unsigned i = 0; i < sizeof(pkt); ++i) pkt[i] = 0;
        pkt[0] = 8;
        put16(pkt + 4, id);
        put16(pkt + 6, seq);
        const char msg[] = "LFHPING!";
        for (unsigned i = 0; i < 8; ++i) pkt[8 + i] = (u8)msg[i];
        put16(pkt + 2, csum(pkt, 16));
        long sent = SYS6(NR_sendto, fd, (long)pkt, 16, 0, (long)sin, 16);
        if (sent < 0) { put("lfh-ping: send failed errno="); putu((u32)-sent); put("\r\n"); SYS1(NR_close, fd); return 1; }

        u8 buf[2048];
        for (int attempt = 0; attempt < 6; ++attempt) {
            long n = SYS6(NR_recvfrom, fd, (long)buf, sizeof(buf), 0, 0, 0);
            if (n < 28) break;
            unsigned ihl = (unsigned)(buf[0] & 0x0F) * 4u;
            if (ihl < 20 || n < (long)ihl + 8) continue;
            const u8 *ic = buf + ihl;
            if (ic[0] == 0 && get16(ic + 4) == id && get16(ic + 6) == seq) {
                put("64 bytes from ");
                putip(buf + 12);
                put(": seq=");
                putu(seq);
                put("\r\n");
                ++got;
                break;
            }
        }
    }
    put("--- ");
    put(argv[1]);
    put(" ping statistics ---\r\n");
    SYS1(NR_close, fd);
    return got ? 0 : 1;
}
