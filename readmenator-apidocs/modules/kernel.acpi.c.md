# `kernel/acpi.c`

> Source: [kernel/acpi.c:1](../../kernel/acpi.c#L1) | language `c` | coverage 8.5% | [API index](../index.md)

Docstring: Pure ACPI table parser (contract in headers/acpi.h).

## Contents

- **Functions:** [`acpi_checksum`](#acpi_checksum), [`acpi_rsdp_valid`](#acpi_rsdp_valid), [`acpi_rsdp_scan`](#acpi_rsdp_scan), [`acpi_s5_from_aml`](#acpi_s5_from_aml), [`acpi_pm1_sleep_value`](#acpi_pm1_sleep_value), [`acpi_parse`](#acpi_parse)
- **Macros:** [`ACPI_RSDP_SIG`](#acpi_rsdp_sig), [`ACPI_RSDP_SIG_LEN`](#acpi_rsdp_sig_len), [`ACPI_RSDP_REV_OFF`](#acpi_rsdp_rev_off), [`ACPI_RSDP_OEM_OFF`](#acpi_rsdp_oem_off), [`ACPI_RSDP_RSDT_OFF`](#acpi_rsdp_rsdt_off), [`ACPI_RSDP_LEN_OFF`](#acpi_rsdp_len_off), [`ACPI_RSDP_XSDT_OFF`](#acpi_rsdp_xsdt_off), [`ACPI_RSDP_REV2`](#acpi_rsdp_rev2), [`ACPI_HDR_LEN_OFF`](#acpi_hdr_len_off), [`ACPI_RSDT_ENTRY_LEN`](#acpi_rsdt_entry_len), [`ACPI_XSDT_ENTRY_LEN`](#acpi_xsdt_entry_len), [`ACPI_MADT_LAPIC_OFF`](#acpi_madt_lapic_off), [`ACPI_MADT_FLAGS_OFF`](#acpi_madt_flags_off), [`ACPI_MADT_ENTRIES_OFF`](#acpi_madt_entries_off), [`ACPI_MADT_ENTRY_HDR`](#acpi_madt_entry_hdr), [`ACPI_MADT_LAPIC`](#acpi_madt_lapic), [`ACPI_MADT_IOAPIC`](#acpi_madt_ioapic), [`ACPI_MADT_ISO`](#acpi_madt_iso), [`ACPI_MADT_LAPIC_OVR`](#acpi_madt_lapic_ovr), [`ACPI_MADT_X2APIC`](#acpi_madt_x2apic), [`ACPI_MADT_LAPIC_LEN`](#acpi_madt_lapic_len), [`ACPI_MADT_IOAPIC_LEN`](#acpi_madt_ioapic_len), [`ACPI_MADT_ISO_LEN`](#acpi_madt_iso_len), [`ACPI_MADT_LAPIC_OVR_LEN`](#acpi_madt_lapic_ovr_len), [`ACPI_MADT_X2APIC_LEN`](#acpi_madt_x2apic_len), [`ACPI_FADT_DSDT_OFF`](#acpi_fadt_dsdt_off), [`ACPI_FADT_SMI_CMD_OFF`](#acpi_fadt_smi_cmd_off), [`ACPI_FADT_ENABLE_OFF`](#acpi_fadt_enable_off), [`ACPI_FADT_PM1A_EVT_OFF`](#acpi_fadt_pm1a_evt_off), [`ACPI_FADT_PM1A_CNT_OFF`](#acpi_fadt_pm1a_cnt_off), [`ACPI_FADT_PM1B_CNT_OFF`](#acpi_fadt_pm1b_cnt_off), [`ACPI_FADT_PM1_EVT_LEN_OFF`](#acpi_fadt_pm1_evt_len_off), [`ACPI_FADT_BOOT_ARCH_OFF`](#acpi_fadt_boot_arch_off), [`ACPI_FADT_FLAGS_OFF`](#acpi_fadt_flags_off), [`ACPI_FADT_RESET_REG_OFF`](#acpi_fadt_reset_reg_off), [`ACPI_FADT_RESET_VAL_OFF`](#acpi_fadt_reset_val_off), [`ACPI_FADT_X_DSDT_OFF`](#acpi_fadt_x_dsdt_off), [`ACPI_FADT_X_PM1A_CNT_OFF`](#acpi_fadt_x_pm1a_cnt_off), [`ACPI_FADT_X_PM1B_CNT_OFF`](#acpi_fadt_x_pm1b_cnt_off), [`ACPI_GAS_LEN`](#acpi_gas_len), [`ACPI_GAS_ADDR_OFF`](#acpi_gas_addr_off), [`AML_NAME_OP`](#aml_name_op), [`AML_ROOT_PREFIX`](#aml_root_prefix), [`AML_PACKAGE_OP`](#aml_package_op), [`AML_ZERO_OP`](#aml_zero_op), [`AML_ONE_OP`](#aml_one_op), [`AML_BYTE_PREFIX`](#aml_byte_prefix), [`AML_WORD_PREFIX`](#aml_word_prefix), [`AML_DWORD_PREFIX`](#aml_dword_prefix), [`AML_PKGLEN_BYTES_SHIFT`](#aml_pkglen_bytes_shift), [`AML_PKGLEN_BYTES_MASK`](#aml_pkglen_bytes_mask), [`AML_S5_NAME`](#aml_s5_name)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_kernel_acpi_c__acpi_rsdp_valid(["acpi_rsdp_valid"])
    n_kernel_acpi_c__acpi_checksum(["acpi_checksum"])
    n_kernel_acpi_c__acpi_rsdp_scan(["acpi_rsdp_scan"])
    n_kernel_acpi_c__acpi_parse(["acpi_parse"])
    n_kernel_acpi_c__acpi_s5_from_aml(["acpi_s5_from_aml"])
    n_kernel_syscalls_desktop_c__view["syscalls_desktop.view"]
    n_kernel_acpi_c__acpi_rsdp_valid --> n_kernel_acpi_c__acpi_checksum
    n_kernel_acpi_c__acpi_rsdp_scan --> n_kernel_acpi_c__acpi_rsdp_valid
    n_kernel_acpi_c__acpi_parse --> n_kernel_acpi_c__acpi_rsdp_valid
    n_kernel_acpi_c__acpi_parse --> n_kernel_acpi_c__acpi_s5_from_aml
    n_kernel_acpi_c__acpi_parse -.-> n_kernel_syscalls_desktop_c__view
```

## Functions

<a id="acpi_checksum"></a>

### `acpi_checksum`

`function` | [kernel/acpi.c:90](../../kernel/acpi.c#L90)

```c
uint8_t acpi_checksum(const void *p, uint32_t len)
```

Docstring: Sum of `len` bytes modulo 256; a valid ACPI structure sums to zero.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |
| `len` | `uint32_t` |  |  |

**Returns:** `uint8_t`

> **Inherited:** Documentation from [`acpi_checksum`](#acpi_checksum) (headers/acpi.h:135).

*Called by:* [`acpi_rsdp_valid`](#acpi_rsdp_valid)

---

<a id="acpi_rsdp_valid"></a>

### `acpi_rsdp_valid`

`function` | [kernel/acpi.c:98](../../kernel/acpi.c#L98)

```c
int acpi_rsdp_valid(const void *p, uint32_t avail)
```

Docstring: Validate an RSDP at `p` (`avail` readable bytes): signature, the v1 checksum, and for revision >= 2 the declared length and the extended checksum.

Returns 1 when valid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |
| `avail` | `uint32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`acpi_rsdp_valid`](#acpi_rsdp_valid) (headers/acpi.h:140).

*Calls:* [`acpi_checksum`](#acpi_checksum)

*Called by:* [`acpi_parse`](#acpi_parse), [`acpi_rsdp_scan`](#acpi_rsdp_scan)

---

<a id="acpi_rsdp_scan"></a>

### `acpi_rsdp_scan`

`function` | [kernel/acpi.c:111](../../kernel/acpi.c#L111)

```c
long acpi_rsdp_scan(const void *buf, uint32_t len)
```

Docstring: Scan `buf` on ACPI_RSDP_ALIGN boundaries for a valid RSDP.

Returns the byte offset, or -1 when none is found.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `void *` |  |  |
| `len` | `uint32_t` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`acpi_rsdp_scan`](#acpi_rsdp_scan) (headers/acpi.h:144).

*Calls:* [`acpi_rsdp_valid`](#acpi_rsdp_valid)

---

<a id="acpi_s5_from_aml"></a>

### `acpi_s5_from_aml`

`function` | [kernel/acpi.c:150](../../kernel/acpi.c#L150)

```c
int acpi_s5_from_aml(const uint8_t *aml, uint32_t len, uint8_t *typa, uint8_t *typb)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `aml` | `uint8_t *` |  |  |
| `len` | `uint32_t` |  |  |
| `typa` | `uint8_t *` |  |  |
| `typb` | `uint8_t *` |  |  |

**Returns:** `int`

*Called by:* [`acpi_parse`](#acpi_parse)

---

<a id="acpi_pm1_sleep_value"></a>

### `acpi_pm1_sleep_value`

`function` | [kernel/acpi.c:183](../../kernel/acpi.c#L183)

```c
uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ)
```

Docstring: PM1 control value that requests sleep type `typ`: `cur` with SLP_TYP replaced and SLP_EN clear.

The caller writes it, then writes it again with ACPI_PM1_SLP_EN set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cur` | `uint16_t` |  |  |
| `typ` | `uint8_t` |  |  |

**Returns:** `uint16_t`

> **Inherited:** Documentation from [`acpi_pm1_sleep_value`](#acpi_pm1_sleep_value) (headers/acpi.h:156).

---

<a id="acpi_parse"></a>

### `acpi_parse`

`function` | [kernel/acpi.c:329](../../kernel/acpi.c#L329)

```c
int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx, acpi_info_t *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rsdp_phys` | `uint64_t` |  |  |
| `view` | `acpi_view_fn` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `acpi_info_t *` |  |  |

**Returns:** `int`

*Calls:* [`acpi_rsdp_valid`](#acpi_rsdp_valid), [`acpi_s5_from_aml`](#acpi_s5_from_aml), [`view`](kernel.syscalls_desktop.c.md#view)

---

## Macros

<a id="acpi_rsdp_sig"></a>

### `ACPI_RSDP_SIG`

`macro` | [kernel/acpi.c:11](../../kernel/acpi.c#L11)

```c
#define ACPI_RSDP_SIG
```

---

<a id="acpi_rsdp_sig_len"></a>

### `ACPI_RSDP_SIG_LEN`

`macro` | [kernel/acpi.c:12](../../kernel/acpi.c#L12)

```c
#define ACPI_RSDP_SIG_LEN
```

---

<a id="acpi_rsdp_rev_off"></a>

### `ACPI_RSDP_REV_OFF`

`macro` | [kernel/acpi.c:13](../../kernel/acpi.c#L13)

```c
#define ACPI_RSDP_REV_OFF
```

---

<a id="acpi_rsdp_oem_off"></a>

### `ACPI_RSDP_OEM_OFF`

`macro` | [kernel/acpi.c:14](../../kernel/acpi.c#L14)

```c
#define ACPI_RSDP_OEM_OFF
```

---

<a id="acpi_rsdp_rsdt_off"></a>

### `ACPI_RSDP_RSDT_OFF`

`macro` | [kernel/acpi.c:15](../../kernel/acpi.c#L15)

```c
#define ACPI_RSDP_RSDT_OFF
```

---

<a id="acpi_rsdp_len_off"></a>

### `ACPI_RSDP_LEN_OFF`

`macro` | [kernel/acpi.c:16](../../kernel/acpi.c#L16)

```c
#define ACPI_RSDP_LEN_OFF
```

---

<a id="acpi_rsdp_xsdt_off"></a>

### `ACPI_RSDP_XSDT_OFF`

`macro` | [kernel/acpi.c:17](../../kernel/acpi.c#L17)

```c
#define ACPI_RSDP_XSDT_OFF
```

---

<a id="acpi_rsdp_rev2"></a>

### `ACPI_RSDP_REV2`

`macro` | [kernel/acpi.c:18](../../kernel/acpi.c#L18)

```c
#define ACPI_RSDP_REV2
```

---

<a id="acpi_hdr_len_off"></a>

### `ACPI_HDR_LEN_OFF`

`macro` | [kernel/acpi.c:20](../../kernel/acpi.c#L20)

```c
#define ACPI_HDR_LEN_OFF
```

---

<a id="acpi_rsdt_entry_len"></a>

### `ACPI_RSDT_ENTRY_LEN`

`macro` | [kernel/acpi.c:21](../../kernel/acpi.c#L21)

```c
#define ACPI_RSDT_ENTRY_LEN
```

---

<a id="acpi_xsdt_entry_len"></a>

### `ACPI_XSDT_ENTRY_LEN`

`macro` | [kernel/acpi.c:22](../../kernel/acpi.c#L22)

```c
#define ACPI_XSDT_ENTRY_LEN
```

---

<a id="acpi_madt_lapic_off"></a>

### `ACPI_MADT_LAPIC_OFF`

`macro` | [kernel/acpi.c:24](../../kernel/acpi.c#L24)

```c
#define ACPI_MADT_LAPIC_OFF
```

---

<a id="acpi_madt_flags_off"></a>

### `ACPI_MADT_FLAGS_OFF`

`macro` | [kernel/acpi.c:25](../../kernel/acpi.c#L25)

```c
#define ACPI_MADT_FLAGS_OFF
```

---

<a id="acpi_madt_entries_off"></a>

### `ACPI_MADT_ENTRIES_OFF`

`macro` | [kernel/acpi.c:26](../../kernel/acpi.c#L26)

```c
#define ACPI_MADT_ENTRIES_OFF
```

---

<a id="acpi_madt_entry_hdr"></a>

### `ACPI_MADT_ENTRY_HDR`

`macro` | [kernel/acpi.c:27](../../kernel/acpi.c#L27)

```c
#define ACPI_MADT_ENTRY_HDR
```

---

<a id="acpi_madt_lapic"></a>

### `ACPI_MADT_LAPIC`

`macro` | [kernel/acpi.c:28](../../kernel/acpi.c#L28)

```c
#define ACPI_MADT_LAPIC
```

---

<a id="acpi_madt_ioapic"></a>

### `ACPI_MADT_IOAPIC`

`macro` | [kernel/acpi.c:29](../../kernel/acpi.c#L29)

```c
#define ACPI_MADT_IOAPIC
```

---

<a id="acpi_madt_iso"></a>

### `ACPI_MADT_ISO`

`macro` | [kernel/acpi.c:30](../../kernel/acpi.c#L30)

```c
#define ACPI_MADT_ISO
```

---

<a id="acpi_madt_lapic_ovr"></a>

### `ACPI_MADT_LAPIC_OVR`

`macro` | [kernel/acpi.c:31](../../kernel/acpi.c#L31)

```c
#define ACPI_MADT_LAPIC_OVR
```

---

<a id="acpi_madt_x2apic"></a>

### `ACPI_MADT_X2APIC`

`macro` | [kernel/acpi.c:32](../../kernel/acpi.c#L32)

```c
#define ACPI_MADT_X2APIC
```

---

<a id="acpi_madt_lapic_len"></a>

### `ACPI_MADT_LAPIC_LEN`

`macro` | [kernel/acpi.c:33](../../kernel/acpi.c#L33)

```c
#define ACPI_MADT_LAPIC_LEN
```

---

<a id="acpi_madt_ioapic_len"></a>

### `ACPI_MADT_IOAPIC_LEN`

`macro` | [kernel/acpi.c:34](../../kernel/acpi.c#L34)

```c
#define ACPI_MADT_IOAPIC_LEN
```

---

<a id="acpi_madt_iso_len"></a>

### `ACPI_MADT_ISO_LEN`

`macro` | [kernel/acpi.c:35](../../kernel/acpi.c#L35)

```c
#define ACPI_MADT_ISO_LEN
```

---

<a id="acpi_madt_lapic_ovr_len"></a>

### `ACPI_MADT_LAPIC_OVR_LEN`

`macro` | [kernel/acpi.c:36](../../kernel/acpi.c#L36)

```c
#define ACPI_MADT_LAPIC_OVR_LEN
```

---

<a id="acpi_madt_x2apic_len"></a>

### `ACPI_MADT_X2APIC_LEN`

`macro` | [kernel/acpi.c:37](../../kernel/acpi.c#L37)

```c
#define ACPI_MADT_X2APIC_LEN
```

---

<a id="acpi_fadt_dsdt_off"></a>

### `ACPI_FADT_DSDT_OFF`

`macro` | [kernel/acpi.c:39](../../kernel/acpi.c#L39)

```c
#define ACPI_FADT_DSDT_OFF
```

---

<a id="acpi_fadt_smi_cmd_off"></a>

### `ACPI_FADT_SMI_CMD_OFF`

`macro` | [kernel/acpi.c:40](../../kernel/acpi.c#L40)

```c
#define ACPI_FADT_SMI_CMD_OFF
```

---

<a id="acpi_fadt_enable_off"></a>

### `ACPI_FADT_ENABLE_OFF`

`macro` | [kernel/acpi.c:41](../../kernel/acpi.c#L41)

```c
#define ACPI_FADT_ENABLE_OFF
```

---

<a id="acpi_fadt_pm1a_evt_off"></a>

### `ACPI_FADT_PM1A_EVT_OFF`

`macro` | [kernel/acpi.c:42](../../kernel/acpi.c#L42)

```c
#define ACPI_FADT_PM1A_EVT_OFF
```

---

<a id="acpi_fadt_pm1a_cnt_off"></a>

### `ACPI_FADT_PM1A_CNT_OFF`

`macro` | [kernel/acpi.c:43](../../kernel/acpi.c#L43)

```c
#define ACPI_FADT_PM1A_CNT_OFF
```

---

<a id="acpi_fadt_pm1b_cnt_off"></a>

### `ACPI_FADT_PM1B_CNT_OFF`

`macro` | [kernel/acpi.c:44](../../kernel/acpi.c#L44)

```c
#define ACPI_FADT_PM1B_CNT_OFF
```

---

<a id="acpi_fadt_pm1_evt_len_off"></a>

### `ACPI_FADT_PM1_EVT_LEN_OFF`

`macro` | [kernel/acpi.c:45](../../kernel/acpi.c#L45)

```c
#define ACPI_FADT_PM1_EVT_LEN_OFF
```

---

<a id="acpi_fadt_boot_arch_off"></a>

### `ACPI_FADT_BOOT_ARCH_OFF`

`macro` | [kernel/acpi.c:46](../../kernel/acpi.c#L46)

```c
#define ACPI_FADT_BOOT_ARCH_OFF
```

---

<a id="acpi_fadt_flags_off"></a>

### `ACPI_FADT_FLAGS_OFF`

`macro` | [kernel/acpi.c:47](../../kernel/acpi.c#L47)

```c
#define ACPI_FADT_FLAGS_OFF
```

---

<a id="acpi_fadt_reset_reg_off"></a>

### `ACPI_FADT_RESET_REG_OFF`

`macro` | [kernel/acpi.c:48](../../kernel/acpi.c#L48)

```c
#define ACPI_FADT_RESET_REG_OFF
```

---

<a id="acpi_fadt_reset_val_off"></a>

### `ACPI_FADT_RESET_VAL_OFF`

`macro` | [kernel/acpi.c:49](../../kernel/acpi.c#L49)

```c
#define ACPI_FADT_RESET_VAL_OFF
```

---

<a id="acpi_fadt_x_dsdt_off"></a>

### `ACPI_FADT_X_DSDT_OFF`

`macro` | [kernel/acpi.c:50](../../kernel/acpi.c#L50)

```c
#define ACPI_FADT_X_DSDT_OFF
```

---

<a id="acpi_fadt_x_pm1a_cnt_off"></a>

### `ACPI_FADT_X_PM1A_CNT_OFF`

`macro` | [kernel/acpi.c:51](../../kernel/acpi.c#L51)

```c
#define ACPI_FADT_X_PM1A_CNT_OFF
```

---

<a id="acpi_fadt_x_pm1b_cnt_off"></a>

### `ACPI_FADT_X_PM1B_CNT_OFF`

`macro` | [kernel/acpi.c:52](../../kernel/acpi.c#L52)

```c
#define ACPI_FADT_X_PM1B_CNT_OFF
```

---

<a id="acpi_gas_len"></a>

### `ACPI_GAS_LEN`

`macro` | [kernel/acpi.c:53](../../kernel/acpi.c#L53)

```c
#define ACPI_GAS_LEN
```

---

<a id="acpi_gas_addr_off"></a>

### `ACPI_GAS_ADDR_OFF`

`macro` | [kernel/acpi.c:54](../../kernel/acpi.c#L54)

```c
#define ACPI_GAS_ADDR_OFF
```

---

<a id="aml_name_op"></a>

### `AML_NAME_OP`

`macro` | [kernel/acpi.c:56](../../kernel/acpi.c#L56)

```c
#define AML_NAME_OP
```

---

<a id="aml_root_prefix"></a>

### `AML_ROOT_PREFIX`

`macro` | [kernel/acpi.c:57](../../kernel/acpi.c#L57)

```c
#define AML_ROOT_PREFIX
```

---

<a id="aml_package_op"></a>

### `AML_PACKAGE_OP`

`macro` | [kernel/acpi.c:58](../../kernel/acpi.c#L58)

```c
#define AML_PACKAGE_OP
```

---

<a id="aml_zero_op"></a>

### `AML_ZERO_OP`

`macro` | [kernel/acpi.c:59](../../kernel/acpi.c#L59)

```c
#define AML_ZERO_OP
```

---

<a id="aml_one_op"></a>

### `AML_ONE_OP`

`macro` | [kernel/acpi.c:60](../../kernel/acpi.c#L60)

```c
#define AML_ONE_OP
```

---

<a id="aml_byte_prefix"></a>

### `AML_BYTE_PREFIX`

`macro` | [kernel/acpi.c:61](../../kernel/acpi.c#L61)

```c
#define AML_BYTE_PREFIX
```

---

<a id="aml_word_prefix"></a>

### `AML_WORD_PREFIX`

`macro` | [kernel/acpi.c:62](../../kernel/acpi.c#L62)

```c
#define AML_WORD_PREFIX
```

---

<a id="aml_dword_prefix"></a>

### `AML_DWORD_PREFIX`

`macro` | [kernel/acpi.c:63](../../kernel/acpi.c#L63)

```c
#define AML_DWORD_PREFIX
```

---

<a id="aml_pkglen_bytes_shift"></a>

### `AML_PKGLEN_BYTES_SHIFT`

`macro` | [kernel/acpi.c:64](../../kernel/acpi.c#L64)

```c
#define AML_PKGLEN_BYTES_SHIFT
```

---

<a id="aml_pkglen_bytes_mask"></a>

### `AML_PKGLEN_BYTES_MASK`

`macro` | [kernel/acpi.c:65](../../kernel/acpi.c#L65)

```c
#define AML_PKGLEN_BYTES_MASK
```

---

<a id="aml_s5_name"></a>

### `AML_S5_NAME`

`macro` | [kernel/acpi.c:66](../../kernel/acpi.c#L66)

```c
#define AML_S5_NAME
```

---
