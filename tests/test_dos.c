#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dos.h"

static int failures;
static char output[256];
static unsigned output_len;

#define CHECK(cond, name) do { \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "FAIL: %s (line %d)\n", (name), __LINE__); \
    } \
} while (0)

static void cap_write(void *ctx, const uint8_t *data, unsigned len) {
    (void)ctx;
    while (len && output_len + 1 < sizeof(output)) {
        output[output_len++] = (char)*data++;
        len--;
    }
    output[output_len] = 0;
}

static void put16(uint8_t *buf, uint32_t off, uint16_t value) {
    buf[off] = (uint8_t)(value & 0xffu);
    buf[off + 1] = (uint8_t)(value >> 8);
}

static void init_platform(dos_platform_t *platform) {
    memset(platform, 0, sizeof(*platform));
    platform->console_write = cap_write;
}

typedef struct {
    const char *name;
    unsigned attrs;
    uint32_t size;
} fake_entry_t;

typedef struct {
    int pos;
    const fake_entry_t *entries;
    unsigned count;
} fake_find_t;

typedef struct {
    fake_find_t find[4];
    unsigned key_state;
} fake_fs_t;

static int fake_findfirst2(void *ctx, const char *pattern, char *name,
                           unsigned cap, unsigned *attrs, uint32_t *size,
                           long *handle);

static void set_fake_stream(fake_fs_t *fs, unsigned slot,
                            const fake_entry_t *entries, unsigned count) {
    fs->find[slot].entries = entries;
    fs->find[slot].count = count;
    fs->find[slot].pos = 0;
}

static int fake_findfirst2(void *ctx, const char *pattern, char *name,
                           unsigned cap, unsigned *attrs, uint32_t *size,
                           long *handle) {
    fake_fs_t *fs = (fake_fs_t *)ctx;
    unsigned i;
    (void)pattern;
    for (i = 0; i < 4; i++) {
        if (fs->find[i].entries && fs->find[i].pos == 0) {
            fs->find[i].pos = 1;
            snprintf(name, cap, "%s", fs->find[i].entries[0].name);
            *attrs = fs->find[i].entries[0].attrs;
            *size = fs->find[i].entries[0].size;
            *handle = (long)i + 1;
            return 0;
        }
    }
    return -1;
}

static int fake_findnext(void *ctx, long handle, char *name, unsigned cap,
                         unsigned *attrs, uint32_t *size) {
    fake_fs_t *fs = (fake_fs_t *)ctx;
    unsigned slot;
    if (handle <= 0 || handle > 4) return -1;
    slot = (unsigned)(handle - 1);
    if (!fs->find[slot].entries || fs->find[slot].pos >=
        (int)fs->find[slot].count)
        return -1;
    snprintf(name, cap, "%s", fs->find[slot].entries[fs->find[slot].pos].name);
    *attrs = fs->find[slot].entries[fs->find[slot].pos].attrs;
    *size = fs->find[slot].entries[fs->find[slot].pos].size;
    fs->find[slot].pos++;
    return 0;
}

static int fake_findclose(void *ctx, long handle) {
    fake_fs_t *fs = (fake_fs_t *)ctx;
    unsigned slot;
    if (handle <= 0 || handle > 4) return 0;
    slot = (unsigned)(handle - 1);
    fs->find[slot].pos = 0;
    return 0;
}

static int fake_getcwd(void *ctx, char *buf, unsigned cap) {
    (void)ctx;
    snprintf(buf, cap, "/AS/CFG");
    return 0;
}

static int fake_key(void *ctx, int wait, int *ch, unsigned *scan) {
    fake_fs_t *fs = (fake_fs_t *)ctx;
    (void)wait;
    if (fs->key_state == 0) {
        *ch = 0;
        *scan = 0x48u;
        fs->key_state = 1;
        return 0;
    }
    if (fs->key_state == 1) {
        *ch = 0x1bu;
        *scan = 0;
        fs->key_state = 2;
        return 0;
    }
    return -1;
}

static int call_int(dos_t *dos, uint8_t vector) {
    return dos->cpu.platform.builtin_int(&dos->cpu, vector);
}

