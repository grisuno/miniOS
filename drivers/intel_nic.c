/** Docstring: intel_nic.c -- Intel Gigabit Ethernet, polled
 * (docs/spec/network.md, "Intel Gigabit").
 *
 * One driver for three register generations. The classic one (8254x) and the
 * PCI Express one (8257x and the controllers inside Intel chipsets) share
 * descriptors; the queued one (82576, I210, I211, I350) moved its queues and
 * uses another descriptor format, which lives in tx_fill and rx_done. */
#include "kernel.h"
#include "net.h"
#include "sched.h"
#include "drivers/pci.h"
#include "drivers/intel_nic.h"
#include "arch/hal_io.h"

#define VENDOR_INTEL        0x8086u
#define CLASS_NETWORK       0x02u
#define SUBCLASS_ETHERNET   0x00u
#define CARDS_MAX           8u

#define REG_CTRL            0x0000u
#define REG_STATUS          0x0008u
#define REG_LINE            0x0020u
#define REG_IMC             0x00D8u
#define REG_RCTL            0x0100u
#define REG_TCTL            0x0400u
#define REG_TIPG            0x0410u
#define REG_MULTICAST       0x5200u
#define REG_MULTICAST_WORDS 128u
#define REG_ADDRESS_LOW     0x5400u
#define REG_ADDRESS_HIGH    0x5404u

/** Docstring: Receive and transmit queue blocks, and registers inside one. */
#define RXQ_FIRST           0x2800u
#define TXQ_FIRST           0x3800u
#define RXQ_MOVED           0xC000u
#define TXQ_MOVED           0xE000u
#define Q_BASE_LOW          0x00u
#define Q_BASE_HIGH         0x04u
#define Q_LENGTH            0x08u
#define Q_FORMAT            0x0Cu
#define Q_HEAD              0x10u
#define Q_TAIL              0x18u
#define Q_CONTROL           0x28u

#define CTRL_AUTO_SPEED     (1u << 5)
#define CTRL_LINK_UP        (1u << 6)
#define CTRL_RESET          (1u << 26)
#define STATUS_LINK_UP      (1u << 1)
/** Docstring: One write to the line chip: its control register, asking it to
 * power up and agree a speed again. */
#define LINE_NEGOTIATE      (0x1200u | (1u << 21) | (1u << 26))
#define LINE_READY          (1u << 28)
#define ADDRESS_VALID       (1u << 31)
#define RCTL_ENABLE         (1u << 1)
#define RCTL_BROADCAST      (1u << 15)
#define RCTL_STRIP_CRC      (1u << 26)
#define TCTL_ENABLE         (1u << 1)
#define TCTL_PAD            (1u << 3)
#define TCTL_COLLISIONS     ((0x0Fu << 4) | (0x40u << 12))
#define TIPG_COPPER         0x00602008u
#define Q_CONTROL_ENABLE    (1u << 25)
#define TXQ_CONTROL_EXPRESS (1u << 22)
#define FORMAT_ONE_BUFFER   (1u << 25)
#define FORMAT_2K           2u

#define DESC_LEN            16u
#define TX_COUNT            16u
#define RX_COUNT            64u
#define BUF_LEN             2048u
#define RING_ALIGN          4096u
#define FRAME_MIN           60u
#define FRAME_MAX           1514u

/** Docstring: Descriptor bits: end of packet, append CRC, report, done. */
#define TX_EOP_FCS_REPORT   0x0Bu
#define TX_MOVED_DATA       ((3u << 20) | (1u << 29))
#define TX_MOVED_TOTAL      14u
#define DESC_DONE           1u
#define DESC_END            2u

#define ALL_ONES            0xFFFFFFFFu
#define RESET_WAIT_MS       200u
#define RESET_SETTLE_MS     20u
#define SEND_WAIT_MS        200u
#define SPINS_PER_YIELD     1024u

/** Docstring: Generations. A chipset controller is not reset: its firmware
 * configured the line and may be using it. */
enum { GEN_CLASSIC, GEN_EXPRESS, GEN_CHIPSET, GEN_QUEUED };

typedef struct {
    unsigned short device;
    unsigned char generation;
    const char *name;
} card_t;

