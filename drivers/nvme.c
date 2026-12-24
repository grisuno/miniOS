#include "kernel.h"
#include "driver.h"
#include "drivers/pci.h"
#include "drivers/nvme.h"
#include "arch/hal_io.h"

#define NVME_CLASS_BASE 0x01u
#define NVME_CLASS_SUB 0x08u
#define NVME_CLASS_PI 0x02u

#define NVME_REG_VS 0x08u
#define NVME_REG_CAP 0x00u
#define NVME_REG_CC 0x14u
#define NVME_REG_CSTS 0x1Cu
#define NVME_REG_AQA 0x24u
#define NVME_REG_ASQ 0x28u
#define NVME_REG_ACQ 0x30u
#define NVME_DB_BASE 0x1000u

#define NVME_CC_EN 1u
#define NVME_CC_IOSQES 6u
#define NVME_CC_IOCQES 4u
#define NVME_CSTS_RDY 1u

#define NVME_QSIZE 16u
#define NVME_SQE_LEN 64u
#define NVME_CQE_LEN 16u
#define NVME_PAGE 4096u
/** Docstring: Staging pages: one 32 KB command, the block layer's largest. */
#define NVME_STAGE_PAGES 8u
/** Docstring: Four queues, the Identify page, the PRP list, the staging. */
#define NVME_QPAGES (6u + NVME_STAGE_PAGES)

#define NVME_OPC_CREATE_IOSQ 0x01u
#define NVME_OPC_FLUSH 0x00u
#define NVME_OPC_WRITE 0x01u
#define NVME_OPC_READ 0x02u
#define NVME_OPC_CREATE_IOCQ 0x05u
#define NVME_OPC_IDENTIFY 0x06u
#define NVME_NSID 1u
#define NVME_CNS_NS 0u
#define NVME_CNS_CTRL 1u
/** Docstring: Identify controller byte with the transfer limit as a power
 * of two of 4 KB pages, 0 for none. */
#define NVME_ID_MDTS 77u
#define NVME_CAP_TO_SHIFT 24u
#define NVME_CAP_TO_UNIT_MS 500u
#define NVME_CAP_MPSMIN_SHIFT 48u
#define NVME_ALL_ONES 0xFFFFFFFFu
#define NVME_LBADS_512 9u

#define NVME_SECTOR 512u
#define NVME_PAGE_SECTORS (NVME_PAGE / NVME_SECTOR)
#define NVME_TMO_MS 5000u

static int xnv_on;
static volatile unsigned char *xnv_mmio;
static unsigned long xnv_mapped;
static unsigned long long xnv_bar;
static unsigned xnv_version;
static const char *xnv_note = "not probed";

static void xnv_outl(unsigned short port, unsigned val) {
    __asm__ volatile("outl %0, %1" : : "a"(val), "Nd"(port));
}

static unsigned xnv_inl(unsigned short port) {
    unsigned v;
    __asm__ volatile("inl %1, %0" : "=a"(v) : "Nd"(port));
    return v;
}

int nvme_present(void) {
    return xnv_on;
}

unsigned nvme_version(void) {
    return xnv_version;
}

const char *nvme_note(void) {
    return xnv_note;
}

static unsigned char *xnv_raw;
static unsigned char *xnv_asq;
static unsigned char *xnv_acq;
static unsigned char *xnv_sq;
static unsigned char *xnv_cq;
static unsigned char *xnv_id;
static unsigned char *xnv_stage;
static unsigned long long *xnv_prp;
static unsigned xnv_max_sectors;
static unsigned long xnv_ready_ms = NVME_TMO_MS;
/** Docstring: Owns the IO queue pair and the staging pages. A leaf. */
static spinlock_t xnv_lock = SPINLOCK_INIT;
static unsigned long xnv_nsze;
static unsigned xnv_stride;
static unsigned short xnv_atail;
static unsigned short xnv_ahead;
static unsigned short xnv_aphase;
static unsigned short xnv_stail;
static unsigned short xnv_shead;
static unsigned short xnv_sphase;
static unsigned short xnv_cid;
static unsigned long xnv_last_dw3;
static int xnv_last_tmo;

