# Project Memory

> Cross-session context for agents. Sections 1-6 are regenerated from the source tree with zero LLM tokens: declared rules are quoted verbatim with `file:line`, measured baselines come from the scan. Section 7 is written by agents and humans and is preserved across rebuilds.

Generated from 776 files at commit `4baf9a0c3c2d`. Read this first, then `readmenator-wiki/index.md`, then `readmenator . ask "<question>"` for anything specific.

## 1. Purpose and domain

- What it is: I had some things programmed, a [kernel](https://github.com/grisuno/miniOS), [a C to ASM transpiler](https://github.com/grisuno/miniGCC), [compiler/linker](https://github.com/grisuno/ld), [a browser](https://github.com/grisuno/FreeDom), I had a [beacon](https://github.com/grisuno/blacksandbeacon) with an ELF loader which was basically the first prototype of [CVM](https://github.com/grisuno/cvm). (`README.md:10`)
- Domain vocabulary (term, files): `progs` (372), `docstring` (275), `free` (271), `without` (269), `any` (266), `program` (253), `one` (239), `can` (237), `under` (233), `kernel` (218), `read` (207), `see` (199), `version` (197), `but` (193), `later` (191)
- Subsystem `headers: kernel`: 179 files, core `headers/kernel.h`: The user-window memory layout (load base, stack, brk cap, graphics
- Subsystem `progs/src: vedit`: 166 files, core `progs/vedit/vedit.c`: vedit IDE build and run contract.
- Subsystem `progs/doomgeneric: d_englsh`: 139 files, core `progs/doomgeneric/d_englsh.h`: Copyright(C) 1993-1996 Id Software, Inc.
- Subsystem `headers: vga_fb`: 35 files, core `kernel/vga_fb.c`: chrome_tint_t: Docstring: Translucent terminal backdrop: the desktop behind a window's content...
- Subsystem `progs/doomgeneric: info`: 27 files, core `progs/doomgeneric/info.c`: Copyright(C) 1993-1996 Id Software, Inc.
- Subsystem `tools: select`: 16 files, core `kernel/select.c`: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- Subsystem `fs`: 9 files, core `fs/vfs.c`: ramdisk_vfs_readdir: Docstring: List ramdisk leaves under dir ("" or "/" is root).
- Subsystem `progs/src: bx3d`: 8 files, core `progs/src/bx3d.h`: BX3D pre-rendered tile-view engine for MiniOS CVM games.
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
- `make bx3d-cvms` (Makefile)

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
- **pledge/unveil** (`philosophy.md`): a new system call needs its row in (`CLAUDE.md:104`)
- **Ports**: what arm64 and riscv64 share lives in `arch/common` and names no (`CLAUDE.md:108`)
- **Provenance**: a new or updated vendored dependency lands its entry in (`CLAUDE.md:110`)
- Every loader input is validated before use: ELF headers, section and (`CLAUDE.md:201`)
- Size arithmetic is overflow checked before allocation (`size * n` included). (`CLAUDE.md:203`)
- Failure paths report and release; no silent partial state. (`CLAUDE.md:204`)
- No function symbol is ever resolved to a null address. (`CLAUDE.md:205`)
- User stack setup validates that argv writes stay within bounds. (`CLAUDE.md:206`)

Measured baseline:
- Security findings at medium or above: 0 (see `readmenator-agent/SECURITY.md`); do not add new ones.
- Dependency cycles: 1; layer violations: 4 (see `readmenator-agent/GOTCHAS.md`).

## 4. Style norms

Declared:
- none declared in instruction files (add them to AGENTS.md or record them in section 7)

Measured baseline:
- c: 368 files, 9914 symbols; docstrings on 21% of symbols; functions snake_case (81%); types PascalCase (14%); median file 235 lines, max 6159.
- h: 267 files, 5989 symbols; docstrings on 19% of symbols; functions snake_case (78%); types PascalCase (5%); median file 63 lines, max 1371.
- py: 91 files, 1119 symbols; docstrings on 41% of symbols; functions snake_case (98%); types PascalCase (99%); median file 143 lines, max 1137.
- s: 20 files, 356 symbols; docstrings on 0% of symbols; functions snake_case (100%); median file 1100 lines, max 14935.
- Tests: 94 files under mcp, progs/src, tests; follow the existing naming (e.g. `test_minios_mcp.py`).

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

- God nodes (changes ripple widely): `arch/common/libc/stdio.h`, `arch/common/libc/string.h`, `arch/common/libc/stdlib.h`, `headers/sched.h`, `kernel/syscalls.c`
- Hotspots (complex and central): `arch/common/libc/stdio.h`, `kernel/syscalls.c`, `kernel/vga_fb.c`, `headers/kernel.h`, `headers/sched.h`
- Cycle: `progs/doomgeneric/r_data.h` -> `progs/doomgeneric/r_state.h` -> `progs/doomgeneric/r_data.h`
- Full blast radius: `readmenator-agent/GOTCHAS.md`; findings: `readmenator-agent/SECURITY.md`.

## 7. Session log (preserved across rebuilds)

Append with `readmenator . remember "<note>" --kind <kind>` (kinds: business, decision, rule, workflow, style, deliverable, gotcha, todo, note) or the MCP tool `readmenator.remember`. Record business rules, decisions and their reasons, workflow changes, and anything the next session must not rediscover.

<!-- readmenator:memory:notes:begin -->
<!-- readmenator:memory:notes:end -->
