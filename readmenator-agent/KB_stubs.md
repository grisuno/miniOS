# Subsystem: stubs

## tests/stubs/kernel.h
- Doc: Docstring: Host-test stand-in for headers/kernel.h (tests/stubs first on
- Layer: testing
- Language: h
- Symbols:
  - `irqflags_t` (type_alias, line 77) `typedef unsigned long irqflags_t;`
  - `observe` (function, line 8) `* the tests must observe (fed scancodes, queued bytes, registered devices)
 * is recorded in vari...`
  - `__attribute__` (function, line 30) `static __attribute__((unused)) void kfree(void *p)`
  - `__attribute__` (function, line 34) `static __attribute__((unused)) void *kmalloc_aligned(unsigned long size, unsigned long align)`
  - `__attribute__` (function, line 51) `static __attribute__((unused)) int kprintf(const char *fmt, ...)`
  - `__attribute__` (function, line 60) `static __attribute__((unused)) int kmm_make_uncached(unsigned long phys, unsigned long len)`
  - `__attribute__` (function, line 66) `static __attribute__((unused)) unsigned long kmm_map_device(unsigned long phys,
                 ...`
  - `__attribute__` (function, line 74) `static __attribute__((unused)) unsigned long ktime_ms(void)`
  - `__attribute__` (function, line 80) `static __attribute__((unused)) irqflags_t spin_save_irq(void)`
  - `__attribute__` (function, line 84) `static __attribute__((unused)) void spin_restore_irq(irqflags_t flags)`
  - `stub_ms_now` (variable, line 72) `extern unsigned long stub_ms_now;`
  - `TEST_STUB_KERNEL_H` (macro, line 14) `#define TEST_STUB_KERNEL_H`
  - `PCI_MMIO_SIZE` (macro, line 22) `#define PCI_MMIO_SIZE`
  - `kmemset` (macro, line 48) `#define kmemset`
  - `kmemcpy` (macro, line 49) `#define kmemcpy`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`

## tests/stubs/settings_stub.c
- Doc: Docstring: tests/stubs/settings_stub.c -- Host-test stand-in for the
- Layer: testing
- Language: c
- Symbols:
  - `settings_pointer_buttons` (function, line 9) `int settings_pointer_buttons(int buttons)`
  - `settings_pointer_wheel` (function, line 11) `int settings_pointer_wheel(int ticks)`
  - `settings_pointer_scale` (function, line 13) `int settings_pointer_scale(int axis, int delta)`