static int carry(const dos_t *dos) {
    return (cpu16_get_flags(&dos->cpu) & CPU16_FLAG_CF) != 0;
}

int main(void) {
    uint8_t *mem = (uint8_t *)calloc(1, CPU16_MEMORY_SIZE);
    dos_t dos;
    dos_platform_t platform;
    uint8_t image[128];
    uint32_t p;
    if (!mem) return 2;

    memset(image, 0, sizeof(image));
    image[0] = 'M'; image[1] = 'Z';
    put16(image, 2, 20);
    put16(image, 4, 1);
    put16(image, 6, 1);
    put16(image, 8, 2);
    put16(image, 10, 0);
    put16(image, 12, 0);
    put16(image, 14, 0);
    put16(image, 16, 0xfffeu);
    put16(image, 20, 0);
    put16(image, 22, 0);
    put16(image, 24, 0x1c);
    put16(image, 28, 0x000e);
    put16(image, 30, 0x0000);
    image[0x20] = 0x0e;
    image[0x21] = 0x1f;
    image[0x22] = 0xba; image[0x23] = 0x10; image[0x24] = 0x00;
    image[0x25] = 0xb4; image[0x26] = 0x09;
    image[0x27] = 0xcd; image[0x28] = 0x21;
    image[0x29] = 0xb8; image[0x2a] = 0x00; image[0x2b] = 0x4c;
    image[0x2c] = 0xcd; image[0x2d] = 0x21;
    image[0x2e] = 0x01; image[0x2f] = 0x00;
    memcpy(image + 0x30, "Hello$", 6);
    p = 0x30 + 6;

    init_platform(&platform);
    output_len = 0;
    output[0] = 0;
    dos_init(&dos, mem, CPU16_MEMORY_SIZE, platform);
    CHECK(dos_load_mz(&dos, image, p, 0, NULL, NULL, 0) == 0, "mz loads");
    CHECK(dos_run(&dos, 100000) == 0, "mz runs");
    CHECK(dos.exit_code == 0, "mz exit code");
    CHECK(strcmp(output, "Hello") == 0, "mz console output");
    CHECK((mem[0x10100 + 0x0e] | (mem[0x10100 + 0x0f] << 8)) == 0x1011u,
          "mz relocation applied");
    CHECK(mem[0x10000 + 0x80] == 0, "psp tail empty");

    memset(image, 0, sizeof(image));
    p = 0;
    image[p++] = 0xba; image[p++] = 0x10; image[p++] = 0x01;
    image[p++] = 0x0e; image[p++] = 0x1f;
    image[p++] = 0xb4; image[p++] = 0x09;
    image[p++] = 0xcd; image[p++] = 0x21;
    image[p++] = 0xb8; image[p++] = 0x07; image[p++] = 0x4c;
    image[p++] = 0xcd; image[p++] = 0x21;
    memcpy(image + 0x10, "Com$", 4);
    p = 0x14;
    init_platform(&platform);
    output_len = 0;
    output[0] = 0;
    dos_init(&dos, mem, CPU16_MEMORY_SIZE, platform);
    CHECK(dos_load_com(&dos, image, p, 0, NULL, NULL, 0) == 0, "com loads");
    CHECK(dos_run(&dos, 100000) == 0, "com runs");
    CHECK(dos.exit_code == 7, "com exit code");
    CHECK(strcmp(output, "Com") == 0, "com console output");

    {
        fake_fs_t fs;
        fake_entry_t entries1[4] = {
            { "DIR1", 0x10u, 0u },
            { "FILE.TXT", 0u, 12345u },
            { "DIR2", 0x10u, 0u },
            { "OTHER.TXT", 0x20u, 7u }
        };
        fake_entry_t entries2[2] = {
            { "B1.TXT", 0u, 11u },
            { "B2.TXT", 0u, 22u }
        };
        dos_platform_t p2;
        uint16_t dta = 0x2200u;
        uint32_t base;
        memset(&fs, 0, sizeof(fs));
        init_platform(&p2);
        p2.file_getcwd = fake_getcwd;
        p2.file_findfirst = fake_findfirst2;
        p2.file_findnext = fake_findnext;
        p2.file_findclose = fake_findclose;
        p2.console_read_key = fake_key;
        p2.ctx = &fs;
        dos_init(&dos, mem, CPU16_MEMORY_SIZE, p2);
        dos.load_seg = DOS_LOAD_SEG;
        dos.psp_seg = DOS_PSP_SEG;
        set_fake_stream(&fs, 0, entries1, 4);

        base = (uint32_t)dta;
        cpu16_set_segment(&dos.cpu, CPU16_SEG_DS, 0);
        mem[base + 0x10] = 0x5au;
        mem[base + 0x2b] = 0xa5u;
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, dta);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x1a00u);
        (void)call_int(&dos, 0x21);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4e00u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_CX, 0);
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, 0);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "findfirst file succeeds");
        CHECK(mem[base + 0x1e + 8] == 0, "dta name terminated");
        CHECK(mem[base + 0x15] == 0, "dta attr file");
        CHECK((mem[base + 0x1a] | (mem[base + 0x1b] << 8) |
               (mem[base + 0x1c] << 16) | ((uint32_t)mem[base + 0x1d] << 24))
              == 12345u, "dta size");
        CHECK(mem[base + 0x10] == 0x5au, "dta reserved preserved");
        CHECK(mem[base + 0x2b] == 0xa5u, "dta bounded write");

        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4f00u);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "findnext skips directory");
        CHECK(mem[base + 0x1e] == 'O', "findnext second file");
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4f00u);
        (void)call_int(&dos, 0x21);
        CHECK(carry(&dos), "findnext end reports carry");

        set_fake_stream(&fs, 0, entries1, 4);
        set_fake_stream(&fs, 1, NULL, 0);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4e00u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_CX, 0x10u);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "findfirst with directory mask succeeds");
        CHECK(mem[base + 0x1e] == 'D' && mem[base + 0x1f] == 'I' &&
              mem[base + 0x20] == 'R', "directory returned with mask");
        CHECK(mem[base + 0x15] == 0x10u, "directory attr bit");

        set_fake_stream(&fs, 0, entries1, 4);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x1a00u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, dta);
        (void)call_int(&dos, 0x21);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4e00u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_CX, 0);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "nested outer findfirst");
        set_fake_stream(&fs, 1, entries2, 2);
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, 0x2400u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x1a00u);
        (void)call_int(&dos, 0x21);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4e00u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_CX, 0);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "nested inner findfirst");
        CHECK(mem[0x2400u + 0x1e] == 'B', "nested inner first name");
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, dta);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x1a00u);
        (void)call_int(&dos, 0x21);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4f00u);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "outer findnext after inner");
        CHECK(mem[base + 0x1e] == 'O', "outer findnext resumes");
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x1a00u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, 0x2400u);
        (void)call_int(&dos, 0x21);
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4f00u);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "inner findnext after outer");
        CHECK(mem[0x2400u + 0x1e] == 'B' && mem[0x2400u + 0x1f] == '2',
              "inner findnext resumes");
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4f00u);
        (void)call_int(&dos, 0x21);
        CHECK(carry(&dos), "inner findnext exhausted");

        mem[0x2600] = 0;
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0x4700u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_SI, 0x2600u);
        cpu16_set_register16(&dos.cpu, CPU16_REG_DX, 0);
        cpu16_set_segment(&dos.cpu, CPU16_SEG_DS, 0);
        cpu16_set_register16(&dos.cpu, CPU16_REG_CX, 0);
        (void)call_int(&dos, 0x21);
        CHECK(!carry(&dos), "getcwd succeeds");
        CHECK(strcmp((char *)mem + 0x2600, "\\AS\\CFG") == 0,
              "getcwd path without drive");

        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0);
        (void)call_int(&dos, 0x16);
        CHECK(cpu16_get_register16(&dos.cpu, CPU16_REG_AX) == 0x4800u,
              "extended key scan code");
        cpu16_set_register16(&dos.cpu, CPU16_REG_AX, 0);
        (void)call_int(&dos, 0x16);
        CHECK(cpu16_get_register16(&dos.cpu, CPU16_REG_AX) == 0x001bu,
              "ascii key clears high byte");
    }

    free(mem);
    if (!failures) printf("dos: ok\n");
    return failures != 0;
}
