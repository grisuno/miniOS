/** Docstring: Interfaces between the shared part of the device-tree ports
 * (arch/common) and each port (arch/arm64, arch/riscv64). */
#ifndef PORT_H
#define PORT_H

#include "arch/machine.h"

/** Docstring: Timer interrupts per second. */
#define PORT_TICK_HZ 100UL

/** Docstring: Interrupt dispatch (platform.c of the port). */
void port_irq(port_frame_t *f);
/** Docstring: The timer interrupt's work, once per tick (clock.c). */
void port_tick(void);
/** Docstring: Counter steps between two ticks. */
unsigned long port_tick_period(void);
/** Docstring: Rate of arch_cycle_counter. */
unsigned long port_timer_hz(void);
/** Docstring: Seconds since 1970 from the machine's clock, 0 without one. */
unsigned long port_rtc_seconds(void);
/** Docstring: Ask the firmware to stop the machine or to restart it. */
void port_firmware_stop(int restart);

/** Docstring: Device tree handed over by the boot loader, 0 when invalid. */
extern const void *port_fdt;

/** Docstring: Find the RAM bank and build the identity map; 0 on failure. */
int port_memory_init(const void *fdt);
void port_mmu_on(unsigned long table);
/** Docstring: Size of the RAM bank the kernel runs in. */
unsigned long port_ram_bytes(void);

/** Docstring: Locate the UART and enable it. */
void port_uart_init(void);

/** Docstring: Start the 100 Hz tick. Returns 0 when the machine has no
 * interrupt controller this port drives. */
int port_tick_start(void);

/** Docstring: Allocate a framebuffer and point the emulator's ramfb at it.
 * Returns 0 when the machine offers none. */
int port_display_init(int width, int height);

/** Docstring: Attach every virtio keyboard and pointer; returns the count. */
int port_input_init(void);
/** Docstring: Fill out from a hardware random source: the processor's or a
 * virtio entropy device. 1 on success, 0 when the machine has neither. */
int port_entropy(void *out, unsigned long len);
/** Docstring: Drain pending input events; runs on the tick. */
void port_input_poll(void);

#endif
