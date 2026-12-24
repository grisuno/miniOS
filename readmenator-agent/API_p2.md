# API (page 2 of 25)
Previous: [API.md](API.md)

## arch/arm64/user.h
Depends on: `arch/arm64/arm64.h`
Imported by: `arch/arm64/linux_sys.c`, `arch/arm64/main.c`, `arch/arm64/platform.c`, `arch/arm64/process.c`, `arch/arm64/task.h`, `arch/arm64/user.c`
- `arm64_user_tables` (function) `arch/arm64/user.h:25` `void arm64_user_tables(unsigned long *l1);` -- Docstring: Hook the program windows into the boot page table; runs before * the MMU is on. l1 maps one gigabyte per...
- `arm64_space_shell` (function) `arch/arm64/user.h:30` `uspace_t *arm64_space_shell(void);`
- `arm64_space_new` (function) `arch/arm64/user.h:31` `uspace_t *arm64_space_new(void);`
- `arm64_space_current` (function) `arch/arm64/user.h:32` `uspace_t *arm64_space_current(void);`
- `arm64_space_use` (function) `arch/arm64/user.h:33` `void arm64_space_use(uspace_t *sp);`
- `arm64_space_share` (function) `arch/arm64/user.h:35` `uspace_t *arm64_space_share(uspace_t *sp);` -- Docstring: Address spaces.
- `arm64_space_delete` (function) `arch/arm64/user.h:36` `void arm64_space_delete(uspace_t *sp);`
- `arm64_space_fork` (function) `arch/arm64/user.h:38` `uspace_t *arm64_space_fork(void);` -- Docstring: Address spaces.
- `arm64_space_empty_shell` (function) `arch/arm64/user.h:40` `void arm64_space_empty_shell(void);` -- Docstring: Address spaces.
- `arm64_user_stack` (function) `arch/arm64/user.h:43` `unsigned long arm64_user_stack(int argc, char **argv, char **envp);` -- Docstring: Entry stack of the loaded program; 0 after printing why not. * envp 0 gives the environment of a login.
- `arm64_user_brk` (function) `arch/arm64/user.h:47` `long arm64_user_brk(unsigned long end);` -- Docstring: Address-space calls.
- `arm64_user_map` (function) `arch/arm64/user.h:48` `long arm64_user_map(unsigned long addr, unsigned long len, unsigned prot, int fixed);`
- `arm64_user_unmap` (function) `arch/arm64/user.h:49` `long arm64_user_unmap(unsigned long addr, unsigned long len);`
- `arm64_user_protect` (function) `arch/arm64/user.h:50` `long arm64_user_protect(unsigned long addr, unsigned long len, unsigned prot);`
- `memory` (function) `arch/arm64/user.h:52` `* limit writable memory (0 for none). */ long arm64_user_discard(unsigned long addr, unsigned long len);`
- `arm64_user_mark_file` (function) `arch/arm64/user.h:54` `void arm64_user_mark_file(unsigned long addr);`
- `arm64_user_data_max` (function) `arch/arm64/user.h:55` `void arm64_user_data_max(unsigned long bytes);`
- `arm64_user_writable` (function) `arch/arm64/user.h:57` `int arm64_user_writable(unsigned long p, unsigned long len);` -- Docstring: Zero anonymous pages again; note that a mapping holds a file; * limit writable memory (0 for none). long...
- `arm64_user_poke` (function) `arch/arm64/user.h:59` `int arm64_user_poke(unsigned long va, const void *src, unsigned long len);` -- Docstring: Zero anonymous pages again; note that a mapping holds a file; * limit writable memory (0 for none). long...
- `arm64_user_exit` (function) `arch/arm64/user.h:63` `void arm64_user_exit(int code) __attribute__((noreturn));` -- Docstring: End the running program, all its threads; does not return. * Callable from its system calls and from an...
- `arm64_task_exit` (function) `arch/arm64/user.h:67` `void arm64_task_exit(int code, int whole_program) __attribute__((noreturn));` -- Docstring: The same for exit (every thread or only the caller): its parent * sees an exit code, not a signal.
- `arm64_desktop_turn` (function) `arch/arm64/user.h:71` `void arm64_desktop_turn(void);` -- Docstring: Run the desktop (clock, pointer, dock) when it is due.
- `arm64_check_interrupt` (function) `arch/arm64/user.h:74` `void arm64_check_interrupt(void);` -- Docstring: End the foreground program and what it forked when Ctrl+C is * waiting on its terminal.
- `arm64_terminal_signal` (function) `arch/arm64/user.h:76` `void arm64_terminal_signal(int group, int sig);` -- Docstring: End the foreground program and what it forked when Ctrl+C is * waiting on its terminal. void...
- `arm64_program_begin` (function) `arch/arm64/user.h:79` `void arm64_program_begin(const char *name);` -- Docstring: Around a foreground program: its task state, and at its end the * wait for its threads.
- `arm64_program_end` (function) `arch/arm64/user.h:80` `int arm64_program_end(int code);`
- `arm64_user_owns` (function) `arch/arm64/user.h:84` `int arm64_user_owns(unsigned long va);` -- Docstring: 1 when va belongs to the running program: a kernel fault there is * the program's fault.
- `arm64_syscall` (function) `arch/arm64/user.h:87` `long arm64_syscall(arm64_frame_t *f);` -- Docstring: 1 when va belongs to the running program: a kernel fault there is * the program's fault. int...
- `arm64_syscall_start` (function) `arch/arm64/user.h:91` `void arm64_syscall_start(int terminal);` -- Docstring: Descriptor table and working directory of the current program.
- `arm64_syscall_finish` (function) `arch/arm64/user.h:92` `void arm64_syscall_finish(int terminal);`
- `arm64_files_new` (function) `arch/arm64/user.h:95` `int arm64_files_new(int pid);` -- Docstring: Descriptor table of a task: a new one, a copy of the current * one or the same one.
- `arm64_files_fork` (function) `arch/arm64/user.h:96` `int arm64_files_fork(int pid);`
- `arm64_files_share` (function) `arch/arm64/user.h:97` `void arm64_files_share(int pid);`
- `arm64_files_drop` (function) `arch/arm64/user.h:98` `void arm64_files_drop(int pid);`
- `arm64_files_exec` (function) `arch/arm64/user.h:100` `void arm64_files_exec(void);` -- Docstring: Descriptor table of a task: a new one, a copy of the current * one or the same one.
- `arm64_user_out_ok` (function) `arch/arm64/user.h:102` `int arm64_user_out_ok(unsigned long p, unsigned long len);` -- Docstring: Descriptor table of a task: a new one, a copy of the current * one or the same one.
- `arm64_tasks_init` (function) `arch/arm64/user.h:107` `void arm64_tasks_init(void);` -- Docstring: Turns (task.c).
- `arm64_task_alone` (function) `arch/arm64/user.h:108` `int arm64_task_alone(void);`
- `arm64_task_wait` (function) `arch/arm64/user.h:110` `int arm64_task_wait(int pid, const char *redirect);` -- Docstring: Turns (task.c).
- `arm64_task_has_terminal` (function) `arch/arm64/user.h:112` `int arm64_task_has_terminal(void);` -- Docstring: Turns (task.c).
- `it` (function) `arch/arm64/user.h:114` `* claim it (0 when another has it), give it back. */ int arm64_graphics_mine(void);`
- `arm64_graphics_claim` (function) `arch/arm64/user.h:116` `int arm64_graphics_claim(void);`
- `arm64_graphics_release` (function) `arch/arm64/user.h:117` `void arm64_graphics_release(void);`
- `arm64_switch` (function) `arch/arm64/user.h:119` `void arm64_switch(unsigned long *save, unsigned long next);` -- Docstring: The one graphics window: 1 when the current program holds it, * claim it (0 when another has it), give it...
- `arm64_task_first` (function) `arch/arm64/user.h:120` `void arm64_task_first(void);`
- `arm64_clone` (function) `arch/arm64/user.h:125` `long arm64_clone(const arm64_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid...` -- Docstring: Linux process calls (clone.c).
- `arm64_exec` (function) `arch/arm64/user.h:127` `long arm64_exec(arm64_frame_t *f, const char *path, int argc, char **argv, char **envp);`
- `arm64_wait4` (function) `arch/arm64/user.h:128` `long arm64_wait4(long pid, int *status, long options);`
- `arm64_futex` (function) `arch/arm64/user.h:129` `long arm64_futex(const unsigned long *a);`
- `arm64_kill` (function) `arch/arm64/user.h:130` `long arm64_kill(long pid, long sig);`
- `arm64_group_pid` (function) `arch/arm64/user.h:132` `long arm64_group_pid(void);` -- Docstring: Linux process calls (clone.c).
- `arm64_thread_id` (function) `arch/arm64/user.h:133` `long arm64_thread_id(void);`
- `arm64_parent_pid` (function) `arch/arm64/user.h:134` `long arm64_parent_pid(void);`
- `arm64_clear_tid` (function) `arch/arm64/user.h:135` `void arm64_clear_tid(unsigned long addr);`
- `arm64_exe_path` (function) `arch/arm64/user.h:137` `const char *arm64_exe_path(void);` -- Docstring: Linux process calls (clone.c).
- `arm64_cwd_changed` (function) `arch/arm64/user.h:139` `void arm64_cwd_changed(void);` -- long arm64_clone(const arm64_frame_t *f, unsigned long flags, unsigned long stack, unsigned long parent_tid...
- `arm64_user_enter` (function) `arch/arm64/user.h:142` `long arm64_user_enter(unsigned long entry, unsigned long sp);` -- long arm64_wait4(long pid, int *status, long options); long arm64_futex(const unsigned long *a); long...
- `arm64_user_resume` (function) `arch/arm64/user.h:143` `long arm64_user_resume(const void *frame, unsigned long sp, unsigned long tls);`
- `arm64_user_leave` (function) `arch/arm64/user.h:144` `void arm64_user_leave(long code) __attribute__((noreturn));`

## arch/x86/ap_entry.S
Depends on: `headers/arch/x86/boot/bootdefs.h`
- `ap_stub_start` (function) `arch/x86/ap_entry.S:21`
- `ap_pm` (function) `arch/x86/ap_entry.S:39`
- `ap_lm` (function) `arch/x86/ap_entry.S:62`
- `ap_patch_slot` (function) `arch/x86/ap_entry.S:80`
- `ap_gdt32` (function) `arch/x86/ap_entry.S:84`
- `ap_gdt32_ptr` (function) `arch/x86/ap_entry.S:88` -- movw %ax, %ss /* Load smp_ap_entry()'s address from the BSP-patched slot and go. mov ap_patch_slot(%rip), %rax jmp...
- `ap_gdt32_end` (function) `arch/x86/ap_entry.S:91`
- `ap_gdt64_ptr` (function) `arch/x86/ap_entry.S:93`
- `ap_stub_end` (function) `arch/x86/ap_entry.S:98`

## arch/x86/bochs_vbe.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/bochs_vbe.h`
- `dispi_read` (function) `arch/x86/bochs_vbe.c:29` `static unsigned short dispi_read(unsigned short reg)`
- `bochs_vbe_present` (function) `arch/x86/bochs_vbe.c:34` `int bochs_vbe_present(void)`
- `dispi_try` (function) `arch/x86/bochs_vbe.c:39` `static int dispi_try(unsigned short w, unsigned short h, unsigned short bpp)` -- hal_outw(DISPI_INDEX_PORT, reg); hal_outw(DISPI_DATA_PORT, v); } static unsigned short dispi_read(unsigned short...
- `bochs_vbe_set` (function) `arch/x86/bochs_vbe.c:49` `int bochs_vbe_set(int w, int h, int *pitch)`

## arch/x86/boot/stage1.S
Depends on: `headers/arch/x86/boot/bootdefs.h`
- `main` (function) `arch/x86/boot/stage1.S:28`
- `normalize` (function) `arch/x86/boot/stage1.S:32`
- `no_extensions` (function) `arch/x86/boot/stage1.S:78`
- `read_failed` (function) `arch/x86/boot/stage1.S:82`
- `fail` (function) `arch/x86/boot/stage1.S:85`
- `halt` (function) `arch/x86/boot/stage1.S:88`
- `puts` (function) `arch/x86/boot/stage1.S:93`
- `puts_next` (function) `arch/x86/boot/stage1.S:97`
- `puts_done` (function) `arch/x86/boot/stage1.S:103`
- `msg_no_lba` (function) `arch/x86/boot/stage1.S:107`
- `msg_read` (function) `arch/x86/boot/stage1.S:109`

## arch/x86/boot/stage2.S
Depends on: `headers/arch/x86/boot/bootdefs.h`
- `stage2_main` (function) `arch/x86/boot/stage2.S:39`
- `a20_ready` (function) `arch/x86/boot/stage2.S:54`
- `load_chunk` (function) `arch/x86/boot/stage2.S:90`
- `chunk_size_ready` (function) `arch/x86/boot/stage2.S:95`
- `read_piece` (function) `arch/x86/boot/stage2.S:102`
- `piece_size_ready` (function) `arch/x86/boot/stage2.S:107`
- `chunk_copy` (function) `arch/x86/boot/stage2.S:139`
- `chunk_leave_pm` (function) `arch/x86/boot/stage2.S:152`
- `chunk_resume` (function) `arch/x86/boot/stage2.S:162`
- `enter_long_mode` (function) `arch/x86/boot/stage2.S:183`
- `fill_pt0_low` (function) `arch/x86/boot/stage2.S:211`
- `dma_uncache` (function) `arch/x86/boot/stage2.S:229`
- `fill_pt0_kernel` (function) `arch/x86/boot/stage2.S:237`
- `fill_pt1_kernel` (function) `arch/x86/boot/stage2.S:256`
- `fill_pt1_bss` (function) `arch/x86/boot/stage2.S:265`
- `fill_page_directory` (function) `arch/x86/boot/stage2.S:281` -- endif
- `cpu_too_old` (function) `arch/x86/boot/stage2.S:310`
- `read_failed` (function) `arch/x86/boot/stage2.S:315`
- `halt` (function) `arch/x86/boot/stage2.S:319`
- `puts` (function) `arch/x86/boot/stage2.S:324`
- `puts_next` (function) `arch/x86/boot/stage2.S:328`
- `puts_done` (function) `arch/x86/boot/stage2.S:334`
- `msg_read` (function) `arch/x86/boot/stage2.S:338`
- `msg_cpu` (function) `arch/x86/boot/stage2.S:340`
- `vbe_probe` (function) `arch/x86/boot/stage2.S:353` -- Probe VESA BIOS Extensions for a high-resolution linear framebuffer and record it for the kernel in the fixed...
- `vbe_try_mode` (function) `arch/x86/boot/stage2.S:392` -- Try one VBE mode held in %bx.
- `vbe_try_bpp_ok` (function) `arch/x86/boot/stage2.S:423`
- `vbe_set_fail` (function) `arch/x86/boot/stage2.S:448`
- `vbe_try_fail` (function) `arch/x86/boot/stage2.S:451`
- `vbe_ok` (function) `arch/x86/boot/stage2.S:457`
- `kaslr_pick` (function) `arch/x86/boot/stage2.S:466` -- Pick the kernel's physical load base: a 2 MB-aligned address in the 64-position window above the kernel heap, seeded...
- `gdt32_start` (function) `arch/x86/boot/stage2.S:503`
- `gdt32_end` (function) `arch/x86/boot/stage2.S:509`
- `gdt32_ptr` (function) `arch/x86/boot/stage2.S:510`
- `gdt64_image` (function) `arch/x86/boot/stage2.S:515`
- `gdt64_ptr` (function) `arch/x86/boot/stage2.S:521`
- `saved_gdtr` (function) `arch/x86/boot/stage2.S:525`
- `sectors_left` (function) `arch/x86/boot/stage2.S:528`
- `chunk_sectors` (function) `arch/x86/boot/stage2.S:530`
- `next_lba` (function) `arch/x86/boot/stage2.S:532`
- `dest_addr` (function) `arch/x86/boot/stage2.S:534`
- `kaslr_dest` (function) `arch/x86/boot/stage2.S:536`

## arch/x86/ctx_sw.S
- `sched_park_capture` (function) `arch/x86/ctx_sw.S:70` -- captured the rest.
- `switch_save_only` (function) `arch/x86/ctx_sw.S:82`
- `switch_to` (function) `arch/x86/ctx_sw.S:91`
- `switch_to_notrap` (function) `arch/x86/ctx_sw.S:134`
- `user_trampoline` (function) `arch/x86/ctx_sw.S:221`
- `fork_trampoline` (function) `arch/x86/ctx_sw.S:233`
- `exec_enter` (function) `arch/x86/ctx_sw.S:273`
- `resume_iretq` (function) `arch/x86/ctx_sw.S:302`
- `k_run_on_stack` (function) `arch/x86/ctx_sw.S:342`

## arch/x86/syscall_entry.S
Depends on: `headers/syscall_asm.h`
- `syscall_kstack` (function) `arch/x86/syscall_entry.S:49`
- `kstack_base` (function) `arch/x86/syscall_entry.S:52`
- `sc_top_save_addr` (function) `arch/x86/syscall_entry.S:55`
- `syscall_entry` (function) `arch/x86/syscall_entry.S:65`

## arch/x86/tlb_nmi.S
- `tlb_nmi_entry` (function) `arch/x86/tlb_nmi.S:21`

## bootloader.c
- `main` (function) `bootloader.c:21` `void main(void)`

## drivers/ahci.c
Depends on: `headers/arch/hal_io.h`, `headers/driver.h`, `headers/drivers/ahci.h`, `headers/drivers/pci.h`
- `ahc_outl` (function) `drivers/ahci.c:171` `static void ahc_outl(unsigned short port, unsigned val)` -- Docstring: Serializes slot 0 and the staging buffer. irqsave because the * block cache calls in with its own irqsave...
- `ahc_inl` (function) `drivers/ahci.c:176` `static unsigned ahc_inl(unsigned short port)` -- Docstring: Serializes slot 0 and the staging buffer. irqsave because the * block cache calls in with its own irqsave...
- `ahc_r32` (function) `drivers/ahci.c:183` `static unsigned ahc_r32(unsigned off)` -- /** Docstring: Port I/O used for PCI configuration access. static void ahc_outl(unsigned short port, unsigned val) {...
- `ahc_w32` (function) `drivers/ahci.c:188` `static void ahc_w32(unsigned off, unsigned val)` -- /** Docstring: Port I/O used for PCI configuration access. static unsigned ahc_inl(unsigned short port) { unsigned...
- `ahc_pr32` (function) `drivers/ahci.c:193` `static unsigned ahc_pr32(volatile unsigned char *px, unsigned off)` -- return v; } /** Docstring: Read an HBA global register. static unsigned ahc_r32(unsigned off) { return...
- `ahc_pw32` (function) `drivers/ahci.c:198` `static void ahc_pw32(volatile unsigned char *px, unsigned off, unsigned val)` -- return hal_mmio_read32((const volatile unsigned *)(ahc_mmio + off)); } /** Docstring: Write an HBA global register....
- `ahc_put32` (function) `drivers/ahci.c:203` `static void ahc_put32(unsigned char *p, unsigned v)` -- hal_mmio_write32((volatile unsigned *)(ahc_mmio + off), val); } /** Docstring: Read a register of the port block at...
- `ahc_id_word` (function) `drivers/ahci.c:211` `static unsigned ahc_id_word(const unsigned char *id, unsigned idx)` -- /** Docstring: Write a register of the port block at px. static void ahc_pw32(volatile unsigned char *px, unsigned...
- `ahci_present` (function) `drivers/ahci.c:215` `int ahci_present(void)`
- `ahci_version` (function) `drivers/ahci.c:219` `unsigned ahci_version(void)`
- `ahci_port` (function) `drivers/ahci.c:223` `int ahci_port(void)`
- `ahci_ports_implemented` (function) `drivers/ahci.c:227` `unsigned ahci_ports_implemented(void)`
- `ahci_note` (function) `drivers/ahci.c:231` `const char *ahci_note(void)`
- `ahci_sectors` (function) `drivers/ahci.c:235` `unsigned long ahci_sectors(void)`
- `ahc_wait_port` (function) `drivers/ahci.c:241` `static int ahc_wait_port(volatile unsigned char *px, unsigned off,
                         unsig...` -- Docstring: Wait until (reg & mask) == want on the port block, within * budget_ms.
- `ahc_handoff` (function) `drivers/ahci.c:255` `static int ahc_handoff(void)` -- Docstring: Take the HBA from firmware.
- `ahc_port_stop` (function) `drivers/ahci.c:270` `static int ahc_port_stop(volatile unsigned char *px)` -- Docstring: Stop a port's command and FIS engines, as the spec requires * before CLB/FB may change.
- `ahc_link_up` (function) `drivers/ahci.c:285` `static int ahc_link_up(volatile unsigned char *px)` -- Docstring: True when SSTS reports a device with phy communication in * the active power state.
- `ahc_port_link` (function) `drivers/ahci.c:296` `static int ahc_port_link(volatile unsigned char *px)` -- Docstring: Bring a port's link up: spin up and power on the device when staggered spin-up is supported, then, if a...
- `ahc_dma_ok` (function) `drivers/ahci.c:321` `static int ahc_dma_ok(const void *p, unsigned long len)` -- Docstring: True when a heap address can be handed to the HBA: always * with CAP.S64A, below 4 GB otherwise.
- `ahc_port_start` (function) `drivers/ahci.c:330` `static int ahc_port_start(volatile unsigned char *px)` -- Docstring: Point the stopped port at the command list and FIS area, clear stale status, and start the FIS then the...
- `ahc_identify` (function) `drivers/ahci.c:417` `static int ahc_identify(void)` -- Docstring: IDENTIFY the claimed disk and record its capacity.
- `ahc_alloc` (function) `drivers/ahci.c:452` `static int ahc_alloc(void)` -- Docstring: Allocate the DMA structures once, aligned as the spec requires, and make the control structures uncached.
- `ahc_claim_port` (function) `drivers/ahci.c:480` `static int ahc_claim_port(void)` -- Docstring: Walk the implemented ports and claim the first ATA disk with * an established link that starts and...
- `ahci_init` (function) `drivers/ahci.c:507` `int ahci_init(void)`
- `ahc_range_ok` (function) `drivers/ahci.c:580` `static int ahc_range_ok(unsigned lba, unsigned count, const void *buf)` -- ahc_pi = ahc_r32(AHCI_REG_PI); ahc_w32(AHCI_REG_IS, AHCI_ALL_ONES); if (ahc_pi == 0) { ahc_note = "HBA implements no...
- `ahci_read_sectors` (function) `drivers/ahci.c:587` `int ahci_read_sectors(unsigned lba, unsigned count, void *buf)`
- `ahci_write_sectors` (function) `drivers/ahci.c:607` `int ahci_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `ahc_ops_read` (function) `drivers/ahci.c:631` `static int ahc_ops_read(device_t *dev, unsigned lba, unsigned count,
                        void...` -- r = ahc_exec(ATA_CMD_WRITE_DMA_EXT, lba, n, bytes, 1); spin_unlock_irqrestore(&ahc_lock, flags); if (r != 0) return...
- `ahc_ops_write` (function) `drivers/ahci.c:638` `static int ahc_ops_write(device_t *dev, unsigned lba, unsigned count,
                         co...` -- spin_lock_irqsave(&ahc_lock, &flags); r = ahc_exec(ATA_CMD_FLUSH_EXT, 0u, 0u, 0u, 0)...
- `ahc_ops_total` (function) `drivers/ahci.c:645` `static unsigned ahc_ops_total(device_t *dev)` -- static int ahc_ops_read(device_t *dev, unsigned lba, unsigned count, void *buf) { (void)dev; return...
- `ahc_ops_present` (function) `drivers/ahci.c:651` `static int ahc_ops_present(device_t *dev)` -- /** Docstring: Registry write op. static int ahc_ops_write(device_t *dev, unsigned lba, unsigned count, const void...
- `ahci_register_device` (function) `drivers/ahci.c:673` `void ahci_register_device(void)`

## drivers/block.c
Depends on: `headers/block.h`, `headers/driver.h`, `headers/drivers/ahci.h`, `headers/drivers/nvme.h`, `headers/drivers/usbblk.h`, `headers/drivers/virtio_blk.h`, `headers/ide.h`, `headers/minifs.h`
- `bc_index` (function) `drivers/block.c:77` `static unsigned int bc_index(unsigned int block_num)`
- `bc_invalidate_locked` (function) `drivers/block.c:81` `static void bc_invalidate_locked(unsigned int block_num)`
- `bc_invalidate` (function) `drivers/block.c:86` `static void bc_invalidate(unsigned int block_num)`
- `block_has_minifs` (function) `drivers/block.c:97` `static int block_has_minifs(int (*rd)(unsigned, unsigned, void *))` -- Docstring: True when the image layout's MiniFS superblock is readable * through the given sector reader.
- `block_init` (function) `drivers/block.c:106` `void block_init(void)`
- `block_set_base` (function) `drivers/block.c:162` `void block_set_base(unsigned int lba_base)`
- `table` (function) `drivers/block.c:171` `* ops table (dev->ops->read/write), never straight at the hardware. The * virtio queue wins when block_init...`
- `block_backend_read` (function) `drivers/block.c:177` `static int block_backend_read(unsigned lba, unsigned count, void *buf)` -- Strategy consumer: sector I/O goes through the registered block device's ops table (dev->ops->read/write), never...
- `block_backend_write` (function) `drivers/block.c:201` `static int block_backend_write(unsigned lba, unsigned count, const void *buf)`
- `block_dev_read` (function) `drivers/block.c:238` `static int block_dev_read(unsigned lba, unsigned count, void *buf)`
- `block_dev_write` (function) `drivers/block.c:255` `static int block_dev_write(unsigned lba, unsigned count, const void *buf)`
- `block_read` (function) `drivers/block.c:272` `int block_read(unsigned int block_num, void *buf)`
- `block_write` (function) `drivers/block.c:312` `int block_write(unsigned int block_num, const void *buf)`
- `block_read_multi` (function) `drivers/block.c:321` `int block_read_multi(unsigned int block_num, unsigned int count, void *buf)`
- `block_write_multi` (function) `drivers/block.c:326` `int block_write_multi(unsigned int block_num, unsigned int count, const void *buf)`
- `block_flush` (function) `drivers/block.c:341` `void block_flush(void)`
- `block_total` (function) `drivers/block.c:343` `unsigned int block_total(void)`
- `block_read_sectors` (function) `drivers/block.c:351` `int block_read_sectors(unsigned lba, unsigned count, void *buf)` -- Docstring: Absolute sector read on the active backend, with no cache and no base offset: partition tables and...
- `block_disk_sectors` (function) `drivers/block.c:371` `unsigned long block_disk_sectors(void)` -- Docstring: Size of the active backend in sectors, so scanners fence to * the USB stick when it is the backend and...

## drivers/driver.c
Depends on: `headers/driver.h`
- `dev_len` (function) `drivers/driver.c:14` `static unsigned dev_len(const char *s)`
- `dev_copy` (function) `drivers/driver.c:20` `static void dev_copy(char *dst, const char *src, unsigned cap)`
- `dev_eq` (function) `drivers/driver.c:27` `static int dev_eq(const char *a, const char *b)`
- `device_reset` (function) `drivers/driver.c:32` `void device_reset(void)`
- `device_register` (function) `drivers/driver.c:44` `int device_register(device_t *dev)`
- `device_find` (function) `drivers/driver.c:66` `device_t *device_find(const char *name)`
- `device_find_by_type` (function) `drivers/driver.c:76` `device_t *device_find_by_type(int type)`
- `device_count` (function) `drivers/driver.c:85` `int device_count(void)`

## drivers/fdt.c
Depends on: `headers/fdt.h`
- `fdt_be32` (function) `drivers/fdt.c:39` `static unsigned fdt_be32(const unsigned char *p)`
- `fdt_strnlen` (function) `drivers/fdt.c:44` `static unsigned fdt_strnlen(const char *s, unsigned limit)` -- typedef struct { unsigned addr_cells; unsigned size_cells; const unsigned char *reg; unsigned reg_len; int match...
- `fdt_streq` (function) `drivers/fdt.c:50` `static int fdt_streq(const char *a, const char *b, unsigned limit)`
- `fdt_list_has` (function) `drivers/fdt.c:60` `static int fdt_list_has(const char *list, unsigned len, const char *want)` -- while (n < limit && s[n]) n++; return n; } static int fdt_streq(const char *a, const char *b, unsigned limit) {...
- `fdt_cells` (function) `drivers/fdt.c:69` `static unsigned long fdt_cells(const unsigned char *p, unsigned cells)`
- `fdt_check` (function) `drivers/fdt.c:78` `unsigned fdt_check(const void *blob)`
- `fdt_node_done` (function) `drivers/fdt.c:96` `static int fdt_node_done(const fdt_level_t *node, const fdt_level_t *parent, fdt_query_t *q)` -- Docstring: Decide whether a finished node answers the query. reg is laid * out with the parent's cell counts.
- `fdt_node_prop` (function) `drivers/fdt.c:112` `static void fdt_node_prop(fdt_level_t *node, const char *name, unsigned name_max,
               ...` -- unsigned entry = (ac + sc) * 4u; if (!node->match) return 0; if (q->nth) { q->nth--; return 0; } if (ac == 0 || ac >...
- `fdt_walk` (function) `drivers/fdt.c:133` `static int fdt_walk(const void *blob, fdt_query_t *q)` -- Docstring: Walk the structure block.
- `fdt_find_compatible` (function) `drivers/fdt.c:184` `int fdt_find_compatible(const void *blob, const char *compatible, unsigned nth,
                 ...`
- `fdt_find_memory` (function) `drivers/fdt.c:193` `int fdt_find_memory(const void *blob, unsigned reg_index,
                    unsigned long *base...`
- `fdt_bootargs` (function) `drivers/fdt.c:202` `unsigned fdt_bootargs(const void *blob, char *out, unsigned cap)`

## drivers/ide.c
Depends on: `headers/arch/x86/hal_io.h`, `headers/driver.h`, `headers/drivers/pci.h`, `headers/ide.h`
- `ide_delay` (function) `drivers/ide.c:53` `static void ide_delay(void)`
- `ide_read_status` (function) `drivers/ide.c:63` `static unsigned char ide_read_status(void)`
- `ide_wait_not_busy` (function) `drivers/ide.c:67` `static int ide_wait_not_busy(unsigned int timeout)`
- `ide_wait_drq` (function) `drivers/ide.c:80` `static int ide_wait_drq(unsigned int timeout)`
- `ide_select_drive` (function) `drivers/ide.c:93` `static void ide_select_drive(unsigned char drive)`
- `ide_soft_reset` (function) `drivers/ide.c:99` `static void ide_soft_reset(void)`
- `ide_address` (function) `drivers/ide.c:107` `static void ide_address(unsigned int lba, unsigned int count)` -- static void ide_select_drive(unsigned char drive) { outb(IDE_PRIMARY_BASE + IDE_REG_DRIVE, IDE_DRIVE_LBA | (drive ?
- `ide_identify` (function) `drivers/ide.c:116` `static int ide_identify(void)` -- Docstring: IDENTIFY DEVICE on the primary master.
- `ide_dma_init` (function) `drivers/ide.c:145` `static void ide_dma_init(void)` -- Docstring: Find the bus master behind the legacy primary channel and * give it a staging buffer.
- `ide_init` (function) `drivers/ide.c:172` `void ide_init(void)`
- `ide_present` (function) `drivers/ide.c:194` `int ide_present(void)`
- `ide_total_sectors` (function) `drivers/ide.c:195` `unsigned int ide_total_sectors(void)`
- `ide_ops_read` (function) `drivers/ide.c:197` `static int ide_ops_read(device_t *dev, unsigned lba, unsigned count, void *buf)`
- `ide_ops_write` (function) `drivers/ide.c:202` `static int ide_ops_write(device_t *dev, unsigned lba, unsigned count, const void *buf)`
- `ide_ops_total` (function) `drivers/ide.c:207` `static unsigned ide_ops_total(device_t *dev)`
- `ide_ops_present` (function) `drivers/ide.c:212` `static int ide_ops_present(device_t *dev)`
- `ide_register_device` (function) `drivers/ide.c:232` `void ide_register_device(void)`
- `ide_issue` (function) `drivers/ide.c:237` `static int ide_issue(unsigned int lba, unsigned int count, unsigned char command)` -- static device_t ide_device = { "ide0", DEV_TYPE_BLOCK, &ide_block_ops, 0, 0, }; void ide_register_device(void) {...
- `ide_dma_exec` (function) `drivers/ide.c:250` `static int ide_dma_exec(unsigned int lba, unsigned int count, int to_disk)` -- Docstring: Move up to IDE_DMA_SECTORS between the drive and ide_stage.
- `ide_range_ok` (function) `drivers/ide.c:282` `static int ide_range_ok(unsigned int lba, unsigned int count)` -- ok = (st & IDE_BM_ST_INTR) && !(st & IDE_BM_ST_ERROR) && ide_wait_not_busy(IDE_TIMEOUT) == 0 && !(ide_read_status()...
- `ide_read_sectors` (function) `drivers/ide.c:286` `int ide_read_sectors(unsigned int lba, unsigned int count, void *buf)`
- `ide_flush` (function) `drivers/ide.c:319` `static int ide_flush(void)` -- One rep-insw per sector: a single VM-exit under KVM instead of * 256 single-word exits. insw(IDE_PRIMARY_BASE +...
- `ide_write_sectors` (function) `drivers/ide.c:325` `int ide_write_sectors(unsigned int lba, unsigned int count, const void *buf)`
- `ide_read_sector` (function) `drivers/ide.c:352` `int ide_read_sector(unsigned int lba, void *buf)`
- `ide_write_sector` (function) `drivers/ide.c:356` `int ide_write_sector(unsigned int lba, const void *buf)`

## drivers/intel_nic.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/intel_nic.h`, `headers/drivers/pci.h`, `headers/net.h`, `headers/sched.h`
- `rd` (function) `drivers/intel_nic.c:129` `static unsigned rd(unsigned reg)`
- `wr` (function) `drivers/intel_nic.c:132` `static void wr(unsigned reg, unsigned val)`
- `desc` (function) `drivers/intel_nic.c:137` `static volatile unsigned *desc(unsigned char *ring, unsigned i)` -- static unsigned rx_next, tx_next; static int rx_depth; static unsigned int tx_frames, rx_frames; static unsigned...
- `pause_ms` (function) `drivers/intel_nic.c:141` `static void pause_ms(unsigned ms)`
- `rx_fill` (function) `drivers/intel_nic.c:147` `static void rx_fill(unsigned i)` -- hal_mmio_write32((volatile unsigned *)(mmio + reg), val); } /** Docstring: One descriptor as the four words the card...
- `rx_done` (function) `drivers/intel_nic.c:158` `static int rx_done(unsigned i, unsigned *len)` -- Docstring: 1 when buffer i holds a frame; its length, 0 for a frame the * card marked damaged or spread over several...
- `tx_fill` (function) `drivers/intel_nic.c:176` `static void tx_fill(unsigned i, unsigned len)`
- `queue_setup` (function) `drivers/intel_nic.c:191` `static void queue_setup(unsigned q, const unsigned char *ring, unsigned count)` -- volatile unsigned *d = desc(tx_ring, i); unsigned long at = (unsigned long)(tx_bufs + i * BUF_LEN); d[0] =...
- `queue_enable` (function) `drivers/intel_nic.c:201` `static int queue_enable(unsigned q)` -- } } /** Docstring: Point one stopped queue at its ring. static void queue_setup(unsigned q, const unsigned char...
- `quiesce` (function) `drivers/intel_nic.c:210` `static int quiesce(void)` -- wr(q + Q_HEAD, 0); wr(q + Q_TAIL, 0); } /** Docstring: Start a queue of the queued generation.
- `negotiate` (function) `drivers/intel_nic.c:229` `static void negotiate(void)` -- Docstring: Make the line chip agree a speed.
- `read_address` (function) `drivers/intel_nic.c:236` `static int read_address(void)`
- `allocate` (function) `drivers/intel_nic.c:245` `static int allocate(void)`
- `start` (function) `drivers/intel_nic.c:255` `static const char *start(void)` -- address[5] = (unsigned char)(high >> 8); return !(address[0] & 1) && (low || (high & 0xFFFFu)); } static int...
- `known` (function) `drivers/intel_nic.c:285` `static const card_t *known(unsigned id)`
- `attach` (function) `drivers/intel_nic.c:295` `static int attach(const pci_bdf_t *b, const card_t *found)` -- Docstring: Map and start the card at b, leaving the bus as found when that * fails.
- `intel_nic_init` (function) `drivers/intel_nic.c:328` `int intel_nic_init(void)`
- `intel_nic_send` (function) `drivers/intel_nic.c:341` `int intel_nic_send(const unsigned char *frame, unsigned len)`
- `intel_nic_poll` (function) `drivers/intel_nic.c:362` `void intel_nic_poll(void)` -- Docstring: Answering a frame can poll again from inside.
- `intel_nic_get_mac` (function) `drivers/intel_nic.c:384` `void intel_nic_get_mac(unsigned char out[6])`
- `intel_nic_counters` (function) `drivers/intel_nic.c:386` `void intel_nic_counters(unsigned int *tx, unsigned int *rx)`
- `intel_nic_link_up` (function) `drivers/intel_nic.c:391` `int intel_nic_link_up(void)`
- `intel_nic_describe` (function) `drivers/intel_nic.c:393` `void intel_nic_describe(void)`

## drivers/kbd.c
Depends on: `headers/arch/hal_io.h`, `headers/drivers/kbd.h`, `headers/drivers/modifiers.h`, `headers/sched.h`, `headers/startmenu.h`, `headers/vga_fb.h`, `headers/wm_events.h`
- `kbd_get_layout` (function) `drivers/kbd.c:101` `int kbd_get_layout(void)`
- `kbd_set_layout` (function) `drivers/kbd.c:102` `void kbd_set_layout(int layout)`
- `kbd_toggle_layout` (function) `drivers/kbd.c:106` `void kbd_toggle_layout(void)`
- `kbd_drop_counts` (function) `drivers/kbd.c:134` `void kbd_drop_counts(unsigned long *cooked, unsigned long *raw)` -- #define kbd_altgr (kbd_mods.altgr) #define KBD_QUEUE_LEN 8 #define KBD_SCAN_ESC 0x01 #define KBD_SCAN_DEL 0x53...
- `kbd_q_push` (function) `drivers/kbd.c:148` `void kbd_q_push(unsigned char c)`
- `kbd_raw_push_internal` (function) `drivers/kbd.c:158` `static void kbd_raw_push_internal(unsigned char c)`
- `kbd_q_empty` (function) `drivers/kbd.c:168` `int kbd_q_empty(void)`
- `kbd_q_pop` (function) `drivers/kbd.c:170` `int kbd_q_pop(void)`
- `kbd_available` (function) `drivers/kbd.c:177` `int kbd_available(void)`
- `kbd_raw_mode_get` (function) `drivers/kbd.c:183` `int kbd_raw_mode_get(void)`
- `kbd_raw_mode_set` (function) `drivers/kbd.c:184` `void kbd_raw_mode_set(int on)`
- `kbd_raw_empty` (function) `drivers/kbd.c:185` `int kbd_raw_empty(void)`
- `kbd_raw_pop` (function) `drivers/kbd.c:186` `int kbd_raw_pop(void)`
- `kbd_raw_push_byte` (function) `drivers/kbd.c:192` `void kbd_raw_push_byte(unsigned char c)`
- `kbd_e0_get` (function) `drivers/kbd.c:193` `int kbd_e0_get(void)`
- `kbd_e0_set` (function) `drivers/kbd.c:194` `void kbd_e0_set(int v)`
- `kbd_flush_all` (function) `drivers/kbd.c:195` `void kbd_flush_all(void)`
- `kbd_raw_flush` (function) `drivers/kbd.c:202` `void kbd_raw_flush(void)` -- Drop queued raw scancodes (shell-typed while a terminal owned PS/2) so a * newly focused game never replays them as...
- `paths` (function) `drivers/kbd.c:212` `* keeps the modifier state in sync on both paths (the old raw branch never * tracked Alt/Super, so a modifier held...`
- `too` (function) `drivers/kbd.c:217` `* too (DOOM strafes with Alt+arrows);`
- `raw_track_mods` (function) `drivers/kbd.c:223` `static int raw_track_mods(int code, int brk, int e0)`
- `wm_combo_dispatch` (function) `drivers/kbd.c:228` `static int wm_combo_dispatch(int action, int zone)` -- wm_raw_combo performs the WM action and reports 1 when the byte must be swallowed.
- `wm_raw_combo` (function) `drivers/kbd.c:280` `static int wm_raw_combo(int code, int e0)`
- `start_menu_key` (function) `drivers/kbd.c:295` `static int start_menu_key(int code, int e0)` -- int zone = 0; int action; if (!vga_fb_active) return 0; action = wm_combo_lookup_mods(&kbd_mods, e0 ?
- `start_menu_stage` (function) `drivers/kbd.c:317` `static int start_menu_stage(int code, int brk, int e0)` -- Docstring: Start-menu stage of the keyboard, ahead of every consumer.
- `bare` (function) `drivers/kbd.c:344` `* second byte is not a WM combo is delivered bare (keypad alias): games map
 * both, so play surv...`
- `key` (function) `drivers/kbd.c:381` `* navigation key (which is pushed to the cooked queue as an escape sequence
 * instead) or a key ...`
- `kbd_read` (function) `drivers/kbd.c:501` `int kbd_read(void)`
- `kbd_reset_for_shell` (function) `drivers/kbd.c:515` `void kbd_reset_for_shell(void)`

## drivers/mouse.c
Depends on: `headers/arch/x86/hal_io.h`, `headers/drivers/mouse.h`
- `mouse_wait_cmd` (function) `drivers/mouse.c:21` `static void mouse_wait_cmd(void)`
- `mouse_wait_data` (function) `drivers/mouse.c:25` `static int mouse_wait_data(void)`
- `mouse_write` (function) `drivers/mouse.c:29` `static void mouse_write(unsigned char data)`
- `mouse_read` (function) `drivers/mouse.c:36` `static unsigned char mouse_read(void)`
- `mouse_hw_init` (function) `drivers/mouse.c:41` `void mouse_hw_init(void)`
- `wrong` (function) `drivers/mouse.c:88` `* later packet is framed wrong (a left press reads back as bit 1, * motion warps), permanently. */...`
- `mouse_disable` (function) `drivers/mouse.c:124` `void mouse_disable(void)`
- `mouse_enable` (function) `drivers/mouse.c:125` `void mouse_enable(void)`

## drivers/nvme.c
Depends on: `headers/arch/hal_io.h`, `headers/driver.h`, `headers/drivers/nvme.h`, `headers/drivers/pci.h`
- `xnv_outl` (function) `drivers/nvme.c:63` `static void xnv_outl(unsigned short port, unsigned val)`
- `xnv_inl` (function) `drivers/nvme.c:67` `static unsigned xnv_inl(unsigned short port)`
- `nvme_present` (function) `drivers/nvme.c:73` `int nvme_present(void)`
- `nvme_version` (function) `drivers/nvme.c:77` `unsigned nvme_version(void)`
- `nvme_note` (function) `drivers/nvme.c:81` `const char *nvme_note(void)`
- `xnv_r32` (function) `drivers/nvme.c:109` `static unsigned xnv_r32(unsigned off)`
- `xnv_w32` (function) `drivers/nvme.c:113` `static void xnv_w32(unsigned off, unsigned val)`
- `xnv_r64` (function) `drivers/nvme.c:117` `static unsigned long long xnv_r64(unsigned off)`
- `xnv_w64` (function) `drivers/nvme.c:122` `static void xnv_w64(unsigned off, unsigned long long val)`
- `xnv_put16` (function) `drivers/nvme.c:126` `static void xnv_put16(unsigned char *p, unsigned short v)`
- `xnv_put32` (function) `drivers/nvme.c:131` `static void xnv_put32(unsigned char *p, unsigned long v)`
- `xnv_put64` (function) `drivers/nvme.c:138` `static void xnv_put64(unsigned char *p, unsigned long long v)`
- `xnv_get32` (function) `drivers/nvme.c:147` `static unsigned long xnv_get32(const unsigned char *p)` -- Docstring: Completion dword the controller may be writing right now.
- `xnv_wait_rdy` (function) `drivers/nvme.c:151` `static int xnv_wait_rdy(unsigned want)`
- `xnv_next_cid` (function) `drivers/nvme.c:161` `static unsigned short xnv_next_cid(void)`
- `xnv_poll` (function) `drivers/nvme.c:167` `static int xnv_poll(unsigned char *cq, unsigned cq_db, unsigned short *head,
        unsigned sho...`
- `xnv_cmd` (function) `drivers/nvme.c:191` `static int xnv_cmd(unsigned char *sq, unsigned sq_db, unsigned char *cq,
        unsigned cq_db, ...`
- `xnv_queues` (function) `drivers/nvme.c:218` `static int xnv_queues(void)`
- `nvme_sectors` (function) `drivers/nvme.c:327` `unsigned long nvme_sectors(void)`
- `xnv_io` (function) `drivers/nvme.c:332` `static int xnv_io(unsigned opc, unsigned lba, unsigned cdw12,
                  unsigned long lon...` -- return 0; } xnv_stail = 0; xnv_shead = 0; xnv_sphase = 1; xnv_nsze = nsze; return 1; } unsigned long...
- `xnv_rw` (function) `drivers/nvme.c:342` `static int xnv_rw(unsigned opc, unsigned lba, unsigned count)` -- Docstring: Move up to xnv_max_sectors between the disk and the staging pages.
- `xnv_range_ok` (function) `drivers/nvme.c:353` `static int xnv_range_ok(unsigned lba, unsigned count, const void *buf)` -- Docstring: Move up to xnv_max_sectors between the disk and the staging pages.
- `nvme_read_sectors` (function) `drivers/nvme.c:357` `int nvme_read_sectors(unsigned lba, unsigned count, void *buf)`
- `nvme_write_sectors` (function) `drivers/nvme.c:376` `int nvme_write_sectors(unsigned lba, unsigned count, const void *buf)`
- `xnv_ops_read` (function) `drivers/nvme.c:399` `static int xnv_ops_read(device_t *dev, unsigned lba, unsigned count,
                        void...` -- ok = xnv_rw(NVME_OPC_WRITE, lba, n); spin_unlock_irqrestore(&xnv_lock, flags); if (!ok) return -1; in += (unsigned...
- `xnv_ops_write` (function) `drivers/nvme.c:406` `static int xnv_ops_write(device_t *dev, unsigned lba, unsigned count,
                         co...` -- spin_lock_irqsave(&xnv_lock, &flags); ok = xnv_io(NVME_OPC_FLUSH, 0u, 0u, 0u, 0u); spin_unlock_irqrestore(&xnv_lock...
- `xnv_ops_total` (function) `drivers/nvme.c:413` `static unsigned xnv_ops_total(device_t *dev)` -- static int xnv_ops_read(device_t *dev, unsigned lba, unsigned count, void *buf) { (void)dev; return...
- `xnv_ops_present` (function) `drivers/nvme.c:419` `static int xnv_ops_present(device_t *dev)` -- /** Docstring: Registry write op. static int xnv_ops_write(device_t *dev, unsigned lba, unsigned count, const void...
- `nvme_register_device` (function) `drivers/nvme.c:441` `void nvme_register_device(void)`
- `nvme_init` (function) `drivers/nvme.c:445` `int nvme_init(void)`

## drivers/pcm2.c
Depends on: `headers/arch/x86/boot/bootdefs.h`, `headers/pcm2.h`, `headers/pcm_ring.h`, `headers/sb16.h`, `headers/sched.h`, `headers/spinlock.h`
- `pcm2_dma` (function) `drivers/pcm2.c:79` `static unsigned char *pcm2_dma(void)`
- `pcm2_wait_write` (function) `drivers/pcm2.c:83` `static int pcm2_wait_write(void)`
- `pcm2_cmd` (function) `drivers/pcm2.c:90` `static void pcm2_cmd(unsigned char c)`
- `pcm2_dma_program` (function) `drivers/pcm2.c:95` `static void pcm2_dma_program(void)`
- `pcm2_dma_stop` (function) `drivers/pcm2.c:108` `static void pcm2_dma_stop(void)`
- `pcm2_dsp_play` (function) `drivers/pcm2.c:112` `static void pcm2_dsp_play(void)`
- `pcm2_wake_owner` (function) `drivers/pcm2.c:122` `static void pcm2_wake_owner(void)`
- `pcm2_arm_block` (function) `drivers/pcm2.c:135` `static void pcm2_arm_block(void)` -- Fill the DMA block from the ring (silence on underrun) and arm one single-cycle transfer.
- `loop` (function) `drivers/pcm2.c:150` `* loop (the auto-init livelock is structurally impossible here). The IRQ
 * path rejects a stray ...`
- `pcm2_active` (function) `drivers/pcm2.c:179` `int pcm2_active(void)`
- `pcm2_open` (function) `drivers/pcm2.c:183` `int pcm2_open(unsigned flags, int owner)`
- `pcm2_owner_live` (function) `drivers/pcm2.c:221` `static int pcm2_owner_live(void)`
- `pcm2_release_locked` (function) `drivers/pcm2.c:226` `static void pcm2_release_locked(void)`
- `pcm2_write` (function) `drivers/pcm2.c:235` `int pcm2_write(const unsigned char *user, unsigned len, int owner)`
- `pcm2_close` (function) `drivers/pcm2.c:282` `void pcm2_close(int owner)`
- `pcm2_irq` (function) `drivers/pcm2.c:293` `void pcm2_irq(void)`
- `pcm2_poll` (function) `drivers/pcm2.c:306` `void pcm2_poll(void)`
- `pcm2_counters` (function) `drivers/pcm2.c:318` `void pcm2_counters(pcm2_counters_t *out)`

## drivers/pcspk.c
Depends on: `headers/driver.h`, `headers/pcspk.h`
- `pcspk_ops_tone` (function) `drivers/pcspk.c:33` `static void pcspk_ops_tone(device_t *dev, unsigned freq)`
- `pcspk_ops_off` (function) `drivers/pcspk.c:38` `static void pcspk_ops_off(device_t *dev)`
- `pcspk_ops_set_volume` (function) `drivers/pcspk.c:43` `static void pcspk_ops_set_volume(device_t *dev, unsigned vol)`
- `pcspk_ops_get_volume` (function) `drivers/pcspk.c:48` `static unsigned pcspk_ops_get_volume(device_t *dev)`
- `pcspk_init` (function) `drivers/pcspk.c:72` `void pcspk_init(void)`
- `pcspk_set_volume` (function) `drivers/pcspk.c:78` `void pcspk_set_volume(unsigned volume)`
- `pcspk_get_volume` (function) `drivers/pcspk.c:82` `unsigned pcspk_get_volume(void)`
- `pcspk_tone` (function) `drivers/pcspk.c:86` `void pcspk_tone(unsigned freq)`
- `pcspk_off` (function) `drivers/pcspk.c:104` `void pcspk_off(void)`

## drivers/rtc.c
Depends on: `headers/rtc.h`
- `rtc_cmos_read` (function) `drivers/rtc.c:35` `static inline unsigned char rtc_cmos_read(unsigned char reg)`
- `rtc_from_bcd` (function) `drivers/rtc.c:40` `static int rtc_from_bcd(unsigned char v)`
- `rtc_read_tod` (function) `drivers/rtc.c:44` `int rtc_read_tod(int *hour, int *min, int *sec)`
- `rtc_month_len` (function) `drivers/rtc.c:68` `static int rtc_month_len(long full_year, long mon)`
- `rtc_read_date` (function) `drivers/rtc.c:78` `int rtc_read_date(int *year, int *mon, int *day)`
- `rtc_wall_seconds` (function) `drivers/rtc.c:102` `int rtc_wall_seconds(unsigned long *out)`

## drivers/sb16.c
Depends on: `headers/driver.h`, `headers/pcm2.h`, `headers/sb16.h`, `headers/sync.h`
- `IRQ` (function) `drivers/sb16.c:22` `* QEMU audio backends never raise the completion IRQ (they only consume once * their engine buffer drains, which a...`
- `sb16_kring_reset` (function) `drivers/sb16.c:118` `static void sb16_kring_reset(void)` -- Mixer stream id backing the legacy sb16_pcm_open/submit API (WQ_NONE when closed).
- `sb16_slot` (function) `drivers/sb16.c:130` `static unsigned char *sb16_slot(unsigned i)`
- `sb16_stream_open` (function) `drivers/sb16.c:138` `int sb16_stream_open(void)`
- `sb16_stream_close` (function) `drivers/sb16.c:154` `void sb16_stream_close(int id)`
- `sb16_stream_submit` (function) `drivers/sb16.c:162` `int sb16_stream_submit(int id, const unsigned char *pcm, unsigned len)`
- `sb16_stream_volume` (function) `drivers/sb16.c:177` `void sb16_stream_volume(int id, unsigned char vol)`
- `sb16_stream_count` (function) `drivers/sb16.c:183` `int sb16_stream_count(void)`
- `sb16_mix_all` (function) `drivers/sb16.c:194` `static void sb16_mix_all(void)`
- `sb16_pump` (function) `drivers/sb16.c:236` `void sb16_pump(void)`
- `sb16_wait_write` (function) `drivers/sb16.c:278` `static int sb16_wait_write(void)` -- DSP write-ready: bit 7 of the status port clear means the DSP accepts a command or data byte.
- `sb16_cmd` (function) `drivers/sb16.c:282` `static void sb16_cmd(unsigned char c)`
- `sb16_read_data` (function) `drivers/sb16.c:287` `static int sb16_read_data(unsigned char *out)`
- `sb16_reset_dsp` (function) `drivers/sb16.c:297` `static int sb16_reset_dsp(void)`
- `sb16_dma_play` (function) `drivers/sb16.c:323` `static void sb16_dma_play(unsigned addr, unsigned len)`
- `sb16_refill` (function) `drivers/sb16.c:339` `static void sb16_refill(int slot_index)`
- `sb16_arm` (function) `drivers/sb16.c:355` `static void sb16_arm(int from_irq)`
- `sb16_present` (function) `drivers/sb16.c:380` `int sb16_present(void)`
- `sb16_tone` (function) `drivers/sb16.c:382` `void sb16_tone(unsigned freq)`
- `sb16_pcm_open` (function) `drivers/sb16.c:398` `void sb16_pcm_open(void)`
- `sb16_pcm_close` (function) `drivers/sb16.c:422` `void sb16_pcm_close(void)`
- `sb16_pcm_submit` (function) `drivers/sb16.c:431` `int sb16_pcm_submit(const unsigned char *pcm, unsigned len)`
- `sb16_irq` (function) `drivers/sb16.c:449` `void sb16_irq(void)`
- `sb16_poll` (function) `drivers/sb16.c:457` `void sb16_poll(void)`
- `sb16_ring_free` (function) `drivers/sb16.c:466` `unsigned sb16_ring_free(void)`
- `sb16_mode_active` (function) `drivers/sb16.c:467` `int sb16_mode_active(void)`
- `sb16_legacy_busy` (function) `drivers/sb16.c:472` `int sb16_legacy_busy(void)` -- Audible legacy ownership for the pcm2 mutual exclusion: a PCM stream is always audible-by-contract, a tone only when...
- `sb16_counters` (function) `drivers/sb16.c:479` `void sb16_counters(sb16_counters_t *out)`
- `sb16_ops_present` (function) `drivers/sb16.c:484` `static int sb16_ops_present(device_t *dev)` -- stream is always audible-by-contract, a tone only when sounding. * Silent/idle legacy state (probe-only, tone(0))...
- `sb16_ops_pcm_open` (function) `drivers/sb16.c:491` `static void sb16_ops_pcm_open(device_t *dev)` -- } void sb16_counters(sb16_counters_t *out) { if (out) *out = sb16_stat; } /** Docstring: Strategy verbs publishing...
- `sb16_ops_pcm_close` (function) `drivers/sb16.c:498` `static void sb16_ops_pcm_close(device_t *dev)` -- static int sb16_ops_present(device_t *dev) { (void)dev; return sb16_present(); } /** Docstring: Strategy verb for...
- `sb16_ops_pcm_submit` (function) `drivers/sb16.c:505` `static int sb16_ops_pcm_submit(device_t *dev, const unsigned char *pcm, unsigned len)` -- static void sb16_ops_pcm_open(device_t *dev) { (void)dev; sb16_pcm_open(); } /** Docstring: Strategy verb for PCM...
- `sb16_init` (function) `drivers/sb16.c:530` `int sb16_init(void)`
- `pending` (function) `drivers/sb16.c:535` `* reading without it eats whatever byte happens to be pending (or * times out), so the probe used to fail or misread...`


Next: [API_p3.md](API_p3.md)
