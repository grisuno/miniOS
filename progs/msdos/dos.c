/** Docstring: MS-DOS MZ/COM loader, guest memory and BIOS/DOS interrupt services. */
#include "dos.h"

#include <stdint.h>
#include <string.h>

static void dos_vesa_flush(dos_t *dos);
static void dos_vga_port_out(dos_t *dos, uint16_t port, unsigned width,
                             uint32_t value);

static uint32_t dos_lin(const dos_t *dos, uint16_t seg, uint16_t off) {
    return ((((uint32_t)seg << 4) + (uint32_t)off) & dos->cpu.address_mask);
}

static uint8_t dos_r8(const dos_t *dos, uint32_t lin) {
    lin &= dos->cpu.address_mask;
    if (lin >= dos->memory_size) return 0;
    return dos->memory[lin];
}

static void dos_w8(dos_t *dos, uint32_t lin, uint8_t value) {
    lin &= dos->cpu.address_mask;
    if (lin < dos->memory_size) dos->memory[lin] = value;
}

static uint16_t dos_r16(const dos_t *dos, uint32_t lin) {
    return (uint16_t)dos_r8(dos, lin) |
           (uint16_t)((uint16_t)dos_r8(dos, lin + 1u) << 8);
}

static void dos_w16(dos_t *dos, uint32_t lin, uint16_t value) {
    dos_w8(dos, lin, (uint8_t)(value & 0xffu));
    dos_w8(dos, lin + 1u, (uint8_t)(value >> 8));
}

static uint32_t dos_r32(const dos_t *dos, uint32_t lin) {
    return (uint32_t)dos_r16(dos, lin) |
           ((uint32_t)dos_r16(dos, lin + 2u) << 16);
}

static void dos_w32(dos_t *dos, uint32_t lin, uint32_t value) {
    dos_w16(dos, lin, (uint16_t)(value & 0xffffu));
    dos_w16(dos, lin + 2u, (uint16_t)(value >> 16));
}

static uint16_t get_ax(const cpu16_t *cpu) {
    return (uint16_t)(cpu->r[CPU16_REG_AX] & 0xffffu);
}

static uint8_t get_ah(const cpu16_t *cpu) {
    return (uint8_t)((cpu->r[CPU16_REG_AX] >> 8) & 0xffu);
}

static uint8_t get_al(const cpu16_t *cpu) {
    return (uint8_t)(cpu->r[CPU16_REG_AX] & 0xffu);
}

static uint8_t get_bh(const cpu16_t *cpu) {
    return (uint8_t)((cpu->r[CPU16_REG_BX] >> 8) & 0xffu);
}

static uint8_t get_bl(const cpu16_t *cpu) {
    return (uint8_t)(cpu->r[CPU16_REG_BX] & 0xffu);
}

static void set_ax(cpu16_t *cpu, uint16_t value) {
    cpu->r[CPU16_REG_AX] =
        (cpu->r[CPU16_REG_AX] & 0xffff0000u) | (uint32_t)value;
}

static void set_al(cpu16_t *cpu, uint8_t value) {
    cpu->r[CPU16_REG_AX] =
        (cpu->r[CPU16_REG_AX] & ~0xffu) | (uint32_t)value;
}

static uint16_t get_bx(const cpu16_t *cpu) {
    return (uint16_t)(cpu->r[CPU16_REG_BX] & 0xffffu);
}

static uint16_t get_cx(const cpu16_t *cpu) {
    return (uint16_t)(cpu->r[CPU16_REG_CX] & 0xffffu);
}

static uint16_t get_dx(const cpu16_t *cpu) {
    return (uint16_t)(cpu->r[CPU16_REG_DX] & 0xffffu);
}

static uint16_t get_si(const cpu16_t *cpu) {
    return (uint16_t)(cpu->r[CPU16_REG_SI] & 0xffffu);
}

static void set_dx(cpu16_t *cpu, uint16_t value) {
    cpu->r[CPU16_REG_DX] =
        (cpu->r[CPU16_REG_DX] & 0xffff0000u) | (uint32_t)value;
}

static void set_cx(cpu16_t *cpu, uint16_t value) {
    cpu->r[CPU16_REG_CX] =
        (cpu->r[CPU16_REG_CX] & 0xffff0000u) | (uint32_t)value;
}

static void set_bx(cpu16_t *cpu, uint16_t value) {
    cpu->r[CPU16_REG_BX] =
        (cpu->r[CPU16_REG_BX] & 0xffff0000u) | (uint32_t)value;
}

static void set_bp(cpu16_t *cpu, uint16_t value) {
    cpu->r[CPU16_REG_BP] =
        (cpu->r[CPU16_REG_BP] & 0xffff0000u) | (uint32_t)value;
}

static void set_cf(cpu16_t *cpu, int fail) {
    uint32_t flags = cpu16_get_flags(cpu);
    if (fail) flags |= CPU16_FLAG_CF;
    else flags &= ~CPU16_FLAG_CF;
    cpu16_set_flags(cpu, flags);
}

static void set_zf(cpu16_t *cpu, int set) {
    uint32_t flags = cpu16_get_flags(cpu);
    if (set) flags |= CPU16_FLAG_ZF;
    else flags &= ~CPU16_FLAG_ZF;
    cpu16_set_flags(cpu, flags);
}

static void dos_error(dos_t *dos, uint16_t code) {
    set_cf(&dos->cpu, 1);
    set_ax(&dos->cpu, code);
}

static void dos_success(dos_t *dos, uint16_t ax) {
    set_cf(&dos->cpu, 0);
    set_ax(&dos->cpu, ax);
}

static int dos_copy_from_guest(const dos_t *dos, uint16_t seg, uint16_t off,
                               uint8_t *out, unsigned len) {
    unsigned i;
    for (i = 0; i < len; i++)
        out[i] = dos_r8(dos, dos_lin(dos, seg, (uint16_t)(off + i)));
    return 0;
}

static int dos_copy_to_guest(dos_t *dos, uint16_t seg, uint16_t off,
                             const uint8_t *in, unsigned len) {
    unsigned i;
    for (i = 0; i < len; i++)
        dos_w8(dos, dos_lin(dos, seg, (uint16_t)(off + i)), in[i]);
    return 0;
}

static int dos_read_guest_string(const dos_t *dos, uint16_t seg, uint16_t off,
                                 char *out, unsigned cap) {
    unsigned i;
    if (cap == 0) return -1;
    for (i = 0; i + 1 < cap; i++) {
        uint8_t ch = dos_r8(dos, dos_lin(dos, seg, (uint16_t)(off + i)));
        out[i] = (char)ch;
        if (ch == 0) return 0;
    }
    out[cap - 1] = 0;
    return -1;
}

static int dos_normalize_path(const char *in, char *out, unsigned cap) {
    unsigned i;
    unsigned o = 0;
    if (cap == 0) return -1;
    for (i = 0; in[i] != 0; i++) {
        char ch = in[i] == '\\' ? '/' : in[i];
        if (o + 1 >= cap) return -1;
        out[o++] = ch;
    }
    out[o] = 0;
    i = 0;
    while (out[i] != 0) {
        unsigned start;
        while (out[i] == '/') i++;
        start = i;
        while (out[i] != 0 && out[i] != '/') i++;
        if (i - start == 2 && out[start] == '.' && out[start + 1] == '.')
            return -1;
    }
    return 0;
}

static int dos_guest_path(const dos_t *dos, uint16_t seg, uint16_t off,
                          char *out, unsigned cap) {
    char raw[512];
    if (dos_read_guest_string(dos, seg, off, raw, sizeof(raw)) != 0)
        return -1;
    return dos_normalize_path(raw, out, cap);
}

static void dos_text_write_bytes(dos_t *dos, const uint8_t *data, unsigned len);
static void dos_text_putc(dos_t *dos, uint8_t ch, uint8_t attr);
static void dos_text_init(dos_t *dos);
static void dos_text_render(dos_t *dos);

static void dos_console_write(dos_t *dos, const uint8_t *data, unsigned len) {
    if (dos->text_mode && len) dos_text_write_bytes(dos, data, len);
    if (dos->platform.console_write && len)
        dos->platform.console_write(dos->platform.ctx, data, len);
}

static void dos_console_putc(dos_t *dos, uint8_t ch) {
    dos_console_write(dos, &ch, 1);
}

static int dos_console_get_event(dos_t *dos, int wait, int *out_ch,
                                 unsigned *out_scan) {
    int ch = 0;
    unsigned scan = 0;
    if (out_ch) *out_ch = 0;
    if (out_scan) *out_scan = 0;
    if (dos->pending_scan_phase) {
        ch = (int)(dos->pending_scan & 0xffu);
        scan = 0;
        dos->pending_scan_phase = 0;
        dos->pending_key = -1;
        dos->pending_scan = 0;
    } else if (dos->pending_key >= 0) {
        ch = dos->pending_key;
        scan = dos->pending_scan;
        dos->pending_key = -1;
        dos->pending_scan = 0;
    } else if (dos->platform.console_read_key) {
        dos_vesa_flush(dos);
        if (dos->platform.console_read_key(dos->platform.ctx, wait, &ch,
                                           &scan) < 0)
            return -1;
    } else if (dos->platform.console_read) {
        ch = dos->platform.console_read(dos->platform.ctx, wait);
        if (ch < 0) return -1;
        ch &= 0xff;
    } else {
        return -1;
    }
    if (out_ch) *out_ch = ch;
    if (out_scan) *out_scan = scan;
    return 0;
}

static int dos_console_getc(dos_t *dos, int wait) {
    int ch;
    unsigned scan;
    if (dos_console_get_event(dos, wait, &ch, &scan) < 0) return -1;
    if (scan != 0) {
        dos->pending_key = 0;
        dos->pending_scan = scan;
        dos->pending_scan_phase = 1;
        return 0;
    }
    return ch & 0xff;
}

static void dos_print_dollar_string(dos_t *dos, uint16_t seg, uint16_t off) {
    unsigned i;
    uint8_t buffer[128];
    unsigned used = 0;
    for (i = 0; i < 0x10000u; i++) {
        uint8_t ch = dos_r8(dos, dos_lin(dos, seg, (uint16_t)(off + i)));
        if (ch == '$') break;
        buffer[used++] = ch;
        if (used == sizeof(buffer)) {
            dos_console_write(dos, buffer, used);
            used = 0;
        }
    }
    if (used) dos_console_write(dos, buffer, used);
}

static void dos_update_clock(dos_t *dos) {
    uint32_t ms = dos->platform.time_ms
                      ? dos->platform.time_ms(dos->platform.ctx)
                      : 0;
    uint32_t ticks = (uint32_t)(((uint64_t)ms * 182u + 5000u) / 10000u);
    dos_w32(dos, 0x046cu, ticks);
    dos_w8(dos, 0x0470u, 0);
}

static dos_find_slot_t *dos_find_slot_for(dos_t *dos, int allocate) {
    unsigned i;
    for (i = 0; i < DOS_MAX_FINDS; i++) {
        if (dos->finds[i].used && dos->finds[i].dta_seg == dos->dta_seg &&
            dos->finds[i].dta_off == dos->dta_off)
            return &dos->finds[i];
    }
    if (!allocate) return NULL;
    for (i = 0; i < DOS_MAX_FINDS; i++) {
        if (!dos->finds[i].used) {
            memset(&dos->finds[i], 0, sizeof(dos->finds[i]));
            dos->finds[i].used = 1;
            dos->finds[i].dta_seg = dos->dta_seg;
            dos->finds[i].dta_off = dos->dta_off;
            return &dos->finds[i];
        }
    }
    return NULL;
}

static void dos_close_find_slot(dos_t *dos, dos_find_slot_t *slot) {
    if (!slot) return;
    if (slot->handle && dos->platform.file_findclose)
        dos->platform.file_findclose(dos->platform.ctx, slot->handle);
    slot->handle = 0;
    slot->used = 0;
}

