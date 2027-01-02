/** Docstring: Portable 16-bit real-mode x86 CPU interpreter used by DOS programs. */
#include "cpu16.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    int is_reg;
    unsigned reg;
    unsigned bits;
    uint32_t offset;
    uint32_t linear;
} cpu16_ea_t;

enum {
    ALU_ADD = 0,
    ALU_OR = 1,
    ALU_ADC = 2,
    ALU_SBB = 3,
    ALU_AND = 4,
    ALU_SUB = 5,
    ALU_XOR = 6,
    ALU_CMP = 7
};

static uint32_t mask_bits(unsigned bits) {
    if (bits == 8) return 0xffu;
    if (bits == 16) return 0xffffu;
    return 0xffffffffu;
}

static unsigned sign_bit(unsigned bits) {
    return 1u << (bits - 1);
}

static int parity8(uint32_t value) {
    uint8_t v = (uint8_t)(value & 0xffu);
    unsigned count = 0;
    while (v) {
        count += v & 1u;
        v >>= 1;
    }
    return (count & 1u) == 0;
}

static void cpu16_fault(cpu16_t *cpu, uint32_t opcode) {
    cpu->fault = 1;
    cpu->fault_opcode = opcode;
    cpu->fault_cs = cpu->instruction_cs;
    cpu->fault_ip = cpu->instruction_ip;
}

static uint8_t mem_read8(const cpu16_t *cpu, uint32_t linear) {
    uint8_t value = 0;
    linear &= cpu->address_mask;
    if (linear >= cpu->memory_size) return 0;
    if (cpu->platform.mem_read_hook &&
        linear >= 0x000a0000u && linear < 0x000b0000u &&
        cpu->platform.mem_read_hook(cpu->platform.ctx, linear, &value))
        return value;
    return cpu->memory[linear];
}

static void mem_write8(cpu16_t *cpu, uint32_t linear, uint8_t value) {
    linear &= cpu->address_mask;
    if (linear >= cpu->memory_size) return;
    if (cpu->platform.mem_write_hook &&
        linear >= 0x000a0000u && linear < 0x000b0000u &&
        cpu->platform.mem_write_hook(cpu->platform.ctx, linear, value))
        return;
    cpu->memory[linear] = value;
}

static uint16_t mem_read16(const cpu16_t *cpu, uint32_t linear) {
    return (uint16_t)mem_read8(cpu, linear) |
           (uint16_t)((uint16_t)mem_read8(cpu, linear + 1u) << 8);
}

static uint32_t mem_read32(const cpu16_t *cpu, uint32_t linear) {
    return (uint32_t)mem_read8(cpu, linear) |
           ((uint32_t)mem_read8(cpu, linear + 1u) << 8) |
           ((uint32_t)mem_read8(cpu, linear + 2u) << 16) |
           ((uint32_t)mem_read8(cpu, linear + 3u) << 24);
}

static void mem_write16(cpu16_t *cpu, uint32_t linear, uint16_t value) {
    mem_write8(cpu, linear, (uint8_t)(value & 0xffu));
    mem_write8(cpu, linear + 1u, (uint8_t)(value >> 8));
}

static void mem_write32(cpu16_t *cpu, uint32_t linear, uint32_t value) {
    mem_write8(cpu, linear, (uint8_t)(value & 0xffu));
    mem_write8(cpu, linear + 1u, (uint8_t)((value >> 8) & 0xffu));
    mem_write8(cpu, linear + 2u, (uint8_t)((value >> 16) & 0xffu));
    mem_write8(cpu, linear + 3u, (uint8_t)((value >> 24) & 0xffu));
}

uint32_t cpu16_linear(const cpu16_t *cpu, uint16_t seg, uint16_t offset) {
    return (((uint32_t)seg << 4) + (uint32_t)offset) & cpu->address_mask;
}

int cpu16_mem_read(const cpu16_t *cpu, uint32_t linear, void *buffer,
                   unsigned size) {
    uint8_t *out = (uint8_t *)buffer;
    unsigned i;
    for (i = 0; i < size; i++) out[i] = mem_read8(cpu, linear + i);
    return 0;
}

int cpu16_mem_write(cpu16_t *cpu, uint32_t linear, const void *buffer,
                    unsigned size) {
    const uint8_t *in = (const uint8_t *)buffer;
    unsigned i;
    for (i = 0; i < size; i++) mem_write8(cpu, linear + i, in[i]);
    return 0;
}

static uint32_t get_reg(const cpu16_t *cpu, unsigned index, unsigned bits) {
    unsigned base = index & 7u;
    if (bits == 8) {
        if (base < 4u) return cpu->r[base] & 0xffu;
        return (cpu->r[base - 4u] >> 8) & 0xffu;
    }
    if (bits == 16) return cpu->r[base] & 0xffffu;
    return cpu->r[base];
}

static void set_reg(cpu16_t *cpu, unsigned index, unsigned bits, uint32_t value) {
    unsigned base = index & 7u;
    if (bits == 8) {
        if (base < 4u) cpu->r[base] = (cpu->r[base] & ~0xffu) | (value & 0xffu);
        else cpu->r[base - 4u] =
            (cpu->r[base - 4u] & ~0xff00u) | ((value & 0xffu) << 8);
        return;
    }
    if (bits == 16) {
        cpu->r[base] = (cpu->r[base] & ~0xffffu) | (value & 0xffffu);
        return;
    }
    cpu->r[base] = value;
}

uint16_t cpu16_get_register16(const cpu16_t *cpu, unsigned reg) {
    return (uint16_t)(cpu->r[reg & 7u] & 0xffffu);
}

uint32_t cpu16_get_register32(const cpu16_t *cpu, unsigned reg) {
    return cpu->r[reg & 7u];
}

void cpu16_set_register16(cpu16_t *cpu, unsigned reg, uint16_t value) {
    set_reg(cpu, reg, 16, value);
}

void cpu16_set_register32(cpu16_t *cpu, unsigned reg, uint32_t value) {
    set_reg(cpu, reg, 32, value);
}

uint16_t cpu16_get_segment(const cpu16_t *cpu, unsigned seg) {
    switch (seg & 7u) {
        case CPU16_SEG_ES: return cpu->es;
        case CPU16_SEG_CS: return cpu->cs;
        case CPU16_SEG_SS: return cpu->ss;
        case CPU16_SEG_DS: return cpu->ds;
        case CPU16_SEG_FS: return cpu->fs;
        case CPU16_SEG_GS: return cpu->gs;
        default: return 0;
    }
}

void cpu16_set_segment(cpu16_t *cpu, unsigned seg, uint16_t value) {
    switch (seg & 7u) {
        case CPU16_SEG_ES: cpu->es = value; break;
        case CPU16_SEG_CS: cpu->cs = value; break;
        case CPU16_SEG_SS: cpu->ss = value; break;
        case CPU16_SEG_DS: cpu->ds = value; break;
        case CPU16_SEG_FS: cpu->fs = value; break;
        case CPU16_SEG_GS: cpu->gs = value; break;
        default: break;
    }
}

void cpu16_set_flags(cpu16_t *cpu, uint32_t flags) {
    cpu->flags = (flags & 0xffffu) | 0x0002u;
}

uint32_t cpu16_get_flags(const cpu16_t *cpu) {
    return cpu->flags;
}

static int flag_get(const cpu16_t *cpu, uint32_t mask) {
    return (cpu->flags & mask) != 0;
}

static void flag_set(cpu16_t *cpu, uint32_t mask, int value) {
    if (value) cpu->flags |= mask;
    else cpu->flags &= ~mask;
}

static void flags_szp(cpu16_t *cpu, unsigned bits, uint32_t result) {
    uint32_t mask = mask_bits(bits);
    uint32_t value = result & mask;
    flag_set(cpu, CPU16_FLAG_ZF, value == 0);
    flag_set(cpu, CPU16_FLAG_SF, (value & sign_bit(bits)) != 0);
    flag_set(cpu, CPU16_FLAG_PF, parity8(value));
}

