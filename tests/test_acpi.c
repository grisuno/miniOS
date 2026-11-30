/* test_acpi.c -- host suite for the pure ACPI parser in kernel/acpi.c
 * (make test-acpi). A synthetic physical memory image carries an RSDP,
 * RSDT, XSDT, MADT, FADT and DSDT laid out exactly as firmware does; the
 * view function bounds every access against that image, so a parser read
 * outside a table shows up as a failed view instead of a host crash. Each
 * negative case corrupts one field and pins the fail-closed answer. */
#include <stdio.h>
#include <string.h>

#include "acpi.h"

#define MEM_SIZE        0x10000u
#define RSDP_AT         0x0100u
#define RSDT_AT         0x0200u
#define XSDT_AT         0x0400u
#define MADT_AT         0x1000u
#define FADT_AT         0x2000u
#define DSDT_AT         0x3000u
#define FADT_LEN        276u
#define PM1A_CNT_PORT   0x604u
#define LAPIC_DEFAULT   0xFEE00000u
#define IOAPIC_ADDR     0xFEC00000u

static unsigned char mem[MEM_SIZE];
static int view_fail_at = -1;
static int failures = 0;

#define CHECK(c, m) do { if (!(c)) { failures++; (void)fprintf(stderr, "FAIL: %s:%d: %s\n", __FILE__, __LINE__, m); } } while (0)

static const void *view(uint64_t phys, uint32_t len, void *ctx) {
    (void)ctx;
    if (view_fail_at >= 0 && phys == (uint64_t)view_fail_at) return 0;
    if (phys >= MEM_SIZE || len > MEM_SIZE - phys) return 0;
    return mem + phys;
}

static void put_sig(unsigned char *dst, const char *src, unsigned n) {
    unsigned i;
    for (i = 0; i < n; i++) dst[i] = (unsigned char)src[i];
}

static void w16(unsigned at, unsigned v) { mem[at] = v & 0xFF; mem[at + 1] = (v >> 8) & 0xFF; }
static void w32(unsigned at, unsigned long v) { w16(at, v & 0xFFFF); w16(at + 2, (v >> 16) & 0xFFFF); }
static void w64(unsigned at, unsigned long long v) { w32(at, (unsigned long)(v & 0xFFFFFFFFu)); w32(at + 4, (unsigned long)(v >> 32)); }

static void fix_sum(unsigned at, unsigned len, unsigned sum_off) {
    mem[at + sum_off] = 0;
    mem[at + sum_off] = (unsigned char)(0x100u - acpi_checksum(mem + at, len));
}

static void sdt(unsigned at, const char *sig, unsigned len) {
    put_sig(mem + at, sig, 4);
    w32(at + 4, len);
    mem[at + 8] = 2;
    put_sig(mem + at + 10, "MINIOS", 6);
}

static void seal(unsigned at) {
    unsigned len = mem[at + 4] | (mem[at + 5] << 8) | (mem[at + 6] << 16) | ((unsigned)mem[at + 7] << 24);
    fix_sum(at, len, 9);
}

static const unsigned char s5_aml[] = {
    0x10, 0x05, 0x5C, 0x00,
    0x08, '_', 'S', '5', '_', 0x12, 0x0A, 0x04, 0x0A, 0x05, 0x0A, 0x05, 0x00, 0x00,
};

static unsigned madt_len;