static unsigned xnv_r32(unsigned off) {
    return hal_mmio_read32((const volatile unsigned *)(xnv_mmio + off));
}

static void xnv_w32(unsigned off, unsigned val) {
    hal_mmio_write32((volatile unsigned *)(xnv_mmio + off), val);
}

static unsigned long long xnv_r64(unsigned off) {
    return hal_mmio_read64(
        (const volatile unsigned long long *)(xnv_mmio + off));
}

static void xnv_w64(unsigned off, unsigned long long val) {
    hal_mmio_write64((volatile unsigned long long *)(xnv_mmio + off), val);
}

static void xnv_put16(unsigned char *p, unsigned short v) {
    p[0] = (unsigned char)(v & 0xFFu);
    p[1] = (unsigned char)((v >> 8) & 0xFFu);
}

static void xnv_put32(unsigned char *p, unsigned long v) {
    p[0] = (unsigned char)(v & 0xFFu);
    p[1] = (unsigned char)((v >> 8) & 0xFFu);
    p[2] = (unsigned char)((v >> 16) & 0xFFu);
    p[3] = (unsigned char)((v >> 24) & 0xFFu);
}

static void xnv_put64(unsigned char *p, unsigned long long v) {
    unsigned i;
    for (i = 0; i < 8; i++)
        p[i] = (unsigned char)((v >> (i * 8)) & 0xFFu);
}

/** Docstring: Completion dword the controller may be writing right now. One
 * 32-bit load: read byte by byte, the phase bit could be new while the
 * command id was still the old one. */
static unsigned long xnv_get32(const unsigned char *p) {
    return *(const volatile unsigned *)p;
}

static int xnv_wait_rdy(unsigned want) {
    unsigned long deadline = ktime_ms() + xnv_ready_ms;
    for (;;) {
        unsigned csts = xnv_r32(NVME_REG_CSTS);
        if (((csts & NVME_CSTS_RDY) != 0) == (want != 0)) return 1;
        if ((long)(ktime_ms() - deadline) >= 0) return 0;
        __asm__ volatile("pause");
    }
}

static unsigned short xnv_next_cid(void) {
    xnv_cid++;
    if (xnv_cid == 0 || xnv_cid == 0xFFFFu) xnv_cid = 1;
    return xnv_cid;
}

static int xnv_poll(unsigned char *cq, unsigned cq_db, unsigned short *head,
        unsigned short *phase, unsigned short want_cid) {
    unsigned long deadline = ktime_ms() + NVME_TMO_MS;
    for (;;) {
        unsigned char *e = cq + (unsigned)(*head) * NVME_CQE_LEN;
        unsigned long dw3 = xnv_get32(e + 12);
        if (((dw3 >> 16) & 1u) == (unsigned long)*phase) {
            unsigned short cid = (unsigned short)(dw3 & 0xFFFFu);
            int ok = (dw3 >> 17) == 0 && cid == want_cid;
            xnv_last_dw3 = dw3;
            xnv_last_tmo = 0;
            *head = (unsigned short)(((unsigned)*head + 1) % NVME_QSIZE);
            if (*head == 0) *phase ^= 1u;
            xnv_w32(cq_db, (unsigned)*head);
            return ok;
        }
        if ((long)(ktime_ms() - deadline) >= 0) {
            xnv_last_tmo = 1;
            return 0;
        }
        __asm__ volatile("pause");
    }
}

