# progs/src

*Community 1 | 152 files | cohesion 0.64*

## Definition

This community groups 152 file(s) rooted at `tests` with dominant language c (cohesion 0.64). Central symbols: `ABI_BAD_FORMAT`, `ABI_CHECKSUM_MISMATCH`, `ABI_H`, `ABI_MANIFEST_MAX`, `ABI_MANIFEST_NAME`, `ABI_NO_MANIFEST`, `ABI_OK`, `ABI_VERSION_MISMATCH`. Core file: `progs/vedit/vedit.c` (245 symbols). Documented purpose: Docstring: Freestanding stand-in for vendored code: asserts compile away..

## Files

### `tests` (38 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_abi.c` | c | testing | 2 | yes |

### `progs/src` (24 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/src/apsse.c` | c | utility | 15 | yes |

### `progs/doomgeneric` (16 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/doomgeneric/d_event.c` | c | infrastructure | 3 | yes |

### `headers` (14 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/abi.h` | h | utility | 10 | yes |

### `progs/nuklear` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/nuklear/cvm_emit.c` | c | utility | 56 | yes |

### `arch/arm64/libc` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/arm64/libc/assert.h` | h | utility | 2 | yes |

### `progs` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/minios_abi.h` | h | utility | 174 | yes |

### `progs/freedomui` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/freedomui/freedomui_minios.c` | c | utility | 62 | yes |

### `progs/wl` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/wl/wl_client.h` | h | infrastructure | 5 | yes |

### `kernel` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/abi.c` | c | utility | 3 | yes |

### `net` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `net/tls.c` | c | utility | 27 | yes |

### `.` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tls_test.c` | c | testing | 23 | yes |

### `progs/arm64` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/arm64/a64proc.c` | c | utility | 22 | yes |

### `progs/file` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/file/file.c` | c | utility | 65 | yes |

### `progs/quake2generic` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/quake2generic/q2generic_minios.c` | c | utility | 34 | yes |

### `progs/tls_u` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/tls_u/tls_u_main.c` | c | utility | 5 | yes |

### `arch/arm64/libc/sys` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/arm64/libc/sys/types.h` | h | utility | 1 | yes |

### `fs` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fs/pcache.c` | c | utility | 16 | yes |

### `progs/doomedit` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/doomedit/doomedit.c` | c | utility | 108 | yes |

### `progs/lisp` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/lisp/lisp.c` | c | utility | 105 | no |

*... and 132 more files in this community.*


## Key Symbols