static void build_madt(void) {
    unsigned off = 44;
    sdt(MADT_AT, "APIC", 0);
    w32(MADT_AT + 36, LAPIC_DEFAULT);
    w32(MADT_AT + 40, ACPI_MADT_FLAG_PCAT_COMPAT);
    mem[MADT_AT + off] = 0; mem[MADT_AT + off + 1] = 8; mem[MADT_AT + off + 2] = 0; mem[MADT_AT + off + 3] = 0; w32(MADT_AT + off + 4, 1); off += 8;
    mem[MADT_AT + off] = 0; mem[MADT_AT + off + 1] = 8; mem[MADT_AT + off + 2] = 1; mem[MADT_AT + off + 3] = 2; w32(MADT_AT + off + 4, 1); off += 8;
    mem[MADT_AT + off] = 0; mem[MADT_AT + off + 1] = 8; mem[MADT_AT + off + 2] = 2; mem[MADT_AT + off + 3] = 4; w32(MADT_AT + off + 4, 2); off += 8;
    mem[MADT_AT + off] = 0; mem[MADT_AT + off + 1] = 8; mem[MADT_AT + off + 2] = 3; mem[MADT_AT + off + 3] = 6; w32(MADT_AT + off + 4, 0); off += 8;
    mem[MADT_AT + off] = 9; mem[MADT_AT + off + 1] = 16; w32(MADT_AT + off + 4, 2); w32(MADT_AT + off + 8, 1); w32(MADT_AT + off + 12, 1); off += 16;
    mem[MADT_AT + off] = 9; mem[MADT_AT + off + 1] = 16; w32(MADT_AT + off + 4, 300); w32(MADT_AT + off + 8, 1); w32(MADT_AT + off + 12, 7); off += 16;
    mem[MADT_AT + off] = 1; mem[MADT_AT + off + 1] = 12; mem[MADT_AT + off + 2] = 9; w32(MADT_AT + off + 4, IOAPIC_ADDR); w32(MADT_AT + off + 8, 0); off += 12;
    mem[MADT_AT + off] = 2; mem[MADT_AT + off + 1] = 10; mem[MADT_AT + off + 2] = 0; mem[MADT_AT + off + 3] = 0; w32(MADT_AT + off + 4, 2); w16(MADT_AT + off + 8, 0); off += 10;
    mem[MADT_AT + off] = 2; mem[MADT_AT + off + 1] = 10; mem[MADT_AT + off + 2] = 0; mem[MADT_AT + off + 3] = 9; w32(MADT_AT + off + 4, 9); w16(MADT_AT + off + 8, 0xD); off += 10;
    mem[MADT_AT + off] = 0x7F; mem[MADT_AT + off + 1] = 4; off += 4;
    madt_len = off;
    w32(MADT_AT + 4, madt_len);
    seal(MADT_AT);
}

static void build_fadt(void) {
    sdt(FADT_AT, "FACP", FADT_LEN);
    w32(FADT_AT + 40, DSDT_AT);
    w32(FADT_AT + 48, 0xB2);
    mem[FADT_AT + 52] = 0xF1;
    w32(FADT_AT + 56, 0x600);
    w32(FADT_AT + 64, PM1A_CNT_PORT);
    w32(FADT_AT + 68, 0);
    mem[FADT_AT + 88] = 4;
    w16(FADT_AT + 109, ACPI_BOOT_ARCH_8042);
    w32(FADT_AT + 112, ACPI_FADT_RESET_REG_SUP);
    mem[FADT_AT + 116] = ACPI_GAS_SPACE_IO;
    w64(FADT_AT + 120, 0xCF9);
    mem[FADT_AT + 128] = 0x06;
    w64(FADT_AT + 140, 0);
    seal(FADT_AT);
}

static void build_dsdt(const unsigned char *aml, unsigned n) {
    memset(mem + DSDT_AT, 0, 0x1000);
    sdt(DSDT_AT, "DSDT", 36 + n);
    memcpy(mem + DSDT_AT + 36, aml, n);
    seal(DSDT_AT);
}

static void build_roots(int rev) {
    sdt(RSDT_AT, "RSDT", 36 + 8);
    w32(RSDT_AT + 36, MADT_AT);
    w32(RSDT_AT + 40, FADT_AT);
    seal(RSDT_AT);
    sdt(XSDT_AT, "XSDT", 36 + 16);
    w64(XSDT_AT + 36, MADT_AT);
    w64(XSDT_AT + 44, FADT_AT);
    seal(XSDT_AT);
    memset(mem + RSDP_AT, 0, 36);
    put_sig(mem + RSDP_AT, "RSD PTR ", 8);
    put_sig(mem + RSDP_AT + 9, "MINIOS", 6);
    mem[RSDP_AT + 15] = (unsigned char)rev;
    w32(RSDP_AT + 16, RSDT_AT);
    w32(RSDP_AT + 20, 36);
    w64(RSDP_AT + 24, XSDT_AT);
    fix_sum(RSDP_AT, 20, 8);
    if (rev >= 2) fix_sum(RSDP_AT, 36, 32);
}

static void build_all(int rev) {
    memset(mem, 0, sizeof(mem));
    view_fail_at = -1;
    build_madt();
    build_fadt();
    build_dsdt(s5_aml, sizeof(s5_aml));
    build_roots(rev);
}