static uint32_t alu_core(cpu16_t *cpu, unsigned op, unsigned bits, uint32_t a,
                         uint32_t b) {
    uint32_t mask = mask_bits(bits);
    uint32_t sa = a & mask;
    uint32_t sb = b & mask;
    uint32_t carry = (op == ALU_ADC || op == ALU_SBB) &&
                     flag_get(cpu, CPU16_FLAG_CF);
    uint64_t full;
    uint32_t result;
    int cf = 0;
    int of = 0;
    int af = 0;

    if (op == ALU_ADD || op == ALU_ADC) {
        full = (uint64_t)sa + (uint64_t)sb + (uint64_t)carry;
        result = (uint32_t)(full & mask);
        cf = bits < 32 ? ((full >> bits) & 1u) != 0 : (full > 0xffffffffu);
        of = (((~(sa ^ sb)) & (sa ^ result) & sign_bit(bits)) != 0);
        af = ((sa ^ sb ^ result) & 0x10u) != 0;
    } else if (op == ALU_SUB || op == ALU_SBB || op == ALU_CMP) {
        uint64_t right = (uint64_t)sb + (uint64_t)carry;
        cf = (uint64_t)sa < right;
        result = (uint32_t)(((uint64_t)sa - right) & mask);
        of = (((sa ^ sb) & (sa ^ result) & sign_bit(bits)) != 0);
        af = ((sa ^ sb ^ result) & 0x10u) != 0;
    } else {
        if (op == ALU_OR) result = sa | sb;
        else if (op == ALU_AND) result = sa & sb;
        else result = sa ^ sb;
        cf = 0;
        of = 0;
        af = 0;
    }
    if (op == ALU_OR || op == ALU_AND || op == ALU_XOR) {
        flag_set(cpu, CPU16_FLAG_CF, 0);
        flag_set(cpu, CPU16_FLAG_OF, 0);
        flag_set(cpu, CPU16_FLAG_AF, 0);
    } else {
        flag_set(cpu, CPU16_FLAG_CF, cf);
        flag_set(cpu, CPU16_FLAG_OF, of);
        flag_set(cpu, CPU16_FLAG_AF, af);
    }
    flags_szp(cpu, bits, result);
    return result;
}

static uint32_t incdec_core(cpu16_t *cpu, unsigned bits, uint32_t value,
                            int decrement) {
    int old_cf = flag_get(cpu, CPU16_FLAG_CF);
    uint32_t result = alu_core(cpu, decrement ? ALU_SUB : ALU_ADD, bits,
                               value, 1u);
    flag_set(cpu, CPU16_FLAG_CF, old_cf);
    return result;
}

static uint32_t logic_not(uint32_t value, unsigned bits) {
    return (~value) & mask_bits(bits);
}

static int32_t signed_value(uint32_t value, unsigned bits) {
    uint32_t mask = mask_bits(bits);
    uint32_t sign = sign_bit(bits);
    value &= mask;
    if (value & sign) return (int32_t)(value - (1u << bits));
    return (int32_t)value;
}

static uint32_t sign_extend(uint32_t value, unsigned from_bits, unsigned to_bits) {
    uint32_t mask = mask_bits(from_bits);
    uint32_t sign = sign_bit(from_bits);
    value &= mask;
    if (value & sign) value |= ~mask;
    return value & mask_bits(to_bits);
}

static uint32_t shift_core(cpu16_t *cpu, unsigned op, unsigned bits,
                           uint32_t value, unsigned count) {
    uint32_t mask = mask_bits(bits);
    uint32_t result = value & mask;
    int cf;
    int old_cf;
    unsigned i;

    if (count == 0) return result;
    count &= 0x1fu;
    if (count == 0) return result;
    old_cf = flag_get(cpu, CPU16_FLAG_CF);
    cf = old_cf;

    if (op == 4 || op == 6) {
        for (i = 0; i < count; i++) {
            cf = (result & sign_bit(bits)) != 0;
            result = (result << 1) & mask;
        }
        flag_set(cpu, CPU16_FLAG_CF, cf);
        if (count == 1)
            flag_set(cpu, CPU16_FLAG_OF,
                     ((result & sign_bit(bits)) != 0) != (cf != 0));
        flags_szp(cpu, bits, result);
    } else if (op == 5) {
        uint32_t original = result;
        for (i = 0; i < count; i++) {
            cf = (result & 1u) != 0;
            result >>= 1;
        }
        flag_set(cpu, CPU16_FLAG_CF, cf);
        if (count == 1)
            flag_set(cpu, CPU16_FLAG_OF,
                     (original & sign_bit(bits)) != 0);
        flags_szp(cpu, bits, result);
    } else if (op == 7) {
        uint32_t sign = sign_bit(bits);
        for (i = 0; i < count; i++) {
            cf = (result & 1u) != 0;
            result >>= 1;
            if (result & sign) result |= sign;
        }
        flag_set(cpu, CPU16_FLAG_CF, cf);
        if (count == 1) flag_set(cpu, CPU16_FLAG_OF, 0);
        flags_szp(cpu, bits, result);
    } else if (op == 0) {
        for (i = 0; i < count; i++) {
            cf = (result & sign_bit(bits)) != 0;
            result = ((result << 1) | (cf ? 1u : 0u)) & mask;
        }
        flag_set(cpu, CPU16_FLAG_CF, (result & 1u) != 0);
        if (count == 1)
            flag_set(cpu, CPU16_FLAG_OF,
                     ((result & sign_bit(bits)) != 0) != cf);
    } else if (op == 1) {
        for (i = 0; i < count; i++) {
            cf = (result & 1u) != 0;
            result = (result >> 1) | (cf ? sign_bit(bits) : 0u);
        }
        flag_set(cpu, CPU16_FLAG_CF, (result & sign_bit(bits)) != 0);
        if (count == 1) {
            int msb = (result & sign_bit(bits)) != 0;
            int next = (result & (sign_bit(bits) >> 1)) != 0;
            flag_set(cpu, CPU16_FLAG_OF, msb != next);
        }
    } else if (op == 2) {
        for (i = 0; i < count; i++) {
            int new_cf = (result & sign_bit(bits)) != 0;
            result = ((result << 1) | (cf ? 1u : 0u)) & mask;
            cf = new_cf;
        }
        flag_set(cpu, CPU16_FLAG_CF, cf);
        if (count == 1)
            flag_set(cpu, CPU16_FLAG_OF,
                     ((result & sign_bit(bits)) != 0) != (cf != 0));
    } else {
        for (i = 0; i < count; i++) {
            int new_cf = (result & 1u) != 0;
            result = (result >> 1) | (cf ? sign_bit(bits) : 0u);
            cf = new_cf;
        }
        flag_set(cpu, CPU16_FLAG_CF, cf);
        if (count == 1) {
            int msb = (result & sign_bit(bits)) != 0;
            int next = (result & (sign_bit(bits) >> 1)) != 0;
            flag_set(cpu, CPU16_FLAG_OF, msb != next);
        }
    }
    return result;
}

static uint32_t fetch8(cpu16_t *cpu) {
    uint32_t linear = cpu16_linear(cpu, cpu->cs, cpu->ip);
    uint8_t value = mem_read8(cpu, linear);
    cpu->ip = (uint16_t)(cpu->ip + 1u);
    return value;
}

static uint32_t fetch16(cpu16_t *cpu) {
    uint32_t lo = fetch8(cpu);
    uint32_t hi = fetch8(cpu);
    return lo | (hi << 8);
}

static uint32_t fetch32(cpu16_t *cpu) {
    uint32_t lo = fetch16(cpu);
    uint32_t hi = fetch16(cpu);
    return lo | (hi << 16);
}

static void cpu16_push(cpu16_t *cpu, unsigned bits, uint32_t value) {
    uint32_t sp = get_reg(cpu, CPU16_REG_SP, 16);
    if (bits == 32) {
        sp = (sp - 4u) & 0xffffu;
        set_reg(cpu, CPU16_REG_SP, 16, sp);
        mem_write32(cpu, cpu16_linear(cpu, cpu->ss, (uint16_t)sp), value);
    } else {
        sp = (sp - 2u) & 0xffffu;
        set_reg(cpu, CPU16_REG_SP, 16, sp);
        mem_write16(cpu, cpu16_linear(cpu, cpu->ss, (uint16_t)sp),
                    (uint16_t)value);
    }
}

static uint32_t cpu16_pop(cpu16_t *cpu, unsigned bits) {
    uint32_t sp = get_reg(cpu, CPU16_REG_SP, 16);
    uint32_t value;
    if (bits == 32) {
        value = mem_read32(cpu, cpu16_linear(cpu, cpu->ss, (uint16_t)sp));
        sp = (sp + 4u) & 0xffffu;
    } else {
        value = mem_read16(cpu, cpu16_linear(cpu, cpu->ss, (uint16_t)sp));
        sp = (sp + 2u) & 0xffffu;
    }
    set_reg(cpu, CPU16_REG_SP, 16, sp);
    return value;
}

int cpu16_push16(cpu16_t *cpu, uint16_t value) {
    cpu16_push(cpu, 16, value);
    return 0;
}

int cpu16_pop16(cpu16_t *cpu, uint16_t *value) {
    if (value) *value = (uint16_t)cpu16_pop(cpu, 16);
    else (void)cpu16_pop(cpu, 16);
    return 0;
}

static uint32_t io_read(cpu16_t *cpu, uint16_t port, unsigned bits) {
    unsigned width = bits / 8u;
    if (cpu->platform.io_in)
        return cpu->platform.io_in(cpu->platform.ctx, port, width);
    if (width == 1) return 0xffu;
    if (width == 2) return 0xffffu;
    return 0xffffffffu;
}

static void io_write(cpu16_t *cpu, uint16_t port, unsigned bits, uint32_t value) {
    unsigned width = bits / 8u;
    if (cpu->platform.io_out)
        cpu->platform.io_out(cpu->platform.ctx, port, width, value);
}

