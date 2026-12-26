/** Docstring: Port access on a machine without a port space.
 *
 * The byte accessors exist because the keyboard layer also serves sources that
 * are not a PS/2 controller; a port read answers zero, which every status
 * register reads as "nothing pending".
 */
#ifndef ARCH_COMMON_NO_PORTS_H
#define ARCH_COMMON_NO_PORTS_H

static inline void hal_outb(unsigned short port, unsigned char val) {
    (void)port;
    (void)val;
}

static inline unsigned char hal_inb(unsigned short port) {
    (void)port;
    return 0;
}

#endif
