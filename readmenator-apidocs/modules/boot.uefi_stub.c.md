# `boot/uefi_stub.c`

> Source: [boot/uefi_stub.c:1](../../boot/uefi_stub.c#L1) | language `c` | coverage 7.0% | [API index](../index.md)

## Contents

- **Structs:** [`efi_table_header`](#efi_table_header), [`efi_input_key`](#efi_input_key), [`efi_simple_text_output`](#efi_simple_text_output), [`efi_pixel_bitmask`](#efi_pixel_bitmask), [`efi_gop_mode_info`](#efi_gop_mode_info), [`efi_gop_mode`](#efi_gop_mode), [`efi_gop`](#efi_gop), [`efi_mem_desc`](#efi_mem_desc), [`efi_boot_services`](#efi_boot_services), [`efi_config_table`](#efi_config_table), [`efi_system_table`](#efi_system_table), [`efi_block_io`](#efi_block_io), [`efi_block_media`](#efi_block_media), [`efi_loaded_image`](#efi_loaded_image), [`efi_file`](#efi_file), [`efi_sfs`](#efi_sfs)
- **Type Aliases:** [`u64`](#u64), [`u32`](#u32), [`u16`](#u16), [`u8`](#u8), [`efi_status`](#efi_status), [`efi_physical_addr`](#efi_physical_addr), [`efi_virtual_addr`](#efi_virtual_addr), [`efi_simple_text_output`](#efi_simple_text_output), [`efi_gop`](#efi_gop), [`efi_file`](#efi_file)
- **Functions:** [`efi_main`](#efi_main)
- **Macros:** [`EFIABI`](#efiabi), [`EFI_SUCCESS`](#efi_success), [`EFI_LOADER_DATA`](#efi_loader_data), [`EFI_FILE_MODE_READ`](#efi_file_mode_read), [`EFI_BUFFER_TOO_SMALL`](#efi_buffer_too_small), [`UEFI_KERNEL_MAX`](#uefi_kernel_max), [`UBOOT_LOW_PAGES`](#uboot_low_pages), [`UBOOT_KERN_PAGES`](#uboot_kern_pages), [`UBOOT_KERN_SPAN`](#uboot_kern_span), [`UBOOT_KERN_BASE`](#uboot_kern_base), [`UBOOT_TRAMP`](#uboot_tramp), [`TRAMP_LGDT_OFF`](#tramp_lgdt_off), [`TRAMP_LEN`](#tramp_len), [`UBOOT_GDT`](#uboot_gdt), [`UBOOT_GDT_DESC`](#uboot_gdt_desc)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class u64
    <<type_alias>> u64
    class u32
    <<type_alias>> u32
    class u16
    <<type_alias>> u16
    class u8
    <<type_alias>> u8
    class efi_status
    <<type_alias>> efi_status
    class efi_physical_addr
    <<type_alias>> efi_physical_addr
    class efi_virtual_addr
    <<type_alias>> efi_virtual_addr
    class efi_table_header
    <<struct>> efi_table_header
    class efi_input_key
    <<struct>> efi_input_key
    class efi_simple_text_output
    <<type_alias>> efi_simple_text_output
    class efi_simple_text_output
    <<struct>> efi_simple_text_output
    class efi_pixel_bitmask
    <<struct>> efi_pixel_bitmask
    class efi_gop_mode_info
    <<struct>> efi_gop_mode_info
    class efi_gop_mode
    <<struct>> efi_gop_mode
    class efi_gop
    <<type_alias>> efi_gop
    class efi_gop
    <<struct>> efi_gop
    class efi_mem_desc
    <<struct>> efi_mem_desc
    class efi_boot_services
    <<struct>> efi_boot_services
    class efi_config_table
    <<struct>> efi_config_table
    class efi_system_table
    <<struct>> efi_system_table
    class efi_block_io
    <<struct>> efi_block_io
    class efi_block_media
    <<struct>> efi_block_media
    class efi_loaded_image
    <<struct>> efi_loaded_image
    class efi_file
    <<type_alias>> efi_file
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_boot_uefi_stub_c__efi_main(["efi_main"])
    n_tools_update_sources_py__GitResult_ok["update_sources.GitResult.ok"]
    n_boot_uefi_stub_c__efi_main -.-> n_tools_update_sources_py__GitResult_ok
```

## Structs

<a id="efi_table_header"></a>

### `efi_table_header`

`struct` | [boot/uefi_stub.c:47](../../boot/uefi_stub.c#L47)

```c
typedef struct
```

---

<a id="efi_input_key"></a>

### `efi_input_key`

`struct` | [boot/uefi_stub.c:55](../../boot/uefi_stub.c#L55)

```c
typedef struct
```

---

<a id="efi_simple_text_output"></a>

### `efi_simple_text_output`

`struct` | [boot/uefi_stub.c:63](../../boot/uefi_stub.c#L63)

```c
struct efi_simple_text_output
```

---

<a id="efi_pixel_bitmask"></a>

### `efi_pixel_bitmask`

`struct` | [boot/uefi_stub.c:76](../../boot/uefi_stub.c#L76)

```c
typedef struct
```

---

<a id="efi_gop_mode_info"></a>

### `efi_gop_mode_info`

`struct` | [boot/uefi_stub.c:83](../../boot/uefi_stub.c#L83)

```c
typedef struct
```

---

<a id="efi_gop_mode"></a>

### `efi_gop_mode`

`struct` | [boot/uefi_stub.c:92](../../boot/uefi_stub.c#L92)

```c
typedef struct
```

---

<a id="efi_gop"></a>

### `efi_gop`

`struct` | [boot/uefi_stub.c:102](../../boot/uefi_stub.c#L102)

```c
struct efi_gop
```

---

<a id="efi_mem_desc"></a>

### `efi_mem_desc`

`struct` | [boot/uefi_stub.c:109](../../boot/uefi_stub.c#L109)

```c
typedef struct
```

---

<a id="efi_boot_services"></a>

### `efi_boot_services`

`struct` | [boot/uefi_stub.c:117](../../boot/uefi_stub.c#L117)

```c
typedef struct
```

---

<a id="efi_config_table"></a>

### `efi_config_table`

`struct` | [boot/uefi_stub.c:175](../../boot/uefi_stub.c#L175)

```c
typedef struct
```

One EFI configuration table entry: vendor GUID plus a pointer.

The ACPI 2.0 and ACPI 1.0 GUIDs carry the RSDP.

---

<a id="efi_system_table"></a>

### `efi_system_table`

`struct` | [boot/uefi_stub.c:180](../../boot/uefi_stub.c#L180)

```c
typedef struct
```

---

<a id="efi_block_io"></a>

### `efi_block_io`

`struct` | [boot/uefi_stub.c:251](../../boot/uefi_stub.c#L251)

```c
typedef struct
```

Block I/O protocol (boot disk proof): Revision, Media pointer, Reset, ReadBlocks, WriteBlocks, FlushBlocks.

Only Media->BlockSize and a one-block read are touched.

---

<a id="efi_block_media"></a>

### `efi_block_media`

`struct` | [boot/uefi_stub.c:261](../../boot/uefi_stub.c#L261)

```c
typedef struct
```

---

<a id="efi_loaded_image"></a>

### `efi_loaded_image`

`struct` | [boot/uefi_stub.c:283](../../boot/uefi_stub.c#L283)

```c
typedef struct
```

---

<a id="efi_file"></a>

### `efi_file`

`struct` | [boot/uefi_stub.c:299](../../boot/uefi_stub.c#L299)

```c
struct efi_file
```

---

<a id="efi_sfs"></a>

### `efi_sfs`

`struct` | [boot/uefi_stub.c:313](../../boot/uefi_stub.c#L313)

```c
typedef struct
```

---

## Type Aliases

<a id="u64"></a>

### `u64`

`type_alias` | [boot/uefi_stub.c:26](../../boot/uefi_stub.c#L26)

```c
typedef unsigned long long u64;
```

Docstring: boot/uefi_stub.c -- Minimal MiniOS UEFI stub (Phase 1).

A freestanding x86-64 PE/COFF application (BOOTX64.EFI) proving the
UEFI firmware handshake MiniOS needs: entry through efi_main with
the system table, console + COM1 banner, GOP mode query (reported
when the firmware ships a video driver, unavailable on headless
OVMF), a full memory-map retrieval and a boot-disk read proving
Block I/O (LBA 0 carries the MBR signature). Hand-rolled UEFI
types (no gnu-efi): only the tables this phase touches, with the
MS x64 ABI on every firmware call and the 24-byte table header
present (both were proven necessary the hard way: SysV calls hang
and a missing header turns the first call into a jump at the
"BOOTSERV" magic itself).

Phase 2a (landed): SimpleFileSystem reads kernel.bin whole,
ExitBootServices, then a 64-bit entry prints the handoff block over
serial and halts (load + exit + jump with no kernel changes).
Slices (b) dynamic framebuffer and (c) full boot to shell stay
future work; VESA/VGA text is the fallback, INT 13h paths untouched.

Hand-rolled GUIDs are byte-checked against EDK2, never memory:
LoadedImage is 5B1B31A1 (not B1) and SFS Data2 is 0x6459 (not
0x52); each wrong byte is a silent EFI_NOT_FOUND with no hint
which nibble lied.

---

<a id="u32"></a>

### `u32`

`type_alias` | [boot/uefi_stub.c:28](../../boot/uefi_stub.c#L28)

```c
typedef unsigned int u32;
```

---

<a id="u16"></a>

### `u16`

`type_alias` | [boot/uefi_stub.c:29](../../boot/uefi_stub.c#L29)

```c
typedef unsigned short u16;
```

---

<a id="u8"></a>

### `u8`

`type_alias` | [boot/uefi_stub.c:30](../../boot/uefi_stub.c#L30)

```c
typedef unsigned char u8;
```

---

<a id="efi_status"></a>

### `efi_status`

`type_alias` | [boot/uefi_stub.c:31](../../boot/uefi_stub.c#L31)

```c
typedef u64 efi_status;
```

---

<a id="efi_physical_addr"></a>

### `efi_physical_addr`

`type_alias` | [boot/uefi_stub.c:33](../../boot/uefi_stub.c#L33)

```c
typedef u64 efi_physical_addr;
```

---

<a id="efi_virtual_addr"></a>

### `efi_virtual_addr`

`type_alias` | [boot/uefi_stub.c:34](../../boot/uefi_stub.c#L34)

```c
typedef u64 efi_virtual_addr;
```

---

<a id="efi_simple_text_output"></a>

### `efi_simple_text_output`

`type_alias` | [boot/uefi_stub.c:59](../../boot/uefi_stub.c#L59)

```c
typedef struct efi_simple_text_output efi_simple_text_output;
```

---

<a id="efi_gop"></a>

### `efi_gop`

`type_alias` | [boot/uefi_stub.c:100](../../boot/uefi_stub.c#L100)

```c
typedef struct efi_gop efi_gop;
```

---

<a id="efi_file"></a>

### `efi_file`

`type_alias` | [boot/uefi_stub.c:290](../../boot/uefi_stub.c#L290)

```c
typedef struct efi_file efi_file;
```

---

## Functions

<a id="efi_main"></a>

### `efi_main`

`function` | [boot/uefi_stub.c:460](../../boot/uefi_stub.c#L460)

```c
efi_status EFIABI efi_main(efi_handle image, efi_system_table *systab)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `image` | `efi_handle` |  |  |
| `systab` | `efi_system_table *` |  |  |

**Returns:** `efi_status EFIABI`

*Calls:* [`GitResult.ok`](tools.update_sources.py.md#gitresult-ok)

---

## Macros

<a id="efiabi"></a>

### `EFIABI`

`macro` | [boot/uefi_stub.c:43](../../boot/uefi_stub.c#L43)

```c
#define EFIABI
```

---

<a id="efi_success"></a>

### `EFI_SUCCESS`

`macro` | [boot/uefi_stub.c:45](../../boot/uefi_stub.c#L45)

```c
#define EFI_SUCCESS
```

---

<a id="efi_loader_data"></a>

### `EFI_LOADER_DATA`

`macro` | [boot/uefi_stub.c:278](../../boot/uefi_stub.c#L278)

```c
#define EFI_LOADER_DATA
```

---

<a id="efi_file_mode_read"></a>

### `EFI_FILE_MODE_READ`

`macro` | [boot/uefi_stub.c:279](../../boot/uefi_stub.c#L279)

```c
#define EFI_FILE_MODE_READ
```

---

<a id="efi_buffer_too_small"></a>

### `EFI_BUFFER_TOO_SMALL`

`macro` | [boot/uefi_stub.c:280](../../boot/uefi_stub.c#L280)

```c
#define EFI_BUFFER_TOO_SMALL
```

---

<a id="uefi_kernel_max"></a>

### `UEFI_KERNEL_MAX`

`macro` | [boot/uefi_stub.c:281](../../boot/uefi_stub.c#L281)

```c
#define UEFI_KERNEL_MAX
```

---

<a id="uboot_low_pages"></a>

### `UBOOT_LOW_PAGES`

`macro` | [boot/uefi_stub.c:327](../../boot/uefi_stub.c#L327)

```c
#define UBOOT_LOW_PAGES
```

---

<a id="uboot_kern_pages"></a>

### `UBOOT_KERN_PAGES`

`macro` | [boot/uefi_stub.c:328](../../boot/uefi_stub.c#L328)

```c
#define UBOOT_KERN_PAGES
```

---

<a id="uboot_kern_span"></a>

### `UBOOT_KERN_SPAN`

`macro` | [boot/uefi_stub.c:329](../../boot/uefi_stub.c#L329)

```c
#define UBOOT_KERN_SPAN
```

---

<a id="uboot_kern_base"></a>

### `UBOOT_KERN_BASE`

`macro` | [boot/uefi_stub.c:330](../../boot/uefi_stub.c#L330)

```c
#define UBOOT_KERN_BASE
```

---

<a id="uboot_tramp"></a>

### `UBOOT_TRAMP`

`macro` | [boot/uefi_stub.c:331](../../boot/uefi_stub.c#L331)

```c
#define UBOOT_TRAMP
```

---

<a id="tramp_lgdt_off"></a>

### `TRAMP_LGDT_OFF`

`macro` | [boot/uefi_stub.c:332](../../boot/uefi_stub.c#L332)

```c
#define TRAMP_LGDT_OFF
```

---

<a id="tramp_len"></a>

### `TRAMP_LEN`

`macro` | [boot/uefi_stub.c:333](../../boot/uefi_stub.c#L333)

```c
#define TRAMP_LEN
```

---

<a id="uboot_gdt"></a>

### `UBOOT_GDT`

`macro` | [boot/uefi_stub.c:334](../../boot/uefi_stub.c#L334)

```c
#define UBOOT_GDT
```

---

<a id="uboot_gdt_desc"></a>

### `UBOOT_GDT_DESC`

`macro` | [boot/uefi_stub.c:335](../../boot/uefi_stub.c#L335)

```c
#define UBOOT_GDT_DESC
```

---