static uint32_t rm_read(cpu16_t *cpu, const cpu16_ea_t *ea, unsigned bits) {
    if (ea->is_reg) return get_reg(cpu, ea->reg, bits);
    if (bits == 8) return mem_read8(cpu, ea->linear);
    if (bits == 16) return mem_read16(cpu, ea->linear);
    return mem_read32(cpu, ea->linear);
}

static void rm_write(cpu16_t *cpu, const cpu16_ea_t *ea, unsigned bits,
                     uint32_t value) {
    if (ea->is_reg) {
        set_reg(cpu, ea->reg, bits, value);
        return;
    }
    if (bits == 8) mem_write8(cpu, ea->linear, (uint8_t)value);
    else if (bits == 16) mem_write16(cpu, ea->linear, (uint16_t)value);
    else mem_write32(cpu, ea->linear, value);
}

static int decode_modrm(cpu16_t *cpu, unsigned bits, int address32,
                        cpu16_ea_t *ea, unsigned *reg_field) {
    uint8_t modrm = (uint8_t)fetch8(cpu);
    unsigned mod = modrm >> 6;
    unsigned reg = (modrm >> 3) & 7u;
    unsigned rm = modrm & 7u;
    uint32_t offset = 0;
    unsigned seg_index;
    int use_ss = 0;
    unsigned i;

    if (reg_field) *reg_field = reg;
    ea->bits = bits;
    ea->is_reg = 0;
    ea->reg = 0;
    ea->offset = 0;
    ea->linear = 0;
    if (mod == 3) {
        ea->is_reg = 1;
        ea->reg = rm;
        return 0;
    }

    if (!address32) {
        uint16_t base = 0;
        switch (rm) {
            case 0: base = (uint16_t)(cpu16_get_register16(cpu, CPU16_REG_BX) +
                                      cpu16_get_register16(cpu, CPU16_REG_SI));
                    break;
            case 1: base = (uint16_t)(cpu16_get_register16(cpu, CPU16_REG_BX) +
                                      cpu16_get_register16(cpu, CPU16_REG_DI));
                    break;
            case 2: base = (uint16_t)(cpu16_get_register16(cpu, CPU16_REG_BP) +
                                      cpu16_get_register16(cpu, CPU16_REG_SI));
                    use_ss = 1;
                    break;
            case 3: base = (uint16_t)(cpu16_get_register16(cpu, CPU16_REG_BP) +
                                      cpu16_get_register16(cpu, CPU16_REG_DI));
                    use_ss = 1;
                    break;
            case 4: base = cpu16_get_register16(cpu, CPU16_REG_SI); break;
            case 5: base = cpu16_get_register16(cpu, CPU16_REG_DI); break;
            case 6: base = cpu16_get_register16(cpu, CPU16_REG_BP); use_ss = 1; break;
            default: base = cpu16_get_register16(cpu, CPU16_REG_BX); break;
        }
        if (mod == 0 && rm == 6) {
            offset = fetch16(cpu);
            use_ss = 0;
        } else {
            offset = base;
            if (mod == 1) offset += (uint32_t)(int32_t)(int8_t)fetch8(cpu);
            else if (mod == 2) offset += fetch16(cpu);
        }
        (void)i;
        seg_index = use_ss ? CPU16_SEG_SS : CPU16_SEG_DS;
        if (cpu->seg_override_set) seg_index = cpu->seg_override;
        ea->offset = offset & 0xffffu;
        ea->linear = cpu16_linear(cpu, cpu16_get_segment(cpu, seg_index),
                                  (uint16_t)ea->offset);
        return 0;
    }

    {
        uint32_t base = 0;
        unsigned base_index = 0;
        int have_base = 1;
        int index_present = 0;
        unsigned index_reg = 0;
        unsigned scale = 1;

        if (rm == 4) {
            uint8_t sib = (uint8_t)fetch8(cpu);
            scale = 1u << (sib >> 6);
            index_reg = (sib >> 3) & 7u;
            base_index = sib & 7u;
            index_present = index_reg != 4;
            if (base_index == 5 && mod == 0) {
                base = fetch32(cpu);
                have_base = 0;
            } else {
                base = cpu16_get_register32(cpu, base_index);
            }
        } else if (mod == 0 && rm == 5) {
            base = fetch32(cpu);
            have_base = 0;
        } else {
            base_index = rm;
            base = cpu16_get_register32(cpu, base_index);
        }
        if (mod == 1) offset = base + (uint32_t)(int32_t)(int8_t)fetch8(cpu);
        else if (mod == 2) offset = base + fetch32(cpu);
        else offset = base;

        if (have_base && (base_index == 4 || base_index == 5)) use_ss = 1;
        if (index_present) offset += cpu16_get_register32(cpu, index_reg) * scale;
        seg_index = use_ss ? CPU16_SEG_SS : CPU16_SEG_DS;
        if (cpu->seg_override_set) seg_index = cpu->seg_override;
        ea->offset = offset;
        ea->linear = ((((uint32_t)cpu16_get_segment(cpu, seg_index)) << 4) +
                      offset) & cpu->address_mask;
    }
    return 0;
}

static uint32_t fetch_imm(cpu16_t *cpu, unsigned bits) {
    if (bits == 8) return fetch8(cpu);
    if (bits == 16) return fetch16(cpu);
    return fetch32(cpu);
}

static int execute_alu(cpu16_t *cpu, unsigned op, unsigned bits,
                       uint32_t left, uint32_t right, int write_result,
                       const cpu16_ea_t *dest_ea) {
    uint32_t result = alu_core(cpu, op, bits, left, right);
    if (write_result && op != ALU_CMP && dest_ea != NULL)
        rm_write(cpu, dest_ea, bits, result);
    return 0;
}

static int conditional(cpu16_t *cpu, unsigned cc) {
    int cf = flag_get(cpu, CPU16_FLAG_CF);
    int zf = flag_get(cpu, CPU16_FLAG_ZF);
    int sf = flag_get(cpu, CPU16_FLAG_SF);
    int of = flag_get(cpu, CPU16_FLAG_OF);
    int pf = flag_get(cpu, CPU16_FLAG_PF);
    switch (cc & 0x0fu) {
        case 0x0: return of;
        case 0x1: return !of;
        case 0x2: return cf;
        case 0x3: return !cf;
        case 0x4: return zf;
        case 0x5: return !zf;
        case 0x6: return cf || zf;
        case 0x7: return !cf && !zf;
        case 0x8: return sf;
        case 0x9: return !sf;
        case 0xa: return pf;
        case 0xb: return !pf;
        case 0xc: return sf != of;
        case 0xd: return sf == of;
        case 0xe: return zf || (sf != of);
        default: return !zf && (sf == of);
    }
}

static void mul_operand(cpu16_t *cpu, unsigned bits, uint32_t source,
                        int signed_mul, int is_imul) {
    uint32_t mask = mask_bits(bits);
    if (bits == 8) {
        uint32_t a = cpu->r[0] & 0xffu;
        uint32_t b = source & 0xffu;
        uint32_t result;
        int overflow;
        if (signed_mul) {
            int32_t product = (int32_t)(int8_t)a * (int32_t)(int8_t)b;
            result = (uint32_t)product;
            overflow = product != (int16_t)product;
        } else {
            uint32_t product = a * b;
            result = product;
            overflow = (product >> 8) != 0;
        }
        cpu->r[0] = (cpu->r[0] & ~0xffffu) | (result & 0xffffu);
        flag_set(cpu, CPU16_FLAG_CF, overflow);
        flag_set(cpu, CPU16_FLAG_OF, overflow);
        (void)is_imul;
        return;
    }
    if (bits == 16) {
        uint32_t a = cpu->r[0] & 0xffffu;
        uint32_t b = source & 0xffffu;
        uint32_t result;
        int overflow;
        if (signed_mul) {
            int32_t product = (int32_t)(int16_t)a * (int32_t)(int16_t)b;
            result = (uint32_t)product;
            overflow = product != (int32_t)(int16_t)result;
        } else {
            uint32_t product = a * b;
            result = product;
            overflow = (product >> 16) != 0;
        }
        cpu->r[0] = (cpu->r[0] & ~0xffffu) | (result & 0xffffu);
        cpu->r[2] = (cpu->r[2] & ~0xffffu) | ((result >> 16) & 0xffffu);
        flag_set(cpu, CPU16_FLAG_CF, overflow);
        flag_set(cpu, CPU16_FLAG_OF, overflow);
        (void)mask;
        return;
    }
    {
        uint64_t a = cpu->r[0];
        uint64_t b = source;
        uint64_t product;
        int overflow;
        if (signed_mul) {
            int64_t sp = (int64_t)(int32_t)a * (int64_t)(int32_t)b;
            product = (uint64_t)sp;
            overflow = sp != (int64_t)(int32_t)product;
        } else {
            product = a * b;
            overflow = (product >> 32) != 0;
        }
        cpu->r[0] = (uint32_t)product;
        cpu->r[2] = (uint32_t)(product >> 32);
        flag_set(cpu, CPU16_FLAG_CF, overflow);
        flag_set(cpu, CPU16_FLAG_OF, overflow);
    }
}

