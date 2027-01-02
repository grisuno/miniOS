#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cpu16.h"

static int failures;
static int builtin_calls;
static uint8_t builtin_vector;
static int io_out_port = -1;
static uint32_t io_out_value;
static uint32_t io_in_value = 0x5a;

#define CHECK(cond, name) do { \
    if (!(cond)) { \
        failures++; \
        fprintf(stderr, "FAIL: %s (line %d)\n", (name), __LINE__); \
    } \
} while (0)

static uint32_t test_io_in(void *ctx, uint16_t port, unsigned width) {
    (void)ctx;
    (void)port;
    (void)width;
    return io_in_value;
}

static void test_io_out(void *ctx, uint16_t port, unsigned width, uint32_t value) {
    (void)ctx;
    (void)width;
    io_out_port = (int)port;
    io_out_value = value;
}

static int test_builtin(cpu16_t *cpu, uint8_t vector) {
    builtin_calls++;
    builtin_vector = vector;
    if (vector == 0x20) {
        cpu->stopped = 1;
        return 1;
    }
    if (vector == 0x21) {
        unsigned ah = (cpu->r[0] >> 8) & 0xffu;
        if (ah == 0x4c) {
            cpu->stopped = 1;
            return 1;
        }
    }
    if (vector == 0x22) {
        cpu16_set_flags(cpu, cpu16_get_flags(cpu) | CPU16_FLAG_CF);
        cpu->r[0] = 0x1234u;
        return 0;
    }
    return 0;
}

static void put8(uint8_t *mem, uint32_t *pos, uint8_t value) {
    mem[*pos] = value;
    (*pos)++;
}

static void put16(uint8_t *mem, uint32_t *pos, uint16_t value) {
    put8(mem, pos, (uint8_t)(value & 0xffu));
    put8(mem, pos, (uint8_t)(value >> 8));
}

static void init_cpu(cpu16_t *cpu, uint8_t *mem) {
    cpu16_platform_t platform;
    unsigned i;
    memset(mem, 0, CPU16_MEMORY_SIZE);
    memset(&platform, 0, sizeof(platform));
    platform.io_in = test_io_in;
    platform.io_out = test_io_out;
    platform.builtin_int = test_builtin;
    cpu16_init(cpu, mem, CPU16_MEMORY_SIZE, platform);
    for (i = 0; i < CPU16_SENTINEL_COUNT; i++) {
        uint32_t off = (uint32_t)i * 4u;
        mem[off] = (uint8_t)((CPU16_SENTINEL_BASE + i) & 0xffu);
        mem[off + 1] = (uint8_t)((CPU16_SENTINEL_BASE + i) >> 8);
        mem[off + 2] = (uint8_t)(CPU16_SENTINEL_SEG & 0xffu);
        mem[off + 3] = (uint8_t)(CPU16_SENTINEL_SEG >> 8);
    }
    cpu->cs = 0;
    cpu->ds = 0;
    cpu->es = 0;
    cpu->ss = 0x4000;
    cpu->ip = 0x1000;
    cpu->r[CPU16_REG_SP] = 0xfffe;
    cpu->flags = 0x0202u;
    builtin_calls = 0;
    builtin_vector = 0;
    io_out_port = -1;
    io_out_value = 0;
}