- `ARM64_LIBC_ASSERT_H` (macro, `arch/arm64/libc/assert.h:3`) `#define ARM64_LIBC_ASSERT_H`
- `assert` (macro, `arch/arm64/libc/assert.h:5`) `#define assert(x)`
- `ARM64_LIBC_ERRNO_H` (macro, `arch/arm64/libc/errno.h:3`) `#define ARM64_LIBC_ERRNO_H`
- `ENOMEM` (macro, `arch/arm64/libc/errno.h:4`) `#define ENOMEM`
- `EINVAL` (macro, `arch/arm64/libc/errno.h:5`) `#define EINVAL`
- `ARM64_LIBC_STDIO_H` (macro, `arch/arm64/libc/stdio.h:3`) `#define ARM64_LIBC_STDIO_H`
- `FILE` (type_alias, `arch/arm64/libc/stdio.h:5`) `typedef struct arm64_file FILE;` - /** Docstring: Names vendored code declares but never calls. ifndef ARM64_LIBC_STDIO_H define ARM64_
- `ARM64_LIBC_STDLIB_H` (macro, `arch/arm64/libc/stdlib.h:3`) `#define ARM64_LIBC_STDLIB_H`
- `malloc` (function, `arch/arm64/libc/stdlib.h:5`) `void *malloc(size_t n);` - /** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef ARM64_LIBC_STDLIB_
- `calloc` (function, `arch/arm64/libc/stdlib.h:6`) `void *calloc(size_t n, size_t size);`
- `realloc` (function, `arch/arm64/libc/stdlib.h:7`) `void *realloc(void *p, size_t n);`
- `free` (function, `arch/arm64/libc/stdlib.h:8`) `void free(void *p);`
- `abort` (function, `arch/arm64/libc/stdlib.h:9`) `void abort(void);`
- `abs` (function, `arch/arm64/libc/stdlib.h:10`) `int abs(int v);`
- `ARM64_LIBC_STRING_H` (macro, `arch/arm64/libc/string.h:3`) `#define ARM64_LIBC_STRING_H`
- `memcpy` (function, `arch/arm64/libc/string.h:5`) `void *memcpy(void *dst, const void *src, size_t n);` - /** Docstring: Memory and string functions the kernel provides (kernel/string.c). ifndef ARM64_LIBC_
- `memmove` (function, `arch/arm64/libc/string.h:6`) `void *memmove(void *dst, const void *src, size_t n);`
- `memset` (function, `arch/arm64/libc/string.h:7`) `void *memset(void *dst, int c, size_t n);`
- `memcmp` (function, `arch/arm64/libc/string.h:8`) `int memcmp(const void *a, const void *b, size_t n);`
- `strlen` (function, `arch/arm64/libc/string.h:9`) `size_t strlen(const char *s);`
- `ARM64_LIBC_SYS_TYPES_H` (macro, `arch/arm64/libc/sys/types.h:3`) `#define ARM64_LIBC_SYS_TYPES_H`
- `ARM64_LIBC_TIME_H` (macro, `arch/arm64/libc/time.h:3`) `#define ARM64_LIBC_TIME_H`
- `time_t` (type_alias, `arch/arm64/libc/time.h:4`) `typedef long time_t;` - /** Docstring: Time type for archive headers. ifndef ARM64_LIBC_TIME_H define ARM64_LIBC_TIME_H
- `pcache_slot_t` (struct, `fs/pcache.c:17`)
- `pcache_init` (function, `fs/pcache.c:42`) `void pcache_init(void)`
- `pcache_lookup` (function, `fs/pcache.c:54`) `int pcache_lookup(int ino, unsigned index)`
- `pcache_get` (function, `fs/pcache.c:71`) `int pcache_get(int ino, unsigned index, int *is_new)`
- `pcache_publish` (function, `fs/pcache.c:128`) `int pcache_publish(int ino, unsigned index, const unsigned char *data)` - Docstring: Publish a privately filled page into the cache atomically. Copies data into a reserved sl
- `pcache_put` (function, `fs/pcache.c:179`) `void pcache_put(int slot)`
- `pcache_ref` (function, `fs/pcache.c:192`) `int pcache_ref(int ino, unsigned index)` - Docstring: Take one more ref on a cached page without allocating. Fork uses this for every file-back

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 379
- Cross-boundary resolved imports (EXTRACTED): 208

## Connections

- [EXTRACTED] depends_on community 0 <-> 1 (strength 0.9): Extracted import edge crosses communities: drivers/pcm2.c imports headers/pcm_ring.h.
- [EXTRACTED] depends_on community 6 <-> 1 (strength 0.9): Extracted import edge crosses communities: headers/kernel.h imports progs/minios_abi.h.
- [EXTRACTED] depends_on community 3 <-> 1 (strength 0.9): Extracted import edge crosses communities: kernel/ui_font.c imports progs/utf8.h.
- [EXTRACTED] depends_on community 2 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/am_map.c imports arch/arm64/libc/stdio.h.
- [EXTRACTED] depends_on community 4 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/d_loop.c imports arch/arm64/libc/stdlib.h.
- [EXTRACTED] depends_on community 8 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/doomgeneric_sdl.c imports progs/doomgeneric/doomgeneric.h.
- [EXTRACTED] depends_on community 5 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/lua/minios.c imports progs/minios_call.h.
- [EXTRACTED] depends_on community 10 <-> 1 (strength 0.9): Extracted import edge crosses communities: tests/test_batch.c imports arch/arm64/libc/stdio.h.
- [EXTRACTED] depends_on community 11 <-> 1 (strength 0.9): Extracted import edge crosses communities: tests/test_tick.c imports arch/arm64/libc/stdio.h.
- [INFERRED] shares_context community 1 <-> 9 (strength 0.5): Inferred shared context (layer utility) with no import path between community 1 (progs/src) and community 9 (headers/arch/arm64).

## Risks

- [taint high] `mcp/minios_mcp.py` -> `headers/vma.h` via `subprocess` (3 hops)
- [layer strict] `tests/test_httpd.c` (testing) -> `headers/httpd.h` (presentation)
- [dataflow UNINIT_USE] `net/tls_crypto.c:1227` `ecdsa_verify` `gen`: `gen` may be read before initialization (declared line 1223).
- [dataflow UNCHECKED_ALLOC] `progs/arm64/a64proc.c:287` `limits` `p`: Result of allocator stored in `p` is never checked against NULL.
- [dataflow DEAD_STORE] `progs/doomedit/doomedit.c:1556` `dmap_build_wad` `side`: `side` assigned at line 1556 but never read afterwards.
- [dataflow DEAD_STORE] `progs/doomedit/doomedit.c:1633` `dmap_build_wad` `dir`: `dir` assigned at line 1633 but never read afterwards.
- [dataflow DEAD_STORE] `progs/doomedit/doomedit.c:2145` `dmap_selftest` `mrgb`: `mrgb` assigned at line 2145 but never read afterwards.
- [dataflow UNCHECKED_ALLOC] `progs/doomgeneric/doomgeneric.c:8` `dg_Create` `DG_ScreenBuffer`: Result of allocator stored in `DG_ScreenBuffer` is never checked against NULL.
- [dataflow UNINIT_USE] `progs/doomgeneric/doomgeneric_minios.c:222` `DG_Init` `myargc`: `myargc` may be read before initialization (declared line 220).
- [dataflow UNINIT_USE] `progs/doomgeneric/doomgeneric_minios.c:222` `DG_Init` `myargv`: `myargv` may be read before initialization (declared line 221).

## Open Questions

- Why do 20 file(s) lack file-level docs (e.g. `headers/vma.h`)? What purpose do they serve?
- What would break if the most connected file in progs/src changed?
- Should progs/src be split, given cohesion 0.64?

## Sources

- `arch/arm64/libc/assert.h`
- `arch/arm64/libc/errno.h`
- `arch/arm64/libc/stdio.h`
- `arch/arm64/libc/stdlib.h`
- `arch/arm64/libc/string.h`
- `arch/arm64/libc/sys/types.h`
- `arch/arm64/libc/time.h`
- `fs/pcache.c`
- `headers/abi.h`
- `headers/acpi.h`
- `headers/arena.h`
- `headers/audio.h`
- `headers/httpd.h`
- `headers/leakcheck.h`
- `headers/panic.h`
- `headers/pcm_ring.h`
- `headers/seccomp_bpf.h`
- `headers/sign.h`
- `headers/tls.h`
- `headers/tls_port.h`
- *... and 132 more*
