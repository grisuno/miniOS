/** Docstring: Pure ACPI table parser (contract in headers/acpi.h).
 *
 * No kernel dependency: physical memory is reached only through the
 * caller's acpi_view_fn, every multi-byte field is read byte by byte
 * (firmware tables carry no alignment guarantee), and every read is
 * bounds checked against the table that holds it. The host suite
 * tests/test_acpi.c compiles this file unchanged. */

#include "acpi.h"

#define ACPI_RSDP_SIG           "RSD PTR "
#define ACPI_RSDP_SIG_LEN       8u
#define ACPI_RSDP_REV_OFF       15u
#define ACPI_RSDP_OEM_OFF       9u
#define ACPI_RSDP_RSDT_OFF      16u
#define ACPI_RSDP_LEN_OFF       20u
#define ACPI_RSDP_XSDT_OFF      24u
#define ACPI_RSDP_REV2          2u

#define ACPI_HDR_LEN_OFF        4u
#define ACPI_RSDT_ENTRY_LEN     4u
#define ACPI_XSDT_ENTRY_LEN     8u

#define ACPI_MADT_LAPIC_OFF     36u
#define ACPI_MADT_FLAGS_OFF     40u
#define ACPI_MADT_ENTRIES_OFF   44u
#define ACPI_MADT_ENTRY_HDR     2u
#define ACPI_MADT_LAPIC         0u
#define ACPI_MADT_IOAPIC        1u
#define ACPI_MADT_ISO           2u
#define ACPI_MADT_LAPIC_OVR     5u
#define ACPI_MADT_X2APIC        9u
#define ACPI_MADT_LAPIC_LEN     8u
#define ACPI_MADT_IOAPIC_LEN    12u
#define ACPI_MADT_ISO_LEN       10u
#define ACPI_MADT_LAPIC_OVR_LEN 12u
#define ACPI_MADT_X2APIC_LEN    16u

#define ACPI_FADT_DSDT_OFF      40u
#define ACPI_FADT_SMI_CMD_OFF   48u
#define ACPI_FADT_ENABLE_OFF    52u
#define ACPI_FADT_PM1A_EVT_OFF  56u
#define ACPI_FADT_PM1A_CNT_OFF  64u
#define ACPI_FADT_PM1B_CNT_OFF  68u
#define ACPI_FADT_PM1_EVT_LEN_OFF 88u
#define ACPI_FADT_BOOT_ARCH_OFF 109u
#define ACPI_FADT_FLAGS_OFF     112u
#define ACPI_FADT_RESET_REG_OFF 116u
#define ACPI_FADT_RESET_VAL_OFF 128u
#define ACPI_FADT_X_DSDT_OFF    140u
#define ACPI_FADT_X_PM1A_CNT_OFF 172u
#define ACPI_FADT_X_PM1B_CNT_OFF 184u
#define ACPI_GAS_LEN            12u
#define ACPI_GAS_ADDR_OFF       4u

#define AML_NAME_OP             0x08u
#define AML_ROOT_PREFIX         0x5Cu
#define AML_PACKAGE_OP          0x12u
#define AML_ZERO_OP             0x00u
#define AML_ONE_OP              0x01u
#define AML_BYTE_PREFIX         0x0Au
#define AML_WORD_PREFIX         0x0Bu
#define AML_DWORD_PREFIX        0x0Cu
#define AML_PKGLEN_BYTES_SHIFT  6u
#define AML_PKGLEN_BYTES_MASK   0x3u
#define AML_S5_NAME             "_S5_"

/** Docstring: Little-endian field readers over a byte pointer. */
static uint16_t rd16(const uint8_t *p) {
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t rd32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint64_t rd64(const uint8_t *p) {
    return (uint64_t)rd32(p) | ((uint64_t)rd32(p + 4) << 32);
}

/** Docstring: Byte-exact comparison of `n` bytes. */
static int bytes_eq(const uint8_t *a, const char *b, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++)
        if (a[i] != (uint8_t)b[i]) return 0;
    return 1;
}