static int xnv_cmd(unsigned char *sq, unsigned sq_db, unsigned char *cq,
        unsigned cq_db, unsigned short *tail, unsigned short *head,
        unsigned short *phase, unsigned opc, unsigned nsid,
        unsigned cdw10, unsigned cdw11, unsigned cdw12,
        unsigned long long prp1, unsigned long long prp2) {
    unsigned char cmd[NVME_SQE_LEN];
    unsigned short cid;
    unsigned i;
    for (i = 0; i < NVME_SQE_LEN; i++) cmd[i] = 0;
    cmd[0] = (unsigned char)opc;
    cid = xnv_next_cid();
    xnv_put16(cmd + 2, cid);
    xnv_put32(cmd + 4, nsid);
    xnv_put32(cmd + 8, 0u);
    xnv_put32(cmd + 12, 0u);
    xnv_put64(cmd + 24, prp1);
    xnv_put64(cmd + 32, prp2);
    xnv_put32(cmd + 40, cdw10);
    xnv_put32(cmd + 44, cdw11);
    xnv_put32(cmd + 48, cdw12);
    for (i = 0; i < NVME_SQE_LEN; i++)
        sq[(unsigned)(*tail) * NVME_SQE_LEN + i] = cmd[i];
    *tail = (unsigned short)(((unsigned)*tail + 1) % NVME_QSIZE);
    xnv_w32(sq_db, (unsigned)*tail);
    return xnv_poll(cq, cq_db, head, phase, cid);
}

