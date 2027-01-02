# API (page 1 of 27)
Pages: [API.md](API.md), [API_p2.md](API_p2.md), [API_p3.md](API_p3.md), [API_p4.md](API_p4.md), [API_p5.md](API_p5.md), [API_p6.md](API_p6.md), [API_p7.md](API_p7.md), [API_p8.md](API_p8.md), [API_p9.md](API_p9.md), [API_p10.md](API_p10.md), [API_p11.md](API_p11.md), [API_p12.md](API_p12.md), [API_p13.md](API_p13.md), [API_p14.md](API_p14.md), [API_p15.md](API_p15.md), [API_p16.md](API_p16.md), [API_p17.md](API_p17.md), [API_p18.md](API_p18.md), [API_p19.md](API_p19.md), [API_p20.md](API_p20.md), [API_p21.md](API_p21.md), [API_p22.md](API_p22.md), [API_p23.md](API_p23.md), [API_p24.md](API_p24.md), [API_p25.md](API_p25.md), [API_p26.md](API_p26.md), [API_p27.md](API_p27.md)

## arch/arm64/platform.c
Depends on: `arch/common/user.h`, `headers/arch/arm64/regs.h`, `headers/arch/hal_io.h`, `headers/fdt.h`, `headers/ktime.h`, `headers/sched.h`
- `rd` (function) `arch/arm64/platform.c:58` `static unsigned rd(volatile unsigned char *base, unsigned off)`
- `wr` (function) `arch/arm64/platform.c:62` `static void wr(volatile unsigned char *base, unsigned off, unsigned v)`
- `port_uart_init` (function) `arch/arm64/platform.c:66` `void port_uart_init(void)`
- `serial_init` (function) `arch/arm64/platform.c:72` `void serial_init(void)`
- `serial_putc` (function) `arch/arm64/platform.c:76` `void serial_putc(char c)`
- `serial_puts` (function) `arch/arm64/platform.c:83` `void serial_puts(const char *s)`
- `serial_available` (function) `arch/arm64/platform.c:87` `int serial_available(void)`
- `serial_getc` (function) `arch/arm64/platform.c:91` `int serial_getc(void)`
- `timer_rearm` (function) `arch/arm64/platform.c:97` `static void timer_rearm(int first)` -- Docstring: Program the next tick one period after the previous deadline, * so a late interrupt does not stretch the...
- `gic_v2_start` (function) `arch/arm64/platform.c:113` `static int gic_v2_start(void)` -- if (first) { __asm__ volatile("msr cntv_tval_el0, %0" : : "r"(period)); __asm__ volatile("msr cntv_ctl_el0, %0"...
- `port_tick_start` (function) `arch/arm64/platform.c:154` `int port_tick_start(void)`
- `port_irq` (function) `arch/arm64/platform.c:161` `void port_irq(port_frame_t *f)`
- `port_fault` (function) `arch/arm64/platform.c:178` `void port_fault(port_frame_t *f, unsigned long esr, unsigned long far)` -- (void)f; if (gic_cpu) iar = rd(gic_cpu, GICC_IAR); else __asm__ volatile("mrs %0, S3_0_C12_C12_0" : "=r"(iar)); id =...
- `port_user_sync` (function) `arch/arm64/platform.c:193` `void port_user_sync(port_frame_t *f, unsigned long esr, unsigned long far)` -- int i; arch_irq_disable(); if (((esr >> 26) & 0x3FUL) == EC_DATA_ABORT_EL1 && port_user_owns(far)) {...
- `port_timer_hz` (function) `arch/arm64/platform.c:201` `unsigned long port_timer_hz(void)`
- `port_firmware_stop` (function) `arch/arm64/platform.c:207` `void port_firmware_stop(int restart)`
- `port_rtc_seconds` (function) `arch/arm64/platform.c:216` `unsigned long port_rtc_seconds(void)` -- unsigned long hz; __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(hz)); return hz; } void port_firmware_stop(int...

## arch/arm64/start.S
Depends on: `headers/arch/arm64/regs.h`
- `at_el1` (function) `arch/arm64/start.S:57`
- `park` (function) `arch/arm64/start.S:79`
- `port_mmu_on` (function) `arch/arm64/start.S:86`
- `irq_entry` (function) `arch/arm64/start.S:154`
- `user_sync_entry` (function) `arch/arm64/start.S:203`
- `user_irq_entry` (function) `arch/arm64/start.S:212`
- `port_user_enter` (function) `arch/arm64/start.S:222`
- `port_user_resume` (function) `arch/arm64/start.S:251`
- `port_user_leave` (function) `arch/arm64/start.S:277`
- `port_switch` (function) `arch/arm64/start.S:293`
- `port_user_ksp` (function) `arch/arm64/start.S:330`
- `fault_entry` (function) `arch/arm64/start.S:334`
- `port_vectors` (function) `arch/arm64/start.S:349`

## arch/common/absent.c
Depends on: `headers/drivers/ahci.h`, `headers/drivers/bochs_vbe.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/xhci.h`, `headers/ide.h`, `headers/net.h`, `headers/pcm2.h`, `headers/sb16.h`
- `ide_init` (function) `arch/common/absent.c:24` `void ide_init(void)`
- `ide_total_sectors` (function) `arch/common/absent.c:25` `unsigned int ide_total_sectors(void)`
- `ide_read_sectors` (function) `arch/common/absent.c:26` `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)`
- `ide_write_sectors` (function) `arch/common/absent.c:30` `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)`
- `ahci_init` (function) `arch/common/absent.c:35` `int ahci_init(void)`
- `ahci_present` (function) `arch/common/absent.c:36` `int ahci_present(void)`
- `ahci_port` (function) `arch/common/absent.c:37` `int ahci_port(void)`
- `ahci_version` (function) `arch/common/absent.c:38` `unsigned ahci_version(void)`
- `ahci_ports_implemented` (function) `arch/common/absent.c:39` `unsigned ahci_ports_implemented(void)`
- `ahci_note` (function) `arch/common/absent.c:40` `const char *ahci_note(void)`
- `ahci_sectors` (function) `arch/common/absent.c:41` `unsigned long ahci_sectors(void)`
- `ahci_register_device` (function) `arch/common/absent.c:42` `void ahci_register_device(void)`
- `ahci_read_sectors` (function) `arch/common/absent.c:43` `int ahci_read_sectors(unsigned lba, unsigned count, void *buf)`
- `ahci_write_sectors` (function) `arch/common/absent.c:47` `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `nvme_init` (function) `arch/common/absent.c:52` `int nvme_init(void)`
- `nvme_present` (function) `arch/common/absent.c:53` `int nvme_present(void)`
- `nvme_version` (function) `arch/common/absent.c:54` `unsigned nvme_version(void)`
- `nvme_note` (function) `arch/common/absent.c:55` `const char *nvme_note(void)`
- `nvme_sectors` (function) `arch/common/absent.c:56` `unsigned long nvme_sectors(void)`
- `nvme_register_device` (function) `arch/common/absent.c:57` `void nvme_register_device(void)`
- `nvme_read_sectors` (function) `arch/common/absent.c:58` `int nvme_read_sectors(unsigned lba, unsigned count, void *buf)`
- `nvme_write_sectors` (function) `arch/common/absent.c:62` `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `ubk_init` (function) `arch/common/absent.c:67` `int ubk_init(void)`
- `ubk_present` (function) `arch/common/absent.c:68` `int ubk_present(void)`
- `ubk_sectors` (function) `arch/common/absent.c:69` `unsigned long ubk_sectors(void)`
- `ubk_counters` (function) `arch/common/absent.c:70` `void ubk_counters(ubk_counters_t *out)`
- `usbhid_poll` (function) `arch/common/absent.c:72` `int usbhid_poll(void)`
- `usbhid_mouse_present` (function) `arch/common/absent.c:73` `int usbhid_mouse_present(void)`
- `usbhid_keyboard_present` (function) `arch/common/absent.c:74` `int usbhid_keyboard_present(void)`
- `usbhid_counters` (function) `arch/common/absent.c:75` `void usbhid_counters(usbhid_counters_t *out)`
- `xhc_poll` (function) `arch/common/absent.c:77` `int xhc_poll(void)`
- `xhc_device_count` (function) `arch/common/absent.c:78` `int xhc_device_count(void)`
- `xhc_probe_note` (function) `arch/common/absent.c:79` `const char *xhc_probe_note(void)`
- `xhc_counters` (function) `arch/common/absent.c:80` `void xhc_counters(xhc_counters_t *out)`
- `xhc_device_info` (function) `arch/common/absent.c:81` `int xhc_device_info(int index, xhc_dev_t *out)`
- `xhc_port_state` (function) `arch/common/absent.c:82` `int xhc_port_state(int port, xhc_port_t *out)`
- `xhc_info` (function) `arch/common/absent.c:83` `int xhc_info(unsigned *version, unsigned *slots, unsigned *ports, unsigned *ctx)`
- `bochs_vbe_set` (function) `arch/common/absent.c:91` `int bochs_vbe_set(int w, int h, int *pitch)`
- `pcm2_active` (function) `arch/common/absent.c:93` `int pcm2_active(void)`
- `pcm2_counters` (function) `arch/common/absent.c:94` `void pcm2_counters(pcm2_counters_t *out)`
- `sb16_present` (function) `arch/common/absent.c:95` `int sb16_present(void)`
- `sb16_mode_active` (function) `arch/common/absent.c:96` `int sb16_mode_active(void)`
- `sb16_stream_count` (function) `arch/common/absent.c:97` `int sb16_stream_count(void)`
- `sb16_ring_free` (function) `arch/common/absent.c:98` `unsigned sb16_ring_free(void)`
- `sb16_counters` (function) `arch/common/absent.c:99` `void sb16_counters(sb16_counters_t *out)`
- `pcspk_init` (function) `arch/common/absent.c:102` `void pcspk_init(void)`
- `pcspk_tone` (function) `arch/common/absent.c:103` `void pcspk_tone(unsigned freq)`
- `pcspk_off` (function) `arch/common/absent.c:104` `void pcspk_off(void)`
- `pcspk_get_volume` (function) `arch/common/absent.c:105` `unsigned pcspk_get_volume(void)`
- `pcspk_set_volume` (function) `arch/common/absent.c:106` `void pcspk_set_volume(unsigned v)`
- `pcspk_set_owner` (function) `arch/common/absent.c:107` `void pcspk_set_owner(int pid)`
- `pcspk_release` (function) `arch/common/absent.c:108` `void pcspk_release(int pid)`
- `intel_nic_init` (function) `arch/common/absent.c:110` `int intel_nic_init(void)`
- `intel_nic_send` (function) `arch/common/absent.c:111` `int intel_nic_send(const unsigned char *frame, unsigned len)`
- `intel_nic_poll` (function) `arch/common/absent.c:112` `void intel_nic_poll(void)`
- `intel_nic_get_mac` (function) `arch/common/absent.c:113` `void intel_nic_get_mac(unsigned char out[6])`
- `intel_nic_counters` (function) `arch/common/absent.c:114` `void intel_nic_counters(unsigned int *tx, unsigned int *rx)`
- `intel_nic_link_up` (function) `arch/common/absent.c:115` `int intel_nic_link_up(void)`
- `intel_nic_describe` (function) `arch/common/absent.c:116` `void intel_nic_describe(void)`
- `rtl_init` (function) `arch/common/absent.c:117` `void rtl_init(void)`
- `rtl_present` (function) `arch/common/absent.c:118` `int rtl_present(void)`
- `rtl_send` (function) `arch/common/absent.c:119` `int rtl_send(const unsigned char *frame, unsigned len)`
- `rtl_poll` (function) `arch/common/absent.c:120` `void rtl_poll(void)`
- `rtl_get_mac` (function) `arch/common/absent.c:121` `void rtl_get_mac(unsigned char out[NET_ETH_ALEN])`
- `rtl_iobase` (function) `arch/common/absent.c:122` `unsigned short rtl_iobase(void)`
- `rtl_counters` (function) `arch/common/absent.c:123` `void rtl_counters(unsigned int *tx, unsigned int *rx)`

## arch/common/clock.c
Depends on: `arch/common/port.h`, `headers/ktime.h`, `headers/rtc.h`, `headers/sched.h`
- `ktime_init` (function) `arch/common/clock.c:15` `static void ktime_init(void)`
- `port_tick_period` (function) `arch/common/clock.c:21` `unsigned long port_tick_period(void)`
- `ktime_ms` (function) `arch/common/clock.c:26` `unsigned long ktime_ms(void)`
- `ktime_us` (function) `arch/common/clock.c:31` `unsigned long ktime_us(void)`
- `port_tick` (function) `arch/common/clock.c:36` `void port_tick(void)`
- `rtc_read_tod` (function) `arch/common/clock.c:44` `int rtc_read_tod(int *hour, int *min, int *sec)`
- `rtc_read_date` (function) `arch/common/clock.c:53` `int rtc_read_date(int *year, int *mon, int *day)`
- `wall_us_now` (function) `arch/common/clock.c:60` `unsigned long wall_us_now(void)`
- `platform_poweroff` (function) `arch/common/clock.c:66` `void platform_poweroff(void)`
- `platform_reboot` (function) `arch/common/clock.c:71` `void platform_reboot(void)`

## arch/common/clone.c
Depends on: `arch/common/task.h`, `headers/futex.h`, `headers/ktime.h`, `headers/proc_sec.h`
- `proc_group_of` (function) `arch/common/clone.c:55` `int proc_group_of(int pid)`
- `port_group_pid` (function) `arch/common/clone.c:59` `long port_group_pid(void)`
- `port_thread_id` (function) `arch/common/clone.c:63` `long port_thread_id(void)`
- `port_parent_pid` (function) `arch/common/clone.c:67` `long port_parent_pid(void)`
- `port_clear_tid` (function) `arch/common/clone.c:73` `void port_clear_tid(unsigned long addr)`
- `port_exe_path` (function) `arch/common/clone.c:77` `const char *port_exe_path(void)`
- `clone_known` (function) `arch/common/clone.c:83` `static int clone_known(unsigned long flags)` -- Docstring: 1 for the three mixes a C library asks for: threads, vfork and * fork.
- `wait_borrower` (function) `arch/common/clone.c:91` `static void wait_borrower(int pid)` -- Docstring: Wait until a vfork child stops using our space.
- `port_clone` (function) `arch/common/clone.c:101` `long port_clone(const port_frame_t *f, unsigned long flags, unsigned long stack,
                ...`
- `exe_name` (function) `arch/common/clone.c:148` `static void exe_name(char *out, const char *name)` -- Docstring: Absolute name of a program, for /proc/self/exe.
- `port_program_begin` (function) `arch/common/clone.c:158` `void port_program_begin(const char *name)`
- `exec_load` (function) `arch/common/clone.c:169` `static long exec_load(const char *path, int argc, char **argv, char **envp, unsigned long *sp)` -- Docstring: Load the file into a new space.
- `port_exec` (function) `arch/common/clone.c:194` `long port_exec(port_frame_t *f, const char *path, int argc, char **argv, char **envp)`
- `has_children` (function) `arch/common/clone.c:228` `static int has_children(long pid)`
- `idle` (function) `arch/common/clone.c:238` `static void idle(void)` -- Docstring: Nothing else to do: let the others run, or sleep to the next * interrupt when there are none.
- `port_waitid_match` (function) `arch/common/clone.c:245` `static int port_waitid_match(int pid, int idtype, long id)` -- Docstring: Nothing else to do: let the others run, or sleep to the next * interrupt when there are none. static void...
- `port_waitid_has_child` (function) `arch/common/clone.c:256` `static int port_waitid_has_child(int idtype, long id, int options)` -- } /** Docstring: Whether child pid matches waitid's idtype/id filter. static int port_waitid_match(int pid, int...
- `port_waitid` (function) `arch/common/clone.c:269` `long port_waitid(int idtype, long id, int options, int *pid_out,
                 int *code_out, ...`
- `port_wait4` (function) `arch/common/clone.c:301` `long port_wait4(long pid, int *status, long options)`
- `port_kill` (function) `arch/common/clone.c:316` `long port_kill(long pid, long sig)`
- `futex_sleep` (function) `arch/common/clone.c:332` `static long futex_sleep(unsigned long addr, unsigned long deadline)` -- Docstring: Sleep until woken, the time is up or the program is ended (yield * does not return then).
- `port_futex` (function) `arch/common/clone.c:352` `long port_futex(const unsigned long *a)` -- Docstring: futex(addr, op, value, timeout, -, mask).

## arch/common/devices.c
Depends on: `arch/common/port.h`, `headers/arch/hal_io.h`, `headers/driver.h`, `headers/drivers/kbd.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_mmio.h`, `headers/fdt.h`, `headers/settings.h`, `headers/vga_fb.h`
- `vblk_init` (function) `arch/common/devices.c:37` `int vblk_init(void)`
- `vblk_present` (function) `arch/common/devices.c:57` `int vblk_present(void)`
- `vblk_sectors` (function) `arch/common/devices.c:61` `unsigned long vblk_sectors(void)`
- `blk_request` (function) `arch/common/devices.c:67` `static int blk_request(unsigned type, unsigned long lba, void *buf, unsigned long bytes)` -- Docstring: One request: header, optional data, status byte.
- `blk_range_ok` (function) `arch/common/devices.c:108` `static int blk_range_ok(unsigned lba, unsigned count, const void *buf)`
- `vblk_read_sectors` (function) `arch/common/devices.c:112` `int vblk_read_sectors(unsigned lba, unsigned count, void *buf)`
- `vblk_write_sectors` (function) `arch/common/devices.c:117` `int vblk_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `ops_read` (function) `arch/common/devices.c:124` `static int ops_read(device_t *dev, unsigned lba, unsigned count, void *buf)`
- `ops_write` (function) `arch/common/devices.c:129` `static int ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf)`
- `ops_total` (function) `arch/common/devices.c:134` `static unsigned ops_total(device_t *dev)`
- `ops_present` (function) `arch/common/devices.c:139` `static int ops_present(device_t *dev)`
- `vblk_register_device` (function) `arch/common/devices.c:147` `void vblk_register_device(void)`
- `port_input_init` (function) `arch/common/devices.c:183` `int port_input_init(void)`
- `input_key` (function) `arch/common/devices.c:205` `static void input_key(unsigned code, int value)`
- `input_event` (function) `arch/common/devices.c:225` `static void input_event(const input_event_t *e)`
- `port_input_poll` (function) `arch/common/devices.c:240` `void port_input_poll(void)`
- `fwcfg_dma` (function) `arch/common/devices.c:291` `static int fwcfg_dma(unsigned control, void *buf, unsigned len)` -- } fwcfg_file_t; typedef struct { unsigned long addr; unsigned fourcc; unsigned flags; unsigned width; unsigned...
- `fwcfg_find` (function) `arch/common/devices.c:311` `static unsigned fwcfg_find(const char *name)` -- cmd.address = __builtin_bswap64((unsigned long)buf); hal_mmio_mb(); hal_mmio_write64((volatile unsigned long long...
- `port_display_init` (function) `arch/common/devices.c:326` `int port_display_init(int width, int height)`
- `virtio_entropy` (function) `arch/common/devices.c:363` `static unsigned virtio_entropy(const unsigned char **data)` -- Docstring: Ask the virtio entropy device for up to RNG_BYTES.
- `port_entropy` (function) `arch/common/devices.c:394` `int port_entropy(void *out, unsigned long len)`

## arch/common/libc/stdlib.h
Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/bx3dedit/bx3dedit.c`, `progs/bxplay/bxplay.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_event.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/d_net.c`, `progs/doomgeneric/doomgeneric.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_sound.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/i_video.c`, `progs/doomgeneric/info.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_fixed.c`, `progs/doomgeneric/m_menu.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/p_enemy.c`, `progs/doomgeneric/p_map.c`, `progs/doomgeneric/p_maputl.c`, `progs/doomgeneric/p_saveg.c`, `progs/doomgeneric/p_spec.c`, `progs/doomgeneric/r_main.c`, `progs/doomgeneric/r_plane.c`, `progs/doomgeneric/r_segs.c`, `progs/doomgeneric/r_things.c`, `progs/doomgeneric/s_sound.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/sounds.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/platform_minios.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/minios_png.h`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/port/portproc.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/settings/settings.c`, `progs/src/bsdsec.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxsys.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_dhcp.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fdt.c`, `tests/test_minios_png.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_vma.c`, `tests/test_xhci.c`, `tls_test.c`
- `malloc` (function) `arch/common/libc/stdlib.h:5` `void *malloc(size_t n);` -- /** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef PORT_LIBC_STDLIB_H define...
- `calloc` (function) `arch/common/libc/stdlib.h:6` `void *calloc(size_t n, size_t size);`
- `realloc` (function) `arch/common/libc/stdlib.h:7` `void *realloc(void *p, size_t n);`
- `free` (function) `arch/common/libc/stdlib.h:8` `void free(void *p);`
- `abort` (function) `arch/common/libc/stdlib.h:9` `void abort(void);`
- `abs` (function) `arch/common/libc/stdlib.h:10` `int abs(int v);`

## arch/common/libc/string.h
Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/bx3dedit/bx3dedit.c`, `progs/bxplay/bxplay.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/doomgeneric_soso.c`, `progs/doomgeneric/doomgeneric_sosox.c`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/doomgeneric/f_wipe.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_endoom.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_cheat.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/v_video.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/media_unavailable.c`, `progs/freedomui/platform_minios.c`, `progs/freedomui/ps2_keymap.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/nuklear/nuklear_minios.c`, `progs/nuklear/nuklear_theme.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/port/portproc.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/settings/settings.c`, `progs/src/apsse.c`, `progs/src/bsdsec.c`, `progs/src/cvmfmt.c`, `progs/src/freedom.c`, `progs/src/freedom_wl.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpair.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxsys.c`, `progs/src/lxtls.c`, `progs/src/opl3.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_acpi.c`, `tests/test_arena.c`, `tests/test_blur.c`, `tests/test_dhcp.c`, `tests/test_driver.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fault.c`, `tests/test_fdt.c`, `tests/test_file_assoc.c`, `tests/test_freedomui.c`, `tests/test_httpd.c`, `tests/test_ldso.c`, `tests/test_leakcheck.c`, `tests/test_minios_png.c`, `tests/test_paint.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_ps2_keymap.c`, `tests/test_sanitize.c`, `tests/test_seccomp_bpf.c`, `tests/test_select_map.c`, `tests/test_settings.c`, `tests/test_sign.c`, `tests/test_startmenu.c`, `tests/test_theme.c`, `tests/test_tty.c`, `tests/test_usbhid.c`, `tests/test_vedit_build.c`, `tests/test_wl.c`, `tests/test_xhci.c`, `tls_test.c`
- `memcpy` (function) `arch/common/libc/string.h:5` `void *memcpy(void *dst, const void *src, size_t n);` -- /** Docstring: Memory and string functions the kernel provides (kernel/string.c). ifndef PORT_LIBC_STRING_H define...
- `memmove` (function) `arch/common/libc/string.h:6` `void *memmove(void *dst, const void *src, size_t n);`
- `memset` (function) `arch/common/libc/string.h:7` `void *memset(void *dst, int c, size_t n);`
- `memcmp` (function) `arch/common/libc/string.h:8` `int memcmp(const void *a, const void *b, size_t n);`
- `strlen` (function) `arch/common/libc/string.h:9` `size_t strlen(const char *s);`

## arch/common/linux_sys.c
Depends on: `arch/common/task.h`, `arch/common/user.h`, `headers/ktime.h`, `headers/minifs.h`, `headers/net.h`, `headers/pledge.h`, `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/select_map.h`, `headers/syscalls_desktop.h`, `headers/tty.h`, `headers/vga_fb.h`
- `is_socket` (function) `arch/common/linux_sys.c:139` `static int is_socket(long fd)`
- `socket_mine` (function) `arch/common/linux_sys.c:144` `static int socket_mine(long fd)` -- Docstring: Tables that hold each socket: the network layer numbers sockets * for the whole machine. static unsigned...
- `socket_take` (function) `arch/common/linux_sys.c:148` `static long socket_take(long fd)`
- `socket_drop` (function) `arch/common/linux_sys.c:156` `static long socket_drop(files_t *files, long fd)`
- `fd_slot` (function) `arch/common/linux_sys.c:166` `static ufd_t *fd_slot(long fd)`
- `file_release` (function) `arch/common/linux_sys.c:170` `static void file_release(KFILE *f)`
- `kfd_get` (function) `arch/common/linux_sys.c:179` `KFILE *kfd_get(int fd)` -- static ufd_t *fd_slot(long fd) { return fd >= 0 && fd < UFD_MAX && ufd[fd].used ? &ufd[fd] : 0; } static void...
- `kfd_same_file` (function) `arch/common/linux_sys.c:187` `int kfd_same_file(int fd, KFILE *f)` -- static long fd_lowest(long from); static long stat_path(const char *resolved, unsigned char *st); static long...
- `kfd_claim_file` (function) `arch/common/linux_sys.c:194` `long kfd_claim_file(KFILE *f, int cloexec)` -- Docstring: Install a kernel-created description (epoll, pidfd) as a * descriptor, honoring close-on-exec.
- `fd_lowest` (function) `arch/common/linux_sys.c:204` `static long fd_lowest(long from)`
- `slot_close` (function) `arch/common/linux_sys.c:211` `static void slot_close(ufd_t *u)`
- `fd_close` (function) `arch/common/linux_sys.c:217` `static long fd_close(long fd)`
- `files_clear` (function) `arch/common/linux_sys.c:225` `static void files_clear(files_t *files)`
- `port_files_new` (function) `arch/common/linux_sys.c:232` `int port_files_new(int pid)`
- `port_files_fork` (function) `arch/common/linux_sys.c:239` `int port_files_fork(int pid)`
- `port_files_share` (function) `arch/common/linux_sys.c:254` `void port_files_share(int pid)`
- `port_files_drop` (function) `arch/common/linux_sys.c:259` `void port_files_drop(int pid)`
- `port_files_exec` (function) `arch/common/linux_sys.c:272` `void port_files_exec(void)`
- `fd_share` (function) `arch/common/linux_sys.c:281` `static long fd_share(long from, long to)` -- for (i = 0; i < SOCKETS; i++) if (files->socket[i]) socket_drop(files, NET_FD_BASE + i); if (files != &shell_files)...
- `fd_dup_from` (function) `arch/common/linux_sys.c:293` `static long fd_dup_from(long fd, long lowest)`
- `port_syscall_start` (function) `arch/common/linux_sys.c:303` `void port_syscall_start(int terminal)` -- Docstring: A foreground program starts with the terminal as a Linux login leaves it: line editing, echo and Ctrl+C.
- `port_syscall_finish` (function) `arch/common/linux_sys.c:314` `void port_syscall_finish(int terminal)`
- `user_write_ok` (function) `arch/common/linux_sys.c:325` `static int user_write_ok(unsigned long p, unsigned long len)` -- tty_reset_input(&console_tty); } void port_syscall_finish(int terminal) { file_release(held[current_pid])...
- `port_user_out_ok` (function) `arch/common/linux_sys.c:329` `int port_user_out_ok(unsigned long p, unsigned long len)`
- `at_join` (function) `arch/common/linux_sys.c:334` `static long at_join(long dirfd, long upath, char *out)` -- tty_set_attrs(&console_tty, saved_tty); tty_reset_input(&console_tty); } /** Docstring: Like user_range_ok, for...
- `at_resolve` (function) `arch/common/linux_sys.c:352` `static long at_resolve(long dirfd, long upath, char *out, unsigned want)` -- Docstring: The same, checked against what the program unveiled: want is * what the call is about to do to the path.
- `open_wants` (function) `arch/common/linux_sys.c:358` `static unsigned open_wants(long flags)` -- Docstring: The same, checked against what the program unveiled: want is * what the call is about to do to the path....
- `fd_install` (function) `arch/common/linux_sys.c:366` `static long fd_install(KFILE *f, long flags)` -- static long at_resolve(long dirfd, long upath, char *out, unsigned want) { long rc = at_join(dirfd, upath, out)...
- `open_resolved` (function) `arch/common/linux_sys.c:379` `static KFILE *open_resolved(const char *resolved, const char *mode)` -- Docstring: kfopen and friends take paths relative to the working * directory; a resolved name becomes absolute again...
- `sys_openat` (function) `arch/common/linux_sys.c:386` `static long sys_openat(long dirfd, long upath, long flags)`
- `sys_pipe2` (function) `arch/common/linux_sys.c:412` `static long sys_pipe2(long out, long flags)`
- `sys_eventfd2` (function) `arch/common/linux_sys.c:430` `static long sys_eventfd2(long start, long flags)`
- `file_wait` (function) `arch/common/linux_sys.c:442` `static long file_wait(KFILE *f, char *buf, long len, int writing)` -- } static long sys_eventfd2(long start, long flags) { KFILE *f; long fd; if (flags & ~(long)(O_CLOEXEC | O_NONBLOCK |...
- `fd_read` (function) `arch/common/linux_sys.c:452` `static long fd_read(long fd, char *buf, long len)`
- `fd_write` (function) `arch/common/linux_sys.c:465` `static long fd_write(long fd, const char *buf, long len)`
- `fd_vector` (function) `arch/common/linux_sys.c:482` `static long fd_vector(long fd, long uvec, long count, int writing)` -- if (len < 0) return E_INVAL; if (len == 0) return u ?
- `sys_pread64` (function) `arch/common/linux_sys.c:581` `static long sys_pread64(long fd, long buf, long len, long off)` -- unsigned long freeswap; unsigned short procs; unsigned short pad; unsigned long totalhigh; unsigned long freehigh...
- `sys_pwrite64` (function) `arch/common/linux_sys.c:593` `static long sys_pwrite64(long fd, long buf, long len, long off)` -- /** Docstring: pread64(67) without moving the file offset. static long sys_pread64(long fd, long buf, long len, long...
- `sys_ftruncate` (function) `arch/common/linux_sys.c:604` `static long sys_ftruncate(long fd, long len)` -- } /** Docstring: pwrite64(68) without moving the file offset. static long sys_pwrite64(long fd, long buf, long len...
- `port_statfs_fill` (function) `arch/common/linux_sys.c:614` `static void port_statfs_fill(struct port_statfs *fs, int minifs)` -- return kfile_pwrite(u->f, (const char *)buf, len, (unsigned long long)off); } /** Docstring: ftruncate(46) one open...
- `sys_statfs` (function) `arch/common/linux_sys.c:639` `static long sys_statfs(long upath, long out)`
- `sys_fstatfs` (function) `arch/common/linux_sys.c:654` `static long sys_fstatfs(long fd, long out)`
- `port_statx_from` (function) `arch/common/linux_sys.c:670` `static void port_statx_from(const unsigned char *st, struct port_statx *x,
                      ...` -- int minifs = 0; if (!user_write_ok((unsigned long)out, PORT_STATFS_BYTES)) return EFAULT; if (socket_mine(fd))...
- `sys_statx` (function) `arch/common/linux_sys.c:697` `static long sys_statx(long dirfd, long upath, long flags, long mask, long out)`
- `sys_fchownat` (function) `arch/common/linux_sys.c:733` `static long sys_fchownat(long dirfd, long upath, long uid, long gid,
                         lon...`
- `port_utimens_pick` (function) `arch/common/linux_sys.c:756` `static long port_utimens_pick(const struct port_timespec *ts, unsigned int cur,
                 ...`
- `sys_utimensat` (function) `arch/common/linux_sys.c:769` `static long sys_utimensat(long dirfd, long upath, long upts, long flags)`
- `sys_listxattr` (function) `arch/common/linux_sys.c:819` `static long sys_listxattr(long upath, long buf, long size)`
- `sys_faccessat2` (function) `arch/common/linux_sys.c:833` `static long sys_faccessat2(long dirfd, long upath, long mode, long flags)`
- `sys_copy_file_range` (function) `arch/common/linux_sys.c:845` `static long sys_copy_file_range(const unsigned long *a)` -- Docstring: copy_file_range(285) over two pinned KFILE descriptions, * rejecting overlapping ranges inside one file...
- `sys_fadvise64` (function) `arch/common/linux_sys.c:920` `static long sys_fadvise64(long fd, long off, long len, long advice)`
- `sys_mlock` (function) `arch/common/linux_sys.c:930` `static long sys_mlock(long addr, long len)`
- `sys_sigaltstack` (function) `arch/common/linux_sys.c:945` `static long sys_sigaltstack(long in, long out)`
- `port_rusage_fill` (function) `arch/common/linux_sys.c:977` `static void port_rusage_fill(unsigned long *ru, unsigned long ticks)` -- port_alt[current_pid].flags = 2; } else { if (ss.size < 2048 || !ss.sp || !user_range_ok(ss.sp, ss.size)) return...
- `sys_getrusage` (function) `arch/common/linux_sys.c:984` `static long sys_getrusage(long who, long out)`
- `sys_sysinfo` (function) `arch/common/linux_sys.c:1000` `static long sys_sysinfo(long out)`
- `sys_pidfd_open` (function) `arch/common/linux_sys.c:1018` `static long sys_pidfd_open(long pid, long flags)`
- `sys_pidfd_send_signal` (function) `arch/common/linux_sys.c:1035` `static long sys_pidfd_send_signal(long pfd, long sig, long info, long flags)`
- `sys_waitid` (function) `arch/common/linux_sys.c:1053` `static long sys_waitid(long idtype, long id, long out, long options)`
- `sys_restart_syscall` (function) `arch/common/linux_sys.c:1105` `static long sys_restart_syscall(void)`
- `sys_lseek` (function) `arch/common/linux_sys.c:1109` `static long sys_lseek(long fd, long off, long whence)`
- `stat_fill` (function) `arch/common/linux_sys.c:1123` `static void stat_fill(unsigned char *st, unsigned long ino, unsigned mode, unsigned uid,
        ...` -- static long sys_lseek(long fd, long off, long whence) { ufd_t *u = fd_slot(fd); if (!u) return E_BADF; if (!u->f ||...
- `stat_path` (function) `arch/common/linux_sys.c:1138` `static long stat_path(const char *resolved, unsigned char *st)`
- `sys_fstat` (function) `arch/common/linux_sys.c:1157` `static long sys_fstat(long fd, long out)`
- `sys_newfstatat` (function) `arch/common/linux_sys.c:1175` `static long sys_newfstatat(long dirfd, long upath, long out, long flags)`
- `sys_unlinkat` (function) `arch/common/linux_sys.c:1186` `static long sys_unlinkat(long dirfd, long upath, long flags)`
- `sys_mkdirat` (function) `arch/common/linux_sys.c:1207` `static long sys_mkdirat(long dirfd, long upath, long mode)`
- `sys_renameat` (function) `arch/common/linux_sys.c:1216` `static long sys_renameat(long from_dir, long from, long to_dir, long to)`
- `sys_chdir` (function) `arch/common/linux_sys.c:1223` `static long sys_chdir(long upath)`
- `sys_getcwd` (function) `arch/common/linux_sys.c:1238` `static long sys_getcwd(long buf, long size)`
- `sys_getdents64` (function) `arch/common/linux_sys.c:1246` `static long sys_getdents64(long fd, long buf, long cap)`
- `sys_ioctl` (function) `arch/common/linux_sys.c:1256` `static long sys_ioctl(long fd, long req, long arg)`
- `sys_fcntl` (function) `arch/common/linux_sys.c:1285` `static long sys_fcntl(long fd, long cmd, long arg)`
- `sys_mmap` (function) `arch/common/linux_sys.c:1312` `static long sys_mmap(long addr, long len, long prot, long flags, long fd, long off)` -- Docstring: Anonymous memory, or a private copy of a file's bytes: shared * file mappings do not exist here and are...
- `put_time` (function) `arch/common/linux_sys.c:1347` `static long put_time(long out, unsigned long us, unsigned long unit)`
- `sys_clock_gettime` (function) `arch/common/linux_sys.c:1354` `static long sys_clock_gettime(long clock, long out)`
- `sys_nanosleep` (function) `arch/common/linux_sys.c:1361` `static long sys_nanosleep(long ureq)` -- static long put_time(long out, unsigned long us, unsigned long unit) { unsigned long t[2] = { us / US_PER_S, (us %...
- `sys_uname` (function) `arch/common/linux_sys.c:1376` `static long sys_uname(long out)`
- `sys_getrandom` (function) `arch/common/linux_sys.c:1388` `static long sys_getrandom(long out, long len)` -- Docstring: Random bytes from hardware only.
- `native_present` (function) `arch/common/linux_sys.c:1396` `static long native_present(const unsigned long *a)` -- Docstring: Show the back buffer the program names.
- `spawn_args` (function) `arch/common/linux_sys.c:1413` `static char **spawn_args(long argc, unsigned long uargv)` -- Docstring: Copy a program's argument vector.
- `name_check` (function) `arch/common/linux_sys.c:1440` `static long name_check(const char *path, unsigned want)` -- Docstring: Run another program and wait for it: (path, output file or 0, * argc, argv).
- `native_spawn` (function) `arch/common/linux_sys.c:1445` `static long native_spawn(const unsigned long *a)`
- `exec_args` (function) `arch/common/linux_sys.c:1472` `static char **exec_args(unsigned long list, int *count)` -- Docstring: Copy a list that ends in a null pointer.
- `sys_execve` (function) `arch/common/linux_sys.c:1487` `static long sys_execve(port_frame_t *fr)`
- `sys_clone` (function) `arch/common/linux_sys.c:1505` `static long sys_clone(const port_frame_t *fr)`
- `sys_wait4` (function) `arch/common/linux_sys.c:1512` `static long sys_wait4(long pid, long out, long options)`
- `sys_setpgid` (function) `arch/common/linux_sys.c:1529` `static long sys_setpgid(long pid, long pgid)`
- `native_graphics` (function) `arch/common/linux_sys.c:1535` `static long native_graphics(long on)` -- Docstring: tkill and tgkill: a signal to one thread.
- `native_call` (function) `arch/common/linux_sys.c:1544` `static long native_call(long nr, const unsigned long *a)` -- int target = pid <= 1 ?
- `sys_prlimit` (function) `arch/common/linux_sys.c:1572` `static long sys_prlimit(long which, long fresh, long old)`
- `sys_close_range` (function) `arch/common/linux_sys.c:1588` `static long sys_close_range(unsigned long first, unsigned long last, long flags)`
- `sys_getaffinity` (function) `arch/common/linux_sys.c:1600` `static long sys_getaffinity(long size, long out)` -- } static long sys_close_range(unsigned long first, unsigned long last, long flags) { unsigned long fd; if (first >...
- `sys_readlinkat` (function) `arch/common/linux_sys.c:1609` `static long sys_readlinkat(long dirfd, long upath, long out, long cap)` -- } return 0; } /** Docstring: One processor. static long sys_getaffinity(long size, long out) { unsigned long mask =...
- `sys_pselect6` (function) `arch/common/linux_sys.c:1628` `static long sys_pselect6(const unsigned long *a)` -- Docstring: The shared code checks that the sets can be read; the answer is * written into them too.
- `kfd_poll_revents` (function) `arch/common/linux_sys.c:1638` `int kfd_poll_revents(int fd)` -- Docstring: The shared code checks that the sets can be read; the answer is * written into them too. static long...
- `sys_socket_call` (function) `arch/common/linux_sys.c:1650` `static long sys_socket_call(long nr, const unsigned long *a)`
- `port_syscall` (function) `arch/common/linux_sys.c:1699` `long port_syscall(port_frame_t *fr)`

## arch/common/main.c
Depends on: `arch/common/port.h`, `arch/common/user.h`, `headers/block.h`, `headers/fdt.h`, `headers/minifs.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/pcache.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/tty.h`, `headers/vga_fb.h`
- `console_echo` (function) `arch/common/main.c:30` `static void console_echo(int c)`
- `stop` (function) `arch/common/main.c:34` `static void stop(const char *why)`
- `port_main` (function) `arch/common/main.c:39` `void port_main(const void *fdt)`

## arch/common/memory.c
Depends on: `arch/common/user.h`, `headers/arch/machine.h`, `headers/fdt.h`
- `arch_ram_top` (function) `arch/common/memory.c:23` `unsigned long arch_ram_top(void)`
- `port_ram_bytes` (function) `arch/common/memory.c:27` `unsigned long port_ram_bytes(void)`
- `port_memory_init` (function) `arch/common/memory.c:31` `int port_memory_init(const void *fdt)`

## arch/common/net_mmio.c
Depends on: `arch/common/port.h`, `headers/drivers/virtio_mmio.h`, `headers/drivers/virtio_net.h`, `headers/fdt.h`, `headers/net.h`
- `vnet_init` (function) `arch/common/net_mmio.c:34` `int vnet_init(void)`
- `vnet_present` (function) `arch/common/net_mmio.c:62` `int vnet_present(void)`
- `tx_reap` (function) `arch/common/net_mmio.c:67` `static void tx_reap(void)` -- rx.desc[i].addr = (unsigned long)(rx_mem + i * NET_BUF_BYTES); rx.desc[i].len = NET_BUF_BYTES; rx.desc[i].flags =...
- `vnet_send` (function) `arch/common/net_mmio.c:72` `int vnet_send(const unsigned char *frame, unsigned len)`
- `vnet_poll` (function) `arch/common/net_mmio.c:101` `void vnet_poll(void)`
- `vnet_get_mac` (function) `arch/common/net_mmio.c:113` `void vnet_get_mac(unsigned char out[6])`
- `vnet_iobase` (function) `arch/common/net_mmio.c:117` `unsigned short vnet_iobase(void)`
- `vnet_counters` (function) `arch/common/net_mmio.c:121` `void vnet_counters(unsigned int *t, unsigned int *r)`
- `vnet_link_up` (function) `arch/common/net_mmio.c:126` `int vnet_link_up(void)`
- `net_time_ms` (function) `arch/common/net_mmio.c:132` `unsigned long net_time_ms(void)`

## arch/common/port.h
Depends on: `headers/arch/machine.h`
Imported by: `arch/common/clock.c`, `arch/common/devices.c`, `arch/common/main.c`, `arch/common/net_mmio.c`, `arch/common/user.h`
- `port_irq` (function) `arch/common/port.h:12` `void port_irq(port_frame_t *f);` -- Docstring: Interfaces between the shared part of the device-tree ports * (arch/common) and each port (arch/arm64...
- `port_tick` (function) `arch/common/port.h:14` `void port_tick(void);` -- Docstring: Interfaces between the shared part of the device-tree ports * (arch/common) and each port (arch/arm64...
- `port_tick_period` (function) `arch/common/port.h:16` `unsigned long port_tick_period(void);` -- (arch/common) and each port (arch/arm64, arch/riscv64). #ifndef PORT_H #define PORT_H #include "arch/machine.h" /**...
- `port_timer_hz` (function) `arch/common/port.h:18` `unsigned long port_timer_hz(void);` -- #define PORT_H #include "arch/machine.h" /** Docstring: Timer interrupts per second. #define PORT_TICK_HZ 100UL /**...
- `port_rtc_seconds` (function) `arch/common/port.h:20` `unsigned long port_rtc_seconds(void);` -- #include "arch/machine.h" /** Docstring: Timer interrupts per second. #define PORT_TICK_HZ 100UL /** Docstring...
- `port_firmware_stop` (function) `arch/common/port.h:22` `void port_firmware_stop(int restart);` -- /** Docstring: Timer interrupts per second. #define PORT_TICK_HZ 100UL /** Docstring: Interrupt dispatch (platform.c...
- `port_memory_init` (function) `arch/common/port.h:28` `int port_memory_init(const void *fdt);` -- void port_tick(void); /** Docstring: Counter steps between two ticks. unsigned long port_tick_period(void); /**...
- `port_mmu_on` (function) `arch/common/port.h:29` `void port_mmu_on(unsigned long table);`
- `port_ram_bytes` (function) `arch/common/port.h:31` `unsigned long port_ram_bytes(void);` -- /** Docstring: Rate of arch_cycle_counter. unsigned long port_timer_hz(void); /** Docstring: Seconds since 1970 from...
- `port_uart_init` (function) `arch/common/port.h:34` `void port_uart_init(void);` -- unsigned long port_rtc_seconds(void); /** Docstring: Ask the firmware to stop the machine or to restart it. void...
- `port_tick_start` (function) `arch/common/port.h:38` `int port_tick_start(void);` -- Docstring: Start the 100 Hz tick.
- `port_display_init` (function) `arch/common/port.h:42` `int port_display_init(int width, int height);` -- Docstring: Allocate a framebuffer and point the emulator's ramfb at it. * Returns 0 when the machine offers none.
- `port_input_init` (function) `arch/common/port.h:45` `int port_input_init(void);` -- Docstring: Allocate a framebuffer and point the emulator's ramfb at it. * Returns 0 when the machine offers none....
- `port_entropy` (function) `arch/common/port.h:48` `int port_entropy(void *out, unsigned long len);` -- Docstring: Fill out from a hardware random source: the processor's or a * virtio entropy device.
- `port_input_poll` (function) `arch/common/port.h:50` `void port_input_poll(void);` -- Docstring: Fill out from a hardware random source: the processor's or a * virtio entropy device.

## arch/common/process.c
Depends on: `arch/common/user.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/spawn.h`
- `vga_gfx_ran_set` (function) `arch/common/process.c:20` `void vga_gfx_ran_set(int on)`
- `sched_idle_on_kernel_cr3` (function) `arch/common/process.c:33` `int sched_idle_on_kernel_cr3(int cpu)`
- `syscall_frame_current` (function) `arch/common/process.c:38` `const syscall_frame_t *syscall_frame_current(void)`
- `elf_load` (function) `arch/common/process.c:42` `void *elf_load(void *data, unsigned size, void **base_out)`
- `elf_wants_process` (function) `arch/common/process.c:49` `int elf_wants_process(const void *data, unsigned size)`
- `k_run_rel` (function) `arch/common/process.c:54` `int k_run_rel(prog_entry_t entry, int argc, char **argv)`
- `signal_pending_current` (function) `arch/common/process.c:59` `int signal_pending_current(void)`
- `kexit` (function) `arch/common/process.c:63` `void kexit(int code)`
- `do_proc_exit` (function) `arch/common/process.c:69` `long do_proc_exit(long code)` -- Docstring: Called by a seccomp filter to end its program. code is a negated * signal.
- `do_group_exit` (function) `arch/common/process.c:73` `void do_group_exit(int code)`
- `kfd_override` (function) `arch/common/process.c:77` `KFILE *kfd_override(int fd, KFILE *f)`
- `kfd_put` (function) `arch/common/process.c:82` `void kfd_put(KFILE *f)`
- `signal_blocked_set` (function) `arch/common/process.c:86` `int signal_blocked_set(uint64_t mask, uint64_t *oldmask)`
- `syscall_trace_set` (function) `arch/common/process.c:92` `void syscall_trace_set(int on)`
- `syscall_trace_verbose_set` (function) `arch/common/process.c:93` `void syscall_trace_verbose_set(int on)`
- `syscall_trace_enabled` (function) `arch/common/process.c:94` `long syscall_trace_enabled(void)`
- `syscall_trace_verbose_enabled` (function) `arch/common/process.c:95` `long syscall_trace_verbose_enabled(void)`
- `syscall_trace_shown` (function) `arch/common/process.c:96` `unsigned long syscall_trace_shown(void)`
- `tlb_shootdown_count` (function) `arch/common/process.c:97` `unsigned long tlb_shootdown_count(void)`
- `tlb_shootdown_timeouts` (function) `arch/common/process.c:98` `unsigned long tlb_shootdown_timeouts(void)`
- `not_here` (function) `arch/common/process.c:100` `static void not_here(const char *what)`
- `sc_record_dump` (function) `arch/common/process.c:104` `void sc_record_dump(int pid)`
- `schedtop_report` (function) `arch/common/process.c:105` `void schedtop_report(void)`
- `kstack_report` (function) `arch/common/process.c:106` `void kstack_report(void)`
- `irqstat_report` (function) `arch/common/process.c:107` `void irqstat_report(void)`
- `gdb_regs_report` (function) `arch/common/process.c:108` `void gdb_regs_report(int pid)`
- `gdb_dump_report` (function) `arch/common/process.c:109` `void gdb_dump_report(unsigned long addr, unsigned long len)`
- `bootlog_report` (function) `arch/common/process.c:110` `void bootlog_report(void)`
- `acpi_report` (function) `arch/common/process.c:111` `void acpi_report(void)`
- `tls_free_fd` (function) `arch/common/process.c:114` `void tls_free_fd(int fd)` -- static void not_here(const char *what) { kprintf("%s: not available on " ARCH_NAME "\n", what); } void...

## arch/common/ramdisk.S
- `port_ramdisk` (function) `arch/common/ramdisk.S:7`
- `port_ramdisk_end` (function) `arch/common/ramdisk.S:9`

## arch/common/task.c
Depends on: `arch/common/task.h`, `headers/drivers/kbd.h`, `headers/ksignal.h`, `headers/ktime.h`, `headers/pledge.h`, `headers/proc_sec.h`, `headers/spawn.h`, `headers/tty.h`, `headers/vga_fb.h`
- `vga_mode_set` (function) `arch/common/task.c:37` `void vga_mode_set(int on)`
- `vga_mode_is_active` (function) `arch/common/task.c:38` `int vga_mode_is_active(void)`
- `port_alive` (function) `arch/common/task.c:40` `int port_alive(int pid)`
- `port_graphics_mine` (function) `arch/common/task.c:45` `int port_graphics_mine(void)` -- #define SHELL_NAME "shell" task_t port_tasks[MAX_PROCS]; #define tasks port_tasks static int graphics_on...
- `port_graphics_claim` (function) `arch/common/task.c:49` `int port_graphics_claim(void)`
- `port_graphics_release` (function) `arch/common/task.c:61` `void port_graphics_release(void)`
- `port_tasks_init` (function) `arch/common/task.c:76` `void port_tasks_init(void)`
- `proc_get` (function) `arch/common/task.c:88` `proc_t *proc_get(int pid)`
- `wake_due` (function) `arch/common/task.c:94` `static void wake_due(void)` -- tasks[i].graphics_from = -1; } procs[0].state = PROC_RUNNING; procs[0].parent_pid = -1; kstrcpy(procs[0].name...
- `next_ready` (function) `arch/common/task.c:104` `static int next_ready(void)`
- `port_task_alone` (function) `arch/common/task.c:114` `int port_task_alone(void)`
- `yield` (function) `arch/common/task.c:120` `void yield(void)` -- Docstring: Give the others a turn.
- `schedule` (function) `arch/common/task.c:150` `void schedule(void)`
- `port_desktop_turn` (function) `arch/common/task.c:154` `void port_desktop_turn(void)`
- `idle_rest` (function) `arch/common/task.c:165` `int idle_rest(int (*pending)(void))` -- Docstring: Turn waiting kernel loops into turns for others.
- `arch_wait` (function) `arch/common/task.c:171` `void arch_wait(void)`
- `port_group_others` (function) `arch/common/task.c:181` `int port_group_others(void)`
- `port_end_group` (function) `arch/common/task.c:188` `void port_end_group(int group, int code, int exited)`
- `port_user_exit` (function) `arch/common/task.c:198` `void port_user_exit(int code)`
- `port_task_exit` (function) `arch/common/task.c:204` `void port_task_exit(int code, int whole_program)`
- `port_futex_wake` (function) `arch/common/task.c:211` `int port_futex_wake(unsigned long addr, int most)`
- `interrupt_waiting` (function) `arch/common/task.c:228` `static int interrupt_waiting(void)` -- Docstring: 1 when Ctrl+C is waiting for the program of this task, taken * from the keyboard.
- `end_foreground` (function) `arch/common/task.c:238` `static void end_foreground(int code)` -- Docstring: 1 when Ctrl+C is waiting for the program of this task, taken * from the keyboard. static int...
- `port_check_interrupt` (function) `arch/common/task.c:245` `void port_check_interrupt(void)`
- `port_terminal_signal` (function) `arch/common/task.c:252` `void port_terminal_signal(int group, int sig)`
- `thread_gone` (function) `arch/common/task.c:259` `static void thread_gone(task_t *t)` -- void port_check_interrupt(void) { port_desktop_turn(); if (!tasks[current_pid].in_program || !interrupt_waiting())...
- `group_finish` (function) `arch/common/task.c:269` `static int group_finish(int code)` -- Docstring: End of a program's first thread: wait for the others, then let * go of the window and the children.
- `port_program_end` (function) `arch/common/task.c:293` `int port_program_end(int code)`
- `port_cwd_changed` (function) `arch/common/task.c:304` `void port_cwd_changed(void)`
- `port_task_first` (function) `arch/common/task.c:313` `void port_task_first(void)` -- Docstring: First thing a new task's kernel stack runs.
- `slot_free` (function) `arch/common/task.c:352` `static void slot_free(int pid)`
- `bury` (function) `arch/common/task.c:360` `static void bury(void)` -- } } procs[me].state = PROC_ZOMBIE; for (;;) yield(); } static void slot_free(int pid) { proc_sec_release(pid)...
- `port_slot_new` (function) `arch/common/task.c:367` `int port_slot_new(const char *name)`
- `port_slot_cancel` (function) `arch/common/task.c:402` `void port_slot_cancel(int pid)`
- `port_slot_start` (function) `arch/common/task.c:408` `void port_slot_start(int pid)`
- `proc_spawn_elf` (function) `arch/common/task.c:412` `int proc_spawn_elf(const char *name, void *data, unsigned size, int argc, char **argv)`
- `port_reap` (function) `arch/common/task.c:441` `int port_reap(int pid, int forked, int *code, int *exited)`
- `shell_nchildren` (function) `arch/common/task.c:455` `int shell_nchildren(void)`
- `shell_reap_nb` (function) `arch/common/task.c:464` `int shell_reap_nb(int *pid_out, int *code_out)`
- `shell_reap_one` (function) `arch/common/task.c:472` `int shell_reap_one(int pid, int *code_out)`
- `end_task` (function) `arch/common/task.c:480` `static int end_task(int pid, int code)` -- if (pid < 0) return 0; if (pid_out) *pid_out = pid; if (code_out) *code_out = code; return 1; } int...
- `do_kill` (function) `arch/common/task.c:487` `int do_kill(int pid)`
- `do_setpgid` (function) `arch/common/task.c:491` `int do_setpgid(int pid, int pgid)`
- `signal_send_pgrp` (function) `arch/common/task.c:499` `int signal_send_pgrp(int pgid, int sig)` -- Docstring: Only signals that end a program exist here; stopping one does * not.
- `port_task_has_terminal` (function) `arch/common/task.c:509` `int port_task_has_terminal(void)`
- `port_task_wait` (function) `arch/common/task.c:517` `int port_task_wait(int pid, const char *redirect)` -- Docstring: Wait for a child, its output going to a file when redirect names one.
- `spawn_execute` (function) `arch/common/task.c:544` `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data,
              ...` -- end_task(pid, UEXIT_INTERRUPT); } else if (!(graphics_on && graphics_pid == pid) && console_peek() == KEY_CTRL_C) {...
- `io_event_seq` (function) `arch/common/task.c:554` `unsigned io_event_seq(void)` -- Docstring: The naps of sched.h.
- `io_event_post` (function) `arch/common/task.c:558` `void io_event_post(void)`
- `io_event_nap` (function) `arch/common/task.c:560` `void io_event_nap(unsigned seq)`
- `tick_nap` (function) `arch/common/task.c:565` `void tick_nap(void)`
- `arch_proc_maps` (function) `arch/common/task.c:570` `unsigned arch_proc_maps(char *buf, unsigned cap)` -- } void io_event_post(void) {} void io_event_nap(unsigned seq) { (void)seq; yield(); } void tick_nap(void) { yield()...

## arch/common/task.h
Depends on: `arch/common/user.h`, `headers/sched.h`
Imported by: `arch/common/clone.c`, `arch/common/linux_sys.c`, `arch/common/task.c`
- `task_group` (function) `arch/common/task.h:56` `static inline int task_group(void)`
- `port_alive` (function) `arch/common/task.h:61` `int port_alive(int pid);` -- /** Docstring: Where to store the thread id at the start, and 0 at the end. unsigned long set_tid, clear_tid; /**...
- `port_slot_new` (function) `arch/common/task.h:65` `int port_slot_new(const char *name);` -- Docstring: Reserve a slot with a kernel stack that starts in port_task_first; space and descriptors are the caller's...
- `port_slot_cancel` (function) `arch/common/task.h:66` `void port_slot_cancel(int pid);`
- `port_slot_start` (function) `arch/common/task.h:67` `void port_slot_start(int pid);`
- `port_reap` (function) `arch/common/task.h:70` `int port_reap(int pid, int forked, int *code, int *exited);` -- Docstring: Collect an ended child of the current program: pid or -1 for * any; forked selects whose child it is. -1...
- `port_waitid` (function) `arch/common/task.h:73` `long port_waitid(int idtype, long id, int options, int *pid_out, int *code_out, int *exited_out, int *uid_out);` -- Docstring: waitid core for the ports: WNOWAIT peek, P_PID/P_PGID/P_ALL, * and exited-only reporting (the ports have...
- `port_end_group` (function) `arch/common/task.h:76` `void port_end_group(int group, int code, int exited);` -- Docstring: waitid core for the ports: WNOWAIT peek, P_PID/P_PGID/P_ALL, * and exited-only reporting (the ports have...
- `port_futex_wake` (function) `arch/common/task.h:78` `int port_futex_wake(unsigned long addr, int most);` -- Docstring: waitid core for the ports: WNOWAIT peek, P_PID/P_PGID/P_ALL, * and exited-only reporting (the ports have...
- `port_group_others` (function) `arch/common/task.h:80` `int port_group_others(void);` -- Docstring: waitid core for the ports: WNOWAIT peek, P_PID/P_PGID/P_ALL, * and exited-only reporting (the ports have...

## arch/common/user.c
Depends on: `arch/common/user.h`, `headers/arch/machine.h`, `headers/drivers/kbd.h`, `headers/randmix.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/tty.h`, `headers/vga_fb.h`
- `low_slot` (function) `arch/common/user.c:63` `static int low_slot(unsigned long va)` -- #define ARGV_COUNT_MAX 1024 #define AUX_PAIRS 15 #define E_NOMEM (-12) #define E_ACCES (-13) #define E_INVAL (-22)...
- `space_tables` (function) `arch/common/user.c:101` `static void space_tables(uspace_t *sp, unsigned long *l1)` -- int refs; struct { unsigned long entry, phdr; unsigned phnum; int loaded; } image; } __attribute__((aligned(4096)))...
- `port_user_tables` (function) `arch/common/user.c:111` `void port_user_tables(unsigned long *l1)`
- `port_space_shell` (function) `arch/common/user.c:116` `uspace_t *port_space_shell(void)`
- `port_space_new` (function) `arch/common/user.c:120` `uspace_t *port_space_new(void)`
- `port_space_share` (function) `arch/common/user.c:130` `uspace_t *port_space_share(uspace_t *sp)`
- `port_space_current` (function) `arch/common/user.c:135` `uspace_t *port_space_current(void)`
- `port_space_use` (function) `arch/common/user.c:141` `void port_space_use(uspace_t *sp)` -- Docstring: Spaces carry no hardware tag, so a change drops every cached * translation.
- `in_window` (function) `arch/common/user.c:147` `static int in_window(unsigned long start, unsigned long end)`
- `pte_of` (function) `arch/common/user.c:154` `static unsigned long *pte_of(unsigned long va, int create)` -- translation.
- `page_entry` (function) `arch/common/user.c:170` `static unsigned long page_entry(unsigned long pa, unsigned prot)`
- `region_at` (function) `arch/common/user.c:174` `static uregion_t *region_at(unsigned long va)`
- `page_at` (function) `arch/common/user.c:183` `static unsigned char *page_at(unsigned long va, unsigned prot)` -- Docstring: Give va a page if its range allows one.
- `page_drop` (function) `arch/common/user.c:196` `static void page_drop(unsigned long va)`
- `region_add` (function) `arch/common/user.c:206` `static int region_add(unsigned long start, unsigned long end, unsigned prot)`
- `regions_split` (function) `arch/common/user.c:217` `static int regions_split(unsigned long start, unsigned long end)` -- Docstring: Cut the ranges at both ends of [start, end), so that every * range is inside or outside it.
- `data_allowed` (function) `arch/common/user.c:232` `static int data_allowed(unsigned long more)` -- unsigned long cut[2]; int k; cut[0] = start; cut[1] = end; for (k = 0; k < 2; k++) { uregion_t *r =...
- `port_user_data_max` (function) `arch/common/user.c:244` `void port_user_data_max(unsigned long bytes)`
- `range_free` (function) `arch/common/user.c:248` `static int range_free(unsigned long start, unsigned long end)`
- `port_user_unmap` (function) `arch/common/user.c:255` `long port_user_unmap(unsigned long addr, unsigned long len)`
- `port_user_map` (function) `arch/common/user.c:271` `long port_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed)`
- `port_user_protect` (function) `arch/common/user.c:294` `long port_user_protect(unsigned long addr, unsigned long len, unsigned prot)`
- `port_user_mark_file` (function) `arch/common/user.c:318` `void port_user_mark_file(unsigned long addr)`
- `port_user_discard` (function) `arch/common/user.c:325` `long port_user_discard(unsigned long addr, unsigned long len)` -- Docstring: MADV_DONTNEED: anonymous pages are zero again when next touched. * Pages with a file's or the program's...
- `port_user_brk` (function) `arch/common/user.c:336` `long port_user_brk(unsigned long end)`
- `port_user_poke` (function) `arch/common/user.c:349` `int port_user_poke(unsigned long va, const void *src, unsigned long len)`
- `user_range_ok` (function) `arch/common/user.c:369` `int user_range_ok(unsigned long p, unsigned long len)` -- Docstring: Validate a range handed to the kernel and give it pages, so the * kernel's own reads cannot fault.
- `port_user_writable` (function) `arch/common/user.c:379` `int port_user_writable(unsigned long p, unsigned long len)`
- `user_str_ok` (function) `arch/common/user.c:388` `int user_str_ok(unsigned long p, unsigned long maxlen)`
- `space_free` (function) `arch/common/user.c:398` `static void space_free(void)` -- } return 1; } int user_str_ok(unsigned long p, unsigned long maxlen) { unsigned long i; for (i = 0; i < maxlen; i++)...
- `copy_pages` (function) `arch/common/user.c:417` `static int copy_pages(unsigned long *to, const unsigned long *from)` -- Docstring: Copy the pages one last-level table maps.
- `copy_tables` (function) `arch/common/user.c:435` `static int copy_tables(unsigned long *to, const unsigned long *from, int low)`
- `port_space_fork` (function) `arch/common/user.c:449` `uspace_t *port_space_fork(void)`
- `port_space_empty_shell` (function) `arch/common/user.c:466` `void port_space_empty_shell(void)`
- `port_space_delete` (function) `arch/common/user.c:473` `void port_space_delete(uspace_t *sp)`
- `load_refuse` (function) `arch/common/user.c:482` `static void *load_refuse(const char *why)`
- `load_segment` (function) `arch/common/user.c:490` `static int load_segment(const unsigned char *data, unsigned size, const Elf64_Phdr *ph,
         ...` -- Docstring: Map one PT_LOAD segment.
- `map_surfaces` (function) `arch/common/user.c:510` `static int map_surfaces(void)` -- Docstring: Drawing buffers at their ABI addresses, and the screen between * them for reading.
- `load_exec_elf` (function) `arch/common/user.c:525` `void *load_exec_elf(void *data, unsigned size)`
- `push_string` (function) `arch/common/user.c:567` `static unsigned long push_string(unsigned long *sp, const char *s)` -- Docstring: Push a string; returns its address in the program, 0 when the * argument area is full.
- `build_stack` (function) `arch/common/user.c:576` `static unsigned long build_stack(int argc, char **argv, int nenv, const char *const *env)` -- Docstring: Linux process entry stack: argc, argv, environment, auxiliary * vector.
- `port_user_stack` (function) `arch/common/user.c:613` `unsigned long port_user_stack(int argc, char **argv, char **envp)`
- `k_exec_user` (function) `arch/common/user.c:628` `int k_exec_user(void *entry, int argc, char **argv)`
- `port_user_owns` (function) `arch/common/user.c:652` `int port_user_owns(unsigned long va)`
- `port_user_fault` (function) `arch/common/user.c:656` `void port_user_fault(const port_frame_t *f, unsigned long cause, unsigned long addr, int code)`
- `port_user_call` (function) `arch/common/user.c:661` `void port_user_call(port_frame_t *f)`
- `port_user_touch` (function) `arch/common/user.c:668` `void port_user_touch(port_frame_t *f, unsigned long cause, unsigned long addr, unsigned need)`
- `port_user_irq` (function) `arch/common/user.c:679` `void port_user_irq(port_frame_t *f)` -- Docstring: Interrupt from a program.


Next: [API_p2.md](API_p2.md)
