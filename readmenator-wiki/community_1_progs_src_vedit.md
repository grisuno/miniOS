# progs/src: vedit

*Community 1 | 166 files | cohesion 0.67*

## Definition

This community groups 166 file(s) rooted at `tests` with dominant language c (cohesion 0.67). Central symbols: `ABI_BAD_FORMAT`, `ABI_CHECKSUM_MISMATCH`, `ABI_H`, `ABI_MANIFEST_MAX`, `ABI_MANIFEST_NAME`, `ABI_NO_MANIFEST`, `ABI_OK`, `ABI_VERSION_MISMATCH`. Core file: `progs/vedit/vedit.c` (245 symbols). Documented purpose: Docstring: Freestanding stand-in for vendored code: asserts compile away..

## Files

### `tests` (44 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_abi.c` | c | testing | 2 | yes |

### `progs/src` (26 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/src/apsse.c` | c | utility | 15 | yes |

### `progs/doomgeneric` (19 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/doomgeneric/d_event.c` | c | infrastructure | 3 | yes |

### `headers` (12 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `headers/abi.h` | h | utility | 10 | yes |

### `progs/nuklear` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/nuklear/cvm_emit.c` | c | utility | 56 | yes |

### `arch/common/libc` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/common/libc/assert.h` | h | utility | 2 | yes |

### `progs` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/bsdsec.h` | h | utility | 3 | yes |

### `kernel` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `kernel/abi.c` | c | utility | 3 | yes |

### `progs/freedomui` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/freedomui/freedomui_minios.c` | c | utility | 62 | yes |

### `progs/wl` (5 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/wl/wl_client.h` | h | infrastructure | 5 | yes |

### `net` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `net/tls.c` | c | utility | 27 | yes |

### `mcp` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `mcp/minios_addons.py` | py | utility | 16 | yes |

### `progs/file` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/file/file.c` | c | utility | 65 | yes |

### `progs/port` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/port/portproc.c` | c | utility | 24 | yes |

### `progs/quake2generic` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/quake2generic/q2generic_minios.c` | c | utility | 34 | yes |

### `progs/tls_u` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/tls_u/tls_u_main.c` | c | utility | 5 | yes |

### `tools` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tools/abi_stamp.c` | c | utility | 1 | yes |

### `.` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tls_test.c` | c | testing | 23 | yes |

### `arch/common/libc/sys` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `arch/common/libc/sys/types.h` | h | utility | 1 | yes |

### `progs/bx3dedit` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/bx3dedit/bx3dedit.c` | c | utility | 58 | yes |

*... and 146 more files in this community.*


## Key Symbols

