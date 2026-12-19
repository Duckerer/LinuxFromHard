typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define ATA_DATA    0x1F0
#define ATA_COUNT   0x1F2
#define ATA_LBA_LO  0x1F3
#define ATA_LBA_MID 0x1F4
#define ATA_LBA_HI  0x1F5
#define ATA_DRIVE   0x1F6
#define ATA_STATUS  0x1F7
#define ATA_CMD     0x1F7
#define ATA_CTRL    0x3F6

#define ST_ERR 0x01u
#define ST_DRQ 0x08u
#define ST_DF  0x20u
#define ST_BSY 0x80u

#define TIMEOUT    20000000u
#define KERNEL_LBA 24u
#define RM_BASE    0x90000u
#define HIGH_BASE  0x100000u
#define BP_SIZE    0x1000u
#define E820_TAB   (RM_BASE + 0x2D0u)
#define CFG_ADDR   0x11000u
#define CFG_PAY    72u

static inline void outb(u16 port, u8 val)
{
    __asm__ volatile("outb %0,%1" :: "a"(val), "d"(port));
}

static inline u8 inb(u16 port)
{
    u8 v;
    __asm__ volatile("inb %1,%0" : "=a"(v) : "d"(port));
    return v;
}

static inline void insw(u16 port, u32 buf, u32 n)
{
    __asm__ volatile("cld; rep insw"
                     : "+D"(buf), "+c"(n)
                     : "d"(port)
                     : "memory");
}

static inline void zero(u32 a, u32 n)
{
    __asm__ volatile("cld; rep stosb"
                     : "+D"(a), "+c"(n)
                     : "a"(0)
                     : "memory");
}

static inline u32 peek32(u32 a) { return *(volatile u32 *)a; }
static inline u8  peek8(u32 a)  { return *(volatile u8 *)a; }
static inline u16 peek16(u32 a) { return *(volatile u16 *)a; }
static inline void poke32(u32 a, u32 v) { *(volatile u32 *)a = v; }
static inline void poke16(u32 a, u16 v) { *(volatile u16 *)a = v; }
static inline void poke8(u32 a, u8 v)  { *(volatile u8 *)a = v; }

static void puts(const char *s)
{
    while (*s) outb(0xE9, (u8)*s++);
}

static void delay400(void)
{
    inb(ATA_CTRL);
    inb(ATA_CTRL);
    inb(ATA_CTRL);
    inb(ATA_CTRL);
}

static int ata_idle(void)
{
    u32 t;
    u8 s;
    for (t = 0; t < TIMEOUT; ++t) {
        s = inb(ATA_STATUS);
        if (!(s & (ST_BSY | ST_DRQ))) return 0;
    }
    return -3;
}

static int ata_drq(void)
{
    u32 t;
    u8 s;
    for (t = 0; t < TIMEOUT; ++t) {
        s = inb(ATA_STATUS);
        if (s & ST_BSY) continue;
        if (s & (ST_ERR | ST_DF)) return -1;
        if (s & ST_DRQ) return 0;
    }
    return -2;
}

static int ata_read(u32 lba, u32 count, u32 dst)
{
    int rc;

    rc = ata_idle();
    if (rc) return rc;

    outb(ATA_DRIVE, (u8)(0xE0u | ((lba >> 24) & 0x0Fu)));
    delay400();
    rc = ata_idle();
    if (rc) return rc;

    outb(ATA_COUNT, (u8)count);
    outb(ATA_LBA_LO,  (u8)lba);
    outb(ATA_LBA_MID, (u8)(lba >> 8));
    outb(ATA_LBA_HI,  (u8)(lba >> 16));
    outb(ATA_CMD, 0x20);

    while (count--) {
        delay400();
        rc = ata_drq();
        if (rc) return rc;
        insw(ATA_DATA, dst, 256);
        dst += 512;
    }
    delay400();
    return 0;
}

