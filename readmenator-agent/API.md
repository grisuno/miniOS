# API (page 1 of 25)
Pages: [API.md](API.md), [API_p2.md](API_p2.md), [API_p3.md](API_p3.md), [API_p4.md](API_p4.md), [API_p5.md](API_p5.md), [API_p6.md](API_p6.md), [API_p7.md](API_p7.md), [API_p8.md](API_p8.md), [API_p9.md](API_p9.md), [API_p10.md](API_p10.md), [API_p11.md](API_p11.md), [API_p12.md](API_p12.md), [API_p13.md](API_p13.md), [API_p14.md](API_p14.md), [API_p15.md](API_p15.md), [API_p16.md](API_p16.md), [API_p17.md](API_p17.md), [API_p18.md](API_p18.md), [API_p19.md](API_p19.md), [API_p20.md](API_p20.md), [API_p21.md](API_p21.md), [API_p22.md](API_p22.md), [API_p23.md](API_p23.md), [API_p24.md](API_p24.md), [API_p25.md](API_p25.md)

## arch/arm64/absent.c
Depends on: `headers/drivers/ahci.h`, `headers/drivers/bochs_vbe.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/usbhid.h`, `headers/drivers/xhci.h`, `headers/ide.h`, `headers/net.h`, `headers/pcm2.h`, `headers/sb16.h`
- `ide_init` (function) `arch/arm64/absent.c:22` `void ide_init(void)`
- `ide_total_sectors` (function) `arch/arm64/absent.c:23` `unsigned int ide_total_sectors(void)`
- `ide_read_sectors` (function) `arch/arm64/absent.c:24` `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)`
- `ide_write_sectors` (function) `arch/arm64/absent.c:28` `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)`
- `ahci_init` (function) `arch/arm64/absent.c:33` `int ahci_init(void)`
- `ahci_present` (function) `arch/arm64/absent.c:34` `int ahci_present(void)`
- `ahci_port` (function) `arch/arm64/absent.c:35` `int ahci_port(void)`
- `ahci_version` (function) `arch/arm64/absent.c:36` `unsigned ahci_version(void)`
- `ahci_ports_implemented` (function) `arch/arm64/absent.c:37` `unsigned ahci_ports_implemented(void)`
- `ahci_note` (function) `arch/arm64/absent.c:38` `const char *ahci_note(void)`
- `ahci_sectors` (function) `arch/arm64/absent.c:39` `unsigned long ahci_sectors(void)`
- `ahci_register_device` (function) `arch/arm64/absent.c:40` `void ahci_register_device(void)`
- `ahci_read_sectors` (function) `arch/arm64/absent.c:41` `int ahci_read_sectors(unsigned lba, unsigned count, void *buf)`
- `ahci_write_sectors` (function) `arch/arm64/absent.c:45` `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `nvme_init` (function) `arch/arm64/absent.c:50` `int nvme_init(void)`
- `nvme_present` (function) `arch/arm64/absent.c:51` `int nvme_present(void)`
- `nvme_version` (function) `arch/arm64/absent.c:52` `unsigned nvme_version(void)`
- `nvme_note` (function) `arch/arm64/absent.c:53` `const char *nvme_note(void)`
- `nvme_sectors` (function) `arch/arm64/absent.c:54` `unsigned long nvme_sectors(void)`
- `nvme_register_device` (function) `arch/arm64/absent.c:55` `void nvme_register_device(void)`
- `nvme_read_sectors` (function) `arch/arm64/absent.c:56` `int nvme_read_sectors(unsigned lba, unsigned count, void *buf)`
- `nvme_write_sectors` (function) `arch/arm64/absent.c:60` `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `ubk_init` (function) `arch/arm64/absent.c:65` `int ubk_init(void)`
- `ubk_present` (function) `arch/arm64/absent.c:66` `int ubk_present(void)`
- `ubk_sectors` (function) `arch/arm64/absent.c:67` `unsigned long ubk_sectors(void)`
- `ubk_counters` (function) `arch/arm64/absent.c:68` `void ubk_counters(ubk_counters_t *out)`
- `usbhid_poll` (function) `arch/arm64/absent.c:70` `int usbhid_poll(void)`
- `usbhid_mouse_present` (function) `arch/arm64/absent.c:71` `int usbhid_mouse_present(void)`
- `usbhid_keyboard_present` (function) `arch/arm64/absent.c:72` `int usbhid_keyboard_present(void)`
- `usbhid_counters` (function) `arch/arm64/absent.c:73` `void usbhid_counters(usbhid_counters_t *out)`
- `xhc_poll` (function) `arch/arm64/absent.c:75` `int xhc_poll(void)`
- `xhc_device_count` (function) `arch/arm64/absent.c:76` `int xhc_device_count(void)`
- `xhc_probe_note` (function) `arch/arm64/absent.c:77` `const char *xhc_probe_note(void)`
- `xhc_counters` (function) `arch/arm64/absent.c:78` `void xhc_counters(xhc_counters_t *out)`
- `xhc_device_info` (function) `arch/arm64/absent.c:79` `int xhc_device_info(int index, xhc_dev_t *out)`
- `xhc_port_state` (function) `arch/arm64/absent.c:80` `int xhc_port_state(int port, xhc_port_t *out)`
- `xhc_info` (function) `arch/arm64/absent.c:81` `int xhc_info(unsigned *version, unsigned *slots, unsigned *ports, unsigned *ctx)`
- `bochs_vbe_set` (function) `arch/arm64/absent.c:89` `int bochs_vbe_set(int w, int h, int *pitch)`
- `pcm2_active` (function) `arch/arm64/absent.c:91` `int pcm2_active(void)`
- `pcm2_counters` (function) `arch/arm64/absent.c:92` `void pcm2_counters(pcm2_counters_t *out)`
- `sb16_present` (function) `arch/arm64/absent.c:93` `int sb16_present(void)`
- `sb16_mode_active` (function) `arch/arm64/absent.c:94` `int sb16_mode_active(void)`
- `sb16_stream_count` (function) `arch/arm64/absent.c:95` `int sb16_stream_count(void)`
- `sb16_ring_free` (function) `arch/arm64/absent.c:96` `unsigned sb16_ring_free(void)`
- `sb16_counters` (function) `arch/arm64/absent.c:97` `void sb16_counters(sb16_counters_t *out)`
- `pcspk_get_volume` (function) `arch/arm64/absent.c:100` `unsigned pcspk_get_volume(void)`
- `pcspk_set_volume` (function) `arch/arm64/absent.c:101` `void pcspk_set_volume(unsigned v)`
- `intel_nic_init` (function) `arch/arm64/absent.c:103` `int intel_nic_init(void)`
- `intel_nic_send` (function) `arch/arm64/absent.c:104` `int intel_nic_send(const unsigned char *frame, unsigned len)`
- `intel_nic_poll` (function) `arch/arm64/absent.c:105` `void intel_nic_poll(void)`
- `intel_nic_get_mac` (function) `arch/arm64/absent.c:106` `void intel_nic_get_mac(unsigned char out[6])`
- `intel_nic_counters` (function) `arch/arm64/absent.c:107` `void intel_nic_counters(unsigned int *tx, unsigned int *rx)`
- `intel_nic_link_up` (function) `arch/arm64/absent.c:108` `int intel_nic_link_up(void)`
- `intel_nic_describe` (function) `arch/arm64/absent.c:109` `void intel_nic_describe(void)`
- `rtl_init` (function) `arch/arm64/absent.c:110` `void rtl_init(void)`
- `rtl_present` (function) `arch/arm64/absent.c:111` `int rtl_present(void)`
- `rtl_send` (function) `arch/arm64/absent.c:112` `int rtl_send(const unsigned char *frame, unsigned len)`
- `rtl_poll` (function) `arch/arm64/absent.c:113` `void rtl_poll(void)`
- `rtl_get_mac` (function) `arch/arm64/absent.c:114` `void rtl_get_mac(unsigned char out[NET_ETH_ALEN])`
- `rtl_iobase` (function) `arch/arm64/absent.c:115` `unsigned short rtl_iobase(void)`
- `rtl_counters` (function) `arch/arm64/absent.c:116` `void rtl_counters(unsigned int *tx, unsigned int *rx)`

