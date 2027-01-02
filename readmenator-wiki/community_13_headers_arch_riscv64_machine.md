# headers/arch/riscv64: machine

*Community 13 | 3 files | cohesion 0.67*

## Definition

This community groups 3 file(s) rooted at `headers/arch/riscv64` with dominant language h (cohesion 0.67). Central symbols: `ARCH_RISCV64_MACHINE_H`, `ARCH_RISCV64_REGS_H`, `CAUSE_BREAKPOINT`, `CAUSE_ECALL_USER`, `CAUSE_ILLEGAL`, `CAUSE_PAGE_EXEC`, `CAUSE_PAGE_LOAD`, `CAUSE_PAGE_STORE`. Core file: `headers/arch/riscv64/machine.h` (46 symbols). Documented purpose: Docstring: RISC-V entry, trap vector and program entry..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/riscv64/start.S` | S | utility | 10 | yes |
| `headers/arch/riscv64/machine.h` | h | utility | 46 | yes |
| `headers/arch/riscv64/regs.h` | h | utility | 29 | yes |

## Key Symbols

- `_start` (function, `arch/riscv64/start.S:16`)
- `port_mmu_on` (function, `arch/riscv64/start.S:62`)
- `trap_entry` (function, `arch/riscv64/start.S:101`)
- `from_program` (function, `arch/riscv64/start.S:120`) - Docstring: Entries from a program also keep its floating-point registers: * the kernel's vendored PN
- `to_program` (function, `arch/riscv64/start.S:132`)
- `port_user_enter` (function, `arch/riscv64/start.S:172`)
- `port_user_resume` (function, `arch/riscv64/start.S:190`)
- `port_user_leave` (function, `arch/riscv64/start.S:207`)
- `port_switch` (function, `arch/riscv64/start.S:218`)
- `port_user_ksp` (function, `arch/riscv64/start.S:230`)
- `ARCH_RISCV64_MACHINE_H` (macro, `headers/arch/riscv64/machine.h:4`) `#define ARCH_RISCV64_MACHINE_H`
- `PORT_EM_MACHINE` (macro, `headers/arch/riscv64/machine.h:8`) `#define PORT_EM_MACHINE`
- `PORT_UTS_MACHINE` (macro, `headers/arch/riscv64/machine.h:9`) `#define PORT_UTS_MACHINE`
- `PORT_HWCAP` (macro, `headers/arch/riscv64/machine.h:12`) `#define PORT_HWCAP`
- `PORT_MAP_GB` (macro, `headers/arch/riscv64/machine.h:16`) `#define PORT_MAP_GB`
- `PORT_HIGH_GB` (macro, `headers/arch/riscv64/machine.h:17`) `#define PORT_HIGH_GB`
- `PORT_LOW_START` (macro, `headers/arch/riscv64/machine.h:20`) `#define PORT_LOW_START`
- `PORT_ALIAS_GB` (macro, `headers/arch/riscv64/machine.h:23`) `#define PORT_ALIAS_GB`
- `port_frame_t` (struct, `headers/arch/riscv64/machine.h:26`) - Docstring: The first gigabyte again, for devices that sit where programs * live. #define PORT_ALIAS_
- `PORT_ARGS` (macro, `headers/arch/riscv64/machine.h:34`) `#define PORT_ARGS(f)`
- `PORT_NR_ARG` (macro, `headers/arch/riscv64/machine.h:35`) `#define PORT_NR_ARG`
- `PORT_RETURN_ADDRESS` (macro, `headers/arch/riscv64/machine.h:36`) `#define PORT_RETURN_ADDRESS(f)`
- `PORT_FRAME_SP` (macro, `headers/arch/riscv64/machine.h:37`) `#define PORT_FRAME_SP`
- `PORT_FRAME_TP` (macro, `headers/arch/riscv64/machine.h:38`) `#define PORT_FRAME_TP`
- `port_user_regs_get` (function, `headers/arch/riscv64/machine.h:41`) `static inline void port_user_regs_get(const port_frame_t *f, unsigned long *sp,` - Docstring: Arguments of a system call (a0) and the place of its number * (a7). #define PORT_ARGS(f)
- `port_user_regs_start` (function, `headers/arch/riscv64/machine.h:47`) `static inline void port_user_regs_start(port_frame_t *f, unsigned long entry, un` - (a7). #define PORT_ARGS(f) (&(f)->x[10]) #define PORT_NR_ARG 7 #define PORT_RETURN_ADDRESS(f) ((f)->
- `PTE_VALID` (macro, `headers/arch/riscv64/machine.h:53`) `#define PTE_VALID`
- `PTE_READ` (macro, `headers/arch/riscv64/machine.h:54`) `#define PTE_READ`
- `PTE_WRITE` (macro, `headers/arch/riscv64/machine.h:55`) `#define PTE_WRITE`
- `PTE_EXEC` (macro, `headers/arch/riscv64/machine.h:56`) `#define PTE_EXEC`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 2
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- [EXTRACTED] depends_on community 0 <-> 13 (strength 0.9): Extracted import edge crosses communities: headers/arch/machine.h imports headers/arch/riscv64/machine.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in headers/arch/riscv64: machine changed?
- Should headers/arch/riscv64: machine be split, given cohesion 0.67?

## Sources

- `arch/riscv64/start.S`
- `headers/arch/riscv64/machine.h`
- `headers/arch/riscv64/regs.h`
