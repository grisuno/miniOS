/** Docstring: Interfaces between the files of the AArch64 port. */
#ifndef ARM64_H
#define ARM64_H

/** Docstring: Registers saved by the vectors (start.S SAVE_FRAME). */
typedef struct {
    unsigned long x[31];
    unsigned long elr;
    unsigned long spsr;
} arm64_frame_t;

/** Docstring: Interrupt dispatch (platform.c). */
void arm64_irq(arm64_frame_t *f);

/** Docstring: Device tree handed over by the boot loader, 0 when invalid. */
extern const void *arm64_fdt;

/** Docstring: Exception level the loader entered at: 2 means the kernel owns
 * the hypervisor level and firmware calls go to EL3 (SMC), 1 that a hypervisor
 * answers them (HVC). */
extern unsigned long arm64_entry_level;

/** Docstring: Find the RAM bank and build the identity map; 0 on failure. */
int arm64_memory_init(const void *fdt);
void arm64_mmu_on(unsigned long table);
/** Docstring: Size of the RAM bank the kernel runs in. */
unsigned long arm64_ram_bytes(void);

/** Docstring: Locate the UART and enable it. */
void arm64_uart_init(void);

/** Docstring: Locate the interrupt controller and start the 100 Hz tick.
 * Returns 0 when the machine has no controller this port drives. */
int arm64_tick_start(void);

/** Docstring: Allocate a framebuffer and point the emulator's ramfb at it.
 * Returns 0 when the machine offers none. */
int arm64_display_init(int width, int height);

/** Docstring: Attach every virtio keyboard and pointer; returns the count. */
int arm64_input_init(void);
/** Docstring: Fill out from a hardware random source: the RNDR register or a
 * virtio entropy device. 1 on success, 0 when the machine has neither. */
int arm64_entropy(void *out, unsigned long len);
/** Docstring: Drain pending input events; runs on the tick. */
void arm64_input_poll(void);

/** Docstring: Stop or restart the machine through PSCI. */
void arm64_psci(unsigned long function);
#define PSCI_SYSTEM_OFF 0x84000008UL
#define PSCI_SYSTEM_RESET 0x84000009UL

#endif