uint8_t acpi_checksum(const void *p, uint32_t len) {
    const uint8_t *b = (const uint8_t *)p;
    uint8_t sum = 0;
    uint32_t i;
    for (i = 0; i < len; i++) sum = (uint8_t)(sum + b[i]);
    return sum;
}

int acpi_rsdp_valid(const void *p, uint32_t avail) {
    const uint8_t *b = (const uint8_t *)p;
    uint32_t len;
    if (!b || avail < ACPI_RSDP_V1_LEN) return 0;
    if (!bytes_eq(b, ACPI_RSDP_SIG, ACPI_RSDP_SIG_LEN)) return 0;
    if (acpi_checksum(b, ACPI_RSDP_V1_LEN) != 0) return 0;
    if (b[ACPI_RSDP_REV_OFF] < ACPI_RSDP_REV2) return 1;
    if (avail < ACPI_RSDP_V2_LEN) return 0;
    len = rd32(b + ACPI_RSDP_LEN_OFF);
    if (len < ACPI_RSDP_V2_LEN || len > avail) return 0;
    return acpi_checksum(b, len) == 0;
}

long acpi_rsdp_scan(const void *buf, uint32_t len) {
    const uint8_t *b = (const uint8_t *)buf;
    uint32_t off;
    if (!b || len < ACPI_RSDP_V1_LEN) return -1;
    for (off = 0; off + ACPI_RSDP_V1_LEN <= len; off += ACPI_RSDP_ALIGN) {
        if (acpi_rsdp_valid(b + off, len - off)) return (long)off;
    }
    return -1;
}

/** Docstring: Decode one AML integer element at aml[*pos] (bounded by
 * `len`) into a SLP_TYP value. Only the constant forms a firmware \_S5
 * uses are accepted, and the value must fit the 3-bit SLP_TYP field. */
static int aml_slp_elem(const uint8_t *aml, uint32_t len, uint32_t *pos,
                        uint8_t *out) {
    uint32_t p = *pos;
    uint32_t v;
    uint32_t width;
    if (p >= len) return 0;
    switch (aml[p]) {
    case AML_ZERO_OP: v = 0; width = 0; break;
    case AML_ONE_OP:  v = 1; width = 0; break;
    case AML_BYTE_PREFIX:  width = 1; v = 0; break;
    case AML_WORD_PREFIX:  width = 2; v = 0; break;
    case AML_DWORD_PREFIX: width = 4; v = 0; break;
    default: return 0;
    }
    if (width) {
        if (len - p - 1u < width) return 0;
        if (width == 1) v = aml[p + 1];
        else if (width == 2) v = rd16(aml + p + 1);
        else v = rd32(aml + p + 1);
    }
    if (v > ACPI_PM1_SLP_TYP_MASK) return 0;
    *out = (uint8_t)v;
    *pos = p + 1u + width;
    return 1;
}

int acpi_s5_from_aml(const uint8_t *aml, uint32_t len,
                     uint8_t *typa, uint8_t *typb) {
    uint32_t i;
    if (!aml || !typa || !typb || len < 6u) return 0;
    for (i = 1; i + ACPI_SIG_LEN < len; i++) {
        uint32_t p;
        uint32_t extra;
        uint8_t a;
        uint8_t b;
        int named;
        if (!bytes_eq(aml + i, AML_S5_NAME, ACPI_SIG_LEN)) continue;
        named = aml[i - 1] == AML_NAME_OP ||
                (i >= 2 && aml[i - 1] == AML_ROOT_PREFIX &&
                 aml[i - 2] == AML_NAME_OP);
        if (!named) continue;
        p = i + ACPI_SIG_LEN;
        if (p >= len || aml[p] != AML_PACKAGE_OP) continue;
        p++;
        if (p >= len) return 0;
        extra = (aml[p] >> AML_PKGLEN_BYTES_SHIFT) & AML_PKGLEN_BYTES_MASK;
        p += 1u + extra;
        if (p >= len) return 0;
        if (aml[p] < 2u) return 0;
        p++;
        if (!aml_slp_elem(aml, len, &p, &a)) return 0;
        if (!aml_slp_elem(aml, len, &p, &b)) return 0;
        *typa = a;
        *typb = b;
        return 1;
    }
    return 0;
}

