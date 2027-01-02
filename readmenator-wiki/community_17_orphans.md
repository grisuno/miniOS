# orphans

*Community 17 | 157 files | cohesion 0.00*

## Definition

This community groups 157 file(s) rooted at `tools` with dominant language py (cohesion 0.00). Central symbols: `AES_AFFINE_C`, `AES_BLOCK`, `AES_EXIT_FAIL`, `AES_HDR_SIZE`, `AES_KEY_BYTES`, `AES_MAGIC0`, `AES_MAGIC1`, `AES_MAGIC2`. Core file: `progs/asm/freedom.s` (92 symbols). Documented purpose: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c..

## Files

### `tools` (63 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tools/arm64_deps.sh` | sh | utility | 4 | yes |
| `tools/boot_run.sh` | sh | utility | 1 | yes |

### `progs/src` (42 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/src/aes.c` | c | utility | 54 | yes |
| `progs/src/aslr.c` | c | utility | 10 | yes |

### `progs/asm` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/asm/aes.s` | s | utility | 30 | no |
| `progs/asm/cp.s` | s | utility | 2 | no |

### `kernel` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/clip.c` | c | utility | 4 | yes |

### `tests` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/host_aes.sh` | sh | testing | 3 | yes |

### `arch/x86` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/x86/ctx_sw.S` | S | utility | 9 | no |

### `progs/doomgeneric` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/doomgeneric/doom.h` | h | utility | 2 | no |

### `progs/freedomui` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/freedomui/big_stack.c` | c | utility | 5 | yes |

### `fs` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fs/ramdisk.c` | c | utility | 25 | yes |

### `mcp` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `mcp/__init__.py` | py | utility | 0 | no |

### `progs/micropython/variants/minios` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/micropython/variants/minios/manifest.py` | py | utility | 0 | yes |

### `.` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `bootloader.c` | c | utility | 2 | no |

### `arch/common` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/common/ramdisk.S` | S | utility | 2 | yes |

### `progs/lisp` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/lisp/tin.c` | c | utility | 1 | no |

### `progs/micropython/variants/minios/lib` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/micropython/variants/minios/lib/__init__.py` | py | utility | 0 | yes |

### `progs/pokemon` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/pokemon/fetch.sh` | sh | utility | 0 | yes |

### `tests/stubs` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/stubs/settings_stub.c` | c | testing | 3 | yes |

*... and 137 more files in this community.*


## Key Symbols

- `port_ramdisk` (function, `arch/common/ramdisk.S:7`)
- `port_ramdisk_end` (function, `arch/common/ramdisk.S:9`)
- `sched_park_capture` (function, `arch/x86/ctx_sw.S:70`) - captured the rest. Offsets mirror CTX_*_OFF in headers/sched.h (asserted in C). Requires frame point
- `switch_save_only` (function, `arch/x86/ctx_sw.S:82`)
- `switch_to` (function, `arch/x86/ctx_sw.S:91`)
- `switch_to_notrap` (function, `arch/x86/ctx_sw.S:135`)
- `user_trampoline` (function, `arch/x86/ctx_sw.S:222`)
- `fork_trampoline` (function, `arch/x86/ctx_sw.S:234`)
- `exec_enter` (function, `arch/x86/ctx_sw.S:274`)
- `resume_iretq` (function, `arch/x86/ctx_sw.S:303`)
- `k_run_on_stack` (function, `arch/x86/ctx_sw.S:343`)
- `tf_rax` (function, `arch/x86/isr_stubs.S:67`)
- `tf_rbx` (function, `arch/x86/isr_stubs.S:68`)
- `tf_rcx` (function, `arch/x86/isr_stubs.S:69`)
- `tf_rdx` (function, `arch/x86/isr_stubs.S:70`)
- `tf_rsi` (function, `arch/x86/isr_stubs.S:71`)
- `tf_rdi` (function, `arch/x86/isr_stubs.S:72`)
- `tf_rbp` (function, `arch/x86/isr_stubs.S:73`)
- `tf_r8` (function, `arch/x86/isr_stubs.S:74`)
- `tf_r9` (function, `arch/x86/isr_stubs.S:75`)
- `tf_r10` (function, `arch/x86/isr_stubs.S:76`)
- `tf_r11` (function, `arch/x86/isr_stubs.S:77`)
- `tf_r12` (function, `arch/x86/isr_stubs.S:78`)
- `tf_r13` (function, `arch/x86/isr_stubs.S:79`)
- `tf_r14` (function, `arch/x86/isr_stubs.S:80`)
- `tf_r15` (function, `arch/x86/isr_stubs.S:81`)
- `tf_rip` (function, `arch/x86/isr_stubs.S:82`)
- `tf_cs` (function, `arch/x86/isr_stubs.S:83`)
- `tf_rflags` (function, `arch/x86/isr_stubs.S:84`)
- `tf_rsp` (function, `arch/x86/isr_stubs.S:85`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 0
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 44 file(s) lack file-level docs (e.g. `arch/x86/ctx_sw.S`)? What purpose do they serve?
- What would break if the most connected file in orphans changed?
- Should orphans be split, given cohesion 0.00?

## Sources

- `arch/common/ramdisk.S`
- `arch/x86/ctx_sw.S`
- `arch/x86/isr_stubs.S`
- `arch/x86/tlb_nmi.S`
- `bootloader.c`
- `fs/ramdisk.c`
- `fs/zip.c`
- `kernel/clip.c`
- `kernel/klog.c`
- `kernel/printf.c`
- `kernel/redirect.c`
- `kernel/scrollback.c`
- `kernel/string.c`
- `kernel/symtab.c`
- `mcp/__init__.py`
- `mcp/mutate_mcp.sh`
- `progs/asm/aes.s`
- `progs/asm/cp.s`
- `progs/asm/cvmfmt.s`
- `progs/asm/fib.s`
- *... and 137 more*
