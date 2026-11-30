# `headers/acpi.h`

> Source: [headers/acpi.h:1](../../headers/acpi.h#L1) | language `h` | coverage 26.5% | [API index](../index.md)

Docstring: ACPI platform discovery contract.

## Contents

- **Structs:** [`acpi_cpu_t`](#acpi_cpu_t), [`acpi_ioapic_t`](#acpi_ioapic_t), [`acpi_iso_t`](#acpi_iso_t), [`acpi_info_t`](#acpi_info_t)
- **Functions:** [`acpi_checksum`](#acpi_checksum), [`acpi_rsdp_valid`](#acpi_rsdp_valid), [`acpi_rsdp_scan`](#acpi_rsdp_scan), [`stream`](#stream), [`acpi_pm1_sleep_value`](#acpi_pm1_sleep_value), [`otherwise`](#otherwise)
- **Macros:** [`ACPI_SIG_LEN`](#acpi_sig_len), [`ACPI_OEM_ID_LEN`](#acpi_oem_id_len), [`ACPI_HEADER_LEN`](#acpi_header_len), [`ACPI_RSDP_V1_LEN`](#acpi_rsdp_v1_len), [`ACPI_RSDP_V2_LEN`](#acpi_rsdp_v2_len), [`ACPI_RSDP_ALIGN`](#acpi_rsdp_align), [`ACPI_TABLE_MAX`](#acpi_table_max), [`ACPI_MAX_TABLES`](#acpi_max_tables), [`ACPI_MAX_CPUS`](#acpi_max_cpus), [`ACPI_MAX_IOAPICS`](#acpi_max_ioapics), [`ACPI_MAX_ISOS`](#acpi_max_isos), [`ACPI_MADT_FLAG_PCAT_COMPAT`](#acpi_madt_flag_pcat_compat), [`ACPI_LAPIC_FLAG_ENABLED`](#acpi_lapic_flag_enabled), [`ACPI_LAPIC_FLAG_ONLINE_CAP`](#acpi_lapic_flag_online_cap), [`ACPI_GAS_SPACE_MEMORY`](#acpi_gas_space_memory), [`ACPI_GAS_SPACE_IO`](#acpi_gas_space_io), [`ACPI_FADT_RESET_REG_SUP`](#acpi_fadt_reset_reg_sup), [`ACPI_FADT_HW_REDUCED`](#acpi_fadt_hw_reduced), [`ACPI_BOOT_ARCH_8042`](#acpi_boot_arch_8042), [`ACPI_PM1_SLP_TYP_SHIFT`](#acpi_pm1_slp_typ_shift), [`ACPI_PM1_SLP_TYP_MASK`](#acpi_pm1_slp_typ_mask), [`ACPI_PM1_SLP_EN`](#acpi_pm1_slp_en), [`ACPI_PM1_SCI_EN`](#acpi_pm1_sci_en)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class acpi_cpu_t
    <<struct>> acpi_cpu_t
    class acpi_ioapic_t
    <<struct>> acpi_ioapic_t
    class acpi_iso_t
    <<struct>> acpi_iso_t
    class acpi_info_t
    <<struct>> acpi_info_t
```

## Structs

<a id="acpi_cpu_t"></a>

### `acpi_cpu_t`

`struct` | [headers/acpi.h:66](../../headers/acpi.h#L66)

```c
typedef struct
```

Docstring: One processor from the MADT (type 0 local APIC or type 9 local x2APIC).

Only enabled processors are recorded; online-capable but disabled ones are counted in acpi_info_t.cpu_offline.

---

<a id="acpi_ioapic_t"></a>

### `acpi_ioapic_t`

`struct` | [headers/acpi.h:72](../../headers/acpi.h#L72)

```c
typedef struct
```

Docstring: One I/O APIC (MADT type 1).

---

<a id="acpi_iso_t"></a>

### `acpi_iso_t`

`struct` | [headers/acpi.h:81](../../headers/acpi.h#L81)

```c
typedef struct
```

Docstring: One ISA interrupt source override (MADT type 2): ISA IRQ [`source`](headers.randmix.h.md#source) is wired to global system interrupt `gsi` with MPS `flags` (polarity bits 1:0, trigger bits 3:2).

---

<a id="acpi_info_t"></a>

### `acpi_info_t`

`struct` | [headers/acpi.h:90](../../headers/acpi.h#L90)

```c
typedef struct
```

Docstring: Everything the kernel keeps from the ACPI tables.

Plain data, copied out of firmware memory during the parse, so nothing here points into a region the kernel may reuse later.

---

## Functions

<a id="acpi_checksum"></a>

### `acpi_checksum`

`function` | [headers/acpi.h:135](../../headers/acpi.h#L135)

```c
uint8_t acpi_checksum(const void *p, uint32_t len);
```

Docstring: Sum of `len` bytes modulo 256; a valid ACPI structure sums to zero.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |
| `len` | `uint32_t` |  |  |

**Returns:** `uint8_t`

---

<a id="acpi_rsdp_valid"></a>

### `acpi_rsdp_valid`

`function` | [headers/acpi.h:140](../../headers/acpi.h#L140)

```c
int acpi_rsdp_valid(const void *p, uint32_t avail);
```

Docstring: Validate an RSDP at `p` (`avail` readable bytes): signature, the v1 checksum, and for revision >= 2 the declared length and the extended checksum.

Returns 1 when valid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |
| `avail` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="acpi_rsdp_scan"></a>

### `acpi_rsdp_scan`

`function` | [headers/acpi.h:144](../../headers/acpi.h#L144)

```c
long acpi_rsdp_scan(const void *buf, uint32_t len);
```

Docstring: Scan `buf` on ACPI_RSDP_ALIGN boundaries for a valid RSDP.

Returns the byte offset, or -1 when none is found.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `void *` |  |  |
| `len` | `uint32_t` |  |  |

**Returns:** `long`

---

<a id="stream"></a>

### `stream`

`function` | [headers/acpi.h:147](../../headers/acpi.h#L147)

```c
* byte stream (the DSDT body). Accepts the NameOp form with or without the * root prefix, PkgLength encodings of one to four bytes, and Zero, One, * BytePrefix, WordPrefix and DWordPrefix elements. Re
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `the DSDT` |  |  |

**Returns:** `* byte`

---

<a id="acpi_pm1_sleep_value"></a>

### `acpi_pm1_sleep_value`

`function` | [headers/acpi.h:156](../../headers/acpi.h#L156)

```c
uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ);
```

Docstring: PM1 control value that requests sleep type `typ`: `cur` with SLP_TYP replaced and SLP_EN clear.

The caller writes it, then writes it again with ACPI_PM1_SLP_EN set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cur` | `uint16_t` |  |  |
| `typ` | `uint8_t` |  |  |

**Returns:** `uint16_t`

---

<a id="otherwise"></a>

### `otherwise`

`function` | [headers/acpi.h:160](../../headers/acpi.h#L160)

```c
* 0 otherwise (out->valid stays 0). Individual bad tables are rejected and * counted without failing the parse. */ int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx, acpi_info_t *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `stays` | `out->valid 0` |  |  |

**Returns:** `* 0`

---

## Macros

<a id="acpi_sig_len"></a>

### `ACPI_SIG_LEN`

`macro` | [headers/acpi.h:31](../../headers/acpi.h#L31)

```c
#define ACPI_SIG_LEN
```

---

<a id="acpi_oem_id_len"></a>

### `ACPI_OEM_ID_LEN`

`macro` | [headers/acpi.h:32](../../headers/acpi.h#L32)

```c
#define ACPI_OEM_ID_LEN
```

---

<a id="acpi_header_len"></a>

### `ACPI_HEADER_LEN`

`macro` | [headers/acpi.h:33](../../headers/acpi.h#L33)

```c
#define ACPI_HEADER_LEN
```

---

<a id="acpi_rsdp_v1_len"></a>

### `ACPI_RSDP_V1_LEN`

`macro` | [headers/acpi.h:34](../../headers/acpi.h#L34)

```c
#define ACPI_RSDP_V1_LEN
```

---

<a id="acpi_rsdp_v2_len"></a>

### `ACPI_RSDP_V2_LEN`

`macro` | [headers/acpi.h:35](../../headers/acpi.h#L35)

```c
#define ACPI_RSDP_V2_LEN
```

---

<a id="acpi_rsdp_align"></a>

### `ACPI_RSDP_ALIGN`

`macro` | [headers/acpi.h:36](../../headers/acpi.h#L36)

```c
#define ACPI_RSDP_ALIGN
```

---

<a id="acpi_table_max"></a>

### `ACPI_TABLE_MAX`

`macro` | [headers/acpi.h:37](../../headers/acpi.h#L37)

```c
#define ACPI_TABLE_MAX
```

---

<a id="acpi_max_tables"></a>

### `ACPI_MAX_TABLES`

`macro` | [headers/acpi.h:38](../../headers/acpi.h#L38)

```c
#define ACPI_MAX_TABLES
```

---

<a id="acpi_max_cpus"></a>

### `ACPI_MAX_CPUS`

`macro` | [headers/acpi.h:39](../../headers/acpi.h#L39)

```c
#define ACPI_MAX_CPUS
```

---

<a id="acpi_max_ioapics"></a>

### `ACPI_MAX_IOAPICS`

`macro` | [headers/acpi.h:40](../../headers/acpi.h#L40)

```c
#define ACPI_MAX_IOAPICS
```

---

<a id="acpi_max_isos"></a>

### `ACPI_MAX_ISOS`

`macro` | [headers/acpi.h:41](../../headers/acpi.h#L41)

```c
#define ACPI_MAX_ISOS
```

---

<a id="acpi_madt_flag_pcat_compat"></a>

### `ACPI_MADT_FLAG_PCAT_COMPAT`

`macro` | [headers/acpi.h:43](../../headers/acpi.h#L43)

```c
#define ACPI_MADT_FLAG_PCAT_COMPAT
```

---

<a id="acpi_lapic_flag_enabled"></a>

### `ACPI_LAPIC_FLAG_ENABLED`

`macro` | [headers/acpi.h:44](../../headers/acpi.h#L44)

```c
#define ACPI_LAPIC_FLAG_ENABLED
```

---

<a id="acpi_lapic_flag_online_cap"></a>

### `ACPI_LAPIC_FLAG_ONLINE_CAP`

`macro` | [headers/acpi.h:45](../../headers/acpi.h#L45)

```c
#define ACPI_LAPIC_FLAG_ONLINE_CAP
```

---

<a id="acpi_gas_space_memory"></a>

### `ACPI_GAS_SPACE_MEMORY`

`macro` | [headers/acpi.h:47](../../headers/acpi.h#L47)

```c
#define ACPI_GAS_SPACE_MEMORY
```

---

<a id="acpi_gas_space_io"></a>

### `ACPI_GAS_SPACE_IO`

`macro` | [headers/acpi.h:48](../../headers/acpi.h#L48)

```c
#define ACPI_GAS_SPACE_IO
```

---

<a id="acpi_fadt_reset_reg_sup"></a>

### `ACPI_FADT_RESET_REG_SUP`

`macro` | [headers/acpi.h:49](../../headers/acpi.h#L49)

```c
#define ACPI_FADT_RESET_REG_SUP
```

---

<a id="acpi_fadt_hw_reduced"></a>

### `ACPI_FADT_HW_REDUCED`

`macro` | [headers/acpi.h:50](../../headers/acpi.h#L50)

```c
#define ACPI_FADT_HW_REDUCED
```

---

<a id="acpi_boot_arch_8042"></a>

### `ACPI_BOOT_ARCH_8042`

`macro` | [headers/acpi.h:51](../../headers/acpi.h#L51)

```c
#define ACPI_BOOT_ARCH_8042
```

---

<a id="acpi_pm1_slp_typ_shift"></a>

### `ACPI_PM1_SLP_TYP_SHIFT`

`macro` | [headers/acpi.h:53](../../headers/acpi.h#L53)

```c
#define ACPI_PM1_SLP_TYP_SHIFT
```

---

<a id="acpi_pm1_slp_typ_mask"></a>

### `ACPI_PM1_SLP_TYP_MASK`

`macro` | [headers/acpi.h:54](../../headers/acpi.h#L54)

```c
#define ACPI_PM1_SLP_TYP_MASK
```

---

<a id="acpi_pm1_slp_en"></a>

### `ACPI_PM1_SLP_EN`

`macro` | [headers/acpi.h:55](../../headers/acpi.h#L55)

```c
#define ACPI_PM1_SLP_EN
```

---

<a id="acpi_pm1_sci_en"></a>

### `ACPI_PM1_SCI_EN`

`macro` | [headers/acpi.h:56](../../headers/acpi.h#L56)

```c
#define ACPI_PM1_SCI_EN
```

---