uint16_t acpi_pm1_sleep_value(uint16_t cur, uint8_t typ) {
    uint32_t v = cur;
    v &= ~((ACPI_PM1_SLP_TYP_MASK << ACPI_PM1_SLP_TYP_SHIFT) | ACPI_PM1_SLP_EN);
    v |= ((uint32_t)typ & ACPI_PM1_SLP_TYP_MASK) << ACPI_PM1_SLP_TYP_SHIFT;
    return (uint16_t)v;
}

/** Docstring: View and validate a whole SDT at `phys`: header readable,
 * length within [ACPI_HEADER_LEN, ACPI_TABLE_MAX], full body readable and
 * checksum zero. Returns the table bytes and its length, or 0. */
static const uint8_t *table_view(uint64_t phys, acpi_view_fn view, void *ctx,
                                 uint32_t *len_out) {
    const uint8_t *hdr;
    const uint8_t *body;
    uint32_t len;
    if (phys == 0) return 0;
    hdr = (const uint8_t *)view(phys, ACPI_HEADER_LEN, ctx);
    if (!hdr) return 0;
    len = rd32(hdr + ACPI_HDR_LEN_OFF);
    if (len < ACPI_HEADER_LEN || len > ACPI_TABLE_MAX) return 0;
    body = (const uint8_t *)view(phys, len, ctx);
    if (!body) return 0;
    if (acpi_checksum(body, len) != 0) return 0;
    *len_out = len;
    return body;
}

/** Docstring: Record an enabled processor once, by APIC id. Firmware may
 * list a CPU both as a local APIC and as a local x2APIC entry. */
static void add_cpu(acpi_info_t *out, uint32_t apic_id, uint32_t uid,
                    uint32_t flags) {
    uint32_t i;
    if (!(flags & ACPI_LAPIC_FLAG_ENABLED)) {
        if (flags & ACPI_LAPIC_FLAG_ONLINE_CAP) out->cpu_offline++;
        return;
    }
    for (i = 0; i < out->cpu_count; i++)
        if (out->cpus[i].apic_id == apic_id) return;
    if (out->cpu_count >= ACPI_MAX_CPUS) { out->dropped++; return; }
    out->cpus[out->cpu_count].apic_id = apic_id;
    out->cpus[out->cpu_count].acpi_uid = uid;
    out->cpu_count++;
}

/** Docstring: Walk the MADT entries. An entry shorter than its own
 * structure, or one running past the table end, stops the walk. */
static void parse_madt(const uint8_t *t, uint32_t len, acpi_info_t *out) {
    uint32_t off = ACPI_MADT_ENTRIES_OFF;
    if (len < ACPI_MADT_ENTRIES_OFF) return;
    out->have_madt = 1;
    out->lapic_addr = rd32(t + ACPI_MADT_LAPIC_OFF);
    out->madt_flags = rd32(t + ACPI_MADT_FLAGS_OFF);
    while (off + ACPI_MADT_ENTRY_HDR <= len) {
        uint8_t type = t[off];
        uint8_t elen = t[off + 1];
        const uint8_t *e = t + off;
        if (elen < ACPI_MADT_ENTRY_HDR || elen > len - off) break;
        switch (type) {
        case ACPI_MADT_LAPIC:
            if (elen < ACPI_MADT_LAPIC_LEN) return;
            add_cpu(out, e[3], e[2], rd32(e + 4));
            break;
        case ACPI_MADT_X2APIC:
            if (elen < ACPI_MADT_X2APIC_LEN) return;
            add_cpu(out, rd32(e + 4), rd32(e + 12), rd32(e + 8));
            break;
        case ACPI_MADT_IOAPIC:
            if (elen < ACPI_MADT_IOAPIC_LEN) return;
            if (out->ioapic_count >= ACPI_MAX_IOAPICS) { out->dropped++; break; }
            out->ioapics[out->ioapic_count].id = e[2];
            out->ioapics[out->ioapic_count].addr = rd32(e + 4);
            out->ioapics[out->ioapic_count].gsi_base = rd32(e + 8);
            out->ioapic_count++;
            break;
        case ACPI_MADT_ISO:
            if (elen < ACPI_MADT_ISO_LEN) return;
            if (out->iso_count >= ACPI_MAX_ISOS) { out->dropped++; break; }
            out->isos[out->iso_count].source = e[3];
            out->isos[out->iso_count].gsi = rd32(e + 4);
            out->isos[out->iso_count].flags = rd16(e + 8);
            out->iso_count++;
            break;
        case ACPI_MADT_LAPIC_OVR:
            if (elen < ACPI_MADT_LAPIC_OVR_LEN) return;
            out->lapic_addr = rd64(e + 4);
            break;
        default:
            break;
        }
        off += elen;
    }
}