int main(void) {
    uint8_t *mem = (uint8_t *)calloc(1, CPU16_MEMORY_SIZE);
    cpu16_t cpu;
    uint32_t pos;

    if (!mem) return 2;

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xb8); put16(mem, &pos, 0x1234);
    put8(mem, &pos, 0x05); put16(mem, &pos, 0x0101);
    put8(mem, &pos, 0x89); put8(mem, &pos, 0xc3);
    put8(mem, &pos, 0x53);
    put8(mem, &pos, 0x59);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "alu run stops at int21");
    CHECK((cpu.r[CPU16_REG_BX] & 0xffffu) == 0x1335u, "mov bx,ax");
    CHECK((cpu.r[CPU16_REG_CX] & 0xffffu) == 0x1335u, "push/pop cx");
    CHECK(builtin_calls == 1 && builtin_vector == 0x21, "int 21 sentinel");
    CHECK((cpu.r[CPU16_REG_SP] & 0xffffu) == 0xfff8u, "stack restored after pop");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xb0); put8(mem, &pos, 0x7f);
    put8(mem, &pos, 0x04); put8(mem, &pos, 0x01);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "flag run stops");
    CHECK((cpu.r[CPU16_REG_AX] & 0xffu) == 0x80u, "add al result");
    CHECK((cpu.flags & CPU16_FLAG_OF) != 0, "add overflow flag");
    CHECK((cpu.flags & CPU16_FLAG_SF) != 0, "add sign flag");
    CHECK((cpu.flags & CPU16_FLAG_CF) == 0, "add carry flag");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0x29); put8(mem, &pos, 0xc0);
    put8(mem, &pos, 0xf9);
    put8(mem, &pos, 0x15); put16(mem, &pos, 0);
    put8(mem, &pos, 0x89); put8(mem, &pos, 0xc3);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "adc run stops");
    CHECK((cpu.r[CPU16_REG_BX] & 0xffffu) == 1u, "stc/adc result");
    CHECK((cpu.flags & CPU16_FLAG_ZF) == 0, "adc clears zero");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xc7); put8(mem, &pos, 0x06);
    put16(mem, &pos, 0x2000); put16(mem, &pos, 0x1234);
    put8(mem, &pos, 0xbb); put16(mem, &pos, 0x2000);
    put8(mem, &pos, 0x8b); put8(mem, &pos, 0x07);
    put8(mem, &pos, 0x89); put8(mem, &pos, 0xc6);
    put8(mem, &pos, 0xc6); put8(mem, &pos, 0x47); put8(mem, &pos, 0x02);
    put8(mem, &pos, 0x7f);
    put8(mem, &pos, 0x8a); put8(mem, &pos, 0x4f); put8(mem, &pos, 0x02);
    put8(mem, &pos, 0x8d); put8(mem, &pos, 0x50); put8(mem, &pos, 0x04);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "addressing run");
    CHECK((cpu.r[CPU16_REG_SI] & 0xffffu) == 0x1234u, "mov ax,[bx]");
    CHECK((cpu.r[CPU16_REG_CX] & 0xffu) == 0x7fu, "mov cl,[bx+2]");
    CHECK((cpu.r[CPU16_REG_DX] & 0xffffu) == 0x3238u, "lea dx,[bx+si+4]");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xb8); put16(mem, &pos, 0);
    put8(mem, &pos, 0xe8); put16(mem, &pos, 0x000au);
    put8(mem, &pos, 0x89); put8(mem, &pos, 0xc3);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    pos = 0x1010;
    put8(mem, &pos, 0x40);
    put8(mem, &pos, 0xc3);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "call/ret run");
    CHECK((cpu.r[CPU16_REG_BX] & 0xffffu) == 1u, "call/ret inc ax");
    CHECK((cpu.r[CPU16_REG_SP] & 0xffffu) == 0xfff8u, "call/ret stack");

    init_cpu(&cpu, mem);
    mem[0x20000] = 'A'; mem[0x20001] = 'B'; mem[0x20002] = 'C';
    cpu.ds = 0x2000;
    cpu.es = 0x3000;
    cpu.r[CPU16_REG_CX] = 3;
    pos = 0x1000;
    put8(mem, &pos, 0xfc);
    put8(mem, &pos, 0xf3); put8(mem, &pos, 0xa4);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "rep movsb run");
    CHECK(mem[0x30000] == 'A' && mem[0x30001] == 'B' &&
          mem[0x30002] == 'C', "rep movsb copies");
    CHECK((cpu.r[CPU16_REG_SI] & 0xffffu) == 3 &&
          (cpu.r[CPU16_REG_DI] & 0xffffu) == 3,
          "rep movsb updates si/di");
    CHECK((cpu.r[CPU16_REG_CX] & 0xffffu) == 0,
          "rep movsb clears cx");

    init_cpu(&cpu, mem);
    mem[0x20000] = 'A';
    mem[0x30000] = 0xaa;
    cpu.ds = 0x2000;
    cpu.es = 0x3000;
    cpu.r[CPU16_REG_CX] = 1;
    pos = 0x1000;
    put8(mem, &pos, 0xfc);
    put8(mem, &pos, 0xf3); put8(mem, &pos, 0xa6);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "cmpsb run");
    CHECK((cpu.flags & CPU16_FLAG_ZF) == 0, "cmpsb unequal clears zf");
    CHECK((cpu.flags & CPU16_FLAG_CF) != 0, "cmpsb stops below");

    init_cpu(&cpu, mem);
    mem[0x80 * 4] = 0x00;
    mem[0x80 * 4 + 1] = 0x11;
    mem[0x80 * 4 + 2] = 0x00;
    mem[0x80 * 4 + 3] = 0x00;
    pos = 0x1000;
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x80);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    pos = 0x1100;
    put8(mem, &pos, 0xb0); put8(mem, &pos, 0x42);
    put8(mem, &pos, 0xcf);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "guest interrupt run");
    CHECK((cpu.r[CPU16_REG_AX] & 0xffu) == 0x42u, "iret guest handler");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xb0); put8(mem, &pos, 0x12);
    put8(mem, &pos, 0xe6); put8(mem, &pos, 0x60);
    put8(mem, &pos, 0xe4); put8(mem, &pos, 0x61);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "io run");
    CHECK(io_out_port == 0x60 && io_out_value == 0x12u, "io out");
    CHECK((cpu.r[CPU16_REG_AX] & 0xffu) == 0x5au, "io in");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xb8); put16(mem, &pos, 0xffff);
    put8(mem, &pos, 0x66); put8(mem, &pos, 0x98);
    put8(mem, &pos, 0x66); put8(mem, &pos, 0x99);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x20);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "32-bit run");
    CHECK(cpu.r[CPU16_REG_AX] == 0xffffffffu, "cwde");
    CHECK(cpu.r[CPU16_REG_DX] == 0xffffffffu, "cdq");

    init_cpu(&cpu, mem);
    mem[0x20000] = 'A';
    cpu.ds = 0x2000;
    cpu.es = 0x1000;
    cpu.r[CPU16_REG_CX] = 0x1234;
    pos = 0x1000;
    put8(mem, &pos, 0xac);
    put8(mem, &pos, 0xaa);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "lodsb/stosb run");
    CHECK((cpu.r[CPU16_REG_CX] & 0xffffu) == 0x1234u,
          "non-rep string preserves cx");
    CHECK((cpu.r[CPU16_REG_AX] & 0xffu) == 'A', "lodsb value");
    CHECK(mem[0x10000] == 'A', "stosb value");

    init_cpu(&cpu, mem);
    mem[0x30000] = 'X';
    mem[0x30001] = 'Y';
    mem[0x30002] = 0;
    cpu.es = 0x3000;
    cpu.r[CPU16_REG_AX] = 0;
    cpu.r[CPU16_REG_DI] = 0;
    cpu.r[CPU16_REG_CX] = 5;
    pos = 0x1000;
    put8(mem, &pos, 0xf2); put8(mem, &pos, 0xae);
    put8(mem, &pos, 0xb4); put8(mem, &pos, 0x4c);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x21);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "repne scasb run");
    CHECK((cpu.r[CPU16_REG_DI] & 0xffffu) == 3u, "scasb stops on equal");
    CHECK((cpu.r[CPU16_REG_CX] & 0xffffu) == 2u, "scasb updates cx");
    CHECK((cpu.flags & CPU16_FLAG_ZF) != 0, "scasb sets zf");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x22);
    put8(mem, &pos, 0xcd); put8(mem, &pos, 0x20);
    CHECK(cpu16_run(&cpu, 1000) == CPU16_STOPPED, "sentinel cf run");
    CHECK((cpu.flags & CPU16_FLAG_CF) != 0, "sentinel preserves cf");
    CHECK((cpu.r[CPU16_REG_AX] & 0xffffu) == 0x1234u,
          "sentinel writes ax");

    init_cpu(&cpu, mem);
    pos = 0x1000;
    put8(mem, &pos, 0xd8);
    CHECK(cpu16_step(&cpu) == CPU16_ERR_UNSUPPORTED, "unsupported opcode");
    CHECK(cpu.fault == 1, "fault set");

    free(mem);
    if (!failures) printf("cpu16: ok\n");
    return failures != 0;
}
