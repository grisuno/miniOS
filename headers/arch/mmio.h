/** Docstring: Device register load and store, the same on every architecture.
 *
 * Plain volatile dereferences of one access size. Ordering between device and
 * memory accesses is the port's business (hal_mmio_wmb, rmb and mb).
 */
#ifndef ARCH_MMIO_H
#define ARCH_MMIO_H

/** Docstring: Read a 32-bit device register. */
static inline unsigned hal_mmio_read32(const volatile unsigned *addr) {
    return *addr;
}

/** Docstring: Write a 32-bit device register. */
static inline void hal_mmio_write32(volatile unsigned *addr, unsigned val) {
    *addr = val;
}

/** Docstring: Read a 64-bit device register. */
static inline unsigned long long hal_mmio_read64(const volatile unsigned long long *addr) {
    return *addr;
}

/** Docstring: Write a 64-bit device register. */
static inline void hal_mmio_write64(volatile unsigned long long *addr,
                                    unsigned long long val) {
    *addr = val;
}

/** Docstring: Read a 16-bit device register. */
static inline unsigned short hal_mmio_read16(const volatile unsigned short *addr) {
    return *addr;
}

/** Docstring: Write a 16-bit device register. */
static inline void hal_mmio_write16(volatile unsigned short *addr,
                                    unsigned short val) {
    *addr = val;
}

/** Docstring: Read an 8-bit device register. */
static inline unsigned char hal_mmio_read8(const volatile unsigned char *addr) {
    return *addr;
}

/** Docstring: Write an 8-bit device register. */
static inline void hal_mmio_write8(volatile unsigned char *addr,
                                   unsigned char val) {
    *addr = val;
}

#endif