static const card_t cards[] = {
    { 0x1004, GEN_CLASSIC, "82543GC" }, { 0x100C, GEN_CLASSIC, "82544GC" }, { 0x100E, GEN_CLASSIC, "82540EM" },
    { 0x100F, GEN_CLASSIC, "82545EM" }, { 0x1019, GEN_CLASSIC, "82547EI" }, { 0x1026, GEN_CLASSIC, "82545GM" },
    { 0x1076, GEN_CLASSIC, "82541GI" }, { 0x107C, GEN_CLASSIC, "82541PI" },
    { 0x105E, GEN_EXPRESS, "82571EB" }, { 0x107D, GEN_EXPRESS, "82572EI" }, { 0x108B, GEN_EXPRESS, "82573V" },
    { 0x109A, GEN_EXPRESS, "82573L" }, { 0x10D3, GEN_EXPRESS, "82574L" }, { 0x150C, GEN_EXPRESS, "82583V" },
    { 0x1049, GEN_CHIPSET, "82566MM" }, { 0x10BD, GEN_CHIPSET, "82566DM" }, { 0x10DE, GEN_CHIPSET, "82567LM" },
    { 0x10F5, GEN_CHIPSET, "82567LM" }, { 0x10EA, GEN_CHIPSET, "82577LM" }, { 0x10EB, GEN_CHIPSET, "82577LC" },
    { 0x10EF, GEN_CHIPSET, "82578DM" }, { 0x10F0, GEN_CHIPSET, "82578DC" }, { 0x1502, GEN_CHIPSET, "82579LM" },
    { 0x1503, GEN_CHIPSET, "82579V" }, { 0x153A, GEN_CHIPSET, "I217-LM" }, { 0x153B, GEN_CHIPSET, "I217-V" },
    { 0x155A, GEN_CHIPSET, "I218-LM" }, { 0x1559, GEN_CHIPSET, "I218-V" }, { 0x15A0, GEN_CHIPSET, "I218-LM" },
    { 0x15A1, GEN_CHIPSET, "I218-V" }, { 0x15A2, GEN_CHIPSET, "I218-LM" }, { 0x15A3, GEN_CHIPSET, "I218-V" },
    { 0x156F, GEN_CHIPSET, "I219-LM" }, { 0x1570, GEN_CHIPSET, "I219-V" }, { 0x15B7, GEN_CHIPSET, "I219-LM" },
    { 0x15B8, GEN_CHIPSET, "I219-V" }, { 0x15D7, GEN_CHIPSET, "I219-LM" }, { 0x15D8, GEN_CHIPSET, "I219-V" },
    { 0x15BB, GEN_CHIPSET, "I219-LM" }, { 0x15BC, GEN_CHIPSET, "I219-V" }, { 0x15BD, GEN_CHIPSET, "I219-LM" },
    { 0x15BE, GEN_CHIPSET, "I219-V" }, { 0x0D4E, GEN_CHIPSET, "I219-LM" }, { 0x0D4F, GEN_CHIPSET, "I219-V" },
    { 0x15FB, GEN_CHIPSET, "I219-LM" }, { 0x15FC, GEN_CHIPSET, "I219-V" }, { 0x1A1E, GEN_CHIPSET, "I219-LM" },
    { 0x1A1F, GEN_CHIPSET, "I219-V" },
    { 0x10C9, GEN_QUEUED, "82576" }, { 0x1521, GEN_QUEUED, "I350" }, { 0x1533, GEN_QUEUED, "I210" },
    { 0x1539, GEN_QUEUED, "I211" }, { 0x157B, GEN_QUEUED, "I210" }
};

static const card_t *card;
static volatile unsigned char *mmio;
static unsigned rxq, txq;
static unsigned char *rx_ring, *tx_ring, *rx_bufs, *tx_bufs;
static unsigned rx_next, tx_next;
static int rx_depth;
static unsigned int tx_frames, rx_frames;
static unsigned char address[NET_ETH_ALEN];


static unsigned rd(unsigned reg) {
    return hal_mmio_read32((const volatile unsigned *)(mmio + reg));
}
static void wr(unsigned reg, unsigned val) {
    hal_mmio_write32((volatile unsigned *)(mmio + reg), val);
}

/** Docstring: One descriptor as the four words the card shares with us. */
static volatile unsigned *desc(unsigned char *ring, unsigned i) {
    return (volatile unsigned *)(ring + i * DESC_LEN);
}