static void dos_write_dta_result(dos_t *dos, const char *name,
                                 unsigned attrs, uint32_t size) {
    uint32_t base = dos_lin(dos, dos->dta_seg, dos->dta_off);
    unsigned i;
    uint8_t dta[0x2b];
    for (i = 0; i < sizeof(dta); i++) dta[i] = dos_r8(dos, base + i);
    dta[0x15] = (uint8_t)attrs;
    dta[0x1a] = (uint8_t)(size & 0xffu);
    dta[0x1b] = (uint8_t)((size >> 8) & 0xffu);
    dta[0x1c] = (uint8_t)((size >> 16) & 0xffu);
    dta[0x1d] = (uint8_t)((size >> 24) & 0xffu);
    for (i = 0; i < 12 && name[i] != 0; i++)
        dta[0x1e + i] = (uint8_t)name[i];
    dta[0x1e + i] = 0;
    for (i = 0x1e + i + 1u; i < sizeof(dta); i++) dta[i] = 0;
    dos_copy_to_guest(dos, (uint16_t)(base >> 4), (uint16_t)(base & 0xf),
                      dta, sizeof(dta));
}

static int dos_handle_alloc(dos_t *dos, long backend, unsigned flags) {
    int i;
    for (i = 5; i < DOS_MAX_HANDLES; i++) {
        if (!dos->files[i].used) {
            dos->files[i].used = 1;
            dos->files[i].backend = backend;
            dos->files[i].flags = flags;
            return i;
        }
    }
    return -1;
}

static long dos_handle_backend(const dos_t *dos, uint16_t handle) {
    if (handle >= DOS_MAX_HANDLES || !dos->files[handle].used) return -1;
    return dos->files[handle].backend;
}

static int dos_handle_close(dos_t *dos, uint16_t handle) {
    long backend;
    if (handle <= 2) return 0;
    if (handle >= DOS_MAX_HANDLES || !dos->files[handle].used) return -1;
    backend = dos->files[handle].backend;
    if (dos->platform.file_close)
        dos->platform.file_close(dos->platform.ctx, backend);
    dos->files[handle].used = 0;
    dos->files[handle].backend = -1;
    return 0;
}

static int dos_exec_ioctl(dos_t *dos, uint8_t al) {
    cpu16_t *cpu = &dos->cpu;
    uint16_t bx = get_bx(cpu);
    if (al == 0) {
        if (bx <= 4) {
            set_dx(cpu, 0x80d3u);
            dos_success(dos, get_dx(cpu));
        } else if (dos_handle_backend(dos, bx) >= 0) {
            set_dx(cpu, 0x0002u);
            dos_success(dos, get_dx(cpu));
        } else {
            dos_error(dos, 6);
        }
        return 0;
    }
    if (al == 6 || al == 7) {
        dos_success(dos, 0xffu);
        return 0;
    }
    if (al == 1 || al == 0x0a) {
        dos_success(dos, 0);
        return 0;
    }
    dos_error(dos, 1);
    return 0;
}

static int dos_alloc_find_gap(dos_t *dos, uint16_t paras, uint16_t *out_seg) {
    uint16_t start = dos->program_end_seg;
    uint32_t limit = dos->top_seg;
    int changed = 1;
    if (paras == 0) return -1;
    while (start < limit && (uint32_t)start + paras <= limit) {
        uint16_t next = (uint16_t)(start + paras);
        int i;
        changed = 0;
        for (i = 0; i < DOS_MAX_ALLOCS; i++) {
            if (!dos->allocs[i].used) continue;
            if (!((next <= dos->allocs[i].start) ||
                  (start >= dos->allocs[i].end))) {
                if (dos->allocs[i].end > next) next = dos->allocs[i].end;
                changed = 1;
            }
        }
        if (!changed) {
            *out_seg = start;
            return 0;
        }
        start = next;
    }
    return -1;
}

static int dos_alloc_add(dos_t *dos, uint16_t start, uint16_t end) {
    int i;
    for (i = 0; i < DOS_MAX_ALLOCS; i++) {
        if (!dos->allocs[i].used) {
            dos->allocs[i].used = 1;
            dos->allocs[i].start = start;
            dos->allocs[i].end = end;
            return 0;
        }
    }
    return -1;
}

static int dos_alloc_free(dos_t *dos, uint16_t start) {
    int i;
    for (i = 0; i < DOS_MAX_ALLOCS; i++) {
        if (dos->allocs[i].used && dos->allocs[i].start == start) {
            dos->allocs[i].used = 0;
            return 0;
        }
    }
    return -1;
}

static int dos_resize_program(dos_t *dos, uint16_t es, uint16_t paras) {
    uint32_t new_end;
    int i;
    if (es != dos->psp_seg) return -1;
    new_end = (uint32_t)dos->psp_seg + paras;
    if (new_end > dos->top_seg) return -1;
    if (new_end < dos->min_program_end_seg) return -1;
    if (new_end > dos->program_end_seg) {
        for (i = 0; i < DOS_MAX_ALLOCS; i++) {
            if (!dos->allocs[i].used) continue;
            if (dos->allocs[i].start < new_end &&
                dos->allocs[i].end > dos->program_end_seg)
                return -1;
        }
    }
    dos->program_end_seg = (uint16_t)new_end;
    dos_w16(dos, dos_lin(dos, dos->psp_seg, 2), dos->program_end_seg);
    return 0;
}

static void dos_psp_init(dos_t *dos, int argc, char **argv) {
    uint32_t psp = dos_lin(dos, dos->psp_seg, 0);
    unsigned i;
    unsigned tail_len = 0;
    uint32_t tail = dos_lin(dos, dos->psp_seg, 0x80);
    uint32_t env = dos_lin(dos, dos->env_seg, 0);
    static const char env_text[] = "PATH=C:\\\0COMSPEC=C:\\COMMAND.COM\0\0";

    memset(dos->memory + psp, 0, 256);
    dos_w8(dos, psp + 0, 0xcd);
    dos_w8(dos, psp + 1, 0x20);
    dos_w16(dos, psp + 2, dos->top_seg);
    for (i = 0; i < 20; i++) dos_w8(dos, psp + 0x18 + i, 0xff);
    for (i = 0; i < 5; i++) dos_w8(dos, psp + 0x18 + i, (uint8_t)i);
    dos_w16(dos, psp + 0x32, 20);
    dos_w16(dos, psp + 0x34, 0x18);
    dos_w16(dos, psp + 0x36, dos->psp_seg);
    dos_w16(dos, psp + 0x16, 0x0000);
    dos_w16(dos, psp + 0x2c, dos->env_seg);
    dos_w16(dos, psp + 0x0a, dos_r16(dos, 0x22u * 4u));
    dos_w16(dos, psp + 0x0c, dos_r16(dos, 0x22u * 4u + 2u));
    dos_w16(dos, psp + 0x0e, dos_r16(dos, 0x23u * 4u));
    dos_w16(dos, psp + 0x10, dos_r16(dos, 0x23u * 4u + 2u));
    dos_w16(dos, psp + 0x12, dos_r16(dos, 0x24u * 4u));
    dos_w16(dos, psp + 0x14, dos_r16(dos, 0x24u * 4u + 2u));

    if (dos->memory_size > env + sizeof(env_text))
        memcpy(dos->memory + env, env_text, sizeof(env_text));

    dos_w8(dos, tail, 0);
    dos_w8(dos, tail + 1, 0x0d);
    for (i = 1; (int)i < argc; i++) {
        const char *arg = argv[i];
        if (!arg) continue;
        if (tail_len != 0) {
            if (tail_len + 1 < 127) {
                dos_w8(dos, tail + 1 + tail_len, ' ');
                tail_len++;
            }
        }
        while (*arg && tail_len < 125) {
            dos_w8(dos, tail + 1 + tail_len, (uint8_t)*arg);
            tail_len++;
            arg++;
        }
    }
    dos_w8(dos, tail, (uint8_t)tail_len);
    dos_w8(dos, tail + 1 + tail_len, 0x0d);
    dos_w8(dos, tail + 2 + tail_len, 0);
}

static void dos_init_ivt(dos_t *dos) {
    unsigned i;
    for (i = 0; i < CPU16_SENTINEL_COUNT; i++) {
        uint32_t lin = (uint32_t)i * 4u;
        dos_w16(dos, lin, (uint16_t)(CPU16_SENTINEL_BASE + i));
        dos_w16(dos, lin + 2u, CPU16_SENTINEL_SEG);
    }
}

static uint32_t dos_io_in(void *ctx, uint16_t port, unsigned width) {
    dos_t *dos = (dos_t *)ctx;
    if (dos->platform.port_in)
        return dos->platform.port_in(dos->platform.ctx, port, width);
    if (width == 1) return 0xffu;
    if (width == 2) return 0xffffu;
    return 0xffffffffu;
}

static void dos_io_out(void *ctx, uint16_t port, unsigned width,
                       uint32_t value) {
    dos_t *dos = (dos_t *)ctx;
    dos_vga_port_out(dos, port, width, value);
    if (dos->platform.port_out)
        dos->platform.port_out(dos->platform.ctx, port, width, value);
}

#define DOS_VGA_PLANE_SIZE 0x10000u
#define DOS_VGA_APERTURE 0x000a0000u
#define DOS_VGA_APERTURE_END 0x000b0000u
#define DOS_VGA_MODE13_W 320u
#define DOS_VGA_MODE13_H 200u
#define DOS_VGA_MODEX_W 320u
#define DOS_VGA_MODEX_H 240u

static uint8_t dos_vga_planes[4][DOS_VGA_PLANE_SIZE];

static void dos_vga_reg_write_seq(dos_t *dos, unsigned data) {
    data &= 0xffu;
    if (dos->seq_index == 2u) {
        dos->seq_regs[2] = data;
    } else if (dos->seq_index < 5u) {
        dos->seq_regs[dos->seq_index] = data;
        if (dos->seq_index == 4u)
            dos->vga_planar = (data & 0x08u) == 0 ? 1 : 0;
    }
}

static void dos_vga_reg_write_gc(dos_t *dos, unsigned data) {
    data &= 0xffu;
    if (dos->gc_index < 16u) dos->gc_regs[dos->gc_index] = data;
}

static void dos_vga_reg_write_crtc(dos_t *dos, unsigned data) {
    data &= 0xffu;
    if (dos->crtc_index < 32u) dos->crtc_regs[dos->crtc_index] = data;
}

static void dos_vga_port_out(dos_t *dos, uint16_t port, unsigned width,
                             uint32_t value) {
    if (port == 0x3c4u) {
        if (width == 2u) {
            dos->seq_index = value & 0xffu;
            dos_vga_reg_write_seq(dos, (value >> 8) & 0xffu);
        } else {
            dos->seq_index = value & 0xffu;
        }
    } else if (port == 0x3c5u) {
        dos_vga_reg_write_seq(dos, value);
    } else if (port == 0x3ceu) {
        if (width == 2u) {
            dos->gc_index = value & 0xffu;
            dos_vga_reg_write_gc(dos, (value >> 8) & 0xffu);
        } else {
            dos->gc_index = value & 0xffu;
        }
    } else if (port == 0x3cfu) {
        dos_vga_reg_write_gc(dos, value);
    } else if (port == 0x3d4u) {
        if (width == 2u) {
            dos->crtc_index = value & 0xffu;
            dos_vga_reg_write_crtc(dos, (value >> 8) & 0xffu);
        } else {
            dos->crtc_index = value & 0xffu;
        }
    } else if (port == 0x3d5u) {
        dos_vga_reg_write_crtc(dos, value);
    }
}

