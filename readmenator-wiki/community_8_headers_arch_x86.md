# headers/arch/x86

*Community 8 | 7 files | cohesion 0.70*

## Definition

This community groups 7 file(s) rooted at `headers/arch/x86` with dominant language h (cohesion 0.70). Central symbols: `ARCH_ARM64_PLATFORM_H`, `ARCH_COMMON_PLATFORM_H`, `ARCH_HEAP_BASE`, `ARCH_NAME`, `ARCH_PLATFORM_H`, `ARCH_PORT_IO_H`, `ARCH_RISCV64_PLATFORM_H`, `ARCH_TEXT_BASE`. Core file: `headers/arch/x86/platform.h` (21 symbols). Documented purpose: Docstring: AArch64 platform services behind architecture-neutral names..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/arm64/platform.h` | h | utility | 3 | yes |
| `headers/arch/common/platform.h` | h | utility | 12 | yes |
| `headers/arch/platform.h` | h | utility | 1 | yes |
| `headers/arch/port_io.h` | h | utility | 1 | yes |
| `headers/arch/riscv64/platform.h` | h | utility | 3 | yes |
| `headers/arch/x86/platform.h` | h | utility | 21 | yes |
| `headers/arch/x86/port_io.h` | h | utility | 9 | yes |

## Key Symbols

- `ARCH_ARM64_PLATFORM_H` (macro, `headers/arch/arm64/platform.h:3`) `#define ARCH_ARM64_PLATFORM_H`
- `ARCH_NAME` (macro, `headers/arch/arm64/platform.h:8`) `#define ARCH_NAME`
- `arch_copy_bytes` (function, `headers/arch/arm64/platform.h:13`) `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` - Docstring: Copy n bytes between areas that do not overlap, 16 at a time when both are aligned: the d
- `ARCH_COMMON_PLATFORM_H` (macro, `headers/arch/common/platform.h:8`) `#define ARCH_COMMON_PLATFORM_H`
- `ARCH_TEXT_CELLS` (macro, `headers/arch/common/platform.h:10`) `#define ARCH_TEXT_CELLS`
- `port_text_cells` (variable, `headers/arch/common/platform.h:13`) `extern volatile char port_text_cells[ARCH_TEXT_CELLS * 2];` - Docstring: Platform services every device-tree port shares.  There is no text-mode adapter: the text
- `ARCH_TEXT_BASE` (macro, `headers/arch/common/platform.h:14`) `#define ARCH_TEXT_BASE`
- `port_heap_start` (variable, `headers/arch/common/platform.h:17`) `extern char port_heap_start[];` - There is no text-mode adapter: the text console draws into a plain memory buffer that nothing displa
- `ARCH_HEAP_BASE` (macro, `headers/arch/common/platform.h:18`) `#define ARCH_HEAP_BASE`
- `arch_ram_top` (function, `headers/arch/common/platform.h:21`) `unsigned long arch_ram_top(void);` - #ifndef ARCH_COMMON_PLATFORM_H #define ARCH_COMMON_PLATFORM_H #define ARCH_TEXT_CELLS (80 * 25) /**
- `arch_text_cursor_move` (function, `headers/arch/common/platform.h:23`) `static inline void arch_text_cursor_move(unsigned short pos)`
- `arch_text_cursor_show` (function, `headers/arch/common/platform.h:27`) `static inline void arch_text_cursor_show(int on)`
- `arch_palette_read` (function, `headers/arch/common/platform.h:32`) `static inline void arch_palette_read(unsigned char pal[768])` - #define ARCH_HEAP_BASE ((unsigned long)port_heap_start) /** Docstring: End of the RAM bank the kerne
- `arch_palette_write` (function, `headers/arch/common/platform.h:38`) `static inline void arch_palette_write(int first, const unsigned char *rgb, int c` - (void)pos; } static inline void arch_text_cursor_show(int on) { (void)on; } /** Docstring: No indexe
- `arch_fill_quads` (function, `headers/arch/common/platform.h:46`) `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long` - Docstring: Store q copies of a 64-bit pattern; returns the end. Works * at any alignment, fastest at
- `ARCH_PLATFORM_H` (macro, `headers/arch/platform.h:4`) `#define ARCH_PLATFORM_H`
- `ARCH_PORT_IO_H` (macro, `headers/arch/port_io.h:7`) `#define ARCH_PORT_IO_H`
- `ARCH_RISCV64_PLATFORM_H` (macro, `headers/arch/riscv64/platform.h:3`) `#define ARCH_RISCV64_PLATFORM_H`
- `ARCH_NAME` (macro, `headers/arch/riscv64/platform.h:8`) `#define ARCH_NAME`
- `arch_copy_bytes` (function, `headers/arch/riscv64/platform.h:12`) `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` - Docstring: Copy n bytes between areas that do not overlap, 32 at a time * when both are aligned: the
- `ARCH_X86_PLATFORM_H` (macro, `headers/arch/x86/platform.h:7`) `#define ARCH_X86_PLATFORM_H`
- `ARCH_NAME` (macro, `headers/arch/x86/platform.h:10`) `#define ARCH_NAME`
- `ARCH_TEXT_BASE` (macro, `headers/arch/x86/platform.h:16`) `#define ARCH_TEXT_BASE`
- `ARCH_HEAP_BASE` (macro, `headers/arch/x86/platform.h:18`) `#define ARCH_HEAP_BASE`
- `VGA_CRTC_INDEX` (macro, `headers/arch/x86/platform.h:20`) `#define VGA_CRTC_INDEX`
- `VGA_CRTC_DATA` (macro, `headers/arch/x86/platform.h:21`) `#define VGA_CRTC_DATA`
- `VGA_CRTC_CURSOR_START` (macro, `headers/arch/x86/platform.h:22`) `#define VGA_CRTC_CURSOR_START`
- `VGA_CRTC_CURSOR_HI` (macro, `headers/arch/x86/platform.h:23`) `#define VGA_CRTC_CURSOR_HI`
- `VGA_CRTC_CURSOR_LO` (macro, `headers/arch/x86/platform.h:24`) `#define VGA_CRTC_CURSOR_LO`
- `VGA_CRTC_CURSOR_OFF` (macro, `headers/arch/x86/platform.h:25`) `#define VGA_CRTC_CURSOR_OFF`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 7
- Cross-boundary resolved imports (EXTRACTED): 3

## Connections

- [EXTRACTED] depends_on community 8 <-> 0 (strength 0.9): Extracted import edge crosses communities: headers/arch/x86/platform.h imports headers/arch/x86/boot/bootdefs.h.

## Risks

- [taint critical] `kernel/exec_image.c` -> `headers/arch/platform.h` via `exec` (3 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/port_io.h` via `exec` (3 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/x86/platform.h` via `exec` (4 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/riscv64/platform.h` via `exec` (4 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/arm64/platform.h` via `exec` (4 hops)
- [taint critical] `kernel/exec_image.c` -> `headers/arch/x86/port_io.h` via `exec` (4 hops)
- [dataflow DEAD_STORE] `headers/arch/riscv64/platform.h:17` `arch_copy_bytes` `w`: `w` assigned at line 17 but never read afterwards.

## Open Questions

- What would break if the most connected file in headers/arch/x86 changed?
- Should headers/arch/x86 be split, given cohesion 0.70?

## Sources

- `headers/arch/arm64/platform.h`
- `headers/arch/common/platform.h`
- `headers/arch/platform.h`
- `headers/arch/port_io.h`
- `headers/arch/riscv64/platform.h`
- `headers/arch/x86/platform.h`
- `headers/arch/x86/port_io.h`
