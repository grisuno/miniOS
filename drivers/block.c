/* Block device layer for MiniFS.
 *
 * Maps 4096-byte logical blocks to 512-byte sectors behind the device
 * registry: a virtio-blk drive carrying the same image wins over IDE
 * PIO (polled virtio avoids one VM-exit per 32-bit data word), IDE
 * stays as the fallback, and a direct IDE call covers the window
 * before either device registers.
 *
 * A small direct-mapped write-through cache is layered on top of the
 * device reads.  IDE PIO is the slowest part of the guest (every 32-bit data read is
 * an emulated VM-exit under QEMU), and MiniFS's directory iteration re-reads
 * the same directory block for every entry (minifs_dir_read re-scans the whole
 * directory), so without a cache `lsfs` is O(entries x blocks) in disk reads.
 * Caching the recently-read blocks turns that into one read per directory
 * block plus one per touched inode.  Writes are write-through and invalidate
 * the matching cache line so a cached copy can never go stale. */

#include "kernel.h"
#include "ide.h"
#include "drivers/virtio_blk.h"
#include "drivers/nvme.h"
#include "drivers/ahci.h"
#include "drivers/usbblk.h"
#include "block.h"
#include "driver.h"
#include "minifs.h"

/** Docstring: Where the build puts the MiniFS partition of the image. */
#define BLOCK_FS_LBA 2048u

static unsigned int block_total_sectors;
static unsigned int block_lba_base;
/** Docstring: True once block_init preferred the virtio queue. Set
 * exactly once at boot: a foreign disk attached later must never
 * hijack MiniFS mid-run. */
static int block_use_virtio;
static int block_use_usb;
/** Docstring: True once block_init preferred the AHCI disk: the SATA port
 * of real hardware, chosen when no virtio or USB backend won and either no
 * legacy IDE disk answered or the IDE disk is the same size (the same
 * drive seen through a compatibility window). */
static int block_use_ahci;
/** Docstring: True once block_init preferred the NVMe drive: no other disk
 * answered, or it holds MiniFS and the disk that answered does not. */
static int block_use_nvme;

/* Direct-mapped cache: 16 x 4096 = 64 KB of recently-read blocks.
 * Every shared line mutates only under bc_lock, which is irqsave (a
 * plain spin is fatal in this preemptive kernel: a holder preempted
 * mid-copy by the 100 Hz timer with IF=1 is descheduled holding the
 * lock, and a second context spinning for it with IF=0 kills the
 * timer, so neither ever runs again -- the silent wedge a background
 * wlcomp drain plus one shell write hit as an intermittent machine
 * stop with a waiter spinning on fs_lock downstream). The lock is a
 * leaf (never held across file IO, never nested inside
 * sched_lock/mm_lock/fd_lock) and only ever covers tag checks and
 * 4 KB copies, never the IDE PIO: a miss reads into a private heap
 * buffer with preemption allowed and installs atomically, so two
 * processes filling colliding lines both get their own bytes instead
 * of each other's. Without this, any two processes doing MiniFS IO
 * at once (a background server draining its mailboxes while a
 * program image loads) deterministically read torn blocks: wrong ELF
 * bytes jump anywhere, wrong dirents resolve wrong files. Hit rate
 * is unchanged; a miss costs one extra 4 KB copy. */
static spinlock_t bc_lock = SPINLOCK_INIT;
#define BC_WAYS 16
#define BC_MASK (BC_WAYS - 1)
static unsigned int  bc_block[BC_WAYS];
static unsigned char bc_valid[BC_WAYS];
/** Docstring: Cache lines, heap-owned since the .bss diet: 16 x 4096. A
 * null pointer means the allocation failed and the cache stays disabled;
 * every read then goes straight to the device, slower but correct. */
static unsigned char *bc_data = 0;

#define BC_LINE(idx) (bc_data + (unsigned)(idx) * BLOCK_SIZE)

static unsigned int bc_index(unsigned int block_num) {
    return block_num & BC_MASK;
}

static void bc_invalidate_locked(unsigned int block_num) {
    unsigned int idx = bc_index(block_num);
    if (bc_valid[idx] && bc_block[idx] == block_num) bc_valid[idx] = 0;
}