static int dos_vga_mem_read(void *ctx, uint32_t linear, uint8_t *out) {
    dos_t *dos = (dos_t *)ctx;
    unsigned off;
    unsigned plane;
    unsigned i;
    if (!dos->vga_planar) return 0;
    if (linear < DOS_VGA_APERTURE || linear >= DOS_VGA_APERTURE_END) return 0;
    off = linear - DOS_VGA_APERTURE;
    if (off >= DOS_VGA_PLANE_SIZE) {
        if (out) *out = 0xffu;
        return 1;
    }
    for (i = 0; i < 4u; i++) dos->vga_latch[i] = dos_vga_planes[i][off];
    plane = dos->gc_regs[4] & 3u;
    if (out) *out = dos->vga_latch[plane];
    return 1;
}

static int dos_vga_mem_write(void *ctx, uint32_t linear, uint8_t value) {
    dos_t *dos = (dos_t *)ctx;
    unsigned off;
    unsigned i;
    unsigned rotate;
    uint8_t rotated;
    if (!dos->vga_planar) return 0;
    if (linear < DOS_VGA_APERTURE || linear >= DOS_VGA_APERTURE_END) return 0;
    off = linear - DOS_VGA_APERTURE;
    if (off >= DOS_VGA_PLANE_SIZE) return 1;
    rotate = dos->gc_regs[3] & 7u;
    rotated = (uint8_t)((value >> rotate) | (value << (8u - rotate)));
    for (i = 0; i < 4u; i++) {
        uint8_t data = rotated;
        uint8_t mask = (uint8_t)(dos->seq_regs[2] & (1u << i));
        if (!mask) continue;
        if (dos->gc_regs[1] & (1u << i))
            data = (dos->gc_regs[0] & (1u << i)) ? 0xffu : 0x00u;
        if (dos->gc_regs[7] == 1u) {
            uint8_t latch = dos->vga_latch[i];
            unsigned sel = (rotate * 8u) & 7u;
            uint8_t rotated_latch =
                (uint8_t)((latch >> sel) | (latch << (8u - sel)));
            data = (data & 0x0fu) | (rotated_latch & 0xf0u);
        }
        if (dos->gc_regs[8])
            data = (uint8_t)((data & dos->gc_regs[8]) |
                             (dos->vga_latch[i] & ~dos->gc_regs[8]));
        dos_vga_planes[i][off] = data;
    }
    return 1;
}


