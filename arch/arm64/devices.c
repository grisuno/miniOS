/** Docstring: Devices of a device-tree machine: virtio disk, keyboard and
 * pointer, and the ramfb display of the emulator's configuration port. */
#include "kernel.h"
#include "driver.h"
#include "fdt.h"
#include "settings.h"
#include "vga_fb.h"
#include "drivers/kbd.h"
#include "drivers/virtio_blk.h"
#include "drivers/virtio_mmio.h"
#include "arch/hal_io.h"
#include "arch/arm64/arm64.h"

#define SECTOR 512UL
#define BLK_F_FLUSH (1u << 9)
#define BLK_T_IN 0u
#define BLK_T_OUT 1u
#define BLK_T_FLUSH 4u
#define BLK_QUEUE 8u
#define BLK_TMO_MS 5000UL
#define BLK_STATUS_NONE 0xFFu

/** Docstring: Request header of the virtio block protocol. */
typedef struct {
    unsigned type;
    unsigned reserved;
    unsigned long sector;
} blk_header_t;

static vmmio_t blk;
static int blk_on;
static unsigned long blk_sectors;
static blk_header_t *blk_header;
static volatile unsigned char *blk_status;
static spinlock_t blk_lock = SPINLOCK_INIT;

int vblk_init(void) {
    unsigned long base, size;
    unsigned n;
    if (blk_on) return 1;
    blk_header = (blk_header_t *)kmalloc(sizeof(*blk_header) + 1u);
    if (!blk_header) return 0;
    blk_status = (volatile unsigned char *)(blk_header + 1);
    for (n = 0; fdt_find_compatible(arm64_fdt, "virtio,mmio", n, 0, &base, &size); n++) {
        if (!vmmio_open(&blk, base, VIRTIO_ID_BLOCK, BLK_F_FLUSH, BLK_QUEUE)) continue;
        if (blk.num < 3u) continue;
        vmmio_start(&blk);
        blk_sectors = vmmio_config32(&blk, 0) | ((unsigned long)vmmio_config32(&blk, 4) << 32);
        blk_on = 1;
        return 1;
    }
    kfree(blk_header);
    blk_header = 0;
    return 0;
}

int vblk_present(void) {
    return blk_on;
}

unsigned long vblk_sectors(void) {
    return blk_on ? blk_sectors : 0;
}

/** Docstring: One request: header, optional data, status byte. After a
 * timeout the device still owns the buffers, so it is retired for good. */
static int blk_request(unsigned type, unsigned long lba, void *buf, unsigned long bytes) {
    unsigned long deadline;
    unsigned head, len, d = 0;
    irqflags_t flags;
    int rc = -1;
    spin_lock_irqsave(&blk_lock, &flags);
    if (!blk_on) goto out;
    blk_header->type = type;
    blk_header->reserved = 0;
    blk_header->sector = lba;
    *blk_status = BLK_STATUS_NONE;
    blk.desc[0].addr = (unsigned long)blk_header;
    blk.desc[0].len = sizeof(*blk_header);
    blk.desc[0].flags = VMMIO_DESC_NEXT;
    blk.desc[0].next = 1;
    if (bytes) {
        d = 1;
        blk.desc[1].addr = (unsigned long)buf;
        blk.desc[1].len = (unsigned)bytes;
        blk.desc[1].flags = VMMIO_DESC_NEXT | (type == BLK_T_IN ? VMMIO_DESC_WRITE : 0u);
        blk.desc[1].next = 2;
    }
    blk.desc[d + 1].addr = (unsigned long)blk_status;
    blk.desc[d + 1].len = 1;
    blk.desc[d + 1].flags = VMMIO_DESC_WRITE;
    blk.desc[d + 1].next = 0;
    vmmio_submit(&blk, 0);
    deadline = ktime_ms() + BLK_TMO_MS;
    while (!vmmio_take(&blk, &head, &len)) {
        if ((long)(ktime_ms() - deadline) >= 0) {
            blk_on = 0;
            goto out;
        }
        arch_cpu_relax();
    }
    if (*blk_status == 0) rc = 0;
out:
    spin_unlock_irqrestore(&blk_lock, flags);
    return rc;
}

static int blk_range_ok(unsigned lba, unsigned count, const void *buf) {
    return buf && count && lba < blk_sectors && count <= blk_sectors - lba;
}

