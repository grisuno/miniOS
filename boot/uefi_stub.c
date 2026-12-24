/** Docstring: boot/uefi_stub.c -- Minimal MiniOS UEFI stub (Phase 1).
 *
 * A freestanding PE/COFF application (BOOTX64.EFI, and BOOTIA32.EFI for
 * 32-bit firmware on a 64-bit processor) proving the
 * UEFI firmware handshake MiniOS needs: entry through efi_main with
 * the system table, console + COM1 banner, GOP mode query (reported
 * when the firmware ships a video driver, unavailable on headless
 * OVMF), a full memory-map retrieval and a boot-disk read proving
 * Block I/O (LBA 0 carries the MBR signature). Hand-rolled UEFI
 * types (no gnu-efi): only the tables this phase touches, with the
 * MS x64 ABI on every firmware call and the 24-byte table header
 * present (both were proven necessary the hard way: SysV calls hang
 * and a missing header turns the first call into a jump at the
 * "BOOTSERV" magic itself).
 *
 * Phase 2a (landed): SimpleFileSystem reads kernel.bin whole,
 * ExitBootServices, then a 64-bit entry prints the handoff block over
 * serial and halts (load + exit + jump with no kernel changes).
 * Slices (b) dynamic framebuffer and (c) full boot to shell stay
 * future work; VESA/VGA text is the fallback, INT 13h paths untouched.
 *
 * Hand-rolled GUIDs are byte-checked against EDK2, never memory:
 * LoadedImage is 5B1B31A1 (not B1) and SFS Data2 is 0x6459 (not
 * 0x52); each wrong byte is a silent EFI_NOT_FOUND with no hint
 * which nibble lied.
 */

typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
/** Docstring: The firmware's own word: 8 bytes, or 4 under 32-bit firmware,
 * which some machines with a 64-bit processor carry (BOOTIA32.EFI). */
typedef unsigned long uintn;
typedef uintn efi_status;
typedef void *efi_handle;
typedef u64 efi_physical_addr;
typedef u64 efi_virtual_addr;

/* UEFI firmware calls use the Microsoft x64 ABI (rcx, rdx, r8, r9),
 * never System V. Every function pointer below carries ms_abi, and
 * efi_main itself is entered that way; without this the first table
 * call jumps wild (proven by a silent hang after the COM1 banner,
 * which needs no tables at all). */
#include "bootdefs.h"
#include "uefi_tramp.h"

#ifdef __i386__
#define EFIABI
#else
#define EFIABI __attribute__((ms_abi))
#endif

#define EFI_SUCCESS 0

typedef struct {
    char magic[8];
    u32 revision;
    u32 header_size;
    u32 crc32;
    u32 reserved;
} efi_table_header;

typedef struct {
    u16 scan;
    u16 unicode;
} efi_input_key;

typedef struct efi_simple_text_output efi_simple_text_output;
typedef efi_status (EFIABI *efi_text_out)(efi_simple_text_output *self, u16 *str);

struct efi_simple_text_output {
    void *reset;
    efi_text_out output_string;
    void *test_string;
    void *query_mode;
    void *set_mode;
    void *set_attribute;
    void *clear_screen;
    void *set_cursor;
    void *enable_cursor;
    void *mode;
};

typedef struct {
    u32 red_mask;
    u32 green_mask;
    u32 blue_mask;
    u32 reserved_mask;
} efi_pixel_bitmask;

typedef struct {
    u32 version;
    u32 horizontal;
    u32 vertical;
    int pixel_format;
    efi_pixel_bitmask pixel_info;
    u32 pixels_per_line;
} efi_gop_mode_info;

typedef struct {
    u32 max_mode;
    u32 mode;
    efi_gop_mode_info *info;
    uintn info_size;
    efi_physical_addr fb_base;
    uintn fb_size;
} efi_gop_mode;

typedef struct efi_gop efi_gop;
struct efi_gop {
    efi_status (EFIABI *query_mode)(efi_gop *self, u32 mode, uintn *size,
        efi_gop_mode_info **info);
    efi_status (EFIABI *set_mode)(efi_gop *self, u32 mode);
    void *blt;
    efi_gop_mode *mode;
};

