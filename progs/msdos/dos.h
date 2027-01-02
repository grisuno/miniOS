#ifndef MSDOS_DOS_H
#define MSDOS_DOS_H

#include <stddef.h>
#include <stdint.h>

#include "cpu16.h"

#define DOS_PSP_SEG 0x1000u
#define DOS_LOAD_SEG 0x1010u
#define DOS_ENV_SEG 0x0f00u
#define DOS_TOP_SEG 0xa000u
#define DOS_MAX_FINDS 16u
#define DOS_MAX_HANDLES 32
#define DOS_MAX_ALLOCS 64
#define DOS_OPEN_READ 1u
#define DOS_OPEN_WRITE 2u
#define DOS_OPEN_CREATE 4u
#define DOS_OPEN_TRUNC 8u

typedef struct dos_platform {
    void *ctx;
    void (*console_write)(void *ctx, const uint8_t *data, unsigned len);
    int (*console_read)(void *ctx, int wait);
    int (*console_read_key)(void *ctx, int wait, int *ch, unsigned *scan);
    long (*file_open)(void *ctx, const char *path, unsigned mode);
    long (*file_read)(void *ctx, long handle, uint8_t *buf, unsigned len);
    long (*file_write)(void *ctx, long handle, const uint8_t *buf, unsigned len);
    int64_t (*file_seek)(void *ctx, long handle, int64_t offset, int whence);
    int (*file_close)(void *ctx, long handle);
    int (*file_unlink)(void *ctx, const char *path);
    int (*file_rename)(void *ctx, const char *oldpath, const char *newpath);
    int (*file_mkdir)(void *ctx, const char *path);
    int (*file_chdir)(void *ctx, const char *path);
    int (*file_getcwd)(void *ctx, char *buf, unsigned cap);
    int (*file_findfirst)(void *ctx, const char *pattern, char *name,
                          unsigned cap, unsigned *attrs, uint32_t *size,
                          long *handle);
    int (*file_findnext)(void *ctx, long handle, char *name, unsigned cap,
                         unsigned *attrs, uint32_t *size);
    int (*file_findclose)(void *ctx, long handle);
    uint32_t (*time_ms)(void *ctx);
    uint32_t (*port_in)(void *ctx, uint16_t port, unsigned width);
    void (*port_out)(void *ctx, uint16_t port, unsigned width, uint32_t value);
    int (*mouse_query)(void *ctx, int function, uint16_t *ax, uint16_t *bx,
                       uint16_t *cx, uint16_t *dx);
    uint8_t *(*video_set_mode)(void *ctx, unsigned width, unsigned height,
                               unsigned bpp);
    void (*video_set_palette)(void *ctx, unsigned index, unsigned r,
                              unsigned g, unsigned b);
} dos_platform_t;

typedef struct dos_find_slot {
    int used;
    uint16_t dta_seg;
    uint16_t dta_off;
    unsigned attrs_mask;
    long handle;
} dos_find_slot_t;

typedef struct dos_file_slot {
    int used;
    long backend;
    unsigned flags;
} dos_file_slot_t;

typedef struct dos_alloc_slot {
    int used;
    uint16_t start;
    uint16_t end;
} dos_alloc_slot_t;

typedef struct dos_machine {
    cpu16_t cpu;
    uint8_t *memory;
    uint32_t memory_size;
    dos_platform_t platform;
    uint16_t psp_seg;
    uint16_t load_seg;
    uint16_t top_seg;
    uint16_t program_end_seg;
    uint16_t min_program_end_seg;
    uint16_t env_seg;
    uint16_t dta_off;
    uint16_t dta_seg;
    int exit_code;
    int exit_requested;
    int current_drive;
    int pending_key;
    unsigned pending_scan;
    int pending_scan_phase;
    uint16_t vesa_mode;
    int text_mode;
    int text_row;
    int text_col;
    int text_dirty;
    unsigned seq_index;
    unsigned seq_regs[5];
    unsigned gc_index;
    unsigned gc_regs[16];
    unsigned crtc_index;
    unsigned crtc_regs[32];
    uint8_t vga_latch[4];
    int vga_planar;
    uint8_t *vesa_framebuffer;
    uint32_t vesa_fb_size;
    uint16_t vesa_bank[2];
    dos_find_slot_t finds[DOS_MAX_FINDS];
    dos_file_slot_t files[DOS_MAX_HANDLES];
    dos_alloc_slot_t allocs[DOS_MAX_ALLOCS];
} dos_t;

void dos_init(dos_t *dos, uint8_t *memory, uint32_t memory_size,
              dos_platform_t platform);
int dos_load_mz(dos_t *dos, const uint8_t *data, size_t size, int argc,
                char **argv, char *error, size_t error_cap);
int dos_load_com(dos_t *dos, const uint8_t *data, size_t size, int argc,
                 char **argv, char *error, size_t error_cap);
int dos_run(dos_t *dos, uint64_t instruction_budget);

#endif