- `PORT_LIBC_ASSERT_H` (macro, `arch/common/libc/assert.h:3`) `#define PORT_LIBC_ASSERT_H`
- `assert` (macro, `arch/common/libc/assert.h:5`) `#define assert(x)`
- `PORT_LIBC_ERRNO_H` (macro, `arch/common/libc/errno.h:3`) `#define PORT_LIBC_ERRNO_H`
- `ENOMEM` (macro, `arch/common/libc/errno.h:4`) `#define ENOMEM`
- `EINVAL` (macro, `arch/common/libc/errno.h:5`) `#define EINVAL`
- `PORT_LIBC_STDIO_H` (macro, `arch/common/libc/stdio.h:3`) `#define PORT_LIBC_STDIO_H`
- `FILE` (type_alias, `arch/common/libc/stdio.h:5`) `typedef struct port_file FILE;` - /** Docstring: Names vendored code declares but never calls. ifndef PORT_LIBC_STDIO_H define PORT_LI
- `PORT_LIBC_STDLIB_H` (macro, `arch/common/libc/stdlib.h:3`) `#define PORT_LIBC_STDLIB_H`
- `malloc` (function, `arch/common/libc/stdlib.h:5`) `void *malloc(size_t n);` - /** Docstring: Allocator names vendored code redirects to the kernel heap. ifndef PORT_LIBC_STDLIB_H
- `calloc` (function, `arch/common/libc/stdlib.h:6`) `void *calloc(size_t n, size_t size);`
- `realloc` (function, `arch/common/libc/stdlib.h:7`) `void *realloc(void *p, size_t n);`
- `free` (function, `arch/common/libc/stdlib.h:8`) `void free(void *p);`
- `abort` (function, `arch/common/libc/stdlib.h:9`) `void abort(void);`
- `abs` (function, `arch/common/libc/stdlib.h:10`) `int abs(int v);`
- `PORT_LIBC_STRING_H` (macro, `arch/common/libc/string.h:3`) `#define PORT_LIBC_STRING_H`
- `memcpy` (function, `arch/common/libc/string.h:5`) `void *memcpy(void *dst, const void *src, size_t n);` - /** Docstring: Memory and string functions the kernel provides (kernel/string.c). ifndef PORT_LIBC_S
- `memmove` (function, `arch/common/libc/string.h:6`) `void *memmove(void *dst, const void *src, size_t n);`
- `memset` (function, `arch/common/libc/string.h:7`) `void *memset(void *dst, int c, size_t n);`
- `memcmp` (function, `arch/common/libc/string.h:8`) `int memcmp(const void *a, const void *b, size_t n);`
- `strlen` (function, `arch/common/libc/string.h:9`) `size_t strlen(const char *s);`
- `PORT_LIBC_SYS_TYPES_H` (macro, `arch/common/libc/sys/types.h:3`) `#define PORT_LIBC_SYS_TYPES_H`
- `PORT_LIBC_TIME_H` (macro, `arch/common/libc/time.h:3`) `#define PORT_LIBC_TIME_H`
- `time_t` (type_alias, `arch/common/libc/time.h:4`) `typedef long time_t;` - /** Docstring: Time type for archive headers. ifndef PORT_LIBC_TIME_H define PORT_LIBC_TIME_H
- `ABI_H` (macro, `headers/abi.h:14`) `#define ABI_H`
- `ABI_OK` (macro, `headers/abi.h:16`) `#define ABI_OK`
- `ABI_NO_MANIFEST` (macro, `headers/abi.h:17`) `#define ABI_NO_MANIFEST`
- `ABI_BAD_FORMAT` (macro, `headers/abi.h:18`) `#define ABI_BAD_FORMAT`
- `ABI_VERSION_MISMATCH` (macro, `headers/abi.h:19`) `#define ABI_VERSION_MISMATCH`
- `ABI_CHECKSUM_MISMATCH` (macro, `headers/abi.h:20`) `#define ABI_CHECKSUM_MISMATCH`
- `ABI_MANIFEST_NAME` (macro, `headers/abi.h:22`) `#define ABI_MANIFEST_NAME`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 435
- Cross-boundary resolved imports (EXTRACTED): 209

## Connections

- [EXTRACTED] depends_on community 0 <-> 1 (strength 0.9): Extracted import edge crosses communities: drivers/pcm2.c imports headers/pcm_ring.h.
- [EXTRACTED] depends_on community 11 <-> 1 (strength 0.9): Extracted import edge crosses communities: kernel/cvm_host.c imports progs/minios_abi.h.
- [EXTRACTED] depends_on community 3 <-> 1 (strength 0.9): Extracted import edge crosses communities: kernel/ui_font.c imports progs/utf8.h.
- [EXTRACTED] depends_on community 1 <-> 7 (strength 0.9): Extracted import edge crosses communities: progs/bxplay/bxplay.c imports progs/src/bxfont.h.
- [EXTRACTED] depends_on community 2 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/am_map.c imports arch/common/libc/stdio.h.
- [EXTRACTED] depends_on community 4 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/d_loop.c imports arch/common/libc/stdlib.h.
- [EXTRACTED] depends_on community 5 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/lua/minios.c imports progs/minios_call.h.
- [EXTRACTED] depends_on community 1 <-> 6 (strength 0.9): Extracted import edge crosses communities: progs/src/lxsys.c imports fs/vfs.c.
- [EXTRACTED] depends_on community 14 <-> 1 (strength 0.9): Extracted import edge crosses communities: tests/test_batch.c imports arch/common/libc/stdio.h.
- [EXTRACTED] depends_on community 15 <-> 1 (strength 0.9): Extracted import edge crosses communities: tests/test_tick.c imports arch/common/libc/stdio.h.

## Risks

- [taint critical] `kernel/exec_image.c` -> `progs/minios_abi.h` via `exec` (3 hops)
- [layer strict] `tests/test_httpd.c` (testing) -> `headers/httpd.h` (presentation)
- [layer strict] `tests/test_startmenu.c` (testing) -> `headers/ui_font.h` (presentation)
- [dataflow DEAD_STORE] `kernel/signal.c:279` `signal_on_altstack` `sp`: `sp` assigned at line 279 but never read afterwards.
- [dataflow UNINIT_USE] `net/tls_crypto.c:1227` `ecdsa_verify` `gen`: `gen` may be read before initialization (declared line 1223).
- [dataflow DEAD_STORE] `progs/doomedit/doomedit.c:1556` `dmap_build_wad` `side`: `side` assigned at line 1556 but never read afterwards.
- [dataflow DEAD_STORE] `progs/doomedit/doomedit.c:1633` `dmap_build_wad` `dir`: `dir` assigned at line 1633 but never read afterwards.
- [dataflow DEAD_STORE] `progs/doomedit/doomedit.c:2145` `dmap_selftest` `mrgb`: `mrgb` assigned at line 2145 but never read afterwards.

## Open Questions

- Why do 19 file(s) lack file-level docs (e.g. `progs/doomgeneric/doomgeneric.c`)? What purpose do they serve?
- What would break if the most connected file in progs/src: vedit changed?
- Should progs/src: vedit be split, given cohesion 0.67?

## Sources

- `arch/common/libc/assert.h`
- `arch/common/libc/errno.h`
- `arch/common/libc/stdio.h`
- `arch/common/libc/stdlib.h`
- `arch/common/libc/string.h`
- `arch/common/libc/sys/types.h`
- `arch/common/libc/time.h`
- `headers/abi.h`
- `headers/arena.h`
- `headers/audio.h`
- `headers/httpd.h`
- `headers/leakcheck.h`
- `headers/pcm_ring.h`
- `headers/pledge_calls.h`
- `headers/seccomp_bpf.h`
- `headers/sign.h`
- `headers/tls.h`
- `headers/tls_port.h`
- `headers/tls_roots.h`
- `kernel/abi.c`
- *... and 146 more*