## arch/arm64/arm64.h
Imported by: `arch/arm64/devices.c`, `arch/arm64/main.c`, `arch/arm64/net_mmio.c`, `arch/arm64/user.h`
- `arm64_irq` (function) `arch/arm64/arm64.h:13` `void arm64_irq(arm64_frame_t *f);` -- /** Docstring: Interfaces between the files of the AArch64 port. #ifndef ARM64_H #define ARM64_H /** Docstring...
- `arm64_memory_init` (function) `arch/arm64/arm64.h:24` `int arm64_memory_init(const void *fdt);` -- Docstring: Exception level the loader entered at: 2 means the kernel owns the hypervisor level and firmware calls go...
- `arm64_mmu_on` (function) `arch/arm64/arm64.h:25` `void arm64_mmu_on(unsigned long table);`
- `arm64_ram_bytes` (function) `arch/arm64/arm64.h:27` `unsigned long arm64_ram_bytes(void);` -- Docstring: Exception level the loader entered at: 2 means the kernel owns the hypervisor level and firmware calls go...
- `arm64_uart_init` (function) `arch/arm64/arm64.h:30` `void arm64_uart_init(void);` -- Docstring: Exception level the loader entered at: 2 means the kernel owns the hypervisor level and firmware calls go...
- `arm64_tick_start` (function) `arch/arm64/arm64.h:34` `int arm64_tick_start(void);` -- Docstring: Locate the interrupt controller and start the 100 Hz tick. * Returns 0 when the machine has no controller...
- `arm64_display_init` (function) `arch/arm64/arm64.h:38` `int arm64_display_init(int width, int height);` -- Docstring: Allocate a framebuffer and point the emulator's ramfb at it. * Returns 0 when the machine offers none.
- `arm64_input_init` (function) `arch/arm64/arm64.h:41` `int arm64_input_init(void);` -- Docstring: Allocate a framebuffer and point the emulator's ramfb at it. * Returns 0 when the machine offers none....
- `arm64_entropy` (function) `arch/arm64/arm64.h:44` `int arm64_entropy(void *out, unsigned long len);` -- Docstring: Fill out from a hardware random source: the RNDR register or a * virtio entropy device.
- `arm64_input_poll` (function) `arch/arm64/arm64.h:46` `void arm64_input_poll(void);` -- Docstring: Fill out from a hardware random source: the RNDR register or a * virtio entropy device.
- `arm64_psci` (function) `arch/arm64/arm64.h:49` `void arm64_psci(unsigned long function);` -- Docstring: Fill out from a hardware random source: the RNDR register or a * virtio entropy device.

## arch/arm64/clone.c
Depends on: `arch/arm64/task.h`, `headers/arch/arm64/regs.h`, `headers/futex.h`, `headers/ktime.h`, `headers/proc_sec.h`
- `arm64_group_pid` (function) `arch/arm64/clone.c:56` `long arm64_group_pid(void)`
- `arm64_thread_id` (function) `arch/arm64/clone.c:60` `long arm64_thread_id(void)`
- `arm64_parent_pid` (function) `arch/arm64/clone.c:64` `long arm64_parent_pid(void)`
- `arm64_clear_tid` (function) `arch/arm64/clone.c:70` `void arm64_clear_tid(unsigned long addr)`
- `arm64_exe_path` (function) `arch/arm64/clone.c:74` `const char *arm64_exe_path(void)`
- `clone_known` (function) `arch/arm64/clone.c:80` `static int clone_known(unsigned long flags)` -- Docstring: 1 for the three mixes a C library asks for: threads, vfork and * fork.
- `wait_borrower` (function) `arch/arm64/clone.c:88` `static void wait_borrower(int pid)` -- Docstring: Wait until a vfork child stops using our space.
- `arm64_clone` (function) `arch/arm64/clone.c:98` `long arm64_clone(const arm64_frame_t *f, unsigned long flags, unsigned long stack,
              ...`
- `exe_name` (function) `arch/arm64/clone.c:145` `static void exe_name(char *out, const char *name)` -- Docstring: Absolute name of a program, for /proc/self/exe.
- `arm64_program_begin` (function) `arch/arm64/clone.c:155` `void arm64_program_begin(const char *name)`
- `exec_load` (function) `arch/arm64/clone.c:166` `static long exec_load(const char *path, int argc, char **argv, char **envp, unsigned long *sp)` -- Docstring: Load the file into a new space.
- `arm64_exec` (function) `arch/arm64/clone.c:191` `long arm64_exec(arm64_frame_t *f, const char *path, int argc, char **argv, char **envp)`
- `has_children` (function) `arch/arm64/clone.c:225` `static int has_children(long pid)`
- `idle` (function) `arch/arm64/clone.c:235` `static void idle(void)` -- Docstring: Nothing else to do: let the others run, or sleep to the next * interrupt when there are none.
- `arm64_wait4` (function) `arch/arm64/clone.c:241` `long arm64_wait4(long pid, int *status, long options)`
- `arm64_kill` (function) `arch/arm64/clone.c:256` `long arm64_kill(long pid, long sig)`
- `futex_sleep` (function) `arch/arm64/clone.c:272` `static long futex_sleep(unsigned long addr, unsigned long deadline)` -- Docstring: Sleep until woken, the time is up or the program is ended (yield * does not return then).
- `arm64_futex` (function) `arch/arm64/clone.c:292` `long arm64_futex(const unsigned long *a)` -- Docstring: futex(addr, op, value, timeout, -, mask).

## arch/arm64/devices.c
Depends on: `arch/arm64/arm64.h`, `headers/arch/hal_io.h`, `headers/driver.h`, `headers/drivers/kbd.h`, `headers/drivers/virtio_blk.h`, `headers/drivers/virtio_mmio.h`, `headers/fdt.h`, `headers/settings.h`, `headers/vga_fb.h`
- `vblk_init` (function) `arch/arm64/devices.c:37` `int vblk_init(void)`
- `vblk_present` (function) `arch/arm64/devices.c:57` `int vblk_present(void)`
- `vblk_sectors` (function) `arch/arm64/devices.c:61` `unsigned long vblk_sectors(void)`
- `blk_request` (function) `arch/arm64/devices.c:67` `static int blk_request(unsigned type, unsigned long lba, void *buf, unsigned long bytes)` -- Docstring: One request: header, optional data, status byte.
- `blk_range_ok` (function) `arch/arm64/devices.c:108` `static int blk_range_ok(unsigned lba, unsigned count, const void *buf)`
- `vblk_read_sectors` (function) `arch/arm64/devices.c:112` `int vblk_read_sectors(unsigned lba, unsigned count, void *buf)`
- `vblk_write_sectors` (function) `arch/arm64/devices.c:117` `int vblk_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `ops_read` (function) `arch/arm64/devices.c:124` `static int ops_read(device_t *dev, unsigned lba, unsigned count, void *buf)`
- `ops_write` (function) `arch/arm64/devices.c:129` `static int ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf)`
- `ops_total` (function) `arch/arm64/devices.c:134` `static unsigned ops_total(device_t *dev)`
- `ops_present` (function) `arch/arm64/devices.c:139` `static int ops_present(device_t *dev)`
- `vblk_register_device` (function) `arch/arm64/devices.c:147` `void vblk_register_device(void)`
- `arm64_input_init` (function) `arch/arm64/devices.c:183` `int arm64_input_init(void)`
- `input_key` (function) `arch/arm64/devices.c:205` `static void input_key(unsigned code, int value)`
- `input_event` (function) `arch/arm64/devices.c:225` `static void input_event(const input_event_t *e)`
- `arm64_input_poll` (function) `arch/arm64/devices.c:240` `void arm64_input_poll(void)`
- `fwcfg_dma` (function) `arch/arm64/devices.c:291` `static int fwcfg_dma(unsigned control, void *buf, unsigned len)` -- } fwcfg_file_t; typedef struct { unsigned long addr; unsigned fourcc; unsigned flags; unsigned width; unsigned...
- `fwcfg_find` (function) `arch/arm64/devices.c:311` `static unsigned fwcfg_find(const char *name)` -- cmd.address = __builtin_bswap64((unsigned long)buf); hal_mmio_mb(); hal_mmio_write64((volatile unsigned long long...
- `arm64_display_init` (function) `arch/arm64/devices.c:326` `int arm64_display_init(int width, int height)`
- `rndr` (function) `arch/arm64/devices.c:366` `static int rndr(unsigned long *out)` -- Docstring: One word from the processor's generator.
- `rndr_present` (function) `arch/arm64/devices.c:373` `static int rndr_present(void)`
- `virtio_entropy` (function) `arch/arm64/devices.c:381` `static unsigned virtio_entropy(const unsigned char **data)` -- Docstring: Ask the virtio entropy device for up to RNG_BYTES.
- `arm64_entropy` (function) `arch/arm64/devices.c:412` `int arm64_entropy(void *out, unsigned long len)`

## arch/arm64/libc/stdlib.h
Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/arm64/a64proc.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_event.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/d_net.c`, `progs/doomgeneric/doomgeneric.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_sound.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/i_video.c`, `progs/doomgeneric/info.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_fixed.c`, `progs/doomgeneric/m_menu.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/p_enemy.c`, `progs/doomgeneric/p_map.c`, `progs/doomgeneric/p_maputl.c`, `progs/doomgeneric/p_saveg.c`, `progs/doomgeneric/p_spec.c`, `progs/doomgeneric/r_main.c`, `progs/doomgeneric/r_plane.c`, `progs/doomgeneric/r_segs.c`, `progs/doomgeneric/r_things.c`, `progs/doomgeneric/s_sound.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/sounds.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/platform_minios.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/minios_png.h`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/settings/settings.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_dhcp.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fdt.c`, `tests/test_minios_png.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_vma.c`, `tests/test_xhci.c`, `tls_test.c`
- `malloc` (function) `arch/arm64/libc/stdlib.h:5` `void *malloc(size_t n);` -- /** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef ARM64_LIBC_STDLIB_H define...
- `calloc` (function) `arch/arm64/libc/stdlib.h:6` `void *calloc(size_t n, size_t size);`
- `realloc` (function) `arch/arm64/libc/stdlib.h:7` `void *realloc(void *p, size_t n);`
- `free` (function) `arch/arm64/libc/stdlib.h:8` `void free(void *p);`
- `abort` (function) `arch/arm64/libc/stdlib.h:9` `void abort(void);`
- `abs` (function) `arch/arm64/libc/stdlib.h:10` `int abs(int v);`

## arch/arm64/libc/string.h
Imported by: `headers/leakcheck.h`, `headers/tls_port.h`, `progs/arm64/a64proc.c`, `progs/doomedit/doomedit.c`, `progs/doomgeneric/d_iwad.c`, `progs/doomgeneric/d_loop.c`, `progs/doomgeneric/d_main.c`, `progs/doomgeneric/doomdef.h`, `progs/doomgeneric/doomgeneric_minios.c`, `progs/doomgeneric/doomgeneric_soso.c`, `progs/doomgeneric/doomgeneric_sosox.c`, `progs/doomgeneric/doomgeneric_xlib.c`, `progs/doomgeneric/f_wipe.c`, `progs/doomgeneric/g_game.c`, `progs/doomgeneric/gusconf.c`, `progs/doomgeneric/i_endoom.c`, `progs/doomgeneric/i_input.c`, `progs/doomgeneric/i_joystick.c`, `progs/doomgeneric/i_minios_sound.c`, `progs/doomgeneric/i_scale.c`, `progs/doomgeneric/i_system.c`, `progs/doomgeneric/m_argv.c`, `progs/doomgeneric/m_cheat.c`, `progs/doomgeneric/m_config.c`, `progs/doomgeneric/m_misc.c`, `progs/doomgeneric/memio.c`, `progs/doomgeneric/sha1.c`, `progs/doomgeneric/statdump.c`, `progs/doomgeneric/v_video.c`, `progs/doomgeneric/w_checksum.c`, `progs/doomgeneric/w_wad.c`, `progs/file/file.c`, `progs/file/file_assoc.h`, `progs/freedomui/freedomui_minios.c`, `progs/freedomui/media_unavailable.c`, `progs/freedomui/platform_minios.c`, `progs/freedomui/ps2_keymap.c`, `progs/lisp/lisp.c`, `progs/lua/lua_main.c`, `progs/minicraft/minicraft.c`, `progs/nuklear/cvm_emit.c`, `progs/nuklear/node_editor.c`, `progs/nuklear/nuklear_minios.c`, `progs/nuklear/nuklear_theme.c`, `progs/paint/paint.c`, `progs/piano/piano.c`, `progs/pokemon/platform_minios.c`, `progs/quake2generic/q2generic_minios.c`, `progs/quake2generic/snddma_minios.c`, `progs/settings/settings.c`, `progs/src/apsse.c`, `progs/src/cvmfmt.c`, `progs/src/freedom.c`, `progs/src/freedom_wl.c`, `progs/src/lxabi.c`, `progs/src/lxnet.c`, `progs/src/lxpair.c`, `progs/src/lxpty.c`, `progs/src/lxsecc.c`, `progs/src/lxtls.c`, `progs/src/opl3.c`, `progs/src/pip.c`, `progs/tls_u/tls_u_main.c`, `progs/tls_u/tls_u_port.c`, `progs/topogpt3/topogpt3.c`, `progs/vedit/vedit.c`, `progs/wl/wl_pixbuf.h`, `progs/wl/wlcomp.c`, `tests/stubs/kernel.h`, `tests/test_acpi.c`, `tests/test_arena.c`, `tests/test_blur.c`, `tests/test_dhcp.c`, `tests/test_driver.c`, `tests/test_ext4.c`, `tests/test_fat32.c`, `tests/test_fault.c`, `tests/test_fdt.c`, `tests/test_file_assoc.c`, `tests/test_freedomui.c`, `tests/test_httpd.c`, `tests/test_ldso.c`, `tests/test_leakcheck.c`, `tests/test_minios_png.c`, `tests/test_paint.c`, `tests/test_pcache.c`, `tests/test_pcm.c`, `tests/test_ps2_keymap.c`, `tests/test_sanitize.c`, `tests/test_seccomp_bpf.c`, `tests/test_select_map.c`, `tests/test_settings.c`, `tests/test_sign.c`, `tests/test_startmenu.c`, `tests/test_theme.c`, `tests/test_tty.c`, `tests/test_usbhid.c`, `tests/test_vedit_build.c`, `tests/test_wl.c`, `tests/test_xhci.c`, `tls_test.c`
- `memcpy` (function) `arch/arm64/libc/string.h:5` `void *memcpy(void *dst, const void *src, size_t n);` -- /** Docstring: Memory and string functions the kernel provides (kernel/string.c). ifndef ARM64_LIBC_STRING_H define...
- `memmove` (function) `arch/arm64/libc/string.h:6` `void *memmove(void *dst, const void *src, size_t n);`
- `memset` (function) `arch/arm64/libc/string.h:7` `void *memset(void *dst, int c, size_t n);`
- `memcmp` (function) `arch/arm64/libc/string.h:8` `int memcmp(const void *a, const void *b, size_t n);`
- `strlen` (function) `arch/arm64/libc/string.h:9` `size_t strlen(const char *s);`

## arch/arm64/linux_sys.c
Depends on: `arch/arm64/user.h`, `headers/ktime.h`, `headers/minifs.h`, `headers/net.h`, `headers/proc_sec.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/select_map.h`, `headers/syscalls_desktop.h`, `headers/tty.h`, `headers/vga_fb.h`
- `is_socket` (function) `arch/arm64/linux_sys.c:133` `static int is_socket(long fd)`
- `socket_mine` (function) `arch/arm64/linux_sys.c:138` `static int socket_mine(long fd)` -- Docstring: Tables that hold each socket: the network layer numbers sockets * for the whole machine. static unsigned...
- `socket_take` (function) `arch/arm64/linux_sys.c:142` `static long socket_take(long fd)`
- `socket_drop` (function) `arch/arm64/linux_sys.c:150` `static long socket_drop(files_t *files, long fd)`
- `fd_slot` (function) `arch/arm64/linux_sys.c:160` `static ufd_t *fd_slot(long fd)`
- `file_release` (function) `arch/arm64/linux_sys.c:164` `static void file_release(KFILE *f)`
- `fd_lowest` (function) `arch/arm64/linux_sys.c:168` `static long fd_lowest(long from)`
- `slot_close` (function) `arch/arm64/linux_sys.c:175` `static void slot_close(ufd_t *u)`
- `fd_close` (function) `arch/arm64/linux_sys.c:181` `static long fd_close(long fd)`
- `files_clear` (function) `arch/arm64/linux_sys.c:189` `static void files_clear(files_t *files)`
- `arm64_files_new` (function) `arch/arm64/linux_sys.c:196` `int arm64_files_new(int pid)`
- `arm64_files_fork` (function) `arch/arm64/linux_sys.c:203` `int arm64_files_fork(int pid)`
- `arm64_files_share` (function) `arch/arm64/linux_sys.c:218` `void arm64_files_share(int pid)`
- `arm64_files_drop` (function) `arch/arm64/linux_sys.c:223` `void arm64_files_drop(int pid)`
- `arm64_files_exec` (function) `arch/arm64/linux_sys.c:236` `void arm64_files_exec(void)`
- `fd_share` (function) `arch/arm64/linux_sys.c:245` `static long fd_share(long from, long to)` -- for (i = 0; i < SOCKETS; i++) if (files->socket[i]) socket_drop(files, NET_FD_BASE + i); if (files != &shell_files)...
- `fd_dup_from` (function) `arch/arm64/linux_sys.c:257` `static long fd_dup_from(long fd, long lowest)`
- `arm64_syscall_start` (function) `arch/arm64/linux_sys.c:267` `void arm64_syscall_start(int terminal)` -- Docstring: A foreground program starts with the terminal as a Linux login leaves it: line editing, echo and Ctrl+C.
- `arm64_syscall_finish` (function) `arch/arm64/linux_sys.c:278` `void arm64_syscall_finish(int terminal)`
- `user_write_ok` (function) `arch/arm64/linux_sys.c:289` `static int user_write_ok(unsigned long p, unsigned long len)` -- tty_reset_input(&console_tty); } void arm64_syscall_finish(int terminal) { file_release(held[current_pid])...
- `arm64_user_out_ok` (function) `arch/arm64/linux_sys.c:293` `int arm64_user_out_ok(unsigned long p, unsigned long len)`
- `at_resolve` (function) `arch/arm64/linux_sys.c:298` `static long at_resolve(long dirfd, long upath, char *out)` -- tty_set_attrs(&console_tty, saved_tty); tty_reset_input(&console_tty); } /** Docstring: Like user_range_ok, for...
- `fd_install` (function) `arch/arm64/linux_sys.c:315` `static long fd_install(KFILE *f, long flags)` -- if (path[0] == '/' || (int)dirfd == AT_FDCWD) return fs_resolve(path, out, RAMDISK_FNAME_LEN) ?
- `open_resolved` (function) `arch/arm64/linux_sys.c:328` `static KFILE *open_resolved(const char *resolved, const char *mode)` -- Docstring: kfopen and friends take paths relative to the working * directory; a resolved name becomes absolute again...
- `sys_openat` (function) `arch/arm64/linux_sys.c:335` `static long sys_openat(long dirfd, long upath, long flags)`
- `sys_pipe2` (function) `arch/arm64/linux_sys.c:361` `static long sys_pipe2(long out, long flags)`
- `sys_eventfd2` (function) `arch/arm64/linux_sys.c:379` `static long sys_eventfd2(long start, long flags)`
- `file_wait` (function) `arch/arm64/linux_sys.c:391` `static long file_wait(KFILE *f, char *buf, long len, int writing)` -- } static long sys_eventfd2(long start, long flags) { KFILE *f; long fd; if (flags & ~(long)(O_CLOEXEC | O_NONBLOCK |...
- `fd_read` (function) `arch/arm64/linux_sys.c:401` `static long fd_read(long fd, char *buf, long len)`
- `fd_write` (function) `arch/arm64/linux_sys.c:414` `static long fd_write(long fd, const char *buf, long len)`
- `fd_vector` (function) `arch/arm64/linux_sys.c:431` `static long fd_vector(long fd, long uvec, long count, int writing)` -- if (len < 0) return E_INVAL; if (len == 0) return u ?
- `sys_lseek` (function) `arch/arm64/linux_sys.c:447` `static long sys_lseek(long fd, long off, long whence)`
- `stat_fill` (function) `arch/arm64/linux_sys.c:461` `static void stat_fill(unsigned char *st, unsigned long ino, unsigned mode, unsigned uid,
        ...` -- static long sys_lseek(long fd, long off, long whence) { ufd_t *u = fd_slot(fd); if (!u) return E_BADF; if (!u->f ||...
- `stat_path` (function) `arch/arm64/linux_sys.c:476` `static long stat_path(const char *resolved, unsigned char *st)`
- `sys_fstat` (function) `arch/arm64/linux_sys.c:495` `static long sys_fstat(long fd, long out)`
- `sys_newfstatat` (function) `arch/arm64/linux_sys.c:513` `static long sys_newfstatat(long dirfd, long upath, long out, long flags)`
- `sys_faccessat` (function) `arch/arm64/linux_sys.c:524` `static long sys_faccessat(long dirfd, long upath)`
- `sys_unlinkat` (function) `arch/arm64/linux_sys.c:531` `static long sys_unlinkat(long dirfd, long upath, long flags)`
- `sys_mkdirat` (function) `arch/arm64/linux_sys.c:552` `static long sys_mkdirat(long dirfd, long upath, long mode)`
- `sys_renameat` (function) `arch/arm64/linux_sys.c:561` `static long sys_renameat(long from_dir, long from, long to_dir, long to)`
- `sys_chdir` (function) `arch/arm64/linux_sys.c:568` `static long sys_chdir(long upath)`
- `sys_getcwd` (function) `arch/arm64/linux_sys.c:583` `static long sys_getcwd(long buf, long size)`
- `sys_getdents64` (function) `arch/arm64/linux_sys.c:591` `static long sys_getdents64(long fd, long buf, long cap)`
- `sys_ioctl` (function) `arch/arm64/linux_sys.c:601` `static long sys_ioctl(long fd, long req, long arg)`
- `sys_fcntl` (function) `arch/arm64/linux_sys.c:630` `static long sys_fcntl(long fd, long cmd, long arg)`
- `sys_mmap` (function) `arch/arm64/linux_sys.c:657` `static long sys_mmap(long addr, long len, long prot, long flags, long fd, long off)` -- Docstring: Anonymous memory, or a private copy of a file's bytes: shared * file mappings do not exist here and are...
- `put_time` (function) `arch/arm64/linux_sys.c:692` `static long put_time(long out, unsigned long us, unsigned long unit)`
- `sys_clock_gettime` (function) `arch/arm64/linux_sys.c:699` `static long sys_clock_gettime(long clock, long out)`
- `sys_nanosleep` (function) `arch/arm64/linux_sys.c:706` `static long sys_nanosleep(long ureq)` -- static long put_time(long out, unsigned long us, unsigned long unit) { unsigned long t[2] = { us / US_PER_S, (us %...
- `sys_uname` (function) `arch/arm64/linux_sys.c:721` `static long sys_uname(long out)`
- `sys_getrandom` (function) `arch/arm64/linux_sys.c:733` `static long sys_getrandom(long out, long len)` -- Docstring: Random bytes from hardware only.
- `native_present` (function) `arch/arm64/linux_sys.c:741` `static long native_present(const unsigned long *a)` -- Docstring: Show the back buffer the program names.
- `spawn_args` (function) `arch/arm64/linux_sys.c:758` `static char **spawn_args(long argc, unsigned long uargv)` -- Docstring: Copy a program's argument vector.
- `native_spawn` (function) `arch/arm64/linux_sys.c:784` `static long native_spawn(const unsigned long *a)` -- Docstring: Run another program and wait for it: (path, output file or 0, * argc, argv).
- `exec_args` (function) `arch/arm64/linux_sys.c:810` `static char **exec_args(unsigned long list, int *count)` -- Docstring: Copy a list that ends in a null pointer.
- `sys_execve` (function) `arch/arm64/linux_sys.c:825` `static long sys_execve(arm64_frame_t *fr)`
- `sys_clone` (function) `arch/arm64/linux_sys.c:840` `static long sys_clone(const arm64_frame_t *fr)`
- `sys_wait4` (function) `arch/arm64/linux_sys.c:847` `static long sys_wait4(long pid, long out, long options)`
- `sys_setpgid` (function) `arch/arm64/linux_sys.c:864` `static long sys_setpgid(long pid, long pgid)`
- `native_graphics` (function) `arch/arm64/linux_sys.c:870` `static long native_graphics(long on)` -- Docstring: tkill and tgkill: a signal to one thread.
- `native_call` (function) `arch/arm64/linux_sys.c:879` `static long native_call(long nr, const unsigned long *a)` -- int target = pid <= 1 ?
- `sys_prlimit` (function) `arch/arm64/linux_sys.c:905` `static long sys_prlimit(long which, long fresh, long old)`
- `sys_close_range` (function) `arch/arm64/linux_sys.c:921` `static long sys_close_range(unsigned long first, unsigned long last, long flags)`
- `sys_getaffinity` (function) `arch/arm64/linux_sys.c:933` `static long sys_getaffinity(long size, long out)` -- } static long sys_close_range(unsigned long first, unsigned long last, long flags) { unsigned long fd; if (first >...
- `sys_readlinkat` (function) `arch/arm64/linux_sys.c:942` `static long sys_readlinkat(long dirfd, long upath, long out, long cap)` -- } return 0; } /** Docstring: One processor. static long sys_getaffinity(long size, long out) { unsigned long mask =...
- `sys_ppoll` (function) `arch/arm64/linux_sys.c:959` `static long sys_ppoll(long fds, long n, long utime)`
- `sys_pselect6` (function) `arch/arm64/linux_sys.c:974` `static long sys_pselect6(const unsigned long *a)` -- Docstring: The shared code checks that the sets can be read; the answer is * written into them too.
- `kfd_poll_revents` (function) `arch/arm64/linux_sys.c:984` `int kfd_poll_revents(int fd)` -- Docstring: The shared code checks that the sets can be read; the answer is * written into them too. static long...
- `sys_socket_call` (function) `arch/arm64/linux_sys.c:991` `static long sys_socket_call(long nr, const unsigned long *a)`
- `arm64_syscall` (function) `arch/arm64/linux_sys.c:1034` `long arm64_syscall(arm64_frame_t *fr)`

## arch/arm64/main.c
Depends on: `arch/arm64/arm64.h`, `arch/arm64/user.h`, `headers/block.h`, `headers/fdt.h`, `headers/minifs.h`, `headers/net.h`, `headers/net/net_config.h`, `headers/pcache.h`, `headers/sched.h`, `headers/settings.h`, `headers/settings_model.h`, `headers/tty.h`, `headers/vga_fb.h`
- `console_echo` (function) `arch/arm64/main.c:30` `static void console_echo(int c)`
- `stop` (function) `arch/arm64/main.c:34` `static void stop(const char *why)`
- `arm64_main` (function) `arch/arm64/main.c:39` `void arm64_main(const void *fdt, unsigned long entry_level)`

## arch/arm64/net_mmio.c
Depends on: `arch/arm64/arm64.h`, `headers/drivers/virtio_mmio.h`, `headers/drivers/virtio_net.h`, `headers/fdt.h`, `headers/net.h`
- `vnet_init` (function) `arch/arm64/net_mmio.c:34` `int vnet_init(void)`
- `vnet_present` (function) `arch/arm64/net_mmio.c:62` `int vnet_present(void)`
- `tx_reap` (function) `arch/arm64/net_mmio.c:67` `static void tx_reap(void)` -- rx.desc[i].addr = (unsigned long)(rx_mem + i * NET_BUF_BYTES); rx.desc[i].len = NET_BUF_BYTES; rx.desc[i].flags =...
- `vnet_send` (function) `arch/arm64/net_mmio.c:72` `int vnet_send(const unsigned char *frame, unsigned len)`
- `vnet_poll` (function) `arch/arm64/net_mmio.c:101` `void vnet_poll(void)`
- `vnet_get_mac` (function) `arch/arm64/net_mmio.c:113` `void vnet_get_mac(unsigned char out[6])`
- `vnet_iobase` (function) `arch/arm64/net_mmio.c:117` `unsigned short vnet_iobase(void)`
- `vnet_counters` (function) `arch/arm64/net_mmio.c:121` `void vnet_counters(unsigned int *t, unsigned int *r)`
- `vnet_link_up` (function) `arch/arm64/net_mmio.c:126` `int vnet_link_up(void)`
- `net_time_ms` (function) `arch/arm64/net_mmio.c:132` `unsigned long net_time_ms(void)`

## arch/arm64/platform.c
Depends on: `arch/arm64/user.h`, `headers/arch/arm64/regs.h`, `headers/arch/hal_io.h`, `headers/fdt.h`, `headers/ktime.h`, `headers/rtc.h`, `headers/sched.h`
- `arch_ram_top` (function) `arch/arm64/platform.c:76` `unsigned long arch_ram_top(void)`
- `arm64_ram_bytes` (function) `arch/arm64/platform.c:80` `unsigned long arm64_ram_bytes(void)`
- `arm64_memory_init` (function) `arch/arm64/platform.c:84` `int arm64_memory_init(const void *fdt)`
- `rd` (function) `arch/arm64/platform.c:114` `static unsigned rd(volatile unsigned char *base, unsigned off)`
- `wr` (function) `arch/arm64/platform.c:118` `static void wr(volatile unsigned char *base, unsigned off, unsigned v)`
- `arm64_uart_init` (function) `arch/arm64/platform.c:122` `void arm64_uart_init(void)`
- `serial_init` (function) `arch/arm64/platform.c:128` `void serial_init(void)`
- `serial_putc` (function) `arch/arm64/platform.c:132` `void serial_putc(char c)`
- `serial_puts` (function) `arch/arm64/platform.c:139` `void serial_puts(const char *s)`
- `serial_available` (function) `arch/arm64/platform.c:143` `int serial_available(void)`
- `serial_getc` (function) `arch/arm64/platform.c:147` `int serial_getc(void)`
- `timer_rearm` (function) `arch/arm64/platform.c:153` `static void timer_rearm(int first)` -- Docstring: Program the next tick one period after the previous deadline, * so a late interrupt does not stretch the...
- `gic_v2_start` (function) `arch/arm64/platform.c:169` `static int gic_v2_start(void)` -- if (first) { __asm__ volatile("msr cntv_tval_el0, %0" : : "r"(period)); __asm__ volatile("msr cntv_ctl_el0, %0"...
- `arm64_tick_start` (function) `arch/arm64/platform.c:210` `int arm64_tick_start(void)`
- `arm64_irq` (function) `arch/arm64/platform.c:218` `void arm64_irq(arm64_frame_t *f)`
- `arm64_fault` (function) `arch/arm64/platform.c:236` `void arm64_fault(arm64_frame_t *f, unsigned long esr, unsigned long far)` -- if (gic_cpu) iar = rd(gic_cpu, GICC_IAR); else __asm__ volatile("mrs %0, S3_0_C12_C12_0" : "=r"(iar)); id =...
- `ktime_init` (function) `arch/arm64/platform.c:250` `static void ktime_init(void)`
- `ktime_ms` (function) `arch/arm64/platform.c:256` `unsigned long ktime_ms(void)`
- `ktime_us` (function) `arch/arm64/platform.c:261` `unsigned long ktime_us(void)`
- `arm64_psci` (function) `arch/arm64/platform.c:266` `void arm64_psci(unsigned long function)`
- `rtc_seconds` (function) `arch/arm64/platform.c:275` `static unsigned long rtc_seconds(void)` -- unsigned long ktime_us(void) { if (!timer_hz) ktime_init(); return ktime_us_from_delta(arch_cycle_counter()...
- `rtc_read_tod` (function) `arch/arm64/platform.c:281` `int rtc_read_tod(int *hour, int *min, int *sec)`
- `rtc_read_date` (function) `arch/arm64/platform.c:290` `int rtc_read_date(int *year, int *mon, int *day)`
- `wall_us_now` (function) `arch/arm64/platform.c:297` `unsigned long wall_us_now(void)`
- `platform_poweroff` (function) `arch/arm64/platform.c:303` `void platform_poweroff(void)`
- `platform_reboot` (function) `arch/arm64/platform.c:308` `void platform_reboot(void)`

## arch/arm64/process.c
Depends on: `arch/arm64/user.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/spawn.h`
- `vga_gfx_ran_set` (function) `arch/arm64/process.c:20` `void vga_gfx_ran_set(int on)`
- `sched_idle_on_kernel_cr3` (function) `arch/arm64/process.c:33` `int sched_idle_on_kernel_cr3(int cpu)`
- `syscall_frame_current` (function) `arch/arm64/process.c:38` `const syscall_frame_t *syscall_frame_current(void)`
- `elf_load` (function) `arch/arm64/process.c:42` `void *elf_load(void *data, unsigned size, void **base_out)`
- `elf_wants_process` (function) `arch/arm64/process.c:49` `int elf_wants_process(const void *data, unsigned size)`
- `k_run_rel` (function) `arch/arm64/process.c:54` `int k_run_rel(prog_entry_t entry, int argc, char **argv)`
- `signal_pending_current` (function) `arch/arm64/process.c:59` `int signal_pending_current(void)`
- `kexit` (function) `arch/arm64/process.c:63` `void kexit(int code)`
- `do_proc_exit` (function) `arch/arm64/process.c:69` `long do_proc_exit(long code)` -- Docstring: Called by a seccomp filter to end its program. code is a negated * signal.
- `do_group_exit` (function) `arch/arm64/process.c:73` `void do_group_exit(int code)`
- `seccomp_allow_one` (function) `arch/arm64/process.c:77` `int seccomp_allow_one(int pid, int n)`
- `seccomp_deny_one` (function) `arch/arm64/process.c:82` `int seccomp_deny_one(int pid, int n)`
- `kfd_override` (function) `arch/arm64/process.c:87` `KFILE *kfd_override(int fd, KFILE *f)`
- `kfd_put` (function) `arch/arm64/process.c:92` `void kfd_put(KFILE *f)`
- `syscall_trace_set` (function) `arch/arm64/process.c:96` `void syscall_trace_set(int on)`
- `syscall_trace_verbose_set` (function) `arch/arm64/process.c:97` `void syscall_trace_verbose_set(int on)`
- `syscall_trace_enabled` (function) `arch/arm64/process.c:98` `long syscall_trace_enabled(void)`
- `syscall_trace_verbose_enabled` (function) `arch/arm64/process.c:99` `long syscall_trace_verbose_enabled(void)`
- `syscall_trace_shown` (function) `arch/arm64/process.c:100` `unsigned long syscall_trace_shown(void)`
- `tlb_shootdown_count` (function) `arch/arm64/process.c:101` `unsigned long tlb_shootdown_count(void)`
- `tlb_shootdown_timeouts` (function) `arch/arm64/process.c:102` `unsigned long tlb_shootdown_timeouts(void)`
- `not_here` (function) `arch/arm64/process.c:104` `static void not_here(const char *what)`
- `sc_record_dump` (function) `arch/arm64/process.c:108` `void sc_record_dump(int pid)`
- `schedtop_report` (function) `arch/arm64/process.c:109` `void schedtop_report(void)`
- `kstack_report` (function) `arch/arm64/process.c:110` `void kstack_report(void)`
- `irqstat_report` (function) `arch/arm64/process.c:111` `void irqstat_report(void)`
- `gdb_regs_report` (function) `arch/arm64/process.c:112` `void gdb_regs_report(int pid)`
- `gdb_dump_report` (function) `arch/arm64/process.c:113` `void gdb_dump_report(unsigned long addr, unsigned long len)`
- `bootlog_report` (function) `arch/arm64/process.c:114` `void bootlog_report(void)`
- `acpi_report` (function) `arch/arm64/process.c:115` `void acpi_report(void)`
- `tls_free_fd` (function) `arch/arm64/process.c:118` `void tls_free_fd(int fd)` -- static void not_here(const char *what) { kprintf("%s: not available on arm64\n", what); } void sc_record_dump(int...

## arch/arm64/ramdisk.S
- `arm64_ramdisk` (function) `arch/arm64/ramdisk.S:7`
- `arm64_ramdisk_end` (function) `arch/arm64/ramdisk.S:9`

## arch/arm64/start.S
Depends on: `headers/arch/arm64/regs.h`
- `at_el1` (function) `arch/arm64/start.S:57`
- `park` (function) `arch/arm64/start.S:78`
- `arm64_mmu_on` (function) `arch/arm64/start.S:85`
- `irq_entry` (function) `arch/arm64/start.S:153`
- `user_sync_entry` (function) `arch/arm64/start.S:202`
- `user_irq_entry` (function) `arch/arm64/start.S:211`
- `arm64_user_enter` (function) `arch/arm64/start.S:221`
- `arm64_user_resume` (function) `arch/arm64/start.S:250`
- `arm64_user_leave` (function) `arch/arm64/start.S:276`
- `arm64_switch` (function) `arch/arm64/start.S:292`
- `arm64_user_ksp` (function) `arch/arm64/start.S:329`
- `fault_entry` (function) `arch/arm64/start.S:333`
- `arm64_vectors` (function) `arch/arm64/start.S:348`

## arch/arm64/task.c
Depends on: `arch/arm64/task.h`, `headers/arch/arm64/regs.h`, `headers/drivers/kbd.h`, `headers/ksignal.h`, `headers/ktime.h`, `headers/proc_sec.h`, `headers/spawn.h`, `headers/tty.h`, `headers/vga_fb.h`
- `vga_mode_set` (function) `arch/arm64/task.c:37` `void vga_mode_set(int on)`
- `vga_mode_is_active` (function) `arch/arm64/task.c:38` `int vga_mode_is_active(void)`
- `arm64_alive` (function) `arch/arm64/task.c:40` `int arm64_alive(int pid)`
- `arm64_graphics_mine` (function) `arch/arm64/task.c:45` `int arm64_graphics_mine(void)` -- #define SHELL_NAME "shell" task_t arm64_tasks[MAX_PROCS]; #define tasks arm64_tasks static int graphics_on...
- `arm64_graphics_claim` (function) `arch/arm64/task.c:49` `int arm64_graphics_claim(void)`
- `arm64_graphics_release` (function) `arch/arm64/task.c:61` `void arm64_graphics_release(void)`
- `arm64_tasks_init` (function) `arch/arm64/task.c:76` `void arm64_tasks_init(void)`
- `proc_get` (function) `arch/arm64/task.c:88` `proc_t *proc_get(int pid)`
- `wake_due` (function) `arch/arm64/task.c:94` `static void wake_due(void)` -- tasks[i].graphics_from = -1; } procs[0].state = PROC_RUNNING; procs[0].parent_pid = -1; kstrcpy(procs[0].name...
- `next_ready` (function) `arch/arm64/task.c:104` `static int next_ready(void)`
- `arm64_task_alone` (function) `arch/arm64/task.c:114` `int arm64_task_alone(void)`
- `yield` (function) `arch/arm64/task.c:120` `void yield(void)` -- Docstring: Give the others a turn.
- `schedule` (function) `arch/arm64/task.c:150` `void schedule(void)`
- `arm64_desktop_turn` (function) `arch/arm64/task.c:154` `void arm64_desktop_turn(void)`
- `arch_wait` (function) `arch/arm64/task.c:165` `void arch_wait(void)` -- Docstring: Turn waiting kernel loops into turns for others.
- `arm64_group_others` (function) `arch/arm64/task.c:175` `int arm64_group_others(void)`
- `arm64_end_group` (function) `arch/arm64/task.c:182` `void arm64_end_group(int group, int code, int exited)`
- `arm64_user_exit` (function) `arch/arm64/task.c:192` `void arm64_user_exit(int code)`
- `arm64_task_exit` (function) `arch/arm64/task.c:198` `void arm64_task_exit(int code, int whole_program)`
- `arm64_futex_wake` (function) `arch/arm64/task.c:205` `int arm64_futex_wake(unsigned long addr, int most)`
- `interrupt_waiting` (function) `arch/arm64/task.c:222` `static int interrupt_waiting(void)` -- Docstring: 1 when Ctrl+C is waiting for the program of this task, taken * from the keyboard.
- `end_foreground` (function) `arch/arm64/task.c:232` `static void end_foreground(int code)` -- Docstring: 1 when Ctrl+C is waiting for the program of this task, taken * from the keyboard. static int...
- `arm64_check_interrupt` (function) `arch/arm64/task.c:239` `void arm64_check_interrupt(void)`
- `arm64_terminal_signal` (function) `arch/arm64/task.c:246` `void arm64_terminal_signal(int group, int sig)`
- `thread_gone` (function) `arch/arm64/task.c:253` `static void thread_gone(task_t *t)` -- void arm64_check_interrupt(void) { arm64_desktop_turn(); if (!tasks[current_pid].in_program || !interrupt_waiting())...
- `group_finish` (function) `arch/arm64/task.c:263` `static int group_finish(int code)` -- Docstring: End of a program's first thread: wait for the others, then let * go of the window and the children.
- `arm64_program_end` (function) `arch/arm64/task.c:287` `int arm64_program_end(int code)`
- `arm64_cwd_changed` (function) `arch/arm64/task.c:298` `void arm64_cwd_changed(void)`
- `arm64_task_first` (function) `arch/arm64/task.c:307` `void arm64_task_first(void)` -- Docstring: First thing a new task's kernel stack runs.
- `slot_free` (function) `arch/arm64/task.c:334` `static void slot_free(int pid)`
- `bury` (function) `arch/arm64/task.c:342` `static void bury(void)` -- t->borrows = 0; procs[me].exit_code = code; procs[me].state = PROC_ZOMBIE; for (;;) yield(); } static void...
- `arm64_slot_new` (function) `arch/arm64/task.c:349` `int arm64_slot_new(const char *name)`
- `arm64_slot_cancel` (function) `arch/arm64/task.c:382` `void arm64_slot_cancel(int pid)`
- `arm64_slot_start` (function) `arch/arm64/task.c:388` `void arm64_slot_start(int pid)`
- `proc_spawn_elf` (function) `arch/arm64/task.c:392` `int proc_spawn_elf(const char *name, void *data, unsigned size, int argc, char **argv)`
- `arm64_reap` (function) `arch/arm64/task.c:418` `int arm64_reap(int pid, int forked, int *code, int *exited)`
- `shell_nchildren` (function) `arch/arm64/task.c:432` `int shell_nchildren(void)`
- `shell_reap_nb` (function) `arch/arm64/task.c:441` `int shell_reap_nb(int *pid_out, int *code_out)`
- `shell_reap_one` (function) `arch/arm64/task.c:449` `int shell_reap_one(int pid, int *code_out)`
- `end_task` (function) `arch/arm64/task.c:457` `static int end_task(int pid, int code)` -- if (pid < 0) return 0; if (pid_out) *pid_out = pid; if (code_out) *code_out = code; return 1; } int...
- `do_kill` (function) `arch/arm64/task.c:464` `int do_kill(int pid)`
- `do_setpgid` (function) `arch/arm64/task.c:468` `int do_setpgid(int pid, int pgid)`
- `signal_send_pgrp` (function) `arch/arm64/task.c:476` `int signal_send_pgrp(int pgid, int sig)` -- Docstring: Only signals that end a program exist here; stopping one does * not.
- `arm64_task_has_terminal` (function) `arch/arm64/task.c:486` `int arm64_task_has_terminal(void)`
- `arm64_task_wait` (function) `arch/arm64/task.c:494` `int arm64_task_wait(int pid, const char *redirect)` -- Docstring: Wait for a child, its output going to a file when redirect names one.
- `spawn_execute` (function) `arch/arm64/task.c:521` `int spawn_execute(const char *resolved, const char *redirect, unsigned char *data,
              ...` -- end_task(pid, UEXIT_INTERRUPT); } else if (!(graphics_on && graphics_pid == pid) && console_peek() == KEY_CTRL_C) {...

## arch/arm64/task.h
Depends on: `arch/arm64/user.h`, `headers/sched.h`
Imported by: `arch/arm64/clone.c`, `arch/arm64/task.c`
- `task_group` (function) `arch/arm64/task.h:56` `static inline int task_group(void)`
- `arm64_alive` (function) `arch/arm64/task.h:61` `int arm64_alive(int pid);` -- /** Docstring: Where to store the thread id at the start, and 0 at the end. unsigned long set_tid, clear_tid; /**...
- `arm64_slot_new` (function) `arch/arm64/task.h:65` `int arm64_slot_new(const char *name);` -- Docstring: Reserve a slot with a kernel stack that starts in arm64_task_first; space and descriptors are the...
- `arm64_slot_cancel` (function) `arch/arm64/task.h:66` `void arm64_slot_cancel(int pid);`
- `arm64_slot_start` (function) `arch/arm64/task.h:67` `void arm64_slot_start(int pid);`
- `arm64_reap` (function) `arch/arm64/task.h:70` `int arm64_reap(int pid, int forked, int *code, int *exited);` -- Docstring: Collect an ended child of the current program: pid or -1 for * any; forked selects whose child it is. -1...
- `arm64_end_group` (function) `arch/arm64/task.h:72` `void arm64_end_group(int group, int code, int exited);` -- Docstring: Collect an ended child of the current program: pid or -1 for * any; forked selects whose child it is. -1...
- `arm64_futex_wake` (function) `arch/arm64/task.h:74` `int arm64_futex_wake(unsigned long addr, int most);` -- Docstring: Collect an ended child of the current program: pid or -1 for * any; forked selects whose child it is. -1...
- `arm64_group_others` (function) `arch/arm64/task.h:76` `int arm64_group_others(void);` -- Docstring: Collect an ended child of the current program: pid or -1 for * any; forked selects whose child it is. -1...

## arch/arm64/user.c
Depends on: `arch/arm64/user.h`, `headers/arch/arm64/regs.h`, `headers/drivers/kbd.h`, `headers/randmix.h`, `headers/sanitize.h`, `headers/sched.h`, `headers/tty.h`, `headers/vga_fb.h`
- `low_slot` (function) `arch/arm64/user.c:87` `static int low_slot(unsigned long va)` -- #define ARGV_COUNT_MAX 1024 #define AUX_PAIRS 15 #define E_NOMEM (-12) #define E_ACCES (-13) #define E_INVAL (-22)...
- `space_tables` (function) `arch/arm64/user.c:125` `static void space_tables(uspace_t *sp, unsigned long *l1)` -- int refs; struct { unsigned long entry, phdr; unsigned phnum; int loaded; } image; } __attribute__((aligned(4096)))...
- `arm64_user_tables` (function) `arch/arm64/user.c:135` `void arm64_user_tables(unsigned long *l1)`
- `arm64_space_shell` (function) `arch/arm64/user.c:140` `uspace_t *arm64_space_shell(void)`
- `arm64_space_new` (function) `arch/arm64/user.c:144` `uspace_t *arm64_space_new(void)`
- `arm64_space_share` (function) `arch/arm64/user.c:154` `uspace_t *arm64_space_share(uspace_t *sp)`
- `arm64_space_current` (function) `arch/arm64/user.c:159` `uspace_t *arm64_space_current(void)`
- `arm64_space_use` (function) `arch/arm64/user.c:165` `void arm64_space_use(uspace_t *sp)` -- Docstring: Spaces carry no hardware tag, so a change drops every cached * translation.
- `in_window` (function) `arch/arm64/user.c:172` `static int in_window(unsigned long start, unsigned long end)`
- `pte_of` (function) `arch/arm64/user.c:179` `static unsigned long *pte_of(unsigned long va, int create)` -- void arm64_space_use(uspace_t *sp) { if (sp == us) return; us = sp; __asm__ volatile("dsb ishst\n\tmsr ttbr0_el1...
- `pte_bits` (function) `arch/arm64/user.c:195` `static unsigned long pte_bits(unsigned prot)`
- `tlb_flush_page` (function) `arch/arm64/user.c:203` `static void tlb_flush_page(unsigned long va)`
- `region_at` (function) `arch/arm64/user.c:207` `static uregion_t *region_at(unsigned long va)`
- `page_at` (function) `arch/arm64/user.c:216` `static unsigned char *page_at(unsigned long va, unsigned prot)` -- Docstring: Give va a page if its range allows one.
- `page_drop` (function) `arch/arm64/user.c:229` `static void page_drop(unsigned long va)`
- `region_add` (function) `arch/arm64/user.c:239` `static int region_add(unsigned long start, unsigned long end, unsigned prot)`
- `regions_split` (function) `arch/arm64/user.c:250` `static int regions_split(unsigned long start, unsigned long end)` -- Docstring: Cut the ranges at both ends of [start, end), so that every * range is inside or outside it.
- `data_allowed` (function) `arch/arm64/user.c:265` `static int data_allowed(unsigned long more)` -- unsigned long cut[2]; int k; cut[0] = start; cut[1] = end; for (k = 0; k < 2; k++) { uregion_t *r =...
- `arm64_user_data_max` (function) `arch/arm64/user.c:277` `void arm64_user_data_max(unsigned long bytes)`
- `range_free` (function) `arch/arm64/user.c:281` `static int range_free(unsigned long start, unsigned long end)`
- `arm64_user_unmap` (function) `arch/arm64/user.c:288` `long arm64_user_unmap(unsigned long addr, unsigned long len)`
- `arm64_user_map` (function) `arch/arm64/user.c:304` `long arm64_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed)`
- `arm64_user_protect` (function) `arch/arm64/user.c:327` `long arm64_user_protect(unsigned long addr, unsigned long len, unsigned prot)`
- `arm64_user_mark_file` (function) `arch/arm64/user.c:351` `void arm64_user_mark_file(unsigned long addr)`
- `arm64_user_discard` (function) `arch/arm64/user.c:358` `long arm64_user_discard(unsigned long addr, unsigned long len)` -- Docstring: MADV_DONTNEED: anonymous pages are zero again when next touched. * Pages with a file's or the program's...
- `arm64_user_brk` (function) `arch/arm64/user.c:369` `long arm64_user_brk(unsigned long end)`
- `arm64_user_poke` (function) `arch/arm64/user.c:382` `int arm64_user_poke(unsigned long va, const void *src, unsigned long len)`
- `user_range_ok` (function) `arch/arm64/user.c:404` `int user_range_ok(unsigned long p, unsigned long len)` -- Docstring: Validate a range handed to the kernel and give it pages, so the * kernel's own reads cannot fault.
- `arm64_user_writable` (function) `arch/arm64/user.c:414` `int arm64_user_writable(unsigned long p, unsigned long len)`
- `user_str_ok` (function) `arch/arm64/user.c:423` `int user_str_ok(unsigned long p, unsigned long maxlen)`
- `space_free` (function) `arch/arm64/user.c:433` `static void space_free(void)` -- } return 1; } int user_str_ok(unsigned long p, unsigned long maxlen) { unsigned long i; for (i = 0; i < maxlen; i++)...
- `copy_pages` (function) `arch/arm64/user.c:452` `static int copy_pages(unsigned long *to, const unsigned long *from)` -- Docstring: Copy the pages one last-level table maps.
- `copy_tables` (function) `arch/arm64/user.c:471` `static int copy_tables(unsigned long *to, const unsigned long *from, int low)`
- `arm64_space_fork` (function) `arch/arm64/user.c:485` `uspace_t *arm64_space_fork(void)`
- `arm64_space_empty_shell` (function) `arch/arm64/user.c:502` `void arm64_space_empty_shell(void)`
- `arm64_space_delete` (function) `arch/arm64/user.c:509` `void arm64_space_delete(uspace_t *sp)`
- `load_refuse` (function) `arch/arm64/user.c:518` `static void *load_refuse(const char *why)`
- `load_segment` (function) `arch/arm64/user.c:526` `static int load_segment(const unsigned char *data, unsigned size, const Elf64_Phdr *ph,
         ...` -- Docstring: Map one PT_LOAD segment.
- `map_surfaces` (function) `arch/arm64/user.c:546` `static int map_surfaces(void)` -- Docstring: Drawing buffers at their ABI addresses, and the screen between * them for reading.
- `load_exec_elf` (function) `arch/arm64/user.c:561` `void *load_exec_elf(void *data, unsigned size)`
- `push_string` (function) `arch/arm64/user.c:603` `static unsigned long push_string(unsigned long *sp, const char *s)` -- Docstring: Push a string; returns its address in the program, 0 when the * argument area is full.
- `build_stack` (function) `arch/arm64/user.c:612` `static unsigned long build_stack(int argc, char **argv, int nenv, const char *const *env)` -- Docstring: Linux process entry stack: argc, argv, environment, auxiliary * vector.
- `arm64_user_stack` (function) `arch/arm64/user.c:649` `unsigned long arm64_user_stack(int argc, char **argv, char **envp)`
- `k_exec_user` (function) `arch/arm64/user.c:664` `int k_exec_user(void *entry, int argc, char **argv)`
- `arm64_user_owns` (function) `arch/arm64/user.c:688` `int arm64_user_owns(unsigned long va)`
- `user_fault` (function) `arch/arm64/user.c:692` `static void user_fault(const arm64_frame_t *f, unsigned long esr, unsigned long far, int code)`
- `arm64_user_sync` (function) `arch/arm64/user.c:699` `void arm64_user_sync(arm64_frame_t *f, unsigned long esr, unsigned long far)` -- Docstring: Synchronous exception from EL0: a system call, a first touch * of a page, or an error that ends the program.
- `arm64_user_irq` (function) `arch/arm64/user.c:723` `void arm64_user_irq(arm64_frame_t *f)` -- Docstring: Interrupt from EL0.


Next: [API_p2.md](API_p2.md)
