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
#define SYS4(n,a,b,c,d) ({ long r; register long r10 __asm__("r10")=(d); __asm__ volatile("syscall" : "=a"(r) : "a"(n),"D"(a),"S"(b),"d"(c),"r"(r10) : "rcx","r11","memory"); r; })

#define NR_write 1
#define NR_openat 257
#define NR_close 3
#define NR_getdents64 217
#define NR_newfstatat 262
#define AT_FDCWD (-100)
#define O_RDONLY 0

struct mini_stat {
    u64 dev, ino, nlink;
    u32 mode, uid, gid;
    u64 rdev, size;
};

struct ent {
    char name[64];
    u8 type;
    u64 size;
};

static struct ent ents[1024];
static unsigned long nent;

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

static void putu(u64 v)
{
    char t[24];
    unsigned long k = 0;
    do { t[k++] = (char)('0' + (unsigned)(v % 10)); v /= 10; } while (v);
    while (k) {
        char c = t[--k];
        SYS3(NR_write, 1, (long)&c, 1);
    }
}

static int name_cmp(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return (int)(u8)*a - (int)(u8)*b;
}

static int show(const char *path, int longfmt, int all)
{
    int fd = (int)SYS4(NR_openat, AT_FDCWD, (long)path, O_RDONLY, 0);
    if (fd < 0) { put("lfh-ls: cannot open "); put(path); put("\r\n"); return 1; }

    nent = 0;
    static char buf[16384];
    for (;;) {
        long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
        if (n <= 0) break;
        long off = 0;
        while (off < n && nent < 1024) {
            u16 reclen = *(u16 *)(buf + off + 16);
            u8 type = *(u8 *)(buf + off + 18);
            const char *name = buf + off + 19;
            if (name[0] && (all || name[0] != '.')) {
                struct ent *e = &ents[nent];
                unsigned long k = 0;
                while (name[k] && k < 63) { e->name[k] = name[k]; ++k; }
                e->name[k] = 0;
                e->type = type;
                e->size = 0;
                if (longfmt) {
                    struct mini_stat st;
                    char full[440];
                    unsigned long i = 0;
                    while (path[i] && i < 360) { full[i] = path[i]; ++i; }
                    full[i++] = '/';
                    unsigned long j = 0;
                    while (name[j] && j < 63) { full[i++] = name[j++]; }
                    full[i] = 0;
                    if (SYS4(NR_newfstatat, AT_FDCWD, (long)full, (long)&st, 0) == 0)
                        e->size = st.size;
                }
                ++nent;
            }
            if (!reclen) break;
            off += reclen;
        }
    }
    SYS1(NR_close, fd);

    for (unsigned long i = 1; i < nent; ++i) {
        struct ent key = ents[i];
        long j = (long)i - 1;
        while (j >= 0 && name_cmp(ents[j].name, key.name) > 0) {
            ents[j + 1] = ents[j];
            --j;
        }
        ents[j + 1] = key;
    }

    for (unsigned long i = 0; i < nent; ++i) {
        if (longfmt) {
            put(ents[i].type == 4 ? "d " : "- ");
            putu(ents[i].size);
            put(" ");
        }
        put(ents[i].name);
        put("\r\n");
    }
    return 0;
}

int lfh_main(int argc, char **argv)
{
    int longfmt = 0, all = 0, first = 1;
    for (int i = 1; i < argc; ++i) {
        if (argv[i][0] == '-' && argv[i][1] == 'l' && argv[i][2] == 0) { longfmt = 1; continue; }
        if (argv[i][0] == '-' && argv[i][1] == 'a' && argv[i][2] == 0) { all = 1; continue; }
        if (argv[i][0] == '-') { put("usage: lfh-ls [-la] [DIR...]\r\n"); return 1; }
        if (argc > 2 && !first) put("\r\n");
        if (argc > 2) { put(argv[i]); put(":\r\n"); }
        if (show(argv[i], longfmt, all)) return 1;
        first = 0;
    }
    if (first) return show(".", longfmt, all);
    return 0;
}
