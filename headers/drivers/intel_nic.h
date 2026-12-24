/** Docstring: drivers/intel_nic.h -- Intel Gigabit Ethernet boundary
 * (docs/spec/network.md, "Intel Gigabit").
 *
 * Polled driver behind the same verbs as the other cards (net/net.c): probe
 * once, send raw frames, drain received ones into net_rx_handle_frame. */
#ifndef DRIVERS_INTEL_NIC_H
#define DRIVERS_INTEL_NIC_H

/** Docstring: Find a supported card and bring one queue each way up. Returns 1
 * when ready, 0 without one or when it did not answer; idempotent. */
int intel_nic_init(void);
/** Docstring: Send one frame, padded to the Ethernet minimum. Returns 1, or 0
 * for no card, a frame too long, or a card that stopped sending. */
int intel_nic_send(const unsigned char *frame, unsigned len);
void intel_nic_poll(void);
void intel_nic_get_mac(unsigned char out[6]);
void intel_nic_counters(unsigned int *tx_frames, unsigned int *rx_frames);
/** Docstring: 1 while a cable with something at the other end is connected. */
int intel_nic_link_up(void);
/** Docstring: Print the card's line of `net`. */
void intel_nic_describe(void);

#endif