static void div_operand(cpu16_t *cpu, unsigned bits, uint32_t source,
                        int signed_div) {
    if (bits == 8) {
        uint32_t dividend = cpu->r[0] & 0xffffu;
        uint32_t divisor = source & 0xffu;
        if (divisor == 0) { cpu16_fault(cpu, 0xf6); return; }
        if (signed_div) {
            int32_t num = (int16_t)dividend;
            int32_t den = (int8_t)divisor;
            int32_t q;
            int32_t r;
            if (den == 0 || num == INT32_MIN) { cpu16_fault(cpu, 0xf6); return; }
            q = num / den;
            r = num % den;
            if (q < -128 || q > 127) { cpu16_fault(cpu, 0xf6); return; }
            cpu->r[0] = (cpu->r[0] & ~0xffffu) |
                        ((uint8_t)q) | ((uint16_t)((uint8_t)r) << 8);
        } else {
            uint32_t q = dividend / divisor;
            uint32_t r = dividend % divisor;
            if (q > 0xffu) { cpu16_fault(cpu, 0xf6); return; }
            cpu->r[0] = (cpu->r[0] & ~0xffffu) | q | (r << 8);
        }
        return;
    }
    if (bits == 16) {
        uint32_t dividend = (cpu->r[0] & 0xffffu) | ((cpu->r[2] & 0xffffu) << 16);
        uint32_t divisor = source & 0xffffu;
        if (divisor == 0) { cpu16_fault(cpu, 0xf7); return; }
        if (signed_div) {
            int32_t num = (int32_t)dividend;
            int32_t den = (int16_t)divisor;
            int32_t q;
            int32_t r;
            if (den == 0) { cpu16_fault(cpu, 0xf7); return; }
            q = num / den;
            r = num % den;
            if (q < -32768 || q > 32767) { cpu16_fault(cpu, 0xf7); return; }
            cpu->r[0] = (cpu->r[0] & ~0xffffu) | ((uint16_t)q);
            cpu->r[2] = (cpu->r[2] & ~0xffffu) | ((uint16_t)r);
        } else {
            uint32_t q = dividend / divisor;
            uint32_t r = dividend % divisor;
            if (q > 0xffffu) { cpu16_fault(cpu, 0xf7); return; }
            cpu->r[0] = (cpu->r[0] & ~0xffffu) | q;
            cpu->r[2] = (cpu->r[2] & ~0xffffu) | r;
        }
        return;
    }
    {
        uint64_t dividend = ((uint64_t)cpu->r[2] << 32) | cpu->r[0];
        uint32_t divisor = source;
        if (divisor == 0) { cpu16_fault(cpu, 0xf7); return; }
        if (signed_div) {
            int64_t num = (int64_t)dividend;
            int64_t den = (int32_t)divisor;
            int64_t q;
            int64_t r;
            if (den == 0) { cpu16_fault(cpu, 0xf7); return; }
            if (num == INT64_MIN && den == -1) { cpu16_fault(cpu, 0xf7); return; }
            q = num / den;
            r = num % den;
            if (q < INT32_MIN || q > INT32_MAX) { cpu16_fault(cpu, 0xf7); return; }
            cpu->r[0] = (uint32_t)q;
            cpu->r[2] = (uint32_t)r;
        } else {
            uint64_t q = dividend / divisor;
            uint64_t r = dividend % divisor;
            if (q > 0xffffffffull) { cpu16_fault(cpu, 0xf7); return; }
            cpu->r[0] = (uint32_t)q;
            cpu->r[2] = (uint32_t)r;
        }
    }
}

static void imul_trunc(cpu16_t *cpu, unsigned bits, unsigned dst_reg,
                       uint32_t a, uint32_t b) {
    uint32_t mask = mask_bits(bits);
    int64_t product = (int64_t)signed_value(a, bits) *
                      (int64_t)signed_value(b, bits);
    uint32_t result = (uint32_t)product & mask;
    set_reg(cpu, dst_reg, bits, result);
    flag_set(cpu, CPU16_FLAG_CF, product != (int64_t)signed_value(result, bits));
    flag_set(cpu, CPU16_FLAG_OF, flag_get(cpu, CPU16_FLAG_CF));
}

static int string_repeat(cpu16_t *cpu, int rep_mode, unsigned bits,
                         int compare_mode, int scan_mode, int store_mode,
                         int load_mode) {
    int addr32 = cpu->address_size32;
    uint32_t count = addr32 ? cpu->r[1] : (cpu->r[1] & 0xffffu);
    int dec = flag_get(cpu, CPU16_FLAG_DF);
    unsigned bytes = bits / 8u;
    unsigned mask = mask_bits(bits);
    unsigned source_seg_index = cpu->seg_override_set ? cpu->seg_override
                                                       : CPU16_SEG_DS;
    uint16_t source_seg = cpu16_get_segment(cpu, source_seg_index);
    uint32_t time = 0;

    if (rep_mode != 0 && count == 0) return 0;
    do {
        uint32_t si = addr32 ? cpu->r[6] : (cpu->r[6] & 0xffffu);
        uint32_t di = addr32 ? cpu->r[7] : (cpu->r[7] & 0xffffu);
        uint32_t src_lin = (((uint32_t)source_seg << 4) + si) & cpu->address_mask;
        uint32_t dst_lin = (((uint32_t)cpu->es << 4) + di) & cpu->address_mask;
        uint32_t src_val = 0;
        uint32_t dst_val = 0;
        uint32_t acc;
        uint32_t step = dec ? (uint32_t)-(int32_t)bytes : bytes;
        int equal = 0;
        unsigned j;

        if (store_mode) {
            acc = get_reg(cpu, 0, bits == 8 ? 8 : bits);
            for (j = 0; j < bytes; j++)
                mem_write8(cpu, dst_lin + j, (uint8_t)(acc >> (8u * j)));
            if (addr32) cpu->r[7] += step;
            else set_reg(cpu, 7, 16, (uint16_t)(di + step));
        } else if (load_mode) {
            for (j = 0; j < bytes; j++)
                src_val |= (uint32_t)mem_read8(cpu, src_lin + j) << (8u * j);
            set_reg(cpu, 0, bits == 8 ? 8 : bits, src_val);
            if (addr32) cpu->r[6] += step;
            else set_reg(cpu, 6, 16, (uint16_t)(si + step));
        } else if (scan_mode) {
            for (j = 0; j < bytes; j++)
                dst_val |= (uint32_t)mem_read8(cpu, dst_lin + j) << (8u * j);
            acc = get_reg(cpu, 0, bits == 8 ? 8 : bits);
            (void)alu_core(cpu, ALU_CMP, bits, acc, dst_val);
            equal = ((acc & mask) == (dst_val & mask));
            if (addr32) cpu->r[7] += step;
            else set_reg(cpu, 7, 16, (uint16_t)(di + step));
        } else if (compare_mode) {
            for (j = 0; j < bytes; j++) {
                src_val |= (uint32_t)mem_read8(cpu, src_lin + j) << (8u * j);
                dst_val |= (uint32_t)mem_read8(cpu, dst_lin + j) << (8u * j);
            }
            (void)alu_core(cpu, ALU_CMP, bits, src_val, dst_val);
            equal = ((src_val & mask) == (dst_val & mask));
            if (addr32) {
                cpu->r[6] += step;
                cpu->r[7] += step;
            } else {
                set_reg(cpu, 6, 16, (uint16_t)(si + step));
                set_reg(cpu, 7, 16, (uint16_t)(di + step));
            }
        } else {
            for (j = 0; j < bytes; j++) {
                uint8_t value = mem_read8(cpu, src_lin + j);
                mem_write8(cpu, dst_lin + j, value);
            }
            if (addr32) {
                cpu->r[6] += step;
                cpu->r[7] += step;
            } else {
                set_reg(cpu, 6, 16, (uint16_t)(si + step));
                set_reg(cpu, 7, 16, (uint16_t)(di + step));
            }
        }
        if (rep_mode == 0) break;
        if (count > 0) count--;
        time++;
        if (compare_mode || scan_mode) {
            if (rep_mode == 0xf3 && !equal) break;
            if (rep_mode == 0xf2 && equal) break;
        }
    } while (count > 0 && time < 0x100000u);

    if (rep_mode != 0) {
        if (addr32) cpu->r[1] = count;
        else cpu->r[1] = (cpu->r[1] & ~0xffffu) | (count & 0xffffu);
    }
    return 0;
}

static int do_int(cpu16_t *cpu, uint8_t vector, uint16_t return_ip) {
    uint16_t new_ip;
    uint16_t new_cs;
    cpu16_push(cpu, 16, cpu->flags & 0xffffu);
    cpu16_push(cpu, 16, cpu->cs);
    cpu16_push(cpu, 16, return_ip);
    new_ip = mem_read16(cpu, (uint32_t)vector * 4u);
    new_cs = mem_read16(cpu, (uint32_t)vector * 4u + 2u);
    cpu->cs = new_cs;
    cpu->ip = new_ip;
    flag_set(cpu, CPU16_FLAG_IF, 0);
    flag_set(cpu, CPU16_FLAG_TF, 0);
    cpu->interrupts++;
    return 0;
}

