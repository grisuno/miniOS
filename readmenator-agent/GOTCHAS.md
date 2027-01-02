# Gotchas

## God Nodes (high connectivity)

These files have the most connections. Changes here have high blast radius.

- `arch/common/libc/stdio.h` (score: 328.20, imported by 164 files)
- `arch/common/libc/string.h` (score: 210.60, imported by 105 files)
- `arch/common/libc/stdlib.h` (score: 168.70, imported by 84 files)
- `headers/sched.h` (score: 125.10, imported by 49 files)
- `kernel/syscalls.c` (score: 107.80)
- `progs/doomgeneric/doomtype.h` (score: 103.40, imported by 50 files)
- `progs/minios_abi.h` (score: 93.50, imported by 38 files)
- `progs/doomgeneric/doomdef.h` (score: 92.90, imported by 41 files)
- `kernel/vga_fb.c` (score: 89.40)
- `kernel/shell.c` (score: 86.40)

## Blast Radius (change impact)

Editing these files can break the listed number of dependents. Run their tests after any change.

- `arch/common/libc/stdio.h` -- 50 direct, 164 total dependents
- `arch/common/libc/string.h` -- 50 direct, 105 total dependents
- `arch/common/libc/stdlib.h` -- 50 direct, 84 total dependents
- `progs/minios_abi.h` -- 38 direct, 69 total dependents
- `headers/arch/arm64/cpu_ops.h` -- 1 direct, 66 total dependents
- `headers/arch/riscv64/cpu_ops.h` -- 1 direct, 66 total dependents
- `headers/arch/x86/cpu_ops.h` -- 1 direct, 66 total dependents
- `headers/arch/cpu_ops.h` -- 2 direct, 65 total dependents
- `headers/spinlock.h` -- 9 direct, 63 total dependents
- `headers/vma.h` -- 8 direct, 60 total dependents

## Hotspots (complexity + centrality)

- `arch/common/libc/stdio.h` -- complexity: 0.0, centrality: 1.0, combined: 0.6
- `kernel/syscalls.c` -- complexity: 0.7, centrality: 0.5, combined: 0.6
- `kernel/vga_fb.c` -- complexity: 0.7, centrality: 0.4, combined: 0.5
- `headers/kernel.h` -- complexity: 1.0, centrality: 0.1, combined: 0.5
- `headers/sched.h` -- complexity: 0.5, centrality: 0.3, combined: 0.4
- `arch/common/libc/string.h` -- complexity: 0.0, centrality: 0.6, combined: 0.4
- `kernel/shell.c` -- complexity: 0.2, centrality: 0.5, combined: 0.4
- `kernel/sched.c` -- complexity: 0.4, centrality: 0.3, combined: 0.3
- `progs/doomgeneric/d_main.c` -- complexity: 0.1, centrality: 0.5, combined: 0.3
- `arch/common/libc/stdlib.h` -- complexity: 0.0, centrality: 0.5, combined: 0.3

## Dependency Cycles

Circular dependencies. Refactor to break the cycle.

- `progs/doomgeneric/r_data.h` -> `progs/doomgeneric/r_state.h` -> `progs/doomgeneric/r_data.h`

## Layer Violations

- `tests/test_httpd.c` (testing) -> `headers/httpd.h` (presentation): testing must not import presentation
- `tests/test_startmenu.c` (testing) -> `headers/ui_font.h` (presentation): testing must not import presentation
- `tests/test_wm.c` (testing) -> `headers/wm_render.h` (presentation): testing must not import presentation
- `tests/test_wm.c` (testing) -> `headers/wm_layout.h` (presentation): testing must not import presentation

## Dataflow Issues (INFERRED, review each lead)

- `boot/uefi_stub.c:642` `efi_main` [UNCHECKED_ALLOC] `rc`: Result of allocator stored in `rc` is never checked against NULL.
- `drivers/ahci.c:364` `ahc_port_start` [DEAD_STORE] `fis`: `fis` assigned at line 364 but never read afterwards.
- `drivers/sb16.c:259` `sb16_pump` [DEAD_STORE] `dst`: `dst` assigned at line 259 but never read afterwards.
- `drivers/sb16.c:531` `sb16_init` [DEAD_STORE] `major`: `major` assigned at line 531 but never read afterwards.
- `drivers/virtio_blk.c:169` `vblk_desc` [DEAD_STORE] `d`: `d` assigned at line 169 but never read afterwards.
- `drivers/virtio_blk.c:189` `vblk_avail_push` [DEAD_STORE] `a`: `a` assigned at line 189 but never read afterwards.
- `drivers/virtio_net.c:146` `vnet_desc` [DEAD_STORE] `d`: `d` assigned at line 146 but never read afterwards.
- `fs/kfile.c:107` `kpipe_pair` [DEAD_STORE] `ref`: `ref` assigned at line 107 but never read afterwards.
- `headers/arch/riscv64/platform.h:17` `arch_copy_bytes` [DEAD_STORE] `w`: `w` assigned at line 17 but never read afterwards.
- `headers/rtc.h:31` `rtc_civil_from_days` [DEAD_STORE] `z`: `z` assigned at line 31 but never read afterwards.
