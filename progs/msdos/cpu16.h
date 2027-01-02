#ifndef MSDOS_CPU16_H
#define MSDOS_CPU16_H

#include <stdint.h>

#define CPU16_MEMORY_SIZE (1024u * 1024u)
#define CPU16_ADDR_MASK 0x000fffffu
#define CPU16_SENTINEL_SEG 0xf000u
#define CPU16_SENTINEL_BASE 0x1000u
#define CPU16_SENTINEL_COUNT 256u

#define CPU16_FLAG_CF 0x0001u
#define CPU16_FLAG_PF 0x0004u
#define CPU16_FLAG_AF 0x0010u
#define CPU16_FLAG_ZF 0x0040u
#define CPU16_FLAG_SF 0x0080u
#define CPU16_FLAG_TF 0x0100u
#define CPU16_FLAG_IF 0x0200u
#define CPU16_FLAG_DF 0x0400u
#define CPU16_FLAG_OF 0x0800u

#define CPU16_REG_AX 0
#define CPU16_REG_CX 1
#define CPU16_REG_DX 2
#define CPU16_REG_BX 3
#define CPU16_REG_SP 4
#define CPU16_REG_BP 5
#define CPU16_REG_SI 6
#define CPU16_REG_DI 7

enum cpu16_segment {
    CPU16_SEG_ES = 0,
    CPU16_SEG_CS = 1,
    CPU16_SEG_SS = 2,
    CPU16_SEG_DS = 3,
    CPU16_SEG_FS = 4,
    CPU16_SEG_GS = 5
};

enum cpu16_error {
    CPU16_OK = 0,
    CPU16_STOPPED = 1,
    CPU16_ERR_UNSUPPORTED = -1,
    CPU16_ERR_MEMORY = -2,
    CPU16_ERR_INTERRUPT = -3,
    CPU16_ERR_BUDGET = -4
};

typedef struct cpu16 cpu16_t;

typedef struct cpu16_platform {
    void *ctx;
    uint32_t (*io_in)(void *ctx, uint16_t port, unsigned width);
    void (*io_out)(void *ctx, uint16_t port, unsigned width, uint32_t value);
    int (*builtin_int)(cpu16_t *cpu, uint8_t vector);
    int (*mem_read_hook)(void *ctx, uint32_t linear, uint8_t *value);
    int (*mem_write_hook)(void *ctx, uint32_t linear, uint8_t value);
    void (*trace)(void *ctx, const cpu16_t *cpu, uint16_t cs, uint16_t ip,
                  uint8_t opcode);
} cpu16_platform_t;

struct cpu16 {
    uint32_t r[8];
    uint16_t cs;
    uint16_t ds;
    uint16_t es;
    uint16_t ss;
    uint16_t fs;
    uint16_t gs;
    uint16_t ip;
    uint32_t flags;
    uint8_t *memory;
    uint32_t memory_size;
    uint32_t address_mask;
    cpu16_platform_t platform;
    int stopped;
    int halted;
    int fault;
    uint32_t fault_opcode;
    uint16_t fault_cs;
    uint16_t fault_ip;
    uint16_t instruction_ip;
    uint16_t instruction_cs;
    uint64_t instructions;
    uint64_t interrupts;
    unsigned seg_override;
    int seg_override_set;
    int address_size32;
    unsigned address_size;
};

void cpu16_init(cpu16_t *cpu, uint8_t *memory, uint32_t memory_size,
                cpu16_platform_t platform);
void cpu16_reset(cpu16_t *cpu);
void cpu16_set_register16(cpu16_t *cpu, unsigned reg, uint16_t value);
void cpu16_set_register32(cpu16_t *cpu, unsigned reg, uint32_t value);
uint16_t cpu16_get_register16(const cpu16_t *cpu, unsigned reg);
uint32_t cpu16_get_register32(const cpu16_t *cpu, unsigned reg);
uint16_t cpu16_get_segment(const cpu16_t *cpu, unsigned seg);
void cpu16_set_segment(cpu16_t *cpu, unsigned seg, uint16_t value);
void cpu16_set_flags(cpu16_t *cpu, uint32_t flags);
uint32_t cpu16_get_flags(const cpu16_t *cpu);
uint32_t cpu16_linear(const cpu16_t *cpu, uint16_t seg, uint16_t offset);
int cpu16_mem_read(const cpu16_t *cpu, uint32_t linear, void *buffer,
                   unsigned size);
int cpu16_mem_write(cpu16_t *cpu, uint32_t linear, const void *buffer,
                    unsigned size);
int cpu16_push16(cpu16_t *cpu, uint16_t value);
int cpu16_pop16(cpu16_t *cpu, uint16_t *value);
int cpu16_interrupt(cpu16_t *cpu, uint8_t vector);
int cpu16_step(cpu16_t *cpu);
int cpu16_run(cpu16_t *cpu, uint64_t instruction_budget);

#endif
