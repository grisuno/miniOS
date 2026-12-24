/** Docstring: Polled virtio-mmio transport; see drivers/virtio_mmio.h. */
#include "kernel.h"
#include "drivers/virtio_mmio.h"
#include "arch/hal_io.h"

#define VM_MAGIC 0x000
#define VM_VERSION 0x004
#define VM_DEVICE_ID 0x008
#define VM_DEV_FEATURES 0x010
#define VM_DEV_FEATURES_SEL 0x014
#define VM_DRV_FEATURES 0x020
#define VM_DRV_FEATURES_SEL 0x024
#define VM_GUEST_PAGE_SIZE 0x028
#define VM_QUEUE_SEL 0x030
#define VM_QUEUE_NUM_MAX 0x034
#define VM_QUEUE_NUM 0x038
#define VM_QUEUE_ALIGN 0x03c
#define VM_QUEUE_PFN 0x040
#define VM_QUEUE_READY 0x044
#define VM_QUEUE_NOTIFY 0x050
#define VM_STATUS 0x070
#define VM_QUEUE_DESC 0x080
#define VM_QUEUE_AVAIL 0x090
#define VM_QUEUE_USED 0x0a0
#define VM_CONFIG 0x100

#define VM_MAGIC_VALUE 0x74726976u
#define VM_LEGACY 1u
#define VM_MODERN 2u
#define ST_ACK 1u
#define ST_DRIVER 2u
#define ST_DRIVER_OK 4u
#define ST_FEATURES_OK 8u
#define ST_FAILED 128u
/** Docstring: VIRTIO_F_VERSION_1, bit 32: bit 0 of the high feature word. */
#define VM_F_VERSION_1_HI 1u
#define VM_PAGE 4096u
/** Docstring: Descriptors and available ring on the first page, used ring on
 * the second: the legacy layout for up to VMMIO_QUEUE_MAX entries. */
#define VM_RING_PAGES 2u

static unsigned vm_rd(const vmmio_t *v, unsigned off) {
    return hal_mmio_read32((const volatile unsigned *)(v->base + off));
}

static void vm_wr(const vmmio_t *v, unsigned off, unsigned val) {
    hal_mmio_write32((volatile unsigned *)(v->base + off), val);
}

static void vm_wr_addr(const vmmio_t *v, unsigned off, unsigned long addr) {
    vm_wr(v, off, (unsigned)addr);
    vm_wr(v, off + 4u, (unsigned)(addr >> 32));
}

unsigned vmmio_config32(const vmmio_t *v, unsigned off) {
    return vm_rd(v, VM_CONFIG + off);
}

/** Docstring: Give up on a device and tell it so. */
static int vm_fail(const vmmio_t *v) {
    vm_wr(v, VM_STATUS, ST_FAILED);
    return 0;
}

int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num) {
    kmemset(v, 0, sizeof(*v));
    v->base = (volatile unsigned char *)base;
    if (vm_rd(v, VM_MAGIC) != VM_MAGIC_VALUE || vm_rd(v, VM_DEVICE_ID) != device_id) return 0;
    v->version = vm_rd(v, VM_VERSION);
    if (v->version != VM_LEGACY && v->version != VM_MODERN) return 0;
    vm_wr(v, VM_STATUS, 0);
    vm_wr(v, VM_STATUS, ST_ACK);
    vm_wr(v, VM_STATUS, ST_ACK | ST_DRIVER);
    vm_wr(v, VM_DEV_FEATURES_SEL, 0);
    v->features = vm_rd(v, VM_DEV_FEATURES) & want;
    vm_wr(v, VM_DRV_FEATURES_SEL, 0);
    vm_wr(v, VM_DRV_FEATURES, v->features);
    if (v->version == VM_MODERN) {
        vm_wr(v, VM_DRV_FEATURES_SEL, 1);
        vm_wr(v, VM_DRV_FEATURES, VM_F_VERSION_1_HI);
        vm_wr(v, VM_STATUS, ST_ACK | ST_DRIVER | ST_FEATURES_OK);
        if (!(vm_rd(v, VM_STATUS) & ST_FEATURES_OK)) return vm_fail(v);
    } else {
        vm_wr(v, VM_GUEST_PAGE_SIZE, VM_PAGE);
    }
    if (!vmmio_queue(v, 0, num)) return vm_fail(v);
    return 1;
}

int vmmio_queue(vmmio_t *v, unsigned index, unsigned num) {
    unsigned char *ring;
    unsigned max;
    vm_wr(v, VM_QUEUE_SEL, index);
    max = vm_rd(v, VM_QUEUE_NUM_MAX);
    if (num > VMMIO_QUEUE_MAX) num = VMMIO_QUEUE_MAX;
    if (num > max) num = max;
    if (num == 0) return 0;
    ring = (unsigned char *)kmalloc_aligned(VM_RING_PAGES * VM_PAGE, VM_PAGE);
    if (!ring) return 0;
    kmemset(ring, 0, VM_RING_PAGES * VM_PAGE);
    v->index = index;
    v->num = num;
    v->last_used = 0;
    v->desc = (volatile vmmio_desc_t *)ring;
    v->avail = (volatile unsigned short *)(ring + num * sizeof(vmmio_desc_t));
    v->used = (volatile unsigned short *)(ring + VM_PAGE);
    vm_wr(v, VM_QUEUE_NUM, num);
    if (v->version == VM_MODERN) {
        vm_wr_addr(v, VM_QUEUE_DESC, (unsigned long)v->desc);
        vm_wr_addr(v, VM_QUEUE_AVAIL, (unsigned long)v->avail);
        vm_wr_addr(v, VM_QUEUE_USED, (unsigned long)v->used);
        vm_wr(v, VM_QUEUE_READY, 1);
    } else {
        vm_wr(v, VM_QUEUE_ALIGN, VM_PAGE);
        vm_wr(v, VM_QUEUE_PFN, (unsigned)((unsigned long)ring / VM_PAGE));
    }
    return 1;
}

void vmmio_start(const vmmio_t *v) {
    vm_wr(v, VM_STATUS, vm_rd(v, VM_STATUS) | ST_DRIVER_OK);
}

void vmmio_submit(vmmio_t *v, unsigned short head) {
    unsigned short idx = v->avail[1];
    v->avail[2u + idx % v->num] = head;
    hal_mmio_wmb();
    v->avail[1] = (unsigned short)(idx + 1u);
    hal_mmio_mb();
    vm_wr(v, VM_QUEUE_NOTIFY, v->index);
}

int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len) {
    volatile vmmio_used_t *ring = (volatile vmmio_used_t *)(v->used + 2);
    if (v->used[1] == v->last_used) return 0;
    hal_mmio_rmb();
    *head = ring[v->last_used % v->num].id;
    *len = ring[v->last_used % v->num].len;
    v->last_used++;
    return *head < v->num;
}