static void pause_ms(unsigned ms) {
    unsigned long end = net_time_ms() + ms;
    while (net_time_ms() < end) arch_cpu_relax();
}

/** Docstring: Hand buffer i back for receiving. */
static void rx_fill(unsigned i) {
    volatile unsigned *d = desc(rx_ring, i);
    unsigned long at = (unsigned long)(rx_bufs + i * BUF_LEN);
    d[0] = (unsigned)at;
    d[1] = (unsigned)(at >> 32);
    d[2] = 0;
    d[3] = 0;
}

/** Docstring: 1 when buffer i holds a frame; its length, 0 for a frame the
 * card marked damaged or spread over several buffers. */
static int rx_done(unsigned i, unsigned *len) {
    volatile unsigned *d = desc(rx_ring, i);
    unsigned status, errors;
    if (card->generation == GEN_QUEUED) {
        status = d[2];
        if (!(status & DESC_DONE)) return 0;
        errors = status >> 24;
        *len = d[3] & 0xFFFFu;
    } else {
        status = d[3];
        if (!(status & DESC_DONE)) return 0;
        errors = (status >> 8) & 0xFFu;
        *len = d[2] & 0xFFFFu;
    }
    if (errors || !(status & DESC_END) || *len > BUF_LEN) *len = 0;
    return 1;
}

static void tx_fill(unsigned i, unsigned len) {
    volatile unsigned *d = desc(tx_ring, i);
    unsigned long at = (unsigned long)(tx_bufs + i * BUF_LEN);
    d[0] = (unsigned)at;
    d[1] = (unsigned)(at >> 32);
    if (card->generation == GEN_QUEUED) {
        d[3] = len << TX_MOVED_TOTAL;
        d[2] = len | TX_MOVED_DATA | (TX_EOP_FCS_REPORT << 24);
    } else {
        d[3] = 0;
        d[2] = len | (TX_EOP_FCS_REPORT << 24);
    }
}

/** Docstring: Point one stopped queue at its ring. */
static void queue_setup(unsigned q, const unsigned char *ring, unsigned count) {
    unsigned long at = (unsigned long)ring;
    wr(q + Q_BASE_LOW, (unsigned)at);
    wr(q + Q_BASE_HIGH, (unsigned)(at >> 32));
    wr(q + Q_LENGTH, count * DESC_LEN);
    wr(q + Q_HEAD, 0);
    wr(q + Q_TAIL, 0);
}

/** Docstring: Start a queue of the queued generation. Returns 0 if it does not. */
static int queue_enable(unsigned q) {
    unsigned long end = net_time_ms() + RESET_WAIT_MS;
    wr(q + Q_CONTROL, rd(q + Q_CONTROL) | Q_CONTROL_ENABLE);
    while (!(rd(q + Q_CONTROL) & Q_CONTROL_ENABLE))
        if (net_time_ms() >= end) return 0;
    return 1;
}

/** Docstring: Silence the card and forget what the firmware set up. */
static int quiesce(void) {
    unsigned long end;
    wr(REG_IMC, ALL_ONES);
    wr(REG_RCTL, 0);
    wr(REG_TCTL, 0);
    (void)rd(REG_STATUS);
    pause_ms(RESET_SETTLE_MS);
    if (card->generation == GEN_CHIPSET) return 1;
    wr(REG_CTRL, rd(REG_CTRL) | CTRL_RESET);
    pause_ms(RESET_SETTLE_MS);
    end = net_time_ms() + RESET_WAIT_MS;
    while (rd(REG_CTRL) & CTRL_RESET)
        if (net_time_ms() >= end) return 0;
    wr(REG_IMC, ALL_ONES);
    return 1;
}

/** Docstring: Make the line chip agree a speed. One that does not answer is
 * left as it is: the cable state then tells. */
static void negotiate(void) {
    unsigned long end = net_time_ms() + RESET_WAIT_MS;
    if (card->generation == GEN_CHIPSET) return;
    wr(REG_LINE, LINE_NEGOTIATE);
    while (!(rd(REG_LINE) & LINE_READY) && net_time_ms() < end) arch_cpu_relax();
}