static int xnv_queues(void) {
    unsigned long long cap;
    unsigned mqes;
    unsigned char *chunk;
    unsigned i;
    unsigned long long id_pa;
    unsigned long long nsze;
    unsigned char flbas;
    unsigned char lbads;
    cap = xnv_r64(NVME_REG_CAP);
    mqes = (unsigned)(cap & 0xFFFFu);
    xnv_stride = 4u << (unsigned)((cap >> 32) & 0xFu);
    xnv_ready_ms = ((cap >> NVME_CAP_TO_SHIFT) & 0xFFu) * NVME_CAP_TO_UNIT_MS;
    if (xnv_ready_ms < NVME_TMO_MS) xnv_ready_ms = NVME_TMO_MS;
    if ((cap >> NVME_CAP_MPSMIN_SHIFT) & 0xFu) {
        xnv_note = "controller does not support 4 KB pages";
        return 0;
    }
    if (mqes < NVME_QSIZE - 1) {
        xnv_note = "CAP.MQES below the 16-entry queues";
        return 0;
    }
    if (xnv_r32(NVME_REG_CSTS) & NVME_CSTS_RDY) {
        xnv_w32(NVME_REG_CC, xnv_r32(NVME_REG_CC) & ~NVME_CC_EN);
        if (!xnv_wait_rdy(0)) {
            xnv_note = "controller never quiesced, refusing to steal it";
            return 0;
        }
    }
    xnv_raw = kmalloc(NVME_QPAGES * 4096u + 0xFFFu);
    if (!xnv_raw) {
        xnv_note = "out of memory for queues";
        return 0;
    }
    chunk = (unsigned char *)(((unsigned long)xnv_raw + 0xFFFu) & ~0xFFFuL);
    for (i = 0; i < NVME_QPAGES * 4096u; i++) chunk[i] = 0;
    xnv_asq = chunk;
    xnv_acq = chunk + 4096u;
    xnv_sq = chunk + 8192u;
    xnv_cq = chunk + 12288u;
    xnv_id = chunk + 16384u;
    xnv_prp = (unsigned long long *)(chunk + 20480u);
    xnv_stage = chunk + 24576u;
    for (i = 1; i < NVME_STAGE_PAGES; i++)
        xnv_prp[i - 1] = (unsigned long)(xnv_stage + i * NVME_PAGE);
    xnv_w32(NVME_REG_AQA, ((NVME_QSIZE - 1) << 16) | (NVME_QSIZE - 1));
    xnv_w64(NVME_REG_ASQ, (unsigned long)xnv_asq);
    xnv_w64(NVME_REG_ACQ, (unsigned long)xnv_acq);
    xnv_w32(NVME_REG_CC, NVME_CC_EN | (NVME_CC_IOSQES << 16) |
             (NVME_CC_IOCQES << 20));
    if (!xnv_wait_rdy(1)) {
        xnv_note = "CSTS.RDY never asserted past the deadline";
        return 0;
    }
    xnv_atail = 0;
    xnv_ahead = 0;
    xnv_aphase = 1;
    id_pa = (unsigned long)xnv_id;
    if (!xnv_cmd(xnv_asq, NVME_DB_BASE, xnv_acq, NVME_DB_BASE + xnv_stride,
                 &xnv_atail, &xnv_ahead, &xnv_aphase, NVME_OPC_IDENTIFY,
                 0u, NVME_CNS_CTRL, 0u, 0u, id_pa, 0u)) {
        xnv_note = "Identify controller failed";
        return 0;
    }
    xnv_max_sectors = NVME_STAGE_PAGES * NVME_PAGE_SECTORS;
    if (xnv_id[NVME_ID_MDTS] && xnv_id[NVME_ID_MDTS] < 8u &&
        (NVME_PAGE_SECTORS << xnv_id[NVME_ID_MDTS]) < xnv_max_sectors)
        xnv_max_sectors = NVME_PAGE_SECTORS << xnv_id[NVME_ID_MDTS];
    if (!xnv_cmd(xnv_asq, NVME_DB_BASE, xnv_acq, NVME_DB_BASE + xnv_stride,
                 &xnv_atail, &xnv_ahead, &xnv_aphase, NVME_OPC_IDENTIFY,
                 NVME_NSID, NVME_CNS_NS, 0u, 0u, id_pa, 0u)) {
        xnv_note = "Identify namespace failed";
        return 0;
    }
    nsze = 0;
    for (i = 0; i < 8; i++)
        nsze |= (unsigned long)xnv_id[i] << (i * 8);
    flbas = xnv_id[26];
    lbads = xnv_id[128 + (unsigned)(flbas & 0xFu) * 4u + 2u];
    if (lbads != NVME_LBADS_512) {
        xnv_note = "namespace LBA format is not 512 bytes";
        return 0;
    }
    if (nsze == 0) {
        xnv_note = "namespace reports zero sectors";
        return 0;
    }
    if (!xnv_cmd(xnv_asq, NVME_DB_BASE, xnv_acq, NVME_DB_BASE + xnv_stride,
                 &xnv_atail, &xnv_ahead, &xnv_aphase, NVME_OPC_CREATE_IOCQ,
                 0u, ((NVME_QSIZE - 1) << 16) | 1u, 1u, 0u,
                 (unsigned long)xnv_cq, 0u)) {
        xnv_note = "Create IOCQ failed";
        kprintf("nvme: dbg dw3=0x%lx tmo=%d\n", xnv_last_dw3, xnv_last_tmo);
        return 0;
    }
    if (!xnv_cmd(xnv_asq, NVME_DB_BASE, xnv_acq, NVME_DB_BASE + xnv_stride,
                 &xnv_atail, &xnv_ahead, &xnv_aphase, NVME_OPC_CREATE_IOSQ,
                 0u, ((NVME_QSIZE - 1) << 16) | 1u, (1u << 16) | 1u, 0u,
                 (unsigned long)xnv_sq, 0u)) {
        xnv_note = "Create IOSQ failed";
        return 0;
    }
    xnv_stail = 0;
    xnv_shead = 0;
    xnv_sphase = 1;
    xnv_nsze = nsze;
    return 1;
}

unsigned long nvme_sectors(void) {
    return xnv_on ? xnv_nsze : 0u;
}

/** Docstring: One IO command on the only IO queue pair; xnv_lock is held. */
static int xnv_io(unsigned opc, unsigned lba, unsigned cdw12,
                  unsigned long long prp1, unsigned long long prp2) {
    return xnv_cmd(xnv_sq, NVME_DB_BASE + 2u * xnv_stride, xnv_cq,
                   NVME_DB_BASE + 3u * xnv_stride, &xnv_stail, &xnv_shead,
                   &xnv_sphase, opc, NVME_NSID, lba, 0u, cdw12, prp1, prp2);
}

