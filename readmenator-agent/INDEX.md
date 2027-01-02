# Index (page 1 of 2)
Pages: [INDEX.md](INDEX.md), [INDEX_p2.md](INDEX_p2.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `arch/arm64/platform.c` | Docstring: AArch64 platform: PL011 serial line, GIC, the generic timer and PSCI. | arch_arm64 | 48 | 0 |
| `arch/arm64/start.S` | Docstring: AArch64 entry, exception vectors and early mapping. | arch_arm64 | 14 | 0 |
| `arch/common/absent.c` | Docstring: Devices a device-tree machine does not have. | common | 66 | 0 |
| `arch/common/clock.c` | Docstring: Time on a device-tree machine: a free-running counter whose rate port_timer_hz... | common | 11 | 0 |
| `arch/common/clone.c` | Docstring: Linux process calls of the device-tree ports: clone, execve, wait4, | common | 54 | 0 |
| `arch/common/devices.c` | Docstring: Devices of a device-tree machine: virtio disk, keyboard and pointer, and the ramfb... | common | 61 | 0 |
| `arch/common/libc/assert.h` | Docstring: Freestanding stand-in for vendored code: asserts compile away. | libc | 2 | 2 |
| `arch/common/libc/errno.h` | Docstring: Error codes vendored code names. | libc | 3 | 17 |
| `arch/common/libc/stdio.h` | Docstring: Names vendored code declares but never calls. | libc | 2 | 164 |
| `arch/common/libc/stdlib.h` | Docstring: Allocator names vendored code redirects to the kernel heap. | libc | 7 | 84 |
| `arch/common/libc/string.h` | Docstring: Memory and string functions the kernel provides (kernel/string.c). | libc | 6 | 105 |
| `arch/common/libc/strings.h` | Docstring: Present because vendored code includes it. | libc | 1 | 1 |
| `arch/common/libc/sys/types.h` | Docstring: Size types for vendored code. | misc | 1 | 7 |
| `arch/common/libc/time.h` | Docstring: Time type for archive headers. | libc | 2 | 9 |
| `arch/common/linux_sys.c` | Docstring: Linux system calls of the device-tree ports. | common | 201 | 0 |
| `arch/common/main.c` | Docstring: Boot sequence of a device-tree machine: the counterpart of kmain | common | 6 | 0 |
| `arch/common/memory.c` | Docstring: Boot memory map of a device-tree machine: every gigabyte is | common | 7 | 0 |
| `arch/common/net_mmio.c` | Docstring: virtio-net over memory-mapped registers: the vnet_* verbs of | common | 24 | 0 |
| `arch/common/port.h` | Docstring: Interfaces between the shared part of the device-tree ports (arch/common) and each... | common | 18 | 5 |
| `arch/common/process.c` | Docstring: Process services of the device-tree ports that are data or refusals. | common | 32 | 0 |
| `arch/common/ramdisk.S` | Docstring: The data files every boot needs (font, start menu, aliases), packed by... | common | 2 | 0 |
| `arch/common/task.c` | Docstring: Several user programs in turns, on one processor. | common | 62 | 0 |
| `arch/common/task.h` | Docstring: State of the task slots, shared by task.c (turns, ends) and clone.c (Linux process... | common | 17 | 3 |
| `arch/common/user.c` | Docstring: Address space, ELF loader and faults of programs on the | common | 78 | 0 |
| `arch/common/user.h` | Docstring: Programs: address spaces (user.c), system calls | common | 76 | 8 |
| `arch/riscv64/platform.c` | Docstring: RISC-V platform: traps, SBI firmware calls, the 16550 serial | arch_riscv64 | 36 | 0 |
| `arch/riscv64/start.S` | Docstring: RISC-V entry, trap vector and program entry. | arch_riscv64 | 10 | 0 |
| `arch/x86/ap_entry.S` | SMP application-processor bootstrap stub. | arch_x86 | 9 | 0 |
| `arch/x86/bochs_vbe.c` | Docstring: bochs_vbe.c - mode setting for the emulated display. | arch_x86 | 17 | 0 |
| `arch/x86/boot/stage1.S` | MiniOS boot sector. | boot | 11 | 0 |
| `arch/x86/boot/stage2.S` | MiniOS second-stage loader. | boot | 42 | 0 |
| `arch/x86/ctx_sw.S` | sched_park_capture: captured the rest. | arch_x86 | 9 | 0 |
| `arch/x86/isr_stubs.S` | - | arch_x86 | 24 | 0 |
| `arch/x86/syscall_entry.S` | - | arch_x86 | 4 | 0 |
| `arch/x86/tlb_nmi.S` | - | arch_x86 | 1 | 0 |
| `boot/uefi_stub.c` | Docstring: boot/uefi_stub.c -- Minimal MiniOS UEFI stub (Phase 1). | misc | 63 | 0 |
| `bootloader.c` | - | root | 2 | 0 |
| `drivers/ahci.c` | Docstring: drivers/ahci.c -- Polled AHCI (SATA) disk driver. | drivers | 130 | 0 |
| `drivers/block.c` | Block device layer for MiniFS. | drivers | 24 | 0 |
| `drivers/driver.c` | Device registry for the Strategy-pattern driver layer. | drivers | 8 | 0 |
| `drivers/fdt.c` | Docstring: Flattened device tree reader; see fdt.h for the contract. | drivers | 27 | 0 |
| `drivers/ide.c` | IDE/ATA driver for MiniOS. | drivers | 52 | 0 |
| `drivers/intel_nic.c` | Docstring: intel_nic.c -- Intel Gigabit Ethernet, polled | drivers | 85 | 0 |
| `drivers/kbd.c` | kbd_drop_counts: #define kbd_altgr (kbd_mods.altgr) #define KBD_QUEUE_LEN 8 #define KBD_SCAN_ESC... | drivers | 38 | 0 |
| `drivers/mouse.c` | Docstring: PS/2 mouse device driver (drivers/mouse.c). | drivers | 10 | 0 |
| `drivers/nvme.c` | Docstring: Staging pages: one 32 KB command, the block layer's largest. | drivers | 69 | 0 |
| `drivers/pcm2.c` | drivers/pcm2.c -- low-latency PCM audio over SB16 single-cycle DMA. | drivers | 43 | 0 |
| `drivers/pcspk.c` | PC speaker driver with a software master volume. | drivers | 21 | 0 |
| `drivers/rtc.c` | CMOS RTC time-of-day reader. | drivers | 25 | 0 |
| `drivers/sb16.c` | Sound Blaster 16 DMA audio driver. | drivers | 64 | 0 |
| `drivers/usbblk.c` | USB mass storage, Bulk-Only Transport over SCSI. | drivers | 44 | 1 |
| `drivers/usbhid.c` | USB HID boot-protocol keyboard and mouse. | drivers | 26 | 1 |
| `drivers/virtio_blk.c` | Docstring: drivers/virtio_blk.c -- Polled legacy virtio-blk driver. | drivers | 39 | 0 |
| `drivers/virtio_mmio.c` | Docstring: Polled virtio-mmio transport; see drivers/virtio_mmio.h. | drivers | 41 | 0 |
| `drivers/virtio_net.c` | Docstring: drivers/virtio_net.c -- Polled legacy virtio-net driver. | drivers | 44 | 0 |
| `drivers/xhci.c` | xHCI host controller driver, polled event ring. | drivers | 209 | 3 |
| `fs/ext4.c` | ext_geo_t: Filesystem geometry from the superblock. | fs | 39 | 1 |
| `fs/fat32.c` | fat_geo_t: Parsed BPB plus derived geometry. secs = total data clusters + 2 (cluster numbers 0/1... | fs | 31 | 1 |
| `fs/fsimg.c` | fsimg_dev_read: Docstring: Sector reads off the active backend through the block layer, so a... | fs | 5 | 2 |
| `fs/kfile.c` | kpipe_pair: Docstring: Create a connected pipe pair sharing one ring. | fs | 42 | 0 |
| `fs/minifs.c` | MiniFS: minimal Unix-like filesystem for MiniOS. | fs | 84 | 0 |
| `fs/pcache.c` | Docstring: fs/pcache.c -- page cache store for MiniFS (T5 slice 1). | fs | 16 | 1 |
| `fs/procfs.c` | Docstring: procfs.c -- the /proc files Linux programs read about | fs | 31 | 0 |
| `fs/ramdisk.c` | ramdisk_usage: int ramdisk_list(RDFile **out, int max) { if (!rd) return 0; int n =... | fs | 25 | 0 |
| `fs/vfs.c` | ramdisk_vfs_readdir: Docstring: List ramdisk leaves under dir ("" or "/" is root). | fs | 45 | 1 |
| `fs/zip.c` | — the unzip/zip shell builtins over the miniz zip library. | fs | 10 | 0 |
| `headers/abi.h` | Docstring: abi.h -- Boot-time ABI manifest gate contract. | headers | 10 | 3 |
| `headers/acpi.h` | Docstring: ACPI platform discovery contract. | headers | 34 | 4 |
| `headers/acpi_hw.h` | Docstring: Kernel-side ACPI platform contract (kernel/acpi_hw.c). | headers | 8 | 4 |
| `headers/ap_stub.h` | generated from ap_stub.bin - do not edit | headers | 0 | 1 |
| `headers/arch/arm64/cpu_ops.h` | Docstring: AArch64 CPU primitives behind architecture-neutral names. | arm64 | 13 | 1 |
| `headers/arch/arm64/hal_io.h` | Docstring: AArch64 device access: register loads and stores plus barriers. | arm64 | 4 | 1 |
| `headers/arch/arm64/machine.h` | Docstring: AArch64 behind the names of headers/arch/machine.h. | arm64 | 45 | 1 |
| `headers/arch/arm64/platform.h` | Docstring: AArch64 platform services behind architecture-neutral names. | arm64 | 3 | 1 |
| `headers/arch/arm64/regs.h` | Docstring: AArch64 system-register values shared by assembly and C. | arm64 | 23 | 3 |
| `headers/arch/common/no_ports.h` | Docstring: Port access on a machine without a port space. | headers_arch_common | 3 | 2 |
| `headers/arch/common/platform.h` | Docstring: Platform services every device-tree port shares. | headers_arch_common | 12 | 2 |
| `headers/arch/cpu_ops.h` | Docstring: CPU primitives of the architecture being compiled. | arch | 1 | 2 |
| `headers/arch/hal_io.h` | Docstring: Device register access of the architecture being compiled. | arch | 1 | 12 |
| `headers/arch/machine.h` | Docstring: What the device-tree ports (arch/common) need to know about the | arch | 1 | 3 |
| `headers/arch/mmio.h` | Docstring: Device register load and store, the same on every architecture. | arch | 9 | 3 |
| `headers/arch/platform.h` | Docstring: Platform services of the architecture being compiled: text cursor, palette, installed... | arch | 1 | 1 |
| `headers/arch/port_io.h` | Docstring: Port I/O of the architecture being compiled. | arch | 1 | 1 |
| `headers/arch/riscv64/cpu_ops.h` | Docstring: RISC-V CPU primitives behind architecture-neutral names. | riscv64 | 14 | 1 |
| `headers/arch/riscv64/hal_io.h` | Docstring: RISC-V device access: register loads and stores plus fences that order memory and... | riscv64 | 4 | 1 |
| `headers/arch/riscv64/machine.h` | Docstring: RISC-V (RV64GC, Sv39) behind the names of headers/arch/machine.h. | riscv64 | 46 | 1 |
| `headers/arch/riscv64/platform.h` | Docstring: RISC-V platform services behind architecture-neutral names. | riscv64 | 3 | 1 |
| `headers/arch/riscv64/regs.h` | Docstring: RISC-V register values shared by assembly and C. | riscv64 | 29 | 2 |
| `headers/arch/x86/boot/bootdefs.h` | centralized configuration for the MiniOS two-stage boot path. | headers_arch_x86_boot | 180 | 17 |
| `headers/arch/x86/boot/uefi_tramp.h` | Docstring: uefi_tramp.h -- the x86 half of the UEFI loader: the jump into | headers_arch_x86_boot | 8 | 1 |
| `headers/arch/x86/cpu_ops.h` | Docstring: x86 CPU primitives behind architecture-neutral names. | x86 | 16 | 1 |
| `headers/arch/x86/cpu_setup.h` | per-CPU control-register setup shared by the BSP (kmain) | x86 | 3 | 2 |
| `headers/arch/x86/hal_io.h` | Docstring: x86 port I/O hardware abstraction contract. | x86 | 30 | 6 |
| `headers/arch/x86/mmu_ops.h` | Docstring: x86 MMU primitives behind architecture-neutral names. | x86 | 6 | 2 |
| `headers/arch/x86/msr.h` | Model-Specific Register access for x86-64. | x86 | 9 | 7 |
| `headers/arch/x86/platform.h` | Docstring: PC platform services behind architecture-neutral names. | x86 | 21 | 1 |
| `headers/arch/x86/port_io.h` | Docstring: x86 port I/O accessors and the deadline-bounded port poll. | x86 | 9 | 2 |
| `headers/arena.h` | Docstring: bump arena for MiniOS, kernel and ring-3 alike. | headers | 15 | 2 |
| `headers/audio.h` | Unified audio API for MiniOS. | headers | 18 | 1 |
| `headers/avatar_data.h` | Docstring: Desktop profile avatar, generated by tools/gen_avatar.py. | headers | 2 | 1 |
| `headers/batch.h` | Docstring: batch.h -- Batched synchronous syscall submission. | headers | 12 | 3 |
| `headers/block.h` | Block device abstraction for MiniFS. | headers | 15 | 9 |
| `headers/cred.h` | Docstring: cred.h -- Unix credentials and their transition rules. | headers | 21 | 4 |
| `headers/desktop_icons.h` | embedded icon pixel data for desktop shortcuts. | headers | 3 | 1 |
| `headers/desktop_shortcuts.h` | configurable desktop icon shortcuts. | headers | 27 | 1 |
| `headers/dhcp_msg.h` | Docstring: dhcp_msg.h - DHCP client messages (RFC 2131, RFC 2132). | headers | 30 | 3 |
| `headers/driver.h` | Strategy pattern for hardware drivers (thesis correction 2). | headers | 16 | 13 |
| `headers/drivers/ahci.h` | Docstring: drivers/ahci.h -- AHCI (SATA) host controller, polled. | headers_drivers | 11 | 5 |
| `headers/drivers/bochs_vbe.h` | Docstring: bochs_vbe.h - DISPI mode setting (QEMU, Bochs, VirtualBox). | headers_drivers | 3 | 3 |
| `headers/drivers/intel_nic.h` | Docstring: drivers/intel_nic.h -- Intel Gigabit Ethernet boundary | headers_drivers | 8 | 2 |
| `headers/drivers/kbd.h` | Keyboard layout: US qwerty (default) or Spanish (Spain) qwerty. | headers_drivers | 24 | 12 |
| `headers/drivers/modifiers.h` | Docstring: Unified modifier tracking for cooked and raw paths. | headers_drivers | 11 | 4 |
| `headers/drivers/mouse.h` | Docstring: mouse.h -- boundary of the PS/2 mouse device driver | headers_drivers | 4 | 2 |
| `headers/drivers/nvme.h` | nvme_read_sectors: Docstring: Any count is accepted and split into device commands. | headers_drivers | 9 | 4 |
| `headers/drivers/pci.h` | Docstring: drivers/pci.h -- PCI configuration-space access. | headers_drivers | 55 | 9 |
| `headers/drivers/ps2_regs.h` | Docstring: Register, command and packet constants of the PS/2 controller | headers_drivers | 34 | 3 |
| `headers/drivers/usbblk.h` | Docstring: drivers/usbblk.h -- boundary of the USB mass-storage driver. | headers_drivers | 13 | 6 |
| `headers/drivers/usbhid.h` | Docstring: drivers/usbhid.h -- boundary of the USB HID boot-protocol driver. | headers_drivers | 33 | 6 |
| `headers/drivers/virtio_blk.h` | Docstring: drivers/virtio_blk.h -- virtio-blk boundary. | headers_drivers | 7 | 5 |
| `headers/drivers/virtio_mmio.h` | Docstring: Polled virtio over memory-mapped registers. | headers_drivers | 17 | 3 |
| `headers/drivers/virtio_net.h` | Docstring: drivers/virtio_net.h -- virtio-net boundary. | headers_drivers | 9 | 4 |
| `headers/drivers/xhci.h` | Docstring: drivers/xhci.h -- boundary of the xHCI host controller driver. | headers_drivers | 51 | 9 |
| `headers/editor.h` | the built-in line editor contract. | headers | 2 | 2 |
| `headers/exec_image.h` | Docstring: exec_image.h -- the image half of execve (kernel/exec_image.c, | headers | 8 | 2 |
| `headers/ext4.h` | Read-only ext4 loopback/device driver. | headers | 16 | 4 |
| `headers/fat32.h` | Read-only FAT32 loopback driver over ramdisk/MiniFS images. | headers | 16 | 4 |
| `headers/fdt.h` | Docstring: Flattened device tree reader (drivers/fdt.c). | headers | 7 | 8 |
| `headers/fsimg.h` | One image backend for read-only filesystem drivers. | headers | 6 | 5 |
| `headers/futex.h` | Docstring: futex.h -- Fast userspace mutex sleep/wake contract. | headers | 28 | 5 |
| `headers/httpd.h` | Docstring: httpd.h -- Minimal static HTTP/1.0 server contract. | headers | 10 | 2 |
| `headers/ide.h` | IDE/ATA PIO driver for MiniOS. | headers | 35 | 7 |
| `headers/kernel.h` | The user-window memory layout (load base, stack, brk cap, graphics | headers | 450 | 6 |
| `headers/kernel/console_in.h` | Docstring: console_in.h -- boundary of the console input device | headers_kernel | 12 | 4 |
| `headers/kernel/vga_cursor.h` | Docstring: vga_cursor.h -- boundary of the pointer sprite layer | headers_kernel | 10 | 2 |
| `headers/ksignal.h` | Docstring: ksignal.h -- Linux x86-64 signal ABI and pure helpers. | headers | 120 | 8 |
| `headers/ktime.h` | pure time-conversion helpers shared by the kernel clock | headers | 3 | 9 |
| `headers/ldso.h` | Docstring: headers/ldso.h -- minimal dynamic-linking (T8 ld.so) contract. | headers | 45 | 5 |
| `headers/leakcheck.h` | Docstring: allocation tracker for MiniOS, STB leakcheck lineage. | headers | 24 | 3 |
| `headers/lz4_kernel.h` | - | headers | 4 | 4 |
| `headers/minifetch.h` | Docstring: minifetch.h -- neofetch-style system screen contract. | headers | 2 | 2 |
| `headers/minifs.h` | MiniFS: a minimal Unix-like filesystem for MiniOS. | headers | 86 | 21 |
| `headers/net.h` | net_counters: net_connect / socket fds are NET_FD_BASE + index for Linux syscalls and *... | headers | 122 | 18 |
| `headers/net/net_config.h` | Docstring: net_config.h - this machine's IPv4 configuration | headers_net | 16 | 6 |
| `headers/net/rtl8139.h` | rtl_present: rtl8139 NIC driver interface. | headers_net | 8 | 2 |
| `headers/panic.h` | Docstring: panic.h -- Kernel panic backtrace contract (header-only). | headers | 5 | 2 |
| `headers/pcache.h` | Docstring: pcache.h -- page cache for MiniFS, slice 1 (store only). | headers | 17 | 10 |
| `headers/pcm2.h` | low-latency PCM audio path over SB16 single-cycle DMA. | headers | 21 | 6 |
| `headers/pcm_ring.h` | single-producer/single-consumer byte ring for PCM audio. | headers | 7 | 2 |
| `headers/pcspk.h` | - | headers | 11 | 5 |
| `headers/percpu_rq.h` | Docstring: percpu_rq.h -- Per-CPU runqueues with work stealing. | headers | 15 | 5 |
| `headers/perm.h` | Docstring: perm.h -- Unix permission bits, checked once. | headers | 11 | 8 |
| `headers/pipe.h` | Docstring: pipe.h -- Kernel pipe ring contract (header-only). | headers | 17 | 4 |
| `headers/pledge.h` | Docstring: pledge.h -- the native sandbox: promises and unveiled paths | headers | 15 | 8 |
| `headers/pledge_calls.h` | Docstring: pledge_calls.h -- which promise each system call needs, for the | headers | 25 | 1 |
| `headers/proc_sec.h` | Docstring: proc_sec.h -- per-process security state behind the Linux | headers | 15 | 10 |
| `headers/procfs.h` | Docstring: procfs.h -- the read-only /proc files (fs/procfs.c, | headers | 6 | 3 |
| `headers/pty.h` | Docstring: Pseudo-terminal pair contract (/dev/ptmx, /dev/pts/N), the | headers | 20 | 5 |
| `headers/qga.h` | - | headers | 29 | 1 |
| `headers/randmix.h` | entropy mixer for getrandom (318). | headers | 2 | 4 |
| `headers/rcu.h` | Docstring: rcu.h -- Read-copy-update, lite epoch edition. | headers | 17 | 4 |
| `headers/rtc.h` | rtc_days_from_civil: Days since 1970-01-01 for a civil date (Howard Hinnant's algorithm, pure... | headers | 7 | 8 |
| `headers/sanitize.h` | Docstring: sanitize.h -- Single choke point for syscall argument checks. | headers | 5 | 11 |
| `headers/sb16.h` | Sound Blaster 16 DMA audio driver contract. | headers | 28 | 7 |
| `headers/sched.h` | Forward: full view lives in kernel.h (needs KFILE first); the PCB | headers | 211 | 49 |
| `headers/seccomp_bpf.h` | Docstring: seccomp_bpf.h -- classic BPF checker and interpreter for | headers | 60 | 3 |
| `headers/select_map.h` | Docstring: select_map.h -- fd_set <-> pollfd translation for select(2). | headers | 16 | 3 |
| `headers/settings.h` | Docstring: settings.h - system settings, live and persistent. | headers | 15 | 11 |
| `headers/settings_model.h` | Docstring: settings_model.h - pure rules of the system settings. | headers | 22 | 6 |
| `headers/shell.h` | shared shell constants and the line reader/parser reused by | headers | 9 | 3 |
| `headers/sign.h` | Docstring: sign.h -- MiniOS binary signing contract. | headers | 14 | 3 |
| `headers/smp.h` | SMP bring-up: wake the application processors (APs) via the LAPIC INIT/SIPI | headers | 12 | 5 |
| `headers/spawn.h` | Docstring: Scalar shared-window view saved across a child run. | headers | 10 | 8 |
| `headers/spinlock.h` | Lightweight spinlock for MiniOS kernel. | headers | 19 | 9 |
| `headers/startmenu.h` | Docstring: startmenu.h -- the desktop's start menu (docs/spec/desktop.md, "Start menu"). | headers | 12 | 4 |
| `headers/startmenu_model.h` | Docstring: startmenu_model.h -- the start menu without pixels | headers | 26 | 2 |
| `headers/sync.h` | Blocking synchronization primitives (roadmap Phase 3.1). | headers | 38 | 8 |
| `headers/syscall_asm.h` | numeric contract for arch/x86/syscall_entry.S. | headers | 13 | 2 |
| `headers/syscalls_desktop.h` | Docstring: Desktop system calls shared by the architectures | headers | 23 | 5 |
| `headers/syscalls_proc.h` | process-management syscall handlers shared with the | headers | 28 | 4 |
| `headers/tick.h` | Docstring: Tick listener bus contract. | headers | 16 | 3 |
| `headers/tlb.h` | cross-CPU TLB shootdown (docs/spec/smp-sched.md, "TLB shootdown"). | headers | 7 | 6 |
| `headers/tls.h` | tls_free_fd: Kernel built without the TLS engine (net/tls*.c unlinked): no session can ever... | headers | 73 | 6 |
| `headers/tls_port.h` | Portability shim between the MiniOS kernel and the host-side test | headers | 49 | 5 |
| `headers/tls_roots.h` | embedded CA roots (DER), generated by mkroots.sh. | headers | 0 | 1 |
| `headers/tty.h` | Terminal line discipline and termios state (docs/spec/users.md). | headers | 39 | 11 |
| `headers/ui_font.h` | Docstring: ui_font.h -- antialiased interface font (docs/spec/desktop.md, | headers | 21 | 5 |
| `headers/vga_fb.h` | Framebuffer geometry. | headers | 200 | 28 |
| `headers/vga_fx.h` | Docstring: DOOM-melt desktop effect contract for MiniOS. | headers | 25 | 3 |
| `headers/vma.h` | vma_ctx_t: Per-process VMA context (multitask foundation): every non-CLONE_VM process owns its... | headers | 26 | 8 |
| `headers/wm_blur.h` | Docstring: Frosted-glass box blur for the MiniOS desktop. | headers | 12 | 2 |
| `headers/wm_chrome.h` | Docstring: Window chrome pixel math for the MiniOS desktop. | headers | 19 | 3 |
| `headers/wm_dock.h` | Docstring: Dock magnification math for the MiniOS desktop. | headers | 13 | 2 |
| `headers/wm_events.h` | Docstring: Window event contract for the MiniOS desktop. | headers | 39 | 3 |
| `headers/wm_focus.h` | Docstring: Focus manager contract for the MiniOS desktop. | headers | 5 | 2 |
| `headers/wm_geom.h` | Docstring: Window geometry contract for the MiniOS desktop. | headers | 15 | 3 |
| `headers/wm_gfxview.h` | Docstring: Graphics-window view contract for the MiniOS desktop. | headers | 16 | 2 |
| `headers/wm_jelly.h` | Docstring: Wobbly-window spring mesh contract for the MiniOS desktop. | headers | 14 | 2 |
| `headers/wm_layout.h` | Docstring: Unified layout contract for the MiniOS desktop. | headers | 16 | 4 |
| `headers/wm_notify.h` | Docstring: Focus event bus for the MiniOS desktop. | headers | 9 | 4 |
| `headers/wm_render.h` | Docstring: Render pipeline contract for the MiniOS desktop. | headers | 5 | 2 |
| `headers/wm_tiling.h` | Docstring: Tiling layout contract for the MiniOS desktop. | headers | 3 | 2 |
| `headers/wm_window.h` | Docstring: Unified window contract for the MiniOS desktop. | headers | 10 | 4 |
| `headers/zip.h` | — MiniOS integration API for the miniz zip library. | headers | 3 | 2 |
| `kernel.c` | Mediator: boot orchestration and the syscall trampoline. | root | 17 | 0 |
| `kernel/abi.c` | Docstring: kernel/abi.c -- Boot-time ABI manifest gate. | kernel | 3 | 0 |
| `kernel/acpi.c` | Docstring: Pure ACPI table parser (contract in headers/acpi.h). | kernel | 69 | 0 |
| `kernel/acpi_hw.c` | Docstring: ACPI platform glue (contract in headers/acpi_hw.h). | kernel | 33 | 0 |
| `kernel/batch.c` | Docstring: kernel/batch.c -- Ordered batch executor. | kernel | 1 | 0 |
| `kernel/clip.c` | Docstring: kernel/clip.c -- Shared text clipboard. | kernel | 4 | 0 |
| `kernel/console.c` | Execution-context output: text console, capture, libc names. | kernel | 33 | 0 |
| `kernel/console_in.c` | Docstring: Console input device (kernel/console_in.c). | kernel | 33 | 0 |
| `kernel/cred.c` | Docstring: cred.c -- Unix credential transitions shared by the syscall | kernel | 14 | 0 |
| `kernel/cvm_host.c` | kout_sink: Output sink for kformat: a stream (FILE*) or a bounded buffer. | kernel | 70 | 0 |
| `kernel/ed25519.c` | Docstring: kernel/ed25519.c -- Ed25519 signature verification. | kernel | 36 | 0 |
| `kernel/editor.c` | edit_list: List a (possibly empty) range [start, end], both 1-based inclusive. | kernel | 22 | 0 |
| `kernel/exec.c` | Process execution: setjmp/longjmp, k_exec_user, k_run_rel, kexit. | kernel | 10 | 0 |
| `kernel/exec_image.c` | Docstring: exec_image.c -- program windows shared between processes. | kernel | 18 | 0 |
| `kernel/futex.c` | Docstring: kernel/futex.c -- Kernel side of the futex contract. | kernel | 10 | 0 |
| `kernel/kfd_io.c` | Docstring: Linux read, write and poll on an open description, for every | kernel | 4 | 0 |
| `kernel/klog.c` | Structured kernel logging with levels and subsystems. | kernel | 6 | 0 |
| `kernel/ldso_parse.c` | Docstring: kernel/ldso_parse.c -- pure dynamic-table parsing (T8 ld.so). | kernel | 20 | 1 |
| `kernel/loader.c` | ldso_read_file: Read a whole library file by DT_NEEDED name: exact path first, then the... | kernel | 63 | 0 |
| `kernel/lz4_kernel.c` | - | kernel | 10 | 0 |
| `kernel/minifetch.c` | Docstring: kernel/minifetch.c -- neofetch-style system screen. | kernel | 6 | 0 |
| `kernel/mm.c` | kallocator_init: Build the heap over [HEAP_BASE, HEAP_BASE + kheap_size): the layout maximum... | kernel | 33 | 0 |
| `kernel/mm/cow.c` | Docstring: kernel/mm/cow.c -- Copy-on-write fork support. | mm | 28 | 0 |
| `kernel/mm/paging.c` | Page table management for the user window and per-process KPTI. | mm | 35 | 0 |
| `kernel/mm/swap.c` | Swap-out/swap-in for the user window (LZ4-compressed disk swap). | mm | 19 | 0 |
| `kernel/mm/tlb.c` | cross-CPU TLB shootdown (docs/spec/smp-sched.md, "TLB shootdown"). | mm | 5 | 0 |
| `kernel/panic.c` | Docstring: kernel/panic.c -- Kernel panic screen. | kernel | 4 | 0 |
| `kernel/percpu_rq.c` | Docstring: kernel/percpu_rq.c -- Per-CPU runqueue hints and stealing. | kernel | 9 | 0 |
| `kernel/perm.c` | Docstring: perm.c -- Unix permission decision shared by the VFS and the | kernel | 3 | 0 |
| `kernel/pledge.c` | Docstring: pledge.c -- promises and unveiled paths (headers/pledge.h, | kernel | 64 | 0 |
| `kernel/printf.c` | - | kernel | 10 | 0 |
| `kernel/proc_sec.c` | Docstring: proc_sec.c -- per-process security state: the Linux seccomp | kernel | 61 | 0 |
| `kernel/pty.c` | Docstring: kernel/pty.c -- pseudo-terminal pairs (/dev/ptmx, /dev/pts/N). | kernel | 30 | 0 |
| `kernel/rcu.c` | Docstring: kernel/rcu.c -- Epoch grace periods over scheduler ticks. | kernel | 14 | 0 |
| `kernel/redirect.c` | - | kernel | 5 | 0 |
| `kernel/sched.c` | trap_frame_t: 1 when cpu's idle context runs on the kernel tables (the `smp` builtin * reports... | kernel | 165 | 0 |
| `kernel/scrollback.c` | Console scrollback ring buffer. | kernel | 8 | 0 |
| `kernel/seccomp_bpf.c` | Docstring: seccomp_bpf.c -- classic BPF checker and interpreter for Linux | kernel | 12 | 0 |
| `kernel/select.c` | Docstring: select(2) and pselect6(2) over net_sys_poll, for every port. | kernel | 46 | 11 |
| `kernel/serial.c` | COM1 16550 UART driver. | kernel | 13 | 0 |
| `kernel/settings.c` | Docstring: settings.c - live system settings (docs/spec/desktop.md). | kernel | 48 | 0 |
| `kernel/shell.c` | ShellRunDir: Runnable-file lookup: a bare name is mapped to a toolchain directory by its suffix... | kernel | 104 | 0 |
| `kernel/signal.c` | Docstring: signal.c -- per-process signal state and Linux ABI delivery. | kernel | 29 | 6 |
| `kernel/spawn.c` | Docstring: Save the caller shared-window view into ctx. | kernel | 10 | 0 |
| `kernel/startmenu.c` | Docstring: startmenu.c -- draws and drives the start menu | kernel | 31 | 0 |
| `kernel/string.c` | Kernel string and memory functions. | kernel | 21 | 0 |
| `kernel/symtab.c` | - | kernel | 7 | 0 |
| `kernel/sync.c` | Blocking synchronization primitives (roadmap Phase 3.1). | kernel | 28 | 0 |
| `kernel/syscalls.c` | Linux x86-64 syscall dispatcher and SYS_SPAWN. | kernel | 318 | 0 |
| `kernel/syscalls_desktop.c` | Docstring: Native system calls of a desktop program: display, keyboard, | kernel | 26 | 0 |
| `kernel/syscalls_proc.c` | Process-management syscall handlers. | kernel | 38 | 0 |
| `kernel/tick.c` | Docstring: Tick listener bus implementation. | kernel | 11 | 0 |
| `kernel/time.c` | ktime_us: Microsecond resolution over the same calibrated ratio (Phase 0.2/0.3: clock_gettime... | kernel | 4 | 0 |
| `kernel/tty.c` | - | kernel | 14 | 0 |
| `kernel/ui_font.c` | Docstring: ui_font.c -- interface text for the desktop (ui_font.h). | kernel | 11 | 0 |
| `kernel/vga_cursor.c` | Docstring: Hardware pointer sprite layer (kernel/vga_cursor.c). | kernel | 14 | 0 |
| `kernel/vga_fb.c` | chrome_tint_t: Docstring: Translucent terminal backdrop: the desktop behind a window's content... | kernel | 314 | 0 |
| `kernel/vga_fx.c` | DOOM-melt desktop effects (see headers/vga_fx.h for the contract). | kernel | 9 | 0 |
| `mcp/__init__.py` | - | mcp | 0 | 0 |
| `mcp/mcp_dbg_driver.py` | Debug driver: boot MiniOS through the MCP bridge and run freedom. | mcp | 6 | 0 |
| `mcp/mcp_dogfood.py` | Dogfood: drive minios_mcp.py over stdio JSON-RPC and install the freedom addon from a git repo... | mcp | 6 | 0 |
| `mcp/minios_addons.py` | MiniOS addon marketplace (lazyaddons-style). | mcp | 16 | 1 |
| `mcp/minios_mcp.py` | MiniOS MCP bridge. | mcp | 51 | 0 |
| `mcp/mutate_mcp.sh` | Mutation testing for the MiniOS MCP bridge. | mcp | 1 | 0 |
| `mcp/test_minios_mcp.py` | Unit and BDD suite for the MiniOS MCP bridge. | mcp | 107 | 0 |
| `net/net.c` | MiniOS network stack: virtio-net preferred, rtl8139 fallback, under | net | 191 | 0 |
| `net/net_config.c` | Docstring: net_config.c - IPv4 configuration over DHCP. | net | 27 | 0 |
| `net/rtl8139.c` | outl_port: Byte/word port I/O comes from kernel.h (outb/inb/outw/inw, same asm). * Only the... | net | 29 | 0 |
| `net/tls.c` | TLS 1.2 client sessions for MiniOS. | net | 27 | 0 |
| `net/tls_crypto.c` | the crypto behind the kernel TLS 1.2 client. | net | 78 | 0 |
| `net/tls_x509.c` | minimal X.509 DER parsing and chain verification. | net | 23 | 0 |
| `progs/asm/aes.s` | - | asm | 30 | 0 |
| `progs/asm/cp.s` | - | asm | 2 | 0 |
| `progs/asm/cvmfmt.s` | - | asm | 4 | 0 |
| `progs/asm/fib.s` | - | asm | 3 | 0 |
| `progs/asm/freedom.s` | - | asm | 92 | 0 |
| `progs/asm/grep.s` | - | asm | 5 | 0 |
| `progs/asm/head.s` | - | asm | 4 | 0 |
| `progs/asm/http.s` | - | asm | 3 | 0 |
| `progs/asm/json.s` | - | asm | 32 | 0 |
| `progs/asm/ldhello.s` | - | asm | 2 | 0 |
| `progs/asm/lz4.s` | - | asm | 7 | 0 |
| `progs/asm/lzss.s` | - | asm | 30 | 0 |
| `progs/asm/mtop.s` | - | asm | 36 | 0 |
| `progs/asm/sign.s` | - | asm | 85 | 0 |
| `progs/asm/sort.s` | - | asm | 5 | 0 |
| `progs/asm/tail.s` | - | asm | 4 | 0 |
| `progs/asm/tee.s` | - | asm | 2 | 0 |
| `progs/asm/uniq.s` | - | asm | 3 | 0 |
| `progs/asm/w1.s` | - | asm | 2 | 0 |
| `progs/asm/wc.s` | - | asm | 5 | 0 |
| `progs/bsdsec.h` | Docstring: bsdsec.h -- pledge(2) and unveil(2) for C programs | progs | 3 | 5 |
| `progs/bx3dedit/bx3dedit.c` | BX3D tile-map editor for MiniOS. | misc | 58 | 0 |
| `progs/bxplay/bxplay.c` | live BX3D map player for the BXM1 text grids (ring 3, ELF). | misc | 74 | 0 |
| `progs/doomedit/doomedit.c` | tile map editor that builds playable Doom PWADs. | misc | 108 | 0 |
| `progs/doomgeneric/am_map.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 87 | 0 |
| `progs/doomgeneric/am_map.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 8 | 5 |
| `progs/doomgeneric/config.h` | config.hin. | doomgeneric | 16 | 11 |
| `progs/doomgeneric/d_englsh.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 286 | 1 |
| `progs/doomgeneric/d_event.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 0 |
| `progs/doomgeneric/d_event.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 13 |
| `progs/doomgeneric/d_items.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 0 | 0 |
| `progs/doomgeneric/d_items.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 2 |
| `progs/doomgeneric/d_iwad.c` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 27 | 0 |
| `progs/doomgeneric/d_iwad.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 14 | 4 |
| `progs/doomgeneric/d_loop.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 18 | 0 |
| `progs/doomgeneric/d_loop.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 10 | 4 |
| `progs/doomgeneric/d_main.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 29 | 0 |
| `progs/doomgeneric/d_main.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 8 | 6 |
| `progs/doomgeneric/d_mode.c` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 6 | 0 |
| `progs/doomgeneric/d_mode.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 6 |
| `progs/doomgeneric/d_net.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 8 | 0 |
| `progs/doomgeneric/d_player.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 4 |
| `progs/doomgeneric/d_textur.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 0 |
| `progs/doomgeneric/d_think.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 3 |
| `progs/doomgeneric/d_ticcmd.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 6 |
| `progs/doomgeneric/deh_main.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 12 | 19 |
| `progs/doomgeneric/deh_misc.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 49 | 5 |
| `progs/doomgeneric/deh_str.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 11 | 7 |
| `progs/doomgeneric/doom.h` | - | doomgeneric | 2 | 0 |
| `progs/doomgeneric/doomdata.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 11 | 2 |
| `progs/doomgeneric/doomdef.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 0 | 0 |
| `progs/doomgeneric/doomdef.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 9 | 41 |
| `progs/doomgeneric/doomfeatures.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 2 | 11 |
| `progs/doomgeneric/doomgeneric.c` | - | doomgeneric | 1 | 0 |
| `progs/doomgeneric/doomgeneric.h` | - | doomgeneric | 10 | 11 |
| `progs/doomgeneric/doomgeneric_minios.c` | MiniOS platform layer for doomgeneric. | doomgeneric | 29 | 0 |
| `progs/doomgeneric/doomgeneric_sdl.c` | doomgeneric for soso os | doomgeneric | 10 | 0 |
| `progs/doomgeneric/doomgeneric_soso.c` | doomgeneric for soso os | doomgeneric | 13 | 0 |
| `progs/doomgeneric/doomgeneric_sosox.c` | doomgeneric for soso os (nano-x version) TODO: get keys from X, not using direct keyboard access! | doomgeneric | 12 | 0 |
| `progs/doomgeneric/doomgeneric_win.c` | - | doomgeneric | 10 | 0 |
| `progs/doomgeneric/doomgeneric_xlib.c` | - | doomgeneric | 9 | 0 |
| `progs/doomgeneric/doomkeys.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 59 | 17 |
| `progs/doomgeneric/doomstat.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 0 | 0 |
| `progs/doomgeneric/doomstat.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 68 | 34 |
| `progs/doomgeneric/doomtype.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 14 | 50 |
| `progs/doomgeneric/dstrings.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 0 | 0 |
| `progs/doomgeneric/dstrings.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 11 |
| `progs/doomgeneric/dummy.c` | - | doomgeneric | 1 | 0 |
| `progs/doomgeneric/f_finale.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 18 | 0 |
| `progs/doomgeneric/f_finale.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 2 |
| `progs/doomgeneric/f_wipe.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 10 | 0 |
| `progs/doomgeneric/f_wipe.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 2 |
| `progs/doomgeneric/g_game.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 54 | 0 |
| `progs/doomgeneric/g_game.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 22 | 11 |
| `progs/doomgeneric/gusconf.c` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 10 | 0 |
| `progs/doomgeneric/gusconf.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 3 | 1 |
| `progs/doomgeneric/hu_lib.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 22 | 0 |
| `progs/doomgeneric/hu_lib.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 24 | 2 |
| `progs/doomgeneric/hu_stuff.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 24 | 0 |
| `progs/doomgeneric/hu_stuff.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 17 | 6 |
| `progs/doomgeneric/i_cdmus.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 9 | 0 |
| `progs/doomgeneric/i_cdmus.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 18 | 1 |
| `progs/doomgeneric/i_endoom.c` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 3 | 0 |
| `progs/doomgeneric/i_endoom.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 1 |
| `progs/doomgeneric/i_input.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 0 |
| `progs/doomgeneric/i_joystick.c` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 10 | 0 |
| `progs/doomgeneric/i_joystick.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 18 | 4 |
| `progs/doomgeneric/i_main.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 0 |
| `progs/doomgeneric/i_minios_sound.c` | audio_pump: SFX are muted on pcm2 (music only): effect tones ruined the melody, so audio_pump... | doomgeneric | 54 | 0 |
| `progs/doomgeneric/i_scale.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 39 | 0 |
| `progs/doomgeneric/i_scale.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 18 | 1 |
| `progs/doomgeneric/i_sound.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 34 | 0 |
| `progs/doomgeneric/i_sound.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 30 | 5 |
| `progs/doomgeneric/i_swap.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 8 | 14 |
| `progs/doomgeneric/i_system.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 21 | 0 |
| `progs/doomgeneric/i_system.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 12 | 38 |
| `progs/doomgeneric/i_timer.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 0 |
| `progs/doomgeneric/i_timer.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 9 |
| `progs/doomgeneric/i_video.c` | Emacs style mode select   -*- C++ -*- | doomgeneric | 31 | 0 |
| `progs/doomgeneric/i_video.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 41 | 18 |
| `progs/doomgeneric/icon.c` | - | doomgeneric | 0 | 0 |
| `progs/doomgeneric/info.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 74 | 0 |
| `progs/doomgeneric/info.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 4 |
| `progs/doomgeneric/m_argv.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 0 |
| `progs/doomgeneric/m_argv.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 24 |
| `progs/doomgeneric/m_bbox.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 0 |
| `progs/doomgeneric/m_bbox.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 7 |
| `progs/doomgeneric/m_cheat.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 0 |
| `progs/doomgeneric/m_cheat.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 5 |
| `progs/doomgeneric/m_config.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 26 | 0 |
| `progs/doomgeneric/m_config.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 12 | 7 |
| `progs/doomgeneric/m_controls.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 9 | 0 |
| `progs/doomgeneric/m_controls.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 119 | 5 |
| `progs/doomgeneric/m_fixed.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 0 |
| `progs/doomgeneric/m_fixed.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 9 |
| `progs/doomgeneric/m_menu.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 68 | 0 |
| `progs/doomgeneric/m_menu.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 5 |
| `progs/doomgeneric/m_misc.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 22 | 0 |
| `progs/doomgeneric/m_misc.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 14 | 25 |
| `progs/doomgeneric/m_random.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 0 |
| `progs/doomgeneric/m_random.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 13 |
| `progs/doomgeneric/memio.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 9 | 0 |
| `progs/doomgeneric/memio.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 10 | 1 |
| `progs/doomgeneric/net_client.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 21 | 2 |
| `progs/doomgeneric/net_dedicated.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 2 | 1 |
| `progs/doomgeneric/net_defs.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 28 | 9 |
| `progs/doomgeneric/net_gui.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 2 | 1 |
| `progs/doomgeneric/net_io.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 9 | 1 |
| `progs/doomgeneric/net_loop.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 3 | 1 |
| `progs/doomgeneric/net_packet.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 9 | 0 |
| `progs/doomgeneric/net_query.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 12 | 2 |
| `progs/doomgeneric/net_sdl.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 2 | 1 |
| `progs/doomgeneric/net_server.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 6 | 1 |
| `progs/doomgeneric/p_ceilng.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 0 |
| `progs/doomgeneric/p_doors.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 10 | 0 |
| `progs/doomgeneric/p_enemy.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 68 | 0 |
| `progs/doomgeneric/p_floor.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 0 |
| `progs/doomgeneric/p_inter.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 10 | 0 |
| `progs/doomgeneric/p_inter.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 1 | 2 |
| `progs/doomgeneric/p_lights.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 11 | 0 |
| `progs/doomgeneric/p_local.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 91 | 24 |
| `progs/doomgeneric/p_map.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 24 | 0 |
| `progs/doomgeneric/p_maputl.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 19 | 0 |
| `progs/doomgeneric/p_mobj.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 21 | 0 |
| `progs/doomgeneric/p_mobj.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 4 |
| `progs/doomgeneric/p_plats.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 0 |
| `progs/doomgeneric/p_pspr.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 35 | 0 |
| `progs/doomgeneric/p_pspr.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 2 |
| `progs/doomgeneric/p_saveg.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 58 | 0 |
| `progs/doomgeneric/p_saveg.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 16 | 4 |
| `progs/doomgeneric/p_setup.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 17 | 0 |
| `progs/doomgeneric/p_setup.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 2 |
| `progs/doomgeneric/p_sight.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 0 |
| `progs/doomgeneric/p_spec.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 31 | 0 |
| `progs/doomgeneric/p_spec.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 94 | 1 |
| `progs/doomgeneric/p_switch.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 4 | 0 |
| `progs/doomgeneric/p_telept.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 1 | 0 |
| `progs/doomgeneric/p_tick.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 0 |
| `progs/doomgeneric/p_tick.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 1 |
| `progs/doomgeneric/p_user.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 8 | 0 |
| `progs/doomgeneric/r_bsp.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 11 | 0 |
| `progs/doomgeneric/r_bsp.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 20 | 1 |
| `progs/doomgeneric/r_data.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 17 | 0 |
| `progs/doomgeneric/r_data.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 7 |
| `progs/doomgeneric/r_defs.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 25 | 3 |
| `progs/doomgeneric/r_draw.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 20 | 0 |
| `progs/doomgeneric/r_draw.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 32 | 2 |
| `progs/doomgeneric/r_local.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 1 | 15 |
| `progs/doomgeneric/r_main.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 20 | 0 |
| `progs/doomgeneric/r_main.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 36 | 2 |
| `progs/doomgeneric/r_plane.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 9 | 0 |
| `progs/doomgeneric/r_plane.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 15 | 2 |
| `progs/doomgeneric/r_segs.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 0 |
| `progs/doomgeneric/r_segs.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 1 |
| `progs/doomgeneric/r_sky.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 1 | 0 |
| `progs/doomgeneric/r_sky.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 6 |
| `progs/doomgeneric/r_state.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 45 | 17 |
| `progs/doomgeneric/r_things.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 17 | 0 |
| `progs/doomgeneric/r_things.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 22 | 2 |
| `progs/doomgeneric/s_sound.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 25 | 0 |
| `progs/doomgeneric/s_sound.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 15 | 22 |
| `progs/doomgeneric/sha1.c` | SHA1 hash function | doomgeneric | 19 | 0 |
| `progs/doomgeneric/sha1.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 9 | 5 |
| `progs/doomgeneric/sounds.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 0 |
| `progs/doomgeneric/sounds.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 23 |
| `progs/doomgeneric/st_lib.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 11 | 0 |
| `progs/doomgeneric/st_lib.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 14 | 2 |
| `progs/doomgeneric/st_stuff.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 137 | 0 |
| `progs/doomgeneric/st_stuff.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 19 | 6 |
| `progs/doomgeneric/statdump.c` | - | doomgeneric | 11 | 0 |
| `progs/doomgeneric/statdump.h` | - | doomgeneric | 3 | 3 |
| `progs/doomgeneric/tables.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 1 | 0 |
| `progs/doomgeneric/tables.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 21 | 6 |
| `progs/doomgeneric/v_patch.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 2 |
| `progs/doomgeneric/v_video.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 32 | 0 |
| `progs/doomgeneric/v_video.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 27 | 15 |
| `progs/doomgeneric/w_checksum.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 3 | 0 |
| `progs/doomgeneric/w_checksum.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 2 | 2 |
| `progs/doomgeneric/w_file.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 6 | 0 |
| `progs/doomgeneric/w_file.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 7 | 3 |
| `progs/doomgeneric/w_file_stdc.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 0 |
| `progs/doomgeneric/w_main.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 1 | 0 |
| `progs/doomgeneric/w_main.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 1 | 2 |
| `progs/doomgeneric/w_merge.h` | Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it... | doomgeneric | 7 | 1 |
| `progs/doomgeneric/w_wad.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 16 | 0 |
| `progs/doomgeneric/w_wad.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 17 | 27 |
| `progs/doomgeneric/wi_stuff.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 68 | 0 |
| `progs/doomgeneric/wi_stuff.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 5 | 3 |
| `progs/doomgeneric/z_zone.c` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 18 | 0 |
| `progs/doomgeneric/z_zone.h` | Copyright(C) 1993-1996 Id Software, Inc. | doomgeneric | 13 | 40 |
| `progs/file/file.c` | Docstring: MiniOS file browser (Nuklear ring-3 app, MiniFS: file/file.elf). | file | 65 | 0 |
| `progs/file/file_assoc.h` | Docstring: dynamic association table for the MiniOS file browser. | file | 17 | 3 |
| `progs/font_ext.h` | Docstring: Extended 8x8 glyphs shared by the kernel text renderer and | progs | 3 | 2 |
| `progs/freedomui/big_stack.c` | run the FreeDom GUI on a Linux-sized stack | freedomui | 5 | 0 |
| `progs/freedomui/freedomui_minios.c` | freedomui_minios - Real FreeDom browser on MiniOS, DOOM/Q2G pattern. | freedomui | 62 | 1 |
| `progs/freedomui/gpu_unavailable.c` | FreeDom GPU executor entry points for a build without | freedomui | 2 | 0 |
| `progs/freedomui/media_unavailable.c` | FreeDom media decoder entry points for a build | freedomui | 2 | 0 |
| `progs/freedomui/platform_minios.c` | MiniOS implementation of FreeDom's gui/platform.h. | freedomui | 54 | 0 |
| `progs/freedomui/ps2_keymap.c` | pure PS/2 set 1 scancode to keysym translator (US layout). | freedomui | 82 | 0 |

Next: [INDEX_p2.md](INDEX_p2.md)