static int dos_int21(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint8_t ah = get_ah(cpu);
    uint8_t al = get_al(cpu);
    uint16_t bx = get_bx(cpu);
    uint16_t cx = get_cx(cpu);
    uint16_t dx = get_dx(cpu);
    char path[512];

    switch (ah) {
        case 0x00:
            dos->exit_code = 0;
            dos->exit_requested = 1;
            cpu->stopped = 1;
            return 1;
        case 0x01: {
            int ch = dos_console_getc(dos, 1);
            if (ch >= 0) {
                dos_console_putc(dos, (uint8_t)ch);
                set_ax(cpu, (uint16_t)(uint8_t)ch);
            } else {
                set_ax(cpu, 0);
            }
            return 0;
        }
        case 0x02:
            dos_console_putc(dos, (uint8_t)(dx & 0xffu));
            set_ax(cpu, (uint16_t)(uint8_t)(dx & 0xffu));
            return 0;
        case 0x07:
        case 0x08: {
            int ch = dos_console_getc(dos, 1);
            set_ax(cpu, (uint16_t)(ch < 0 ? 0 : (uint8_t)ch));
            return 0;
        }
        case 0x09:
            dos_print_dollar_string(dos, cpu->ds, dx);
            set_ax(cpu, '$');
            return 0;
        case 0x0b: {
            int ch = dos_console_getc(dos, 0);
            if (ch >= 0) {
                dos->pending_key = ch;
                set_ax(cpu, 0x00ffu);
            } else {
                set_ax(cpu, 0x0000u);
            }
            return 0;
        }
        case 0x0c:
            dos->pending_key = -1;
            dos->pending_scan = 0;
            dos->pending_scan_phase = 0;
            {
                int ch = dos_console_getc(dos, 1);
                set_ax(cpu, (uint16_t)(ch < 0 ? 0 : (uint8_t)ch));
            }
            return 0;
        case 0x0e:
            dos->current_drive = dx & 0x1f;
            set_al(cpu, 4);
            return 0;
        case 0x19:
            set_al(cpu, (uint8_t)dos->current_drive);
            return 0;
        case 0x1a:
            dos->dta_off = dx;
            dos->dta_seg = cpu->ds;
            return 0;
        case 0x25: {
            uint32_t lin = (uint32_t)al * 4u;
            dos_w16(dos, lin, dx);
            dos_w16(dos, lin + 2u, cpu->ds);
            return 0;
        }
        case 0x2f:
            set_bx(cpu, dos->dta_off);
            cpu->es = dos->dta_seg;
            return 0;
        case 0x30:
            set_ax(cpu, 0x0005u);
            cpu->r[CPU16_REG_BX] = 0;
            cpu->r[CPU16_REG_CX] = 0;
            return 0;
        case 0x31:
            dos->exit_code = al;
            dos->exit_requested = 1;
            cpu->stopped = 1;
            return 1;
        case 0x35: {
            uint32_t lin = (uint32_t)al * 4u;
            set_bx(cpu, dos_r16(dos, lin));
            cpu->es = dos_r16(dos, lin + 2u);
            return 0;
        }
        case 0x36:
            set_ax(cpu, 4);
            set_bx(cpu, 0xfff0u);
            set_cx(cpu, 512);
            set_dx(cpu, 0xffffu);
            dos_success(dos, 4);
            return 0;
        case 0x39:
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (!dos->platform.file_mkdir ||
                dos->platform.file_mkdir(dos->platform.ctx, path) < 0) {
                dos_error(dos, 5);
                return 0;
            }
            dos_success(dos, 0);
            return 0;
        case 0x3b:
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (!dos->platform.file_chdir ||
                dos->platform.file_chdir(dos->platform.ctx, path) < 0) {
                dos_error(dos, 3);
                return 0;
            }
            dos_success(dos, 0);
            return 0;
        case 0x3c: {
            long backend;
            int handle;
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (!dos->platform.file_open) {
                dos_error(dos, 1);
                return 0;
            }
            backend = dos->platform.file_open(
                dos->platform.ctx, path,
                DOS_OPEN_WRITE | DOS_OPEN_CREATE | DOS_OPEN_TRUNC);
            if (backend < 0) {
                dos_error(dos, 5);
                return 0;
            }
            handle = dos_handle_alloc(dos, backend, DOS_OPEN_WRITE);
            if (handle < 0) {
                if (dos->platform.file_close)
                    dos->platform.file_close(dos->platform.ctx, backend);
                dos_error(dos, 4);
                return 0;
            }
            dos_success(dos, (uint16_t)handle);
            return 0;
        }
        case 0x3d: {
            long backend;
            int handle;
            unsigned mode = DOS_OPEN_READ;
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (al == 1) mode = DOS_OPEN_WRITE;
            else if (al == 2) mode = DOS_OPEN_READ | DOS_OPEN_WRITE;
            if (!dos->platform.file_open) {
                dos_error(dos, 1);
                return 0;
            }
            backend = dos->platform.file_open(dos->platform.ctx, path, mode);
            if (backend < 0) {
                dos_error(dos, 2);
                return 0;
            }
            handle = dos_handle_alloc(dos, backend, mode);
            if (handle < 0) {
                if (dos->platform.file_close)
                    dos->platform.file_close(dos->platform.ctx, backend);
                dos_error(dos, 4);
                return 0;
            }
            dos_success(dos, (uint16_t)handle);
            return 0;
        }
        case 0x3e:
            if (dos_handle_close(dos, bx) != 0) dos_error(dos, 6);
            else dos_success(dos, 0);
            return 0;
        case 0x3f: {
            uint8_t buffer[1024];
            unsigned remaining = cx;
            unsigned total = 0;
            uint16_t seg = cpu->ds;
            uint16_t off = dx;
            if (bx == 0) {
                while (remaining > 0) {
                    int ch;
                    if (total > 0 && dos->pending_key < 0) break;
                    ch = dos_console_getc(dos, 1);
                    if (ch < 0) break;
                    buffer[0] = (uint8_t)ch;
                    dos_copy_to_guest(dos, seg, off, buffer, 1);
                    off = (uint16_t)(off + 1u);
                    remaining--;
                    total++;
                    if (ch == '\n' || ch == '\r') break;
                }
            } else {
                long backend = dos_handle_backend(dos, bx);
                if (backend < 0 || !dos->platform.file_read) {
                    dos_error(dos, 6);
                    return 0;
                }
                while (remaining > 0) {
                    unsigned chunk = remaining;
                    long got;
                    if (chunk > sizeof(buffer)) chunk = sizeof(buffer);
                    got = dos->platform.file_read(dos->platform.ctx, backend,
                                                  buffer, chunk);
                    if (got < 0) {
                        if (total == 0) {
                            dos_error(dos, 5);
                            return 0;
                        }
                        break;
                    }
                    if (got == 0) break;
                    dos_copy_to_guest(dos, seg, off, buffer, (unsigned)got);
                    off = (uint16_t)(off + (uint16_t)got);
                    remaining -= (unsigned)got;
                    total += (unsigned)got;
                    if ((unsigned)got < chunk) break;
                }
            }
            dos_success(dos, (uint16_t)total);
            return 0;
        }
        case 0x40: {
            uint8_t buffer[1024];
            unsigned remaining = cx;
            unsigned total = 0;
            uint16_t seg = cpu->ds;
            uint16_t off = dx;
            if (bx == 1 || bx == 2) {
                while (remaining > 0) {
                    unsigned chunk = remaining;
                    if (chunk > sizeof(buffer)) chunk = sizeof(buffer);
                    dos_copy_from_guest(dos, seg, off, buffer, chunk);
                    dos_console_write(dos, buffer, chunk);
                    off = (uint16_t)(off + (uint16_t)chunk);
                    remaining -= chunk;
                    total += chunk;
                }
            } else {
                long backend = dos_handle_backend(dos, bx);
                if (backend < 0 || !dos->platform.file_write) {
                    dos_error(dos, 6);
                    return 0;
                }
                while (remaining > 0) {
                    unsigned chunk = remaining;
                    long wrote;
                    if (chunk > sizeof(buffer)) chunk = sizeof(buffer);
                    dos_copy_from_guest(dos, seg, off, buffer, chunk);
                    wrote = dos->platform.file_write(dos->platform.ctx, backend,
                                                     buffer, chunk);
                    if (wrote < 0) {
                        if (total == 0) {
                            dos_error(dos, 5);
                            return 0;
                        }
                        break;
                    }
                    if (wrote == 0) break;
                    off = (uint16_t)(off + (uint16_t)wrote);
                    remaining -= (unsigned)wrote;
                    total += (unsigned)wrote;
                    if ((unsigned)wrote < chunk) break;
                }
            }
            dos_success(dos, (uint16_t)total);
            return 0;
        }
        case 0x41:
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (!dos->platform.file_unlink ||
                dos->platform.file_unlink(dos->platform.ctx, path) < 0) {
                dos_error(dos, 2);
                return 0;
            }
            dos_success(dos, 0);
            return 0;
        case 0x42: {
            long backend = dos_handle_backend(dos, bx);
            uint32_t raw = ((uint32_t)cx << 16) | (uint32_t)dx;
            int64_t offset;
            int64_t result;
            if (backend < 0 || !dos->platform.file_seek) {
                dos_error(dos, 6);
                return 0;
            }
            if (al != 0 && al != 1 && al != 2) {
                dos_error(dos, 1);
                return 0;
            }
            offset = al == 0 ? (int64_t)raw : (int64_t)(int32_t)raw;
            result = dos->platform.file_seek(dos->platform.ctx, backend,
                                             offset, (int)al);
            if (result < 0) {
                dos_error(dos, 6);
                return 0;
            }
            set_ax(cpu, (uint16_t)(result & 0xffff));
            set_dx(cpu, (uint16_t)((uint64_t)result >> 16));
            set_cf(cpu, 0);
            return 0;
        }
        case 0x43: {
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (al == 0) {
                set_cx(cpu, 0x20);
                dos_success(dos, 0x20);
            } else {
                dos_success(dos, 0);
            }
            return 0;
        }
        case 0x44:
            return dos_exec_ioctl(dos, al);
        case 0x47: {
            char cwd[256];
            unsigned i;
            if (!dos->platform.file_getcwd) {
                dos_error(dos, 5);
                return 0;
            }
            if (dos->platform.file_getcwd(dos->platform.ctx, cwd,
                                          sizeof(cwd)) < 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (cwd[0] != 0 && cwd[1] == ':' && cwd[0] != '/') {
                for (i = 0; cwd[i] != 0; i++)
                    dos_w8(dos, dos_lin(dos, cpu->ds,
                                       (uint16_t)(get_si(cpu) + i)),
                           (uint8_t)(cwd[i] == '/' ? '\\' : cwd[i]));
                dos_w8(dos, dos_lin(dos, cpu->ds,
                                   (uint16_t)(get_si(cpu) + i)), 0);
            } else if (cwd[0] == '/') {
                for (i = 0; cwd[i] != 0; i++)
                    dos_w8(dos, dos_lin(dos, cpu->ds,
                                       (uint16_t)(get_si(cpu) + i)),
                           (uint8_t)(cwd[i] == '/' ? '\\' : cwd[i]));
                dos_w8(dos, dos_lin(dos, cpu->ds,
                                   (uint16_t)(get_si(cpu) + i)), 0);
            } else {
                dos_w8(dos, dos_lin(dos, cpu->ds, get_si(cpu)), '\\');
                for (i = 0; cwd[i] != 0; i++)
                    dos_w8(dos, dos_lin(dos, cpu->ds,
                                       (uint16_t)(get_si(cpu) + 1u + i)),
                           (uint8_t)(cwd[i] == '/' ? '\\' : cwd[i]));
                dos_w8(dos, dos_lin(dos, cpu->ds,
                                   (uint16_t)(get_si(cpu) + 1u + i)), 0);
            }
            dos_success(dos, 0);
            return 0;
        }
        case 0x48: {
            uint16_t seg;
            if (bx == 0 || dos_alloc_find_gap(dos, bx, &seg) != 0 ||
                dos_alloc_add(dos, seg, (uint16_t)(seg + bx)) != 0) {
                dos_error(dos, 8);
                return 0;
            }
            dos_success(dos, seg);
            return 0;
        }
        case 0x49:
            if (dos_alloc_free(dos, cpu->es) != 0) dos_error(dos, 9);
            else dos_success(dos, 0);
            return 0;
        case 0x4a:
            if (dos_resize_program(dos, cpu->es, bx) != 0) dos_error(dos, 8);
            else dos_success(dos, 0);
            return 0;
        case 0x4c:
            dos->exit_code = al;
            dos->exit_requested = 1;
            cpu->stopped = 1;
            return 1;
        case 0x4e: {
            char name[64];
            unsigned attrs = 0;
            unsigned mask = (unsigned)(get_cx(cpu) & 0xffu);
            uint32_t fsize = 0;
            long handle = 0;
            dos_find_slot_t *slot;
            if (dos_guest_path(dos, cpu->ds, dx, path, sizeof(path)) != 0) {
                dos_error(dos, 3);
                return 0;
            }
            if (!dos->platform.file_findfirst) {
                dos_error(dos, 2);
                return 0;
            }
            slot = dos_find_slot_for(dos, 1);
            if (!slot) {
                dos_error(dos, 4);
                return 0;
            }
            if (slot->handle) {
                if (dos->platform.file_findclose)
                    dos->platform.file_findclose(dos->platform.ctx, slot->handle);
                slot->handle = 0;
            }
            slot->attrs_mask = mask;
            if (dos->platform.file_findfirst(dos->platform.ctx, path, name,
                                             sizeof(name), &attrs, &fsize,
                                             &handle) < 0) {
                slot->used = 0;
                dos_error(dos, 2);
                return 0;
            }
            slot->handle = handle;
            while ((attrs & 0x10u) && !(mask & 0x10u)) {
                if (!dos->platform.file_findnext ||
                    dos->platform.file_findnext(dos->platform.ctx, handle,
                                                name, sizeof(name), &attrs,
                                                &fsize) < 0) {
                    dos_close_find_slot(dos, slot);
                    dos_error(dos, 2);
                    return 0;
                }
            }
            dos_write_dta_result(dos, name, attrs, fsize);
            dos_success(dos, 0);
            return 0;
        }
        case 0x4f: {
            char name[64];
            unsigned attrs = 0;
            uint32_t fsize = 0;
            dos_find_slot_t *slot = dos_find_slot_for(dos, 0);
            if (!slot || !slot->handle || !dos->platform.file_findnext) {
                dos_error(dos, 18);
                return 0;
            }
            for (;;) {
                if (dos->platform.file_findnext(dos->platform.ctx, slot->handle,
                                                name, sizeof(name), &attrs,
                                                &fsize) < 0) {
                    dos_close_find_slot(dos, slot);
                    dos_error(dos, 18);
                    return 0;
                }
                if (!((attrs & 0x10u) && !(slot->attrs_mask & 0x10u))) break;
            }
            dos_write_dta_result(dos, name, attrs, fsize);
            dos_success(dos, 0);
            return 0;
        }
        case 0x67:
            dos_success(dos, 0);
            return 0;
        default:
            break;
    }
    (void)dos_update_clock;
    dos_error(dos, 1);
    return 0;
}

static const uint8_t dos_font8x8[96][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00},
    {0x6C,0x6C,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x6C,0x6C,0xFE,0x6C,0xFE,0x6C,0x6C,0x00},
    {0x18,0x3E,0x60,0x3C,0x06,0x7C,0x18,0x00},
    {0xC2,0xC6,0x0C,0x18,0x30,0x66,0xC6,0x00},
    {0x38,0x6C,0x38,0x76,0xDC,0xCC,0x76,0x00},
    {0x18,0x18,0x30,0x00,0x00,0x00,0x00,0x00},
    {0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00},
    {0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00},
    {0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00},
    {0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x30},
    {0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00},
    {0x02,0x06,0x0C,0x18,0x30,0x60,0x40,0x00},
    {0x7C,0xC6,0xCE,0xDE,0xF6,0xE6,0x7C,0x00},
    {0x18,0x38,0x78,0x18,0x18,0x18,0x7E,0x00},
    {0x7C,0xC6,0x06,0x1C,0x30,0x66,0xFE,0x00},
    {0x7C,0xC6,0x06,0x3C,0x06,0xC6,0x7C,0x00},
    {0x1C,0x3C,0x6C,0xCC,0xFE,0x0C,0x1E,0x00},
    {0xFE,0xC0,0xFC,0x06,0x06,0xC6,0x7C,0x00},
    {0x38,0x60,0xC0,0xFC,0xC6,0xC6,0x7C,0x00},
    {0xFE,0xC6,0x0C,0x18,0x30,0x30,0x30,0x00},
    {0x7C,0xC6,0xC6,0x7C,0xC6,0xC6,0x7C,0x00},
    {0x7C,0xC6,0xC6,0x7E,0x06,0x0C,0x78,0x00},
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00},
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x30},
    {0x0C,0x18,0x30,0x60,0x30,0x18,0x0C,0x00},
    {0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00},
    {0x60,0x30,0x18,0x0C,0x18,0x30,0x60,0x00},
    {0x7C,0xC6,0x0C,0x18,0x18,0x00,0x18,0x00},
    {0x7C,0xC6,0xDE,0xDE,0xDE,0xC0,0x78,0x00},
    {0x38,0x6C,0xC6,0xC6,0xFE,0xC6,0xC6,0x00},
    {0xFC,0x66,0x66,0x7C,0x66,0x66,0xFC,0x00},
    {0x3C,0x66,0xC0,0xC0,0xC0,0x66,0x3C,0x00},
    {0xF8,0x6C,0x66,0x66,0x66,0x6C,0xF8,0x00},
    {0xFE,0x62,0x68,0x78,0x68,0x62,0xFE,0x00},
    {0xFE,0x62,0x68,0x78,0x68,0x60,0xF0,0x00},
    {0x3C,0x66,0xC0,0xC0,0xC6,0x66,0x3E,0x00},
    {0xC6,0xC6,0xC6,0xFE,0xC6,0xC6,0xC6,0x00},
    {0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0x00},
    {0x1E,0x0C,0x0C,0x0C,0xCC,0xCC,0x78,0x00},
    {0xE6,0x66,0x6C,0x78,0x6C,0x66,0xE6,0x00},
    {0xF0,0x60,0x60,0x60,0x62,0x66,0xFE,0x00},
    {0xC6,0xEE,0xFE,0xFE,0xD6,0xC6,0xC6,0x00},
    {0xC6,0xE6,0xF6,0xDE,0xCE,0xC6,0xC6,0x00},
    {0x7C,0xC6,0xC6,0xC6,0xC6,0xC6,0x7C,0x00},
    {0xFC,0x66,0x66,0x7C,0x60,0x60,0xF0,0x00},
    {0x7C,0xC6,0xC6,0xC6,0xD6,0xDE,0x7C,0x06},
    {0xFC,0x66,0x66,0x7C,0x6C,0x66,0xE6,0x00},
    {0x7C,0xC6,0xE0,0x7C,0x0E,0xC6,0x7C,0x00},
    {0x7E,0x7E,0x5A,0x18,0x18,0x18,0x3C,0x00},
    {0xC6,0xC6,0xC6,0xC6,0xC6,0xC6,0x7C,0x00},
    {0xC6,0xC6,0xC6,0xC6,0x6C,0x38,0x10,0x00},
    {0xC6,0xC6,0xC6,0xD6,0xFE,0xEE,0xC6,0x00},
    {0xC6,0xC6,0x6C,0x38,0x6C,0xC6,0xC6,0x00},
    {0x66,0x66,0x66,0x3C,0x18,0x18,0x3C,0x00},
    {0xFE,0xC6,0x8C,0x18,0x32,0x66,0xFE,0x00},
    {0x3C,0x30,0x30,0x30,0x30,0x30,0x3C,0x00},
    {0xC0,0x60,0x30,0x18,0x0C,0x06,0x02,0x00},
    {0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00},
    {0x10,0x38,0x6C,0xC6,0x00,0x00,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF},
    {0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00},
    {0x00,0x00,0x78,0x0C,0x7C,0xCC,0x76,0x00},
    {0xE0,0x60,0x7C,0x66,0x66,0x66,0xDC,0x00},
    {0x00,0x00,0x7C,0xC6,0xC0,0xC6,0x7C,0x00},
    {0x1C,0x0C,0x7C,0xCC,0xCC,0xCC,0x76,0x00},
    {0x00,0x00,0x7C,0xC6,0xFE,0xC0,0x7C,0x00},
    {0x1C,0x36,0x30,0x7C,0x30,0x30,0x78,0x00},
    {0x00,0x00,0x76,0xCC,0xCC,0x7C,0x0C,0x78},
    {0xE0,0x60,0x6C,0x76,0x66,0x66,0xE6,0x00},
    {0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00},
    {0x06,0x00,0x06,0x06,0x06,0x66,0x66,0x3C},
    {0xE0,0x60,0x66,0x6C,0x78,0x6C,0xE6,0x00},
    {0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00},
    {0x00,0x00,0xEC,0xFE,0xD6,0xD6,0xD6,0x00},
    {0x00,0x00,0xDC,0x66,0x66,0x66,0x66,0x00},
    {0x00,0x00,0x7C,0xC6,0xC6,0xC6,0x7C,0x00},
    {0x00,0x00,0xDC,0x66,0x66,0x7C,0x60,0xF0},
    {0x00,0x00,0x76,0xCC,0xCC,0x7C,0x0C,0x1E},
    {0x00,0x00,0xDC,0x76,0x60,0x60,0xF0,0x00},
    {0x00,0x00,0x7E,0xC0,0x7C,0x06,0xFC,0x00},
    {0x30,0x30,0x7C,0x30,0x30,0x36,0x1C,0x00},
    {0x00,0x00,0xCC,0xCC,0xCC,0xCC,0x76,0x00},
    {0x00,0x00,0xC6,0xC6,0xC6,0x6C,0x38,0x00},
    {0x00,0x00,0xC6,0xD6,0xD6,0xFE,0x6C,0x00},
    {0x00,0x00,0xC6,0x6C,0x38,0x6C,0xC6,0x00},
    {0x00,0x00,0xC6,0xC6,0xCE,0x76,0x06,0xFC},
    {0x00,0x00,0xFC,0x98,0x30,0x64,0xFC,0x00},
    {0x0E,0x18,0x18,0x70,0x18,0x18,0x0E,0x00},
    {0x18,0x18,0x18,0x00,0x18,0x18,0x18,0x00},
    {0x70,0x18,0x18,0x0E,0x18,0x18,0x70,0x00},
    {0x76,0xDC,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x00,0x10,0x38,0x6C,0xC6,0xC6,0xFE,0x00}
};