int cpu16_interrupt(cpu16_t *cpu, uint8_t vector) {
    return do_int(cpu, vector, cpu->ip);
}

static void do_iret(cpu16_t *cpu) {
    uint16_t new_ip = (uint16_t)cpu16_pop(cpu, 16);
    uint16_t new_cs = (uint16_t)cpu16_pop(cpu, 16);
    uint16_t new_flags = (uint16_t)cpu16_pop(cpu, 16);
    cpu->ip = new_ip;
    cpu->cs = new_cs;
    cpu16_set_flags(cpu, new_flags);
}

static int handle_0f(cpu16_t *cpu, unsigned opsize, int address_size32,
                     uint16_t insn_ip) {
    uint8_t op = (uint8_t)fetch8(cpu);
    unsigned bits = opsize;
    cpu16_ea_t ea;
    unsigned reg;
    if (op >= 0x80 && op <= 0x8f) {
        uint16_t target = (uint16_t)(cpu->ip + (int16_t)fetch16(cpu));
        if (conditional(cpu, op & 0x0f)) cpu->ip = target;
        return 0;
    }
    if (op == 0xaf) {
        decode_modrm(cpu, bits, address_size32, &ea, &reg);
        uint32_t src = rm_read(cpu, &ea, bits);
        imul_trunc(cpu, bits, reg, get_reg(cpu, reg, bits), src);
        return 0;
    }
    if (op == 0xb6 || op == 0xb7 || op == 0xbe || op == 0xbf) {
        unsigned src_bits = (op == 0xb6 || op == 0xbe) ? 8 : 16;
        decode_modrm(cpu, src_bits, address_size32, &ea, &reg);
        uint32_t value = rm_read(cpu, &ea, src_bits);
        if (op == 0xbe || op == 0xbf)
            value = sign_extend(value, src_bits, bits);
        set_reg(cpu, reg, bits, value);
        return 0;
    }
    (void)insn_ip;
    cpu16_fault(cpu, 0x0f00u | op);
    return CPU16_ERR_UNSUPPORTED;
}