int vblk_read_sectors(unsigned lba, unsigned count, void *buf) {
    if (!blk_range_ok(lba, count, buf)) return -1;
    return blk_request(BLK_T_IN, lba, buf, count * SECTOR);
}

int vblk_write_sectors(unsigned lba, unsigned count, const void *buf) {
    if (!blk_range_ok(lba, count, buf)) return -1;
    if (blk_request(BLK_T_OUT, lba, (void *)(unsigned long)buf, count * SECTOR) != 0) return -1;
    if (!(blk.features & BLK_F_FLUSH)) return 0;
    return blk_request(BLK_T_FLUSH, 0, 0, 0);
}

static int ops_read(device_t *dev, unsigned lba, unsigned count, void *buf) {
    (void)dev;
    return vblk_read_sectors(lba, count, buf);
}

static int ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf) {
    (void)dev;
    return vblk_write_sectors(lba, count, buf);
}

static unsigned ops_total(device_t *dev) {
    (void)dev;
    return blk_sectors > 0xFFFFFFFFUL ? 0xFFFFFFFFu : (unsigned)blk_sectors;
}

static int ops_present(device_t *dev) {
    (void)dev;
    return blk_on;
}

static const block_ops_t blk_ops = { ops_read, ops_write, ops_total, ops_present };
static device_t blk_device = { "vblk0", DEV_TYPE_BLOCK, &blk_ops, 0, 0 };

void vblk_register_device(void) {
    device_register(&blk_device);
}

#define INPUT_MAX 4
#define INPUT_EVENTS 64u
#define EV_KEY 1u
#define EV_REL 2u
#define EV_ABS 3u
#define REL_WHEEL 8u
#define BTN_LEFT 0x110u
#define BTN_MIDDLE 0x112u
#define KEY_PC_LAST 0x58u
#define ABS_RANGE 32768L
#define SCAN_EXTENDED 0xE0u
#define SCAN_RELEASE 0x80u

/** Docstring: Event of the virtio input protocol, the Linux evdev triple. */
typedef struct {
    unsigned short type;
    unsigned short code;
    int value;
} input_event_t;

static vmmio_t input_dev[INPUT_MAX];
static input_event_t *input_buf[INPUT_MAX];
static int input_count;

/** Docstring: Keys whose set-1 scancode carries the extended prefix; the
 * other codes up to KEY_PC_LAST are the scancode itself. */
static const unsigned char input_extended[][2] = {
    { 96, 0x1C }, { 97, 0x1D }, { 98, 0x35 }, { 100, 0x38 }, { 102, 0x47 }, { 103, 0x48 },
    { 104, 0x49 }, { 105, 0x4B }, { 106, 0x4D }, { 107, 0x4F }, { 108, 0x50 }, { 109, 0x51 },
    { 110, 0x52 }, { 111, 0x53 }, { 125, 0x5B }, { 126, 0x5C }, { 127, 0x5D }
};

int arm64_input_init(void) {
    unsigned long base, size;
    unsigned n, i;
    for (n = 0; input_count < INPUT_MAX &&
                fdt_find_compatible(arm64_fdt, "virtio,mmio", n, 0, &base, &size); n++) {
        vmmio_t *v = &input_dev[input_count];
        input_event_t *ev;
        if (!vmmio_open(v, base, VIRTIO_ID_INPUT, 0, INPUT_EVENTS)) continue;
        ev = (input_event_t *)kmalloc(INPUT_EVENTS * sizeof(*ev));
        if (!ev) return input_count;
        vmmio_start(v);
        for (i = 0; i < v->num; i++) {
            v->desc[i].addr = (unsigned long)&ev[i];
            v->desc[i].len = sizeof(*ev);
            v->desc[i].flags = VMMIO_DESC_WRITE;
            vmmio_submit(v, (unsigned short)i);
        }
        input_buf[input_count++] = ev;
    }
    return input_count;
}

static void input_key(unsigned code, int value) {
    unsigned scan = 0, i;
    if (code >= BTN_LEFT && code <= BTN_MIDDLE) {
        int bit = settings_pointer_buttons(1 << (code - BTN_LEFT));
        mouse_state.buttons = value ? mouse_state.buttons | bit : mouse_state.buttons & ~bit;
        mouse_state.present = 1;
        return;
    }
    if (code && code <= KEY_PC_LAST) {
        scan = code;
    } else {
        for (i = 0; i < sizeof(input_extended) / sizeof(input_extended[0]); i++)
            if (input_extended[i][0] == code) scan = input_extended[i][1];
        if (!scan) return;
        (void)kbd_feed_scancode(SCAN_EXTENDED);
    }
    i = (unsigned)kbd_feed_scancode((unsigned char)(value ? scan : scan | SCAN_RELEASE));
    if ((int)i >= 0) kbd_q_push((unsigned char)i);
}

