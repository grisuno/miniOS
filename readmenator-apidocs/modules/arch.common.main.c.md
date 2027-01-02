# `arch/common/main.c`

> Source: [arch/common/main.c:1](../../arch/common/main.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

Docstring: Boot sequence of a device-tree machine: the counterpart of kmain

## Contents

- **Functions:** [`port_main`](#port_main)
- **Macros:** [`DISPLAY_W`](#display_w)
- **Variables:** [`port_ramdisk`](#port_ramdisk)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_arch_common_main_c__port_main(["port_main"])
    n_arch_common_port_h__port_display_init["port.port_display_init"]
    n_arch_common_port_h__port_input_init["port.port_input_init"]
    n_arch_common_port_h__port_memory_init["port.port_memory_init"]
    n_arch_common_port_h__port_ram_bytes["port.port_ram_bytes"]
    n_arch_common_port_h__port_tick_start["port.port_tick_start"]
    n_arch_common_port_h__port_uart_init["port.port_uart_init"]
    n_arch_common_user_h__port_tasks_init["user.port_tasks_init"]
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
    n_arch_common_main_c__port_main -.-> n_arch_common_port_h__port_display_init
    n_arch_common_main_c__port_main -.-> n_arch_common_port_h__port_input_init
    n_arch_common_main_c__port_main -.-> n_arch_common_port_h__port_memory_init
    n_arch_common_main_c__port_main -.-> n_arch_common_port_h__port_ram_bytes
    n_arch_common_main_c__port_main -.-> n_arch_common_port_h__port_tick_start
    n_arch_common_main_c__port_main -.-> n_arch_common_port_h__port_uart_init
    n_arch_common_main_c__port_main -.-> n_arch_common_user_h__port_tasks_init
    n_arch_common_main_c__port_main -.-> n_drivers_fdt_c__fdt_check
    n_arch_common_main_c__port_main -.-> n_headers_block_h__block_disk_sectors
    n_arch_common_main_c__port_main -.-> n_headers_block_h__block_init
    n_arch_common_main_c__port_main -.-> n_headers_minifs_h__minifs_init
    n_arch_common_main_c__port_main -.-> n_headers_minifs_h__minifs_mount
    n_arch_common_main_c__port_main -.-> n_headers_net_h__net_init
    n_arch_common_main_c__port_main -.-> n_headers_net_net_config_h__net_config_update
    n_arch_common_main_c__port_main -.-> n_headers_pcache_h__pcache_init
    n_arch_common_main_c__port_main -.-> n_headers_settings_h__settings_init
    n_arch_common_main_c__port_main -.-> n_headers_tty_h__tty_init
    n_arch_common_main_c__port_main -.-> n_headers_vga_fb_h__vga_fb_init
    n_arch_common_main_c__port_main -.-> n_headers_vga_fb_h__vga_fb_term_ring_init
    n_arch_common_main_c__port_main -.-> n_tools_minios_hyper_py__Guest_stop
```

## Functions

<a id="port_main"></a>

### `port_main`

`function` | [arch/common/main.c:39](../../arch/common/main.c#L39)

```c
void port_main(const void *fdt)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fdt` | `void *` |  |  |

*Calls:* [`port_display_init`](arch.common.port.h.md#port_display_init), [`port_input_init`](arch.common.port.h.md#port_input_init), [`port_memory_init`](arch.common.port.h.md#port_memory_init), [`port_ram_bytes`](arch.common.port.h.md#port_ram_bytes), [`port_tick_start`](arch.common.port.h.md#port_tick_start), [`port_uart_init`](arch.common.port.h.md#port_uart_init), [`port_tasks_init`](arch.common.user.h.md#port_tasks_init), [`fdt_check`](drivers.fdt.c.md#fdt_check), [`block_disk_sectors`](headers.block.h.md#block_disk_sectors), [`block_init`](headers.block.h.md#block_init), [`minifs_init`](headers.minifs.h.md#minifs_init), [`minifs_mount`](headers.minifs.h.md#minifs_mount) and 8 more

---

## Macros

<a id="display_w"></a>

### `DISPLAY_W`

`macro` | [arch/common/main.c:21](../../arch/common/main.c#L21)

```c
#define DISPLAY_W
```

---

## Variables

<a id="port_ramdisk"></a>

### `port_ramdisk`

`variable` `extern` | [arch/common/main.c:25](../../arch/common/main.c#L25)

```c
extern char port_ramdisk[];
```

Docstring: Packed data files, embedded by ramdisk.S.

---