static int read_address(void) {
    unsigned low = rd(REG_ADDRESS_LOW), high = rd(REG_ADDRESS_HIGH), i;
    if (!(high & ADDRESS_VALID)) return 0;
    for (i = 0; i < 4; i++) address[i] = (unsigned char)(low >> (8 * i));
    address[4] = (unsigned char)high;
    address[5] = (unsigned char)(high >> 8);
    return !(address[0] & 1) && (low || (high & 0xFFFFu));
}

static int allocate(void) {
    if (rx_ring) return 1;
    rx_ring = kmalloc_aligned(RX_COUNT * DESC_LEN, RING_ALIGN);
    tx_ring = kmalloc_aligned(TX_COUNT * DESC_LEN, RING_ALIGN);
    rx_bufs = kmalloc_aligned(RX_COUNT * BUF_LEN, RING_ALIGN);
    tx_bufs = kmalloc_aligned(TX_COUNT * BUF_LEN, RING_ALIGN);
    return rx_ring && tx_ring && rx_bufs && tx_bufs;
}

/** Docstring: Bring a mapped card up. Returns why it could not, or 0. */
static const char *start(void) {
    unsigned i;
    int moved = card->generation == GEN_QUEUED;
    rxq = moved ? RXQ_MOVED : RXQ_FIRST;
    txq = moved ? TXQ_MOVED : TXQ_FIRST;
    if (rd(REG_STATUS) == ALL_ONES) return "does not answer";
    if (!quiesce()) return "does not finish its reset";
    if (!read_address()) return "has no address";
    if (!allocate()) return "gets no memory";
    kmemset(tx_ring, 0, TX_COUNT * DESC_LEN);
    for (i = 0; i < RX_COUNT; i++) rx_fill(i);
    for (i = 0; i < REG_MULTICAST_WORDS; i++) wr(REG_MULTICAST + i * 4u, 0);
    wr(REG_CTRL, rd(REG_CTRL) | CTRL_LINK_UP | CTRL_AUTO_SPEED);
    negotiate();
    queue_setup(rxq, rx_ring, RX_COUNT);
    queue_setup(txq, tx_ring, TX_COUNT);
    if (moved) {
        wr(rxq + Q_FORMAT, FORMAT_2K | FORMAT_ONE_BUFFER);
        if (!queue_enable(rxq) || !queue_enable(txq)) return "does not start its queues";
    } else {
        wr(REG_TIPG, TIPG_COPPER);
        if (card->generation != GEN_CLASSIC) wr(txq + Q_CONTROL, rd(txq + Q_CONTROL) | TXQ_CONTROL_EXPRESS);
    }
    wr(REG_TCTL, TCTL_ENABLE | TCTL_PAD | TCTL_COLLISIONS);
    wr(REG_RCTL, RCTL_ENABLE | RCTL_BROADCAST | RCTL_STRIP_CRC);
    __sync_synchronize();
    wr(rxq + Q_TAIL, RX_COUNT - 1);
    return 0;
}

static const card_t *known(unsigned id) {
    unsigned i;
    if ((id & 0xFFFFu) != VENDOR_INTEL) return 0;
    for (i = 0; i < sizeof(cards) / sizeof(cards[0]); i++)
        if (cards[i].device == id >> 16) return &cards[i];
    return 0;
}

/** Docstring: Map and start the card at b, leaving the bus as found when that
 * fails. */