typedef struct {
    u32 type;
    efi_physical_addr phys;
    efi_virtual_addr virt;
    u64 pages;
    u64 attr;
} efi_mem_desc;

typedef struct {
    /* The table opens with the 24-byte header (Signature, Revision,
     * HeaderSize, CRC32, Reserved): omitting it shifts every slot by
     * three and turns the first call into a jump to the "BOOTSERV"
     * magic itself (#GP with RIP="BOOTSERV", the signature failure
     * of hand-rolled headers). */
    efi_table_header hdr;
    uintn (EFIABI *raise_tpl)(uintn tpl);
    void (EFIABI *restore_tpl)(uintn old);
    efi_status (EFIABI *allocate_pages)(int type, int mem, uintn pages,
        u64 *addr);
    void *free_pages;
    efi_status (EFIABI *get_memory_map)(uintn *size, efi_mem_desc *map, uintn *key,
        uintn *desc_size, u32 *desc_ver);
    efi_status (EFIABI *allocate_pool)(int type, uintn size, void **buf);
    efi_status (EFIABI *free_pool)(void *buf);
    void *create_event;
    void *set_timer;
    void *wait_for_event;
    void *signal_event;
    void *close_event;
    void *check_event;
    void *install_protocol;
    void *reinstall_protocol;
    void *uninstall_protocol;
    efi_status (EFIABI *handle_protocol)(efi_handle handle, u8 *guid,
        void **iface);
    void *reserved;
    void *register_notify;
    void *locate_handle;
    void *locate_device_path;
    void *install_config_table;
    void *load_image;
    void *start_image;
    void *exit;
    void *unload_image;
    efi_status (EFIABI *exit_boot_services)(efi_handle image, uintn key);
    efi_status (EFIABI *get_next_mono)(u64 *count);
    efi_status (EFIABI *stall)(uintn us);
    void *set_watchdog;
    void *connect_controller;
    void *disconnect_controller;
    void *open_protocol;
    void *close_protocol;
    void *open_protocol_info;
    void *protocols_per_handle;
    void *locate_handle_buffer;
    efi_status (EFIABI *locate_protocol)(void *guid, void *reg, void **iface);
    void *install_mult_protocols;
    void *uninstall_mult_protocols;
    void *calc_crc32;
    void (EFIABI *copy_mem)(void *dst, void *src, uintn len);
    void *set_mem;
    void *create_event_ex;
} efi_boot_services;

/* One EFI configuration table entry: vendor GUID plus a pointer. The
 * ACPI 2.0 and ACPI 1.0 GUIDs carry the RSDP. */
typedef struct {
    u8 guid[16];
    void *table;
} efi_config_table;

typedef struct {
    efi_table_header hdr;
    u16 *fw_vendor;
    u32 fw_revision;
    efi_handle con_in_handle;
    void *con_in;
    efi_handle con_out_handle;
    efi_simple_text_output *con_out;
    efi_handle stderr_handle;
    efi_simple_text_output *stderr_out;
    void *runtime;
    efi_boot_services *boot;
    uintn num_tables;
    efi_config_table *tables;
} efi_system_table;

static efi_system_table *st;
static efi_boot_services *bs;

/** Docstring: Set while the firmware's text console may be called. */
static int firmware_console;

/** Docstring: Polls of the UART before a byte is dropped, so a machine whose
 * serial port never answers still boots. */
#define COM1_POLLS 100000u

static void com1_putc(char c) {
    unsigned short port = 0x3F8;
    unsigned char s;
    unsigned polls = COM1_POLLS;
    do {
        __asm__ volatile("inb %1, %0" : "=a"(s) : "Nd"((unsigned short)(port + 5)));
    } while (!(s & 0x20) && --polls);
    __asm__ volatile("outb %0, %1" : : "a"((unsigned char)c), "Nd"(port));
}

static void console_putc(char c) {
    u16 text[2];
    if (!firmware_console || !st->con_out || !st->con_out->output_string) return;
    text[0] = (u16)(unsigned char)c;
    text[1] = 0;
    st->con_out->output_string(st->con_out, text);
}

/** Docstring: Print on the firmware's console, then on COM1. The whole text
 * each time: firmware often shows its console on COM1 too, and alternating
 * letters would make both copies unreadable. */
