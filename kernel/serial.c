#include "kernel.h"
#include "sched.h"

/* serial.c -- COM1 16550 UART driver.
 *
 * Provides blocking serial I/O for the kernel console.  The serial port
 * mirrors all VGA output and drives the pty serial console used by the
 * MCP bridge and the BDD suite.
 *
 * Contract:
 *   serial_init must be called once before any other serial function.
 *   serial_putc blocks until the transmit buffer is empty, then sends one byte.
 *   serial_getc returns the next byte from the receive buffer, or -1 if empty.
 *   serial_available returns nonzero when at least one byte is ready.
 *   serial_puts is a convenience wrapper that sends a NUL-terminated string.
 */

#define COM1 0x3F8
#define SERIAL_ABSENT 0xFF
#define SERIAL_IER_RX 0x01

static void reg_write(int reg, unsigned char value) {
    outb((unsigned short)(COM1 + reg), value);
}

void serial_init(void) {
    reg_write(1, 0x00);
    reg_write(3, 0x80);
    reg_write(0, 0x01);
    reg_write(1, 0x00);
    reg_write(3, 0x03);
    reg_write(2, 0xC7);
    reg_write(4, 0x0B);
}

static int serial_tx_ready(void) { return inb(COM1 + 5) & 0x20; }
/* A missing port reads as all ones, which is not a byte. */
static int serial_rx_ready(void) {
    unsigned char s = inb(COM1 + 5);
    return s != SERIAL_ABSENT && (s & 0x01);
}

/** Docstring: Let received bytes raise IRQ4. Its handler only acknowledges:
 * the interrupt is there to end a halt, and the readers poll as ever. */
void serial_irq_enable(void) {
    reg_write(1, SERIAL_IER_RX);
}

void serial_putc(char c) {
    while (!serial_tx_ready());
    reg_write(0, (unsigned char)c);
}

unsigned long serial_e_count(void) { return 0; }

void serial_puts(const char *s) { while (*s) serial_putc(*s++); }

int serial_available(void) { return serial_rx_ready(); }

int serial_getc(void) { return serial_rx_ready() ? (int)inb(COM1) : -1; }
