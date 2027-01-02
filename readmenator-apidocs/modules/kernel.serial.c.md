# `kernel/serial.c`

> Source: [kernel/serial.c:1](../../kernel/serial.c#L1) | language `c` | coverage 36.4% | [API index](../index.md)

serial.c -- COM1 16550 UART driver.

## Contents

- **Functions:** [`serial_init`](#serial_init), [`serial_irq_enable`](#serial_irq_enable), [`serial_putc`](#serial_putc), [`serial_e_count`](#serial_e_count), [`serial_puts`](#serial_puts), [`serial_available`](#serial_available), [`serial_getc`](#serial_getc)
- **Macros:** [`COM1`](#com1), [`SERIAL_ABSENT`](#serial_absent), [`SERIAL_IER_RX`](#serial_ier_rx)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_serial_c__serial_puts(["serial_puts"])
    n_kernel_serial_c__serial_putc(["serial_putc"])
    n_kernel_serial_c__SERIAL_IER_RX(["SERIAL_IER_RX"])
    n_headers_arch_x86_port_io_h__outb["port_io.outb"]
    n_kernel_serial_c__serial_getc(["serial_getc"])
    n_headers_arch_x86_port_io_h__inb["port_io.inb"]
    n_kernel_serial_c__serial_puts --> n_kernel_serial_c__serial_putc
    n_kernel_serial_c__SERIAL_IER_RX -.-> n_headers_arch_x86_port_io_h__outb
    n_kernel_serial_c__serial_getc -.-> n_headers_arch_x86_port_io_h__inb
```

## Functions

<a id="serial_init"></a>

### `serial_init`

`function` | [kernel/serial.c:26](../../kernel/serial.c#L26)

```c
void serial_init(void)
```

========== Serial console (COM1) ==========

> **Inherited:** Documentation from [`serial_init`](#serial_init) (headers/kernel.h:77).

---

<a id="serial_irq_enable"></a>

### `serial_irq_enable`

`function` | [kernel/serial.c:45](../../kernel/serial.c#L45)

```c
void serial_irq_enable(void)
```

Docstring: Let received bytes raise IRQ4.

Its handler only acknowledges: the interrupt is there to end a halt, and the readers poll as ever.

---

<a id="serial_putc"></a>

### `serial_putc`

`function` | [kernel/serial.c:49](../../kernel/serial.c#L49)

```c
void serial_putc(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

*Called by:* [`serial_puts`](#serial_puts)

---

<a id="serial_e_count"></a>

### `serial_e_count`

`function` | [kernel/serial.c:54](../../kernel/serial.c#L54)

```c
unsigned long serial_e_count(void)
```

**Returns:** `unsigned long`

---

<a id="serial_puts"></a>

### `serial_puts`

`function` | [kernel/serial.c:56](../../kernel/serial.c#L56)

```c
void serial_puts(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

*Calls:* [`serial_putc`](#serial_putc)

---

<a id="serial_available"></a>

### `serial_available`

`function` | [kernel/serial.c:58](../../kernel/serial.c#L58)

```c
int serial_available(void)
```

first 'E' writer's RA/CPU

**Returns:** `int`

> **Inherited:** Documentation from [`serial_available`](#serial_available) (headers/kernel.h:83).

---

<a id="serial_getc"></a>

### `serial_getc`

`function` | [kernel/serial.c:60](../../kernel/serial.c#L60)

```c
int serial_getc(void)
```

**Returns:** `int`

*Calls:* [`inb`](headers.arch.x86.port_io.h.md#inb)

---

## Macros

<a id="com1"></a>

### `COM1`

`macro` | [kernel/serial.c:18](../../kernel/serial.c#L18)

```c
#define COM1
```

---

<a id="serial_absent"></a>

### `SERIAL_ABSENT`

`macro` | [kernel/serial.c:19](../../kernel/serial.c#L19)

```c
#define SERIAL_ABSENT
```

---

<a id="serial_ier_rx"></a>

### `SERIAL_IER_RX`

`macro` | [kernel/serial.c:20](../../kernel/serial.c#L20)

```c
#define SERIAL_IER_RX
```

*Calls:* [`outb`](headers.arch.x86.port_io.h.md#outb)

---