static int step_instruction(cpu16_t *cpu) {
    uint16_t insn_ip = cpu->ip;
    uint16_t insn_cs = cpu->cs;
    uint32_t opcode;
    unsigned opsize = 16;
    unsigned addr_bits = 16;
    unsigned seg_override = 0;
    int seg_override_set = 0;
    int rep_mode = 0;
    int address_size32 = 0;
    int prefix;
    uint32_t original_opcode;
    cpu16_ea_t ea;
    unsigned reg;
    unsigned bits;
    uint32_t a, b, imm, result;
    uint16_t tmp16;

    cpu->instruction_ip = insn_ip;
    cpu->instruction_cs = insn_cs;
    cpu->seg_override = 0;
    cpu->seg_override_set = 0;
    cpu->address_size32 = 0;
    cpu->address_size = 16;

    opcode = fetch8(cpu);
    prefix = 1;
    while (prefix) {
        prefix = 0;
        switch (opcode) {
            case 0x26: seg_override = CPU16_SEG_ES; seg_override_set = 1; prefix = 1; break;
            case 0x2e: seg_override = CPU16_SEG_CS; seg_override_set = 1; prefix = 1; break;
            case 0x36: seg_override = CPU16_SEG_SS; seg_override_set = 1; prefix = 1; break;
            case 0x3e: seg_override = CPU16_SEG_DS; seg_override_set = 1; prefix = 1; break;
            case 0x64: seg_override = CPU16_SEG_FS; seg_override_set = 1; prefix = 1; break;
            case 0x65: seg_override = CPU16_SEG_GS; seg_override_set = 1; prefix = 1; break;
            case 0x66: opsize = opsize == 16 ? 32 : 16; prefix = 1; break;
            case 0x67: addr_bits = addr_bits == 16 ? 32 : 16; prefix = 1; break;
            case 0xf2: rep_mode = 0xf2; prefix = 1; break;
            case 0xf3: rep_mode = 0xf3; prefix = 1; break;
            case 0xf0: prefix = 1; break;
            default: prefix = 0; break;
        }
        if (prefix) opcode = fetch8(cpu);
    }
    original_opcode = opcode;
    if (cpu->platform.trace)
        cpu->platform.trace(cpu->platform.ctx, cpu, insn_cs, insn_ip,
                            (uint8_t)opcode);
    cpu->seg_override = seg_override;
    cpu->seg_override_set = seg_override_set;
    cpu->address_size32 = addr_bits == 32;
    cpu->address_size = addr_bits;

    bits = opsize;

    if ((opcode & 0xf8u) <= 0x38u && opcode <= 0x3du &&
        (opcode & 0x07u) <= 0x05u) {
        unsigned alu = (opcode >> 3) & 7u;
        unsigned low = opcode & 7u;
        if (low <= 3u) {
            unsigned wbits = (low & 1u) ? bits : 8u;
            unsigned dir = low & 2u;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            if (!dir) {
                a = rm_read(cpu, &ea, wbits);
                b = get_reg(cpu, reg, wbits);
                execute_alu(cpu, alu, wbits, a, b, alu != ALU_CMP, &ea);
            } else {
                a = get_reg(cpu, reg, wbits);
                b = rm_read(cpu, &ea, wbits);
                if (alu != ALU_CMP) set_reg(cpu, reg, wbits,
                    alu_core(cpu, alu, wbits, a, b));
                else (void)alu_core(cpu, alu, wbits, a, b);
            }
            return 0;
        }
        if (low == 4u) {
            a = cpu->r[0] & 0xffu;
            b = fetch8(cpu);
            execute_alu(cpu, alu, 8, a, b, alu != ALU_CMP, NULL);
            if (alu != ALU_CMP) set_reg(cpu, 0, 8, alu_core(cpu, alu, 8, a, b));
            return 0;
        }
        if (low == 5u) {
            a = get_reg(cpu, 0, bits);
            b = fetch_imm(cpu, bits);
            if (alu != ALU_CMP)
                set_reg(cpu, 0, bits, alu_core(cpu, alu, bits, a, b));
            else (void)alu_core(cpu, alu, bits, a, b);
            return 0;
        }
    }

    switch (opcode) {
        case 0x06: cpu16_push(cpu, bits, cpu->es); return 0;
        case 0x07: cpu->es = (uint16_t)cpu16_pop(cpu, bits); return 0;
        case 0x0e: cpu16_push(cpu, bits, cpu->cs); return 0;
        case 0x16: cpu16_push(cpu, bits, cpu->ss); return 0;
        case 0x17: cpu->ss = (uint16_t)cpu16_pop(cpu, bits); return 0;
        case 0x1e: cpu16_push(cpu, bits, cpu->ds); return 0;
        case 0x1f: cpu->ds = (uint16_t)cpu16_pop(cpu, bits); return 0;
        case 0x27:
        case 0x2f:
        case 0x37:
        case 0x3f:
            return 0;
        case 0x40: case 0x41: case 0x42: case 0x43:
        case 0x44: case 0x45: case 0x46: case 0x47:
            reg = opcode - 0x40;
            a = get_reg(cpu, reg, bits);
            set_reg(cpu, reg, bits, incdec_core(cpu, bits, a, 0));
            return 0;
        case 0x48: case 0x49: case 0x4a: case 0x4b:
        case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            reg = opcode - 0x48;
            a = get_reg(cpu, reg, bits);
            set_reg(cpu, reg, bits, incdec_core(cpu, bits, a, 1));
            return 0;
        case 0x50: case 0x51: case 0x52: case 0x53:
        case 0x54: case 0x55: case 0x56: case 0x57:
            cpu16_push(cpu, bits, get_reg(cpu, opcode - 0x50, bits));
            return 0;
        case 0x58: case 0x59: case 0x5a: case 0x5b:
        case 0x5c: case 0x5d: case 0x5e: case 0x5f:
            set_reg(cpu, opcode - 0x58, bits, cpu16_pop(cpu, bits));
            return 0;
        case 0x60:
        case 0x61: {
            unsigned i;
            if (opcode == 0x60) {
                uint32_t sp = get_reg(cpu, CPU16_REG_SP, bits);
                cpu16_push(cpu, bits, get_reg(cpu, 0, bits));
                cpu16_push(cpu, bits, get_reg(cpu, 1, bits));
                cpu16_push(cpu, bits, get_reg(cpu, 2, bits));
                cpu16_push(cpu, bits, get_reg(cpu, 3, bits));
                cpu16_push(cpu, bits, sp);
                cpu16_push(cpu, bits, get_reg(cpu, 5, bits));
                cpu16_push(cpu, bits, get_reg(cpu, 6, bits));
                cpu16_push(cpu, bits, get_reg(cpu, 7, bits));
            } else {
                set_reg(cpu, 7, bits, cpu16_pop(cpu, bits));
                set_reg(cpu, 6, bits, cpu16_pop(cpu, bits));
                set_reg(cpu, 5, bits, cpu16_pop(cpu, bits));
                (void)cpu16_pop(cpu, bits);
                set_reg(cpu, 3, bits, cpu16_pop(cpu, bits));
                set_reg(cpu, 2, bits, cpu16_pop(cpu, bits));
                set_reg(cpu, 1, bits, cpu16_pop(cpu, bits));
                set_reg(cpu, 0, bits, cpu16_pop(cpu, bits));
            }
            (void)i;
            return 0;
        }
        case 0x68:
            cpu16_push(cpu, bits, fetch_imm(cpu, bits));
            return 0;
        case 0x6a:
            imm = fetch8(cpu);
            cpu16_push(cpu, bits, (uint32_t)(int32_t)(int8_t)imm);
            return 0;
        case 0x69:
        case 0x6b:
            decode_modrm(cpu, bits, address_size32, &ea, &reg);
            a = get_reg(cpu, reg, bits);
            b = rm_read(cpu, &ea, bits);
            if (opcode == 0x69) imm = fetch_imm(cpu, bits);
            else imm = (uint32_t)(int32_t)(int8_t)fetch8(cpu);
            imul_trunc(cpu, bits, reg, b, imm);
            (void)a;
            return 0;
        case 0x6c:
        case 0x6d:
        case 0x6e:
        case 0x6f:
            return CPU16_ERR_UNSUPPORTED;
        case 0x70: case 0x71: case 0x72: case 0x73:
        case 0x74: case 0x75: case 0x76: case 0x77:
        case 0x78: case 0x79: case 0x7a: case 0x7b:
        case 0x7c: case 0x7d: case 0x7e: case 0x7f:
            imm = (uint32_t)(int32_t)(int8_t)fetch8(cpu);
            if (conditional(cpu, opcode & 0x0f))
                cpu->ip = (uint16_t)(cpu->ip + (int16_t)imm);
            return 0;
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83: {
            unsigned wbits = opcode == 0x80 || opcode == 0x82 ? 8u : bits;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            if (opcode == 0x83) imm = (uint32_t)(int32_t)(int8_t)fetch8(cpu);
            else imm = fetch_imm(cpu, wbits);
            a = rm_read(cpu, &ea, wbits);
            result = alu_core(cpu, reg, wbits, a, imm);
            if (reg != ALU_CMP) rm_write(cpu, &ea, wbits, result);
            return 0;
        }
        case 0x84:
        case 0x85: {
            unsigned wbits = opcode == 0x84 ? 8u : bits;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            a = rm_read(cpu, &ea, wbits);
            b = get_reg(cpu, reg, wbits);
            (void)alu_core(cpu, ALU_AND, wbits, a, b);
            return 0;
        }
        case 0x86:
        case 0x87: {
            unsigned wbits = opcode == 0x86 ? 8u : bits;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            a = rm_read(cpu, &ea, wbits);
            b = get_reg(cpu, reg, wbits);
            rm_write(cpu, &ea, wbits, b);
            set_reg(cpu, reg, wbits, a);
            return 0;
        }
        case 0x88:
        case 0x89: {
            unsigned wbits = opcode == 0x88 ? 8u : bits;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            rm_write(cpu, &ea, wbits, get_reg(cpu, reg, wbits));
            return 0;
        }
        case 0x8a:
        case 0x8b: {
            unsigned wbits = opcode == 0x8a ? 8u : bits;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            set_reg(cpu, reg, wbits, rm_read(cpu, &ea, wbits));
            return 0;
        }
        case 0x8c:
            decode_modrm(cpu, 16, address_size32, &ea, &reg);
            rm_write(cpu, &ea, 16, cpu16_get_segment(cpu, reg));
            return 0;
        case 0x8d:
            decode_modrm(cpu, bits, address_size32, &ea, &reg);
            if (!ea.is_reg) set_reg(cpu, reg, bits, ea.offset);
            return 0;
        case 0x8e:
            decode_modrm(cpu, 16, address_size32, &ea, &reg);
            cpu16_set_segment(cpu, reg, (uint16_t)rm_read(cpu, &ea, 16));
            return 0;
        case 0x8f:
            decode_modrm(cpu, bits, address_size32, &ea, &reg);
            if (reg != 0) return CPU16_ERR_UNSUPPORTED;
            rm_write(cpu, &ea, bits, cpu16_pop(cpu, bits));
            return 0;
        case 0x90:
            return 0;
        case 0x91: case 0x92: case 0x93: case 0x94:
        case 0x95: case 0x96: case 0x97:
            reg = opcode - 0x90;
            a = get_reg(cpu, 0, bits);
            b = get_reg(cpu, reg, bits);
            set_reg(cpu, 0, bits, b);
            set_reg(cpu, reg, bits, a);
            return 0;
        case 0x98: {
            if (bits == 16) {
                uint8_t al = (uint8_t)get_reg(cpu, 0, 8);
                set_reg(cpu, 0, 16, (uint16_t)(int16_t)(int8_t)al);
            } else {
                uint16_t ax = (uint16_t)get_reg(cpu, 0, 16);
                set_reg(cpu, 0, 32, (uint32_t)(int32_t)(int16_t)ax);
            }
            return 0;
        }
        case 0x99: {
            if (bits == 16) {
                uint16_t ax = (uint16_t)get_reg(cpu, 0, 16);
                set_reg(cpu, 2, 16, (ax & 0x8000u) ? 0xffffu : 0);
            } else {
                int32_t eax = (int32_t)get_reg(cpu, 0, 32);
                set_reg(cpu, 2, 32, (uint32_t)(eax < 0 ? 0xffffffffu : 0));
            }
            return 0;
        }
        case 0x9a: {
            uint16_t new_ip = (uint16_t)fetch16(cpu);
            uint16_t new_cs = (uint16_t)fetch16(cpu);
            cpu16_push(cpu, 16, cpu->cs);
            cpu16_push(cpu, 16, cpu->ip);
            cpu->cs = new_cs;
            cpu->ip = new_ip;
            return 0;
        }
        case 0x9b:
            return 0;
        case 0x9c:
            cpu16_push(cpu, bits, cpu->flags | 0x0002u);
            return 0;
        case 0x9d:
            cpu16_set_flags(cpu, cpu16_pop(cpu, bits));
            return 0;
        case 0x9e: {
            uint8_t ah = (uint8_t)get_reg(cpu, 4, 8);
            flag_set(cpu, CPU16_FLAG_SF, (ah & 0x80u) != 0);
            flag_set(cpu, CPU16_FLAG_ZF, (ah & 0x40u) != 0);
            flag_set(cpu, CPU16_FLAG_AF, (ah & 0x10u) != 0);
            flag_set(cpu, CPU16_FLAG_PF, (ah & 0x04u) != 0);
            flag_set(cpu, CPU16_FLAG_CF, (ah & 0x01u) != 0);
            return 0;
        }
        case 0x9f: {
            uint8_t ah = 0x02u;
            if (flag_get(cpu, CPU16_FLAG_SF)) ah |= 0x80u;
            if (flag_get(cpu, CPU16_FLAG_ZF)) ah |= 0x40u;
            if (flag_get(cpu, CPU16_FLAG_AF)) ah |= 0x10u;
            if (flag_get(cpu, CPU16_FLAG_PF)) ah |= 0x04u;
            if (flag_get(cpu, CPU16_FLAG_CF)) ah |= 0x01u;
            set_reg(cpu, 4, 8, ah);
            return 0;
        }
        case 0xa0:
        case 0xa1:
        case 0xa2:
        case 0xa3: {
            uint32_t offset = address_size32 ? fetch32(cpu) : fetch16(cpu);
            unsigned seg_index = seg_override_set ? seg_override : CPU16_SEG_DS;
            uint32_t linear = ((uint32_t)cpu16_get_segment(cpu, seg_index) << 4) +
                              offset;
            unsigned wbits = (opcode & 1u) ? bits : 8u;
            if (opcode <= 0xa1) {
                if (wbits == 8) set_reg(cpu, 0, 8, mem_read8(cpu, linear));
                else if (wbits == 16) set_reg(cpu, 0, 16, mem_read16(cpu, linear));
                else set_reg(cpu, 0, 32, mem_read32(cpu, linear));
            } else {
                a = get_reg(cpu, 0, wbits);
                if (wbits == 8) mem_write8(cpu, linear, (uint8_t)a);
                else if (wbits == 16) mem_write16(cpu, linear, (uint16_t)a);
                else mem_write32(cpu, linear, a);
            }
            return 0;
        }
        case 0xa4: return string_repeat(cpu, rep_mode, 8, 0, 0, 0, 0);
        case 0xa5: return string_repeat(cpu, rep_mode, bits, 0, 0, 0, 0);
        case 0xa6: return string_repeat(cpu, rep_mode, 8, 1, 0, 0, 0);
        case 0xa7: return string_repeat(cpu, rep_mode, bits, 1, 0, 0, 0);
        case 0xa8:
            a = get_reg(cpu, 0, 8);
            b = fetch8(cpu);
            (void)alu_core(cpu, ALU_AND, 8, a, b);
            return 0;
        case 0xa9:
            a = get_reg(cpu, 0, bits);
            b = fetch_imm(cpu, bits);
            (void)alu_core(cpu, ALU_AND, bits, a, b);
            return 0;
        case 0xaa: return string_repeat(cpu, rep_mode, 8, 0, 0, 1, 0);
        case 0xab: return string_repeat(cpu, rep_mode, bits, 0, 0, 1, 0);
        case 0xac: return string_repeat(cpu, rep_mode, 8, 0, 0, 0, 1);
        case 0xad: return string_repeat(cpu, rep_mode, bits, 0, 0, 0, 1);
        case 0xae: return string_repeat(cpu, rep_mode, 8, 0, 1, 0, 0);
        case 0xaf: return string_repeat(cpu, rep_mode, bits, 0, 1, 0, 0);
        case 0xb0: case 0xb1: case 0xb2: case 0xb3:
        case 0xb4: case 0xb5: case 0xb6: case 0xb7:
            set_reg(cpu, opcode - 0xb0, 8, fetch8(cpu));
            return 0;
        case 0xb8: case 0xb9: case 0xba: case 0xbb:
        case 0xbc: case 0xbd: case 0xbe: case 0xbf:
            set_reg(cpu, opcode - 0xb8, bits, fetch_imm(cpu, bits));
            return 0;
        case 0xc0:
        case 0xc1:
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3: {
            unsigned wbits = (opcode & 1u) ? bits : 8u;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            if (opcode == 0xd0 || opcode == 0xd1) imm = 1;
            else if (opcode == 0xd2 || opcode == 0xd3)
                imm = get_reg(cpu, 1, 8);
            else imm = fetch8(cpu);
            a = rm_read(cpu, &ea, wbits);
            result = shift_core(cpu, reg, wbits, a, imm);
            rm_write(cpu, &ea, wbits, result);
            return 0;
        }
        case 0xc2:
            imm = fetch16(cpu);
            cpu->ip = (uint16_t)cpu16_pop(cpu, bits == 32 ? 32 : 16);
            set_reg(cpu, CPU16_REG_SP, 16,
                    (uint16_t)(cpu16_get_register16(cpu, CPU16_REG_SP) + imm));
            return 0;
        case 0xc3:
            cpu->ip = (uint16_t)cpu16_pop(cpu, bits == 32 ? 32 : 16);
            return 0;
        case 0xc4:
        case 0xc5: {
            unsigned seg_index = opcode == 0xc4 ? CPU16_SEG_ES : CPU16_SEG_DS;
            decode_modrm(cpu, bits, address_size32, &ea, &reg);
            if (ea.is_reg) return CPU16_ERR_UNSUPPORTED;
            if (bits == 32) {
                result = mem_read32(cpu, ea.linear);
                set_reg(cpu, reg, 32, result);
                tmp16 = mem_read16(cpu, ea.linear + 4u);
            } else {
                result = mem_read16(cpu, ea.linear);
                set_reg(cpu, reg, 16, result);
                tmp16 = mem_read16(cpu, ea.linear + 2u);
            }
            cpu16_set_segment(cpu, seg_index, tmp16);
            return 0;
        }
        case 0xc6:
            decode_modrm(cpu, 8, address_size32, &ea, &reg);
            if (reg != 0) return CPU16_ERR_UNSUPPORTED;
            imm = fetch8(cpu);
            rm_write(cpu, &ea, 8, imm);
            return 0;
        case 0xc7:
            decode_modrm(cpu, bits, address_size32, &ea, &reg);
            if (reg != 0) return CPU16_ERR_UNSUPPORTED;
            imm = fetch_imm(cpu, bits);
            rm_write(cpu, &ea, bits, imm);
            return 0;
        case 0xc8: {
            unsigned level;
            imm = fetch16(cpu);
            level = fetch8(cpu) & 0x1fu;
            cpu16_push(cpu, bits, get_reg(cpu, CPU16_REG_BP, bits));
            a = get_reg(cpu, CPU16_REG_SP, bits);
            set_reg(cpu, CPU16_REG_BP, bits, a);
            set_reg(cpu, CPU16_REG_SP, bits, a - imm);
            (void)level;
            return 0;
        }
        case 0xc9:
            set_reg(cpu, CPU16_REG_SP, bits, get_reg(cpu, CPU16_REG_BP, bits));
            set_reg(cpu, CPU16_REG_BP, bits, cpu16_pop(cpu, bits));
            return 0;
        case 0xca:
            imm = fetch16(cpu);
            cpu->ip = (uint16_t)cpu16_pop(cpu, bits == 32 ? 32 : 16);
            cpu->cs = (uint16_t)cpu16_pop(cpu, 16);
            set_reg(cpu, CPU16_REG_SP, 16,
                    (uint16_t)(cpu16_get_register16(cpu, CPU16_REG_SP) + imm));
            return 0;
        case 0xcb:
            cpu->ip = (uint16_t)cpu16_pop(cpu, bits == 32 ? 32 : 16);
            cpu->cs = (uint16_t)cpu16_pop(cpu, 16);
            return 0;
        case 0xcc:
            return do_int(cpu, 3, cpu->ip);
        case 0xcd: {
            uint8_t vector = (uint8_t)fetch8(cpu);
            return do_int(cpu, vector, cpu->ip);
        }
        case 0xce:
            if (flag_get(cpu, CPU16_FLAG_OF)) return do_int(cpu, 4, cpu->ip);
            return 0;
        case 0xcf:
            do_iret(cpu);
            return 0;
        case 0xd4:
            imm = fetch8(cpu);
            if (imm == 0) { cpu16_fault(cpu, 0xd4); return CPU16_ERR_UNSUPPORTED; }
            a = get_reg(cpu, 0, 8);
            cpu->r[0] = (cpu->r[0] & ~0xffffu) |
                        (((a / imm) << 8) | (a % imm));
            flags_szp(cpu, 8, a % imm);
            return 0;
        case 0xd5:
            imm = fetch8(cpu);
            a = get_reg(cpu, 0, 8);
            result = (a & 0xffu) * imm + ((a >> 8) & 0xffu);
            set_reg(cpu, 0, 8, result);
            flags_szp(cpu, 8, result);
            return 0;
        case 0xd6:
            set_reg(cpu, 0, 8, flag_get(cpu, CPU16_FLAG_CF) ? 0xffu : 0);
            return 0;
        case 0xd7: {
            uint32_t bx = get_reg(cpu, CPU16_REG_BX, 16);
            uint8_t al = (uint8_t)get_reg(cpu, 0, 8);
            unsigned seg = seg_override_set ? seg_override : CPU16_SEG_DS;
            uint32_t linear = ((uint32_t)cpu16_get_segment(cpu, seg) << 4) +
                              ((bx + al) & 0xffffu);
            set_reg(cpu, 0, 8, mem_read8(cpu, linear));
            return 0;
        }
        case 0xe0:
        case 0xe1:
        case 0xe2: {
            int take;
            int cx_zero;
            imm = (uint32_t)(int32_t)(int8_t)fetch8(cpu);
            if (addr_bits == 32) {
                uint32_t cx = cpu->r[1];
                cx = (cx - 1u);
                cpu->r[1] = cx;
                cx_zero = cx == 0;
            } else {
                uint16_t cx = (uint16_t)((cpu->r[1] - 1u) & 0xffffu);
                cpu->r[1] = (cpu->r[1] & ~0xffffu) | cx;
                cx_zero = cx == 0;
            }
            take = !cx_zero;
            if (opcode == 0xe0) {
                if (flag_get(cpu, CPU16_FLAG_ZF)) take = 0;
            } else if (opcode == 0xe1) {
                if (!flag_get(cpu, CPU16_FLAG_ZF)) take = 0;
            }
            if (take) cpu->ip = (uint16_t)(cpu->ip + (int16_t)imm);
            return 0;
        }
        case 0xe3: {
            int zero;
            imm = (uint32_t)(int32_t)(int8_t)fetch8(cpu);
            if (addr_bits == 32) zero = cpu->r[1] == 0;
            else zero = (cpu->r[1] & 0xffffu) == 0;
            if (zero) cpu->ip = (uint16_t)(cpu->ip + (int16_t)imm);
            return 0;
        }
        case 0xe4:
        case 0xe5:
        case 0xe6:
        case 0xe7: {
            uint16_t port = (uint16_t)fetch8(cpu);
            unsigned wbits = (opcode & 1u) ? bits : 8u;
            if (opcode <= 0xe5)
                set_reg(cpu, 0, wbits, io_read(cpu, port, wbits));
            else
                io_write(cpu, port, wbits, get_reg(cpu, 0, wbits));
            return 0;
        }
        case 0xe8: {
            int32_t disp = (int16_t)fetch16(cpu);
            cpu16_push(cpu, bits == 32 ? 32 : 16, cpu->ip);
            cpu->ip = (uint16_t)(cpu->ip + (int16_t)disp);
            return 0;
        }
        case 0xe9: {
            int32_t disp = (int16_t)fetch16(cpu);
            cpu->ip = (uint16_t)(cpu->ip + (int16_t)disp);
            return 0;
        }
        case 0xea: {
            uint16_t new_ip = (uint16_t)fetch16(cpu);
            uint16_t new_cs = (uint16_t)fetch16(cpu);
            cpu->cs = new_cs;
            cpu->ip = new_ip;
            return 0;
        }
        case 0xeb: {
            int8_t disp = (int8_t)fetch8(cpu);
            cpu->ip = (uint16_t)(cpu->ip + disp);
            return 0;
        }
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xef: {
            uint16_t port = (uint16_t)get_reg(cpu, 2, 16);
            unsigned wbits = (opcode & 1u) ? bits : 8u;
            if (opcode <= 0xed)
                set_reg(cpu, 0, wbits, io_read(cpu, port, wbits));
            else
                io_write(cpu, port, wbits, get_reg(cpu, 0, wbits));
            return 0;
        }
        case 0xf4:
            cpu->halted = 1;
            return CPU16_STOPPED;
        case 0xf5:
            flag_set(cpu, CPU16_FLAG_CF, !flag_get(cpu, CPU16_FLAG_CF));
            return 0;
        case 0xf6:
        case 0xf7: {
            unsigned wbits = opcode == 0xf6 ? 8u : bits;
            decode_modrm(cpu, wbits, address_size32, &ea, &reg);
            if (reg == 0 || reg == 1) {
                a = rm_read(cpu, &ea, wbits);
                imm = fetch_imm(cpu, wbits);
                (void)alu_core(cpu, ALU_AND, wbits, a, imm);
            } else {
                a = rm_read(cpu, &ea, wbits);
                if (reg == 2) rm_write(cpu, &ea, wbits, logic_not(a, wbits));
                else if (reg == 3) {
                    result = alu_core(cpu, ALU_SUB, wbits, 0, a);
                    rm_write(cpu, &ea, wbits, result);
                } else if (reg == 4) mul_operand(cpu, wbits, a, 0, 0);
                else if (reg == 5) mul_operand(cpu, wbits, a, 1, 1);
                else if (reg == 6) div_operand(cpu, wbits, a, 0);
                else div_operand(cpu, wbits, a, 1);
            }
            return 0;
        }
        case 0xf8: flag_set(cpu, CPU16_FLAG_CF, 0); return 0;
        case 0xf9: flag_set(cpu, CPU16_FLAG_CF, 1); return 0;
        case 0xfa: flag_set(cpu, CPU16_FLAG_IF, 0); return 0;
        case 0xfb: flag_set(cpu, CPU16_FLAG_IF, 1); return 0;
        case 0xfc: flag_set(cpu, CPU16_FLAG_DF, 0); return 0;
        case 0xfd: flag_set(cpu, CPU16_FLAG_DF, 1); return 0;
        case 0xfe: {
            decode_modrm(cpu, 8, address_size32, &ea, &reg);
            a = rm_read(cpu, &ea, 8);
            if (reg == 0) rm_write(cpu, &ea, 8, incdec_core(cpu, 8, a, 0));
            else if (reg == 1) rm_write(cpu, &ea, 8, incdec_core(cpu, 8, a, 1));
            else return CPU16_ERR_UNSUPPORTED;
            return 0;
        }
        case 0xff: {
            decode_modrm(cpu, bits, address_size32, &ea, &reg);
            if (reg == 0) {
                a = rm_read(cpu, &ea, bits);
                rm_write(cpu, &ea, bits, incdec_core(cpu, bits, a, 0));
            } else if (reg == 1) {
                a = rm_read(cpu, &ea, bits);
                rm_write(cpu, &ea, bits, incdec_core(cpu, bits, a, 1));
            } else if (reg == 2) {
                a = rm_read(cpu, &ea, bits);
                cpu16_push(cpu, bits == 32 ? 32 : 16, cpu->ip);
                cpu->ip = (uint16_t)a;
            } else if (reg == 3) {
                if (ea.is_reg) return CPU16_ERR_UNSUPPORTED;
                tmp16 = mem_read16(cpu, ea.linear);
                uint16_t new_cs = mem_read16(cpu, ea.linear + 2u);
                if (bits == 32) {
                    uint32_t off = mem_read32(cpu, ea.linear);
                    cpu16_push(cpu, 16, cpu->cs);
                    cpu16_push(cpu, 16, cpu->ip);
                    cpu->cs = new_cs;
                    cpu->ip = (uint16_t)off;
                } else {
                    cpu16_push(cpu, 16, cpu->cs);
                    cpu16_push(cpu, 16, cpu->ip);
                    cpu->cs = new_cs;
                    cpu->ip = tmp16;
                }
            } else if (reg == 4) {
                cpu->ip = (uint16_t)rm_read(cpu, &ea, bits);
            } else if (reg == 5) {
                if (ea.is_reg) return CPU16_ERR_UNSUPPORTED;
                tmp16 = mem_read16(cpu, ea.linear);
                uint16_t new_cs = mem_read16(cpu, ea.linear + 2u);
                if (bits == 32) cpu->ip = (uint16_t)mem_read32(cpu, ea.linear);
                else cpu->ip = tmp16;
                cpu->cs = new_cs;
            } else if (reg == 6) {
                cpu16_push(cpu, bits == 32 ? 32 : 16,
                           rm_read(cpu, &ea, bits));
            } else {
                return CPU16_ERR_UNSUPPORTED;
            }
            return 0;
        }
        case 0x0f:
            return handle_0f(cpu, opsize, address_size32, insn_ip);
        default:
            cpu16_fault(cpu, original_opcode);
            return CPU16_ERR_UNSUPPORTED;
    }
}

