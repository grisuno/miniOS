/** Docstring: Host test for drivers/fdt.c (make test-fdt).
 *
 * Builds small device trees in memory, checks the lookups the AArch64 port
 * relies on, and then feeds every truncation and every single-byte corruption
 * of a valid blob: a reader of untrusted input may answer "not found", but it
 * must never read outside the blob (run under AddressSanitizer).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fdt.h"

#define CAP 1024
#define HEADER 40

static unsigned char st[CAP], strs[CAP];
static unsigned st_len, strs_len;
static int failures;

static void check(int ok, const char *what) {
    if (!ok) {
        failures++;
        printf("FAIL %s\n", what);
    }
}

static void be32(unsigned char *p, unsigned v) {
    p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v;
}

static void word(unsigned v) { be32(st + st_len, v); st_len += 4; }

static void bytes(const void *p, unsigned n) {
    memcpy(st + st_len, p, n);
    st_len += n;
    while (st_len & 3) st[st_len++] = 0;
}

static void node(const char *name) { word(1); bytes(name, strlen(name) + 1); }
static void end(void) { word(2); }

static void prop(const char *name, const void *v, unsigned n) {
    word(3);
    word(n);
    word(strs_len);
    strcpy((char *)strs + strs_len, name);
    strs_len += strlen(name) + 1;
    bytes(v, n);
}

static void prop_cells(const char *name, const unsigned *v, unsigned n) {
    unsigned char b[64];
    unsigned i;
    for (i = 0; i < n; i++) be32(b + i * 4, v[i]);
    prop(name, b, n * 4);
}

/** Docstring: Assemble the blob; the caller owns the exact-size buffer. */
static unsigned char *assemble(unsigned *total) {
    unsigned char *b;
    *total = HEADER + st_len + strs_len;
    b = calloc(1, *total);
    be32(b, 0xd00dfeed);
    be32(b + 4, *total);
    be32(b + 8, HEADER);
    be32(b + 12, HEADER + st_len);
    be32(b + 20, 17);
    be32(b + 24, 16);
    be32(b + 32, strs_len);
    be32(b + 36, st_len);
    memcpy(b + HEADER, st, st_len);
    memcpy(b + HEADER + st_len, strs, strs_len);
    return b;
}

static unsigned char *sample(unsigned *total) {
    static const unsigned two[] = { 2 }, one[] = { 1 };
    static const unsigned mem[] = { 0, 0x40000000, 1, 0 };
    static const unsigned gic[] = { 0, 0x8000000, 0, 0x10000, 0, 0x8010000, 0, 0x20000 };
    static const unsigned v0[] = { 0, 0xa000000, 0, 0x200 }, v1[] = { 0, 0xa000200, 0, 0x200 };
    static const unsigned child[] = { 0x1234, 0x10 };
    st_len = strs_len = 0;
    node("");
    prop_cells("#address-cells", two, 1);
    prop_cells("#size-cells", two, 1);
    node("cpus"); prop_cells("timebase-frequency", (const unsigned[]){ 10000000u }, 1); end();
    node("chosen"); prop("bootargs", "quiet a=b", 10); end();
    node("memory@40000000"); prop("device_type", "memory", 7); prop_cells("reg", mem, 4); end();
    node("intc"); prop("compatible", "x,y\0arm,cortex-a15-gic", 23); prop_cells("reg", gic, 8); end();
    node("v@0"); prop("compatible", "virtio,mmio", 12); prop_cells("reg", v0, 4); end();
    node("v@1"); prop("compatible", "virtio,mmio", 12); prop_cells("reg", v1, 4); end();
    node("bus");
    prop_cells("#address-cells", one, 1);
    prop_cells("#size-cells", one, 1);
    node("dev"); prop("compatible", "acme,child", 11); prop_cells("reg", child, 2); end();
    end();
    end();
    word(9);
    return assemble(total);
}

/** Docstring: Every lookup on a blob; results are irrelevant, reads are not. */
static void exercise(const unsigned char *b) {
    unsigned long base, size;
    char args[8];
    unsigned cell = 0;
    (void)fdt_find_memory(b, 0, &base, &size);
    (void)fdt_find_compatible(b, "virtio,mmio", 1, 0, &base, &size);
    (void)fdt_find_compatible(b, "arm,cortex-a15-gic", 0, 1, &base, &size);
    (void)fdt_bootargs(b, args, sizeof(args));
    (void)fdt_first_cell(b, "timebase-frequency", &cell);
}

int main(void) {
    unsigned total, i, v;
    unsigned long base = 0, size = 0;
    char args[32];
    unsigned cell = 0;
    unsigned char *b = sample(&total);
    check(fdt_check(b) == total, "valid header");
    check(fdt_find_memory(b, 0, &base, &size) && base == 0x40000000UL && size == 0x100000000UL, "memory");
    check(!fdt_find_memory(b, 1, &base, &size), "one memory bank");
    check(fdt_find_compatible(b, "arm,cortex-a15-gic", 0, 1, &base, &size) && base == 0x8010000UL, "second region, second name");
    check(fdt_find_compatible(b, "virtio,mmio", 0, 0, &base, &size) && base == 0xa000000UL, "first match");
    check(fdt_find_compatible(b, "virtio,mmio", 1, 0, &base, &size) && base == 0xa000200UL, "second match");
    check(!fdt_find_compatible(b, "virtio,mmio", 2, 0, &base, &size), "no third match");
    check(!fdt_find_compatible(b, "virtio", 0, 0, &base, &size), "prefix is not a match");
    check(fdt_find_compatible(b, "acme,child", 0, 0, &base, &size) && base == 0x1234 && size == 0x10, "parent cell counts");
    check(fdt_bootargs(b, args, sizeof(args)) == 9 && strcmp(args, "quiet a=b") == 0, "bootargs");
    check(fdt_first_cell(b, "timebase-frequency", &cell) == 1 && cell == 10000000u, "a number anywhere");
    check(fdt_first_cell(b, "bootargs", &cell) == 0 && fdt_first_cell(b, "absent", &cell) == 0, "no such number");
    check(fdt_bootargs(b, args, 4) == 3 && strcmp(args, "qui") == 0, "bootargs truncated");
    check(!fdt_check(0), "null blob");
    for (i = HEADER; i < total; i++) {
        unsigned char *cut = malloc(i);
        memcpy(cut, b, i);
        be32(cut + 4, i);
        exercise(cut);
        free(cut);
    }
    for (i = 8; i < total; i++)
        for (v = 0; v < 4; v++) {
            unsigned char old = b[i];
            b[i] = (unsigned char)(v == 0 ? 0xFF : v == 1 ? 0 : v == 2 ? old + 1 : old ^ 0x80);
            exercise(b);
            b[i] = old;
        }
    free(b);
    printf("fdt: %s\n", failures ? "FAIL" : "ok");
    return failures != 0;
}
