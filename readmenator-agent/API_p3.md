# API (page 3 of 25)
Previous: [API_p2.md](API_p2.md)

## drivers/usbblk.c
Depends on: `headers/driver.h`, `headers/drivers/usbblk.h`, `headers/drivers/xhci.h`
Imported by: `tests/test_usbblk.c`
- `ubk_counters` (function) `drivers/usbblk.c:72` `void ubk_counters(ubk_counters_t *out)`
- `ubk_cdb10` (function) `drivers/usbblk.c:80` `static void ubk_cdb10(unsigned char *cdb, unsigned char opcode,
                      unsigned lo...` -- Docstring: Ten-byte SCSI CDB at the CBW command block: opcode, LBA big-endian, transfer length big-endian.
- `ubk_build_cbw` (function) `drivers/usbblk.c:92` `void ubk_build_cbw(unsigned char *out, unsigned tag, unsigned long lba,
                   unsign...`
- `ubk_check_csw` (function) `drivers/usbblk.c:121` `int ubk_check_csw(const unsigned char *csw, unsigned tag, unsigned expect_len)`
- `ubk_command_raw` (function) `drivers/usbblk.c:187` `static int ubk_command_raw(unsigned char *cdb, unsigned cdb_len,
                           unsig...` -- Docstring: Issue one command with an optional data stage and check the status wrapper. cdb carries cdb_len bytes (6...
- `ubk_sense` (function) `drivers/usbblk.c:262` `static void ubk_sense(void)` -- Docstring: REQUEST SENSE after a failure, so a unit attention clears instead of failing every later command, and the...
- `ubk_command` (function) `drivers/usbblk.c:279` `static int ubk_command(unsigned char *cdb, unsigned cdb_len,
                       unsigned char...` -- Docstring: One command with a single recovery: on a transport failure the pipe is reset and cleared and the command...
- `ubk_unit_ready` (function) `drivers/usbblk.c:294` `static int ubk_unit_ready(void)` -- Docstring: Wait for the medium with TEST UNIT READY.
- `ubk_read_capacity` (function) `drivers/usbblk.c:311` `static int ubk_read_capacity(unsigned long *sectors)` -- Docstring: Read the sector count with READ CAPACITY(10).
- `ubk_present` (function) `drivers/usbblk.c:336` `int ubk_present(void)`
- `ubk_sectors` (function) `drivers/usbblk.c:340` `unsigned long ubk_sectors(void)`
- `ubk_xfer` (function) `drivers/usbblk.c:347` `static int ubk_xfer(unsigned long lba, unsigned count, void *buf, int read)` -- Docstring: Move whole sectors.
- `ubk_read_sectors` (function) `drivers/usbblk.c:365` `int ubk_read_sectors(unsigned long lba, unsigned count, void *buf)`
- `ubk_write_sectors` (function) `drivers/usbblk.c:370` `int ubk_write_sectors(unsigned long lba, unsigned count, const void *buf)`
- `ubk_claim_eps` (function) `drivers/usbblk.c:377` `static int ubk_claim_eps(int device, const xhc_iface_t *iface)` -- Docstring: Take a bulk OUT and a bulk IN endpoint from a claimed interface * and program them.
- `ubk_blk_read` (function) `drivers/usbblk.c:421` `static int ubk_blk_read(device_t *dev, unsigned lba, unsigned count,
                        void...` -- Docstring: Block-ops adapters so the disk registers with the existing block layer instead of growing a parallel one.
- `ubk_blk_write` (function) `drivers/usbblk.c:427` `static int ubk_blk_write(device_t *dev, unsigned lba, unsigned count,
                         co...`
- `ubk_blk_sectors` (function) `drivers/usbblk.c:433` `static unsigned ubk_blk_sectors(device_t *dev)`
- `ubk_blk_present` (function) `drivers/usbblk.c:438` `static int ubk_blk_present(device_t *dev)`
- `ubk_init` (function) `drivers/usbblk.c:457` `int ubk_init(void)`

## drivers/usbhid.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/kbd.h`, `headers/drivers/modifiers.h`, `headers/drivers/usbhid.h`, `headers/drivers/xhci.h`, `headers/settings.h`, `headers/vga_fb.h`
Imported by: `tests/test_usbhid.c`
- `usbhid_set1_from_usage` (function) `drivers/usbhid.c:118` `int usbhid_set1_from_usage(unsigned usage, unsigned char *sc, int *e0)`
- `usbhid_usage_make` (function) `drivers/usbhid.c:129` `static int usbhid_usage_make(unsigned usage, unsigned char *sc, int *e0)` -- Docstring: Set-1 make code for any usage, 0x04..0xDD.
- `usbhid_report_has` (function) `drivers/usbhid.c:139` `static int usbhid_report_has(const unsigned char report[HID_KBD_REPORT_LEN],
                    ...` -- Docstring: True when a report lists a usage in any slot but the given one.
- `usbhid_put` (function) `drivers/usbhid.c:154` `static int usbhid_put(unsigned char *out, int max, int n, unsigned char sc)` -- Docstring: Append one scancode or return USBHID_TRUNCATED.
- `usbhid_emit_mod` (function) `drivers/usbhid.c:166` `static int usbhid_emit_mod(unsigned char *out, int max, int n, unsigned bit,
                    ...` -- Docstring: Append the make or break bytes for one modifier bit.
- `usbhid_emit_usage` (function) `drivers/usbhid.c:184` `static int usbhid_emit_usage(unsigned char *out, int max, int n,
                             uns...` -- if (pressed) { if (e0) { n = usbhid_put(out, max, n, 0xE0); if (n < 0) return n; } return usbhid_put(out, max, n...
- `usbhid_kbd_scancodes` (function) `drivers/usbhid.c:207` `int usbhid_kbd_scancodes(const unsigned char prev[HID_KBD_REPORT_LEN],
                         c...`
- `usbhid_mouse_decode` (function) `drivers/usbhid.c:242` `void usbhid_mouse_decode(const unsigned char prev[HID_MOUSE_REPORT_LEN],
                        ...`
- `usbhid_keyboard_present` (function) `drivers/usbhid.c:257` `int usbhid_keyboard_present(void)`
- `usbhid_mouse_present` (function) `drivers/usbhid.c:264` `int usbhid_mouse_present(void)`
- `usbhid_counters` (function) `drivers/usbhid.c:271` `void usbhid_counters(usbhid_counters_t *out)`
- `usbhid_press_kbd_report` (function) `drivers/usbhid.c:275` `int usbhid_press_kbd_report(const unsigned char report[HID_KBD_REPORT_LEN])`
- `usbhid_set_boot_protocol` (function) `drivers/usbhid.c:296` `static int usbhid_set_boot_protocol(int device, int iface)` -- Docstring: Ask a HID device for boot protocol, so its reports use the fixed layout this driver decodes.
- `usbhid_ep_taken` (function) `drivers/usbhid.c:313` `static int usbhid_ep_taken(int ep_index)` -- Docstring: True when an endpoint index is already spoken for.
- `usbhid_take_ep` (function) `drivers/usbhid.c:326` `static int usbhid_take_ep(int device, const xhc_iface_t *iface,
                          int *maxp)` -- Docstring: Take an interrupt IN endpoint from a claimed interface and program it, at the first free endpoint index.
- `usbhid_claim` (function) `drivers/usbhid.c:354` `static int usbhid_claim(int device, const xhc_iface_t *iface, int is_mouse)` -- Docstring: Claim a HID interface as a keyboard or a mouse.
- `usbhid_is_mouse_maxp` (function) `drivers/usbhid.c:381` `static int usbhid_is_mouse_maxp(int maxp)` -- Docstring: Endpoint packet size that distinguishes a boot keyboard (eight bytes) from a boot mouse (three or four).
- `usbhid_init` (function) `drivers/usbhid.c:385` `int usbhid_init(void)`
- `usbhid_poll_one` (function) `drivers/usbhid.c:423` `static int usbhid_poll_one(usbhid_dev_t *d)` -- Docstring: One interrupt-in report from a device and hand it to a decoder.
- `usbhid_poll_keyboard` (function) `drivers/usbhid.c:486` `int usbhid_poll_keyboard(void)`
- `usbhid_poll_mouse` (function) `drivers/usbhid.c:494` `int usbhid_poll_mouse(void)`
- `usbhid_poll` (function) `drivers/usbhid.c:502` `int usbhid_poll(void)`

## drivers/virtio_blk.c
Depends on: `headers/driver.h`, `headers/drivers/pci.h`, `headers/drivers/virtio_blk.h`
- `vblk_outl` (function) `drivers/virtio_blk.c:71` `static void vblk_outl(unsigned short port, unsigned val)`
- `vblk_inl` (function) `drivers/virtio_blk.c:75` `static unsigned vblk_inl(unsigned short port)`
- `vblk_outb` (function) `drivers/virtio_blk.c:81` `static void vblk_outb(unsigned short port, unsigned char val)`
- `vblk_inb` (function) `drivers/virtio_blk.c:85` `static unsigned char vblk_inb(unsigned short port)`
- `vblk_inw` (function) `drivers/virtio_blk.c:89` `static unsigned short vblk_inw(unsigned short port)`
- `vblk_outw` (function) `drivers/virtio_blk.c:93` `static void vblk_outw(unsigned short port, unsigned short val)`
- `vblk_init` (function) `drivers/virtio_blk.c:100` `int vblk_init(void)` -- Docstring: Probe PCI for a virtio-blk device and bring queue 0 up.
- `vblk_present` (function) `drivers/virtio_blk.c:158` `int vblk_present(void)` -- { unsigned long cap_lo = vblk_inl(vblk_iobase + 0x14); unsigned long cap_hi = vblk_inl(vblk_iobase + 0x18)...
- `vblk_sectors` (function) `drivers/virtio_blk.c:163` `unsigned long vblk_sectors(void)` -- } vblk_outb(vblk_iobase + 0x12, VBLK_F_ACK | VBLK_F_DRIVER | VBLK_F_OK | VBLK_F_DRIVER_OK); vblk_last_used = 0...
- `vblk_desc` (function) `drivers/virtio_blk.c:167` `static void vblk_desc(unsigned idx, unsigned long addr, unsigned len,
        unsigned short flag...`
- `vblk_avail_idx` (function) `drivers/virtio_blk.c:183` `static unsigned short vblk_avail_idx(void)`
- `vblk_avail_push` (function) `drivers/virtio_blk.c:188` `static void vblk_avail_push(unsigned short head)`
- `vblk_used_idx` (function) `drivers/virtio_blk.c:199` `static unsigned short vblk_used_idx(void)`
- `vblk_request` (function) `drivers/virtio_blk.c:212` `static int vblk_request(unsigned dir, unsigned long sector,
        unsigned char *buf, unsigned ...` -- Docstring: One synchronous request. dir 0 reads sectors into buf, 1 writes them out.
- `vblk_write_sectors` (function) `drivers/virtio_blk.c:266` `int vblk_write_sectors(unsigned lba, unsigned count, const void *buf)` -- Docstring: Write count sectors from buf at lba.
- `vblk_ops_read` (function) `drivers/virtio_blk.c:282` `static int vblk_ops_read(device_t *dev, unsigned lba, unsigned count,
        void *buf)` -- Docstring: Registry ops for the block layer dispatch.
- `vblk_ops_write` (function) `drivers/virtio_blk.c:289` `static int vblk_ops_write(device_t *dev, unsigned lba, unsigned count,
        const void *buf)` -- Docstring: Registry ops for the block layer dispatch.
- `vblk_ops_total` (function) `drivers/virtio_blk.c:296` `static unsigned vblk_ops_total(device_t *dev)` -- static int vblk_ops_read(device_t *dev, unsigned lba, unsigned count, void *buf) { (void)dev; return...
- `vblk_ops_present` (function) `drivers/virtio_blk.c:302` `static int vblk_ops_present(device_t *dev)` -- /** Docstring: Registry write op, const buffer through the queue. static int vblk_ops_write(device_t *dev, unsigned...
- `vblk_register_device` (function) `drivers/virtio_blk.c:327` `void vblk_register_device(void)` -- Docstring: Publish vblk0 for the block layer preference.

## drivers/virtio_mmio.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/virtio_mmio.h`
- `vm_rd` (function) `drivers/virtio_mmio.c:42` `static unsigned vm_rd(const vmmio_t *v, unsigned off)`
- `vm_wr` (function) `drivers/virtio_mmio.c:46` `static void vm_wr(const vmmio_t *v, unsigned off, unsigned val)`
- `vm_wr_addr` (function) `drivers/virtio_mmio.c:50` `static void vm_wr_addr(const vmmio_t *v, unsigned off, unsigned long addr)`
- `vmmio_config32` (function) `drivers/virtio_mmio.c:55` `unsigned vmmio_config32(const vmmio_t *v, unsigned off)`
- `vm_fail` (function) `drivers/virtio_mmio.c:60` `static int vm_fail(const vmmio_t *v)` -- static void vm_wr(const vmmio_t *v, unsigned off, unsigned val) { hal_mmio_write32((volatile unsigned *)(v->base +...
- `vmmio_open` (function) `drivers/virtio_mmio.c:65` `int vmmio_open(vmmio_t *v, unsigned long base, unsigned device_id, unsigned want, unsigned num)`
- `vmmio_queue` (function) `drivers/virtio_mmio.c:90` `int vmmio_queue(vmmio_t *v, unsigned index, unsigned num)`
- `vmmio_start` (function) `drivers/virtio_mmio.c:120` `void vmmio_start(const vmmio_t *v)`
- `vmmio_submit` (function) `drivers/virtio_mmio.c:124` `void vmmio_submit(vmmio_t *v, unsigned short head)`
- `vmmio_take` (function) `drivers/virtio_mmio.c:133` `int vmmio_take(vmmio_t *v, unsigned *head, unsigned *len)`

## drivers/virtio_net.c
Depends on: `headers/drivers/pci.h`, `headers/drivers/virtio_net.h`, `headers/net.h`
- `vnet_outb` (function) `drivers/virtio_net.c:81` `static void vnet_outb(unsigned short port, unsigned char v)`
- `vnet_outw` (function) `drivers/virtio_net.c:85` `static void vnet_outw(unsigned short port, unsigned short v)`
- `vnet_outl` (function) `drivers/virtio_net.c:89` `static void vnet_outl(unsigned short port, unsigned v)`
- `vnet_inb` (function) `drivers/virtio_net.c:93` `static unsigned char vnet_inb(unsigned short port)`
- `vnet_inw` (function) `drivers/virtio_net.c:99` `static unsigned short vnet_inw(unsigned short port)`
- `vnet_inl` (function) `drivers/virtio_net.c:105` `static unsigned vnet_inl(unsigned short port)`
- `vnet_queue_up` (function) `drivers/virtio_net.c:114` `static unsigned vnet_queue_up(unsigned qsel)` -- Docstring: Bring one queue up: negotiate no features, size it, publish its page area, return its depth.
- `vnet_desc` (function) `drivers/virtio_net.c:144` `static void vnet_desc(unsigned char *page, unsigned idx, unsigned long addr,
        unsigned len...` -- vnet_outl(vnet_io + 0x08, (unsigned)pfn); if (qsel == VNET_Q_RX) { vnet_rx_page = page; vnet_rx_used = page +...
- `vnet_avail_push` (function) `drivers/virtio_net.c:161` `static void vnet_avail_push(unsigned char *page, unsigned qnum,
        unsigned short head)` -- unsigned i; for (i = 0; i < 8; i++) d[i] = (unsigned char)((addr >> (i * 8)) & 0xFFu); d[8] = (unsigned char)(len &...
- `vnet_used_idx` (function) `drivers/virtio_net.c:174` `static unsigned short vnet_used_idx(unsigned char *used)` -- /** Docstring: Push one head descriptor index onto a queue avail ring. static void vnet_avail_push(unsigned char...
- `unusable` (function) `drivers/virtio_net.c:181` `* unusable (fail-closed, rtl8139 stays). */
int vnet_init(void)`
- `vnet_present` (function) `drivers/virtio_net.c:223` `int vnet_present(void)` -- vnet_desc(vnet_rx_page, i, (unsigned long)(vnet_rx_bufs + i * VNET_RX_SIZE), VNET_RX_SIZE, VNET_DESC_WRITE, 0u)...
- `vnet_get_mac` (function) `drivers/virtio_net.c:228` `void vnet_get_mac(unsigned char out[6])` -- vnet_outb(vnet_io + 0x12, VNET_F_ACK | VNET_F_DRIVER | VNET_F_OK | VNET_F_DRIVER_OK); vnet_rx_last = 0; vnet_tx_last...
- `vnet_iobase` (function) `drivers/virtio_net.c:234` `unsigned short vnet_iobase(void)` -- } /** Docstring: True once vnet_init brought the queues up. int vnet_present(void) { return vnet_on; } /**...
- `vnet_counters` (function) `drivers/virtio_net.c:239` `void vnet_counters(unsigned int *tx_frames, unsigned int *rx_frames)` -- } /** Docstring: Copy the NIC MAC into out (NET_ETH_ALEN bytes). void vnet_get_mac(unsigned char out[6]) { unsigned...
- `vnet_link_up` (function) `drivers/virtio_net.c:277` `int vnet_link_up(void)` -- vnet_avail_push(vnet_tx_page, vnet_tx_qnum, 0u); vnet_outw(vnet_io + 0x10, (unsigned short)VNET_Q_TX); deadline =...
- `vnet_poll` (function) `drivers/virtio_net.c:287` `void vnet_poll(void)` -- Docstring: Drain completed RX buffers into net_rx_handle_frame, reposting every descriptor.

## drivers/xhci.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/pci.h`, `headers/drivers/xhci.h`
Imported by: `tests/test_usbblk.c`, `tests/test_usbhid.c`, `tests/test_xhci.c`
- `xhc_ep_b` (function) `drivers/xhci.c:296` `static unsigned xhc_ep_b(void)`
- `xhc_stride` (function) `drivers/xhci.c:300` `static unsigned xhc_stride(void)`
- `xhc_put32` (function) `drivers/xhci.c:327` `static void xhc_put32(unsigned char *base, unsigned off, unsigned val)`
- `xhc_get32` (function) `drivers/xhci.c:334` `static unsigned xhc_get32(const unsigned char *base, unsigned off)`
- `xhc_put64` (function) `drivers/xhci.c:339` `static void xhc_put64(unsigned char *base, unsigned off,
                      unsigned long long...`
- `xhc_put16` (function) `drivers/xhci.c:345` `static void xhc_put16(unsigned char *base, unsigned off, unsigned val)`
- `xhc_puttrb` (function) `drivers/xhci.c:350` `static void xhc_puttrb(xhc_trb_t *trb, unsigned long long param,
                       unsigned ...`
- `xhc_op_read32` (function) `drivers/xhci.c:359` `static unsigned xhc_op_read32(unsigned off)`
- `xhc_op_write32` (function) `drivers/xhci.c:363` `static void xhc_op_write32(unsigned off, unsigned val)`
- `xhc_run_write32` (function) `drivers/xhci.c:367` `static void xhc_run_write32(unsigned off, unsigned val)`
- `xhc_run_read32` (function) `drivers/xhci.c:371` `static unsigned xhc_run_read32(unsigned off)`
- `xhc_now_ms` (function) `drivers/xhci.c:375` `static unsigned long xhc_now_ms(void)`
- `xhc_flush` (function) `drivers/xhci.c:386` `static void xhc_flush(const void *p, unsigned long len)` -- Docstring: Write back and invalidate the cache lines covering a range the controller can reach.
- `xhc_idle` (function) `drivers/xhci.c:393` `static void xhc_idle(unsigned spin)`
- `xhc_slot_ctx` (function) `drivers/xhci.c:400` `static unsigned char *xhc_slot_ctx(int slot)` -- --- Context addressing ---- * Device context N lives at xhc_ctx + N * stride; slot 0 is unused.
- `xhc_ep_ctx` (function) `drivers/xhci.c:404` `static unsigned char *xhc_ep_ctx(int slot, int ep)`
- `xhc_in_slot` (function) `drivers/xhci.c:409` `static unsigned char *xhc_in_slot(void)`
- `xhc_in_ep` (function) `drivers/xhci.c:413` `static unsigned char *xhc_in_ep(int ci)`
- `xhc_ep_ctx_build` (function) `drivers/xhci.c:418` `static void xhc_ep_ctx_build(unsigned char *ep, unsigned type,
                             unsig...` -- static unsigned char *xhc_ep_ctx(int slot, int ep) { return xhc_slot_ctx(slot) + xhc_ep_b() + (unsigned...
- `xhc_slot_ctx_build` (function) `drivers/xhci.c:439` `static void xhc_slot_ctx_build(unsigned char *sc, unsigned speed,
                               ...` -- dw0 = ((mult & 0x3u) << XHC_EP_MULT_SHIFT) | ((interval & 0xFFu) << XHC_EP_INTERVAL_SHIFT); dw1 = (XHC_EP_CERR &...
- `xhc_arm_link_trb` (function) `drivers/xhci.c:458` `static void xhc_arm_link_trb(xhc_trb_t *ring, unsigned gen)` -- Docstring: Toggle-cycle bit of a Link TRB.
- `xhc_arm_link` (function) `drivers/xhci.c:465` `static void xhc_arm_link(void)`
- `xhc_cmd_wrap` (function) `drivers/xhci.c:477` `static void xhc_cmd_wrap(void)`
- `xhc_cmd_maybe_arm` (function) `drivers/xhci.c:483` `static void xhc_cmd_maybe_arm(void)`
- `xhc_cmd_slot` (function) `drivers/xhci.c:494` `static xhc_trb_t *xhc_cmd_slot(void)` -- Docstring: Fill one command-ring slot without ringing the doorbell.
- `xhc_cmd_ring_doorbell` (function) `drivers/xhci.c:506` `static void xhc_cmd_ring_doorbell(void)` -- Docstring: Ring the command doorbell.
- `xhc_slot_doorbell` (function) `drivers/xhci.c:519` `static void xhc_slot_doorbell(int slot, int ep)` -- Docstring: Ring a slot doorbell for endpoint context index ep: DCI is the * index plus one, and EP0 rings target 1.
- `xhc_evt_next` (function) `drivers/xhci.c:535` `static xhc_trb_t *xhc_evt_next(void)` -- Docstring: Next event TRB, or 0 when the ring is empty.
- `xhc_evt_trb_ptr` (function) `drivers/xhci.c:552` `static xhc_trb_t *xhc_evt_trb_ptr(xhc_trb_t *ev)` -- Docstring: The TRB a completion names, as a host pointer.
- `xhc_evt_advance` (function) `drivers/xhci.c:559` `static void xhc_evt_advance(void)` -- Docstring: Tell the controller the event ring was drained: ERDP advances to the dequeue pointer with EHB set to...
- `xhc_pending_claim_len` (function) `drivers/xhci.c:570` `static int xhc_pending_claim_len(xhc_trb_t *trb, unsigned len)`
- `xhc_pending_claim` (function) `drivers/xhci.c:586` `static int xhc_pending_claim(xhc_trb_t *trb)`
- `xhc_pending_drop` (function) `drivers/xhci.c:590` `static void xhc_pending_drop(int token)`
- `xhc_poll` (function) `drivers/xhci.c:595` `int xhc_poll(void)`
- `xhc_wait` (function) `drivers/xhci.c:638` `static int xhc_wait(int token, unsigned budget_ms)` -- Docstring: Wait for a pending transfer to complete.
- `xhc_status` (function) `drivers/xhci.c:654` `static int xhc_status(int token)` -- if (token < 1 || token > XHC_MAX_PENDING) return 0; end = xhc_now_ms() + budget_ms; for (;;) { xhc_poll(); if...
- `xhc_cmd_run_ep` (function) `drivers/xhci.c:663` `static int xhc_cmd_run_ep(unsigned type, unsigned long long param,
                            un...` -- Docstring: Submit one command TRB and wait for its completion, by TRB pointer so a completion for anything else is...
- `xhc_cmd_run` (function) `drivers/xhci.c:709` `static int xhc_cmd_run(unsigned type, unsigned long long param, unsigned slot,
                  ...`
- `xhc_ep_command` (function) `drivers/xhci.c:719` `static int xhc_ep_command(unsigned type, int slot, int dci)` -- Docstring: Stop, reset and re-point one endpoint's transfer ring.
- `xhc_reset_endpoint` (function) `drivers/xhci.c:723` `int xhc_reset_endpoint(int index, int ep_index)`
- `xhc_port_count` (function) `drivers/xhci.c:749` `int xhc_port_count(void)`
- `xhc_port_state` (function) `drivers/xhci.c:753` `int xhc_port_state(int port, xhc_port_t *out)`
- `xhc_port_reset` (function) `drivers/xhci.c:776` `int xhc_port_reset(int port)` -- Docstring: Ask a port to reset, and wait for it to settle.
- `xhc_device_count` (function) `drivers/xhci.c:806` `int xhc_device_count(void)`
- `xhc_device_info` (function) `drivers/xhci.c:814` `int xhc_device_info(int index, xhc_dev_t *out)`
- `xhc_dev_alloc` (function) `drivers/xhci.c:833` `static int xhc_dev_alloc(void)` -- out->address = 0; } if (index < 0 || index >= XHC_MAX_DEVICES) return 0; if (!xhc_devs[index].used) return 0; if...
- `xhc_dev_release` (function) `drivers/xhci.c:843` `static void xhc_dev_release(int index)` -- Docstring: Release one device record after a failed enumeration: its EP0 ring and cached descriptor go back, so a...
- `xhc_open_interface` (function) `drivers/xhci.c:863` `int xhc_open_interface(int index, unsigned cls, unsigned sub, unsigned proto,
                   ...`
- `xhc_ring_wrap` (function) `drivers/xhci.c:936` `static void xhc_ring_wrap(int index, xhc_ring_t *ring, int ep)` -- Docstring: Wrap a transfer ring instead of refusing after a thousand transfers: the producer goes back to slot zero...
- `xhc_ring_maybe_arm` (function) `drivers/xhci.c:949` `static void xhc_ring_maybe_arm(xhc_ring_t *ring)`
- `xhc_ep0_slot` (function) `drivers/xhci.c:959` `static xhc_trb_t *xhc_ep0_slot(int index)` -- Docstring: Post one TRB on a device EP0 transfer ring, wrapping instead of refusing.
- `xhc_ep0_bump` (function) `drivers/xhci.c:971` `static void xhc_ep0_bump(int index)`
- `xhc_control_stage` (function) `drivers/xhci.c:979` `static int xhc_control_stage(int index, const unsigned char setup[8],
                           ...` -- Docstring: One control transfer on the device EP0 transfer ring: a setup TRB with IDT, an optional data TRB and a...
- `xhc_control` (function) `drivers/xhci.c:1048` `int xhc_control(int index, const unsigned char setup[8], void *data,
                unsigned len...` -- Docstring: USB is lossy and emulated controllers occasionally drop a completion, so a control transfer retries its...
- `xhc_setup_nodata` (function) `drivers/xhci.c:1069` `static void xhc_setup_nodata(unsigned char *setup, unsigned char type,
                          ...` -- Docstring: Pack a standard request with no data stage: bmRequestType, * bRequest, wValue, wIndex.
- `xhc_setup_data` (function) `drivers/xhci.c:1082` `static void xhc_setup_data(unsigned char *setup, unsigned char type,
                           u...` -- Docstring: Pack a standard request with a data stage of a known length: * same as above with wLength filled in.
- `xhc_dci` (function) `drivers/xhci.c:1093` `static int xhc_dci(int ep_addr)` -- Docstring: Endpoint context index for a USB endpoint address: DCI is one * plus twice the endpoint number plus the...
- `xhc_configure_endpoint` (function) `drivers/xhci.c:1100` `int xhc_configure_endpoint(int index, int ep_index, int ep_addr, int ep_type,
                   ...`
- `xhc_ep_post` (function) `drivers/xhci.c:1162` `static int xhc_ep_post(int index, int ep_index, void *buf, unsigned len)` -- Docstring: Post one Normal TRB with IOC on an endpoint's ring and ring its * slot doorbell.
- `xhc_got` (function) `drivers/xhci.c:1197` `static int xhc_got(int token)` -- len & 0x1FFFFu, (unsigned)(XHC_TRB_MAKE_TYPE(XHC_TRB_TYPE_NORMAL) | ring->gen | XHC_TRB_IOC)); xhc_flush(trb...
- `xhc_transfer` (function) `drivers/xhci.c:1202` `int xhc_transfer(int index, int ep_index, void *buf, unsigned len, int *got)`
- `xhc_transfer_async` (function) `drivers/xhci.c:1222` `int xhc_transfer_async(int index, int ep_index, void *buf, unsigned len)` -- Docstring: Post one endpoint transfer without waiting: the completion arrives on the event ring and is collected by...
- `xhc_poll_token_limit` (function) `drivers/xhci.c:1233` `int xhc_poll_token_limit(int token, unsigned budget_ms)` -- Docstring: Non-blocking completion check for xhc_transfer_async.
- `xhc_poll_token` (function) `drivers/xhci.c:1252` `int xhc_poll_token(int token)`
- `xhc_address` (function) `drivers/xhci.c:1261` `static int xhc_address(int index, int slot, int port, int speed)` -- Docstring: Enable a slot and build its device context with a working control endpoint on its own transfer ring.
- `xhc_get_device_desc` (function) `drivers/xhci.c:1316` `static int xhc_get_device_desc(int index, unsigned char *buf)` -- Docstring: Fetch the device descriptor. wValue packs the descriptor type * above the index: a device descriptor is...
- `xhc_get_config_desc` (function) `drivers/xhci.c:1333` `static int xhc_get_config_desc(int index, unsigned char *buf, unsigned *len)` -- Docstring: Fetch the configuration descriptor.
- `xhc_enumerate` (function) `drivers/xhci.c:1358` `int xhc_enumerate(int port)`
- `xhc_enumerate_all` (function) `drivers/xhci.c:1444` `int xhc_enumerate_all(void)`
- `xhc_outl` (function) `drivers/xhci.c:1454` `static void xhc_outl(unsigned short port, unsigned val)`
- `xhc_inl` (function) `drivers/xhci.c:1458` `static unsigned xhc_inl(unsigned short port)`
- `xhc_free_all` (function) `drivers/xhci.c:1464` `static void xhc_free_all(void)`
- `xhc_alloc_all` (function) `drivers/xhci.c:1494` `static int xhc_alloc_all(unsigned max_slots)` -- Docstring: Allocate the command ring, the event ring, the ERST, the DCBAA and the context array.
- `xhc_start` (function) `drivers/xhci.c:1593` `static int xhc_start(unsigned contexts)` -- Docstring: Reset the controller, program its ring state, and bring it to run.
- `xhc_init` (function) `drivers/xhci.c:1658` `int xhc_init(void)`
- `xhc_counters` (function) `drivers/xhci.c:1790` `void xhc_counters(xhc_counters_t *out)`
- `xhc_probe_note` (function) `drivers/xhci.c:1794` `const char *xhc_probe_note(void)`
- `xhc_info` (function) `drivers/xhci.c:1798` `int xhc_info(unsigned *version, unsigned *slots, unsigned *ports,
             unsigned *caplength)`

## fs/ext4.c
Depends on: `headers/block.h`, `headers/ext4.h`, `headers/fsimg.h`, `headers/minifs.h`
Imported by: `tests/test_ext4.c`
- `ext_ld16` (function) `fs/ext4.c:32` `static unsigned ext_ld16(const unsigned char *p)`
- `ext_ld32` (function) `fs/ext4.c:36` `static unsigned long ext_ld32(const unsigned char *p)`
- `ext_parse_sb` (function) `fs/ext4.c:55` `static int ext_parse_sb(const fsimg_t *img, ext_geo_t *g)`
- `ext_inode_off` (function) `fs/ext4.c:92` `static int ext_inode_off(const fsimg_t *img, const ext_geo_t *g,
                         unsigne...` -- Byte offset of an inode.
- `ext_read_inode` (function) `fs/ext4.c:124` `static int ext_read_inode(const fsimg_t *img, const ext_geo_t *g,
                          unsig...`
- `ext_map_down` (function) `fs/ext4.c:172` `static int ext_map_down(const fsimg_t *img, const ext_geo_t *g, const unsigned char *root, unsigned nent, unsigned...`
- `ext_map` (function) `fs/ext4.c:175` `static int ext_map(const fsimg_t *img, const ext_geo_t *g,
                   const unsigned char...`
- `ext_map_leaf` (function) `fs/ext4.c:215` `static int ext_map_leaf(const fsimg_t *img, const ext_geo_t *g,
                        const uns...` -- } r = ext_map_down(img, g, root, nent, lblk, node); if (r <= 0) break; for (d = 0; d < 60 && d < g->bs; d++) root[d]...
- `only` (function) `fs/ext4.c:356` `* listings only ('.' skipped, '..' refused). "" or "/" is root (2). */ static int ext_file_block(const fsimg_t *img...`
- `ext_resolve` (function) `fs/ext4.c:360` `static int ext_resolve(const fsimg_t *img, const ext_geo_t *g,
                       const char ...`
- `ext_file_block` (function) `fs/ext4.c:468` `static int ext_file_block(const fsimg_t *img, const ext_geo_t *g,
                          const...` -- Read one logical file block of an open inode into blk (block * sized).
- `ext4_list` (function) `fs/ext4.c:489` `int ext4_list(const char *imgpath, const char *dirpath,
              char names[][EXT4_NAME_MAX ...`
- `ext_split` (function) `fs/ext4.c:584` `static int ext_split(const char *path, char *img, char *extp)` -- Split "imgpath:extpath" (first ':' wins; image names never carry * one). ext paths run deeper than FAT, hence the...
- `ext4_vfs_open` (function) `fs/ext4.c:589` `int ext4_vfs_open(const char *path, int mode, void **handle)`
- `ext4_vfs_read` (function) `fs/ext4.c:639` `int ext4_vfs_read(void *handle, void *buf, unsigned long pos,
                  unsigned long len)`
- `ext4_vfs_write` (function) `fs/ext4.c:679` `int ext4_vfs_write(void *handle, const void *buf, unsigned long pos,
                   unsigned ...`
- `ext4_vfs_close` (function) `fs/ext4.c:688` `int ext4_vfs_close(void *handle)`
- `ext4_vfs_fstat` (function) `fs/ext4.c:693` `int ext4_vfs_fstat(void *handle, unsigned long *size_out)`
- `ext4_vfs_owner` (function) `fs/ext4.c:700` `int ext4_vfs_owner(void *handle, unsigned *uid, unsigned *gid)`
- `ext4_vfs_truncate` (function) `fs/ext4.c:708` `int ext4_vfs_truncate(void *handle, unsigned long size)`
- `ext4_vfs_readdir` (function) `fs/ext4.c:717` `static int ext4_vfs_readdir(const char *path, vfs_dirent_t *ents,
        int cap)` -- Docstring: List one ext4 directory through the VFS verb.
- `ext_mbr_entry` (function) `fs/ext4.c:767` `static int ext_mbr_entry(const unsigned char *mbr, int idx,
                         unsigned lon...` -- First Linux-native partition: MBR 0x83 first (proven by a superblock read), then a magic scan for superfloppy...
- `ext_scan_dev` (function) `fs/ext4.c:792` `static int ext_scan_dev(unsigned long total_sec,
                        unsigned long *base_out)`
- `ext_dev_base` (function) `fs/ext4.c:813` `long ext_dev_base(void)`

## fs/fat32.c
Depends on: `headers/block.h`, `headers/fat32.h`, `headers/fsimg.h`, `headers/minifs.h`
Imported by: `tests/test_fat32.c`
- `fat_ld16` (function) `fs/fat32.c:18` `static unsigned fat_ld16(const unsigned char *p)`
- `fat_ld32` (function) `fs/fat32.c:22` `static unsigned fat_ld32(const unsigned char *p)`
- `fat_img_open` (function) `fs/fat32.c:29` `static int fat_img_open(const char *resolved, fsimg_t *img)` -- Open by resolved path: files first (a real file named hd0 keeps * working), the hd0 disk device only as a fallback.
- `fat_parse_bpb` (function) `fs/fat32.c:62` `static int fat_parse_bpb(const fsimg_t *img, fat_geo_t *g)`
- `fat_mbr_is_fat` (function) `fs/fat32.c:120` `static int fat_mbr_is_fat(unsigned char t)`
- `fat_dev_base` (function) `fs/fat32.c:192` `long fat_dev_base(void)`
- `fat_clus_ok` (function) `fs/fat32.c:224` `static int fat_clus_ok(const fat_geo_t *g, unsigned c)`
- `fat_entry` (function) `fs/fat32.c:231` `static int fat_entry(const fsimg_t *img, const fat_geo_t *g,
                     unsigned clus, ...` -- One FAT32 entry (low 28 bits).
- `fat_eoc` (function) `fs/fat32.c:248` `static int fat_eoc(unsigned v)`
- `fat_badch` (function) `fs/fat32.c:262` `static int fat_badch(char c)` -- FAT 8.3 forbids these in a query word (plus '/' and extra dots, handled by the splitter).
- `fat_qword` (function) `fs/fat32.c:274` `static int fat_qword(const char *q, unsigned qlen, char name8[8],
                     char ext3[3])` -- Uppercase one 8.3 query word ("name.ext", "name", never ".ext") into * padded 8+3 for raw comparison.
- `fat_match` (function) `fs/fat32.c:305` `static int fat_match(const unsigned char *de, const char name8[8],
                     const cha...` -- Match one 32-byte directory entry against padded 8+3.
- `fat_resolve` (function) `fs/fat32.c:321` `static int fat_resolve(const fsimg_t *img, const fat_geo_t *g,
                       const char ...` -- Resolve a FAT path to its first cluster, size and subdir bit.
- `fat32_list` (function) `fs/fat32.c:421` `int fat32_list(const char *imgpath, const char *dirpath,
               char names[][FAT32_NAME_M...`
- `fat32_vfs_open` (function) `fs/fat32.c:496` `int fat32_vfs_open(const char *path, int mode, void **handle)`
- `fat_views` (function) `fs/fat32.c:537` `static void fat_views(const fat32_handle_t *h, fsimg_t *img,
                      fat_geo_t *g)` -- h->sec_per_clus = g.sec_per_clus; h->rsvd_sec = g.rsvd_sec; h->num_fats = g.num_fats; h->fatsz_sec = g.fatsz_sec...
- `fat_seek` (function) `fs/fat32.c:556` `static int fat_seek(const fat32_handle_t *h, unsigned long pos,
                    unsigned *clu...` -- Advance from the file's first cluster to the one holding `pos`, * step-bounded by the cluster count so a cyclic FAT...
- `fat32_vfs_read` (function) `fs/fat32.c:581` `int fat32_vfs_read(void *handle, void *buf, unsigned long pos,
                   unsigned long len)`
- `fat32_vfs_write` (function) `fs/fat32.c:621` `int fat32_vfs_write(void *handle, const void *buf, unsigned long pos,
                    unsigne...`
- `fat32_vfs_close` (function) `fs/fat32.c:630` `int fat32_vfs_close(void *handle)`
- `fat32_vfs_fstat` (function) `fs/fat32.c:635` `int fat32_vfs_fstat(void *handle, unsigned long *size_out)`
- `fat32_vfs_truncate` (function) `fs/fat32.c:642` `int fat32_vfs_truncate(void *handle, unsigned long size)`

## fs/fsimg.c
Depends on: `headers/block.h`, `headers/fsimg.h`, `headers/minifs.h`
Imported by: `tests/test_ext4.c`, `tests/test_fat32.c`
- `fsimg_open_file` (function) `fs/fsimg.c:15` `int fsimg_open_file(const char *resolved, fsimg_t *img)`
- `fsimg_open_dev` (function) `fs/fsimg.c:51` `int fsimg_open_dev(unsigned long base_lba, unsigned long nsec,
                   fsimg_t *img)`
- `fsimg_dev_read` (function) `fs/fsimg.c:72` `static int fsimg_dev_read(const fsimg_t *img, unsigned long off,
                          void *...` -- Docstring: Sector reads off the active backend through the block layer, so a device image on USB reads from USB.
- `fsimg_read` (function) `fs/fsimg.c:96` `int fsimg_read(const fsimg_t *img, unsigned long off, void *buf,
               unsigned long len)`
- `fsimg_split` (function) `fs/fsimg.c:112` `int fsimg_split(const char *path, char *left, unsigned llen,
                char *right, unsigne...`

## fs/kfile.c
Depends on: `headers/minifs.h`, `headers/perm.h`, `headers/pty.h`
- `kfile_stdin` (function) `fs/kfile.c:17` `KFILE *kfile_stdin(void)`
- `kfile_stdout` (function) `fs/kfile.c:18` `KFILE *kfile_stdout(void)`
- `kfile_stderr` (function) `fs/kfile.c:19` `KFILE *kfile_stderr(void)`
- `recovery` (function) `fs/kfile.c:30` `* halts the machine with no recovery (the DOOM ABI-drift black screen),
 * so every public KFILE ...`
- `kfile_corrupt` (function) `fs/kfile.c:35` `static int kfile_corrupt(const KFILE *f)`
- `fs_take` (function) `fs/kfile.c:68` `static inline void fs_take(irqflags_t *flags)`
- `fs_drop` (function) `fs/kfile.c:72` `static inline void fs_drop(irqflags_t flags)`
- `kpipe_pair` (function) `fs/kfile.c:80` `int kpipe_pair(KFILE **rend_out, KFILE **wend_out)` -- Docstring: Create a connected pipe pair sharing one ring.
- `kpipe_state` (function) `fs/kfile.c:132` `int kpipe_state(KFILE *f, unsigned *avail, unsigned *space, int *wopen, int *ropen)` -- open (retry later, EAGAIN-style), false on EOF, on the write end, or on any non-pipe file.
- `kevent_create` (function) `fs/kfile.c:150` `KFILE *kevent_create(unsigned long long initval, int semaphore)` -- Docstring: New eventfd description with counter initval.
- `kevent_read` (function) `fs/kfile.c:165` `long kevent_read(KFILE *f, unsigned long long *out)` -- KFILE *f; if (initval > KEVENT_MAX) return 0; f = kmalloc(sizeof(KFILE)); if (!f) return 0; kmemset(f, 0...
- `kevent_readable` (function) `fs/kfile.c:201` `int kevent_readable(KFILE *f)` -- irqflags_t flags; long rc = -11; if (!f || !f->is_eventfd) return -22; if (v == ~0ULL) return -22; fs_take(&flags)...
- `kevent_writable` (function) `fs/kfile.c:206` `int kevent_writable(KFILE *f)` -- if (v <= KEVENT_MAX - f->efd_count) { f->efd_count += v; rc = 0; } fs_drop(flags); return rc; } /** Docstring: 1...
- `kpipe_is_write_end` (function) `fs/kfile.c:211` `int kpipe_is_write_end(KFILE *f)` -- return rc; } /** Docstring: 1 when a read would not block. int kevent_readable(KFILE *f) { return f && f->is_eventfd...
- `kpipe_grow` (function) `fs/kfile.c:218` `static int kpipe_grow(pipe_ring_t *ring)` -- Docstring: Grow a pipe ring buffer, linearizing wrapped bytes first.
- `kfopen_dir` (function) `fs/kfile.c:245` `KFILE *kfopen_dir(const char *resolved)` -- Directory open for getdents64 (kernel/syscalls.c 217): kfopen refuses directories, so open(2) on one lands here.
- `kfopen` (function) `fs/kfile.c:266` `KFILE *kfopen(const char *path, const char *mode)`
- `fs_rename_on_minifs` (function) `fs/kfile.c:372` `static int fs_rename_on_minifs(const char *dst)` -- True when `dst` can live on MiniFS: no directory part (root), or its * parent resolves there.
- `directory` (function) `fs/kfile.c:390` `* empty directory by a directory (-20/-21 for a kind mismatch, -39 for a
 * non-empty directory)....`
- `kfile_load_persistent` (function) `fs/kfile.c:446` `int kfile_load_persistent(const char *path, char *buf, unsigned cap)` -- Docstring: Read a whole small file from MiniFS, never from a ramdisk file of the same name.
- `kfile_save_persistent` (function) `fs/kfile.c:463` `int kfile_save_persistent(const char *path, const char *tmp, const char *buf, unsigned len)` -- Docstring: Replace a small MiniFS file whole: the new text is written beside it and renamed over it, so a power cut...
- `kfclose` (function) `fs/kfile.c:479` `int kfclose(KFILE *f)`
- `kfgetc` (function) `fs/kfile.c:529` `int kfgetc(KFILE *f)`
- `kfgets` (function) `fs/kfile.c:574` `char *kfgets(char *buf, int size, KFILE *f)`
- `kfungetc` (function) `fs/kfile.c:588` `int kfungetc(int c, KFILE *f)`
- `kfread` (function) `fs/kfile.c:595` `unsigned long kfread(void *ptr, unsigned long size, unsigned long n, KFILE *f)`
- `kfwrite` (function) `fs/kfile.c:643` `unsigned long kfwrite(const void *ptr, unsigned long size, unsigned long n, KFILE *f)`
- `kfseek` (function) `fs/kfile.c:711` `int kfseek(KFILE *f, long offset, int whence)`
- `kftell` (function) `fs/kfile.c:732` `long kftell(KFILE *f)`
- `kfflush` (function) `fs/kfile.c:736` `int kfflush(KFILE *f)`
- `kfputs` (function) `fs/kfile.c:762` `int kfputs(const char *s, KFILE *f)`
- `kfputc` (function) `fs/kfile.c:768` `int kfputc(int c, KFILE *f)`
- `krewind` (function) `fs/kfile.c:773` `void krewind(KFILE *f)`
- `kfile_getdents64` (function) `fs/kfile.c:813` `long kfile_getdents64(KFILE *f, char *out, unsigned long cap)`

## fs/minifs.c
Depends on: `headers/block.h`, `headers/ide.h`, `headers/lz4_kernel.h`, `headers/minifs.h`, `headers/pcache.h`, `headers/perm.h`, `headers/sched.h`
- `minifs_journal_touch` (function) `fs/minifs.c:18` `void minifs_journal_touch(unsigned int phys);`
- `blk_new` (function) `fs/minifs.c:24` `static unsigned char *blk_new(void);`
- `minifs_compress` (function) `fs/minifs.c:39` `unsigned int minifs_compress(const void *src, unsigned int src_len,
                             ...` -- static void blk_free(unsigned char *b); static unsigned int minifs_crc32(const void *data, unsigned int len); int...
- `minifs_decompress` (function) `fs/minifs.c:50` `unsigned int minifs_decompress(const void *src, unsigned int src_len,
                           ...`
- `minifs_crc16` (function) `fs/minifs.c:61` `static unsigned short minifs_crc16(const void *data, unsigned int len)`
- `minifs_crc32` (function) `fs/minifs.c:73` `static unsigned int minifs_crc32(const void *data, unsigned int len)`
- `roundup4` (function) `fs/minifs.c:85` `static unsigned int roundup4(unsigned int v)`
- `div_round_up` (function) `fs/minifs.c:87` `static unsigned int div_round_up(unsigned int n, unsigned int d)`
- `returns` (function) `fs/minifs.c:96` `* overflowed the slot and smashed returns (measured ring-0 #UD on
 * lua->lua->cp). Every scratch...`
- `blk_free` (function) `fs/minifs.c:104` `static void blk_free(unsigned char *b)`
- `fs_write_super` (function) `fs/minifs.c:111` `static int fs_write_super(void)`
- `instead` (function) `fs/minifs.c:131` `* kernel stored the same crc at offset 76 instead (byte order the old
 * write path used), so a r...`
- `fs_inode_check` (function) `fs/minifs.c:146` `static int fs_inode_check(const MiniFSInode *in)`
- `fs_read_inode` (function) `fs/minifs.c:171` `static int fs_read_inode(unsigned int num, MiniFSInode *out)`
- `fs_write_inode` (function) `fs/minifs.c:183` `static int fs_write_inode(unsigned int num, const MiniFSInode *in)`
- `bm_test` (function) `fs/minifs.c:205` `static int bm_test(unsigned char *bm, unsigned int bit)`
- `bm_set` (function) `fs/minifs.c:209` `static void bm_set(unsigned char *bm, unsigned int bit)`
- `bm_clear` (function) `fs/minifs.c:213` `static void bm_clear(unsigned char *bm, unsigned int bit)`
- `minifs_alloc_block` (function) `fs/minifs.c:219` `int minifs_alloc_block(void)`
- `minifs_free_block` (function) `fs/minifs.c:236` `void minifs_free_block(unsigned int block)`
- `minifs_alloc_inode` (function) `fs/minifs.c:244` `int minifs_alloc_inode(void)`
- `minifs_free_inode` (function) `fs/minifs.c:256` `void minifs_free_inode(int num)`
- `minifs_inode_get_block` (function) `fs/minifs.c:264` `int minifs_inode_get_block(MiniFSInode *inode, unsigned int logblk,
                           un...`
- `fs_inode_set_block` (function) `fs/minifs.c:293` `static int fs_inode_set_block(MiniFSInode *inode, unsigned int logblk,
                          ...`
- `minifs_inode_alloc_block` (function) `fs/minifs.c:347` `int minifs_inode_alloc_block(MiniFSInode *inode, unsigned int logblk)`
- `fs_inode_free_all_blocks` (function) `fs/minifs.c:368` `static void fs_inode_free_all_blocks(MiniFSInode *inode)`
- `journal_load_super` (function) `fs/minifs.c:450` `static void journal_load_super(void)`
- `journal_save_super` (function) `fs/minifs.c:468` `static void journal_save_super(unsigned int state)`
- `journal_save_entries` (function) `fs/minifs.c:482` `static void journal_save_entries(void)`
- `minifs_journal_begin` (function) `fs/minifs.c:499` `void minifs_journal_begin(unsigned int txn_id)`
- `minifs_journal_add_block` (function) `fs/minifs.c:508` `void minifs_journal_add_block(unsigned int block)` -- Deprecated alias: historically took an inode number (wrong layer). * Takes a physical block now; prefer...
- `minifs_journal_commit` (function) `fs/minifs.c:515` `int minifs_journal_commit(unsigned int txn_id)` -- Pre-write barrier: persist the entry array and mark the journal DIRTY before any protected data block is modified.
- `minifs_journal_clear` (function) `fs/minifs.c:525` `void minifs_journal_clear(void)` -- Post-write barrier: the protected writes are all on disk, so the undo * log is no longer needed.
- `minifs_journal_abort` (function) `fs/minifs.c:535` `void minifs_journal_abort(void)` -- Error path after the DIRTY barrier: restore every snapshotted block from the journal data area, then clear.
- `blocks` (function) `fs/minifs.c:559` `* blocks (self-protection);`
- `first` (function) `fs/minifs.c:560` `* keep the first (oldest) snapshot. */
void minifs_journal_touch(unsigned int phys)`
- `minifs_journal_recover` (function) `fs/minifs.c:601` `void minifs_journal_recover(void)` -- Mount-time recovery: replays the undo log left by a crash between the DIRTY barrier and the CLEAN mark.
- `fs_namecmp` (function) `fs/minifs.c:687` `static int fs_namecmp(const char *a, unsigned char alen, const char *b)`
- `minifs_dir_lookup` (function) `fs/minifs.c:696` `int minifs_dir_lookup(int dir_ino, const char *name)`
- `minifs_dir_add_entry` (function) `fs/minifs.c:726` `int minifs_dir_add_entry(int dir_ino, const char *name, int child_ino,
                          ...`
- `minifs_dir_remove_entry` (function) `fs/minifs.c:864` `int minifs_dir_remove_entry(int dir_ino, const char *name)`
- `minifs_dir_read` (function) `fs/minifs.c:895` `int minifs_dir_read(int dir_ino, int index, MiniFSDirEntry *out, char *name_out)`
- `minifs_resolve_path` (function) `fs/minifs.c:945` `int minifs_resolve_path(const char *path)`
- `fs_uid` (function) `fs/minifs.c:984` `static uint32_t fs_uid(void)` -- --- Ownership and permission checks ----  Every path operation asks the same question: may the caller touch this...
- `fs_gid` (function) `fs/minifs.c:985` `static uint32_t fs_gid(void)`
- `fs_root` (function) `fs/minifs.c:986` `static int fs_root(void)`
- `fs_access` (function) `fs/minifs.c:988` `static int fs_access(const MiniFSInode *in, int want)`
- `fs_dir_perm` (function) `fs/minifs.c:994` `static int fs_dir_perm(int pin, const MiniFSInode *child, int want)`
- `fs_path_parent` (function) `fs/minifs.c:1005` `static int fs_path_parent(const char *path, int *pin, char *name)`
- `minifs_create` (function) `fs/minifs.c:1014` `int minifs_create(const char *path, unsigned short mode)`
- `minifs_mkdir` (function) `fs/minifs.c:1070` `int minifs_mkdir(const char *path, unsigned short mode)`
- `minifs_unlink` (function) `fs/minifs.c:1122` `int minifs_unlink(const char *path)`
- `minifs_split_parent` (function) `fs/minifs.c:1169` `static int minifs_split_parent(const char *path, char *parent_out,
                              ...` -- Split a resolved path into its parent directory path ("" for root) and its leaf name.
- `minifs_dir_is_empty` (function) `fs/minifs.c:1198` `static int minifs_dir_is_empty(int dir_ino)` -- An entry removal only clears the record in place, so a directory's size never shrinks.
- `minifs_rename` (function) `fs/minifs.c:1225` `int minifs_rename(const char *oldpath, const char *newpath)`
- `minifs_rmdir` (function) `fs/minifs.c:1277` `int minifs_rmdir(const char *path)`
- `minifs_read_runs` (function) `fs/minifs.c:1345` `static int minifs_read_runs(MiniFSInode *inode, unsigned char *dst,
                            u...` -- Docstring: Stream whole contiguous blocks through a heap bounce buffer (dst may be user memory, which no device may...
- `minifs_read` (function) `fs/minifs.c:1361` `int minifs_read(int inode_num, void *buf, unsigned int offset, unsigned int len)`
- `minifs_write` (function) `fs/minifs.c:1438` `int minifs_write(int inode_num, const void *buf, unsigned int offset,
                 unsigned i...`
- `minifs_truncate` (function) `fs/minifs.c:1525` `int minifs_truncate(int inode_num, unsigned int new_size)`
- `minifs_stat` (function) `fs/minifs.c:1542` `int minifs_stat(int inode_num, MiniFSInode *out)`
- `minifs_access` (function) `fs/minifs.c:1546` `int minifs_access(const char *path)`
- `minifs_access_ino` (function) `fs/minifs.c:1550` `int minifs_access_ino(int inode_num, int want)`
- `minifs_chmod_ino` (function) `fs/minifs.c:1556` `int minifs_chmod_ino(int ino, unsigned short mode)`
- `minifs_chown_ino` (function) `fs/minifs.c:1566` `int minifs_chown_ino(int ino, unsigned int uid, unsigned int gid)`
- `minifs_chmod` (function) `fs/minifs.c:1576` `int minifs_chmod(const char *path, unsigned short mode)`
- `minifs_chown` (function) `fs/minifs.c:1580` `int minifs_chown(const char *path, unsigned int uid, unsigned int gid)`
- `minifs_init` (function) `fs/minifs.c:1586` `void minifs_init(void)`
- `minifs_get_lba_start` (function) `fs/minifs.c:1594` `unsigned int minifs_get_lba_start(void)`
- `minifs_is_mounted` (function) `fs/minifs.c:1595` `int minifs_is_mounted(void)`
- `minifs_mount` (function) `fs/minifs.c:1603` `int minifs_mount(void)` -- Boot-time exemption from the -Wframe-larger-than=2048 gate: mount and mkfs run once on deep boot stacks, never on 16...
- `minifs_sync` (function) `fs/minifs.c:1753` `int minifs_sync(void)`
- `minifs_file_open` (function) `fs/minifs.c:1768` `MiniFSFile *minifs_file_open(int inode_num, int flags)`
- `minifs_file_close` (function) `fs/minifs.c:1782` `int minifs_file_close(MiniFSFile *f)`
- `minifs_get_total_blocks` (function) `fs/minifs.c:1789` `unsigned int minifs_get_total_blocks(void)`
- `minifs_usage` (function) `fs/minifs.c:1794` `void minifs_usage(unsigned int *free_b, unsigned int *total_b,
                  unsigned int *fr...` -- } int minifs_file_close(MiniFSFile *f) { if (!f) return 0; if (f->inode_cache) kfree(f->inode_cache); kfree(f)...

## fs/pcache.c
Depends on: `headers/pcache.h`
Imported by: `tests/test_pcache.c`
- `pcache_init` (function) `fs/pcache.c:42` `void pcache_init(void)`
- `pcache_lookup` (function) `fs/pcache.c:54` `int pcache_lookup(int ino, unsigned index)`
- `pcache_get` (function) `fs/pcache.c:71` `int pcache_get(int ino, unsigned index, int *is_new)`
- `pcache_publish` (function) `fs/pcache.c:128` `int pcache_publish(int ino, unsigned index, const unsigned char *data)` -- Docstring: Publish a privately filled page into the cache atomically.
- `pcache_put` (function) `fs/pcache.c:179` `void pcache_put(int slot)`
- `pcache_ref` (function) `fs/pcache.c:192` `int pcache_ref(int ino, unsigned index)` -- Docstring: Take one more ref on a cached page without allocating.
- `pcache_unmap` (function) `fs/pcache.c:216` `void pcache_unmap(int ino, unsigned index)` -- Docstring: Drop the ref a mapping holds on one cached page.
- `pcache_slot_phys` (function) `fs/pcache.c:222` `static unsigned long pcache_slot_phys(int slot)` -- Docstring: Drop the ref a mapping holds on one cached page.
- `match` (function) `fs/pcache.c:230` `* a phys match (owned, ref dropped unless already zero), 0
 * otherwise. */
int pcache_put_if(int...`
- `pcache_ref_if` (function) `fs/pcache.c:255` `int pcache_ref_if(int ino, unsigned index, unsigned long phys)` -- Docstring: Take one more ref only when the cached page is the exact phys the caller shares.
- `pcache_owns_phys` (function) `fs/pcache.c:277` `int pcache_owns_phys(unsigned long phys)` -- Docstring: True when phys is a cache pool page.
- `pcache_data` (function) `fs/pcache.c:285` `unsigned char *pcache_data(int slot)`
- `pcache_mark_dirty` (function) `fs/pcache.c:291` `void pcache_mark_dirty(int slot)`
- `pcache_invalidate_ino` (function) `fs/pcache.c:299` `void pcache_invalidate_ino(int ino)`
- `pcache_stats` (function) `fs/pcache.c:314` `void pcache_stats(unsigned long *pages_out, unsigned long *hits_out,
        unsigned long *miss_...`

## fs/ramdisk.c
- `ramdisk_reserve` (function) `fs/ramdisk.c:37` `static int ramdisk_reserve(unsigned long want)`
- `ramdisk_setup_from` (function) `fs/ramdisk.c:55` `void ramdisk_setup_from(void *data, unsigned size)`
- `ramdisk_init` (function) `fs/ramdisk.c:128` `void ramdisk_init(void)`
- `ramdisk_open` (function) `fs/ramdisk.c:145` `RDFile *ramdisk_open(const char *name)`
- `ramdisk_read` (function) `fs/ramdisk.c:155` `int ramdisk_read(RDFile *f, void *buf, unsigned offset, unsigned len)`
- `ramdisk_write` (function) `fs/ramdisk.c:163` `int ramdisk_write(RDFile *f, const void *buf, unsigned offset, unsigned len)`
- `ramdisk_create` (function) `fs/ramdisk.c:171` `RDFile *ramdisk_create(const char *name, unsigned size)`
- `ramdisk_resize` (function) `fs/ramdisk.c:185` `int ramdisk_resize(RDFile *f, unsigned newsize)`
- `ramdisk_list` (function) `fs/ramdisk.c:222` `int ramdisk_list(RDFile **out, int max)`
- `ramdisk_count` (function) `fs/ramdisk.c:230` `int ramdisk_count(void)`
- `ramdisk_usage` (function) `fs/ramdisk.c:236` `void ramdisk_usage(unsigned *used, unsigned *cap, unsigned *max)` -- int ramdisk_list(RDFile **out, int max) { if (!rd) return 0; int n = (int)rd->count < max ?
- `ramdisk_file_name` (function) `fs/ramdisk.c:242` `const char *ramdisk_file_name(int idx)`
- `ramdisk_delete` (function) `fs/ramdisk.c:247` `int ramdisk_delete(RDFile *f)`
- `ramdisk_rename` (function) `fs/ramdisk.c:269` `int ramdisk_rename(const char *oldname, const char *newname)`


Next: [API_p4.md](API_p4.md)