static int run_sentinel(cpu16_t *cpu, uint8_t vector) {
    int rc;
    if (!cpu->platform.builtin_int) {
        cpu16_fault(cpu, (uint32_t)vector);
        return CPU16_ERR_INTERRUPT;
    }
    rc = cpu->platform.builtin_int(cpu, vector);
    if (rc != 0 || cpu->stopped) return CPU16_STOPPED;
    {
        uint16_t handler_flags = (uint16_t)(cpu->flags & 0xffffu);
        uint16_t new_ip = (uint16_t)cpu16_pop(cpu, 16);
        uint16_t new_cs = (uint16_t)cpu16_pop(cpu, 16);
        uint16_t saved_flags = (uint16_t)cpu16_pop(cpu, 16);
        uint16_t merged = (uint16_t)((handler_flags &
                                      (CPU16_FLAG_CF | CPU16_FLAG_ZF)) |
                                     (saved_flags &
                                      ~(CPU16_FLAG_CF | CPU16_FLAG_ZF)));
        cpu->ip = new_ip;
        cpu->cs = new_cs;
        cpu16_set_flags(cpu, merged);
    }
    return CPU16_OK;
}

void cpu16_init(cpu16_t *cpu, uint8_t *memory, uint32_t memory_size,
                cpu16_platform_t platform) {
    memset(cpu, 0, sizeof(*cpu));
    cpu->memory = memory;
    cpu->memory_size = memory_size;
    cpu->address_mask = CPU16_ADDR_MASK;
    cpu->platform = platform;
    cpu16_reset(cpu);
}