static void puts_both(const char *s) {
    void (*const put[])(char) = { console_putc, com1_putc };
    unsigned i;
    const char *p;
    for (i = 0; i < 2; i++)
        for (p = s; *p; p++) {
            if (*p == '\n') put[i]('\r');
            put[i](*p);
        }
}

static void puts_con(const u16 *s) {
    if (st && st->con_out && st->con_out->output_string)
        st->con_out->output_string(st->con_out, (u16 *)s);
}

static void put_number(uintn v) {
    char buf[21];
    int i = 20;
    buf[i] = '\0';
    do {
        buf[--i] = (char)('0' + v % 10);
        v /= 10;
    } while (v);
    puts_both(buf + i);
}

static void put_hex(u64 v) {
    char buf[17];
    int i;
    for (i = 0; i < 16; i++) buf[i] = "0123456789abcdef"[(v >> ((15 - i) * 4)) & 0xF];
    buf[16] = '\0';
    puts_both("0x");
    puts_both(buf);
}

static u8 gop_guid[16] = { 0xDE, 0xA9, 0x42, 0x90, 0xDC, 0x23, 0x38, 0x4A,
    0x96, 0xFB, 0x7A, 0xDE, 0xD0, 0x80, 0x51, 0x6A };

/* Block I/O protocol (boot disk proof): Revision, Media pointer,
 * Reset, ReadBlocks, WriteBlocks, FlushBlocks. Only Media->BlockSize
 * and a one-block read are touched. */
typedef struct {
    u64 revision;
    void *media;
    void *reset;
    efi_status (EFIABI *read_blocks)(void *self, u32 media_id, u64 lba,
        uintn buf_size, void *buf);
    void *write_blocks;
    void *flush_blocks;
} efi_block_io;

typedef struct {
    u32 media_id;
    u8 removable;
    u8 present;
    u8 logical_partition;
    u8 read_only;
    u8 write_caching;
    u32 block_size;
    u32 io_align;
    u64 last_block;
} efi_block_media;

static u8 blk_guid[16] = { 0x21, 0x5B, 0x4E, 0x96, 0x59, 0x64, 0xD2, 0x11,
    0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B };

/** Docstring: Memory map snapshot. Laptop firmware reports hundreds of
 * 48-byte descriptors, far past the few dozen of a virtual machine. */
static u8 mmap_buf[65536];
static uintn mmap_size;
static uintn mmap_key;
static uintn desc_size;

#define EFI_LOADER_DATA 2
#define EFI_FILE_MODE_READ 1u
#define EFI_BUFFER_TOO_SMALL (((uintn)1 << (sizeof(uintn) * 8u - 1u)) | 5u)
#define UEFI_KERNEL_MAX (32u * 1024u * 1024u)

typedef struct {
    u32 rev;
    efi_handle parent;
    void *systab;
    efi_handle dev;
} efi_loaded_image;

typedef struct efi_file efi_file;
typedef efi_status (EFIABI *efi_file_open)(efi_file *self, efi_file **nh,
    u16 *name, u64 mode, u64 attr);
typedef efi_status (EFIABI *efi_file_read)(efi_file *self, uintn *size,
    void *buf);
typedef efi_status (EFIABI *efi_file_getinfo)(efi_file *self, u8 *guid,
    uintn *size, void *buf);

struct efi_file {
    u64 rev;
    efi_file_open open;
    void *close;
    void *del;
    efi_file_read read;
    void *write;
    void *getpos;
    void *setpos;
    efi_file_getinfo get_info;
    void *set_info;
    void *flush;
};

typedef struct {
    u64 rev;
    efi_status (EFIABI *open_volume)(void *self, efi_file **root);
} efi_sfs;

static u8 sfs_guid[16] = { 0x22, 0x5B, 0x4E, 0x96, 0x59, 0x64, 0xD2, 0x11,
    0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B };

static u8 loaded_guid[16] = { 0xA1, 0x31, 0x1B, 0x5B, 0x62, 0x95, 0xD2, 0x11,
    0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B };

static u8 fileinfo_guid[16] = { 0x92, 0x6E, 0x57, 0x09, 0x3F, 0x6D, 0xD2, 0x11,
    0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B };

