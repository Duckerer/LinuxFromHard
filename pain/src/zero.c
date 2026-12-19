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
#define NR_lseek 8
#define NR_mkdir 83
#define NR_unlink 87
#define NR_rmdir 84
#define NR_getdents64 217
#define AT_FDCWD (-100)
#define O_RDONLY 0
#define O_WRONLY 1
#define O_CREAT 0100
#define O_TRUNC 01000
#define O_APPEND 02000

#define MAXBUF 16384

static char pain_root[256] = "";

struct dirent64 {
    u64 ino;
    long off;
    u16 reclen;
    u8 type;
    char name[];
};

static unsigned long slen(const char *s)
{
    unsigned long n = 0;
    while (s[n]) ++n;
    return n;
}

static void scopy(char *d, const char *s)
{
    while (*s) *d++ = *s++;
    *d = 0;
}

static void sadd(char *d, const char *s)
{
    while (*d) ++d;
    while (*s) *d++ = *s++;
    *d = 0;
}

static int seq(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

static int starts(const char *a, const char *b)
{
    while (*b) { if (*a != *b) return 0; ++a; ++b; }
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

static int xopen(const char *p, int flags)
{
    return (int)SYS4(NR_openat, AT_FDCWD, (long)p, flags, 0644);
}

static long readfile(int fd, char *buf, unsigned long cap)
{
    long total = 0;
    while (total < (long)cap - 1) {
        long n = SYS3(NR_read, fd, (long)(buf + total), (long)(cap - 1 - total));
        if (n <= 0) break;
        total += n;
    }
    buf[total] = 0;
    return total;
}

static void joinpath(char *dst, const char *prefix, const char *p)
{
    scopy(dst, prefix);
    unsigned long n = slen(dst);
    while (n && dst[n - 1] == '/') --n;
    dst[n++] = '/';
    dst[n] = 0;
    sadd(dst, p);
}

static void dbpath(char *dst, const char *pkg, const char *file)
{
    char tmp[300];
    joinpath(tmp, pain_root, "/var/lib/pain/pkgs/");
    joinpath(dst, tmp, pkg);
    if (file) {
        sadd(dst, "/");
        sadd(dst, file);
    }
}

static u32 hex32(const char *s)
{
    u32 v = 0;
    while (*s) {
        u32 d;
        if (*s >= '0' && *s <= '9') d = (u32)(*s - '0');
        else if (*s >= 'a' && *s <= 'f') d = (u32)(*s - 'a' + 10);
        else if (*s >= 'A' && *s <= 'F') d = (u32)(*s - 'A' + 10);
        else break;
        v = (v << 4) | d;
        ++s;
    }
    return v;
}

static u32 filecrc(const char *full)
{
    int fd = xopen(full, O_RDONLY);
    if (fd < 0) return 0;
    char buf[2048];
    u32 crc = 0xFFFFFFFFu;
    static u32 tab[256];
    static int ready = 0;
    if (!ready) {
        for (u32 i = 0; i < 256; ++i) {
            u32 c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            tab[i] = c;
        }
        ready = 1;
    }
    long n;
    while ((n = SYS3(NR_read, fd, (long)buf, sizeof(buf))) > 0)
        for (long i = 0; i < n; ++i) crc = tab[(crc ^ (u8)buf[i]) & 0xFF] ^ (crc >> 8);
    SYS1(NR_close, fd);
    return crc ^ 0xFFFFFFFFu;
}

static int cmd_list(void)
{
    char dir[300];
    joinpath(dir, pain_root, "/var/lib/pain/pkgs");
    int fd = xopen(dir, O_RDONLY);
    if (fd < 0) { out("[pain] no database\r\n"); return 0; }
    static char buf[MAXBUF];
    long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
    SYS1(NR_close, fd);
    if (n <= 0) return 0;
    long off = 0;
    while (off < n) {
        struct dirent64 *d = (struct dirent64 *)(buf + off);
        if (d->type == 4 && d->name[0] != '.') {
            out(d->name); out("\r\n");
        }
        off += d->reclen;
    }
    return 0;
}

static int info_or_remove(const char *name, int removeit)
{
    char p[400];
    dbpath(p, name, "PKGINFO");
    int fd = xopen(p, O_RDONLY);
    if (fd < 0) { out("[pain] package not found\r\n"); return 1; }
    static char info[MAXBUF];
    readfile(fd, info, sizeof(info));
    SYS1(NR_close, fd);
    if (!removeit) { out(info); return 0; }

    char *cur = info;
    while (*cur) {
        char *end = cur;
        while (*end && *end != '\n') ++end;
        char save = *end;
        if (save) *end = 0;
        if (slen(cur) > 5 && starts(cur, "file=")) {
            char full[400];
            joinpath(full, pain_root, cur + 5);
            SYS1(NR_unlink, (long)full);
        }
        if (save) *end = '\n';
        cur = end + (save ? 1 : 0);
    }
    dbpath(p, name, "PKGINFO"); SYS1(NR_unlink, (long)p);
    dbpath(p, name, "MTREE"); SYS1(NR_unlink, (long)p);
    dbpath(p, name, 0); SYS1(NR_rmdir, (long)p);
    out("[pain] removed\r\n");
    return 0;
}

static int cmd_verify(const char *name)
{
    char p[400];
    dbpath(p, name, "MTREE");
    int fd = xopen(p, O_RDONLY);
    if (fd < 0) { out("[pain] no MTREE\r\n"); return 1; }
    static char buf[MAXBUF];
    readfile(fd, buf, sizeof(buf));
    SYS1(NR_close, fd);

    char *cur = buf;
    int bad = 0;
    while (*cur) {
        char *end = cur;
        while (*end && *end != '\n') ++end;
        char save = *end;
        if (save) *end = 0;
        char *sp = cur;
        while (*sp && *sp != ' ' && *sp != '\t') ++sp;
        if (*sp) { *sp = 0; ++sp; }
        while (*sp == ' ' || *sp == '\t') ++sp;
        if (*cur && *sp) {
            char full[400];
            joinpath(full, pain_root, sp);
            if (filecrc(full) != hex32(cur)) {
                out("[pain] MISMATCH: "); out(sp); out("\r\n");
                ++bad;
            }
        }
        if (save) *end = '\n';
        cur = end + (save ? 1 : 0);
    }
    if (!bad) out("[pain] OK\r\n");
    return bad ? 1 : 0;
}

static void mkdir_p(const char *path)
{
    char tmp[512];
    unsigned long n = 0;
    const char *p = path;
    if (*p == '/') { tmp[n++] = '/'; ++p; }
    while (*p) {
        if (*p == '/') { tmp[n] = 0; SYS2(NR_mkdir, (long)tmp, 0755); }
        tmp[n++] = *p++;
    }
    tmp[n] = 0;
    SYS2(NR_mkdir, (long)tmp, 0755);
}


static int dep_installed(const char *dep)
{
    char dir[300];
    joinpath(dir, pain_root, "/var/lib/pain/pkgs");
    int fd = xopen(dir, O_RDONLY);
    if (fd < 0) return 0;
    static char buf[MAXBUF];
    long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
    SYS1(NR_close, fd);
    if (n <= 0) return 0;
    long off = 0;
    while (off < n) {
        struct dirent64 *d = (struct dirent64 *)(buf + off);
        if (d->type == 4 && d->name[0] != '.') {
            char p[400], info[4096];
            joinpath(p, dir, d->name);
            sadd(p, "/PKGINFO");
            int f = xopen(p, O_RDONLY);
            if (f >= 0) {
                readfile(f, info, sizeof(info));
                SYS1(NR_close, f);
                char *cur = info;
                while (*cur) {
                    char *end = cur;
                    while (*end && *end != '\n') ++end;
                    if (*end) *end = 0;
                    if (slen(cur) > 5 && starts(cur, "name=")) {
                        if (seq(cur + 5, dep)) return 1;
                    }
                    cur = end + 1;
                }
            }
        }
        off += d->reclen;
    }
    return 0;
}

static int check_deps(const char *line)
{
    static char depbuf[512];
    unsigned long n = 0;
    const char *p = line;
    while (*p) { if (n < sizeof(depbuf)-1) depbuf[n++] = *p; ++p; }
    depbuf[n] = 0;
    char *cur = depbuf;
    while (*cur) {
        char *end = cur;
        while (*end && *end != ',' && *end != ' ') ++end;
        char save = *end;
        if (save) *end = 0;
        if (*cur && !dep_installed(cur)) {
            out("[pain] unmet dependency: ");
            out(cur);
            out(" -- install it manually\r\n");
            if (save) *end = save;
            return 1;
        }
        if (!save) break;
        cur = end + 1;
        while (*cur == ' ') ++cur;
    }
    return 0;
}


static int file_owner(const char *path, const char *except_pkg, char *owner, unsigned long cap)
{
    char dir[300];
    joinpath(dir, pain_root, "/var/lib/pain/pkgs");
    int fd = xopen(dir, O_RDONLY);
    if (fd < 0) return 0;
    static char buf[MAXBUF];
    long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
    SYS1(NR_close, fd);
    if (n <= 0) return 0;
    long off = 0;
    while (off < n) {
        struct dirent64 *d = (struct dirent64 *)(buf + off);
        if (d->type == 4 && d->name[0] != '.') {
            char p[400], info[4096];
            joinpath(p, dir, d->name);
            sadd(p, "/PKGINFO");
            int f = xopen(p, O_RDONLY);
            if (f >= 0) {
                readfile(f, info, sizeof(info));
                SYS1(NR_close, f);
                char *cur = info;
                while (*cur) {
                    char *end = cur;
                    while (*end && *end != '\n') ++end;
                    if (*end) *end = 0;
                    if (slen(cur) > 5 && starts(cur, "file=") && seq(cur + 5, path)) {
                        if (!except_pkg || !seq(d->name, except_pkg)) {
                            unsigned long k = 0;
                            while (d->name[k] && k < cap - 1) { owner[k] = d->name[k]; ++k; }
                            owner[k] = 0;
                            return 1;
                        }
                    }
                    cur = end + 1;
                }
            }
        }
        off += d->reclen;
    }
    return 0;
}

static int cmd_check_all(void)
{
    char dir[300];
    joinpath(dir, pain_root, "/var/lib/pain/pkgs");
    int fd = xopen(dir, O_RDONLY);
    if (fd < 0) { out("[pain] no database\r\n"); return 0; }
    static char buf[MAXBUF];
    long n = SYS3(NR_getdents64, fd, (long)buf, sizeof(buf));
    SYS1(NR_close, fd);
    if (n <= 0) return 0;
    long off = 0;
    int bad = 0;
    while (off < n) {
        struct dirent64 *d = (struct dirent64 *)(buf + off);
        if (d->type == 4 && d->name[0] != '.') {
            if (cmd_verify(d->name)) ++bad;
        }
        off += d->reclen;
    }
    if (bad) { out("[pain] check FAILED for "); out("some packages\r\n"); return 1; }
    out("[pain] check OK\r\n");
    return 0;
}

static int cmd_install(const char *stage)
{
    char p[512];
    joinpath(p, stage, "/PKGINFO");
    int fd = xopen(p, O_RDONLY);
    if (fd < 0) { out("[pain] no PKGINFO\r\n"); return 1; }
    static char info[MAXBUF];
    unsigned long ilen = (unsigned long)readfile(fd, info, sizeof(info));
    SYS1(NR_close, fd);

    {
        char *c = info;
        while (*c) {
            char *e = c;
            while (*e && *e != '\n') ++e;
            char sv = *e;
            if (sv) *e = 0;
            if (slen(c) > 8 && starts(c, "depends=")) {
                if (check_deps(c + 8)) return 1;
            }
            if (sv) *e = '\n';
            c = e + (sv ? 1 : 0);
        }
    }

    char name[128] = "", ver[64] = "";
    char *cur = info;
    while (*cur) {
        char *end = cur;
        while (*end && *end != '\n') ++end;
        char save = *end;
        if (save) *end = 0;
        if (slen(cur) > 5 && starts(cur, "name=")) scopy(name, cur + 5);
        if (slen(cur) > 8 && starts(cur, "version=")) scopy(ver, cur + 8);
        if (save) *end = '\n';
        cur = end + (save ? 1 : 0);
    }
    if (!name[0]) { out("[pain] no name\r\n"); return 1; }

    char pkg[200];
    scopy(pkg, name); sadd(pkg, "-"); sadd(pkg, ver);
    {
        char *cc = info;
        while (*cc) {
            char *ee = cc;
            while (*ee && *ee != '\n') ++ee;
            char sv = *ee;
            if (sv) *ee = 0;
            if (slen(cc) > 5 && starts(cc, "file=")) {
                char owner[128];
                if (file_owner(cc + 5, 0, owner, sizeof(owner))) {
                    out("[pain] file conflict: "); out(cc + 5);
                    out(" (owned by "); out(owner); out(")\r\n");
                    return 1;
                }
            }
            if (sv) *ee = '\n';
            cc = ee + (sv ? 1 : 0);
        }
    }

    char dbdir[300];
    joinpath(dbdir, pain_root, "/var/lib/pain/pkgs");
    mkdir_p(dbdir);
    dbpath(dbdir, pkg, 0);
    mkdir_p(dbdir);

    static char mtree[MAXBUF];
    unsigned long mlen = 0;
    static u32 tab[256];
    static int ready = 0;
    if (!ready) {
        for (u32 i = 0; i < 256; ++i) {
            u32 c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            tab[i] = c;
        }
        ready = 1;
    }

    cur = info;
    while (*cur) {
        char *end = cur;
        while (*end && *end != '\n') ++end;
        char save = *end;
        if (save) *end = 0;
        if (slen(cur) > 5 && starts(cur, "file=")) {
            const char *rp = cur + 5;
            char owner[128];
            if (file_owner(rp, 0, owner, sizeof(owner))) {
                out("[pain] file conflict: "); out(rp);
                out(" (owned by "); out(owner); out(")\r\n");
                return 1;
            }
            char full[400], dst[400];
            joinpath(full, stage, rp);
            joinpath(dst, pain_root, rp);
            char parent[400];
            unsigned long pl = slen(dst);
            while (pl && dst[pl - 1] != '/') --pl;
            for (unsigned long k = 0; k < pl; ++k) parent[k] = dst[k];
            parent[pl] = 0;
            mkdir_p(parent);

            int in = xopen(full, O_RDONLY);
            if (in >= 0) {
                char data[2048];
                u32 crc = 0xFFFFFFFFu;
                int outfd = (int)SYS4(NR_openat, AT_FDCWD, (long)dst,
                                      O_WRONLY | O_CREAT | O_TRUNC, 0644);
                long n;
                while ((n = SYS3(NR_read, in, (long)data, sizeof(data))) > 0) {
                    if (outfd >= 0) SYS3(NR_write, outfd, (long)data, (long)n);
                    for (long i = 0; i < n; ++i) crc = tab[(crc ^ (u8)data[i]) & 0xFF] ^ (crc >> 8);
                }
                SYS1(NR_close, in);
                if (outfd >= 0) SYS1(NR_close, outfd);

                u32 v = crc ^ 0xFFFFFFFFu;
                const char digits[] = "0123456789abcdef";
                for (int i = 7; i >= 0; --i) mtree[mlen++] = digits[(v >> (i * 4)) & 0xF];
                mtree[mlen++] = ' '; mtree[mlen++] = ' ';
                unsigned long rl = slen(rp);
                for (unsigned long i = 0; i < rl; ++i) mtree[mlen++] = rp[i];
                mtree[mlen++] = '\n';
            }
        }
        if (save) *end = '\n';
        cur = end + (save ? 1 : 0);
    }
    mtree[mlen] = 0;

    dbpath(p, pkg, "PKGINFO");
    int o = (int)SYS4(NR_openat, AT_FDCWD, (long)p, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (o >= 0) { SYS3(NR_write, o, (long)info, (long)ilen); SYS1(NR_close, o); }
    dbpath(p, pkg, "MTREE");
    o = (int)SYS4(NR_openat, AT_FDCWD, (long)p, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (o >= 0) { SYS3(NR_write, o, (long)mtree, (long)mlen); SYS1(NR_close, o); }

    out("[pain] installed: "); out(pkg); out("\r\n");
    return 0;
}


#define PKG_MAGIC "LFHPKG01"

static void put32le(u8 *p, u32 v)
{
    p[0] = (u8)v; p[1] = (u8)(v >> 8); p[2] = (u8)(v >> 16); p[3] = (u8)(v >> 24);
}

static u32 get32le(const u8 *p)
{
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static u32 crc_bytes(u32 crc, const u8 *buf, long n)
{
    static u32 tab[256];
    static int ready = 0;
    if (!ready) {
        for (u32 i = 0; i < 256; ++i) {
            u32 c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            tab[i] = c;
        }
        ready = 1;
    }
    for (long i = 0; i < n; ++i) crc = tab[(crc ^ buf[i]) & 0xFF] ^ (crc >> 8);
    return crc;
}

static long read_exact(int fd, void *buf, unsigned long n)
{
    long done = 0;
    while (done < (long)n) {
        long r = SYS3(NR_read, fd, (long)((u8 *)buf + done), (long)(n - (unsigned long)done));
        if (r <= 0) break;
        done += r;
    }
    return done;
}

static long write_exact(int fd, const void *buf, unsigned long n)
{
    long done = 0;
    while (done < (long)n) {
        long w = SYS3(NR_write, fd, (long)((const u8 *)buf + done), (long)(n - (unsigned long)done));
        if (w <= 0) break;
        done += w;
    }
    return done;
}

static int emit(int fd, const void *buf, unsigned long n, u32 *crc)
{
    *crc = crc_bytes(*crc, (const u8 *)buf, (long)n);
    return write_exact(fd, buf, n) != (long)n;
}

static int cmd_seal(const char *stage, const char *outpath)
{
    if (!stage[0] || !outpath[0]) { out("[pain] seal STAGE OUTPUT\r\n"); return 2; }
    char p[512];
    joinpath(p, stage, "/PKGINFO");
    int fd = xopen(p, O_RDONLY);
    if (fd < 0) { out("[pain] no PKGINFO\r\n"); return 1; }
    static char info[MAXBUF];
    unsigned long ilen = (unsigned long)readfile(fd, info, sizeof(info));
    SYS1(NR_close, fd);

    int dst = (int)SYS4(NR_openat, AT_FDCWD, (long)outpath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst < 0) { out("[pain] cannot create package\r\n"); return 1; }
    u8 hdr[20];
    for (unsigned i = 0; i < 8; ++i) hdr[i] = (u8)PKG_MAGIC[i];
    write_exact(dst, hdr, 20);

    unsigned long plen = 0;
    u32 crc = 0xFFFFFFFFu;
    u32 nent = 0;
    u8 lenbuf[8];
    put32le(lenbuf, 8); put32le(lenbuf + 4, (u32)ilen);
    if (emit(dst, lenbuf, 8, &crc)) return 1;
    if (emit(dst, "@PKGINFO", 8, &crc)) return 1;
    if (emit(dst, info, ilen, &crc)) return 1;
    plen += 8 + 8 + ilen;
    ++nent;

    char *cur = info;
    while (*cur) {
        char *end = cur;
        while (*end && *end != '\n') ++end;
        char save = *end;
        if (save) *end = 0;
        if (slen(cur) > 5 && starts(cur, "file=")) {
            const char *rp = cur + 5;
            char full[512];
            joinpath(full, stage, rp);
            int in = xopen(full, O_RDONLY);
            if (in < 0) { out("[pain] missing file: "); out(rp); out("\r\n"); SYS1(NR_close, dst); return 1; }
            long sz = SYS3(NR_lseek, in, 0, 2);
            SYS3(NR_lseek, in, 0, 0);
            if (sz < 0) { SYS1(NR_close, in); SYS1(NR_close, dst); return 1; }
            put32le(lenbuf, (u32)slen(rp)); put32le(lenbuf + 4, (u32)sz);
            if (emit(dst, lenbuf, 8, &crc)) return 1;
            if (emit(dst, rp, slen(rp), &crc)) return 1;
            static char fbuf[8192];
            long left = sz;
            while (left > 0) {
                unsigned long k = (unsigned long)(left > (long)sizeof(fbuf) ? (long)sizeof(fbuf) : left);
                if (read_exact(in, fbuf, k) != (long)k) { SYS1(NR_close, in); SYS1(NR_close, dst); return 1; }
                if (emit(dst, fbuf, k, &crc)) return 1;
                left -= (long)k;
            }
            SYS1(NR_close, in);
            plen += 8 + slen(rp) + (unsigned long)sz;
            ++nent;
        }
        if (save) *end = '\n';
        cur = end + (save ? 1 : 0);
    }

    crc = crc ^ 0xFFFFFFFFu;
    put32le(hdr + 8, (u32)plen);
    put32le(hdr + 12, crc);
    put32le(hdr + 16, nent);
    SYS3(NR_lseek, dst, 0, 0);
    write_exact(dst, hdr, 20);
    SYS1(NR_close, dst);
    out("[pain] sealed: "); out(outpath); out(" (");
    { char t[16]; unsigned long k = 0; u32 v = nent;
      do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v);
      while (k) SYS3(NR_write, 1, (long)&t[--k], 1); }
    out(" entries)\r\n");
    return 0;
}

static void decpath(char *dst, const char *tmp, const char *name)
{
    scopy(dst, tmp);
    if (name[0] != '/') sadd(dst, "/");
    sadd(dst, name);
}


static void cleanup_unpack(const char *tmp, char (*paths)[300], unsigned long n)
{
    for (unsigned long i = 0; i < n; ++i) {
        char t[512];
        scopy(t, paths[i]);
        for (;;) {
            unsigned long k = slen(t);
            while (k && t[k - 1] != '/') --k;
            if (!k) break;
            t[k - 1] = 0;
            if (slen(t) <= slen(tmp)) break;
            SYS1(NR_rmdir, (long)t);
        }
    }
    SYS1(NR_rmdir, (long)tmp);
}

static int cmd_deploy(const char *pkg)
{
    int fd = xopen(pkg, O_RDONLY);
    if (fd < 0) { out("[pain] no package\r\n"); return 1; }
    u8 hdr[20];
    if (read_exact(fd, hdr, 20) != 20) { SYS1(NR_close, fd); return 1; }
    for (unsigned i = 0; i < 8; ++i) if (hdr[i] != (u8)PKG_MAGIC[i]) {
        SYS1(NR_close, fd); out("[pain] bad packet magic\r\n"); return 1;
    }
    u32 want = get32le(hdr + 12), nent = get32le(hdr + 16);
    long pid = SYS0(39);
    char tmp[64];
    scopy(tmp, "/tmp/pain.");
    { char t[16]; unsigned long k = 0; unsigned long v = (unsigned long)pid;
      do { t[k++] = (char)('0' + v % 10); v /= 10; } while (v);
      while (k) { unsigned long n = slen(tmp); tmp[n] = t[--k]; tmp[n + 1] = 0; } }
    mkdir_p(tmp);

    static char paths[256][300];
    unsigned long npath = 0;
    u32 crc = 0xFFFFFFFFu;
    int bad = 0;
    for (u32 e = 0; e < nent && npath < 256; ++e) {
        u8 lb[8];
        if (read_exact(fd, lb, 8) != 8) { bad = 1; break; }
        crc = crc_bytes(crc, lb, 8);
        u32 nl = get32le(lb), dl = get32le(lb + 4);
        if (nl == 0 || nl > 255) { bad = 1; break; }
        u8 nb[256];
        if (read_exact(fd, nb, nl) != (long)nl) { bad = 1; break; }
        crc = crc_bytes(crc, nb, (long)nl);
        nb[nl] = 0;
        char full[512];
        if (nl == 8 && seq((const char *)nb, "@PKGINFO")) scopy(full, tmp), sadd(full, "/PKGINFO");
        else decpath(full, tmp, (const char *)nb);
        char parent[512];
        unsigned long pl = slen(full);
        while (pl && full[pl - 1] != '/') --pl;
        for (unsigned long k = 0; k < pl; ++k) parent[k] = full[k];
        parent[pl] = 0;
        mkdir_p(parent);
        int outfd = (int)SYS4(NR_openat, AT_FDCWD, (long)full, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        u32 left = dl;
        static u8 data[8192];
        while (left) {
            unsigned long k = left > sizeof(data) ? sizeof(data) : left;
            if (read_exact(fd, data, k) != (long)k) { bad = 1; break; }
            crc = crc_bytes(crc, data, (long)k);
            if (outfd >= 0) write_exact(outfd, data, k);
            left -= (u32)k;
        }
        if (outfd >= 0) SYS1(NR_close, outfd);
        if (bad) break;
        scopy(paths[npath], full);
        ++npath;
    }
    SYS1(NR_close, fd);
    if (bad || (crc ^ 0xFFFFFFFFu) != want) {
        out("[pain] packet CRC failed\r\n");
        return 1;
    }
    int rc = cmd_install(tmp);
    for (unsigned long i = 0; i < npath; ++i) SYS1(NR_unlink, (long)paths[i]);
    cleanup_unpack(tmp, paths, npath);
    return rc;
}

static const char *usage =
    "pain [--root=PATH] list|info <name>|verify <name>|remove <name>|install <stage-dir|packet.lfhp>|seal <stage-dir> <out.lfhp>|check\r\n";

int lfh_main(int argc, char **argv)
{
    int i = 1;
    if (argc > 1 && argv[1][0] == '-' && argv[1][1] == '-' &&
        starts(argv[1], "--root=")) {
        scopy(pain_root, argv[1] + 7);
        ++i;
    }
    if (i >= argc) { out(usage); return 2; }
    const char *cmd = argv[i];
    const char *arg = (i + 1 < argc) ? argv[i + 1] : "";

    if (seq(cmd, "list")) return cmd_list();
    if (seq(cmd, "info")) return info_or_remove(arg, 0);
    if (seq(cmd, "verify")) return cmd_verify(arg);
    if (seq(cmd, "remove")) return info_or_remove(arg, 1);
    if (seq(cmd, "install")) {
        char probe[600];
        joinpath(probe, arg, "/PKGINFO");
        int t = xopen(probe, O_RDONLY);
        if (t >= 0) { SYS1(NR_close, t); return cmd_install(arg); }
        return cmd_deploy(arg);
    }
    if (seq(cmd, "seal")) return cmd_seal(arg, (i + 2 < argc) ? argv[i + 2] : "");
    if (seq(cmd, "check")) return cmd_check_all();
    out(usage);
    return 2;
}