void cpu16_reset(cpu16_t *cpu) {
    cpu->ip = 0;
    cpu->cs = 0;
    cpu->ds = 0;
    cpu->es = 0;
    cpu->ss = 0;
    cpu->fs = 0;
    cpu->gs = 0;
    cpu->flags = 0x0202u;
    cpu->stopped = 0;
    cpu->halted = 0;
    cpu->fault = 0;
    cpu->instructions = 0;
    cpu->interrupts = 0;
    memset(cpu->r, 0, sizeof(cpu->r));
}

int cpu16_step(cpu16_t *cpu) {
    int rc;
    if (cpu->stopped) return CPU16_STOPPED;
    if (cpu->halted) return CPU16_STOPPED;
    if (cpu->cs == CPU16_SENTINEL_SEG &&
        cpu->ip >= CPU16_SENTINEL_BASE &&
        cpu->ip < CPU16_SENTINEL_BASE + CPU16_SENTINEL_COUNT) {
        uint8_t vector = (uint8_t)(cpu->ip - CPU16_SENTINEL_BASE);
        return run_sentinel(cpu, vector);
    }
    rc = step_instruction(cpu);
    cpu->instructions++;
    if (cpu->fault) return rc < 0 ? rc : CPU16_ERR_UNSUPPORTED;
    return rc;
}

int cpu16_run(cpu16_t *cpu, uint64_t instruction_budget) {
    uint64_t count = 0;
    while (!cpu->stopped && !cpu->halted) {
        int rc = cpu16_step(cpu);
        if (rc != CPU16_OK) return rc;
        count++;
        if (instruction_budget && count >= instruction_budget)
            return CPU16_ERR_BUDGET;
    }
    return CPU16_STOPPED;
}
