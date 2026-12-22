# Portability (x86-64 today, RISC-V and BSD-style next)

Goal: MiniOS runs on a laptop, resembles BSD in structure and can host a second
architecture without a rewrite. Linux compatibility stays a hard requirement for
user programs (see `kernel.md`).

## Measured coupling
`tools/check_arch_coupling.py` counts, per source file outside `arch/`,
`headers/arch/`, `progs/`, `third_party/` and `tools/`, the lines that use inline
assembly, port I/O, MSR or control-register names. The committed baseline
(`tools/arch_coupling_baseline.json`) is a ratchet: `make lint` fails when a file
grows, and `--update` is run only after a file shrinks. `--report` prints the
table; the largest offenders are `kernel/sched.c`, `kernel/mm/paging.c`, `smp.c`
and `headers/kernel.h`.

## Rule
New code reaches hardware only through `headers/arch/<arch>/` (HAL) or
`arch/<arch>/`. A change that moves lines from a kernel file into the HAL lowers
its baseline in the same commit.

## Roadmap
1. Drive the baseline down: paging and context switch behind `arch/` interfaces.
2. Split device drivers by bus: port I/O drivers (ide, sb16, ps/2) become x86
   only; virtio, nvme, xhci and ahci are MMIO and architecture neutral.
3. Add `arch/riscv` (boot, trap entry, Sv39 paging, SBI timer) once step 1 leaves
   the scheduler and memory manager arch-free; the first RISC-V target is QEMU
   `virt` with virtio-blk and virtio-net.