static void e820_put(u32 idx, u32 base, u32 size, u32 type)
{
    u32 e = E820_TAB + idx * 20u;
    poke32(e, base);
    poke32(e + 4, 0);
    poke32(e + 8, size);
    poke32(e + 12, 0);
    poke32(e + 16, type);
}

static void build_params(void)
{
    u32 hdr_end = 0x202u + peek8(RM_BASE + 0x201);

    zero(RM_BASE, 0x1F1u);
    zero(RM_BASE + hdr_end, BP_SIZE - hdr_end);

    e820_put(0, 0, 0x9FBFFu, 1);
    e820_put(1, 0x9FC00u, 0x400u, 2);
    e820_put(2, 0xF0000u, 0x10000u, 2);
    e820_put(3, HIGH_BASE, 0x7FEE0000u, 1);
    e820_put(4, 0x7FFE0000u, 0x20000u, 2);
    e820_put(5, 0xFEFFC000u, 0x4000u, 2);
    e820_put(6, 0xFFFC0000u, 0x40000u, 2);
    poke8(RM_BASE + 0x1E8, 7);
}

extern void lfh32_jump_kernel(u32 entry);
extern void lfh64_boot(u32 entry);

static char cmdline[256] = { 'X' };

static void cstr(char **d, const char *s)
{
    while (*s) *(*d)++ = *s++;
}

static int load_cfg(void)
{
    const u8 *r = (const u8 *)CFG_ADDR;
    if (r[0] != 'L' || r[1] != 'F' || r[2] != 'H' || r[3] != 'C') return 0;
    if (r[4] != 1 || r[5] != CFG_PAY) return 0;
    const char *root = (const char *)r + 8;
    const char *opts = (const char *)r + 24;
    const char *con = (const char *)r + 32;
    const char *init = (const char *)r + 48;
    char *d = cmdline;
    cstr(&d, "root=");
    cstr(&d, root);
    cstr(&d, " ");
    cstr(&d, opts);
    cstr(&d, " console=");
    cstr(&d, con);
    cstr(&d, " nokaslr earlyprintk=serial,");
    cstr(&d, con);
    cstr(&d, " keep init=");
    cstr(&d, init);
    *d = 0;
    return 1;
}

void lfh32_main(void)
{
    puts("S\r\n");
    u32 ss, bytes, lba, off, left, secs, entry;
    if (!load_cfg()) { puts("CFG?\r\n"); return; }

    outb(ATA_CTRL, 0x02);

    if (peek32(RM_BASE + 0x202) != 0x53726448u) { puts("no HdrS\r\n"); return; }

    ss = peek8(RM_BASE + 0x1F1);
    if (!ss) ss = 4;
    bytes = peek32(RM_BASE + 0x1F4) * 16u;
    if (!bytes) { puts("no syssize\r\n"); return; }

    if (!(peek8(CFG_ADDR + 88u) & 1u)) {
        lba = KERNEL_LBA + ss + 1u;
        off = 0;
        while (off < bytes) {
            left = bytes - off;
            secs = left >= 8192u ? 16u : (left + 511u) / 512u;
            if (ata_read(lba, secs, HIGH_BASE + off)) { puts("ATA error\r\n"); return; }
            lba += secs;
            off += secs * 512u;
        }
    }

    poke8(RM_BASE + 0x210, 0xFF);
    poke8(RM_BASE + 0x211, (u8)(peek8(RM_BASE + 0x211) | 0x80));
    poke16(RM_BASE + 0x224, 0xDE00);
    poke32(RM_BASE + 0x228, (u32)(const char *)cmdline);

    entry = peek32(RM_BASE + 0x214);
    if (!entry) entry = HIGH_BASE;

    build_params();
    if (!(peek16(RM_BASE + 0x236) & 1u)) { puts("NO64\r\n"); return; }
    puts("64\r\n");
    lfh64_boot(entry);
}
