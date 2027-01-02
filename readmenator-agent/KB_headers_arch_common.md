# Subsystem: headers_arch_common

## headers/arch/common/no_ports.h
- Doc: Docstring: Port access on a machine without a port space.
- Layer: utility
- Language: h
- Symbols:
  - `hal_outb` (function, line 10) `static inline void hal_outb(unsigned short port, unsigned char val)`
  - `hal_inb` (function, line 15) `static inline unsigned char hal_inb(unsigned short port)`
  - `ARCH_COMMON_NO_PORTS_H` (macro, line 8) `#define ARCH_COMMON_NO_PORTS_H`
- Imported by: `headers/arch/arm64/hal_io.h`, `headers/arch/riscv64/hal_io.h`

## headers/arch/common/platform.h
- Doc: Docstring: Platform services every device-tree port shares.
- Layer: utility
- Language: h
- Symbols:
  - `arch_text_cursor_move` (function, line 23) `static inline void arch_text_cursor_move(unsigned short pos)`
  - `arch_text_cursor_show` (function, line 27) `static inline void arch_text_cursor_show(int on)`
  - `arch_palette_read` (function, line 32) `static inline void arch_palette_read(unsigned char pal[768])`
  - `arch_palette_write` (function, line 38) `static inline void arch_palette_write(int first, const unsigned char *rgb, int count)`
  - `arch_fill_quads` (function, line 46) `static inline void *arch_fill_quads(void *dst, unsigned long pat, unsigned long q)`
  - `arch_ram_top` (function, line 21) `unsigned long arch_ram_top(void);`
  - `port_text_cells` (variable, line 13) `extern volatile char port_text_cells[ARCH_TEXT_CELLS * 2];`
  - `port_heap_start` (variable, line 17) `extern char port_heap_start[];`
  - `ARCH_COMMON_PLATFORM_H` (macro, line 8) `#define ARCH_COMMON_PLATFORM_H`
  - `ARCH_TEXT_CELLS` (macro, line 10) `#define ARCH_TEXT_CELLS`
  - `ARCH_TEXT_BASE` (macro, line 14) `#define ARCH_TEXT_BASE`
  - `ARCH_HEAP_BASE` (macro, line 18) `#define ARCH_HEAP_BASE`
- Imported by: `headers/arch/arm64/platform.h`, `headers/arch/riscv64/platform.h`