static void test_full_parse(void) {
    acpi_info_t a;
    build_all(2);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1, "v2 parse succeeds");
    CHECK(a.valid && a.root_is_xsdt && a.root_phys == XSDT_AT, "XSDT preferred on rev 2");
    CHECK(strcmp(a.oem, "MINIOS") == 0, "OEM id copied");
    CHECK(a.table_count == 3, "APIC, FACP and DSDT listed");
    CHECK(strcmp(a.sigs[0], "APIC") == 0 && strcmp(a.sigs[2], "DSDT") == 0, "signature list order");
    CHECK(a.have_madt && a.lapic_addr == LAPIC_DEFAULT, "MADT LAPIC address");
    CHECK(a.cpu_count == 3, "enabled CPUs: apic 0, 2, x2apic 300, dedup of 2");
    CHECK(a.cpus[0].apic_id == 0 && a.cpus[1].apic_id == 2 && a.cpus[2].apic_id == 300 && a.cpus[2].acpi_uid == 7,
          "APIC ids in table order");
    CHECK(a.cpu_offline == 1, "online-capable disabled CPU counted, not listed");
    CHECK(a.ioapic_count == 1 && a.ioapics[0].addr == IOAPIC_ADDR && a.ioapics[0].id == 9, "IOAPIC recorded");
    CHECK(a.iso_count == 2 && a.isos[0].source == 0 && a.isos[0].gsi == 2, "IRQ0 -> GSI2 override");
    CHECK(a.isos[1].source == 9 && a.isos[1].flags == 0xD, "SCI override flags");
    CHECK(a.have_fadt && a.pm1a_cnt == PM1A_CNT_PORT && a.pm1b_cnt == 0, "PM1 control ports");
    CHECK(a.smi_cmd == 0xB2 && a.acpi_enable == 0xF1, "SMI enable handshake");
    CHECK(a.boot_arch & ACPI_BOOT_ARCH_8042, "8042 boot arch flag");
    CHECK(a.reset_supported && a.reset_space == ACPI_GAS_SPACE_IO && a.reset_addr == 0xCF9 && a.reset_value == 6, "reset register");
    CHECK(a.dsdt_phys == DSDT_AT, "32-bit DSDT used when X_DSDT is zero");
    CHECK(a.have_s5 && a.slp_typa == 5 && a.slp_typb == 5, "S5 SLP_TYP from DSDT");
    CHECK(a.rejected == 0 && a.dropped == 0, "nothing rejected");
}

static void test_rsdt_fallbacks(void) {
    acpi_info_t a;
    build_all(0);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.root_is_xsdt && a.root_phys == RSDT_AT, "rev 0 uses RSDT");
    CHECK(a.cpu_count == 3 && a.have_s5, "RSDT path reaches the same tables");
    build_all(2);
    mem[XSDT_AT + 40] ^= 0xFF;
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.root_is_xsdt, "bad XSDT checksum falls back to RSDT");
    build_all(2);
    mem[RSDP_AT + 30] ^= 0x01;
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 0 && !a.valid, "bad extended RSDP checksum rejected");
    build_all(0);
    mem[RSDP_AT + 3] = 'X';
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 0, "bad RSDP signature rejected");
    build_all(0);
    mem[RSDT_AT + 40] ^= 0x10;
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 0, "bad RSDT checksum fails the parse");
    CHECK(acpi_parse(MEM_SIZE + 64, view, 0, &a) == 0, "unviewable RSDP fails");
}

static void test_table_rejects(void) {
    acpi_info_t a;
    build_all(2);
    mem[MADT_AT + 50] ^= 0x01;
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.have_madt && a.rejected == 1, "corrupt MADT rejected, not parsed");
    CHECK(a.have_fadt, "other tables still parsed");
    build_all(2);
    w32(FADT_AT + 4, ACPI_TABLE_MAX + 1u);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.have_fadt && !a.have_s5, "oversized FADT rejected");
    build_all(2);
    w32(MADT_AT + 4, 20);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.have_madt, "MADT shorter than a header rejected");
    build_all(2);
    view_fail_at = DSDT_AT;
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.have_s5 && a.rejected == 1, "unviewable DSDT rejected");
    build_all(2);
    mem[DSDT_AT + 1] = 'X';
    seal(DSDT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.have_s5, "DSDT pointer to a non-DSDT table rejected");
}

