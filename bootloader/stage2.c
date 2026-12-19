typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

extern void lfh_real_puts(const char *s);
extern int  lfh_read_sectors(u32 lba, u16 count, u16 off, u16 seg);
extern u8   lfh_peek8(u32 addr);
extern u16  lfh_peek16(u32 addr);
extern u32  lfh_peek32(u32 addr);
extern void lfh_poke8(u32 addr, u8 v);
extern void lfh_poke16(u32 addr, u16 v);
extern void lfh_poke32(u32 addr, u32 v);
extern void lfh_memcpy_far(u32 dst, u32 src, u32 n);
extern void lfh_enable_a20(void);
extern void lfh_switch_pm(void);
extern int  lfh_copy_high(u32 dst_phys, u16 words);
extern void lfh_memcpy_high(u32 dst, u32 src, u32 n);
extern void lfh_boot_kernel(void);
extern void lfh_copy_high_pm(u32 dst, u32 n, u32 src);

#define CFG_LBA_CD   5u
#define CFG_LBA_HD   9u
#define KERNEL_LBA   24u
#define STAGE3_LBA_CD 9u
#define STAGE3_LBA_HD 16u
#define RM_BASE      0x90000u
#define CFG_ADDR     0x11000u
#define CD_K_LBA_OFF 80u
#define CD_FLAGS_OFF 88u
#define HIGH_BASE    0x100000u
#define CHUNK        0x8000u

static void die(const char *msg)
{
    lfh_real_puts("\r\nLFH BOOT ERROR: ");
    lfh_real_puts(msg);
    lfh_real_puts("\r\n");
    for (;;) { }
}

static void load_kernel_cd(void)
{
    u32 klba = lfh_peek32(CFG_ADDR + CD_K_LBA_OFF);
    if (!klba) die("no cd kernel lba");
    if (lfh_read_sectors(klba, 1, 0, 0x9000) != 0)
        die("cannot read cd kernel header");
    if (lfh_peek32(RM_BASE + 0x202) != 0x53726448u)
        die("no HdrS signature");

    u8 ss = lfh_peek8(RM_BASE + 0x1F1);
    if (!ss) ss = 4;
    if ((((u32)ss + 1u) & 3u) != 0) die("kernel setup misaligned");
    u32 syssize = lfh_peek32(RM_BASE + 0x1F4);
    if (!syssize) die("no syssize");

    u32 total = syssize * 16u;
    u32 lba = klba + (((u32)ss + 1u) >> 2);
    u32 done = 0;
    lfh_real_puts("CD kernel load\r\n");
    while (done < total) {
        u32 left = total - done;
        u32 chunk = left > CHUNK ? CHUNK : left;
        u16 count = (u16)((chunk + 2047u) >> 11);
        if (lfh_read_sectors(lba, count, 0, 0x2000) != 0)
            die("cd kernel read failed");
        lfh_copy_high_pm(HIGH_BASE + done, chunk, 0x20000u);
        done += chunk;
        lba += (u32)count;
    }
    lfh_poke8(CFG_ADDR + CD_FLAGS_OFF, 1);
}

static int cfg_valid(void)
{
    return lfh_peek32(CFG_ADDR) == 0x4348464Cu &&
           lfh_peek8(CFG_ADDR + 4) == 1u &&
           lfh_peek8(CFG_ADDR + 5) == 72u;
}

void lfh_main(void)
{
    u32 s3lba = STAGE3_LBA_HD;
    u32 cfglba = CFG_LBA_CD;
    lfh_real_puts("LFH stage2: loading kernel...\r\n");
    lfh_enable_a20();
    if (lfh_read_sectors(cfglba, 1, 0x0000, 0x1100) != 0)
        die("cannot read config");
    if (!cfg_valid()) {
        cfglba = CFG_LBA_HD;
        if (lfh_read_sectors(cfglba, 1, 0x0000, 0x1100) != 0)
            die("cannot read config");
        if (!cfg_valid()) die("bad config");
        s3lba = STAGE3_LBA_HD;
    } else {
        s3lba = STAGE3_LBA_CD;
    }
    if (lfh_read_sectors(s3lba, 8, 0x0000, 0x1200) != 0)
        die("cannot read stage3");

    if (lfh_peek8(CFG_ADDR + CD_FLAGS_OFF) & 1u) {
        load_kernel_cd();
        lfh_switch_pm();
    }

    if (lfh_read_sectors(KERNEL_LBA, 2, 0x0000, 0x9000) != 0) {
        die("cannot read kernel header");
    }

    if (lfh_peek32(RM_BASE + 0x202) != 0x53726448u) {
        die("no HdrS signature");
    }

    u16 proto = lfh_peek16(RM_BASE + 0x206);
    if (proto < 0x0202) { die("old boot protocol"); }

    u8 setup_sects = lfh_peek8(RM_BASE + 0x1F1);
    if (!setup_sects) setup_sects = 4;
    lfh_switch_pm();
}