static void bc_invalidate(unsigned int block_num) {
    irqflags_t flags;
    spin_lock_irqsave(&bc_lock, &flags);
    bc_invalidate_locked(block_num);
    spin_unlock_irqrestore(&bc_lock, flags);
}

static int block_backend_read(unsigned lba, unsigned count, void *buf);

/** Docstring: True when the image layout's MiniFS superblock is readable
 * through the given sector reader. */
static int block_has_minifs(int (*rd)(unsigned, unsigned, void *)) {
    unsigned char *sec = (unsigned char *)kmalloc(IDE_SECTOR_SIZE);
    unsigned magic = 0;
    if (!sec) return 0;
    if (rd(BLOCK_FS_LBA, 1, sec) == 0) kmemcpy(&magic, sec, sizeof(magic));
    kfree(sec);
    return magic == MINIFS_MAGIC;
}

void block_init(void) {
    unsigned int ide_total;
    unsigned long vblk_total;
    ide_init();
    ide_total = ide_total_sectors();
    block_total_sectors = ide_total;
    block_lba_base = 0;
    block_use_virtio = 0;
    if (vblk_init()) {
        vblk_register_device();
        vblk_total = vblk_sectors();
        if (ide_total == 0 || vblk_total == (unsigned long)ide_total) {
            block_use_virtio = 1;
            if (vblk_total <= 0xFFFFFFFFu)
                block_total_sectors = (unsigned int)vblk_total;
        }
    }
    if (!block_use_virtio && ubk_init()) {
        block_use_usb = 1;
        if (ubk_sectors() <= 0xFFFFFFFFu)
            block_total_sectors = (unsigned int)ubk_sectors();
    }
    if (!block_use_virtio && !block_use_usb && ahci_init()) {
        unsigned long asec = ahci_sectors();
        ahci_register_device();
        if (ide_total == 0 || asec == (unsigned long)ide_total) {
            block_use_ahci = 1;
            block_total_sectors = asec > 0xFFFFFFFFUL ?
                0xFFFFFFFFu : (unsigned int)asec;
        }
        kprintf("ahci: port %d sectors=%lu VS 0x%x\n", ahci_port(), asec,
                ahci_version());
    } else if (!block_use_virtio && !block_use_usb) {
        kprintf("ahci: %s\n", ahci_note());
    }
    if (nvme_init()) {
        kprintf("nvme: present VS 0x%x sectors=%lu\n", nvme_version(),
                nvme_sectors());
        nvme_register_device();
        if (block_total_sectors == 0 ||
            (!block_has_minifs(block_backend_read) && block_has_minifs(nvme_read_sectors))) {
            unsigned long nsec = nvme_sectors();
            block_use_virtio = block_use_usb = block_use_ahci = 0;
            block_use_nvme = 1;
            block_total_sectors = nsec > 0xFFFFFFFFUL ?
                0xFFFFFFFFu : (unsigned int)nsec;
        }
    } else
        kprintf("nvme: %s\n", nvme_note());
    kprintf("block: backend=%s\n", block_use_virtio ? "virtio" :
            block_use_usb ? "usb" : block_use_ahci ? "ahci" :
            block_use_nvme ? "nvme" : "ide");
    bc_data = (unsigned char *)kmalloc(BC_WAYS * BLOCK_SIZE);
    if (!bc_data) kprintf("block: no cache (out of memory)\n");
}

void block_set_base(unsigned int lba_base) {
    if (lba_base != block_lba_base) {
        unsigned int i;
        for (i = 0; i < BC_WAYS; i++) bc_valid[i] = 0;
        block_lba_base = lba_base;
    }
}

/* Strategy consumer: sector I/O goes through the registered block device's
 * ops table (dev->ops->read/write), never straight at the hardware. The
 * virtio queue wins when block_init preferred it (same image as IDE, or
 * IDE absent on virtio-only hardware); IDE stays as the fallback, and
 * the direct ide_* call covers the window between block_init's probe
 * and the registry publish, plus images whose IDE probe found no disk
 * (registry still publishes, present() says 0). */
