#ifndef ACPI_H
#define ACPI_H

#include <stddef.h>
#include <stdint.h>

/** Docstring: ACPI platform discovery contract.
 *
 * The firmware describes the machine through ACPI tables: the RSDP points at
 * the RSDT (32-bit entries) or XSDT (64-bit entries), which list every other
 * table. MiniOS reads three of them:
 *
 *   MADT ("APIC")  the processors (local APIC ids, enabled or online-capable),
 *                  the I/O APICs, the ISA interrupt source overrides and the
 *                  local APIC address (32-bit field or the 64-bit override).
 *   FADT ("FACP")  the PM1a/PM1b control blocks, SMI command port, the
 *                  ACPI-enable value, the reset register and the DSDT.
 *   DSDT           only the \_S5 package, which yields the SLP_TYP values
 *                  that power the machine off on real hardware.
 *
 * The parser is pure: it touches physical memory only through the caller's
 * acpi_view_fn, so the host suite (make test-acpi) feeds it synthetic tables
 * and the kernel feeds it the identity map or a device window. Every table
 * is fail-closed: a bad signature, a bad checksum, a length below the header
 * or above ACPI_TABLE_MAX, or a view the caller cannot provide drops that
 * table and is counted in `rejected`, never parsed. Every MADT entry is bounds
 * checked against the table end and an entry whose length is below its own
 * structure stops the walk. Arrays are bounded by the constants below; an
 * overflowing entry is counted in `dropped`, never written out of bounds. */

#define ACPI_SIG_LEN            4u
#define ACPI_OEM_ID_LEN         6u
#define ACPI_HEADER_LEN         36u
#define ACPI_RSDP_V1_LEN        20u
#define ACPI_RSDP_V2_LEN        36u
#define ACPI_RSDP_ALIGN         16u
#define ACPI_TABLE_MAX          (1024u * 1024u)
#define ACPI_MAX_TABLES         32u
#define ACPI_MAX_CPUS           64u
#define ACPI_MAX_IOAPICS        8u
#define ACPI_MAX_ISOS           24u

#define ACPI_MADT_FLAG_PCAT_COMPAT   0x1u
#define ACPI_LAPIC_FLAG_ENABLED      0x1u
#define ACPI_LAPIC_FLAG_ONLINE_CAP   0x2u

#define ACPI_GAS_SPACE_MEMORY   0u
#define ACPI_GAS_SPACE_IO       1u
#define ACPI_FADT_RESET_REG_SUP (1u << 10)
#define ACPI_FADT_HW_REDUCED    (1u << 20)
#define ACPI_BOOT_ARCH_8042     0x2u

#define ACPI_PM1_SLP_TYP_SHIFT  10u
#define ACPI_PM1_SLP_TYP_MASK   0x7u
#define ACPI_PM1_SLP_EN         (1u << 13)
#define ACPI_PM1_SCI_EN         0x1u

/** Docstring: Physical memory accessor. Returns a readable pointer to
 * [phys, phys+len) or 0 when that range cannot be viewed. A pointer it
 * returned stays valid for the rest of the parse. */
typedef const void *(*acpi_view_fn)(uint64_t phys, uint32_t len, void *ctx);

/** Docstring: One processor from the MADT (type 0 local APIC or type 9
 * local x2APIC). Only enabled processors are recorded; online-capable but
 * disabled ones are counted in acpi_info_t.cpu_offline. */
typedef struct {
    uint32_t apic_id;
    uint32_t acpi_uid;
} acpi_cpu_t;

/** Docstring: One I/O APIC (MADT type 1). */
typedef struct {
    uint8_t  id;
    uint32_t addr;
    uint32_t gsi_base;
} acpi_ioapic_t;

/** Docstring: One ISA interrupt source override (MADT type 2): ISA IRQ
 * `source` is wired to global system interrupt `gsi` with MPS `flags`
 * (polarity bits 1:0, trigger bits 3:2). */
typedef struct {
    uint8_t  source;
    uint32_t gsi;
    uint16_t flags;
} acpi_iso_t;

/** Docstring: Everything the kernel keeps from the ACPI tables. Plain data,
 * copied out of firmware memory during the parse, so nothing here points
 * into a region the kernel may reuse later. */
typedef struct {
    int      valid;
    uint8_t  revision;
    char     oem[ACPI_OEM_ID_LEN + 1u];
    uint64_t rsdp_phys;
    uint64_t root_phys;
    int      root_is_xsdt;
    uint32_t table_count;
    char     sigs[ACPI_MAX_TABLES][ACPI_SIG_LEN + 1u];
    uint32_t rejected;
    uint32_t dropped;

    int      have_madt;
    uint64_t lapic_addr;
    uint32_t madt_flags;
    acpi_cpu_t cpus[ACPI_MAX_CPUS];
    uint32_t cpu_count;
    uint32_t cpu_offline;
    acpi_ioapic_t ioapics[ACPI_MAX_IOAPICS];
    uint32_t ioapic_count;
    acpi_iso_t isos[ACPI_MAX_ISOS];
    uint32_t iso_count;

    int      have_fadt;
    uint32_t fadt_flags;
    uint16_t boot_arch;
    uint32_t smi_cmd;
    uint8_t  acpi_enable;
    uint32_t pm1a_cnt;
    uint32_t pm1b_cnt;
    uint32_t pm1a_evt;
    uint8_t  pm1_evt_len;
    uint64_t dsdt_phys;
    int      reset_supported;
    uint8_t  reset_space;
    uint64_t reset_addr;
    uint8_t  reset_value;

    int      have_s5;
    uint8_t  slp_typa;
    uint8_t  slp_typb;
} acpi_info_t;

/** Docstring: Sum of `len` bytes modulo 256; a valid ACPI structure sums
 * to zero. */
uint8_t acpi_checksum(const void *p, uint32_t len);

/** Docstring: Validate an RSDP at `p` (`avail` readable bytes): signature,
 * the v1 checksum, and for revision >= 2 the declared length and the
 * extended checksum. Returns 1 when valid. */
int acpi_rsdp_valid(const void *p, uint32_t avail);

/** Docstring: Scan `buf` on ACPI_RSDP_ALIGN boundaries for a valid RSDP.
 * Returns the byte offset, or -1 when none is found. */
long acpi_rsdp_scan(const void *buf, uint32_t len);

/** Docstring: Extract SLP_TYPa/SLP_TYPb from the \_S5 package in an AML
 * byte stream (the DSDT body). Accepts the NameOp form with or without the
 * root prefix, PkgLength encodings of one to four bytes, and Zero, One,
 * BytePrefix, WordPrefix and DWordPrefix elements. Returns 1 on success. */
int acpi_s5_from_aml(const uint8_t *aml, uint32_t len,
                     uint8_t *typa, uint8_t *typb);

/** Docstring: PM1 control value that requests sleep type `typ`: `cur`
 * with SLP_TYP replaced and SLP_EN clear. The caller writes it, then writes
 * it again with ACPI_PM1_SLP_EN set. */
uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ);

/** Docstring: Parse the whole table tree rooted at `rsdp_phys` into `out`
 * (zeroed first). Returns 1 when the RSDP and its root table were valid,
 * 0 otherwise (out->valid stays 0). Individual bad tables are rejected and
 * counted without failing the parse. */
int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx,
               acpi_info_t *out);

#endif
