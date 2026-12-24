/* IDE/ATA driver for MiniOS.
 *
 * Polled I/O on the primary controller (0x1F0/0x3F6), no interrupts. When
 * the PCI function behind it is a bus master (PIIX, ICH, every chipset
 * since), data moves by DMA through one heap staging buffer; otherwise, or
 * after a DMA fault, by PIO. Callers serialize commands (drivers/block.c). */

#include "kernel.h"
#include "ide.h"
#include "driver.h"
#include "drivers/pci.h"
#include "arch/x86/hal_io.h"

/* Bus-master IDE (docs/spec/performance.md, "Bus-master IDE DMA"). */
#define IDE_PCI_CLASS        0x01u
#define IDE_PCI_SUBCLASS     0x01u
#define IDE_PCI_PI_MASTER    0x80u
#define IDE_PCI_PI_NATIVE    0x01u
#define IDE_PCI_BAR4         0x20u
#define IDE_BM_IO_MASK       0xFFF0u
#define IDE_BM_REG_CMD       0u
#define IDE_BM_REG_STATUS    2u
#define IDE_BM_REG_PRDT      4u
#define IDE_BM_CMD_START     0x01u
#define IDE_BM_CMD_TO_MEMORY 0x08u
#define IDE_BM_ST_ACTIVE     0x01u
#define IDE_BM_ST_ERROR      0x02u
#define IDE_BM_ST_INTR       0x04u
#define IDE_CMD_READ_DMA     0xC8u
#define IDE_CMD_WRITE_DMA    0xCAu
#define IDE_PRD_LAST         0x80000000u
#define IDE_ID_CAPS          49
#define IDE_ID_CAPS_DMA      0x0100u
#define IDE_ID_MWDMA         63
#define IDE_ID_UDMA          88
#define IDE_ID_MODE_SELECTED 0x7F00u

/** Docstring: Sectors one DMA command moves. The staging buffer is aligned
 * to its own size, so its single descriptor never crosses 64 KB. */
#define IDE_DMA_SECTORS      64u
#define IDE_DMA_BYTES        (IDE_DMA_SECTORS * IDE_SECTOR_SIZE)
#define IDE_PRDT_ALIGN       8UL
#define IDE_DMA_POLLS        4000000u

static unsigned short ide_bm;
static unsigned char *ide_stage;
static unsigned int *ide_prdt;
static int ide_drive_dma;

static int          ide_disk_present;
static unsigned int ide_disk_sectors;

static void ide_delay(void) {
    volatile unsigned i;
    /* A short CPU spin, NOT a port read.  The old loop read the IDE control
     * register 1000 times as a crude timer, which under KVM turns every one of
     * those reads into a VM-exit.  ide_select_drive calls this twice per
     * sector, so reading a 4 MB WAD ran into millions of exits and took
     * minutes.  A pause loop keeps the small settle delay without any I/O. */
    for (i = 0; i < 200; i++) __asm__ volatile("pause");
}

static unsigned char ide_read_status(void) {
    return inb(IDE_PRIMARY_BASE + IDE_REG_STATUS);
}

static int ide_wait_not_busy(unsigned int timeout) {
    unsigned int i;
    for (i = 0; i < timeout; i++) {
        if (!(ide_read_status() & IDE_STATUS_BSY)) return 0;
        /* One port read per pause batch: under KVM each inb is a VM-exit,
         * and QEMU answers status changes in microseconds, so polling
         * every spin burns thousands of exits per wait for no time gain. */
        for (volatile unsigned k = 0; k < 64; k++)
            __asm__ volatile("pause");
    }
    return -1;
}

static int ide_wait_drq(unsigned int timeout) {
    unsigned int i;
    for (i = 0; i < timeout; i++) {
        unsigned char status = ide_read_status();
        if (status & IDE_STATUS_ERR) return -1;
        if (status & IDE_STATUS_DF)  return -1;
        if (status & IDE_STATUS_DRQ) return 0;
        for (volatile unsigned k = 0; k < 64; k++)
            __asm__ volatile("pause");
    }
    return -1;
}

static void ide_select_drive(unsigned char drive) {
    outb(IDE_PRIMARY_BASE + IDE_REG_DRIVE,
         IDE_DRIVE_LBA | (drive ? IDE_DRIVE_SLAVE : IDE_DRIVE_MASTER));
    ide_delay();
}