/** Docstring: Port address of a FADT PM block: the 32-bit field, or the
 * extended GAS when the 32-bit one is zero and the GAS is in I/O space. */
static uint32_t fadt_port(const uint8_t *t, uint32_t len, uint32_t off32,
                          uint32_t off_gas) {
    uint32_t port = rd32(t + off32);
    if (port == 0 && len >= off_gas + ACPI_GAS_LEN &&
        t[off_gas] == ACPI_GAS_SPACE_IO) {
        uint64_t x = rd64(t + off_gas + ACPI_GAS_ADDR_OFF);
        if (x <= 0xFFFFu) port = (uint32_t)x;
    }
    return port;
}

/** Docstring: Read the FADT fields that exist at its declared length. */
static void parse_fadt(const uint8_t *t, uint32_t len, acpi_info_t *out) {
    if (len < ACPI_FADT_PM1_EVT_LEN_OFF + 1u) return;
    out->have_fadt = 1;
    out->dsdt_phys = rd32(t + ACPI_FADT_DSDT_OFF);
    out->smi_cmd = rd32(t + ACPI_FADT_SMI_CMD_OFF);
    out->acpi_enable = t[ACPI_FADT_ENABLE_OFF];
    out->pm1a_evt = rd32(t + ACPI_FADT_PM1A_EVT_OFF);
    out->pm1_evt_len = t[ACPI_FADT_PM1_EVT_LEN_OFF];
    out->pm1a_cnt = fadt_port(t, len, ACPI_FADT_PM1A_CNT_OFF,
                              ACPI_FADT_X_PM1A_CNT_OFF);
    out->pm1b_cnt = fadt_port(t, len, ACPI_FADT_PM1B_CNT_OFF,
                              ACPI_FADT_X_PM1B_CNT_OFF);
    if (len >= ACPI_FADT_BOOT_ARCH_OFF + 2u)
        out->boot_arch = rd16(t + ACPI_FADT_BOOT_ARCH_OFF);
    if (len >= ACPI_FADT_FLAGS_OFF + 4u)
        out->fadt_flags = rd32(t + ACPI_FADT_FLAGS_OFF);
    if (len >= ACPI_FADT_RESET_VAL_OFF + 1u &&
        (out->fadt_flags & ACPI_FADT_RESET_REG_SUP)) {
        out->reset_supported = 1;
        out->reset_space = t[ACPI_FADT_RESET_REG_OFF];
        out->reset_addr = rd64(t + ACPI_FADT_RESET_REG_OFF + ACPI_GAS_ADDR_OFF);
        out->reset_value = t[ACPI_FADT_RESET_VAL_OFF];
    }
    if (len >= ACPI_FADT_X_DSDT_OFF + 8u) {
        uint64_t x = rd64(t + ACPI_FADT_X_DSDT_OFF);
        if (x) out->dsdt_phys = x;
    }
}