static int block_backend_read(unsigned lba, unsigned count, void *buf) {
    device_t *d;
    if (block_use_virtio) {
        d = device_find("vblk0");
        if (d && d->block && d->block->read_sectors)
            return d->block->read_sectors(d, lba, count, buf);
    }
    if (block_use_usb) {
        d = device_find("usb");
        if (d && d->block && d->block->read_sectors)
            return d->block->read_sectors(d, lba, count, buf);
    }
    if (block_use_ahci) {
        d = device_find("ahci0");
        if (d && d->block && d->block->read_sectors)
            return d->block->read_sectors(d, lba, count, buf);
    }
    if (block_use_nvme) return nvme_read_sectors(lba, count, buf);
    d = device_find("ide0");
    if (d && d->block && d->block->read_sectors)
        return d->block->read_sectors(d, lba, count, buf);
    return ide_read_sectors(lba, count, buf);
}

static int block_backend_write(unsigned lba, unsigned count, const void *buf) {
    device_t *d;
    if (block_use_virtio) {
        d = device_find("vblk0");
        if (d && d->block && d->block->write_sectors)
            return d->block->write_sectors(d, lba, count, buf);
    }
    if (block_use_usb) {
        d = device_find("usb");
        if (d && d->block && d->block->write_sectors)
            return d->block->write_sectors(d, lba, count, buf);
    }
    if (block_use_ahci) {
        d = device_find("ahci0");
        if (d && d->block && d->block->write_sectors)
            return d->block->write_sectors(d, lba, count, buf);
    }
    if (block_use_nvme) return nvme_write_sectors(lba, count, buf);
    d = device_find("ide0");
    if (d && d->block && d->block->write_sectors)
        return d->block->write_sectors(d, lba, count, buf);
    return ide_write_sectors(lba, count, buf);
}

/** Docstring: One command at a time on the backend. An IDE command is a
 * sequence of port writes plus a data phase, a virtio or USB one owns the
 * only ring slot, and none of those drivers had a lock: a process preempted
 * mid-command and another one starting its own answered short reads, and a
 * 22 MB program image lost its tail. Interrupts stay off for one bounded
 * command (BLOCK_CMD_SECTORS), the discipline fs_lock already follows, so a
 * holder is never descheduled. The lock is a leaf. */
static spinlock_t block_cmd_lock = SPINLOCK_INIT;

/** Docstring: Largest single command: 32 KB, inside the 8-bit sector count
 * of the ATA register and short enough to keep the tick on time. */
#define BLOCK_CMD_SECTORS 64u

static int block_dev_read(unsigned lba, unsigned count, void *buf) {
    unsigned char *p = (unsigned char *)buf;
    while (count > 0) {
        unsigned n = count < BLOCK_CMD_SECTORS ? count : BLOCK_CMD_SECTORS;
        irqflags_t flags;
        int rc;
        spin_lock_irqsave(&block_cmd_lock, &flags);
        rc = block_backend_read(lba, n, p);
        spin_unlock_irqrestore(&block_cmd_lock, flags);
        if (rc < 0) return rc;
        lba += n;
        count -= n;
        p += (unsigned long)n * IDE_SECTOR_SIZE;
    }
    return 0;
}

static int block_dev_write(unsigned lba, unsigned count, const void *buf) {
    const unsigned char *p = (const unsigned char *)buf;
    while (count > 0) {
        unsigned n = count < BLOCK_CMD_SECTORS ? count : BLOCK_CMD_SECTORS;
        irqflags_t flags;
        int rc;
        spin_lock_irqsave(&block_cmd_lock, &flags);
        rc = block_backend_write(lba, n, p);
        spin_unlock_irqrestore(&block_cmd_lock, flags);
        if (rc < 0) return rc;
        lba += n;
        count -= n;
        p += (unsigned long)n * IDE_SECTOR_SIZE;
    }
    return 0;
}