static void ide_soft_reset(void) {
    outb(IDE_PRIMARY_CTRL, 0x04);
    ide_delay();
    outb(IDE_PRIMARY_CTRL, 0x00);
    ide_delay();
}

/** Docstring: Load the sector count and the low 24 address bits. */
static void ide_address(unsigned int lba, unsigned int count) {
    outb(IDE_PRIMARY_BASE + IDE_REG_SECCOUNT, (unsigned char)count);
    outb(IDE_PRIMARY_BASE + IDE_REG_LBA_LO, (unsigned char)(lba));
    outb(IDE_PRIMARY_BASE + IDE_REG_LBA_MID, (unsigned char)(lba >> 8));
    outb(IDE_PRIMARY_BASE + IDE_REG_LBA_HI, (unsigned char)(lba >> 16));
}

/** Docstring: IDENTIFY DEVICE on the primary master. A status of zero right
 * after the command is the ATA answer for an empty position. */
static int ide_identify(void) {
    unsigned short buf[256];
    unsigned int i;

    ide_select_drive(0);
    ide_address(0, 0);
    outb(IDE_PRIMARY_BASE + IDE_REG_STATUS, IDE_CMD_IDENTIFY);

    ide_delay();
    if (ide_read_status() == 0) return -1;
    if (ide_wait_drq(IDE_TIMEOUT) < 0) return -1;

    for (i = 0; i < 256; i++)
        buf[i] = inw(IDE_PRIMARY_BASE + IDE_REG_DATA);

    if (buf[0] == 0 || buf[0] == 0xFFFF) return -1;

    ide_disk_sectors = ((unsigned int)buf[61] << 16) | buf[60];
    if (ide_disk_sectors == 0 && (buf[83] & 0x0400))
        ide_disk_sectors = ((unsigned int)buf[103] << 16) | buf[102];

    /* DMA only in a mode the firmware already selected on the drive. */
    ide_drive_dma = (buf[IDE_ID_CAPS] & IDE_ID_CAPS_DMA) &&
                    ((buf[IDE_ID_MWDMA] | buf[IDE_ID_UDMA]) & IDE_ID_MODE_SELECTED);
    return 0;
}

/** Docstring: Find the bus master behind the legacy primary channel and
 * give it a staging buffer. Any missing piece leaves ide_bm 0: PIO. */
static void ide_dma_init(void) {
    pci_bdf_t bdf;
    unsigned id, bar, cmd;
    ide_bm = 0;
    if (!ide_drive_dma) return;
    if (!pci_find_class(&bdf, IDE_PCI_CLASS, IDE_PCI_SUBCLASS, PCI_CLASS_ANY,
                        hal_outl, hal_inl)) return;
    id = pci_cfg_read(bdf.bus, bdf.dev, bdf.func, PCI_REG_CLASS_REV, hal_outl, hal_inl);
    id = (id >> 8) & 0xFFu;
    if (!(id & IDE_PCI_PI_MASTER) || (id & IDE_PCI_PI_NATIVE)) return;
    bar = pci_cfg_read(bdf.bus, bdf.dev, bdf.func, IDE_PCI_BAR4, hal_outl, hal_inl);
    if (!(bar & PCI_BAR_IO) || (bar & IDE_BM_IO_MASK) == 0) return;
    if (!ide_stage) ide_stage = (unsigned char *)kmalloc_aligned(IDE_DMA_BYTES, IDE_DMA_BYTES);
    if (!ide_prdt) ide_prdt = (unsigned int *)kmalloc_aligned(IDE_PRDT_ALIGN, IDE_PRDT_ALIGN);
    if (!ide_stage || !ide_prdt) return;
    cmd = pci_cfg_read(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND, hal_outl, hal_inl);
    pci_cfg_write(bdf.bus, bdf.dev, bdf.func, PCI_REG_COMMAND,
                  (cmd & 0xFFFFu) | PCI_COMMAND_IO | PCI_COMMAND_BUS_MASTER, hal_outl);
    ide_bm = (unsigned short)(bar & IDE_BM_IO_MASK);
    kprintf("IDE: bus-master DMA at 0x%x\n", (unsigned)ide_bm);
}

