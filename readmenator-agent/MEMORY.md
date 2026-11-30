# Project Memory

> Cross-session context for agents. Sections 1-6 are regenerated from the source tree with zero LLM tokens: declared rules are quoted verbatim with `file:line`, measured baselines come from the scan. Section 7 is written by agents and humans and is preserved across rebuilds.

Generated from 607 files at commit `abb0d975dd58`. Read this first, then `readmenator-wiki/index.md`, then `readmenator . ask "<question>"` for anything specific.

## 1. Purpose and domain

- What it is: I had some things programmed, a [kernel](https://github.com/grisuno/miniOS), [a C to ASM transpiler](https://github.com/grisuno/miniGCC), [compiler/linker](https://github.com/grisuno/ld), [a browser](https://github.com/grisuno/FreeDom), I had a [beacon](https://github.com/grisuno/blacksandbeacon) with an ELF loader which was basically the first prototype of [CVM](https://github.com/grisuno/cvm). (`README.md:10`)
- Domain vocabulary (term, files): `progs` (319), `free` (242), `any` (242), `without` (234), `can` (222), `program` (221), `under` (217), `see` (192), `version` (188), `doomgeneric` (188), `but` (187), `later` (185), `either` (184), `more` (183), `public` (179)
- Subsystem `headers: kernel`: 140 files, core `headers/kernel.h`: The user-window memory layout (load base, stack, brk cap, graphics
- Subsystem `progs/doomgeneric: d_englsh`: 99 files, core `progs/doomgeneric/d_englsh.h`: Copyright(C) 1993-1996 Id Software, Inc.
- Subsystem `progs/src`: 77 files, core `progs/vedit/vedit.c`: vedit IDE build and run contract.
- Subsystem `progs/doomgeneric: p_spec`: 69 files, core `progs/doomgeneric/p_spec.h`: Copyright(C) 1993-1996 Id Software, Inc.
- Subsystem `tools: lxabi`: 37 files, core `progs/src/lxabi.c`: Linux process, thread and descriptor ABI probe (FreeDom
- Subsystem `headers: vga_fb`: 27 files, core `kernel/vga_fb.c`: chrome_tint_t: Docstring: Translucent terminal backdrop: the desktop behind a window's content...
- Subsystem `net`: 14 files, core `net/net.c`: MiniOS network stack: virtio-net preferred, rtl8139 fallback, under
- Subsystem `progs/doomgeneric: net_defs`: 13 files, core `progs/doomgeneric/net_defs.h`: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it...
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
- **Sibling sources**: `make update` (or `make update <repo>`) refreshes the (`CLAUDE.md:50`)
- **Layout addresses** live once in `progs/minios_abi.h`; never hardcode one in (`CLAUDE.md:54`)
- **Low 4 MB**: user page-table zone stays at `0x10000`; kernel image + `.bss` (`CLAUDE.md:56`)
- **Kernel stacks**: 16 KB per proc, `-Werror=frame-larger-than=2048`; (`CLAUDE.md:60`)
- **Syscalls** take user pointers only through `SANITIZE_*` (`-EFAULT` on (`CLAUDE.md:62`)
- **SB16/DMA**: never auto-init DMA; one single-cycle block per terminal-count (`CLAUDE.md:64`)
- **Build**: per-object header deps live in the Makefile; a new `#include` (`CLAUDE.md:66`)
- **Graphics apps**: present through `GFX_PRESENT`; mouse via the origin the (`CLAUDE.md:68`)
- **USB**: PCI MMIO is mapped only through `kmm_map_uncached()` (write-back (`CLAUDE.md:71`)
- **PCI/MMIO**: the multifunction flag is bit 7 of header-type byte 0x0E (`CLAUDE.md:79`)
- **ACPI/SMP**: platform facts come from `acpi_platform()` (parsed once (`CLAUDE.md:83`)
- **Foreground processes**: the shell's pid-0 exec frame has no fork/execve; (`CLAUDE.md:89`)
- **Heavy ring-3 overlap** (two big glibc processes) is known-red until (`CLAUDE.md:94`)
- Every loader input is validated before use: ELF headers, section and (`CLAUDE.md:173`)
- Size arithmetic is overflow checked before allocation (`size * n` included). (`CLAUDE.md:175`)
- Failure paths report and release; no silent partial state. (`CLAUDE.md:176`)
- No function symbol is ever resolved to a null address. (`CLAUDE.md:177`)
- User stack setup validates that argv writes stay within bounds. (`CLAUDE.md:178`)

Measured baseline:
- Security findings at medium or above: 0 (see `readmenator-agent/SECURITY.md`); do not add new ones.
- Dependency cycles: 1; layer violations: 3 (see `readmenator-agent/GOTCHAS.md`).

## 4. Style norms

Declared:
- none declared in instruction files (add them to AGENTS.md or record them in section 7)

Measured baseline:
- c: 296 files, 7450 symbols; docstrings on 22% of symbols; functions snake_case (76%); types PascalCase (18%); median file 262 lines, max 5697.
- h: 204 files, 4759 symbols; docstrings on 18% of symbols; functions snake_case (71%); types PascalCase (7%); median file 70 lines, max 1331.
- py: 69 files, 848 symbols; docstrings on 40% of symbols; functions snake_case (97%); types PascalCase (99%); median file 143 lines, max 957.
- sh: 17 files, 48 symbols; docstrings on 21% of symbols; functions snake_case (100%); median file 80 lines, max 2558.
- Tests: 76 files under mcp, progs/src, tests; follow the existing naming (e.g. `test_minios_mcp.py`).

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

- God nodes (changes ripple widely): `kernel/string.c`, `progs/doomgeneric/doomtype.h`, `progs/doomgeneric/doomdef.h`, `kernel/syscalls.c`, `progs/doomgeneric/doomstat.h`
- Hotspots (complex and central): `kernel/syscalls.c`, `kernel/string.c`, `kernel/vga_fb.c`, `progs/doomgeneric/d_main.c`, `kernel/shell.c`
- Cycle: `progs/doomgeneric/r_data.h` -> `progs/doomgeneric/r_state.h` -> `progs/doomgeneric/r_data.h`
- Full blast radius: `readmenator-agent/GOTCHAS.md`; findings: `readmenator-agent/SECURITY.md`.

## 7. Session log (preserved across rebuilds)

Append with `readmenator . remember "<note>" --kind <kind>` (kinds: business, decision, rule, workflow, style, deliverable, gotcha, todo, note) or the MCP tool `readmenator.remember`. Record business rules, decisions and their reasons, workflow changes, and anything the next session must not rediscover.

<!-- readmenator:memory:notes:begin -->
<!-- readmenator:memory:notes:end -->