static void input_event(const input_event_t *e) {
    if (e->type == EV_KEY) {
        input_key(e->code, e->value);
    } else if (e->type == EV_REL) {
        if (e->code == 0) mouse_state.x += settings_pointer_scale(0, e->value);
        else if (e->code == 1) mouse_state.y += settings_pointer_scale(1, e->value);
        else if (e->code == REL_WHEEL) mouse_state.wheel -= settings_pointer_wheel(e->value);
        mouse_state.present = 1;
    } else if (e->type == EV_ABS && e->value >= 0 && e->value < ABS_RANGE) {
        if (e->code == 0) mouse_state.x = (int)((long)e->value * fb_width / ABS_RANGE);
        else if (e->code == 1) mouse_state.y = (int)((long)e->value * fb_height / ABS_RANGE);
        mouse_state.present = 1;
    }
}

void arm64_input_poll(void) {
    int d;
    for (d = 0; d < input_count; d++) {
        unsigned head, len, budget = INPUT_EVENTS;
        while (budget-- && vmmio_take(&input_dev[d], &head, &len)) {
            input_event_t e = input_buf[d][head];
            if (len >= sizeof(e)) input_event(&e);
            vmmio_submit(&input_dev[d], (unsigned short)head);
        }
    }
}

#define FWCFG_DMA 16
#define FWCFG_FILE_DIR 0x19u
#define FWCFG_DMA_ERROR 1u
#define FWCFG_DMA_READ 2u
#define FWCFG_DMA_SELECT 8u
#define FWCFG_DMA_WRITE 16u
#define FWCFG_NAME_LEN 56u
#define FWCFG_MAX_FILES 256u
#define FWCFG_TMO_MS 1000UL
#define FOURCC_XR24 0x34325258u
#define FB_ALIGN 4096UL
#define FB_BPP_BYTES 4

/** Docstring: One DMA command, big-endian fields. */
typedef struct {
    unsigned control;
    unsigned length;
    unsigned long address;
} fwcfg_dma_t;

typedef struct {
    unsigned size;
    unsigned short select;
    unsigned short reserved;
    char name[FWCFG_NAME_LEN];
} fwcfg_file_t;

typedef struct {
    unsigned long addr;
    unsigned fourcc;
    unsigned flags;
    unsigned width;
    unsigned height;
    unsigned stride;
} __attribute__((packed)) ramfb_config_t;

static volatile unsigned char *fwcfg;

/** Docstring: Run one configuration-port command; 1 when it completed. */
static int fwcfg_dma(unsigned control, void *buf, unsigned len) {
    static volatile fwcfg_dma_t cmd __attribute__((aligned(16)));
    unsigned long deadline = ktime_ms() + FWCFG_TMO_MS;
    unsigned left;
    cmd.control = __builtin_bswap32(control);
    cmd.length = __builtin_bswap32(len);
    cmd.address = __builtin_bswap64((unsigned long)buf);
    hal_mmio_mb();
    hal_mmio_write64((volatile unsigned long long *)(fwcfg + FWCFG_DMA),
                     __builtin_bswap64((unsigned long)&cmd));
    do {
        hal_mmio_rmb();
        left = __builtin_bswap32(cmd.control);
        if (left == 0) return 1;
        if (left & FWCFG_DMA_ERROR) return 0;
    } while ((long)(ktime_ms() - deadline) < 0);
    return 0;
}

/** Docstring: Selector of a named configuration file, 0 when absent. */
static unsigned fwcfg_find(const char *name) {
    static fwcfg_file_t file;
    static unsigned count_be;
    unsigned count, i;
    if (!fwcfg_dma((FWCFG_FILE_DIR << 16) | FWCFG_DMA_SELECT | FWCFG_DMA_READ, &count_be, 4)) return 0;
    count = __builtin_bswap32(count_be);
    if (count > FWCFG_MAX_FILES) count = FWCFG_MAX_FILES;
    for (i = 0; i < count; i++) {
        if (!fwcfg_dma(FWCFG_DMA_READ, &file, sizeof(file))) return 0;
        file.name[FWCFG_NAME_LEN - 1] = 0;
        if (kstrcmp(file.name, name) == 0) return __builtin_bswap16(file.select);
    }
    return 0;
}

