# `arch/arm64/main.c`

> Source: [arch/arm64/main.c:1](../../arch/arm64/main.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

Docstring: AArch64 boot sequence: the counterpart of kmain in kernel.c.

## Contents

- **Functions:** [`arm64_main`](#arm64_main)
- **Macros:** [`DISPLAY_W`](#display_w)
- **Variables:** [`arm64_ramdisk`](#arm64_ramdisk)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_arm64_main_c__arm64_main(["arm64_main"])
    n_arch_arm64_arm64_h__arm64_display_init["arm64.arm64_display_init"]
    n_arch_arm64_arm64_h__arm64_input_init["arm64.arm64_input_init"]
    n_arch_arm64_arm64_h__arm64_memory_init["arm64.arm64_memory_init"]
    n_arch_arm64_arm64_h__arm64_ram_bytes["arm64.arm64_ram_bytes"]
    n_arch_arm64_arm64_h__arm64_tick_start["arm64.arm64_tick_start"]
    n_arch_arm64_arm64_h__arm64_uart_init["arm64.arm64_uart_init"]
    n_arch_arm64_user_h__arm64_tasks_init["user.arm64_tasks_init"]
    n_drivers_fdt_c__fdt_check["fdt.fdt_check"]
    n_headers_block_h__block_disk_sectors["block.block_disk_sectors"]
    n_headers_block_h__block_init["block.block_init"]
    n_headers_minifs_h__minifs_init["minifs.minifs_init"]
    n_headers_minifs_h__minifs_mount["minifs.minifs_mount"]
    n_headers_net_h__net_init["net.net_init"]
    n_headers_net_net_config_h__net_config_update["net_config.net_config_update"]
    n_headers_pcache_h__pcache_init["pcache.pcache_init"]
    n_headers_settings_h__settings_init["settings.settings_init"]
    n_headers_tty_h__tty_init["tty.tty_init"]
    n_headers_vga_fb_h__vga_fb_init["vga_fb.vga_fb_init"]
    n_headers_vga_fb_h__vga_fb_term_ring_init["vga_fb.vga_fb_term_ring_init"]
    n_tools_minios_hyper_py__Guest_stop["minios_hyper.Guest.stop"]
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_arm64_h__arm64_display_init
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_arm64_h__arm64_input_init
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_arm64_h__arm64_memory_init
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_arm64_h__arm64_ram_bytes
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_arm64_h__arm64_tick_start
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_arm64_h__arm64_uart_init
    n_arch_arm64_main_c__arm64_main -.-> n_arch_arm64_user_h__arm64_tasks_init
    n_arch_arm64_main_c__arm64_main -.-> n_drivers_fdt_c__fdt_check
    n_arch_arm64_main_c__arm64_main -.-> n_headers_block_h__block_disk_sectors
    n_arch_arm64_main_c__arm64_main -.-> n_headers_block_h__block_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_minifs_h__minifs_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_minifs_h__minifs_mount
    n_arch_arm64_main_c__arm64_main -.-> n_headers_net_h__net_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_net_net_config_h__net_config_update
    n_arch_arm64_main_c__arm64_main -.-> n_headers_pcache_h__pcache_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_settings_h__settings_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_tty_h__tty_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_vga_fb_h__vga_fb_init
    n_arch_arm64_main_c__arm64_main -.-> n_headers_vga_fb_h__vga_fb_term_ring_init
    n_arch_arm64_main_c__arm64_main -.-> n_tools_minios_hyper_py__Guest_stop
```

## Functions

<a id="arm64_main"></a>

### `arm64_main`

`function` | [arch/arm64/main.c:39](../../arch/arm64/main.c#L39)

```c
void arm64_main(const void *fdt, unsigned long entry_level)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `void *` |  |  |
| `entry_level` | `unsigned long` |  |  |

*Calls:* [`arm64_display_init`](arch.arm64.arm64.h.md#arm64_display_init), [`arm64_input_init`](arch.arm64.arm64.h.md#arm64_input_init), [`arm64_memory_init`](arch.arm64.arm64.h.md#arm64_memory_init), [`arm64_ram_bytes`](arch.arm64.arm64.h.md#arm64_ram_bytes), [`arm64_tick_start`](arch.arm64.arm64.h.md#arm64_tick_start), [`arm64_uart_init`](arch.arm64.arm64.h.md#arm64_uart_init), [`arm64_tasks_init`](arch.arm64.user.h.md#arm64_tasks_init), [`fdt_check`](drivers.fdt.c.md#fdt_check), [`block_disk_sectors`](headers.block.h.md#block_disk_sectors), [`block_init`](headers.block.h.md#block_init), [`minifs_init`](headers.minifs.h.md#minifs_init), [`minifs_mount`](headers.minifs.h.md#minifs_mount) and 8 more

---

## Macros

<a id="display_w"></a>

### `DISPLAY_W`

`macro` | [arch/arm64/main.c:21](../../arch/arm64/main.c#L21)

```c
#define DISPLAY_W
```

---

## Variables

<a id="arm64_ramdisk"></a>

### `arm64_ramdisk`

`variable` `extern` | [arch/arm64/main.c:25](../../arch/arm64/main.c#L25)

```c
extern char arm64_ramdisk[];
```

Docstring: Packed data files, embedded by ramdisk.S.

---