/** Docstring: Record one table signature in the bounded table list. */
static void note_table(acpi_info_t *out, const uint8_t *sig) {
    uint32_t i;
    if (out->table_count >= ACPI_MAX_TABLES) { out->dropped++; return; }
    for (i = 0; i < ACPI_SIG_LEN; i++)
        out->sigs[out->table_count][i] = (char)sig[i];
    out->sigs[out->table_count][ACPI_SIG_LEN] = 0;
    out->table_count++;
}

int acpi_parse(uint64_t rsdp_phys, acpi_view_fn view, void *ctx,
               acpi_info_t *out) {
    const uint8_t *rsdp;
    const uint8_t *root = 0;
    uint32_t root_len = 0;
    uint32_t entry_len = ACPI_RSDT_ENTRY_LEN;
    uint32_t off;
    uint32_t i;
    uint8_t *z = (uint8_t *)out;

    if (!out || !view) return 0;
    for (i = 0; i < sizeof(*out); i++) z[i] = 0;
    rsdp = (const uint8_t *)view(rsdp_phys, ACPI_RSDP_V1_LEN, ctx);
    if (!rsdp) return 0;
    if (rsdp[ACPI_RSDP_REV_OFF] >= ACPI_RSDP_REV2) {
        rsdp = (const uint8_t *)view(rsdp_phys, ACPI_RSDP_V2_LEN, ctx);
        if (!rsdp || !acpi_rsdp_valid(rsdp, ACPI_RSDP_V2_LEN)) return 0;
    } else if (!acpi_rsdp_valid(rsdp, ACPI_RSDP_V1_LEN)) {
        return 0;
    }
    out->rsdp_phys = rsdp_phys;
    out->revision = rsdp[ACPI_RSDP_REV_OFF];
    for (i = 0; i < ACPI_OEM_ID_LEN; i++)
        out->oem[i] = (char)rsdp[ACPI_RSDP_OEM_OFF + i];
    out->oem[ACPI_OEM_ID_LEN] = 0;

    if (out->revision >= ACPI_RSDP_REV2) {
        uint64_t x = rd64(rsdp + ACPI_RSDP_XSDT_OFF);
        root = table_view(x, view, ctx, &root_len);
        if (root && bytes_eq(root, "XSDT", ACPI_SIG_LEN)) {
            out->root_phys = x;
            out->root_is_xsdt = 1;
            entry_len = ACPI_XSDT_ENTRY_LEN;
        } else {
            root = 0;
        }
    }
    if (!root) {
        uint64_t r = rd32(rsdp + ACPI_RSDP_RSDT_OFF);
        root = table_view(r, view, ctx, &root_len);
        if (!root || !bytes_eq(root, "RSDT", ACPI_SIG_LEN)) return 0;
        out->root_phys = r;
    }
    out->valid = 1;

    for (off = ACPI_HEADER_LEN; off + entry_len <= root_len; off += entry_len) {
        uint64_t phys = entry_len == ACPI_XSDT_ENTRY_LEN
                        ? rd64(root + off) : rd32(root + off);
        uint32_t len = 0;
        const uint8_t *t = table_view(phys, view, ctx, &len);
        if (!t) { out->rejected++; continue; }
        note_table(out, t);
        if (bytes_eq(t, "APIC", ACPI_SIG_LEN) && !out->have_madt)
            parse_madt(t, len, out);
        else if (bytes_eq(t, "FACP", ACPI_SIG_LEN) && !out->have_fadt)
            parse_fadt(t, len, out);
    }

    if (out->have_fadt && out->dsdt_phys) {
        uint32_t len = 0;
        const uint8_t *d = table_view(out->dsdt_phys, view, ctx, &len);
        if (d && bytes_eq(d, "DSDT", ACPI_SIG_LEN)) {
            note_table(out, d);
            out->have_s5 = acpi_s5_from_aml(d + ACPI_HEADER_LEN,
                                            len - ACPI_HEADER_LEN,
                                            &out->slp_typa, &out->slp_typb);
        } else {
            out->rejected++;
        }
    }
    return 1;
}