static void test_madt_bounds(void) {
    acpi_info_t a;
    unsigned off;
    build_all(2);
    mem[MADT_AT + 44 + 1] = 1;
    seal(MADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.have_madt && a.cpu_count == 0, "entry length below header stops the walk");
    build_all(2);
    mem[MADT_AT + 44 + 1] = 200;
    seal(MADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.cpu_count == 0, "entry past table end stops the walk");
    build_all(2);
    mem[MADT_AT + 44 + 1] = 4;
    seal(MADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.cpu_count == 0, "short LAPIC entry stops the walk");
    memset(mem, 0, sizeof(mem));
    sdt(MADT_AT, "APIC", 0);
    w32(MADT_AT + 36, LAPIC_DEFAULT);
    off = 44;
    while (off + 8 <= 44 + (ACPI_MAX_CPUS + 3u) * 8u) {
        mem[MADT_AT + off] = 0; mem[MADT_AT + off + 1] = 8;
        mem[MADT_AT + off + 3] = (unsigned char)((off - 44) / 8);
        w32(MADT_AT + off + 4, 1);
        off += 8;
    }
    w32(MADT_AT + 4, off);
    seal(MADT_AT);
    build_fadt();
    build_dsdt(s5_aml, sizeof(s5_aml));
    build_roots(2);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.cpu_count == ACPI_MAX_CPUS && a.dropped == 3, "CPU table capped, overflow counted");
    build_all(2);
    mem[MADT_AT + 44 + 8 * 4 + 32 + 12 + 10 + 10] = 5;
    mem[MADT_AT + 44 + 8 * 4 + 32 + 12 + 10 + 10 + 1] = 12;
    w64(MADT_AT + 44 + 8 * 4 + 32 + 12 + 10 + 10 + 4, 0x1FEE00000ull);
    w32(MADT_AT + 4, 44 + 8 * 4 + 32 + 12 + 10 + 10 + 12);
    seal(MADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.lapic_addr == 0x1FEE00000ull, "64-bit LAPIC override wins");
}

static void test_fadt_variants(void) {
    acpi_info_t a;
    build_all(2);
    w32(FADT_AT + 64, 0);
    mem[FADT_AT + 172] = ACPI_GAS_SPACE_IO;
    w64(FADT_AT + 176, 0x1804);
    w64(FADT_AT + 140, DSDT_AT);
    w32(FADT_AT + 40, 0x7777);
    seal(FADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.pm1a_cnt == 0x1804, "X_PM1a_CNT used when the 32-bit block is zero");
    CHECK(a.dsdt_phys == DSDT_AT && a.have_s5, "X_DSDT overrides the 32-bit DSDT");
    build_all(2);
    w32(FADT_AT + 64, 0);
    mem[FADT_AT + 172] = ACPI_GAS_SPACE_MEMORY;
    w64(FADT_AT + 176, 0x1804);
    seal(FADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.pm1a_cnt == 0, "memory-space PM1a block is not a port");
    build_all(2);
    w32(FADT_AT + 4, 116);
    seal(FADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && a.have_fadt && !a.reset_supported && a.boot_arch == ACPI_BOOT_ARCH_8042,
          "revision 1 FADT: fields past its length ignored");
    build_all(2);
    w32(FADT_AT + 112, 0);
    seal(FADT_AT);
    CHECK(acpi_parse(RSDP_AT, view, 0, &a) == 1 && !a.reset_supported, "reset register needs the FADT flag");
}