/** Docstring: Loader and kernel low-memory zone: page tables, boot blocks,
 * user tables, AP stub and boot stack (physical map in boot-memory.md). */
#define UBOOT_LOW_START 0x1000UL
#define UBOOT_LOW_END 0x90000UL
#define UBOOT_EXIT_TRIES 8u
#define UBOOT_MIN_W 1024u
#define UBOOT_MIN_H 768u
#define UBOOT_MAX_W 1920u
#define UBOOT_MAX_H 1200u
#define GOP_FORMAT_BGR 1
#define UBOOT_KERN_SPAN 0x300000UL
#define UBOOT_GDT 0x8000UL

/* ACPI RSDP GUIDs, byte order as stored (Data1..3 little-endian):
 * ACPI 2.0 8868E871-E4F1-11D3-BC22-0080C73C8881 and
 * ACPI 1.0 EB9D2D30-2D88-11D3-9A16-0090273FC14D. */
static u8 acpi20_guid[16] = { 0x71, 0xE8, 0x68, 0x88, 0xF1, 0xE4, 0xD3, 0x11,
    0xBC, 0x22, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 };
static u8 acpi10_guid[16] = { 0x30, 0x2D, 0x9D, 0xEB, 0x88, 0x2D, 0xD3, 0x11,
    0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D };

static u64 ursdp;

/* Find the RSDP in the firmware configuration table, preferring the ACPI
 * 2.0 entry (it carries the XSDT). The kernel validates whatever is
 * handed over, so this is a hint, never a trusted pointer. */
static u64 find_rsdp(void) {
    uintn i;
    u64 v1 = 0;
    unsigned k;
    if (!st->tables) return 0;
    for (i = 0; i < st->num_tables; i++) {
        int m20 = 1;
        int m10 = 1;
        for (k = 0; k < 16; k++) {
            if (st->tables[i].guid[k] != acpi20_guid[k]) m20 = 0;
            if (st->tables[i].guid[k] != acpi10_guid[k]) m10 = 0;
        }
        if (m20) return (u64)(unsigned long)st->tables[i].table;
        if (m10 && !v1) v1 = (u64)(unsigned long)st->tables[i].table;
    }
    return v1;
}

static u64 ugop_fb;
static unsigned ugop_pitch;
static unsigned ugop_w;
static unsigned ugop_h;
static int ugop_ok;

static void w_u16(unsigned long addr, unsigned v) {
    volatile unsigned char *p = (volatile unsigned char *)addr;
    p[0] = (unsigned char)(v & 0xFFu);
    p[1] = (unsigned char)((v >> 8) & 0xFFu);
}

static void w_u32(unsigned long addr, unsigned long v) {
    volatile unsigned char *p = (volatile unsigned char *)addr;
    p[0] = (unsigned char)(v & 0xFFu);
    p[1] = (unsigned char)((v >> 8) & 0xFFu);
    p[2] = (unsigned char)((v >> 16) & 0xFFu);
    p[3] = (unsigned char)((v >> 24) & 0xFFu);
}

static void w_u64(unsigned long addr, unsigned long long v) {
    unsigned i;
    volatile unsigned char *p = (volatile unsigned char *)addr;
    for (i = 0; i < 8; i++)
        p[i] = (unsigned char)((v >> (i * 8)) & 0xFFu);
}

/** Docstring: Report a fatal condition where the user can read it and stop. */
static void halt_with(const char *why) {
    puts_both(why);
    for (;;)
        __asm__ volatile("hlt");
}

/** Docstring: Refresh the memory map snapshot; 0 when it does not fit. */
static int read_memory_map(void) {
    u32 ver = 0;
    mmap_size = sizeof(mmap_buf);
    desc_size = 0;
    return bs->get_memory_map(&mmap_size, (efi_mem_desc *)mmap_buf, &mmap_key,
                              &desc_size, &ver) == EFI_SUCCESS && desc_size != 0;
}

/** Docstring: True when the firmware releases all of [start, end) once boot
 * services end: loader, boot-services and conventional memory. Descriptors
 * may come unsorted, so covered bytes are summed; they never overlap. */