/** Docstring: Status read back from a channel with no drive at all: the bus
 * floats high. Every current PC without legacy IDE answers this, and waiting
 * for BSY to drop there costs the whole reset timeout. */
#define IDE_STATUS_FLOATING 0xFFu

void ide_init(void) {
    ide_disk_present = 0;
    ide_disk_sectors = 0;

    if (ide_read_status() != IDE_STATUS_FLOATING) {
        ide_soft_reset();
        ide_wait_not_busy(IDE_TIMEOUT);
    }
    ide_select_drive(0);
    ide_delay();

    if (ide_read_status() != IDE_STATUS_FLOATING && ide_identify() == 0) {
        ide_disk_present = 1;
        kprintf("IDE: disk detected, %u sectors (%u MB)\n",
                ide_disk_sectors, ide_disk_sectors / 2048);
        ide_dma_init();
    } else {
        kprintf("IDE: no disk on primary master\n");
    }
    ide_register_device();
}

int ide_present(void) { return ide_disk_present; }
unsigned int ide_total_sectors(void) { return ide_disk_sectors; }

static int ide_ops_read(device_t *dev, unsigned lba, unsigned count, void *buf) {
    (void)dev;
    return ide_read_sectors(lba, count, buf);
}

static int ide_ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf) {
    (void)dev;
    return ide_write_sectors(lba, count, buf);
}

static unsigned ide_ops_total(device_t *dev) {
    (void)dev;
    return ide_total_sectors();
}

static int ide_ops_present(device_t *dev) {
    (void)dev;
    return ide_present();
}

static const block_ops_t ide_block_ops = {
    ide_ops_read,
    ide_ops_write,
    ide_ops_total,
    ide_ops_present,
};

static device_t ide_device = {
    "ide0",
    DEV_TYPE_BLOCK,
    &ide_block_ops,
    0,
    0,
};

void ide_register_device(void) {
    device_register(&ide_device);
}

/** Docstring: Program the task file for one LBA28 command. */
static int ide_issue(unsigned int lba, unsigned int count, unsigned char command) {
    if (ide_wait_not_busy(IDE_TIMEOUT) < 0) return -1;
    ide_select_drive(0);
    ide_address(lba, count);
    outb(IDE_PRIMARY_BASE + IDE_REG_DRIVE,
         IDE_DRIVE_LBA | IDE_DRIVE_MASTER | (unsigned char)((lba >> 24) & 0x0F));
    outb(IDE_PRIMARY_BASE + IDE_REG_STATUS, command);
    return 0;
}

/** Docstring: Move up to IDE_DMA_SECTORS between the drive and ide_stage.
 * On any fault the engine is stopped, the channel reset and DMA retired for
 * good, so the caller's PIO retry starts from a clean channel. */
static int ide_dma_exec(unsigned int lba, unsigned int count, int to_disk) {
    unsigned char dir = to_disk ? 0u : IDE_BM_CMD_TO_MEMORY;
    unsigned char st = 0;
    unsigned int i;
    int ok = 0;
    ide_prdt[0] = (unsigned int)(unsigned long)ide_stage;
    ide_prdt[1] = IDE_PRD_LAST | ((count * IDE_SECTOR_SIZE) & 0xFFFFu);
    outb(ide_bm + IDE_BM_REG_CMD, dir);
    hal_outl((unsigned short)(ide_bm + IDE_BM_REG_PRDT), (unsigned int)(unsigned long)ide_prdt);
    outb(ide_bm + IDE_BM_REG_STATUS, IDE_BM_ST_ERROR | IDE_BM_ST_INTR);
    if (ide_issue(lba, count, to_disk ? IDE_CMD_WRITE_DMA : IDE_CMD_READ_DMA) == 0) {
        outb(ide_bm + IDE_BM_REG_CMD, dir | IDE_BM_CMD_START);
        for (i = 0; i < IDE_DMA_POLLS; i++) {
            st = inb(ide_bm + IDE_BM_REG_STATUS);
            if (st & (IDE_BM_ST_ERROR | IDE_BM_ST_INTR)) break;
            __asm__ volatile("pause");
        }
        outb(ide_bm + IDE_BM_REG_CMD, dir);
        ok = (st & IDE_BM_ST_INTR) && !(st & IDE_BM_ST_ERROR) &&
             ide_wait_not_busy(IDE_TIMEOUT) == 0 &&
             !(ide_read_status() & (IDE_STATUS_ERR | IDE_STATUS_DF));
        outb(ide_bm + IDE_BM_REG_STATUS, IDE_BM_ST_ERROR | IDE_BM_ST_INTR);
    }
    if (ok) return 0;
    kprintf("IDE: DMA fault at sector %u, falling back to PIO\n", lba);
    ide_bm = 0;
    ide_soft_reset();
    ide_wait_not_busy(IDE_TIMEOUT);
    return -1;
}

