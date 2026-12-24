# headers: kernel

*Community 6 | 11 files | cohesion 0.46*

## Definition

This community groups 11 file(s) rooted at `headers` with dominant language h (cohesion 0.46). Central symbols: `ALIGN_UP`, `ARCH_ARM64_PLATFORM_H`, `ARCH_HEAP_BASE`, `ARCH_NAME`, `ARCH_PLATFORM_H`, `ARCH_PORT_IO_H`, `ARCH_TEXT_BASE`, `ARCH_TEXT_CELLS`. Core file: `headers/kernel.h` (428 symbols). Documented purpose: Docstring: AArch64 platform services behind architecture-neutral names..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/arch/arm64/platform.h` | h | utility | 14 | yes |
| `headers/arch/platform.h` | h | utility | 1 | yes |
| `headers/arch/port_io.h` | h | utility | 1 | yes |
| `headers/arch/x86/platform.h` | h | utility | 21 | yes |
| `headers/arch/x86/port_io.h` | h | utility | 9 | yes |
| `headers/editor.h` | h | utility | 2 | yes |
| `headers/kernel.h` | h | utility | 428 | yes |
| `headers/ldso.h` | h | utility | 45 | yes |
| `kernel/editor.c` | c | utility | 22 | yes |
| `kernel/ldso_parse.c` | c | utility | 20 | yes |
| `tests/test_ldso.c` | c | testing | 12 | yes |

## Key Symbols

- `ARCH_ARM64_PLATFORM_H` (macro, `headers/arch/arm64/platform.h:8`) `#define ARCH_ARM64_PLATFORM_H`
- `ARCH_NAME` (macro, `headers/arch/arm64/platform.h:11`) `#define ARCH_NAME`
- `ARCH_TEXT_CELLS` (macro, `headers/arch/arm64/platform.h:13`) `#define ARCH_TEXT_CELLS`
- `arm64_text_cells` (variable, `headers/arch/arm64/platform.h:16`) `extern volatile char arm64_text_cells[ARCH_TEXT_CELLS * 2];` - There is no text-mode adapter: the text console draws into a plain memory buffer that nothing displa
- `ARCH_TEXT_BASE` (macro, `headers/arch/arm64/platform.h:17`) `#define ARCH_TEXT_BASE`
- `arm64_heap_start` (variable, `headers/arch/arm64/platform.h:20`) `extern char arm64_heap_start[];` - #ifndef ARCH_ARM64_PLATFORM_H #define ARCH_ARM64_PLATFORM_H /** Docstring: Name reported by minifetc
- `ARCH_HEAP_BASE` (macro, `headers/arch/arm64/platform.h:21`) `#define ARCH_HEAP_BASE`
- `arch_ram_top` (function, `headers/arch/arm64/platform.h:24`) `unsigned long arch_ram_top(void);` - /** Docstring: Name reported by minifetch and uname. #define ARCH_NAME "arm64" #define ARCH_TEXT_CEL
- `arch_text_cursor_move` (function, `headers/arch/arm64/platform.h:26`) `static inline void arch_text_cursor_move(unsigned short pos)`
- `arch_text_cursor_show` (function, `headers/arch/arm64/platform.h:30`) `static inline void arch_text_cursor_show(int on)`
- `arch_palette_read` (function, `headers/arch/arm64/platform.h:35`) `static inline void arch_palette_read(unsigned char pal[768])` - #define ARCH_HEAP_BASE ((unsigned long)arm64_heap_start) /** Docstring: End of the RAM bank the kern
- `arch_palette_write` (function, `headers/arch/arm64/platform.h:41`) `static inline void arch_palette_write(int first, const unsigned char *rgb, int c` - (void)pos; } static inline void arch_text_cursor_show(int on) { (void)on; } /** Docstring: No indexe
- `arch_copy_bytes` (function, `headers/arch/arm64/platform.h:50`) `static inline void arch_copy_bytes(void *dst, const void *src, unsigned long n)` - Docstring: Copy n bytes between areas that do not overlap, 16 at a time when both are aligned: the d
- `arch_fill_quads` (function, `headers/arch/arm64/platform.h:73`) `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long` - Docstring: Store q copies of a 64-bit pattern; returns the end. Works * at any alignment, fastest at
- `ARCH_PLATFORM_H` (macro, `headers/arch/platform.h:4`) `#define ARCH_PLATFORM_H`
- `ARCH_PORT_IO_H` (macro, `headers/arch/port_io.h:7`) `#define ARCH_PORT_IO_H`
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
- `VGA_DAC_READ_INDEX` (macro, `headers/arch/x86/platform.h:26`) `#define VGA_DAC_READ_INDEX`
- `VGA_DAC_WRITE_INDEX` (macro, `headers/arch/x86/platform.h:27`) `#define VGA_DAC_WRITE_INDEX`
- `VGA_DAC_DATA` (macro, `headers/arch/x86/platform.h:28`) `#define VGA_DAC_DATA`
- `VGA_DAC_BYTES` (macro, `headers/arch/x86/platform.h:29`) `#define VGA_DAC_BYTES`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 12
- Cross-boundary resolved imports (EXTRACTED): 14

## Connections

- [EXTRACTED] depends_on community 6 <-> 0 (strength 0.9): Extracted import edge crosses communities: headers/arch/x86/platform.h imports headers/arch/x86/boot/bootdefs.h.
- [EXTRACTED] depends_on community 6 <-> 1 (strength 0.9): Extracted import edge crosses communities: headers/kernel.h imports progs/minios_abi.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in headers: kernel changed?
- Should headers: kernel be split, given cohesion 0.46?

## Sources

- `headers/arch/arm64/platform.h`
- `headers/arch/platform.h`
- `headers/arch/port_io.h`
- `headers/arch/x86/platform.h`
- `headers/arch/x86/port_io.h`
- `headers/editor.h`
- `headers/kernel.h`
- `headers/ldso.h`
- `kernel/editor.c`
- `kernel/ldso_parse.c`
- `tests/test_ldso.c`
