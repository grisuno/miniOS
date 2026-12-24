/** Docstring: x86 port I/O hardware abstraction contract.
 *
 * Centralizes every port number, controller command and device address
 * the timer ISR path touches, so sched.c no longer carries bare port
 * literals or raw inb/outb asm. The inline accessors emit exactly the
 * same instructions as the previous open-coded sites. Under
 * HAL_IO_HOST_TEST the accessors log to stub counters instead of
 * executing privileged instructions, which makes the constant mapping
 * host-testable without hardware.
 */

#ifndef HAL_IO_H
#define HAL_IO_H

#include "drivers/ps2_regs.h"
#include "arch/mmio.h"

/** Docstring: Master PIC command port. */
#define HAL_PIC1_CMD 0x20
/** Docstring: Master PIC data port. */
#define HAL_PIC1_DATA 0x21
/** Docstring: Slave PIC command port. */
#define HAL_PIC2_CMD 0xA0
/** Docstring: Slave PIC data port. */
#define HAL_PIC2_DATA 0xA1
/** Docstring: PIC end-of-interrupt command byte. */
#define HAL_PIC_EOI 0x20

/** Docstring: PIT mode/command port. */
#define HAL_PIT_CMD 0x43
/** Docstring: PIT channel 0 data port. */
#define HAL_PIT_CH0 0x40

/** Docstring: Local APIC end-of-interrupt MMIO address. */
#define HAL_LAPIC_EOI_ADDR 0xFEE000B0UL

/* ---- Memory-mapped I/O ----
 *
 * Device register access and the fences that order it. These are plain
 * dereferences and x86 fences, so the same definition serves the kernel and
 * the host tests (unlike the port primitives below, which cannot execute off
 * target and therefore need stubs).
 *
 * A device region must be mapped uncached (see kmm_map_uncached): a
 * write-back mapping lets a register read be answered from cache, and a stale
 * event-ring status register is a driver that works on nothing. The fences
 * are the other half of the contract: TRB writes must be ordered before the
 * doorbell store that publishes them, and event TRB reads before the cycle
 * bit is released for reuse.
 */

/** Docstring: 32-bit port write (PCI config window, bus-master IDE). */
static inline void hal_outl(unsigned short port, unsigned val) {
    __asm__ volatile("outl %0, %1" : : "a"(val), "Nd"(port));
}

/** Docstring: 32-bit port read. */
static inline unsigned hal_inl(unsigned short port) {
    unsigned val;
    __asm__ volatile("inl %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

/** Docstring: Write memory barrier, orders prior stores before later stores. */
static inline void hal_mmio_wmb(void) {
    __asm__ volatile("sfence" ::: "memory");
}

/** Docstring: Read memory barrier, orders prior loads before later loads. */
static inline void hal_mmio_rmb(void) {
    __asm__ volatile("lfence" ::: "memory");
}

/** Docstring: Full memory barrier, orders every prior access before later ones. */
static inline void hal_mmio_mb(void) {
    __asm__ volatile("mfence" ::: "memory");
}

#ifdef HAL_IO_HOST_TEST

/** Docstring: Stub log for host tests, counts port writes. */
extern unsigned hal_io_stub_writes;
/** Docstring: Stub log for host tests, last port written. */
extern unsigned hal_io_stub_last_port;
/** Docstring: Stub log for host tests, last value written. */
extern unsigned hal_io_stub_last_val;
/** Docstring: Stub log for host tests, counts LAPIC EOI calls. */
extern unsigned hal_io_stub_lapic_eois;
/** Docstring: Canned byte returned by stub port reads. */
extern unsigned char hal_io_stub_read_val;

/** Docstring: Stub port byte write, records port and value. */
static inline void hal_outb(unsigned short port, unsigned char val) {
    hal_io_stub_writes++;
    hal_io_stub_last_port = port;
    hal_io_stub_last_val = val;
}

/** Docstring: Stub port byte read, returns the canned value. */
static inline unsigned char hal_inb(unsigned short port) {
    (void)port;
    return hal_io_stub_read_val;
}

/** Docstring: Stub port word write, records port and low byte. */
static inline void hal_outw(unsigned short port, unsigned short val) {
    hal_io_stub_writes++;
    hal_io_stub_last_port = port;
    hal_io_stub_last_val = (unsigned)(val & 0xFFU);
}

/** Docstring: Stub port word read, returns the canned value. */
static inline unsigned short hal_inw(unsigned short port) {
    (void)port;
    return (unsigned short)hal_io_stub_read_val;
}

/** Docstring: Stub LAPIC EOI, counts calls. */
static inline void hal_lapic_eoi(void) {
    hal_io_stub_lapic_eois++;
}

/** Docstring: Stub PIC EOI for an IRQ line. */
static inline void hal_pic_eoi(int irq) {
    if (irq >= 8) {
        hal_outb(HAL_PIC2_CMD, HAL_PIC_EOI);
    }
    hal_outb(HAL_PIC1_CMD, HAL_PIC_EOI);
}

#else

/** Docstring: Emit a port byte write. */
static inline void hal_outb(unsigned short port, unsigned char val) {
    __asm__ volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}

/** Docstring: Emit a port byte read. */
static inline unsigned char hal_inb(unsigned short port) {
    unsigned char r;
    __asm__ volatile("inb %1, %0" : "=a"(r) : "Nd"(port));
    return r;
}

/** Docstring: Emit a port word write. */
static inline void hal_outw(unsigned short port, unsigned short val) {
    __asm__ volatile("outw %0, %1" : : "a"(val), "Nd"(port));
}

/** Docstring: Emit a port word read. */
static inline unsigned short hal_inw(unsigned short port) {
    unsigned short r;
    __asm__ volatile("inw %1, %0" : "=a"(r) : "Nd"(port));
    return r;
}

/** Docstring: Acknowledge the local APIC after an IPI-driven tick. */
static inline void hal_lapic_eoi(void) {
    *(volatile unsigned *)HAL_LAPIC_EOI_ADDR = 0;
}

/** Docstring: Send end-of-interrupt for an IRQ line. */
static inline void hal_pic_eoi(int irq) {
    if (irq >= 8) {
        hal_outb(HAL_PIC2_CMD, HAL_PIC_EOI);
    }
    hal_outb(HAL_PIC1_CMD, HAL_PIC_EOI);
}

#endif

#endif
