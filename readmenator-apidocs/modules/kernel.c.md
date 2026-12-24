# `kernel.c`

> Source: [kernel.c:1](../../kernel.c#L1) | language `c` | coverage 38.5% | [API index](../index.md)

kernel.c -- Mediator: boot orchestration and the syscall trampoline.

## Contents

- **Functions:** [`table`](#table), [`syscall_init`](#syscall_init), [`ksyscall`](#ksyscall), [`kstack`](#kstack), [`ms`](#ms), [`bootlog_mark`](#bootlog_mark), [`bootlog_report`](#bootlog_report), [`__attribute__`](#__attribute__), [`size`](#size), [`tables`](#tables)
- **Macros:** [`KSYM_MAX`](#ksym_max), [`BOOTLOG_MAX`](#bootlog_max)
- **Variables:** [`syscall_kstack`](#syscall_kstack), [`ramdisk_start`](#ramdisk_start), [`ramdisk_end`](#ramdisk_end)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_c____attribute__(["__attribute__"])
    n_kernel_c__bootlog_mark(["bootlog_mark"])
    n_kernel_c__syscall_init(["syscall_init"])
    n_headers_arch_x86_msr_h__rdmsr["msr.rdmsr"]
    n_headers_arch_x86_msr_h__wrmsr["msr.wrmsr"]
    n_headers_abi_h__abi_check_manifest["abi.abi_check_manifest"]
    n_headers_acpi_hw_h__acpi_init["acpi_hw.acpi_init"]
    n_headers_arch_x86_cpu_setup_h__cpu_enable_write_combining["cpu_setup.cpu_enable_write_combining"]
    n_headers_arch_x86_port_io_h__outb["port_io.outb"]
    n_headers_block_h__block_disk_sectors["block.block_disk_sectors"]
    n_headers_block_h__block_init["block.block_init"]
    n_headers_minifs_h__minifs_init["minifs.minifs_init"]
    n_headers_minifs_h__minifs_mount["minifs.minifs_mount"]
    n_headers_net_h__net_init["net.net_init"]
    n_headers_net_net_config_h__net_config_update["net_config.net_config_update"]
    n_headers_pcache_h__pcache_init["pcache.pcache_init"]
    n_headers_pty_h__pty_init["pty.pty_init"]
    n_headers_sb16_h__sb16_init["sb16.sb16_init"]
    n_headers_sched_h__sched_init["sched.sched_init"]
    n_headers_settings_h__settings_init["settings.settings_init"]
    n_headers_smp_h__smp_init["smp.smp_init"]
    n_headers_tty_h__tty_init["tty.tty_init"]
    n_headers_vga_fb_h__vga_fb_boot_config["vga_fb.vga_fb_boot_config"]
    n_headers_vga_fb_h__vga_fb_init["vga_fb.vga_fb_init"]
    n_headers_vga_fb_h__vga_fb_term_ring_init["vga_fb.vga_fb_term_ring_init"]
    n_kernel_c____attribute__ --> n_kernel_c__bootlog_mark
    n_kernel_c____attribute__ --> n_kernel_c__syscall_init
    n_kernel_c__syscall_init -.-> n_headers_arch_x86_msr_h__rdmsr
    n_kernel_c__syscall_init -.-> n_headers_arch_x86_msr_h__wrmsr
    n_kernel_c____attribute__ -.-> n_headers_abi_h__abi_check_manifest
    n_kernel_c____attribute__ -.-> n_headers_acpi_hw_h__acpi_init
    n_kernel_c____attribute__ -.-> n_headers_arch_x86_cpu_setup_h__cpu_enable_write_combining
    n_kernel_c____attribute__ -.-> n_headers_arch_x86_port_io_h__outb
    n_kernel_c____attribute__ -.-> n_headers_block_h__block_disk_sectors
    n_kernel_c____attribute__ -.-> n_headers_block_h__block_init
    n_kernel_c____attribute__ -.-> n_headers_minifs_h__minifs_init
    n_kernel_c____attribute__ -.-> n_headers_minifs_h__minifs_mount
    n_kernel_c____attribute__ -.-> n_headers_net_h__net_init
    n_kernel_c____attribute__ -.-> n_headers_net_net_config_h__net_config_update
    n_kernel_c____attribute__ -.-> n_headers_pcache_h__pcache_init
    n_kernel_c____attribute__ -.-> n_headers_pty_h__pty_init
    n_kernel_c____attribute__ -.-> n_headers_sb16_h__sb16_init
    n_kernel_c____attribute__ -.-> n_headers_sched_h__sched_init
    n_kernel_c____attribute__ -.-> n_headers_settings_h__settings_init
    n_kernel_c____attribute__ -.-> n_headers_smp_h__smp_init
    n_kernel_c____attribute__ -.-> n_headers_tty_h__tty_init
    n_kernel_c____attribute__ -.-> n_headers_vga_fb_h__vga_fb_boot_config
    n_kernel_c____attribute__ -.-> n_headers_vga_fb_h__vga_fb_init
    n_kernel_c____attribute__ -.-> n_headers_vga_fb_h__vga_fb_term_ring_init
```

## Functions

<a id="table"></a>

### `table`

`function` | [kernel.c:110](../../kernel.c#L110)

```c
* Symbol table (for resolving program references) * ================================================================ */ #define KSYM_MAX 256 /* ---- SYSCALL/SYSRET setup ------------------------------
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `references` | `for resolving program` |  |  |

**Returns:** `* Symbol`

---

<a id="syscall_init"></a>

### `syscall_init`

`function` | [kernel.c:123](../../kernel.c#L123)

```c
void syscall_init(void)
```

========== Linux syscall interface ==========

> **Inherited:** Documentation from [`syscall_init`](#syscall_init) (headers/kernel.h:807).

*Calls:* [`rdmsr`](headers.arch.x86.msr.h.md#rdmsr), [`wrmsr`](headers.arch.x86.msr.h.md#wrmsr)

*Called by:* [`__attribute__`](#__attribute__)

---

<a id="ksyscall"></a>

### `ksyscall`

`function` `extern` | [kernel.c:136](../../kernel.c#L136)

```c
extern long ksyscall(long n, long a1, long a2, long a3, long a4, long a5, long a6);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `long` |  |  |
| `a1` | `long` |  |  |
| `a2` | `long` |  |  |
| `a3` | `long` |  |  |
| `a4` | `long` |  |  |
| `a5` | `long` |  |  |
| `a6` | `long` |  |  |

**Returns:** `long`

---

<a id="kstack"></a>

### `kstack`

`function` | [kernel.c:152](../../kernel.c#L152)

```c
* Reading gs:8 instead resolves every thread to the wrong kstack (0 on * the BSP, 1 on APs): harmless while a single process runs, fatal as * soon as two threads syscall concurrently. */ _Static_asser
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `BSP` | `0 on * the` |  |  |
| `APs` | `1 on` |  |  |

**Returns:** `harmless while a single process runs, fatal as * soon as two threads syscall concurrently. */ _Static_asser`

---

<a id="ms"></a>

### `ms`

`function` | [kernel.c:191](../../kernel.c#L191)

```c
* 0 ms (TSC ticks since power-on divided down, still monotonic);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `down` | `TSC ticks since power-on divided` |  |  |
| `monotonic` | `still` |  |  |

**Returns:** `* 0`

---

<a id="bootlog_mark"></a>

### `bootlog_mark`

`function` | [kernel.c:198](../../kernel.c#L198)

```c
void bootlog_mark(const char *name)
```

========== Boot-phase log (kernel.c, `bootlog` builtin) ==========

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

> **Inherited:** Documentation from [`bootlog_mark`](#bootlog_mark) (headers/kernel.h:895).

*Called by:* [`__attribute__`](#__attribute__)

---

<a id="bootlog_report"></a>

### `bootlog_report`

`function` | [kernel.c:205](../../kernel.c#L205)

```c
void bootlog_report(void)
```

---

<a id="__attribute__"></a>

### `__attribute__`

`function` | [kernel.c:222](../../kernel.c#L222)

```c
__attribute__((section(".init.text"))) void kmain(void)
```

Exported IDTR for APs to load during SMP bring-up.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `(section(".init. "))` |  |  |

> **Inherited:** Documentation from [`__attribute__`](#__attribute__) (headers/sched.h:413).

*Calls:* [`abi_check_manifest`](headers.abi.h.md#abi_check_manifest), [`acpi_init`](headers.acpi_hw.h.md#acpi_init), [`cpu_enable_write_combining`](headers.arch.x86.cpu_setup.h.md#cpu_enable_write_combining), [`outb`](headers.arch.x86.port_io.h.md#outb), [`block_disk_sectors`](headers.block.h.md#block_disk_sectors), [`block_init`](headers.block.h.md#block_init), [`minifs_init`](headers.minifs.h.md#minifs_init), [`minifs_mount`](headers.minifs.h.md#minifs_mount), [`net_init`](headers.net.h.md#net_init), [`net_config_update`](headers.net.net_config.h.md#net_config_update), [`pcache_init`](headers.pcache.h.md#pcache_init), [`pty_init`](headers.pty.h.md#pty_init) and 12 more

---

<a id="size"></a>

### `size`

`function` | [kernel.c:284](../../kernel.c#L284)

```c
* image size (see kernel.ld);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ld` | `see kernel.` |  |  |

**Returns:** `* image`

---

<a id="tables"></a>

### `tables`

`function` | [kernel.c:306](../../kernel.c#L306)

```c
* tables (already built above) for its uncached register window and the * heap for its rings...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `above` | `already built` |  |  |

**Returns:** `*`

*Calls:* [`usbhid_init`](headers.drivers.usbhid.h.md#usbhid_init), [`usbhid_keyboard_present`](headers.drivers.usbhid.h.md#usbhid_keyboard_present), [`usbhid_mouse_present`](headers.drivers.usbhid.h.md#usbhid_mouse_present), [`xhc_enumerate_all`](headers.drivers.xhci.h.md#xhc_enumerate_all), [`xhc_info`](headers.drivers.xhci.h.md#xhc_info), [`xhc_init`](headers.drivers.xhci.h.md#xhc_init)

---

## Macros

<a id="ksym_max"></a>

### `KSYM_MAX`

`macro` | [kernel.c:113](../../kernel.c#L113)

```c
#define KSYM_MAX
```

---

<a id="bootlog_max"></a>

### `BOOTLOG_MAX`

`macro` | [kernel.c:194](../../kernel.c#L194)

```c
#define BOOTLOG_MAX
```

`bootlog` -- timestamped boot-phase marks for the observability set. ktime_ms is PIT-calibrated only after sched_init, so early marks read 0 ms (TSC ticks since power-on divided down, still monotonic); later marks are wall milliseconds.

Fixed table, no heap, no locks: marks are appended before the shell runs (single CPU), reads are shell-time.

---

## Variables

<a id="syscall_kstack"></a>

### `syscall_kstack`

`variable` `extern` | [kernel.c:121](../../kernel.c#L121)

```c
extern unsigned long syscall_kstack;
```

---

<a id="ramdisk_start"></a>

### `ramdisk_start`

`variable` `extern` | [kernel.c:185](../../kernel.c#L185)

```c
extern char ramdisk_start[];
```

---

<a id="ramdisk_end"></a>

### `ramdisk_end`

`variable` `extern` | [kernel.c:186](../../kernel.c#L186)

```c
extern char ramdisk_end[];
```

---
