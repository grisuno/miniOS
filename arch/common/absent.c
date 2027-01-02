/** Docstring: Devices a device-tree machine does not have.
 *
 * The shared block layer, shell and settings ask for PC hardware by name.
 * Here every probe answers "not present", every transfer fails and every
 * counter reads zero, which is what the same code sees on a PC without the
 * part.
 */
#include "kernel.h"
#include "ide.h"
#include "net.h"
#include "pcm2.h"
#include "sb16.h"
#include "drivers/ahci.h"
#include "drivers/bochs_vbe.h"
#include "drivers/nvme.h"
#include "drivers/usbblk.h"
#include "drivers/usbhid.h"
#include "drivers/xhci.h"

static const char absent_note[] = "no PCI on this machine";

volatile int cvm_foreground_active;

void ide_init(void) {}
unsigned int ide_total_sectors(void) { return 0; }
int ide_read_sectors(unsigned int lba, unsigned int count, void *buf) {
    (void)lba; (void)count; (void)buf;
    return -1;
}
int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf) {
    (void)lba; (void)count; (void)buf;
    return -1;
}

int ahci_init(void) { return 0; }
int ahci_present(void) { return 0; }
int ahci_port(void) { return -1; }
unsigned ahci_version(void) { return 0; }
unsigned ahci_ports_implemented(void) { return 0; }
const char *ahci_note(void) { return absent_note; }
unsigned long ahci_sectors(void) { return 0; }
void ahci_register_device(void) {}
int ahci_read_sectors(unsigned lba, unsigned count, void *buf) {
    (void)lba; (void)count; (void)buf;
    return -1;
}
int ahci_write_sectors(unsigned lba, unsigned count, const void *buf) {
    (void)lba; (void)count; (void)buf;
    return -1;
}

int nvme_init(void) { return 0; }
int nvme_present(void) { return 0; }
unsigned nvme_version(void) { return 0; }
const char *nvme_note(void) { return absent_note; }
unsigned long nvme_sectors(void) { return 0; }
void nvme_register_device(void) {}
int nvme_read_sectors(unsigned lba, unsigned count, void *buf) {
    (void)lba; (void)count; (void)buf;
    return -1;
}
int nvme_write_sectors(unsigned lba, unsigned count, const void *buf) {
    (void)lba; (void)count; (void)buf;
    return -1;
}

int ubk_init(void) { return 0; }
int ubk_present(void) { return 0; }
unsigned long ubk_sectors(void) { return 0; }
void ubk_counters(ubk_counters_t *out) { kmemset(out, 0, sizeof(*out)); }

int usbhid_poll(void) { return 0; }
int usbhid_mouse_present(void) { return 0; }
int usbhid_keyboard_present(void) { return 0; }
void usbhid_counters(usbhid_counters_t *out) { kmemset(out, 0, sizeof(*out)); }

int xhc_poll(void) { return 0; }
int xhc_device_count(void) { return 0; }
const char *xhc_probe_note(void) { return absent_note; }
void xhc_counters(xhc_counters_t *out) { kmemset(out, 0, sizeof(*out)); }
int xhc_device_info(int index, xhc_dev_t *out) { (void)index; (void)out; return 0; }
int xhc_port_state(int port, xhc_port_t *out) { (void)port; (void)out; return 0; }
int xhc_info(unsigned *version, unsigned *slots, unsigned *ports, unsigned *ctx) {
    if (version) *version = 0;
    if (slots) *slots = 0;
    if (ports) *ports = 0;
    if (ctx) *ctx = 0;
    return 0;
}

int bochs_vbe_set(int w, int h, int *pitch) { (void)w; (void)h; (void)pitch; return -1; }

int pcm2_active(void) { return 0; }
void pcm2_counters(pcm2_counters_t *out) { kmemset(out, 0, sizeof(*out)); }
int sb16_present(void) { return 0; }
int sb16_mode_active(void) { return 0; }
int sb16_stream_count(void) { return 0; }
unsigned sb16_ring_free(void) { return 0; }
void sb16_counters(sb16_counters_t *out) { kmemset(out, 0, sizeof(*out)); }

static unsigned volume = 100;
void pcspk_init(void) {}
void pcspk_tone(unsigned freq) { (void)freq; }
void pcspk_off(void) {}
unsigned pcspk_get_volume(void) { return volume; }
void pcspk_set_volume(unsigned v) { volume = v; }
void pcspk_set_owner(int pid) { (void)pid; }
void pcspk_release(int pid) { (void)pid; }

int intel_nic_init(void) { return 0; }
int intel_nic_send(const unsigned char *frame, unsigned len) { (void)frame; (void)len; return 0; }
void intel_nic_poll(void) {}
void intel_nic_get_mac(unsigned char out[6]) { kmemset(out, 0, NET_ETH_ALEN); }
void intel_nic_counters(unsigned int *tx, unsigned int *rx) { *tx = *rx = 0; }
int intel_nic_link_up(void) { return 0; }
void intel_nic_describe(void) {}
void rtl_init(void) {}
int rtl_present(void) { return 0; }
int rtl_send(const unsigned char *frame, unsigned len) { (void)frame; (void)len; return -1; }
void rtl_poll(void) {}
void rtl_get_mac(unsigned char out[NET_ETH_ALEN]) { kmemset(out, 0, NET_ETH_ALEN); }
unsigned short rtl_iobase(void) { return 0; }
void rtl_counters(unsigned int *tx, unsigned int *rx) { *tx = *rx = 0; }