/** Docstring: 1 when a range lies on the disk; no 32-bit wrap. */
static int ide_range_ok(unsigned int lba, unsigned int count) {
    return ide_disk_present && lba < ide_disk_sectors && count <= ide_disk_sectors - lba;
}

int ide_read_sectors(unsigned int lba, unsigned int count, void *buf) {
    unsigned char *p = (unsigned char *)buf;
    unsigned int i;

    if (!ide_range_ok(lba, count)) return -1;
    while (ide_bm && count > 0) {
        unsigned int n = count < IDE_DMA_SECTORS ? count : IDE_DMA_SECTORS;
        if (ide_dma_exec(lba, n, 0) < 0) break;
        kmemcpy(p, ide_stage, (unsigned long)n * IDE_SECTOR_SIZE);
        p += (unsigned long)n * IDE_SECTOR_SIZE;
        lba += n;
        count -= n;
    }
    if (count == 0) return 0;

    /* Issue ONE multi-sector read command (SECCOUNT = count) instead of one
     * command per sector, then pull the data with a DRQ wait before each
     * sector's worth of words.  Under QEMU every port access is a VM-exit, so
     * collapsing count command setups into one measurably speeds bulk loads. */
    if (ide_issue(lba, count, IDE_CMD_READ) < 0) return -1;

    for (i = 0; i < count; i++) {
        if (ide_wait_drq(IDE_TIMEOUT) < 0) return -1;
        /* One rep-insw per sector: a single VM-exit under KVM instead of
         * 256 single-word exits. */
        insw(IDE_PRIMARY_BASE + IDE_REG_DATA, (unsigned short *)p,
             IDE_SECTOR_SIZE / 2);
        p += IDE_SECTOR_SIZE;
    }
    return 0;
}

/** Docstring: Settle the last write and flush the drive's cache. */
static int ide_flush(void) {
    if (ide_wait_not_busy(IDE_TIMEOUT) < 0) return -1;
    outb(IDE_PRIMARY_BASE + IDE_REG_STATUS, IDE_CMD_FLUSH);
    return ide_wait_not_busy(IDE_TIMEOUT);
}

int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf) {
    const unsigned char *p = (const unsigned char *)buf;
    unsigned int i;

    if (!ide_range_ok(lba, count)) return -1;
    while (ide_bm && count > 0) {
        unsigned int n = count < IDE_DMA_SECTORS ? count : IDE_DMA_SECTORS;
        kmemcpy(ide_stage, p, (unsigned long)n * IDE_SECTOR_SIZE);
        if (ide_dma_exec(lba, n, 1) < 0) break;
        p += (unsigned long)n * IDE_SECTOR_SIZE;
        lba += n;
        count -= n;
    }
    if (count == 0) return ide_flush();

    if (ide_issue(lba, count, IDE_CMD_WRITE) < 0) return -1;

    for (i = 0; i < count; i++) {
        if (ide_wait_drq(IDE_TIMEOUT) < 0) return -1;
        /* One rep-outsw per sector, same VM-exit reasoning as the read. */
        outsw(IDE_PRIMARY_BASE + IDE_REG_DATA, (const unsigned short *)p,
              IDE_SECTOR_SIZE / 2);
        p += IDE_SECTOR_SIZE;
    }
    return ide_flush();
}

int ide_read_sector(unsigned int lba, void *buf) {
    return ide_read_sectors(lba, 1, buf);
}

int ide_write_sector(unsigned int lba, const void *buf) {
    return ide_write_sectors(lba, 1, buf);
}