#define DOS_VESA_FB_SIZE (640u * 480u)
#define DOS_TEXT_COLS 80
#define DOS_TEXT_ROWS 25
#define DOS_TEXT_BASE 0x000b8000u
#define DOS_TEXT_ATTR 0x07u

static const uint8_t dos_text_palette[16][3] = {
    {0,0,0}, {0,0,42}, {0,42,0}, {0,42,42}, {42,0,0}, {42,0,42},
    {42,21,0}, {42,42,42}, {21,21,21}, {21,21,63}, {21,63,21},
    {21,63,63}, {63,21,21}, {63,21,63}, {63,63,21}, {63,63,63}
};

static const uint8_t dos_cp437_blocks[][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x55,0xAA,0x55,0xAA,0x55,0xAA,0x55,0xAA},
    {0xEE,0x55,0xBB,0x55,0xEE,0x55,0xBB,0x55},
    {0xBB,0xEE,0xBB,0xEE,0xBB,0xEE,0xBB,0xEE},
    {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF},
    {0x00,0x00,0x00,0x00,0xFF,0xFF,0xFF,0xFF},
    {0xF0,0xF0,0xF0,0xF0,0xF0,0xF0,0xF0,0xF0},
    {0x0F,0x0F,0x0F,0x0F,0x0F,0x0F,0x0F,0x0F},
    {0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x00,0x00}
};

static void dos_text_glyph(unsigned ch, uint8_t rows[8]) {
    unsigned i;
    if (ch >= 32u && ch < 128u) {
        for (i = 0; i < 8; i++) rows[i] = dos_font8x8[ch - 32u][i];
        return;
    }
    for (i = 0; i < 8; i++) rows[i] = 0;
    switch (ch) {
        case 0xb0: memcpy(rows, dos_cp437_blocks[1], 8); break;
        case 0xb1: memcpy(rows, dos_cp437_blocks[2], 8); break;
        case 0xb2: memcpy(rows, dos_cp437_blocks[3], 8); break;
        case 0xdb: memcpy(rows, dos_cp437_blocks[4], 8); break;
        case 0xdc: memcpy(rows, dos_cp437_blocks[5], 8); break;
        case 0xdd: memcpy(rows, dos_cp437_blocks[6], 8); break;
        case 0xde: memcpy(rows, dos_cp437_blocks[7], 8); break;
        case 0xdf: memcpy(rows, dos_cp437_blocks[8], 8); break;
        case 0xb3: for (i = 0; i < 8; i++) rows[i] = 0x18; break;
        case 0xc4: rows[4] = 0xff; break;
        case 0xda: rows[4] = 0x1f; for (i = 5; i < 8; i++) rows[i] = 0x18; break;
        case 0xbf: rows[4] = 0xf8; for (i = 5; i < 8; i++) rows[i] = 0x18; break;
        case 0xc0: for (i = 0; i < 4; i++) rows[i] = 0x18; rows[4] = 0x1f; break;
        case 0xd9: for (i = 0; i < 4; i++) rows[i] = 0x18; rows[4] = 0xf8; break;
        case 0xc3: for (i = 0; i < 4; i++) rows[i] = 0x18; rows[4] = 0x1f; for (i = 5; i < 8; i++) rows[i] = 0x18; break;
        case 0xb4: for (i = 0; i < 4; i++) rows[i] = 0x18; rows[4] = 0xf8; for (i = 5; i < 8; i++) rows[i] = 0x18; break;
        case 0xc2: rows[4] = 0xff; for (i = 5; i < 8; i++) rows[i] = 0x18; break;
        case 0xc1: for (i = 0; i < 4; i++) rows[i] = 0x18; rows[4] = 0xff; break;
        case 0xc5: for (i = 0; i < 4; i++) rows[i] = 0x18; rows[4] = 0xff; for (i = 5; i < 8; i++) rows[i] = 0x18; break;
        case 0xba: for (i = 0; i < 8; i++) rows[i] = 0x24; break;
        case 0xc6: rows[3] = 0xff; rows[4] = 0xff; break;
        case 0xc9: rows[3] = 0x3f; rows[4] = 0x3f; for (i = 5; i < 8; i++) rows[i] = 0x24; break;
        case 0xbb: rows[3] = 0xfc; rows[4] = 0xfc; for (i = 5; i < 8; i++) rows[i] = 0x24; break;
        case 0xc8: for (i = 0; i < 3; i++) rows[i] = 0x24; rows[3] = 0x3f; rows[4] = 0x3f; break;
        case 0xbc: for (i = 0; i < 3; i++) rows[i] = 0x24; rows[3] = 0xfc; rows[4] = 0xfc; break;
        case 0xcc: for (i = 0; i < 3; i++) rows[i] = 0x24; rows[3] = 0x3f; rows[4] = 0x3f; for (i = 5; i < 8; i++) rows[i] = 0x24; break;
        case 0xb9: for (i = 0; i < 3; i++) rows[i] = 0x24; rows[3] = 0xfc; rows[4] = 0xfc; for (i = 5; i < 8; i++) rows[i] = 0x24; break;
        case 0xcb: rows[3] = 0xff; rows[4] = 0xff; for (i = 5; i < 8; i++) rows[i] = 0x24; break;
        case 0xca: for (i = 0; i < 3; i++) rows[i] = 0x24; rows[3] = 0xff; rows[4] = 0xff; break;
        case 0xce: for (i = 0; i < 3; i++) rows[i] = 0x24; rows[3] = 0xff; rows[4] = 0xff; for (i = 5; i < 8; i++) rows[i] = 0x24; break;
        default: break;
    }
}

static void dos_text_init(dos_t *dos) {
    unsigned i;
    memset(dos->memory + DOS_TEXT_BASE, 0,
           (size_t)DOS_TEXT_COLS * DOS_TEXT_ROWS * 2u);
    for (i = 0; i < DOS_TEXT_COLS * DOS_TEXT_ROWS; i++) {
        dos->memory[DOS_TEXT_BASE + i * 2u] = ' ';
        dos->memory[DOS_TEXT_BASE + i * 2u + 1u] = DOS_TEXT_ATTR;
    }
    dos->text_mode = 1;
    dos->text_row = 0;
    dos->text_col = 0;
    dos->text_dirty = 1;
    dos->vesa_mode = 0x0003u;
    dos_w8(dos, 0x0449u, 0x03);
    dos_w8(dos, 0x044au, DOS_TEXT_COLS);
    dos_w8(dos, 0x0450u, 0);
    dos_w8(dos, 0x0451u, 0);
    dos_w8(dos, 0x0484u, DOS_TEXT_ROWS - 1u);
    dos_w8(dos, 0x0485u, 16);
    if (dos->platform.video_set_mode) {
        dos->vesa_framebuffer = dos->platform.video_set_mode(
            dos->platform.ctx, 640, 480, 8);
        dos->vesa_fb_size = dos->vesa_framebuffer ? DOS_VESA_FB_SIZE : 0;
    }
    if (dos->platform.video_set_palette) {
        for (i = 0; i < 16; i++) {
            dos->platform.video_set_palette(dos->platform.ctx, i,
                dos_text_palette[i][0], dos_text_palette[i][1],
                dos_text_palette[i][2]);
        }
    }
    dos->vesa_bank[0] = 0;
    dos->vesa_bank[1] = 0;
}

static void dos_text_scroll(dos_t *dos) {
    uint32_t base = DOS_TEXT_BASE;
    uint32_t line = (uint32_t)DOS_TEXT_COLS * 2u;
    unsigned row;
    memmove(dos->memory + base, dos->memory + base + line,
            (size_t)line * (DOS_TEXT_ROWS - 1u));
    for (row = 0; row < DOS_TEXT_COLS; row++) {
        dos->memory[base + line * (DOS_TEXT_ROWS - 1u) + row * 2u] = ' ';
        dos->memory[base + line * (DOS_TEXT_ROWS - 1u) + row * 2u + 1u] =
            DOS_TEXT_ATTR;
    }
    dos->text_row = DOS_TEXT_ROWS - 1;
}

static void dos_text_putc(dos_t *dos, uint8_t ch, uint8_t attr) {
    uint32_t off;
    if (ch == 0x07u) {
        dos->text_dirty = 1;
        return;
    }
    if (ch == 0x08u) {
        if (dos->text_col > 0) dos->text_col--;
        dos->text_dirty = 1;
        return;
    }
    if (ch == '\r') {
        dos->text_col = 0;
        dos->text_dirty = 1;
        return;
    }
    if (ch == '\n') {
        dos->text_col = 0;
        dos->text_row++;
        if (dos->text_row >= DOS_TEXT_ROWS) dos_text_scroll(dos);
        dos->text_dirty = 1;
        return;
    }
    if (ch == '\t') {
        dos->text_col = (dos->text_col + 8) & ~7;
        if (dos->text_col >= DOS_TEXT_COLS) {
            dos->text_col = 0;
            dos->text_row++;
            if (dos->text_row >= DOS_TEXT_ROWS) dos_text_scroll(dos);
        }
        dos->text_dirty = 1;
        return;
    }
    if (dos->text_col < 0) dos->text_col = 0;
    if (dos->text_col >= DOS_TEXT_COLS) {
        dos->text_col = 0;
        dos->text_row++;
        if (dos->text_row >= DOS_TEXT_ROWS) dos_text_scroll(dos);
    }
    off = DOS_TEXT_BASE +
          (uint32_t)(dos->text_row * DOS_TEXT_COLS + dos->text_col) * 2u;
    dos->memory[off] = ch;
    dos->memory[off + 1u] = attr;
    dos->text_col++;
    if (dos->text_col >= DOS_TEXT_COLS) {
        dos->text_col = 0;
        dos->text_row++;
        if (dos->text_row >= DOS_TEXT_ROWS) dos_text_scroll(dos);
    }
    dos_w8(dos, 0x0450u, (uint8_t)dos->text_row);
    dos_w8(dos, 0x0451u, (uint8_t)dos->text_col);
    dos->text_dirty = 1;
}

static void dos_text_write_bytes(dos_t *dos, const uint8_t *data, unsigned len) {
    unsigned i;
    for (i = 0; i < len; i++) dos_text_putc(dos, data[i], DOS_TEXT_ATTR);
}

static void dos_text_render(dos_t *dos) {
    unsigned row, col, gy, gx;
    uint8_t rows[8];
    uint8_t *fb = dos->vesa_framebuffer;
    if (!dos->text_dirty || !fb || dos->vesa_fb_size != DOS_VESA_FB_SIZE)
        return;
    for (row = 0; row < DOS_TEXT_ROWS; row++) {
        for (col = 0; col < DOS_TEXT_COLS; col++) {
            uint32_t cell = DOS_TEXT_BASE +
                (uint32_t)(row * DOS_TEXT_COLS + col) * 2u;
            unsigned ch = dos->memory[cell];
            unsigned attr = dos->memory[cell + 1u];
            unsigned fg = attr & 0x0fu;
            unsigned bg = (attr >> 4) & 0x0fu;
            dos_text_glyph(ch, rows);
            for (gy = 0; gy < 16; gy++) {
                uint8_t bits = rows[gy / 2u];
                for (gx = 0; gx < 8; gx++) {
                    unsigned pixel = (bits & (0x80u >> gx)) ? fg : bg;
                    fb[(row * 16u + gy) * 640u + col * 8u + gx] =
                        (uint8_t)pixel;
                }
            }
        }
    }
    dos->text_dirty = 0;
}