int block_read(unsigned int block_num, void *buf) {
    unsigned int idx = bc_index(block_num);
    unsigned char *tmp = 0;
    unsigned int lba;
    unsigned char *dst = (unsigned char *)buf;
    irqflags_t flags;
    if (!buf) return -1;
    spin_lock_irqsave(&bc_lock, &flags);
    if (bc_data && bc_valid[idx] && bc_block[idx] == block_num) {
        unsigned char *src = BC_LINE(idx);
        kmemcpy(dst, src, BLOCK_SIZE);
        spin_unlock_irqrestore(&bc_lock, flags);
        return 0;
    }
    spin_unlock_irqrestore(&bc_lock, flags);
    tmp = (unsigned char *)kmalloc(BLOCK_SIZE);
    if (!tmp) return -1;
    lba = block_lba_base + block_num * SECTORS_PER_BLOCK;
    if (block_dev_read(lba, SECTORS_PER_BLOCK, tmp) < 0) {
        kfree(tmp);
        return -1;
    }
    spin_lock_irqsave(&bc_lock, &flags);
    if (bc_data && bc_valid[idx] && bc_block[idx] == block_num) {
        unsigned char *src = BC_LINE(idx);
        kmemcpy(dst, src, BLOCK_SIZE);
    } else if (bc_data) {
        unsigned char *line = BC_LINE(idx);
        kmemcpy(line, tmp, BLOCK_SIZE);
        bc_block[idx] = block_num;
        bc_valid[idx] = 1;
        kmemcpy(dst, tmp, BLOCK_SIZE);
    } else {
        kmemcpy(dst, tmp, BLOCK_SIZE);
    }
    spin_unlock_irqrestore(&bc_lock, flags);
    kfree(tmp);
    return 0;
}

int block_write(unsigned int block_num, const void *buf) {
    unsigned int lba = block_lba_base + block_num * SECTORS_PER_BLOCK;
    int r;
    bc_invalidate(block_num);
    r = block_dev_write(lba, SECTORS_PER_BLOCK, buf);
    bc_invalidate(block_num);
    return r;
}

int block_read_multi(unsigned int block_num, unsigned int count, void *buf) {
    unsigned int lba = block_lba_base + block_num * SECTORS_PER_BLOCK;
    return block_dev_read(lba, count * SECTORS_PER_BLOCK, buf);
}

int block_write_multi(unsigned int block_num, unsigned int count, const void *buf) {
    unsigned int i;
    unsigned int lba = block_lba_base + block_num * SECTORS_PER_BLOCK;
    int r;
    irqflags_t flags;
    spin_lock_irqsave(&bc_lock, &flags);
    for (i = 0; i < count; i++) bc_invalidate_locked(block_num + i);
    spin_unlock_irqrestore(&bc_lock, flags);
    r = block_dev_write(lba, count * SECTORS_PER_BLOCK, buf);
    spin_lock_irqsave(&bc_lock, &flags);
    for (i = 0; i < count; i++) bc_invalidate_locked(block_num + i);
    spin_unlock_irqrestore(&bc_lock, flags);
    return r;
}

void block_flush(void) { }

unsigned int block_total(void) {
    if (block_total_sectors == 0) return 0;
    return block_total_sectors / SECTORS_PER_BLOCK;
}

/** Docstring: Absolute sector read on the active backend, with no cache
 * and no base offset: partition tables and foreign filesystems address the
 * whole disk, not the MiniFS window. */
int block_read_sectors(unsigned lba, unsigned count, void *buf) {
    unsigned long end;
    if (!buf || count == 0) return -1;
    end = (unsigned long)lba + count;
    if (end > block_total_sectors) return -1;
    if (block_dev_read(lba, count, buf) < 0) return -1;
    return 0;
}

/** Docstring: Absolute-sector write on the active backend, for areas outside
 * the mounted filesystem (the swap partition). It bypasses the block cache,
 * so it must never aim at blocks MiniFS caches. 0 or -1. */
int block_write_sectors(unsigned lba, unsigned count, const void *buf) {
    if (!buf || count == 0) return -1;
    if ((unsigned long)lba + count > block_total_sectors) return -1;
    return block_dev_write(lba, count, buf);
}

/** Docstring: Size of the active backend in sectors, so scanners fence to
 * the USB stick when it is the backend and not to the IDE disk. */
unsigned long block_disk_sectors(void) {
    return (unsigned long)block_total_sectors;
}
