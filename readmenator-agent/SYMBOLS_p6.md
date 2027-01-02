# Symbols (page 6 of 36)
Previous: [SYMBOLS_p5.md](SYMBOLS_p5.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `pte_kernel_data` | function | `headers/arch/arm64/machine.h:89` | `static inline unsigned long pte_kernel_data(unsigned long pa)` |
| `pte_kernel_device` | function | `headers/arch/arm64/machine.h:86` | `static inline unsigned long pte_kernel_device(unsigned long pa)` |
| `pte_move` | function | `headers/arch/arm64/machine.h:68` | `static inline unsigned long pte_move(unsigned long pte, const void *page)` |
| `pte_table` | function | `headers/arch/arm64/machine.h:63` | `static inline unsigned long pte_table(const void *table)` |
| `pte_user_page` | function | `headers/arch/arm64/machine.h:77` | `static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec)` |
| `ARCH_ARM64_PLATFORM_H` | macro | `headers/arch/arm64/platform.h:3` | `#define ARCH_ARM64_PLATFORM_H` |
| `ARCH_NAME` | macro | `headers/arch/arm64/platform.h:8` | `#define ARCH_NAME` |
| `arch_copy_bytes` | function | `headers/arch/arm64/platform.h:13` | `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` |
| `ARCH_ARM64_REGS_H` | macro | `headers/arch/arm64/regs.h:3` | `#define ARCH_ARM64_REGS_H` |
| `ARM64_FP_BYTES` | macro | `headers/arch/arm64/regs.h:41` | `#define ARM64_FP_BYTES` |
| `ARM64_FRAME_BYTES` | macro | `headers/arch/arm64/regs.h:39` | `#define ARM64_FRAME_BYTES` |
| `ARM64_IMAGE_FLAGS` | macro | `headers/arch/arm64/regs.h:8` | `#define ARM64_IMAGE_FLAGS` |
| `ARM64_IMAGE_MAGIC` | macro | `headers/arch/arm64/regs.h:9` | `#define ARM64_IMAGE_MAGIC` |
| `ARM64_TEXT_OFFSET` | macro | `headers/arch/arm64/regs.h:7` | `#define ARM64_TEXT_OFFSET` |
| `ATTR_DEVICE` | macro | `headers/arch/arm64/regs.h:27` | `#define ATTR_DEVICE` |
| `ATTR_NORMAL` | macro | `headers/arch/arm64/regs.h:28` | `#define ATTR_NORMAL` |
| `CPACR_FP_ON` | macro | `headers/arch/arm64/regs.h:15` | `#define CPACR_FP_ON` |
| `HCR_RW` | macro | `headers/arch/arm64/regs.h:11` | `#define HCR_RW` |
| `ICC_SRE_ON` | macro | `headers/arch/arm64/regs.h:36` | `#define ICC_SRE_ON` |
| `MAIR_VALUE` | macro | `headers/arch/arm64/regs.h:26` | `#define MAIR_VALUE` |
| `PORT_SWITCH_BYTES` | macro | `headers/arch/arm64/regs.h:46` | `#define PORT_SWITCH_BYTES` |
| `PORT_SWITCH_LR` | macro | `headers/arch/arm64/regs.h:47` | `#define PORT_SWITCH_LR` |
| `PORT_USER_BYTES` | macro | `headers/arch/arm64/regs.h:43` | `#define PORT_USER_BYTES` |
| `SCTLR_EL1_A` | macro | `headers/arch/arm64/regs.h:23` | `#define SCTLR_EL1_A` |
| `SCTLR_EL1_EL0` | macro | `headers/arch/arm64/regs.h:21` | `#define SCTLR_EL1_EL0` |
| `SCTLR_EL1_MMU` | macro | `headers/arch/arm64/regs.h:18` | `#define SCTLR_EL1_MMU` |
| `SCTLR_EL1_ON` | macro | `headers/arch/arm64/regs.h:22` | `#define SCTLR_EL1_ON` |
| `SCTLR_EL1_RES1` | macro | `headers/arch/arm64/regs.h:16` | `#define SCTLR_EL1_RES1` |
| `SPSR_EL1H_MASKED` | macro | `headers/arch/arm64/regs.h:12` | `#define SPSR_EL1H_MASKED` |
| `TCR_T0SZ` | macro | `headers/arch/arm64/regs.h:32` | `#define TCR_T0SZ` |
| `TCR_VALUE` | macro | `headers/arch/arm64/regs.h:33` | `#define TCR_VALUE` |
| `ARCH_COMMON_NO_PORTS_H` | macro | `headers/arch/common/no_ports.h:8` | `#define ARCH_COMMON_NO_PORTS_H` |
| `hal_inb` | function | `headers/arch/common/no_ports.h:15` | `static inline unsigned char hal_inb(unsigned short port)` |
| `hal_outb` | function | `headers/arch/common/no_ports.h:10` | `static inline void hal_outb(unsigned short port, unsigned char val)` |
| `ARCH_COMMON_PLATFORM_H` | macro | `headers/arch/common/platform.h:8` | `#define ARCH_COMMON_PLATFORM_H` |
| `ARCH_HEAP_BASE` | macro | `headers/arch/common/platform.h:18` | `#define ARCH_HEAP_BASE` |
| `ARCH_TEXT_BASE` | macro | `headers/arch/common/platform.h:14` | `#define ARCH_TEXT_BASE` |
| `ARCH_TEXT_CELLS` | macro | `headers/arch/common/platform.h:10` | `#define ARCH_TEXT_CELLS` |
| `arch_fill_quads` | function | `headers/arch/common/platform.h:46` | `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)` |
| `arch_palette_read` | function | `headers/arch/common/platform.h:32` | `static inline void arch_palette_read(unsigned char pal[768])` |
| `arch_palette_write` | function | `headers/arch/common/platform.h:38` | `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)` |
| `arch_ram_top` | function | `headers/arch/common/platform.h:21` | `unsigned long arch_ram_top(void);` |
| `arch_text_cursor_move` | function | `headers/arch/common/platform.h:23` | `static inline void arch_text_cursor_move(unsigned short pos)` |
| `arch_text_cursor_show` | function | `headers/arch/common/platform.h:27` | `static inline void arch_text_cursor_show(int on)` |
| `port_heap_start` | variable | `headers/arch/common/platform.h:17` | `extern char port_heap_start[];` |
| `port_text_cells` | variable | `headers/arch/common/platform.h:13` | `extern volatile char port_text_cells[ARCH_TEXT_CELLS * 2];` |
| `ARCH_CPU_OPS_H` | macro | `headers/arch/cpu_ops.h:7` | `#define ARCH_CPU_OPS_H` |
| `ARCH_HAL_IO_H` | macro | `headers/arch/hal_io.h:3` | `#define ARCH_HAL_IO_H` |
| `ARCH_MACHINE_H` | macro | `headers/arch/machine.h:5` | `#define ARCH_MACHINE_H` |
| `ARCH_MMIO_H` | macro | `headers/arch/mmio.h:7` | `#define ARCH_MMIO_H` |
| `hal_mmio_read16` | function | `headers/arch/mmio.h:31` | `static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr)` |
| `hal_mmio_read32` | function | `headers/arch/mmio.h:10` | `static inline unsigned hal_mmio_read32(const volatile unsigned *addr)` |
| `hal_mmio_read64` | function | `headers/arch/mmio.h:20` | `static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr)` |
| `hal_mmio_read8` | function | `headers/arch/mmio.h:42` | `static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr)` |
| `hal_mmio_write16` | function | `headers/arch/mmio.h:36` | `static inline void hal_mmio_write16(volatile unsigned short *addr,                               ...` |
| `hal_mmio_write32` | function | `headers/arch/mmio.h:15` | `static inline void hal_mmio_write32(volatile unsigned *addr, unsigned val)` |
| `hal_mmio_write64` | function | `headers/arch/mmio.h:25` | `static inline void hal_mmio_write64(volatile unsigned long long *addr,                           ...` |
| `hal_mmio_write8` | function | `headers/arch/mmio.h:47` | `static inline void hal_mmio_write8(volatile unsigned char *addr,                                 ...` |
| `ARCH_PLATFORM_H` | macro | `headers/arch/platform.h:4` | `#define ARCH_PLATFORM_H` |
| `ARCH_PORT_IO_H` | macro | `headers/arch/port_io.h:7` | `#define ARCH_PORT_IO_H` |
| `ARCH_RISCV64_CPU_OPS_H` | macro | `headers/arch/riscv64/cpu_ops.h:7` | `#define ARCH_RISCV64_CPU_OPS_H` |
| `ARCH_SSTATUS_SIE` | macro | `headers/arch/riscv64/cpu_ops.h:9` | `#define ARCH_SSTATUS_SIE` |
| `arch_cpu_nop` | function | `headers/arch/riscv64/cpu_ops.h:78` | `static inline void arch_cpu_nop(void)` |
| `arch_cpu_relax` | function | `headers/arch/riscv64/cpu_ops.h:13` | `static inline void arch_cpu_relax(void)` |
| `arch_cycle_counter` | function | `headers/arch/riscv64/cpu_ops.h:52` | `static inline unsigned long arch_cycle_counter(void)` |
| `arch_halt` | function | `headers/arch/riscv64/cpu_ops.h:59` | `static inline void arch_halt(void)` |
| `arch_irq_disable` | function | `headers/arch/riscv64/cpu_ops.h:35` | `static inline void arch_irq_disable(void)` |
| `arch_irq_enable` | function | `headers/arch/riscv64/cpu_ops.h:40` | `static inline void arch_irq_enable(void)` |
| `arch_irq_restore` | function | `headers/arch/riscv64/cpu_ops.h:29` | `static inline void arch_irq_restore(unsigned long flags)` |
| `arch_irq_save` | function | `headers/arch/riscv64/cpu_ops.h:22` | `static inline unsigned long arch_irq_save(void)` |
| `arch_percpu_self` | function | `headers/arch/riscv64/cpu_ops.h:45` | `static inline unsigned long arch_percpu_self(void)` |
| `arch_program_counter` | function | `headers/arch/riscv64/cpu_ops.h:71` | `static inline unsigned long arch_program_counter(void)` |
| `arch_stack_pointer` | function | `headers/arch/riscv64/cpu_ops.h:64` | `static inline unsigned long arch_stack_pointer(void)` |
| `arch_wait` | function | `headers/arch/riscv64/cpu_ops.h:19` | `void arch_wait(void);` |
| `ARCH_RISCV64_HAL_IO_H` | macro | `headers/arch/riscv64/hal_io.h:4` | `#define ARCH_RISCV64_HAL_IO_H` |
| `hal_mmio_mb` | function | `headers/arch/riscv64/hal_io.h:21` | `static inline void hal_mmio_mb(void)` |
| `hal_mmio_rmb` | function | `headers/arch/riscv64/hal_io.h:16` | `static inline void hal_mmio_rmb(void)` |
| `hal_mmio_wmb` | function | `headers/arch/riscv64/hal_io.h:11` | `static inline void hal_mmio_wmb(void)` |
| `ARCH_RISCV64_MACHINE_H` | macro | `headers/arch/riscv64/machine.h:4` | `#define ARCH_RISCV64_MACHINE_H` |
| `LINUX_RISCV_FLUSH_ICACHE` | macro | `headers/arch/riscv64/machine.h:161` | `#define LINUX_RISCV_FLUSH_ICACHE` |
| `PORT_ALIAS_GB` | macro | `headers/arch/riscv64/machine.h:23` | `#define PORT_ALIAS_GB` |
| `PORT_ARGS` | macro | `headers/arch/riscv64/machine.h:34` | `#define PORT_ARGS(f)` |
| `PORT_EM_MACHINE` | macro | `headers/arch/riscv64/machine.h:8` | `#define PORT_EM_MACHINE` |
| `PORT_FRAME_SP` | macro | `headers/arch/riscv64/machine.h:37` | `#define PORT_FRAME_SP` |
| `PORT_FRAME_TP` | macro | `headers/arch/riscv64/machine.h:38` | `#define PORT_FRAME_TP` |
| `PORT_HIGH_GB` | macro | `headers/arch/riscv64/machine.h:17` | `#define PORT_HIGH_GB` |
| `PORT_HWCAP` | macro | `headers/arch/riscv64/machine.h:12` | `#define PORT_HWCAP` |
| `PORT_LOW_START` | macro | `headers/arch/riscv64/machine.h:20` | `#define PORT_LOW_START` |
| `PORT_MAP_GB` | macro | `headers/arch/riscv64/machine.h:16` | `#define PORT_MAP_GB` |
| `PORT_NR_ARG` | macro | `headers/arch/riscv64/machine.h:35` | `#define PORT_NR_ARG` |
| `PORT_RETURN_ADDRESS` | macro | `headers/arch/riscv64/machine.h:36` | `#define PORT_RETURN_ADDRESS(f)` |
| `PORT_UTS_MACHINE` | macro | `headers/arch/riscv64/machine.h:9` | `#define PORT_UTS_MACHINE` |
| `PTE_BORROWED` | macro | `headers/arch/riscv64/machine.h:64` | `#define PTE_BORROWED` |
| `PTE_EXEC` | macro | `headers/arch/riscv64/machine.h:56` | `#define PTE_EXEC` |
| `PTE_FLAG_BITS` | macro | `headers/arch/riscv64/machine.h:65` | `#define PTE_FLAG_BITS` |
| `PTE_FRAME_BITS` | macro | `headers/arch/riscv64/machine.h:66` | `#define PTE_FRAME_BITS` |
| `PTE_GLOBAL` | macro | `headers/arch/riscv64/machine.h:58` | `#define PTE_GLOBAL` |
| `PTE_READ` | macro | `headers/arch/riscv64/machine.h:54` | `#define PTE_READ` |
| `PTE_USED` | macro | `headers/arch/riscv64/machine.h:61` | `#define PTE_USED` |
| `PTE_USER` | macro | `headers/arch/riscv64/machine.h:57` | `#define PTE_USER` |
| `PTE_VALID` | macro | `headers/arch/riscv64/machine.h:53` | `#define PTE_VALID` |
| `PTE_WRITE` | macro | `headers/arch/riscv64/machine.h:55` | `#define PTE_WRITE` |
| `port_code_clean` | function | `headers/arch/riscv64/machine.h:137` | `static inline void port_code_clean(const unsigned char *page, unsigned long bytes)` |
| `port_code_sync` | function | `headers/arch/riscv64/machine.h:141` | `static inline void port_code_sync(void)` |
| `port_cpu_random` | function | `headers/arch/riscv64/machine.h:155` | `static inline int port_cpu_random(unsigned long *out)` |
| `port_cpu_random_present` | function | `headers/arch/riscv64/machine.h:152` | `static inline int port_cpu_random_present(void)` |
| `port_frame_t` | struct | `headers/arch/riscv64/machine.h:26` | `` |
| `port_own_call` | function | `headers/arch/riscv64/machine.h:162` | `static inline int port_own_call(long nr, long *result)` |
| `port_percpu_set` | function | `headers/arch/riscv64/machine.h:146` | `static inline void port_percpu_set(const void *self)` |
| `port_pte_sync` | function | `headers/arch/riscv64/machine.h:124` | `static inline void port_pte_sync(void)` |
| `port_tlb_flush_all` | function | `headers/arch/riscv64/machine.h:118` | `static inline void port_tlb_flush_all(void)` |
| `port_tlb_flush_page` | function | `headers/arch/riscv64/machine.h:114` | `static inline void port_tlb_flush_page(unsigned long va)` |
| `port_translate_with` | function | `headers/arch/riscv64/machine.h:130` | `static inline void port_translate_with(const unsigned long *l1)` |
| `port_user_regs_get` | function | `headers/arch/riscv64/machine.h:41` | `static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp, unsigned long *tls)` |
| `port_user_regs_start` | function | `headers/arch/riscv64/machine.h:47` | `static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, unsigned long sp)` |
| `pte_address` | function | `headers/arch/riscv64/machine.h:68` | `static inline unsigned long pte_address(unsigned long pte)` |
| `pte_executable` | function | `headers/arch/riscv64/machine.h:86` | `static inline int pte_executable(unsigned long pte)` |
| `pte_frame` | function | `headers/arch/riscv64/machine.h:72` | `static inline unsigned long pte_frame(unsigned long pa)` |
| `pte_kernel_code` | function | `headers/arch/riscv64/machine.h:110` | `static inline unsigned long pte_kernel_code(unsigned long pa)` |
| `pte_kernel_data` | function | `headers/arch/riscv64/machine.h:104` | `static inline unsigned long pte_kernel_data(unsigned long pa)` |
| `pte_kernel_device` | function | `headers/arch/riscv64/machine.h:107` | `static inline unsigned long pte_kernel_device(unsigned long pa)` |
| `pte_move` | function | `headers/arch/riscv64/machine.h:82` | `static inline unsigned long pte_move(unsigned long pte, const void *page)` |
| `pte_table` | function | `headers/arch/riscv64/machine.h:77` | `static inline unsigned long pte_table(const void *table)` |
| `pte_user_page` | function | `headers/arch/riscv64/machine.h:93` | `static inline unsigned long pte_user_page(unsigned long pa, int read, int write, int exec)` |
| `ARCH_NAME` | macro | `headers/arch/riscv64/platform.h:8` | `#define ARCH_NAME` |
| `ARCH_RISCV64_PLATFORM_H` | macro | `headers/arch/riscv64/platform.h:3` | `#define ARCH_RISCV64_PLATFORM_H` |
| `arch_copy_bytes` | function | `headers/arch/riscv64/platform.h:12` | `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` |
| `ARCH_RISCV64_REGS_H` | macro | `headers/arch/riscv64/regs.h:3` | `#define ARCH_RISCV64_REGS_H` |
| `CAUSE_BREAKPOINT` | macro | `headers/arch/riscv64/regs.h:29` | `#define CAUSE_BREAKPOINT` |
| `CAUSE_ECALL_USER` | macro | `headers/arch/riscv64/regs.h:28` | `#define CAUSE_ECALL_USER` |
| `CAUSE_ILLEGAL` | macro | `headers/arch/riscv64/regs.h:30` | `#define CAUSE_ILLEGAL` |
| `CAUSE_PAGE_EXEC` | macro | `headers/arch/riscv64/regs.h:31` | `#define CAUSE_PAGE_EXEC` |
| `CAUSE_PAGE_LOAD` | macro | `headers/arch/riscv64/regs.h:32` | `#define CAUSE_PAGE_LOAD` |
| `CAUSE_PAGE_STORE` | macro | `headers/arch/riscv64/regs.h:33` | `#define CAUSE_PAGE_STORE` |
| `IRQ_TIMER` | macro | `headers/arch/riscv64/regs.h:27` | `#define IRQ_TIMER` |
| `PORT_SWITCH_BYTES` | macro | `headers/arch/riscv64/regs.h:45` | `#define PORT_SWITCH_BYTES` |
| `PORT_SWITCH_LR` | macro | `headers/arch/riscv64/regs.h:46` | `#define PORT_SWITCH_LR` |
| `PORT_USER_BYTES` | macro | `headers/arch/riscv64/regs.h:42` | `#define PORT_USER_BYTES` |
| `RISCV_FP_BYTES` | macro | `headers/arch/riscv64/regs.h:40` | `#define RISCV_FP_BYTES` |
| `RISCV_FRAME_BYTES` | macro | `headers/arch/riscv64/regs.h:36` | `#define RISCV_FRAME_BYTES` |
| `RISCV_FRAME_PC` | macro | `headers/arch/riscv64/regs.h:37` | `#define RISCV_FRAME_PC` |
| `RISCV_FRAME_STATUS` | macro | `headers/arch/riscv64/regs.h:38` | `#define RISCV_FRAME_STATUS` |
| `RISCV_IMAGE_MAGIC` | macro | `headers/arch/riscv64/regs.h:9` | `#define RISCV_IMAGE_MAGIC` |
| `RISCV_IMAGE_MAGIC2` | macro | `headers/arch/riscv64/regs.h:10` | `#define RISCV_IMAGE_MAGIC2` |
| `RISCV_IMAGE_VERSION` | macro | `headers/arch/riscv64/regs.h:8` | `#define RISCV_IMAGE_VERSION` |
| `RISCV_TEXT_OFFSET` | macro | `headers/arch/riscv64/regs.h:7` | `#define RISCV_TEXT_OFFSET` |
| `SATP_SV39` | macro | `headers/arch/riscv64/regs.h:24` | `#define SATP_SV39` |
| `SCAUSE_INTERRUPT` | macro | `headers/arch/riscv64/regs.h:26` | `#define SCAUSE_INTERRUPT` |
| `SCOUNTEREN_TIME` | macro | `headers/arch/riscv64/regs.h:23` | `#define SCOUNTEREN_TIME` |
| `SIE_TIMER` | macro | `headers/arch/riscv64/regs.h:21` | `#define SIE_TIMER` |
| `SSTATUS_FS_DIRTY` | macro | `headers/arch/riscv64/regs.h:17` | `#define SSTATUS_FS_DIRTY` |
| `SSTATUS_SIE` | macro | `headers/arch/riscv64/regs.h:14` | `#define SSTATUS_SIE` |
| `SSTATUS_SPIE` | macro | `headers/arch/riscv64/regs.h:15` | `#define SSTATUS_SPIE` |
| `SSTATUS_SPP` | macro | `headers/arch/riscv64/regs.h:16` | `#define SSTATUS_SPP` |
| `SSTATUS_SUM` | macro | `headers/arch/riscv64/regs.h:18` | `#define SSTATUS_SUM` |
| `SSTATUS_USER` | macro | `headers/arch/riscv64/regs.h:19` | `#define SSTATUS_USER` |
| `A20_CONTROL_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:181` | `#define A20_CONTROL_PORT` |
| `A20_ENABLE_BIT` | macro | `headers/arch/x86/boot/bootdefs.h:182` | `#define A20_ENABLE_BIT` |
| `A20_RESET_CLEAR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:183` | `#define A20_RESET_CLEAR_MASK` |
| `AP_STUB_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:230` | `#define AP_STUB_ADDR` |
| `BIOS_DISK_EXT_ACK_MAGIC` | macro | `headers/arch/x86/boot/bootdefs.h:118` | `#define BIOS_DISK_EXT_ACK_MAGIC` |
| `BIOS_DISK_EXT_CHECK` | macro | `headers/arch/x86/boot/bootdefs.h:116` | `#define BIOS_DISK_EXT_CHECK` |
| `BIOS_DISK_EXT_PACKET_BIT` | macro | `headers/arch/x86/boot/bootdefs.h:119` | `#define BIOS_DISK_EXT_PACKET_BIT` |
| `BIOS_DISK_EXT_REQ_MAGIC` | macro | `headers/arch/x86/boot/bootdefs.h:117` | `#define BIOS_DISK_EXT_REQ_MAGIC` |
| `BIOS_DISK_INT` | macro | `headers/arch/x86/boot/bootdefs.h:115` | `#define BIOS_DISK_INT` |
| `BIOS_DISK_READ_EXT` | macro | `headers/arch/x86/boot/bootdefs.h:120` | `#define BIOS_DISK_READ_EXT` |
| `BIOS_EBDA_MAX` | macro | `headers/arch/x86/boot/bootdefs.h:91` | `#define BIOS_EBDA_MAX` |
| `BIOS_EBDA_MIN` | macro | `headers/arch/x86/boot/bootdefs.h:90` | `#define BIOS_EBDA_MIN` |
| `BIOS_EBDA_SCAN_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:89` | `#define BIOS_EBDA_SCAN_BYTES` |
| `BIOS_EBDA_SEG_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:87` | `#define BIOS_EBDA_SEG_ADDR` |
| `BIOS_EBDA_SEG_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:88` | `#define BIOS_EBDA_SEG_SHIFT` |
| `BIOS_ROM_SCAN_END` | macro | `headers/arch/x86/boot/bootdefs.h:93` | `#define BIOS_ROM_SCAN_END` |
| `BIOS_ROM_SCAN_START` | macro | `headers/arch/x86/boot/bootdefs.h:92` | `#define BIOS_ROM_SCAN_START` |
| `BIOS_VBE_GET_MODE_INFO` | macro | `headers/arch/x86/boot/bootdefs.h:137` | `#define BIOS_VBE_GET_MODE_INFO` |
| `BIOS_VBE_SET_MODE` | macro | `headers/arch/x86/boot/bootdefs.h:138` | `#define BIOS_VBE_SET_MODE` |
| `BIOS_VIDEO_INT` | macro | `headers/arch/x86/boot/bootdefs.h:122` | `#define BIOS_VIDEO_INT` |
| `BIOS_VIDEO_SET_MODE` | macro | `headers/arch/x86/boot/bootdefs.h:125` | `#define BIOS_VIDEO_SET_MODE` |
| `BIOS_VIDEO_TTY_ATTR` | macro | `headers/arch/x86/boot/bootdefs.h:124` | `#define BIOS_VIDEO_TTY_ATTR` |
| `BIOS_VIDEO_TTY_WRITE` | macro | `headers/arch/x86/boot/bootdefs.h:123` | `#define BIOS_VIDEO_TTY_WRITE` |
| `BOOTDEFS_H` | macro | `headers/arch/x86/boot/bootdefs.h:55` | `#define BOOTDEFS_H` |
| `BOOT_BIOS_MAX_SECTORS` | macro | `headers/arch/x86/boot/bootdefs.h:106` | `#define BOOT_BIOS_MAX_SECTORS` |
| `BOOT_CHUNK_SECTORS` | macro | `headers/arch/x86/boot/bootdefs.h:105` | `#define BOOT_CHUNK_SECTORS` |
| `BOOT_DAP_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:67` | `#define BOOT_DAP_ADDR` |
| `BOOT_DAP_OFF_COUNT` | macro | `headers/arch/x86/boot/bootdefs.h:69` | `#define BOOT_DAP_OFF_COUNT` |
| `BOOT_DAP_OFF_LBA_HI` | macro | `headers/arch/x86/boot/bootdefs.h:73` | `#define BOOT_DAP_OFF_LBA_HI` |
| `BOOT_DAP_OFF_LBA_LO` | macro | `headers/arch/x86/boot/bootdefs.h:72` | `#define BOOT_DAP_OFF_LBA_LO` |
| `BOOT_DAP_OFF_OFFSET` | macro | `headers/arch/x86/boot/bootdefs.h:70` | `#define BOOT_DAP_OFF_OFFSET` |
| `BOOT_DAP_OFF_SEGMENT` | macro | `headers/arch/x86/boot/bootdefs.h:71` | `#define BOOT_DAP_OFF_SEGMENT` |
| `BOOT_DAP_SIZE` | macro | `headers/arch/x86/boot/bootdefs.h:68` | `#define BOOT_DAP_SIZE` |
| `BOOT_DRIVE_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:74` | `#define BOOT_DRIVE_ADDR` |
| `BOOT_KASLR_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:75` | `#define BOOT_KASLR_ADDR` |
| `BOOT_KERNEL_BUF_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:101` | `#define BOOT_KERNEL_BUF_ADDR` |
| `BOOT_KERNEL_BUF_SEG` | macro | `headers/arch/x86/boot/bootdefs.h:102` | `#define BOOT_KERNEL_BUF_SEG` |
| `BOOT_KERNEL_LBA` | macro | `headers/arch/x86/boot/bootdefs.h:100` | `#define BOOT_KERNEL_LBA` |
| `BOOT_KERNEL_PHYS_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:103` | `#define BOOT_KERNEL_PHYS_ADDR` |
| `BOOT_PCM2_DMA_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:112` | `#define BOOT_PCM2_DMA_ADDR` |
| `BOOT_PCM2_DMA_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:113` | `#define BOOT_PCM2_DMA_BYTES` |
| `BOOT_PM_STACK_TOP` | macro | `headers/arch/x86/boot/bootdefs.h:108` | `#define BOOT_PM_STACK_TOP` |
| `BOOT_RSDP_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:84` | `#define BOOT_RSDP_ADDR` |
| `BOOT_RSDP_MAGIC` | macro | `headers/arch/x86/boot/bootdefs.h:86` | `#define BOOT_RSDP_MAGIC` |
| `BOOT_RSDP_MAGIC_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:85` | `#define BOOT_RSDP_MAGIC_ADDR` |
| `BOOT_SB16_DMA_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:110` | `#define BOOT_SB16_DMA_ADDR` |
| `BOOT_SB16_DMA_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:111` | `#define BOOT_SB16_DMA_BYTES` |
| `BOOT_SEG_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:64` | `#define BOOT_SEG_NULL` |
| `BOOT_SIGNATURE` | macro | `headers/arch/x86/boot/bootdefs.h:61` | `#define BOOT_SIGNATURE` |
| `BOOT_SIGNATURE_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:62` | `#define BOOT_SIGNATURE_BYTES` |
| `BOOT_STACK_TOP` | macro | `headers/arch/x86/boot/bootdefs.h:65` | `#define BOOT_STACK_TOP` |
| `BOOT_STAGE2_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:97` | `#define BOOT_STAGE2_ADDR` |
| `BOOT_STAGE2_LBA` | macro | `headers/arch/x86/boot/bootdefs.h:95` | `#define BOOT_STAGE2_LBA` |
| `BOOT_STAGE2_SECTORS` | macro | `headers/arch/x86/boot/bootdefs.h:96` | `#define BOOT_STAGE2_SECTORS` |
| `BOOT_STAGE2_SEG` | macro | `headers/arch/x86/boot/bootdefs.h:98` | `#define BOOT_STAGE2_SEG` |
| `CMOS_DATA_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:335` | `#define CMOS_DATA_PORT` |
| `CMOS_EXTMEM_BASE` | macro | `headers/arch/x86/boot/bootdefs.h:340` | `#define CMOS_EXTMEM_BASE` |
| `CMOS_EXTMEM_UNIT` | macro | `headers/arch/x86/boot/bootdefs.h:341` | `#define CMOS_EXTMEM_UNIT` |
| `CMOS_INDEX_PORT` | macro | `headers/arch/x86/boot/bootdefs.h:334` | `#define CMOS_INDEX_PORT` |
| `CMOS_NMI_DISABLE` | macro | `headers/arch/x86/boot/bootdefs.h:336` | `#define CMOS_NMI_DISABLE` |
| `CMOS_REG_EXTMEM_HI` | macro | `headers/arch/x86/boot/bootdefs.h:339` | `#define CMOS_REG_EXTMEM_HI` |
| `CMOS_REG_EXTMEM_LO` | macro | `headers/arch/x86/boot/bootdefs.h:338` | `#define CMOS_REG_EXTMEM_LO` |
| `CMOS_REG_HOURS` | macro | `headers/arch/x86/boot/bootdefs.h:344` | `#define CMOS_REG_HOURS` |
| `CMOS_REG_MINUTES` | macro | `headers/arch/x86/boot/bootdefs.h:343` | `#define CMOS_REG_MINUTES` |
| `CMOS_REG_SECONDS` | macro | `headers/arch/x86/boot/bootdefs.h:342` | `#define CMOS_REG_SECONDS` |
| `CPUID_EXT_FEATURES` | macro | `headers/arch/x86/boot/bootdefs.h:202` | `#define CPUID_EXT_FEATURES` |
| `CPUID_EXT_MAX` | macro | `headers/arch/x86/boot/bootdefs.h:201` | `#define CPUID_EXT_MAX` |
| `CPUID_NEEDED_EDX` | macro | `headers/arch/x86/boot/bootdefs.h:203` | `#define CPUID_NEEDED_EDX` |
| `CR0_CD` | macro | `headers/arch/x86/boot/bootdefs.h:193` | `#define CR0_CD` |
| `CR0_EM` | macro | `headers/arch/x86/boot/bootdefs.h:191` | `#define CR0_EM` |
| `CR0_MP` | macro | `headers/arch/x86/boot/bootdefs.h:190` | `#define CR0_MP` |
| `CR0_NW` | macro | `headers/arch/x86/boot/bootdefs.h:192` | `#define CR0_NW` |
| `CR0_PE` | macro | `headers/arch/x86/boot/bootdefs.h:185` | `#define CR0_PE` |
| `CR0_PE_CLEAR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:186` | `#define CR0_PE_CLEAR_MASK` |
| `CR0_PG` | macro | `headers/arch/x86/boot/bootdefs.h:187` | `#define CR0_PG` |
| `CR0_WP` | macro | `headers/arch/x86/boot/bootdefs.h:188` | `#define CR0_WP` |
| `CR4_OSFXSR` | macro | `headers/arch/x86/boot/bootdefs.h:194` | `#define CR4_OSFXSR` |
| `CR4_OSXMMEXCPT` | macro | `headers/arch/x86/boot/bootdefs.h:195` | `#define CR4_OSXMMEXCPT` |
| `CR4_PAE` | macro | `headers/arch/x86/boot/bootdefs.h:189` | `#define CR4_PAE` |
| `EFER_LME` | macro | `headers/arch/x86/boot/bootdefs.h:205` | `#define EFER_LME` |
| `EFER_NXE` | macro | `headers/arch/x86/boot/bootdefs.h:206` | `#define EFER_NXE` |
| `EFLAGS_ID` | macro | `headers/arch/x86/boot/bootdefs.h:200` | `#define EFLAGS_ID` |
| `GDT32_CODE16_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:210` | `#define GDT32_CODE16_SEL` |
| `GDT32_CODE32_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:208` | `#define GDT32_CODE32_SEL` |
| `GDT32_DATA16_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:211` | `#define GDT32_DATA16_SEL` |
| `GDT32_DATA32_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:209` | `#define GDT32_DATA32_SEL` |
| `GDT32_DESC_CODE16` | macro | `headers/arch/x86/boot/bootdefs.h:216` | `#define GDT32_DESC_CODE16` |
| `GDT32_DESC_CODE32` | macro | `headers/arch/x86/boot/bootdefs.h:214` | `#define GDT32_DESC_CODE32` |
| `GDT32_DESC_DATA16` | macro | `headers/arch/x86/boot/bootdefs.h:217` | `#define GDT32_DESC_DATA16` |
| `GDT32_DESC_DATA32` | macro | `headers/arch/x86/boot/bootdefs.h:215` | `#define GDT32_DESC_DATA32` |
| `GDT32_DESC_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:213` | `#define GDT32_DESC_NULL` |
| `GDT64_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:219` | `#define GDT64_ADDR` |
| `GDT64_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:220` | `#define GDT64_BYTES` |
| `GDT64_CODE_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:231` | `#define GDT64_CODE_SEL` |
| `GDT64_DATA_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:232` | `#define GDT64_DATA_SEL` |
| `GDT64_DESC_CODE` | macro | `headers/arch/x86/boot/bootdefs.h:236` | `#define GDT64_DESC_CODE` |
| `GDT64_DESC_DATA` | macro | `headers/arch/x86/boot/bootdefs.h:237` | `#define GDT64_DESC_DATA` |
| `GDT64_DESC_NULL` | macro | `headers/arch/x86/boot/bootdefs.h:235` | `#define GDT64_DESC_NULL` |
| `GDT64_DESC_UCODE` | macro | `headers/arch/x86/boot/bootdefs.h:239` | `#define GDT64_DESC_UCODE` |
| `GDT64_DESC_UDATA` | macro | `headers/arch/x86/boot/bootdefs.h:238` | `#define GDT64_DESC_UDATA` |
| `GDT64_SMP_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:225` | `#define GDT64_SMP_BYTES` |
| `GDT64_USER_CODE_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:234` | `#define GDT64_USER_CODE_SEL` |
| `GDT64_USER_DATA_SEL` | macro | `headers/arch/x86/boot/bootdefs.h:233` | `#define GDT64_USER_DATA_SEL` |
| `KASLR_ALIGN_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:328` | `#define KASLR_ALIGN_SHIFT` |
| `KASLR_IMAGE_SPAN` | macro | `headers/arch/x86/boot/bootdefs.h:332` | `#define KASLR_IMAGE_SPAN` |
| `KASLR_IMG_OFF_1MB` | macro | `headers/arch/x86/boot/bootdefs.h:330` | `#define KASLR_IMG_OFF_1MB` |
| `KASLR_IMG_OFF_2MB` | macro | `headers/arch/x86/boot/bootdefs.h:331` | `#define KASLR_IMG_OFF_2MB` |
| `KASLR_MAX_UNITS` | macro | `headers/arch/x86/boot/bootdefs.h:329` | `#define KASLR_MAX_UNITS` |
| `KASLR_MIN_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:327` | `#define KASLR_MIN_ADDR` |
| `KMM_DEVICE_PDPT_SLOT` | macro | `headers/arch/x86/boot/bootdefs.h:276` | `#define KMM_DEVICE_PDPT_SLOT` |
| `KMM_FB_MAX_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:280` | `#define KMM_FB_MAX_BYTES` |
| `KMM_FB_PDPT_SLOT` | macro | `headers/arch/x86/boot/bootdefs.h:279` | `#define KMM_FB_PDPT_SLOT` |
| `MSR_EFER` | macro | `headers/arch/x86/boot/bootdefs.h:197` | `#define MSR_EFER` |
| `MSR_PAT` | macro | `headers/arch/x86/boot/bootdefs.h:283` | `#define MSR_PAT` |
| `PAT_ENTRY1_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:284` | `#define PAT_ENTRY1_SHIFT` |
| `PAT_ENTRY_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:285` | `#define PAT_ENTRY_MASK` |
| `PAT_WRITE_COMBINING` | macro | `headers/arch/x86/boot/bootdefs.h:286` | `#define PAT_WRITE_COMBINING` |
| `PT_ADDR_MASK` | macro | `headers/arch/x86/boot/bootdefs.h:254` | `#define PT_ADDR_MASK` |
| `PT_ENTRY_PRESENT` | macro | `headers/arch/x86/boot/bootdefs.h:257` | `#define PT_ENTRY_PRESENT` |
| `PT_ENTRY_USER` | macro | `headers/arch/x86/boot/bootdefs.h:258` | `#define PT_ENTRY_USER` |
| `PT_FILL_ENTRIES` | macro | `headers/arch/x86/boot/bootdefs.h:294` | `#define PT_FILL_ENTRIES` |
| `PT_FILL_START_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:293` | `#define PT_FILL_START_ADDR` |
| `PT_FILL_START_INDEX` | macro | `headers/arch/x86/boot/bootdefs.h:292` | `#define PT_FILL_START_INDEX` |
| `PT_FLAGS_NX` | macro | `headers/arch/x86/boot/bootdefs.h:253` | `#define PT_FLAGS_NX` |
| `PT_FLAGS_PCD` | macro | `headers/arch/x86/boot/bootdefs.h:251` | `#define PT_FLAGS_PCD` |
| `PT_FLAGS_PRESENT_RW` | macro | `headers/arch/x86/boot/bootdefs.h:247` | `#define PT_FLAGS_PRESENT_RW` |
| `PT_FLAGS_PRESENT_RW_PS` | macro | `headers/arch/x86/boot/bootdefs.h:248` | `#define PT_FLAGS_PRESENT_RW_PS` |
| `PT_FLAGS_PS` | macro | `headers/arch/x86/boot/bootdefs.h:249` | `#define PT_FLAGS_PS` |
| `PT_FLAGS_PWT` | macro | `headers/arch/x86/boot/bootdefs.h:252` | `#define PT_FLAGS_PWT` |
| `PT_FLAGS_UNCACHED` | macro | `headers/arch/x86/boot/bootdefs.h:270` | `#define PT_FLAGS_UNCACHED` |
| `PT_FLAGS_USER` | macro | `headers/arch/x86/boot/bootdefs.h:250` | `#define PT_FLAGS_USER` |
| `PT_FLAGS_WC` | macro | `headers/arch/x86/boot/bootdefs.h:287` | `#define PT_FLAGS_WC` |
| `PT_PDPT_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:242` | `#define PT_PDPT_ADDR` |
| `PT_PD_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:243` | `#define PT_PD_ADDR` |
| `PT_PD_ENTRIES` | macro | `headers/arch/x86/boot/bootdefs.h:288` | `#define PT_PD_ENTRIES` |
| `PT_PD_ENTRY_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:289` | `#define PT_PD_ENTRY_BYTES` |
| `PT_PD_INDEX_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:291` | `#define PT_PD_INDEX_SHIFT` |
| `PT_PD_PAGE_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:290` | `#define PT_PD_PAGE_BYTES` |
| `PT_PML4_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:241` | `#define PT_PML4_ADDR` |
| `PT_USER0_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:244` | `#define PT_USER0_ADDR` |
| `PT_USER1_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:245` | `#define PT_USER1_ADDR` |
| `PT_USER_ENTRY` | macro | `headers/arch/x86/boot/bootdefs.h:255` | `#define PT_USER_ENTRY` |
| `PT_USER_NX_ENTRY` | macro | `headers/arch/x86/boot/bootdefs.h:256` | `#define PT_USER_NX_ENTRY` |
| `PT_USER_TABLES_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:314` | `#define PT_USER_TABLES_ADDR` |
| `PT_USER_TABLES_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:315` | `#define PT_USER_TABLES_BYTES` |
| `PT_ZERO_DWORDS` | macro | `headers/arch/x86/boot/bootdefs.h:246` | `#define PT_ZERO_DWORDS` |
| `SB16_DMA_PT_ENTRY` | macro | `headers/arch/x86/boot/bootdefs.h:264` | `#define SB16_DMA_PT_ENTRY` |
| `SB16_DMA_PT_PAGES` | macro | `headers/arch/x86/boot/bootdefs.h:265` | `#define SB16_DMA_PT_PAGES` |
| `SECTOR_BYTES` | macro | `headers/arch/x86/boot/bootdefs.h:57` | `#define SECTOR_BYTES` |
| `SECTOR_DWORD_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:59` | `#define SECTOR_DWORD_SHIFT` |
| `SECTOR_PARAGRAPH_SHIFT` | macro | `headers/arch/x86/boot/bootdefs.h:58` | `#define SECTOR_PARAGRAPH_SHIFT` |
| `VBE_ATTR_LFB` | macro | `headers/arch/x86/boot/bootdefs.h:149` | `#define VBE_ATTR_LFB` |
| `VBE_ATTR_SUPPORTED` | macro | `headers/arch/x86/boot/bootdefs.h:148` | `#define VBE_ATTR_SUPPORTED` |
| `VBE_BPP_24` | macro | `headers/arch/x86/boot/bootdefs.h:156` | `#define VBE_BPP_24` |
| `VBE_BPP_32` | macro | `headers/arch/x86/boot/bootdefs.h:157` | `#define VBE_BPP_32` |
| `VBE_BPP_8` | macro | `headers/arch/x86/boot/bootdefs.h:155` | `#define VBE_BPP_8` |
| `VBE_INFO_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:169` | `#define VBE_INFO_ADDR` |
| `VBE_INFO_BASE_HI_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:178` | `#define VBE_INFO_BASE_HI_OFF` |
| `VBE_INFO_BPP_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:175` | `#define VBE_INFO_BPP_OFF` |
| `VBE_INFO_BPP_SRC_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:154` | `#define VBE_INFO_BPP_SRC_OFF` |
| `VBE_INFO_BYTES_SCAN_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:152` | `#define VBE_INFO_BYTES_SCAN_OFF` |
| `VBE_INFO_FBBASE_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:170` | `#define VBE_INFO_FBBASE_OFF` |
| `VBE_INFO_HEIGHT_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:173` | `#define VBE_INFO_HEIGHT_OFF` |
| `VBE_INFO_PHYSBASE_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:153` | `#define VBE_INFO_PHYSBASE_OFF` |
| `VBE_INFO_PITCH_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:171` | `#define VBE_INFO_PITCH_OFF` |
| `VBE_INFO_VALID_64` | macro | `headers/arch/x86/boot/bootdefs.h:179` | `#define VBE_INFO_VALID_64` |
| `VBE_INFO_VALID_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:174` | `#define VBE_INFO_VALID_OFF` |
| `VBE_INFO_WIDTH_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:172` | `#define VBE_INFO_WIDTH_OFF` |
| `VBE_INFO_XRES_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:150` | `#define VBE_INFO_XRES_OFF` |
| `VBE_INFO_YRES_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:151` | `#define VBE_INFO_YRES_OFF` |
| `VBE_MODE_1024x768x32` | macro | `headers/arch/x86/boot/bootdefs.h:139` | `#define VBE_MODE_1024x768x32` |
| `VBE_MODE_1024x768x8` | macro | `headers/arch/x86/boot/bootdefs.h:142` | `#define VBE_MODE_1024x768x8` |
| `VBE_MODE_640x480x32` | macro | `headers/arch/x86/boot/bootdefs.h:141` | `#define VBE_MODE_640x480x32` |
| `VBE_MODE_640x480x8` | macro | `headers/arch/x86/boot/bootdefs.h:144` | `#define VBE_MODE_640x480x8` |
| `VBE_MODE_800x600x32` | macro | `headers/arch/x86/boot/bootdefs.h:140` | `#define VBE_MODE_800x600x32` |
| `VBE_MODE_800x600x8` | macro | `headers/arch/x86/boot/bootdefs.h:143` | `#define VBE_MODE_800x600x8` |
| `VBE_MODE_ATTR_OFF` | macro | `headers/arch/x86/boot/bootdefs.h:147` | `#define VBE_MODE_ATTR_OFF` |
| `VBE_MODE_INFO_ADDR` | macro | `headers/arch/x86/boot/bootdefs.h:146` | `#define VBE_MODE_INFO_ADDR` |
| `VBE_MODE_LFB` | macro | `headers/arch/x86/boot/bootdefs.h:145` | `#define VBE_MODE_LFB` |
| `address` | function | `headers/arch/x86/boot/bootdefs.h:228` | `* address (below 1 MB so a real-mode SIPI can reach it) and executed by every * AP. It reuses the page tables and...` |
| `ASM_TEXT` | macro | `headers/arch/x86/boot/uefi_tramp.h:14` | `#define ASM_TEXT(x)` |
| `ASM_TEXT_1` | macro | `headers/arch/x86/boot/uefi_tramp.h:13` | `#define ASM_TEXT_1(x)` |
| `UBOOT_GDT_DESC` | macro | `headers/arch/x86/boot/uefi_tramp.h:11` | `#define UBOOT_GDT_DESC` |
| `UBOOT_KERN_BASE` | macro | `headers/arch/x86/boot/uefi_tramp.h:9` | `#define UBOOT_KERN_BASE` |
| `UBOOT_TRAMP` | macro | `headers/arch/x86/boot/uefi_tramp.h:10` | `#define UBOOT_TRAMP` |
| `UEFI_TRAMP_H` | macro | `headers/arch/x86/boot/uefi_tramp.h:5` | `#define UEFI_TRAMP_H` |
| `processor_ok` | function | `headers/arch/x86/boot/uefi_tramp.h:70` | `static int processor_ok(void)` |
| `uefi_tramp_end` | variable | `headers/arch/x86/boot/uefi_tramp.h:66` | `extern const unsigned char uefi_tramp[], uefi_tramp_end[];` |
| `ARCH_X86_CPU_OPS_H` | macro | `headers/arch/x86/cpu_ops.h:13` | `#define ARCH_X86_CPU_OPS_H` |
| `arch_cpu_nop` | function | `headers/arch/x86/cpu_ops.h:99` | `static inline void arch_cpu_nop(void)` |
| `arch_cycle_counter` | function | `headers/arch/x86/cpu_ops.h:63` | `static inline unsigned long arch_cycle_counter(void)` |
| `arch_fpu_restore` | function | `headers/arch/x86/cpu_ops.h:87` | `static inline void arch_fpu_restore(const void *area)` |
| `arch_fpu_save` | function | `headers/arch/x86/cpu_ops.h:82` | `static inline void arch_fpu_save(void *area)` |
| `arch_halt` | function | `headers/arch/x86/cpu_ops.h:70` | `static inline void arch_halt(void)` |
| `arch_irq_disable` | function | `headers/arch/x86/cpu_ops.h:39` | `static inline void arch_irq_disable(void)` |
| `arch_irq_enable` | function | `headers/arch/x86/cpu_ops.h:44` | `static inline void arch_irq_enable(void)` |
| `arch_irq_enable_halt` | function | `headers/arch/x86/cpu_ops.h:50` | `static inline void arch_irq_enable_halt(void)` |
| `arch_irq_restore` | function | `headers/arch/x86/cpu_ops.h:34` | `static inline void arch_irq_restore(unsigned long flags)` |
| `arch_irq_save` | function | `headers/arch/x86/cpu_ops.h:27` | `static inline unsigned long arch_irq_save(void)` |
| `arch_percpu_self` | function | `headers/arch/x86/cpu_ops.h:56` | `static inline unsigned long arch_percpu_self(void)` |
| `arch_program_counter` | function | `headers/arch/x86/cpu_ops.h:92` | `static inline unsigned long arch_program_counter(void)` |
| `arch_stack_pointer` | function | `headers/arch/x86/cpu_ops.h:75` | `static inline unsigned long arch_stack_pointer(void)` |
| `arch_wait` | function | `headers/arch/x86/cpu_ops.h:22` | `static inline void arch_wait(void)` |
| `header` | function | `headers/arch/x86/cpu_ops.h:5` | `* this header (tools/check_arch_coupling.py). A port supplies  * headers/arch/<arch>/cpu_ops.h wi...` |
| `ARCH_X86_CPU_SETUP_H` | macro | `headers/arch/x86/cpu_setup.h:10` | `#define ARCH_X86_CPU_SETUP_H` |
| `cpu_enable_caches` | function | `headers/arch/x86/cpu_setup.h:43` | `static inline void cpu_enable_caches(void)` |
| `cpu_enable_write_combining` | function | `headers/arch/x86/cpu_setup.h:31` | `static inline void cpu_enable_write_combining(void)` |
| `HAL_IO_H` | macro | `headers/arch/x86/hal_io.h:13` | `#define HAL_IO_H` |
| `HAL_LAPIC_EOI_ADDR` | macro | `headers/arch/x86/hal_io.h:35` | `#define HAL_LAPIC_EOI_ADDR` |
| `HAL_PIC1_CMD` | macro | `headers/arch/x86/hal_io.h:19` | `#define HAL_PIC1_CMD` |
| `HAL_PIC1_DATA` | macro | `headers/arch/x86/hal_io.h:21` | `#define HAL_PIC1_DATA` |
| `HAL_PIC2_CMD` | macro | `headers/arch/x86/hal_io.h:23` | `#define HAL_PIC2_CMD` |
| `HAL_PIC2_DATA` | macro | `headers/arch/x86/hal_io.h:25` | `#define HAL_PIC2_DATA` |
| `HAL_PIC_EOI` | macro | `headers/arch/x86/hal_io.h:27` | `#define HAL_PIC_EOI` |
| `HAL_PIT_CH0` | macro | `headers/arch/x86/hal_io.h:32` | `#define HAL_PIT_CH0` |
| `HAL_PIT_CMD` | macro | `headers/arch/x86/hal_io.h:30` | `#define HAL_PIT_CMD` |
| `hal_inb` | function | `headers/arch/x86/hal_io.h:100` | `static inline unsigned char hal_inb(unsigned short port)` |
| `hal_inb` | function | `headers/arch/x86/hal_io.h:139` | `static inline unsigned char hal_inb(unsigned short port)` |
| `hal_inl` | function | `headers/arch/x86/hal_io.h:58` | `static inline unsigned hal_inl(unsigned short port)` |
| `hal_inw` | function | `headers/arch/x86/hal_io.h:113` | `static inline unsigned short hal_inw(unsigned short port)` |
| `hal_inw` | function | `headers/arch/x86/hal_io.h:151` | `static inline unsigned short hal_inw(unsigned short port)` |
| `hal_io_stub_lapic_eois` | variable | `headers/arch/x86/hal_io.h:88` | `extern unsigned hal_io_stub_lapic_eois;` |
| `hal_io_stub_last_port` | variable | `headers/arch/x86/hal_io.h:84` | `extern unsigned hal_io_stub_last_port;` |
| `hal_io_stub_last_val` | variable | `headers/arch/x86/hal_io.h:86` | `extern unsigned hal_io_stub_last_val;` |
| `hal_io_stub_read_val` | variable | `headers/arch/x86/hal_io.h:90` | `extern unsigned char hal_io_stub_read_val;` |
| `hal_io_stub_writes` | variable | `headers/arch/x86/hal_io.h:82` | `extern unsigned hal_io_stub_writes;` |
| `hal_lapic_eoi` | function | `headers/arch/x86/hal_io.h:119` | `static inline void hal_lapic_eoi(void)` |
| `hal_lapic_eoi` | function | `headers/arch/x86/hal_io.h:158` | `static inline void hal_lapic_eoi(void)` |
| `hal_mmio_mb` | function | `headers/arch/x86/hal_io.h:75` | `static inline void hal_mmio_mb(void)` |
| `hal_mmio_rmb` | function | `headers/arch/x86/hal_io.h:70` | `static inline void hal_mmio_rmb(void)` |
| `hal_mmio_wmb` | function | `headers/arch/x86/hal_io.h:65` | `static inline void hal_mmio_wmb(void)` |
| `hal_outb` | function | `headers/arch/x86/hal_io.h:93` | `static inline void hal_outb(unsigned short port, unsigned char val)` |
| `hal_outb` | function | `headers/arch/x86/hal_io.h:134` | `static inline void hal_outb(unsigned short port, unsigned char val)` |
| `hal_outw` | function | `headers/arch/x86/hal_io.h:106` | `static inline void hal_outw(unsigned short port, unsigned short val)` |
| `hal_outw` | function | `headers/arch/x86/hal_io.h:146` | `static inline void hal_outw(unsigned short port, unsigned short val)` |
| `hal_pic_eoi` | function | `headers/arch/x86/hal_io.h:124` | `static inline void hal_pic_eoi(int irq)` |
| `hal_pic_eoi` | function | `headers/arch/x86/hal_io.h:163` | `static inline void hal_pic_eoi(int irq)` |
| `ARCH_X86_MMU_OPS_H` | macro | `headers/arch/x86/mmu_ops.h:11` | `#define ARCH_X86_MMU_OPS_H` |
| `arch_mem_fence` | function | `headers/arch/x86/mmu_ops.h:36` | `static inline void arch_mem_fence(void)` |
| `arch_mmu_root` | function | `headers/arch/x86/mmu_ops.h:14` | `static inline unsigned long arch_mmu_root(void)` |
| `arch_mmu_set_root` | function | `headers/arch/x86/mmu_ops.h:21` | `static inline void arch_mmu_set_root(unsigned long root)` |
| `arch_tlb_flush_all` | function | `headers/arch/x86/mmu_ops.h:31` | `static inline void arch_tlb_flush_all(void)` |
| `arch_tlb_flush_page` | function | `headers/arch/x86/mmu_ops.h:26` | `static inline void arch_tlb_flush_page(unsigned long va)` |
| `ARCH_X86_MSR_H` | macro | `headers/arch/x86/msr.h:2` | `#define ARCH_X86_MSR_H` |
| `MSR_FSBASE` | macro | `headers/arch/x86/msr.h:22` | `#define MSR_FSBASE` |
| `MSR_GSBASE` | macro | `headers/arch/x86/msr.h:23` | `#define MSR_GSBASE` |
| `MSR_KERNEL_GS_BASE` | macro | `headers/arch/x86/msr.h:24` | `#define MSR_KERNEL_GS_BASE` |
| `MSR_LSTAR` | macro | `headers/arch/x86/msr.h:20` | `#define MSR_LSTAR` |
| `MSR_SFMASK` | macro | `headers/arch/x86/msr.h:21` | `#define MSR_SFMASK` |
| `MSR_STAR` | macro | `headers/arch/x86/msr.h:19` | `#define MSR_STAR` |
| `rdmsr` | function | `headers/arch/x86/msr.h:13` | `static inline unsigned long rdmsr(unsigned msr)` |
| `wrmsr` | function | `headers/arch/x86/msr.h:8` | `static inline void wrmsr(unsigned msr, unsigned long val)` |
| `ARCH_HEAP_BASE` | macro | `headers/arch/x86/platform.h:18` | `#define ARCH_HEAP_BASE` |
| `ARCH_NAME` | macro | `headers/arch/x86/platform.h:10` | `#define ARCH_NAME` |
| `ARCH_TEXT_BASE` | macro | `headers/arch/x86/platform.h:16` | `#define ARCH_TEXT_BASE` |
| `ARCH_X86_PLATFORM_H` | macro | `headers/arch/x86/platform.h:7` | `#define ARCH_X86_PLATFORM_H` |
| `VGA_CRTC_CURSOR_HI` | macro | `headers/arch/x86/platform.h:23` | `#define VGA_CRTC_CURSOR_HI` |
| `VGA_CRTC_CURSOR_LO` | macro | `headers/arch/x86/platform.h:24` | `#define VGA_CRTC_CURSOR_LO` |
| `VGA_CRTC_CURSOR_OFF` | macro | `headers/arch/x86/platform.h:25` | `#define VGA_CRTC_CURSOR_OFF` |
| `VGA_CRTC_CURSOR_START` | macro | `headers/arch/x86/platform.h:22` | `#define VGA_CRTC_CURSOR_START` |
| `VGA_CRTC_DATA` | macro | `headers/arch/x86/platform.h:21` | `#define VGA_CRTC_DATA` |
| `VGA_CRTC_INDEX` | macro | `headers/arch/x86/platform.h:20` | `#define VGA_CRTC_INDEX` |
| `VGA_DAC_BYTES` | macro | `headers/arch/x86/platform.h:29` | `#define VGA_DAC_BYTES` |
| `VGA_DAC_DATA` | macro | `headers/arch/x86/platform.h:28` | `#define VGA_DAC_DATA` |
| `VGA_DAC_READ_INDEX` | macro | `headers/arch/x86/platform.h:26` | `#define VGA_DAC_READ_INDEX` |
| `VGA_DAC_WRITE_INDEX` | macro | `headers/arch/x86/platform.h:27` | `#define VGA_DAC_WRITE_INDEX` |
| `arch_copy_bytes` | function | `headers/arch/x86/platform.h:79` | `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` |
| `arch_fill_quads` | function | `headers/arch/x86/platform.h:87` | `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)` |
| `arch_palette_read` | function | `headers/arch/x86/platform.h:49` | `static inline void arch_palette_read(unsigned char pal[VGA_DAC_BYTES])` |
| `arch_palette_write` | function | `headers/arch/x86/platform.h:57` | `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)` |
| `arch_ram_top` | function | `headers/arch/x86/platform.h:66` | `static inline unsigned long arch_ram_top(void)` |
| `arch_text_cursor_move` | function | `headers/arch/x86/platform.h:32` | `static inline void arch_text_cursor_move(unsigned short pos)` |
| `arch_text_cursor_show` | function | `headers/arch/x86/platform.h:40` | `static inline void arch_text_cursor_show(int on)` |
| `PORT_IO_DEFINED` | macro | `headers/arch/x86/port_io.h:10` | `#define PORT_IO_DEFINED` |
| `inb` | function | `headers/arch/x86/port_io.h:17` | `static inline unsigned char inb(unsigned short port)` |
| `insw` | function | `headers/arch/x86/port_io.h:35` | `static inline void insw(unsigned short port, unsigned short *buf,                         unsigne...` |
| `inw` | function | `headers/arch/x86/port_io.h:25` | `static inline unsigned short inw(unsigned short port)` |
| `ktime_ms` | function | `headers/arch/x86/port_io.h:13` | `unsigned long ktime_ms(void);` |
| `outb` | function | `headers/arch/x86/port_io.h:14` | `static inline void outb(unsigned short port, unsigned char val)` |
| `outsw` | function | `headers/arch/x86/port_io.h:42` | `static inline void outsw(unsigned short port, const unsigned short *buf,                         ...` |
| `outw` | function | `headers/arch/x86/port_io.h:22` | `static inline void outw(unsigned short port, unsigned short val)` |
| `waits` | function | `headers/arch/x86/port_io.h:52` | `* and mouse_hw_init issues dozens of waits (measured 5 s of boot).  This  * polls the port once p...` |
| `ARENA_DEFAULT_ALIGN` | macro | `headers/arena.h:38` | `#define ARENA_DEFAULT_ALIGN` |
| `MINIOS_ARENA_H` | macro | `headers/arena.h:33` | `#define MINIOS_ARENA_H` |
| `arena_align_up` | function | `headers/arena.h:62` | `static inline size_t arena_align_up(size_t n, size_t align)` |
| `arena_alloc` | function | `headers/arena.h:81` | `static inline void *arena_alloc(arena_t *a, size_t size, size_t align)` |
| `arena_bytes_for` | function | `headers/arena.h:74` | `static inline size_t arena_bytes_for(size_t count, size_t elem_size)` |
| `arena_checkpoint` | function | `headers/arena.h:113` | `static inline size_t arena_checkpoint(const arena_t *a)` |
| `arena_contains` | function | `headers/arena.h:128` | `static inline int arena_contains(const arena_t *a, const void *ptr)` |
| `arena_free_bytes` | function | `headers/arena.h:101` | `static inline size_t arena_free_bytes(const arena_t *a)` |
| `arena_init` | function | `headers/arena.h:48` | `static inline void arena_init(arena_t *a, void *block, size_t size)` |
| `arena_reset` | function | `headers/arena.h:107` | `static inline void arena_reset(arena_t *a)` |
| `arena_rewind` | function | `headers/arena.h:119` | `static inline int arena_rewind(arena_t *a, size_t checkpoint)` |
| `arena_used` | function | `headers/arena.h:95` | `static inline size_t arena_used(const arena_t *a)` |
| `kfree` | function | `headers/arena.h:25` | `* kfree(back);` |
| `kmalloc` | function | `headers/arena.h:3` | `* * A bump arena serves one kmalloc (kernel) or malloc (ring-3) with pointer * bumps instead of N allocator round...` |
| `minios_arena` | struct | `headers/arena.h:41` | `` |
| `AUDIO_CHANNELS_MONO` | macro | `headers/audio.h:16` | `#define AUDIO_CHANNELS_MONO` |
| `AUDIO_FORMAT_S16` | macro | `headers/audio.h:18` | `#define AUDIO_FORMAT_S16` |
| `AUDIO_FORMAT_U8` | macro | `headers/audio.h:17` | `#define AUDIO_FORMAT_U8` |
| `AUDIO_H` | macro | `headers/audio.h:2` | `#define AUDIO_H` |
| `AUDIO_RATE_DEFAULT` | macro | `headers/audio.h:15` | `#define AUDIO_RATE_DEFAULT` |
| `audio_get_volume` | function | `headers/audio.h:34` | `unsigned audio_get_volume(void);` |
| `audio_init` | function | `headers/audio.h:21` | `int audio_init(void);` |
| `audio_pcm_close` | function | `headers/audio.h:30` | `void audio_pcm_close(void);` |
| `audio_pcm_open` | function | `headers/audio.h:27` | `int audio_pcm_open(unsigned rate, unsigned channels, unsigned format);` |
| `audio_pcm_pump` | function | `headers/audio.h:29` | `void audio_pcm_pump(void);` |
| `audio_pcm_submit` | function | `headers/audio.h:28` | `int audio_pcm_submit(const void *buf, unsigned len);` |
| `audio_sb16_present` | function | `headers/audio.h:37` | `int audio_sb16_present(void);` |
| `audio_set_volume` | function | `headers/audio.h:33` | `void audio_set_volume(unsigned volume);` |
| `audio_stream_close` | function | `headers/audio.h:41` | `void audio_stream_close(int id);` |
| `audio_stream_open` | function | `headers/audio.h:40` | `int audio_stream_open(void);` |
| `audio_stream_submit` | function | `headers/audio.h:42` | `int audio_stream_submit(int id, const void *buf, unsigned len);` |
| `audio_stream_volume` | function | `headers/audio.h:43` | `void audio_stream_volume(int id, unsigned char vol);` |
| `audio_tone` | function | `headers/audio.h:24` | `void audio_tone(unsigned freq);` |
| `AVATAR_DATA_H` | macro | `headers/avatar_data.h:6` | `#define AVATAR_DATA_H` |
| `AVATAR_SIZE` | macro | `headers/avatar_data.h:8` | `#define AVATAR_SIZE` |
| `BATCH_ERR_COUNT` | macro | `headers/batch.h:49` | `#define BATCH_ERR_COUNT` |
| `BATCH_ERR_OPCODE` | macro | `headers/batch.h:51` | `#define BATCH_ERR_OPCODE` |
| `BATCH_ERR_PTR` | macro | `headers/batch.h:50` | `#define BATCH_ERR_PTR` |
| `BATCH_H` | macro | `headers/batch.h:2` | `#define BATCH_H` |
| `BATCH_MAX_OPS` | macro | `headers/batch.h:41` | `#define BATCH_MAX_OPS` |
| `BATCH_OK` | macro | `headers/batch.h:48` | `#define BATCH_OK` |
| `BATCH_OP_GETPID` | macro | `headers/batch.h:46` | `#define BATCH_OP_GETPID` |
| `BATCH_OP_NOP` | macro | `headers/batch.h:43` | `#define BATCH_OP_NOP` |
| `BATCH_OP_TIME` | macro | `headers/batch.h:45` | `#define BATCH_OP_TIME` |
| `BATCH_OP_YIELD` | macro | `headers/batch.h:44` | `#define BATCH_OP_YIELD` |
| `batch_exec` | function | `headers/batch.h:62` | `long batch_exec(const batch_op_t *ops, long *results, int count, int *completed, batch_handler_t dispatch);` |
| `batch_op_t` | struct | `headers/batch.h:53` | `` |
| `BLOCK_H` | macro | `headers/block.h:2` | `#define BLOCK_H` |
| `BLOCK_SHIFT` | macro | `headers/block.h:8` | `#define BLOCK_SHIFT` |
| `BLOCK_SIZE` | macro | `headers/block.h:7` | `#define BLOCK_SIZE` |
| `SECTORS_PER_BLOCK` | macro | `headers/block.h:9` | `#define SECTORS_PER_BLOCK` |
| `block_disk_sectors` | function | `headers/block.h:41` | `unsigned long block_disk_sectors(void);` |
| `block_flush` | function | `headers/block.h:27` | `void block_flush(void);` |
| `block_init` | function | `headers/block.h:12` | `void block_init(void);` |
| `block_read` | function | `headers/block.h:18` | `int block_read(unsigned int block_num, void *buf);` |

Next: [SYMBOLS_p7.md](SYMBOLS_p7.md)