#define DOS_VESA_SCRATCH_SEG 0x0900u
#define DOS_VESA_OEM_OFF 0x0100u
#define DOS_VESA_MODES_OFF 0x0120u
#define DOS_VESA_WINFUNC_OFF 0x0180u
#define DOS_VESA_FB_LINEAR 0x000a0000u
#define DOS_VESA_WINDOW_A 0x000a0000u
#define DOS_VESA_WINDOW_B 0x000b0000u
#define DOS_VESA_WINDOW_SIZE 0x00010000u
#define DOS_VESA_MODE_640x480x8 0x0101u

static void dos_vesa_u16(uint8_t *block, unsigned off, uint16_t value) {
    block[off] = (uint8_t)(value & 0xffu);
    block[off + 1u] = (uint8_t)(value >> 8);
}

static void dos_vesa_u32(uint8_t *block, unsigned off, uint32_t value) {
    block[off] = (uint8_t)(value & 0xffu);
    block[off + 1u] = (uint8_t)((value >> 8) & 0xffu);
    block[off + 2u] = (uint8_t)((value >> 16) & 0xffu);
    block[off + 3u] = (uint8_t)((value >> 24) & 0xffu);
}

static void dos_set_dac(dos_t *dos, unsigned index, unsigned r, unsigned g,
                        unsigned b) {
    if (dos->platform.video_set_palette)
        dos->platform.video_set_palette(dos->platform.ctx, index & 0xffu,
                                         r & 0x3fu, g & 0x3fu, b & 0x3fu);
}

static void dos_vesa_switch_bank(dos_t *dos, unsigned window, uint16_t bank) {
    uint32_t window_linear = DOS_VESA_WINDOW_A;
    uint32_t window_size = DOS_VESA_WINDOW_SIZE;
    uint16_t old = dos->vesa_bank[0];
    (void)window;
    if (!dos->vesa_framebuffer || dos->vesa_fb_size == 0) return;
    if (old == bank) return;
    if ((uint64_t)old * window_size < dos->vesa_fb_size) {
        uint32_t off = (uint32_t)old * window_size;
        uint32_t n = dos->vesa_fb_size - off;
        if (n > window_size) n = window_size;
        memcpy(dos->vesa_framebuffer + off,
               dos->memory + window_linear, n);
    }
    memset(dos->memory + window_linear, 0, window_size);
    if ((uint64_t)bank * window_size < dos->vesa_fb_size) {
        uint32_t off = (uint32_t)bank * window_size;
        uint32_t n = dos->vesa_fb_size - off;
        if (n > window_size) n = window_size;
        memcpy(dos->memory + window_linear,
               dos->vesa_framebuffer + off, n);
    }
    dos->vesa_bank[0] = bank;
    dos->vesa_bank[1] = bank;
}

static void dos_mode13_flush(dos_t *dos) {
    unsigned x, y;
    uint8_t *fb = dos->vesa_framebuffer;
    if (!fb || dos->vesa_fb_size < DOS_VESA_FB_SIZE) return;
    if (dos->vga_planar) {
        unsigned stride = (dos->crtc_regs[0x13] ? dos->crtc_regs[0x13] * 2u : 80u);
        if (stride < 80u) stride = 80u;
        memset(fb, 0, DOS_VESA_FB_SIZE);
        for (y = 0; y < DOS_VGA_MODEX_H && y < 240u; y++) {
            unsigned base = y * stride;
            if (base + stride > DOS_VGA_PLANE_SIZE) break;
            for (x = 0; x < DOS_VGA_MODEX_W / 4u; x++) {
                unsigned p;
                for (p = 0; p < 4u; p++) {
                    uint8_t pixel = dos_vga_planes[p][base + x];
                    unsigned dx = x * 4u + p;
                    uint8_t *dst = fb + (y * 2u) * 640u + dx * 2u;
                    dst[0] = pixel;
                    dst[1] = pixel;
                    dst[640] = pixel;
                    dst[641] = pixel;
                }
            }
        }
        return;
    }
    if ((uint64_t)DOS_VESA_WINDOW_A + 320u * 200u > dos->memory_size) return;
    memset(fb, 0, DOS_VESA_FB_SIZE);
    for (y = 0; y < 200u; y++) {
        const uint8_t *src = dos->memory + DOS_VESA_WINDOW_A + y * 320u;
        uint8_t *dst = fb + (y * 2u + 40u) * 640u;
        for (x = 0; x < 320u; x++) {
            dst[x * 2u] = src[x];
            dst[x * 2u + 1u] = src[x];
        }
        memcpy(fb + (y * 2u + 41u) * 640u, dst, 640u);
    }
}

static void dos_mode13_init(dos_t *dos) {
    unsigned i;
    dos->text_mode = 0;
    dos->vesa_mode = 0x0013u;
    dos->seq_index = 0;
    memset(dos->seq_regs, 0, sizeof(dos->seq_regs));
    dos->seq_regs[2] = 0x0fu;
    dos->seq_regs[4] = 0x0eu;
    dos->gc_index = 0;
    memset(dos->gc_regs, 0, sizeof(dos->gc_regs));
    dos->crtc_index = 0;
    memset(dos->crtc_regs, 0, sizeof(dos->crtc_regs));
    dos->crtc_regs[0x13] = 0x28u;
    memset(dos->vga_latch, 0, sizeof(dos->vga_latch));
    dos->vga_planar = 0;
    memset(dos_vga_planes, 0, sizeof(dos_vga_planes));
    dos->vesa_framebuffer = NULL;
    dos->vesa_fb_size = 0;
    if (dos->platform.video_set_mode) {
        dos->vesa_framebuffer = dos->platform.video_set_mode(
            dos->platform.ctx, 640, 480, 8);
        dos->vesa_fb_size = dos->vesa_framebuffer ? DOS_VESA_FB_SIZE : 0;
    }
    if (dos->platform.video_set_palette) {
        for (i = 0; i < 16; i++) {
            dos->platform.video_set_palette(dos->platform.ctx, i,
                dos_text_palette[i][0], dos_text_palette[i][1],
                dos_text_palette[i][2]);
        }
        for (i = 16; i < 256; i++) {
            unsigned v = (i & 0x3fu) * 4u;
            if (v > 63) v = 63;
            dos->platform.video_set_palette(dos->platform.ctx, i,
                                            (unsigned)v, (unsigned)v,
                                            (unsigned)v);
        }
    }
    if ((uint64_t)DOS_VESA_WINDOW_A + 0x10000u <= dos->memory_size)
        memset(dos->memory + DOS_VESA_WINDOW_A, 0, 0x10000u);
    dos_w8(dos, 0x0449u, 0x13);
    dos_w8(dos, 0x044au, 40);
    dos_w8(dos, 0x0450u, 0);
    dos_w8(dos, 0x0451u, 0);
    dos_w8(dos, 0x0484u, 24);
    dos_w8(dos, 0x0485u, 16);
    dos->text_dirty = 0;
}

static void dos_vesa_flush(dos_t *dos) {
    uint32_t off;
    uint32_t n;
    if (dos->text_mode) {
        dos_text_render(dos);
        return;
    }
    if (dos->vesa_mode == 0x0013u) {
        dos_mode13_flush(dos);
        return;
    }
    if (!dos->vesa_framebuffer || dos->vesa_fb_size == 0) return;
    off = (uint32_t)dos->vesa_bank[0] * DOS_VESA_WINDOW_SIZE;
    if (off >= dos->vesa_fb_size) return;
    n = dos->vesa_fb_size - off;
    if (n > DOS_VESA_WINDOW_SIZE) n = DOS_VESA_WINDOW_SIZE;
    if ((uint64_t)DOS_VESA_WINDOW_A + n > dos->memory_size) return;
    memcpy(dos->vesa_framebuffer + off, dos->memory + DOS_VESA_WINDOW_A, n);
}

#define DOS_FONT8X8_OFF 0x0200u
#define DOS_FONT8X16_OFF 0x0800u

static void dos_build_fonts(dos_t *dos) {
    uint32_t base8 = dos_lin(dos, (uint16_t)DOS_VESA_SCRATCH_SEG,
                             (uint16_t)DOS_FONT8X8_OFF);
    uint32_t base16 = dos_lin(dos, (uint16_t)DOS_VESA_SCRATCH_SEG,
                              (uint16_t)DOS_FONT8X16_OFF);
    unsigned ch;
    unsigned row;
    for (ch = 0; ch < 128u; ch++) {
        for (row = 0; row < 8u; row++) {
            uint8_t bits = 0;
            if (ch >= 32u && ch < 128u)
                bits = dos_font8x8[ch - 32u][row];
            dos_w8(dos, base8 + ch * 8u + row, bits);
            dos_w8(dos, base16 + ch * 16u + row * 2u, bits);
            dos_w8(dos, base16 + ch * 16u + row * 2u + 1u, bits);
        }
    }
}

static int dos_int10_palette(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint8_t al = get_al(cpu);
    if (al == 0x00 || al == 0x10) {
        uint16_t bx = get_bx(cpu);
        uint16_t cx = get_cx(cpu);
        uint16_t dx = get_dx(cpu);
        dos_set_dac(dos, bx, (uint8_t)(dx >> 8), (uint8_t)(cx >> 8),
                    (uint8_t)cx);
        return 0;
    }
    if (al == 0x12) {
        uint16_t first = get_bx(cpu);
        uint16_t count = get_cx(cpu);
        uint16_t off = get_dx(cpu);
        unsigned i;
        for (i = 0; i < count; i++) {
            uint32_t lin = dos_lin(dos, cpu->es,
                                   (uint16_t)(off + i * 3u));
            dos_set_dac(dos, first + i, dos_r8(dos, lin),
                        dos_r8(dos, lin + 1u), dos_r8(dos, lin + 2u));
        }
        return 0;
    }
    return 0;
}