static void test_aml(void) {
    uint8_t a = 9, b = 9;
    static const unsigned char zero_one[] = { 0x08, '_', 'S', '5', '_', 0x12, 0x06, 0x04, 0x00, 0x01, 0x00, 0x00 };
    static const unsigned char pkglen2[] = { 0x08, '_', 'S', '5', '_', 0x12, 0x40, 0x01, 0x02, 0x0B, 0x07, 0x00, 0x0C, 0x03, 0, 0, 0 };
    static const unsigned char rooted[] = { 0x08, 0x5C, '_', 'S', '5', '_', 0x12, 0x06, 0x02, 0x0A, 0x07, 0x0A, 0x00 };
    static const unsigned char ones[] = { 0x08, '_', 'S', '5', '_', 0x12, 0x06, 0x02, 0xFF, 0x00 };
    static const unsigned char too_big[] = { 0x08, '_', 'S', '5', '_', 0x12, 0x06, 0x02, 0x0A, 0x08, 0x00 };
    static const unsigned char not_named[] = { 0x14, '_', 'S', '5', '_', 0x12, 0x06, 0x02, 0x0A, 0x05, 0x0A, 0x05 };
    static const unsigned char truncated[] = { 0x08, '_', 'S', '5', '_', 0x12, 0x06, 0x02, 0x0A };
    static const unsigned char one_elem[] = { 0x08, '_', 'S', '5', '_', 0x12, 0x04, 0x01, 0x0A, 0x05, 0x00, 0x00 };
    static const unsigned char decoy[] = { 0x2E, '_', 'S', '5', '_', 0x00, 0x08, '_', 'S', '5', '_', 0x12, 0x06, 0x02, 0x0A, 0x03, 0x0A, 0x04 };
    CHECK(acpi_s5_from_aml(zero_one, sizeof(zero_one), &a, &b) && a == 0 && b == 1, "ZeroOp/OneOp elements");
    CHECK(acpi_s5_from_aml(pkglen2, sizeof(pkglen2), &a, &b) && a == 7 && b == 3, "two-byte PkgLength, word and dword");
    CHECK(acpi_s5_from_aml(rooted, sizeof(rooted), &a, &b) && a == 7 && b == 0, "root-prefixed name");
    CHECK(!acpi_s5_from_aml(ones, sizeof(ones), &a, &b), "OnesOp is not a SLP_TYP");
    CHECK(!acpi_s5_from_aml(too_big, sizeof(too_big), &a, &b), "SLP_TYP above 3 bits rejected");
    CHECK(!acpi_s5_from_aml(not_named, sizeof(not_named), &a, &b), "_S5_ without NameOp ignored");
    CHECK(!acpi_s5_from_aml(truncated, sizeof(truncated), &a, &b), "truncated element rejected");
    CHECK(!acpi_s5_from_aml(one_elem, sizeof(one_elem), &a, &b), "single-element package rejected");
    CHECK(acpi_s5_from_aml(decoy, sizeof(decoy), &a, &b) && a == 3 && b == 4, "skips a non-Name _S5_ reference");
    CHECK(!acpi_s5_from_aml(0, 10, &a, &b), "null AML rejected");
}

static void test_pm1_value(void) {
    CHECK(acpi_pm1_sleep_value(0x0001, 5) == 0x1401, "SLP_TYP 5 at bits 12:10, SCI_EN kept");
    CHECK(acpi_pm1_sleep_value(0x3C01, 0) == 0x0001, "old SLP_TYP and SLP_EN cleared");
    CHECK(acpi_pm1_sleep_value(0x8000, 7) == 0x9C00, "high bits preserved");
    CHECK(acpi_pm1_sleep_value(0x0000, 0x0F) == 0x1C00, "SLP_TYP masked to 3 bits");
}

static void test_rsdp_scan(void) {
    static unsigned char area[256];
    unsigned char *r = area + 0x50;
    memset(area, 0, sizeof(area));
    put_sig(area + 0x10, "RSD PTR ", 8);
    put_sig(r, "RSD PTR ", 8);
    r[15] = 0;
    r[8] = (unsigned char)(0x100u - acpi_checksum(r, 20));
    CHECK(acpi_rsdp_scan(area, sizeof(area)) == 0x50, "scan skips a bad-checksum decoy, finds the RSDP");
    CHECK(acpi_rsdp_scan(area, 0x60) == -1, "RSDP straddling the end is not reported");
    memset(area, 0, sizeof(area));
    put_sig(area + 0x48, "RSD PTR ", 8);
    area[0x48 + 15] = 0;
    area[0x48 + 8] = (unsigned char)(0x100u - acpi_checksum(area + 0x48, 20));
    CHECK(acpi_rsdp_scan(area, sizeof(area)) == -1, "unaligned RSDP is not found");
    CHECK(acpi_rsdp_valid(area + 0x48, 20) == 1, "but is valid in place");
    area[0x48 + 15] = 2;
    area[0x48 + 8] = 0;
    area[0x48 + 8] = (unsigned char)(0x100u - acpi_checksum(area + 0x48, 20));
    CHECK(acpi_rsdp_valid(area + 0x48, 20) == 0, "rev 2 RSDP needs 36 readable bytes");
}

int main(void) {
    test_full_parse();
    test_rsdt_fallbacks();
    test_table_rejects();
    test_madt_bounds();
    test_fadt_variants();
    test_aml();
    test_pm1_value();
    test_rsdp_scan();
    if (!failures) (void)printf("acpi: ok\n");
    return failures ? 1 : 0;
}