static int range_is_ram(u64 start, u64 end) {
    uintn off;
    u64 covered = 0;
    for (off = 0; off + desc_size <= mmap_size; off += desc_size) {
        const efi_mem_desc *d = (const efi_mem_desc *)(mmap_buf + off);
        u64 a = d->phys;
        u64 b = d->phys + d->pages * 4096u;
        if (d->type != 1 && d->type != 2 && d->type != 3 && d->type != 4 && d->type != 7)
            continue;
        if (a < start) a = start;
        if (b > end) b = end;
        if (a < b) covered += b - a;
    }
    return covered == end - start;
}

/** Docstring: True when p lies past the memory the kernel copy overwrites. */
static int above_kernel(const void *p) {
    return (unsigned long)p >= UBOOT_KERN_BASE + UBOOT_KERN_SPAN;
}

/** Docstring: End boot services. Reading the map and leaving must use the
 * same key, and a timer event between both calls changes it, so a stale key
 * is answered with a fresh map as the specification asks. The console is
 * gone from the first attempt on: no firmware call may follow it except
 * these two. */
static int leave_firmware(efi_handle image) {
    unsigned tries;
    firmware_console = 0;
    for (tries = 0; tries < UBOOT_EXIT_TRIES; tries++) {
        if (!read_memory_map()) return 0;
        if (bs->exit_boot_services(image, mmap_key) == EFI_SUCCESS) return 1;
    }
    return 0;
}

/** Docstring: Prefer a mode the desktop is designed for. A firmware that
 * already runs the panel between the two bounds is left alone; outside them
 * the largest direct-colour mode that fits is set, and a refusal keeps the
 * current one. */
static void choose_mode(efi_gop *gop) {
    const efi_gop_mode_info *now = gop->mode->info;
    u32 best = gop->mode->mode;
    u64 best_px = 0;
    u32 m;
    if (now->horizontal >= UBOOT_MIN_W && now->vertical >= UBOOT_MIN_H &&
            now->horizontal <= UBOOT_MAX_W && now->vertical <= UBOOT_MAX_H)
        return;
    for (m = 0; m < gop->mode->max_mode; m++) {
        efi_gop_mode_info *i = 0;
        uintn size = 0;
        u64 px;
        if (gop->query_mode(gop, m, &size, &i) != EFI_SUCCESS || !i) continue;
        px = (u64)i->horizontal * i->vertical;
        if (i->pixel_format == GOP_FORMAT_BGR && i->horizontal <= UBOOT_MAX_W &&
                i->vertical <= UBOOT_MAX_H && px > best_px) {
            best = m;
            best_px = px;
        }
    }
    if (best_px && best != gop->mode->mode)
        (void)gop->set_mode(gop, best);
}

static void boot_kernel(unsigned long src, unsigned long len) {
    unsigned char *d = (unsigned char *)UBOOT_KERN_BASE;
    unsigned char *s = (unsigned char *)src;
    unsigned char *t = (unsigned char *)UBOOT_TRAMP;
    unsigned long n;
    unsigned i;
    for (n = 0; n < len; n++) d[n] = s[n];
    for (n = len; n < UBOOT_KERN_SPAN; n++) d[n] = 0;
    puts_both("uefi: copied\n");
    w_u32(0x7E14u, UBOOT_KERN_BASE);
    w_u64(BOOT_RSDP_ADDR, ursdp);
    w_u32(BOOT_RSDP_MAGIC_ADDR, ursdp ? BOOT_RSDP_MAGIC : 0u);
    if (ugop_ok) {
        w_u32(0x7E20u, (unsigned long)(ugop_fb & 0xFFFFFFFFUL));
        w_u16(0x7E24u, ugop_pitch);
        w_u16(0x7E26u, ugop_w);
        w_u16(0x7E28u, ugop_h);
        *(volatile unsigned char *)(VBE_INFO_ADDR + VBE_INFO_VALID_OFF) = VBE_INFO_VALID_64;
        w_u32(VBE_INFO_ADDR + VBE_INFO_BASE_HI_OFF, (unsigned long)(ugop_fb >> 32));
        *(volatile unsigned char *)0x7E2Bu = 32;
    } else {
        for (i = 0; i < 12; i++)
            *(volatile unsigned char *)(0x7E20UL + i) = 0;
    }
    w_u64(UBOOT_GDT, 0x0000000000000000ULL);
    w_u64(UBOOT_GDT + 8u, 0x00209A0000000000ULL);
    w_u64(UBOOT_GDT + 16u, 0x0000920000000000ULL);
    w_u64(UBOOT_GDT + 24u, 0x0000F20000000000ULL);
    w_u64(UBOOT_GDT + 32u, 0x0020FA0000000000ULL);
    w_u16(UBOOT_GDT_DESC, 39u);
    w_u32(UBOOT_GDT_DESC + 2u, UBOOT_GDT);
    for (n = 0; n < 12288u; n++)
        *(volatile unsigned char *)(0x1000u + n) = 0;
    w_u64(0x1000u, 0x2003u);
    w_u64(0x2000u, 0x3003u);
    for (i = 0; i < 512; i++)
        w_u64(0x3000u + (unsigned long)i * 8u,
                ((unsigned long long)i << 21) | 0x83u);
    for (i = 0; uefi_tramp + i < uefi_tramp_end; i++) t[i] = uefi_tramp[i];
    ((void (*)(void))(UBOOT_TRAMP))();
}

