# Subsystem: arch_x86

## arch/x86/ap_entry.S
- Doc: SMP application-processor bootstrap stub.
- Layer: utility
- Language: S
- Symbols:
  - `ap_stub_start` (function, line 21)
  - `ap_pm` (function, line 39)
  - `ap_lm` (function, line 62)
  - `ap_patch_slot` (function, line 80)
  - `ap_gdt32` (function, line 84)
  - `ap_gdt32_ptr` (function, line 88)
  - `ap_gdt32_end` (function, line 91)
  - `ap_gdt64_ptr` (function, line 93)
  - `ap_stub_end` (function, line 98)
- Depends on: `headers/arch/x86/boot/bootdefs.h`

## arch/x86/bochs_vbe.c
- Doc: Docstring: bochs_vbe.c - mode setting for the emulated display.
- Layer: utility
- Language: c
- Symbols:
  - `dispi_read` (function, line 29) `static unsigned short dispi_read(unsigned short reg)`
  - `bochs_vbe_present` (function, line 34) `int bochs_vbe_present(void)`
  - `dispi_try` (function, line 39) `static int dispi_try(unsigned short w, unsigned short h, unsigned short bpp)`
  - `bochs_vbe_set` (function, line 49) `int bochs_vbe_set(int w, int h, int *pitch)`
  - `DISPI_INDEX_PORT` (macro, line 10) `#define DISPI_INDEX_PORT`
  - `DISPI_DATA_PORT` (macro, line 11) `#define DISPI_DATA_PORT`
  - `DISPI_REG_ID` (macro, line 12) `#define DISPI_REG_ID`
  - `DISPI_REG_XRES` (macro, line 13) `#define DISPI_REG_XRES`
  - `DISPI_REG_YRES` (macro, line 14) `#define DISPI_REG_YRES`
  - `DISPI_REG_BPP` (macro, line 15) `#define DISPI_REG_BPP`
  - `DISPI_REG_ENABLE` (macro, line 16) `#define DISPI_REG_ENABLE`
  - `DISPI_REG_VIRT_W` (macro, line 17) `#define DISPI_REG_VIRT_W`
  - `DISPI_ID_BASE` (macro, line 18) `#define DISPI_ID_BASE`
  - `DISPI_ID_MASK` (macro, line 19) `#define DISPI_ID_MASK`
  - `DISPI_OFF` (macro, line 20) `#define DISPI_OFF`
  - `DISPI_ON_LINEAR` (macro, line 21) `#define DISPI_ON_LINEAR`
  - `DISPI_BPP` (macro, line 22) `#define DISPI_BPP`
- Depends on: `headers/arch/hal_io.h`, `headers/drivers/bochs_vbe.h`

## arch/x86/ctx_sw.S
- Doc: sched_park_capture: captured the rest.
- Layer: utility
- Language: S
- Symbols:
  - `sched_park_capture` (function, line 70)
  - `switch_save_only` (function, line 82)
  - `switch_to` (function, line 91)
  - `switch_to_notrap` (function, line 134)
  - `user_trampoline` (function, line 221)
  - `fork_trampoline` (function, line 233)
  - `exec_enter` (function, line 273)
  - `resume_iretq` (function, line 302)
  - `k_run_on_stack` (function, line 342)

## arch/x86/isr_stubs.S
- Layer: testing
- Language: S
- Symbols:
  - `tf_rax` (function, line 67)
  - `tf_rbx` (function, line 68)
  - `tf_rcx` (function, line 69)
  - `tf_rdx` (function, line 70)
  - `tf_rsi` (function, line 71)
  - `tf_rdi` (function, line 72)
  - `tf_rbp` (function, line 73)
  - `tf_r8` (function, line 74)
  - `tf_r9` (function, line 75)
  - `tf_r10` (function, line 76)
  - `tf_r11` (function, line 77)
  - `tf_r12` (function, line 78)
  - `tf_r13` (function, line 79)
  - `tf_r14` (function, line 80)
  - `tf_r15` (function, line 81)
  - `tf_rip` (function, line 82)
  - `tf_cs` (function, line 83)
  - `tf_rflags` (function, line 84)
  - `tf_rsp` (function, line 85)
  - `tf_ss` (function, line 86)
  - `tf_vector` (function, line 87)
  - `tf_errcode` (function, line 88)
  - `isr_common` (function, line 96)
  - `isr_stub_table` (function, line 195)

## arch/x86/syscall_entry.S
- Layer: utility
- Language: S
- Symbols:
  - `syscall_kstack` (function, line 49)
  - `kstack_base` (function, line 52)
  - `sc_top_save_addr` (function, line 55)
  - `syscall_entry` (function, line 65)
- Depends on: `headers/syscall_asm.h`

## arch/x86/tlb_nmi.S
- Layer: utility
- Language: S
- Symbols:
  - `tlb_nmi_entry` (function, line 21)
