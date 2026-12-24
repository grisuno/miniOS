/** Docstring: virtio-net over memory-mapped registers: the vnet_* verbs of
 * drivers/virtio_net.h for a device-tree machine. Polled, one receive and one
 * transmit ring, frames copied through fixed buffers. */
#include "kernel.h"
#include "net.h"
#include "fdt.h"
#include "drivers/virtio_mmio.h"
#include "drivers/virtio_net.h"
#include "arch/arm64/arm64.h"

#define NET_F_MAC (1u << 5)
#define NET_F_STATUS (1u << 16)
#define NET_LINK_UP 1u
#define NET_RX_BUFS 32u
#define NET_TX_BUFS 4u
#define NET_BUF_BYTES 2048u
#define NET_FRAME_MIN 60u
#define NET_FRAME_MAX 1514u
#define NET_TX_TMO_MS 100UL
#define NET_QUEUE_RX 0u
#define NET_QUEUE_TX 1u
#define VERSION_LEGACY 1u
/** Docstring: Packet header: the buffer count field exists since version 1. */
#define NET_HDR_LEGACY 10u
#define NET_HDR_MODERN 12u

static vmmio_t rx, tx;
static unsigned char *rx_mem, *tx_mem;
static unsigned hdr_len;
static unsigned char mac[NET_ETH_ALEN];
static int net_on;
static unsigned tx_next, tx_busy, tx_count, rx_count;

int vnet_init(void) {
    unsigned long base, size;
    unsigned n, i, lo, hi;
    if (net_on) return 1;
    for (n = 0; fdt_find_compatible(arm64_fdt, "virtio,mmio", n, 0, &base, &size); n++)
        if (vmmio_open(&rx, base, VIRTIO_ID_NET, NET_F_MAC | NET_F_STATUS, NET_RX_BUFS)) break;
    if (!rx.num) return 0;
    tx = rx;
    if (!vmmio_queue(&tx, NET_QUEUE_TX, NET_TX_BUFS)) return 0;
    rx_mem = (unsigned char *)kmalloc((unsigned long)rx.num * NET_BUF_BYTES);
    tx_mem = (unsigned char *)kmalloc((unsigned long)tx.num * NET_BUF_BYTES);
    if (!rx_mem || !tx_mem) return 0;
    hdr_len = rx.version == VERSION_LEGACY ? NET_HDR_LEGACY : NET_HDR_MODERN;
    lo = vmmio_config32(&rx, 0);
    hi = vmmio_config32(&rx, 4);
    for (i = 0; i < NET_ETH_ALEN; i++)
        mac[i] = (unsigned char)(i < 4 ? lo >> (i * 8u) : hi >> ((i - 4u) * 8u));
    vmmio_start(&rx);
    for (i = 0; i < rx.num; i++) {
        rx.desc[i].addr = (unsigned long)(rx_mem + i * NET_BUF_BYTES);
        rx.desc[i].len = NET_BUF_BYTES;
        rx.desc[i].flags = VMMIO_DESC_WRITE;
        vmmio_submit(&rx, (unsigned short)i);
    }
    net_on = 1;
    return 1;
}

int vnet_present(void) {
    return net_on;
}

/** Docstring: Collect finished transmissions so their buffers are free. */
static void tx_reap(void) {
    unsigned head, len;
    while (tx_busy && vmmio_take(&tx, &head, &len)) tx_busy--;
}

int vnet_send(const unsigned char *frame, unsigned len) {
    unsigned long deadline = ktime_ms() + NET_TX_TMO_MS;
    irqflags_t flags;
    unsigned char *b;
    unsigned wire = len < NET_FRAME_MIN ? NET_FRAME_MIN : len;
    if (!net_on || !frame || len > NET_FRAME_MAX) return 0;
    flags = spin_save_irq();
    tx_reap();
    while (tx_busy == tx.num) {
        if ((long)(ktime_ms() - deadline) >= 0) {
            spin_restore_irq(flags);
            return 0;
        }
        tx_reap();
    }
    b = tx_mem + tx_next * NET_BUF_BYTES;
    kmemset(b, 0, hdr_len + wire);
    kmemcpy(b + hdr_len, frame, len);
    tx.desc[tx_next].addr = (unsigned long)b;
    tx.desc[tx_next].len = hdr_len + wire;
    tx.desc[tx_next].flags = 0;
    vmmio_submit(&tx, (unsigned short)tx_next);
    tx_next = (tx_next + 1u) % tx.num;
    tx_busy++;
    tx_count++;
    spin_restore_irq(flags);
    return 1;
}

void vnet_poll(void) {
    unsigned head, len, budget = NET_RX_BUFS;
    if (!net_on) return;
    while (budget-- && vmmio_take(&rx, &head, &len)) {
        if (len > hdr_len && len <= NET_BUF_BYTES) {
            rx_count++;
            net_rx_handle_frame(rx_mem + head * NET_BUF_BYTES + hdr_len, len - hdr_len);
        }
        vmmio_submit(&rx, (unsigned short)head);
    }
}

void vnet_get_mac(unsigned char out[6]) {
    kmemcpy(out, mac, NET_ETH_ALEN);
}

unsigned short vnet_iobase(void) {
    return 0;
}

void vnet_counters(unsigned int *t, unsigned int *r) {
    if (t) *t = tx_count;
    if (r) *r = rx_count;
}

int vnet_link_up(void) {
    if (!net_on) return 0;
    if (!(rx.features & NET_F_STATUS)) return 1;
    return ((vmmio_config32(&rx, 4) >> 16) & NET_LINK_UP) != 0;
}

unsigned long net_time_ms(void) {
    return ktime_ms();
}