efi_status EFIABI efi_main(efi_handle image, efi_system_table *systab) {
    efi_gop *gop = 0;
    efi_status rc;
    st = systab;
    bs = systab->boot;
    firmware_console = 1;
    puts_con((u16 *)L"MiniOS UEFI stub\r\n");
    puts_both("uefi: MiniOS stub alive\n");
    if (!processor_ok()) halt_with("uefi: this processor is 32-bit; MiniOS needs a 64-bit one\n");
    ursdp = find_rsdp();
    puts_both(ursdp ? "uefi: ACPI RSDP found\n" : "uefi: no ACPI RSDP\n");
    rc = bs->locate_protocol(gop_guid, 0, (void **)&gop);
    if (rc == EFI_SUCCESS && gop && gop->mode && gop->mode->info) {
        puts_both("uefi: GOP ok\n");
        choose_mode(gop);
        if (gop->mode->fb_base != 0 &&
                gop->mode->info->pixel_format >= 0 &&
                gop->mode->info->pixel_format <= 2 &&
                gop->mode->info->pixels_per_line > 0 &&
                gop->mode->info->pixels_per_line < 16384u) {
            ugop_fb = gop->mode->fb_base;
            ugop_pitch = gop->mode->info->pixels_per_line * 4u;
            ugop_w = gop->mode->info->horizontal;
            ugop_h = gop->mode->info->vertical;
            ugop_ok = (ugop_w > 0 && ugop_h > 0) ? 1 : 0;
        }
        puts_both("uefi: mode ");
        put_number(gop->mode->mode);
        puts_both(" ");
        put_number(gop->mode->info->horizontal);
        puts_both("x");
        put_number(gop->mode->info->vertical);
        puts_both(" fb=");
        put_hex(gop->mode->fb_base);
        puts_both(" pitch=");
        put_number(gop->mode->info->pixels_per_line);
        puts_both("\n");
    } else {
        puts_both("uefi: GOP unavailable\n");
    }
    if (!read_memory_map())
        halt_with("uefi: mmap read failed\n");
    puts_both("uefi: mmap entries=");
    put_number(mmap_size / desc_size);
    puts_both("\n");
    puts_both("uefi: stub ok\n");
    {
        /* Boot-disk proof: the Block I/O protocol must exist (we
         * booted from this disk), and LBA 0 must carry the MBR
         * signature this image was built with. */
        efi_block_io *blk = 0;
        rc = bs->locate_protocol(blk_guid, 0, (void **)&blk);
        if (rc == EFI_SUCCESS && blk) {
            efi_block_media *m = (efi_block_media *)blk->media;
            static u8 sec[512];
            if (m && blk->read_blocks) {
                rc = blk->read_blocks(blk, m->media_id, 0, 512, sec);
                if (rc == EFI_SUCCESS && sec[510] == 0x55 && sec[511] == 0xAA)
                    puts_both("uefi: LBA0 ok\n");
                else
                    puts_both("uefi: LBA0 mismatch\n");
            } else {
                puts_both("uefi: blockio unavailable\n");
            }
        } else {
            puts_both("uefi: blockio unavailable\n");
        }
    }
    {
        efi_loaded_image *loaded = 0;
        efi_sfs *fs = 0;
        efi_file *root = 0;
        efi_file *kfile = 0;
        uintn info_size = 0;
        uintn fsize = 0;
        void *kbuf = 0;
        unsigned char *magic = 0;
        rc = bs->handle_protocol(image, loaded_guid, (void **)&loaded);
        if (rc == EFI_SUCCESS && loaded && loaded->dev)
            rc = bs->handle_protocol(loaded->dev, sfs_guid, (void **)&fs);
        else
            rc = 1;
        if (rc == EFI_SUCCESS && fs && fs->open_volume)
            rc = fs->open_volume(fs, &root);
        else
            rc = 1;
        if (rc == EFI_SUCCESS && root && root->open)
            rc = root->open(root, &kfile, (u16 *)L"kernel.bin",
                EFI_FILE_MODE_READ, 0);
        else
            rc = 1;
        if (rc != EFI_SUCCESS || !kfile || !kfile->get_info || !kfile->read) {
            halt_with("uefi: SFS unavailable\n");
        }
        puts_both("uefi: SFS ok\n");
        rc = kfile->get_info(kfile, fileinfo_guid, &info_size, (void *)0);
        if ((rc != EFI_SUCCESS && rc != EFI_BUFFER_TOO_SMALL) ||
                info_size < 16 || info_size > 4096) {
            halt_with("uefi: kernel.bin unreadable\n");
        }
        {
            void *ibuf = 0;
            unsigned char *ib = 0;
            u64 size = 0;
            unsigned i;
            rc = bs->allocate_pool(EFI_LOADER_DATA, info_size, &ibuf);
            if (rc != EFI_SUCCESS || !ibuf) {
                halt_with("uefi: kernel.bin unreadable\n");
            }
            rc = kfile->get_info(kfile, fileinfo_guid, &info_size, ibuf);
            if (rc != EFI_SUCCESS) {
                halt_with("uefi: kernel.bin unreadable\n");
            }
            ib = (unsigned char *)ibuf;
            for (i = 0; i < 8; i++)
                size |= (u64)ib[8 + i] << (i * 8);
            fsize = size > UEFI_KERNEL_MAX ? 0 : (uintn)size;
            bs->free_pool(ibuf);
        }
        if (fsize < 4096 || fsize > UEFI_KERNEL_MAX) {
            halt_with("uefi: kernel.bin unreadable\n");
        }
        rc = bs->allocate_pool(EFI_LOADER_DATA, fsize, &kbuf);
        if (rc != EFI_SUCCESS || !kbuf) {
            halt_with("uefi: kernel.bin unreadable\n");
        }
        {
            uintn want = fsize;
            rc = kfile->read(kfile, &fsize, kbuf);
            if (rc != EFI_SUCCESS || fsize != want) {
                halt_with("uefi: kernel.bin unreadable\n");
            }
        }
        puts_both("uefi: kernel ");
        put_number(fsize);
        puts_both(" bytes\n");
        magic = (unsigned char *)kbuf;
        if (fsize < 4096 || (magic[0] | magic[1] | magic[2] | magic[3]) == 0) {
            halt_with("uefi: image mismatch\n");
        }
        puts_both("uefi: image ok\n");
        if (!range_is_ram(UBOOT_KERN_BASE, UBOOT_KERN_BASE + UBOOT_KERN_SPAN))
            halt_with("uefi: kernel memory unavailable\n");
        if (!range_is_ram(UBOOT_LOW_START, UBOOT_LOW_END))
            puts_both("uefi: warning, firmware keeps part of low memory\n");
        if (!above_kernel(kbuf) || !above_kernel(&info_size) ||
                !above_kernel(uefi_tramp))
            halt_with("uefi: loader sits on the kernel's memory\n");
        puts_both("uefi: handoff kernel=");
        put_number(fsize);
        puts_both("\nuefi: jumping to kernel\n");
        if (!leave_firmware(image))
            halt_with("uefi: exit failed\n");
        puts_both("uefi: exited boot services\n");
        {
            boot_kernel((unsigned long)kbuf, (unsigned long)fsize);
            puts_both("uefi: jump failed\n");
        }
    }
    for (;;) {
        __asm__ volatile("hlt");
    }
}