/** Docstring: Move up to xnv_max_sectors between the disk and the staging
 * pages. PRP2 is the second page itself for two pages and the list of the
 * remaining pages beyond that, as the specification defines it. */
static int xnv_rw(unsigned opc, unsigned lba, unsigned count) {
    unsigned long bytes = (unsigned long)count * NVME_SECTOR;
    unsigned long long prp2 = 0u;
    if (bytes > 2u * NVME_PAGE)
        prp2 = (unsigned long)xnv_prp;
    else if (bytes > NVME_PAGE)
        prp2 = (unsigned long)(xnv_stage + NVME_PAGE);
    return xnv_io(opc, lba, count - 1u, (unsigned long)xnv_stage, prp2);
}

/** Docstring: True when the request names a buffer and lies on the disk. */
static int xnv_range_ok(unsigned lba, unsigned count, const void *buf) {
    return xnv_on && buf && count && lba < xnv_nsze && count <= xnv_nsze - lba;
}

int nvme_read_sectors(unsigned lba, unsigned count, void *buf) {
    unsigned char *out = (unsigned char *)buf;
    if (!xnv_range_ok(lba, count, buf)) return -1;
    while (count) {
        unsigned n = count > xnv_max_sectors ? xnv_max_sectors : count;
        irqflags_t flags;
        int ok;
        spin_lock_irqsave(&xnv_lock, &flags);
        ok = xnv_rw(NVME_OPC_READ, lba, n);
        if (ok) kmemcpy(out, xnv_stage, (unsigned long)n * NVME_SECTOR);
        spin_unlock_irqrestore(&xnv_lock, flags);
        if (!ok) return -1;
        out += (unsigned long)n * NVME_SECTOR;
        lba += n;
        count -= n;
    }
    return 0;
}

int nvme_write_sectors(unsigned lba, unsigned count, const void *buf) {
    const unsigned char *in = (const unsigned char *)buf;
    irqflags_t flags;
    int ok;
    if (!xnv_range_ok(lba, count, buf)) return -1;
    while (count) {
        unsigned n = count > xnv_max_sectors ? xnv_max_sectors : count;
        spin_lock_irqsave(&xnv_lock, &flags);
        kmemcpy(xnv_stage, in, (unsigned long)n * NVME_SECTOR);
        ok = xnv_rw(NVME_OPC_WRITE, lba, n);
        spin_unlock_irqrestore(&xnv_lock, flags);
        if (!ok) return -1;
        in += (unsigned long)n * NVME_SECTOR;
        lba += n;
        count -= n;
    }
    spin_lock_irqsave(&xnv_lock, &flags);
    ok = xnv_io(NVME_OPC_FLUSH, 0u, 0u, 0u, 0u);
    spin_unlock_irqrestore(&xnv_lock, flags);
    return ok ? 0 : -1;
}

/** Docstring: Registry read op. */
static int xnv_ops_read(device_t *dev, unsigned lba, unsigned count,
                        void *buf) {
    (void)dev;
    return nvme_read_sectors(lba, count, buf);
}

/** Docstring: Registry write op. */
static int xnv_ops_write(device_t *dev, unsigned lba, unsigned count,
                         const void *buf) {
    (void)dev;
    return nvme_write_sectors(lba, count, buf);
}

/** Docstring: Registry capacity op, clamped to the 32-bit registry field. */
static unsigned xnv_ops_total(device_t *dev) {
    (void)dev;
    return xnv_nsze > NVME_ALL_ONES ? NVME_ALL_ONES : (unsigned)xnv_nsze;
}

/** Docstring: Registry presence op. */
static int xnv_ops_present(device_t *dev) {
    (void)dev;
    return xnv_on;
}

/** Docstring: Block ops table published as nvme0. */
static const block_ops_t xnv_block_ops = {
    xnv_ops_read,
    xnv_ops_write,
    xnv_ops_total,
    xnv_ops_present,
};