static int dos_int10_vesa(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint8_t al = get_al(cpu);
    uint16_t bx = get_bx(cpu);
    uint16_t cx = get_cx(cpu);
    uint16_t dx = get_dx(cpu);
    uint16_t di = (uint16_t)cpu->r[CPU16_REG_DI];
    uint8_t block[256];
    unsigned i;

    if (al == 0x00) {
        uint32_t base = dos_lin(dos, (uint16_t)0x0900u, 0);
        uint32_t oem = base + DOS_VESA_OEM_OFF;
        uint32_t modes = base + DOS_VESA_MODES_OFF;
        static const char oem_text[] = "MiniOS VESA";
        memset(block, 0, sizeof(block));
        block[0] = 'V';
        block[1] = 'E';
        block[2] = 'S';
        block[3] = 'A';
        dos_vesa_u16(block, 4, 0x0200u);
        dos_vesa_u16(block, 6, (uint16_t)DOS_VESA_OEM_OFF);
        dos_vesa_u16(block, 8, (uint16_t)DOS_VESA_SCRATCH_SEG);
        dos_vesa_u32(block, 10, 0);
        dos_vesa_u16(block, 14, (uint16_t)DOS_VESA_MODES_OFF);
        dos_vesa_u16(block, 16, (uint16_t)DOS_VESA_SCRATCH_SEG);
        dos_vesa_u16(block, 18, 16);
        for (i = 0; oem_text[i] != 0; i++)
            dos_w8(dos, oem + i, (uint8_t)oem_text[i]);
        dos_w8(dos, oem + i, 0);
        dos_w16(dos, modes, DOS_VESA_MODE_640x480x8);
        dos_w16(dos, modes + 2u, 0xffffu);
        dos_w8(dos, base + DOS_VESA_WINFUNC_OFF, 0xcbu);
        dos_copy_to_guest(dos, cpu->es, di, block, sizeof(block));
        set_ax(cpu, 0x004fu);
        return 0;
    }
    if (al == 0x01) {
        if (cx != DOS_VESA_MODE_640x480x8) {
            set_ax(cpu, 0x014fu);
            return 0;
        }
        memset(block, 0, sizeof(block));
        dos_vesa_u16(block, 0, 0x009bu);
        block[2] = 0x03;
        block[3] = 0x05;
        dos_vesa_u16(block, 4, 64);
        dos_vesa_u16(block, 6, 64);
        dos_vesa_u16(block, 8, 0xa000u);
        dos_vesa_u16(block, 10, 0xa000u);
        dos_vesa_u16(block, 12, (uint16_t)DOS_VESA_WINFUNC_OFF);
        dos_vesa_u16(block, 14, (uint16_t)DOS_VESA_SCRATCH_SEG);
        dos_vesa_u16(block, 16, 640);
        dos_vesa_u16(block, 18, 640);
        dos_vesa_u16(block, 20, 480);
        block[22] = 8;
        block[23] = 16;
        block[24] = 1;
        block[25] = 8;
        block[26] = 5;
        block[27] = 4;
        block[28] = 1;
        block[29] = 0;
        dos_vesa_u32(block, 40, DOS_VESA_FB_LINEAR);
        dos_vesa_u32(block, 44, 0);
        dos_vesa_u16(block, 48, 0);
        {
            uint32_t stub = dos_lin(dos, (uint16_t)DOS_VESA_SCRATCH_SEG,
                                    (uint16_t)DOS_VESA_WINFUNC_OFF);
            static const uint8_t code[] = { 0x50, 0xb8, 0x05, 0x4f,
                                             0xcd, 0x10, 0x58, 0xcb };
            for (i = 0; i < sizeof(code); i++)
                dos_w8(dos, stub + i, code[i]);
        }
        dos_copy_to_guest(dos, cpu->es, di, block, sizeof(block));
        set_ax(cpu, 0x004fu);
        return 0;
    }
    if (al == 0x02) {
        uint16_t requested = bx & 0x0fffu;
        if (requested != DOS_VESA_MODE_640x480x8) {
            set_ax(cpu, 0x014fu);
            return 0;
        }
        dos->vesa_mode = requested;
        dos->text_mode = 0;
        dos->vesa_framebuffer = NULL;
        dos->vesa_fb_size = 0;
        if (dos->platform.video_set_mode) {
            dos->vesa_framebuffer =
                dos->platform.video_set_mode(dos->platform.ctx, 640, 480, 8);
            if (dos->vesa_framebuffer) {
                dos->vesa_fb_size = DOS_VESA_FB_SIZE;
                memset(dos->vesa_framebuffer, 0, dos->vesa_fb_size);
            }
        }
        dos->vesa_bank[0] = 0;
        dos->vesa_bank[1] = 0;
        if ((uint64_t)DOS_VESA_WINDOW_B + DOS_VESA_WINDOW_SIZE <=
            dos->memory_size)
            memset(dos->memory + DOS_VESA_WINDOW_A, 0,
                   (size_t)DOS_VESA_WINDOW_SIZE * 2u);
        else if ((uint64_t)DOS_VESA_WINDOW_A + DOS_VESA_WINDOW_SIZE <=
                 dos->memory_size)
            memset(dos->memory + DOS_VESA_WINDOW_A, 0,
                   DOS_VESA_WINDOW_SIZE);
        dos_w8(dos, 0x0449u, 0x13);
        dos_w8(dos, 0x044au, 80);
        dos_w8(dos, 0x0484u, 29);
        dos_w8(dos, 0x0485u, 16);
        set_ax(cpu, 0x004fu);
        return 0;
    }
    if (al == 0x03) {
        set_bx(cpu, dos->vesa_mode);
        set_ax(cpu, 0x004fu);
        return 0;
    }
    if (al == 0x04) {
        set_ax(cpu, 0x004fu);
        return 0;
    }
    if (al == 0x05) {
        if (bx > 1u) {
            set_ax(cpu, 0x014fu);
            return 0;
        }
        if ((uint64_t)dx * 0x10000u >= 0x4b000u) {
            set_ax(cpu, 0x014fu);
            return 0;
        }
        if (dos->memory_size >= 0xc0000u) {
            dos_vesa_switch_bank(dos, bx, dx);
            set_ax(cpu, 0x004fu);
        } else {
            set_ax(cpu, 0x014fu);
        }
        return 0;
    }
    if (al == 0x08) {
        set_ax(cpu, 0x004fu);
        return 0;
    }
    if (al == 0x09) {
        uint8_t bl = get_bl(cpu);
        uint16_t count = get_cx(cpu);
        uint16_t first = get_dx(cpu);
        if (bl == 0x00 || bl == 0x80) {
            unsigned i;
            if (bl == 0x80) {
                count = 256;
                first = 0;
            }
            for (i = 0; i < count; i++) {
                uint32_t lin = dos_lin(dos, cpu->es,
                                       (uint16_t)(di + i * 3u));
                dos_set_dac(dos, first + i, dos_r8(dos, lin),
                            dos_r8(dos, lin + 1u), dos_r8(dos, lin + 2u));
            }
        }
        set_ax(cpu, 0x004fu);
        return 0;
    }
    set_ax(cpu, 0x024fu);
    return 0;
}

static int dos_int10(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint8_t ah = get_ah(cpu);
    uint8_t al = get_al(cpu);
    switch (ah) {
        case 0x00:
            if (al == 3 || al == 7 || al == 0) {
                dos_text_init(dos);
                return 0;
            }
            if (al == 0x13) {
                dos_mode13_init(dos);
                return 0;
            }
            dos_w8(dos, 0x0449u, al);
            dos_w8(dos, 0x044au, 80);
            dos_w8(dos, 0x0450u, 0);
            return 0;
        case 0x02:
            dos->text_row = (int)(get_dx(cpu) >> 8);
            dos->text_col = (int)(get_dx(cpu) & 0xffu);
            if (dos->text_row < 0) dos->text_row = 0;
            if (dos->text_col < 0) dos->text_col = 0;
            if (dos->text_row >= DOS_TEXT_ROWS) dos->text_row = DOS_TEXT_ROWS - 1;
            if (dos->text_col >= DOS_TEXT_COLS) dos->text_col = DOS_TEXT_COLS - 1;
            dos_w8(dos, 0x0450u, (uint8_t)dos->text_row);
            dos_w8(dos, 0x0451u, (uint8_t)dos->text_col);
            return 0;
        case 0x03:
            set_dx(cpu, (uint16_t)((dos->text_row << 8) | dos->text_col));
            set_cx(cpu, 0x0607u);
            return 0;
        case 0x05:
            if (al == 0) dos_w8(dos, 0x0450u, 0);
            else dos_w8(dos, 0x0450u, al);
            return 0;
        case 0x0e:
            if (dos->text_mode) dos_text_putc(dos, al, DOS_TEXT_ATTR);
            else dos_console_putc(dos, al);
            return 0;
        case 0x0f: {
            uint8_t mode = dos_r8(dos, 0x0449u);
            uint8_t cols = dos_r8(dos, 0x044au);
            set_ax(cpu, (uint16_t)((uint16_t)cols << 8) | mode);
            cpu->r[CPU16_REG_BX] =
                (cpu->r[CPU16_REG_BX] & ~0xff0000u) |
                ((uint32_t)dos_r8(dos, 0x0462u) << 8);
            return 0;
        }
        case 0x1a:
            if (al == 0) {
                set_ax(cpu, 0x001au);
                set_bx(cpu, 0x0008u);
            }
            return 0;
        case 0x10:
            return dos_int10_palette(dos);
        case 0x11:
            if (al == 0x30) {
                unsigned bh = get_bh(cpu);
                uint32_t base = dos_lin(dos, (uint16_t)DOS_VESA_SCRATCH_SEG, 0);
                dos_build_fonts(dos);
                cpu->es = (uint16_t)DOS_VESA_SCRATCH_SEG;
                if (bh == 0x06) {
                    set_bp(cpu, (uint16_t)DOS_FONT8X16_OFF);
                    set_cx(cpu, 16);
                    set_dx(cpu, 30);
                } else {
                    set_bp(cpu, (uint16_t)DOS_FONT8X8_OFF);
                    set_cx(cpu, 8);
                    set_dx(cpu, 60);
                }
                (void)base;
            }
            return 0;
        case 0x12:
            if (al == 0x10) {
                set_bx(cpu, 0x0000u);
            }
            return 0;
        case 0x4f:
            return dos_int10_vesa(dos);
        case 0x5f:
        case 0x6f:
            return 0;
        default:
            return 0;
    }
}

static int dos_int16(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint8_t ah = get_ah(cpu);
    if (ah == 0x00 || ah == 0x10) {
        int ch;
        unsigned scan;
        if (dos_console_get_event(dos, 1, &ch, &scan) < 0) {
            set_ax(cpu, 0);
        } else if (scan != 0) {
            set_ax(cpu, (uint16_t)(scan << 8));
        } else {
            set_ax(cpu, (uint16_t)(uint8_t)ch);
        }
        return 0;
    }
    if (ah == 0x01 || ah == 0x11) {
        int ch;
        unsigned scan;
        if (dos_console_get_event(dos, 0, &ch, &scan) < 0) {
            set_zf(cpu, 1);
            set_ax(cpu, 0);
        } else {
            dos->pending_key = ch;
            dos->pending_scan = scan;
            set_zf(cpu, 0);
            if (scan != 0)
                set_ax(cpu, (uint16_t)(scan << 8));
            else
                set_ax(cpu, (uint16_t)(uint8_t)ch);
        }
        return 0;
    }
    if (ah == 0x02) {
        int ch;
        unsigned scan;
        if (dos_console_get_event(dos, 0, &ch, &scan) < 0) {
            set_ax(cpu, 0);
        } else {
            dos->pending_key = ch;
            dos->pending_scan = scan;
            if (scan != 0) set_ax(cpu, (uint16_t)(scan << 8));
            else set_ax(cpu, (uint16_t)(uint8_t)ch);
        }
        return 0;
    }
    if (ah == 0x03 || ah == 0x05) {
        set_ax(cpu, 0);
        return 0;
    }
    return 0;
}
static int dos_int1a(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint8_t ah = get_ah(cpu);
    if (ah == 0x00) {
        dos_update_clock(dos);
        uint32_t ticks = dos_r32(dos, 0x046cu);
        set_cx(cpu, (uint16_t)(ticks >> 16));
        set_dx(cpu, (uint16_t)(ticks & 0xffffu));
        set_al(cpu, 0);
        set_cf(cpu, 0);
        return 0;
    }
    if (ah == 0x02) {
        set_cx(cpu, 0);
        set_dx(cpu, 0);
        set_cf(cpu, 0);
        return 0;
    }
    return 0;
}

static int dos_int33(dos_t *dos) {
    cpu16_t *cpu = &dos->cpu;
    uint16_t ax = get_ax(cpu);
    uint16_t bx = get_bx(cpu);
    uint16_t cx = get_cx(cpu);
    uint16_t dx = get_dx(cpu);
    if (dos->platform.mouse_query &&
        dos->platform.mouse_query(dos->platform.ctx, ax, &ax, &bx, &cx, &dx)) {
        set_ax(cpu, ax);
        set_bx(cpu, bx);
        set_cx(cpu, cx);
        set_dx(cpu, dx);
        return 0;
    }
    if ((ax & 0xff00u) == 0 && (ax & 0xffu) == 0) {
        set_ax(cpu, 0xffffu);
        set_bx(cpu, 2);
    }
    return 0;
}

