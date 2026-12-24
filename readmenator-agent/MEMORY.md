# Project Memory

> Cross-session context for agents. Sections 1-6 are regenerated from the source tree with zero LLM tokens: declared rules are quoted verbatim with `file:line`, measured baselines come from the scan. Section 7 is written by agents and humans and is preserved across rebuilds.

Generated from 731 files at commit `209b6748d84c`. Read this first, then `readmenator-wiki/index.md`, then `readmenator . ask "<question>"` for anything specific.

## 1. Purpose and domain

- What it is: I had some things programmed, a [kernel](https://github.com/grisuno/miniOS), [a C to ASM transpiler](https://github.com/grisuno/miniGCC), [compiler/linker](https://github.com/grisuno/ld), [a browser](https://github.com/grisuno/FreeDom), I had a [beacon](https://github.com/grisuno/blacksandbeacon) with an ELF loader which was basically the first prototype of [CVM](https://github.com/grisuno/cvm). (`README.md:10`)
- Domain vocabulary (term, files): `progs` (355), `free` (260), `without` (259), `any` (255), `docstring` (250), `program` (242), `can` (233), `under` (227), `one` (221), `kernel` (203), `read` (199), `see` (198), `version` (194), `but` (192), `later` (190)
- Subsystem `headers: syscalls`: 168 files, core `kernel/syscalls.c`: Linux x86-64 syscall dispatcher and SYS_SPAWN.
- Subsystem `progs/src`: 152 files, core `progs/vedit/vedit.c`: vedit IDE build and run contract.
- Subsystem `progs/doomgeneric: d_englsh`: 135 files, core `progs/doomgeneric/d_englsh.h`: Copyright(C) 1993-1996 Id Software, Inc.
- Subsystem `headers: vga_fb`: 39 files, core `kernel/vga_fb.c`: chrome_tint_t: Docstring: Translucent terminal backdrop: the desktop behind a window's content...
- Subsystem `progs/doomgeneric: info`: 30 files, core `progs/doomgeneric/info.c`: Copyright(C) 1993-1996 Id Software, Inc.
- Subsystem `tools: minios`: 17 files, core `progs/src/test.py`: in-OS test suite for MiniOS, driven by MicroPython.
- Subsystem `headers: kernel`: 11 files, core `headers/kernel.h`: The user-window memory layout (load base, stack, brk cap, graphics
- Subsystem `tools: test_gui_wm`: 7 files, core `tools/test_gui_wm.py`: GUI proof that graphics windows survive the WM.
- Business rules that the code cannot show live in section 7: record them there.

## 2. Workflow

Detected commands:
- `python -m pytest -q` (tests/ layout)
- `make all` (Makefile)
- `make sources` (Makefile)
- `make sources-update` (Makefile)
- `make sources-status` (Makefile)
- `make update` (Makefile)
- `make update-status` (Makefile)
- `make update-list` (Makefile)
- `make update-rollback` (Makefile)
- `make addons` (Makefile)
- `make toolchain` (Makefile)
- `make doom1-wad-check` (Makefile)

Session protocol:
1. Start: read this file, then `readmenator . fresh` (exit 1 means run `readmenator . --rebuild`).
2. Orient: `readmenator-wiki/index.md`; for a question use `readmenator . ask "<question>"` (local = entities + sources, `--global` = community reports).
3. Before editing a file: `grep -n '<file>' readmenator-agent/GOTCHAS.md readmenator-agent/SECURITY.md`.
4. After the change: run the tests above, then `readmenator . --rebuild` so the maps, wiki, and this file stay true.
5. End: record decisions, business rules, and gotchas with `readmenator . remember "<note>" --kind decision`.

## 3. Rules and constraints

Declared:
- **Sibling sources**: `make update` (or `make update <repo>`) refreshes the (`CLAUDE.md:53`)
- **Layout addresses** live once in `progs/minios_abi.h`; never hardcode one in (`CLAUDE.md:57`)
- **Low 4 MB**: user page-table zone stays at `0x10000`; kernel image + `.bss` (`CLAUDE.md:59`)
- **Kernel stacks**: 16 KB per proc, `-Werror=frame-larger-than=2048`; (`CLAUDE.md:63`)
- **Syscalls** take user pointers only through `SANITIZE_*` (`-EFAULT` on (`CLAUDE.md:65`)
- **SB16/DMA**: never auto-init DMA; one single-cycle block per terminal-count (`CLAUDE.md:67`)
- **Build**: per-object header deps live in the Makefile; a new `#include` (`CLAUDE.md:69`)
- **Graphics apps**: present through `GFX_PRESENT`; mouse via the origin the (`CLAUDE.md:71`)
- **USB**: PCI MMIO is mapped only through `kmm_map_uncached()` (write-back (`CLAUDE.md:74`)
- **PCI/MMIO**: the multifunction flag is bit 7 of header-type byte 0x0E (`CLAUDE.md:82`)
- **ACPI/SMP**: platform facts come from `acpi_platform()` (parsed once (`CLAUDE.md:86`)
- **Foreground processes**: the shell's pid-0 exec frame has no fork/execve; (`CLAUDE.md:92`)
- **Heavy ring-3 overlap** (two big glibc processes) is known-red until (`CLAUDE.md:97`)
- **Security lineage** (`philosophy.md`): no SELinux/AppArmor/Smack/Tomoyo, (`CLAUDE.md:99`)
- **Provenance**: a new or updated vendored dependency lands its entry in (`CLAUDE.md:104`)
- Every loader input is validated before use: ELF headers, section and (`CLAUDE.md:192`)
- Size arithmetic is overflow checked before allocation (`size * n` included). (`CLAUDE.md:194`)
- Failure paths report and release; no silent partial state. (`CLAUDE.md:195`)
- No function symbol is ever resolved to a null address. (`CLAUDE.md:196`)
- User stack setup validates that argv writes stay within bounds. (`CLAUDE.md:197`)

Measured baseline:
- Security findings at medium or above: 0 (see `readmenator-agent/SECURITY.md`); do not add new ones.
- Dependency cycles: 1; layer violations: 4 (see `readmenator-agent/GOTCHAS.md`).

## 4. Style norms

Declared:
- none declared in instruction files (add them to AGENTS.md or record them in section 7)

Measured baseline:
- c: 352 files, 9162 symbols; docstrings on 21% of symbols; functions snake_case (80%); types PascalCase (15%); median file 220 lines, max 6158.
- h: 250 files, 5598 symbols; docstrings on 19% of symbols; functions snake_case (76%); types PascalCase (6%); median file 65 lines, max 1371.
- py: 80 files, 931 symbols; docstrings on 45% of symbols; functions snake_case (97%); types PascalCase (99%); median file 130 lines, max 957.
- s: 20 files, 356 symbols; docstrings on 0% of symbols; functions snake_case (100%); median file 1100 lines, max 14935.
- Tests: 89 files under mcp, progs/src, tests; follow the existing naming (e.g. `test_minios_mcp.py`).

## 5. Minimum deliverables

Declared:
- none declared in instruction files (add them to AGENTS.md or record them in section 7)

Measured baseline:
- Tests pass: `python -m pytest -q`.
- Docstring coverage stays at or above 21%.
- No new security findings at medium or above (current: 0).
- No new dependency cycles (current: 1).
- Files stay under 300 lines where possible (`readmenator . lint`).
- Docs refreshed: `readmenator . --rebuild`, and decisions recorded in section 7.

## 6. Risks to respect

- God nodes (changes ripple widely): `arch/arm64/libc/stdio.h`, `arch/arm64/libc/string.h`, `arch/arm64/libc/stdlib.h`, `headers/sched.h`, `progs/doomgeneric/doomtype.h`
- Hotspots (complex and central): `arch/arm64/libc/stdio.h`, `kernel/vga_fb.c`, `kernel/syscalls.c`, `headers/kernel.h`, `kernel/shell.c`
- Cycle: `progs/doomgeneric/r_data.h` -> `progs/doomgeneric/r_state.h` -> `progs/doomgeneric/r_data.h`
- Full blast radius: `readmenator-agent/GOTCHAS.md`; findings: `readmenator-agent/SECURITY.md`.

## 7. Session log (preserved across rebuilds)

Append with `readmenator . remember "<note>" --kind <kind>` (kinds: business, decision, rule, workflow, style, deliverable, gotcha, todo, note) or the MCP tool `readmenator.remember`. Record business rules, decisions and their reasons, workflow changes, and anything the next session must not rediscover.

<!-- readmenator:memory:notes:begin -->
<!-- readmenator:memory:notes:end -->