/** Docstring: Registry entry for namespace 1. */
static device_t xnv_device = {
    "nvme0",
    DEV_TYPE_BLOCK,
    &xnv_block_ops,
    0,
    0,
};

void nvme_register_device(void) {
    device_register(&xnv_device);
}

int nvme_init(void) {
    pci_bdf_t bdf;
    unsigned orig_cmd;
    unsigned orig_bar;
    unsigned orig_hi;
    unsigned long long size;
    unsigned long long bar_base;
    unsigned long mapped;
    unsigned vs;
    if (xnv_on) return 1;
    xnv_note = "no NVMe controller in PCI class 01:08:02";
    if (!pci_find_class(&bdf, NVME_CLASS_BASE, NVME_CLASS_SUB, NVME_CLASS_PI,
                        xnv_outl, xnv_inl)) return 0;
    orig_cmd = pci_cfg_read(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND,
                            xnv_outl, xnv_inl);
    pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND,
                  orig_cmd & ~(PCI_COMMAND_MEMORY | PCI_COMMAND_BUS_MASTER),
                  xnv_outl);
    orig_bar = pci_cfg_read(bdf.bus, bdf.dev, bdf.func, PCI_REG_BAR0,
                            xnv_outl, xnv_inl);
    orig_hi = pci_cfg_read(bdf.bus, bdf.dev, bdf.func, PCI_REG_BAR0 + 4u,
                           xnv_outl, xnv_inl);
    if (pci_bar_is_io(bdf.bus, bdf.dev, bdf.func, 0, xnv_outl, xnv_inl)) {
        xnv_note = "BAR0 is an I/O range, not memory";
        pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND, orig_cmd,
                      xnv_outl);
        return 0;
    }
    size = pci_bar_size(bdf.bus, bdf.dev, bdf.func, 0, xnv_outl, xnv_inl);
    bar_base = pci_bar_base(bdf.bus, bdf.dev, bdf.func, 0, xnv_outl, xnv_inl);
    if (size == 0 || size > (unsigned long long)PCI_MMIO_SIZE ||
            bar_base == 0) {
        xnv_note = "BAR0 is not a memory BAR of a usable size";
        pci_bar_restore(bdf.bus, bdf.dev, bdf.func, 0, orig_bar, orig_hi,
                        xnv_outl);
        pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND, orig_cmd,
                      xnv_outl);
        return 0;
    }
    pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND,
                  orig_cmd | PCI_COMMAND_MEMORY | PCI_COMMAND_BUS_MASTER,
                  xnv_outl);
    if (xnv_mapped && bar_base == xnv_bar) {
        mapped = xnv_mapped;
    } else {
        mapped = kmm_map_device((unsigned long)bar_base,
                                (unsigned long)size);
        if (!mapped) {
            xnv_note = "uncached mapping of the BAR refused";
            pci_bar_restore(bdf.bus, bdf.dev, bdf.func, 0, orig_bar, orig_hi,
                            xnv_outl);
            pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND,
                          orig_cmd, xnv_outl);
            return 0;
        }
        xnv_mapped = mapped;
        xnv_bar = bar_base;
    }
    xnv_mmio = (volatile unsigned char *)mapped;
    vs = hal_mmio_read32((const volatile unsigned *)(xnv_mmio + NVME_REG_VS));
    if (vs == 0) {
        xnv_note = "VS reports 0.0, refusing unspecified hardware";
        xnv_mmio = 0;
        pci_bar_restore(bdf.bus, bdf.dev, bdf.func, 0, orig_bar, orig_hi,
                        xnv_outl);
        pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND, orig_cmd,
                      xnv_outl);
        return 0;
    }
    xnv_version = vs;
    if (!xnv_queues()) {
        xnv_mmio = 0;
        pci_bar_restore(bdf.bus, bdf.dev, bdf.func, 0, orig_bar, orig_hi,
                        xnv_outl);
        pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND, orig_cmd,
                      xnv_outl);
        return 0;
    }
    xnv_on = 1;
    xnv_note = "queues ok";
    return 1;
}