static int attach(const pci_bdf_t *b, const card_t *found) {
    unsigned command = pci_cfg_read(b->bus, b->dev, b->func, PCI_REG_COMMAND, hal_outl, hal_inl) & 0xFFFFu;
    unsigned low = pci_cfg_read(b->bus, b->dev, b->func, PCI_REG_BAR0, hal_outl, hal_inl);
    unsigned high = pci_cfg_read(b->bus, b->dev, b->func, PCI_REG_BAR0 + 4u, hal_outl, hal_inl);
    unsigned long long size, base;
    const char *why = "has no registers in memory";
    unsigned long va = 0;
    pci_cfg_write(b->bus, b->dev, b->func, PCI_REG_COMMAND,
                  command & ~(PCI_COMMAND_MEMORY | PCI_COMMAND_BUS_MASTER), hal_outl);
    if (!pci_bar_is_io(b->bus, b->dev, b->func, 0, hal_outl, hal_inl)) {
        size = pci_bar_size(b->bus, b->dev, b->func, 0, hal_outl, hal_inl);
        base = pci_bar_base(b->bus, b->dev, b->func, 0, hal_outl, hal_inl);
        if (base && size > TXQ_MOVED && size <= (unsigned long long)PCI_MMIO_SIZE)
            va = kmm_map_device((unsigned long)base, (unsigned long)size);
    }
    if (va) {
        pci_cfg_write(b->bus, b->dev, b->func, PCI_REG_COMMAND,
                      command | PCI_COMMAND_MEMORY | PCI_COMMAND_BUS_MASTER, hal_outl);
        mmio = (volatile unsigned char *)va;
        card = found;
        why = start();
        if (!why) return 1;
        wr(REG_RCTL, 0);
        wr(REG_TCTL, 0);
    }
    kprintf("net: Intel %s %s\n", found->name, why);
    mmio = 0;
    card = 0;
    pci_bar_restore(b->bus, b->dev, b->func, 0, low, high, hal_outl);
    pci_cfg_write(b->bus, b->dev, b->func, PCI_REG_COMMAND, command & ~PCI_COMMAND_BUS_MASTER, hal_outl);
    return 0;
}

int intel_nic_init(void) {
    pci_bdf_t b;
    unsigned n;
    if (mmio) return 1;
    for (n = 0; n < CARDS_MAX; n++) {
        const card_t *found;
        if (!pci_find_class_nth(&b, n, CLASS_NETWORK, SUBCLASS_ETHERNET, PCI_CLASS_ANY, hal_outl, hal_inl)) return 0;
        found = known(pci_cfg_read(b.bus, b.dev, b.func, PCI_REG_VENDOR_ID, hal_outl, hal_inl));
        if (found && attach(&b, found)) return 1;
    }
    return 0;
}

int intel_nic_send(const unsigned char *frame, unsigned len) {
    unsigned i = tx_next, wire = len < FRAME_MIN ? FRAME_MIN : len, spins = 0;
    unsigned long end;
    if (!mmio || !frame || len > FRAME_MAX) return 0;
    kmemcpy(tx_bufs + i * BUF_LEN, frame, len);
    if (wire > len) kmemset(tx_bufs + i * BUF_LEN + len, 0, wire - len);
    tx_fill(i, wire);
    tx_next = (i + 1) % TX_COUNT;
    __sync_synchronize();
    wr(txq + Q_TAIL, tx_next);
    end = net_time_ms() + SEND_WAIT_MS;
    while (!(desc(tx_ring, i)[3] & DESC_DONE)) {
        if (net_time_ms() >= end) return 0;
        if (++spins % SPINS_PER_YIELD == 0) yield();
    }
    tx_frames++;
    return 1;
}

/** Docstring: Answering a frame can poll again from inside. Only the outermost
 * call gives buffers back, once nobody reads them. */
void intel_nic_poll(void) {
    unsigned first = rx_next, len, n;
    if (!mmio) return;
    rx_depth++;
    for (n = 0; n < RX_COUNT / 2 && rx_done(rx_next, &len); n++) {
        unsigned i = rx_next;
        __sync_synchronize();
        desc(rx_ring, i)[card->generation == GEN_QUEUED ? 2 : 3] = 0;
        rx_next = (i + 1) % RX_COUNT;
        if (len < NET_ETH_ALEN * 2 + 2) {
            net_rx_dropped++;
            continue;
        }
        rx_frames++;
        net_rx_handle_frame(rx_bufs + i * BUF_LEN, len);
    }
    if (--rx_depth || first == rx_next) return;
    for (; first != rx_next; first = (first + 1) % RX_COUNT) rx_fill(first);
    __sync_synchronize();
    wr(rxq + Q_TAIL, (rx_next + RX_COUNT - 1) % RX_COUNT);
}

void intel_nic_get_mac(unsigned char out[6]) { kmemcpy(out, address, NET_ETH_ALEN); }

void intel_nic_counters(unsigned int *tx, unsigned int *rx) {
    *tx = tx_frames;
    *rx = rx_frames;
}

int intel_nic_link_up(void) { return mmio && (rd(REG_STATUS) & STATUS_LINK_UP) != 0; }

void intel_nic_describe(void) {
    kprintf("intel    %s, cable %s\n", card->name, intel_nic_link_up() ? "connected" : "not connected");
}