int arm64_display_init(int width, int height) {
    static ramfb_config_t cfg;
    unsigned long base, size, bytes = (unsigned long)width * (unsigned long)height * FB_BPP_BYTES;
    unsigned select;
    void *mem;
    if (!fdt_find_compatible(arm64_fdt, "qemu,fw-cfg-mmio", 0, 0, &base, &size)) return 0;
    fwcfg = (volatile unsigned char *)base;
    select = fwcfg_find("etc/ramfb");
    if (!select) return 0;
    mem = kmalloc_aligned(bytes, FB_ALIGN);
    if (!mem) return 0;
    kmemset(mem, 0, bytes);
    cfg.addr = __builtin_bswap64((unsigned long)mem);
    cfg.fourcc = __builtin_bswap32(FOURCC_XR24);
    cfg.flags = 0;
    cfg.width = __builtin_bswap32((unsigned)width);
    cfg.height = __builtin_bswap32((unsigned)height);
    cfg.stride = __builtin_bswap32((unsigned)width * FB_BPP_BYTES);
    if (!fwcfg_dma((select << 16) | FWCFG_DMA_SELECT | FWCFG_DMA_WRITE, &cfg, sizeof(cfg))) {
        kfree(mem);
        return 0;
    }
    fb_phys_base = (unsigned long)mem;
    fb_va = (volatile uint8_t *)mem;
    fb_width = width;
    fb_height = height;
    fb_pitch = width * FB_BPP_BYTES;
    fb_bpp = 32;
    return 1;
}

#define RNG_BYTES 64u
#define RNG_TMO_MS 1000UL
#define RNG_TRIES 16
#define ISAR0_RNDR_SHIFT 60
#define ISAR0_FIELD 0xFUL

/** Docstring: One word from the processor's generator. The register's encoding
 * is spelled out because the kernel targets processors without it. The
 * condition flags say whether it had a number ready. */
static int rndr(unsigned long *out) {
    unsigned long v, ok;
    __asm__ volatile("mrs %0, s3_3_c2_c4_0\n\tcset %1, ne" : "=r"(v), "=r"(ok) : : "cc");
    *out = v;
    return ok != 0;
}

static int rndr_present(void) {
    unsigned long isar0;
    __asm__ volatile("mrs %0, id_aa64isar0_el1" : "=r"(isar0));
    return ((isar0 >> ISAR0_RNDR_SHIFT) & ISAR0_FIELD) != 0;
}

/** Docstring: Ask the virtio entropy device for up to RNG_BYTES. Returns how
 * many arrived in *data, 0 when there is no device or it does not answer. */
static unsigned virtio_entropy(const unsigned char **data) {
    static vmmio_t dev;
    static unsigned char *buf;
    static int state;
    unsigned long base, size, deadline;
    unsigned n, head, len;
    if (state == 0) {
        state = -1;
        buf = kmalloc(RNG_BYTES);
        for (n = 0; buf && fdt_find_compatible(arm64_fdt, "virtio,mmio", n, 0, &base, &size); n++)
            if (vmmio_open(&dev, base, VIRTIO_ID_ENTROPY, 0, 1)) {
                vmmio_start(&dev);
                state = 1;
                break;
            }
    }
    if (state < 0) return 0;
    dev.desc[0].addr = (unsigned long)buf;
    dev.desc[0].len = RNG_BYTES;
    dev.desc[0].flags = VMMIO_DESC_WRITE;
    vmmio_submit(&dev, 0);
    deadline = ktime_ms() + RNG_TMO_MS;
    while (!vmmio_take(&dev, &head, &len))
        if ((long)(ktime_ms() - deadline) >= 0) {
            state = -1;
            return 0;
        }
    *data = buf;
    return len > RNG_BYTES ? RNG_BYTES : len;
}

int arm64_entropy(void *out, unsigned long len) {
    unsigned char *p = out;
    int cpu = rndr_present();
    while (len) {
        const unsigned char *src = 0;
        unsigned long word, n = 0;
        int tries = RNG_TRIES;
        while (cpu && !n && tries--)
            if (rndr(&word)) {
                src = (const unsigned char *)&word;
                n = sizeof(word);
            }
        if (!n) n = virtio_entropy(&src);
        if (!n) return 0;
        if (n > len) n = len;
        kmemcpy(p, src, n);
        p += n;
        len -= n;
    }
    return 1;
}