static int dos_int11(dos_t *dos) {
    set_ax(&dos->cpu, 0);
    set_bx(&dos->cpu, 0x0021u);
    return 0;
}

static int dos_int12(dos_t *dos) {
    set_ax(&dos->cpu, 640);
    return 0;
}

static int dos_builtin_int(cpu16_t *cpu, uint8_t vector) {
    dos_t *dos = (dos_t *)cpu->platform.ctx;
    switch (vector) {
        case 0x10: return dos_int10(dos);
        case 0x11: return dos_int11(dos);
        case 0x12: return dos_int12(dos);
        case 0x16: return dos_int16(dos);
        case 0x1a: return dos_int1a(dos);
        case 0x20:
            dos->exit_code = 0;
            dos->exit_requested = 1;
            cpu->stopped = 1;
            return 1;
        case 0x21: return dos_int21(dos);
        case 0x27:
            dos->exit_code = 0;
            dos->exit_requested = 1;
            cpu->stopped = 1;
            return 1;
        case 0x33: return dos_int33(dos);
        default: return 0;
    }
}

void dos_init(dos_t *dos, uint8_t *memory, uint32_t memory_size,
              dos_platform_t platform) {
    cpu16_platform_t cpu_platform;
    unsigned i;

    memset(dos, 0, sizeof(*dos));
    if (memory_size > CPU16_MEMORY_SIZE) memory_size = CPU16_MEMORY_SIZE;
    if (memory_size) memset(memory, 0, memory_size);
    dos->memory = memory;
    dos->memory_size = memory_size;
    dos->platform = platform;
    dos->psp_seg = DOS_PSP_SEG;
    dos->load_seg = DOS_LOAD_SEG;
    dos->top_seg = DOS_TOP_SEG;
    dos->program_end_seg = DOS_TOP_SEG;
    dos->min_program_end_seg = DOS_LOAD_SEG;
    dos->env_seg = DOS_ENV_SEG;
    dos->dta_off = 0x80;
    dos->dta_seg = DOS_PSP_SEG;
    dos->current_drive = 2;
    dos->pending_key = -1;
    dos->vesa_mode = 0x0003u;
    memset(dos->finds, 0, sizeof(dos->finds));
    for (i = 0; i < DOS_MAX_HANDLES; i++) {
        dos->files[i].used = 0;
        dos->files[i].backend = -1;
    }
    memset(&cpu_platform, 0, sizeof(cpu_platform));
    cpu_platform.ctx = dos;
    cpu_platform.io_in = dos_io_in;
    cpu_platform.io_out = dos_io_out;
    cpu_platform.builtin_int = dos_builtin_int;
    cpu_platform.mem_read_hook = dos_vga_mem_read;
    cpu_platform.mem_write_hook = dos_vga_mem_write;
    cpu16_init(&dos->cpu, memory, memory_size, cpu_platform);
    for (i = 0; i < 32; i++) dos->allocs[i].used = 0;
    dos_init_ivt(dos);
    dos_w8(dos, 0x0449u, 3);
    dos_w8(dos, 0x044au, 80);
    dos_w8(dos, 0x044cu, 80);
    dos_w8(dos, 0x044du, 25);
    dos_w8(dos, 0x0462u, 0);
    dos_update_clock(dos);
    dos_text_init(dos);
}

static int dos_fail(char *error, size_t cap, const char *message) {
    if (error && cap) {
        size_t i = 0;
        while (message[i] && i + 1 < cap) {
            error[i] = message[i];
            i++;
        }
        error[i] = 0;
    }
    return -1;
}

static void dos_fill_argv_tail(dos_t *dos, int argc, char **argv) {
    dos_psp_init(dos, argc, argv);
}

int dos_load_mz(dos_t *dos, const uint8_t *data, size_t size, int argc,
                char **argv, char *error, size_t error_cap) {
    uint16_t e_cblp, e_cp, e_crlc, e_cparhdr, e_minalloc, e_ss, e_sp;
    uint16_t e_ip, e_cs, e_lfarlc;
    uint32_t header_size;
    uint32_t module_size;
    uint32_t load_linear;
    uint32_t load_end_seg;
    uint32_t stack_top_seg;
    uint16_t stack_seg;
    unsigned i;

    if (size < 28 || data[0] != 'M' || data[1] != 'Z')
        return dos_fail(error, error_cap, "not an MZ image");
    e_cblp = (uint16_t)(data[2] | ((uint16_t)data[3] << 8));
    e_cp = (uint16_t)(data[4] | ((uint16_t)data[5] << 8));
    e_crlc = (uint16_t)(data[6] | ((uint16_t)data[7] << 8));
    e_cparhdr = (uint16_t)(data[8] | ((uint16_t)data[9] << 8));
    e_minalloc = (uint16_t)(data[10] | ((uint16_t)data[11] << 8));
    e_ss = (uint16_t)(data[14] | ((uint16_t)data[15] << 8));
    e_sp = (uint16_t)(data[16] | ((uint16_t)data[17] << 8));
    e_ip = (uint16_t)(data[20] | ((uint16_t)data[21] << 8));
    e_cs = (uint16_t)(data[22] | ((uint16_t)data[23] << 8));
    e_lfarlc = (uint16_t)(data[24] | ((uint16_t)data[25] << 8));

    if (e_cparhdr < 2) return dos_fail(error, error_cap, "bad MZ header size");
    header_size = (uint32_t)e_cparhdr * 16u;
    if (header_size > size || header_size > dos->memory_size)
        return dos_fail(error, error_cap, "MZ header exceeds file");
    module_size = (uint32_t)(size - header_size);
    if ((uint64_t)e_cp * 512u < module_size && e_cp != 0)
        module_size = (uint32_t)e_cp * 512u -
                      (e_cblp ? (uint32_t)(512u - e_cblp) : 0u);
    if (module_size > dos->memory_size - (uint32_t)(dos->load_seg << 4))
        return dos_fail(error, error_cap, "MZ image exceeds guest memory");
    if (e_lfarlc > header_size ||
        (uint64_t)e_lfarlc + (uint64_t)e_crlc * 4u > header_size)
        return dos_fail(error, error_cap, "MZ relocation table out of header");

    dos_init_ivt(dos);
    dos_fill_argv_tail(dos, argc, argv);
    load_linear = (uint32_t)dos->load_seg << 4;
    if ((uint64_t)load_linear + module_size > dos->memory_size)
        return dos_fail(error, error_cap, "MZ image exceeds memory");
    memcpy(dos->memory + load_linear, data + header_size, module_size);

    for (i = 0; i < e_crlc; i++) {
        uint32_t reloc_entry = (uint32_t)e_lfarlc + i * 4u;
        uint16_t module_offset;
        uint16_t module_segment;
        uint32_t module_target;
        uint32_t target;
        uint16_t value;
        module_offset = (uint16_t)(data[reloc_entry] |
                                   ((uint16_t)data[reloc_entry + 1u] << 8));
        module_segment = (uint16_t)(data[reloc_entry + 2u] |
                                    ((uint16_t)data[reloc_entry + 3u] << 8));
        module_target = ((uint32_t)module_segment << 4) + module_offset;
        if ((uint64_t)module_target + 2u > module_size)
            return dos_fail(error, error_cap, "MZ relocation outside image");
        target = load_linear + module_target;
        if (target + 2u > dos->memory_size)
            return dos_fail(error, error_cap, "MZ relocation outside memory");
        value = dos_r16(dos, target);
        dos_w16(dos, target, (uint16_t)(value + dos->load_seg));
    }

    load_end_seg = ((uint32_t)dos->load_seg +
                    ((module_size + 15u) / 16u));
    stack_seg = (uint16_t)(dos->load_seg + e_ss);
    stack_top_seg = (uint32_t)stack_seg + ((uint32_t)e_sp + 15u) / 16u;
    if (stack_top_seg > dos->top_seg || load_end_seg > dos->top_seg)
        return dos_fail(error, error_cap, "MZ image does not fit below video");
    dos->min_program_end_seg = (uint16_t)load_end_seg;
    if ((uint32_t)dos->load_seg + e_minalloc > dos->min_program_end_seg)
        dos->min_program_end_seg = (uint16_t)(dos->load_seg + e_minalloc);
    if (stack_top_seg > dos->min_program_end_seg)
        dos->min_program_end_seg = (uint16_t)stack_top_seg;
    if (dos->min_program_end_seg < (uint16_t)(dos->psp_seg + 0x10u))
        dos->min_program_end_seg = (uint16_t)(dos->psp_seg + 0x10u);
    dos->program_end_seg = dos->top_seg;
    dos_w16(dos, dos_lin(dos, dos->psp_seg, 2), dos->top_seg);

    dos->cpu.cs = (uint16_t)(dos->load_seg + e_cs);
    dos->cpu.ip = e_ip;
    dos->cpu.ds = dos->psp_seg;
    dos->cpu.es = dos->psp_seg;
    dos->cpu.ss = stack_seg;
    dos->cpu.r[CPU16_REG_SP] = e_sp;
    dos->cpu.r[CPU16_REG_AX] = 0;
    dos->cpu.r[CPU16_REG_BX] = 0;
    dos->cpu.r[CPU16_REG_CX] = 0;
    dos->cpu.r[CPU16_REG_DX] = 0;
    dos->cpu.r[CPU16_REG_SI] = 0;
    dos->cpu.r[CPU16_REG_DI] = 0;
    dos->cpu.r[CPU16_REG_BP] = 0;
    dos->cpu.flags = 0x0202u;
    return 0;
}

int dos_load_com(dos_t *dos, const uint8_t *data, size_t size, int argc,
                 char **argv, char *error, size_t error_cap) {
    uint32_t psp_linear = (uint32_t)dos->psp_seg << 4;
    uint32_t load_linear = psp_linear + 0x100u;
    uint32_t code_end;
    if (size == 0 || size > 0xff00u - 0x100u)
        return dos_fail(error, error_cap, "COM image too large");
    dos_init_ivt(dos);
    dos_fill_argv_tail(dos, argc, argv);
    if ((uint64_t)load_linear + size > dos->memory_size)
        return dos_fail(error, error_cap, "COM image exceeds memory");
    memcpy(dos->memory + load_linear, data, size);
    code_end = load_linear + (uint32_t)size;
    if (code_end > (uint32_t)dos->top_seg << 4)
        return dos_fail(error, error_cap, "COM image exceeds conventional memory");
    dos->load_seg = dos->psp_seg;
    dos->min_program_end_seg = (uint16_t)(dos->psp_seg + 0x1000u);
    if (code_end > (uint32_t)dos->min_program_end_seg << 4)
        dos->min_program_end_seg =
            (uint16_t)(dos->psp_seg + (uint16_t)((0x100u + size + 15u) / 16u));
    dos->program_end_seg = dos->top_seg;
    dos_w16(dos, dos_lin(dos, dos->psp_seg, 2), dos->top_seg);
    dos->cpu.cs = dos->psp_seg;
    dos->cpu.ds = dos->psp_seg;
    dos->cpu.es = dos->psp_seg;
    dos->cpu.ss = dos->psp_seg;
    dos->cpu.ip = 0x0100;
    dos->cpu.r[CPU16_REG_SP] = 0xfffe;
    dos->cpu.r[CPU16_REG_AX] = 0;
    dos->cpu.r[CPU16_REG_BX] = 0;
    dos->cpu.r[CPU16_REG_CX] = 0;
    dos->cpu.r[CPU16_REG_DX] = 0;
    dos->cpu.r[CPU16_REG_SI] = 0;
    dos->cpu.r[CPU16_REG_DI] = 0;
    dos->cpu.r[CPU16_REG_BP] = 0;
    dos->cpu.flags = 0x0202u;
    return 0;
}

int dos_run(dos_t *dos, uint64_t instruction_budget) {
    int rc = cpu16_run(&dos->cpu, instruction_budget);
    dos_vesa_flush(dos);
    if (rc == CPU16_STOPPED) return 0;
    return rc;
}
