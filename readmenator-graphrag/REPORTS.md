# GraphRAG Community Reports

Entities: 17143 | Relationships: 30239 | Communities: 14 | Themes: 5 | Text units: 16881

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

731 files in 14 communities and 5 themes. Highest-impact communities: progs/doomgeneric: d_englsh (7.0), progs/src (6.6), headers: syscalls (6.3). God nodes: arch/arm64/libc/stdio.h, arch/arm64/libc/string.h, arch/arm64/libc/stdlib.h, headers/sched.h, progs/doomgeneric/doomtype.h.

- [progs/doomgeneric: d_englsh] rating 7.0: `progs/doomgeneric/doomtype.h` ranks 1 by PageRank, 50 importers, 14 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- [progs/src] rating 6.6: `arch/arm64/libc/stdio.h` ranks 1 by PageRank, 160 importers, 2 symbols: Docstring: Names vendored code declares but never calls.
- [headers: syscalls] rating 6.3: `headers/sched.h` ranks 1 by PageRank, 41 importers, 187 symbols: Forward: full view lives in kernel.h (needs KFILE first); the PCB
- [unassigned files] rating 3.4: `arch/arm64/ramdisk.S` ranks 1 by PageRank, 0 importers, 2 symbols: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c.
- [progs/doomgeneric: info] rating 1.6: `progs/doomgeneric/net_defs.h` ranks 1 by PageRank, 9 importers, 28 symbols: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the...
- [headers: vga_fb] rating 1.1: `headers/wm_geom.h` ranks 1 by PageRank, 3 importers, 15 symbols: Docstring: Window geometry contract for the MiniOS desktop.
- [tools: minios] rating 0.7: `kernel/select.c` ranks 1 by PageRank, 11 importers, 8 symbols: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- [headers: kernel] rating 0.4: `headers/kernel.h` ranks 1 by PageRank, 4 importers, 428 symbols: The user-window memory layout (load base, stack, brk cap, graphics
- Key entities: file:progs/doomgeneric/d_englsh.h, file:progs/doomgeneric/st_stuff.c, file:progs/vedit/vedit.c, file:progs/minicraft/minicraft.c, file:kernel/syscalls.c, file:drivers/xhci.c
- Children: t0, t1, t2, t3, t4
- Root rating = highest community rating.

## progs/doomgeneric: d_englsh + progs/src +3 (`t0`, theme, rating 7.0)

Theme of 5 communities and 338 files: progs/doomgeneric: d_englsh (135 files, rating 7.0); progs/src (152 files, rating 6.6); progs/doomgeneric: info (30 files, rating 1.6); tools: minios (17 files, rating 0.7); progs/doomgeneric: i_cdmus (4 files, rating 0.1).

- [progs/doomgeneric: d_englsh] `progs/doomgeneric/doomtype.h` ranks 1 by PageRank, 50 importers, 14 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- [progs/doomgeneric: d_englsh] `arch/arm64/libc/strings.h` ranks 2 by PageRank, 1 importers, 1 symbols: Docstring: Present because vendored code includes it.
- [progs/src] `arch/arm64/libc/stdio.h` ranks 1 by PageRank, 160 importers, 2 symbols: Docstring: Names vendored code declares but never calls.
- [progs/src] `arch/arm64/libc/string.h` ranks 2 by PageRank, 101 importers, 6 symbols: Docstring: Memory and string functions the kernel provides (kernel/string.c).
- [progs/doomgeneric: info] `progs/doomgeneric/net_defs.h` ranks 1 by PageRank, 9 importers, 28 symbols: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the...
- [progs/doomgeneric: info] `progs/doomgeneric/m_fixed.h` ranks 2 by PageRank, 9 importers, 6 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- [tools: minios] `kernel/select.c` ranks 1 by PageRank, 11 importers, 8 symbols: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- [tools: minios] `progs/lua/minios.c` ranks 2 by PageRank, 4 importers, 17 symbols: msys5: minios.run(path[,args][,redirect]) -> run a program via SYS_SPAWN (215)  #include "lua.h" #include "lauxlib.h" #include <stdint.h> #include "minios_call.h" /* ── raw syscall helpers (progs/minios_call.h)...
- Key entities: file:progs/doomgeneric/d_englsh.h, file:progs/doomgeneric/st_stuff.c, file:progs/vedit/vedit.c, file:progs/minicraft/minicraft.c, file:progs/doomgeneric/info.c, file:progs/doomgeneric/net_defs.h, file:mcp/test_minios_mcp.py, file:progs/lua/minios.c
- Children: c2, c1, c4, c5, c8
- Theme rating = highest child community rating.

## headers: syscalls + headers: vga_fb +4 (`t1`, theme, rating 6.3)

Theme of 6 communities and 227 files: headers: syscalls (168 files, rating 6.3); headers: vga_fb (39 files, rating 1.1); headers: kernel (11 files, rating 0.4); headers/arch/arm64 (3 files, rating 0.4); headers: batch (3 files, rating 0.1); headers: tick (3 files, rating 0.1).

- [headers: syscalls] `headers/sched.h` ranks 1 by PageRank, 41 importers, 187 symbols: Forward: full view lives in kernel.h (needs KFILE first); the PCB
- [headers: syscalls] `headers/spinlock.h` ranks 2 by PageRank, 9 importers, 19 symbols: Lightweight spinlock for MiniOS kernel.
- [headers: vga_fb] `headers/wm_geom.h` ranks 1 by PageRank, 3 importers, 15 symbols: Docstring: Window geometry contract for the MiniOS desktop.
- [headers: vga_fb] `headers/wm_window.h` ranks 2 by PageRank, 4 importers, 10 symbols: Docstring: Unified window contract for the MiniOS desktop.
- [headers: kernel] `headers/kernel.h` ranks 1 by PageRank, 4 importers, 428 symbols: The user-window memory layout (load base, stack, brk cap, graphics
- [headers: kernel] `headers/ldso.h` ranks 2 by PageRank, 5 importers, 45 symbols: Docstring: headers/ldso.h -- minimal dynamic-linking (T8 ld.so) contract.
- [headers/arch/arm64] `headers/arch/cpu_ops.h` ranks 1 by PageRank, 1 importers, 1 symbols: Docstring: CPU primitives of the architecture being compiled.
- [headers/arch/arm64] `headers/arch/arm64/cpu_ops.h` ranks 2 by PageRank, 1 importers, 13 symbols: Docstring: AArch64 CPU primitives behind architecture-neutral names.
- Key entities: file:kernel/syscalls.c, file:drivers/xhci.c, file:kernel/vga_fb.c, file:drivers/kbd.c, file:headers/kernel.h, file:headers/ldso.h, file:headers/arch/x86/cpu_ops.h, file:headers/arch/arm64/cpu_ops.h
- Children: c0, c3, c6, c9, c10, c11
- Theme rating = highest child community rating.

## unassigned files (`t2`, theme, rating 3.4)

Theme of 1 communities and 157 files: unassigned files (157 files, rating 3.4).

- [unassigned files] `arch/arm64/ramdisk.S` ranks 1 by PageRank, 0 importers, 2 symbols: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c.
- [unassigned files] `arch/x86/ctx_sw.S` ranks 2 by PageRank, 0 importers, 9 symbols: sched_park_capture: captured the rest.
- Key entities: file:progs/asm/freedom.s, file:progs/asm/sign.s
- Children: c13
- Theme rating = highest child community rating.

## tools: test_gui_wm (`t3`, theme, rating 0.3)

Theme of 1 communities and 7 files: tools: test_gui_wm (7 files, rating 0.3).

- [tools: test_gui_wm] `tools/test_gui_wm.py` ranks 1 by PageRank, 6 importers, 17 symbols: GUI proof that graphics windows survive the WM.
- [tools: test_gui_wm] `tools/test_gui_gfxview.py` ranks 2 by PageRank, 0 importers, 7 symbols: pixel + serial proof of the graphics view contract.
- Key entities: file:tools/test_gui_wm.py, file:tools/test_readme_shot.py
- Children: c7
- Theme rating = highest child community rating.

## tools: doom_pwad (`t4`, theme, rating 0.1)

Theme of 1 communities and 2 files: tools: doom_pwad (2 files, rating 0.1).

- [tools: doom_pwad] `tools/doom_pwad.py` ranks 1 by PageRank, 3 importers, 25 symbols: grid map to vanilla Doom PWAD writer and checker.
- [tools: doom_pwad] `tests/test_doom_pwad.py` ranks 2 by PageRank, 0 importers, 44 symbols: host contract suite for tools/doom_pwad.py.
- Key entities: file:tests/test_doom_pwad.py, file:tools/doom_pwad.py
- Children: c12
- Theme rating = highest child community rating.

## progs/doomgeneric: d_englsh (`c2`, community, rating 7.0)

135 files under progs/doomgeneric (h 70, c 65), mostly utility. Core file progs/doomgeneric/doomtype.h (PageRank 0.0408, imported by 50 files): Copyright(C) 1993-1996 Id Software, Inc. Key abstractions: strcasecmp, strncasecmp, PACKEDATTR, PACKEDATTR, boolean, byte. Depends on progs/src (87), progs/doomgeneric: info (23), progs/doomgeneric: i_cdmus (2). Used by progs/doomgeneric: info (27), progs/src (23), progs/doomgeneric: i_cdmus (3).

- `progs/doomgeneric/doomtype.h` ranks 1 by PageRank, 50 importers, 14 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- `arch/arm64/libc/strings.h` ranks 2 by PageRank, 1 importers, 1 symbols: Docstring: Present because vendored code includes it.
- `progs/doomgeneric/doomdef.h` ranks 3 by PageRank, 41 importers, 9 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- Hotspot `progs/doomgeneric/d_main.c`: 29 symbols, 83 connections (score 0.34).
- Hotspot `progs/doomgeneric/g_game.c`: 54 symbols, 71 connections (score 0.32).
- Dependency cycle: r_data.h -> r_state.h -> r_data.h.
- Dataflow: 4 INFERRED issues (first: UNCHECKED_ALLOC in GetRegistryString).
- Surprising bridge: strings.h <-> uefi_tramp.h (9 hops across communities).
- Key entities: file:progs/doomgeneric/d_englsh.h, file:progs/doomgeneric/st_stuff.c, file:progs/doomgeneric/m_controls.h, file:progs/doomgeneric/p_local.h, file:progs/doomgeneric/p_spec.h, file:progs/doomgeneric/am_map.c, file:progs/doomgeneric/doomstat.h, file:progs/doomgeneric/m_menu.c
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 635.

## progs/src (`c1`, community, rating 6.6)

152 files under tests (c 113, h 39), mostly utility. Core file arch/arm64/libc/stdio.h (PageRank 0.0369, imported by 160 files): Docstring: Names vendored code declares but never calls. Key abstractions: ARM64_LIBC_STDIO_H, FILE, ARM64_LIBC_STRING_H, memcpy, memmove, memset. Depends on headers: syscalls (23), progs/doomgeneric: d_englsh (23), tools: minios (2). Used by progs/doomgeneric: d_englsh (87), headers: syscalls (33), headers: vga_fb (13).

- `arch/arm64/libc/stdio.h` ranks 1 by PageRank, 160 importers, 2 symbols: Docstring: Names vendored code declares but never calls.
- `arch/arm64/libc/string.h` ranks 2 by PageRank, 101 importers, 6 symbols: Docstring: Memory and string functions the kernel provides (kernel/string.c).
- `progs/minios_abi.h` ranks 3 by PageRank, 33 importers, 174 symbols: Single source of truth for the MiniOS user-kernel ABI.
- Hotspot `arch/arm64/libc/stdio.h`: 2 symbols, 161 connections (score 0.60).
- Hotspot `arch/arm64/libc/string.h`: 6 symbols, 102 connections (score 0.39).
- 1 layer violations, e.g. test_httpd.c (testing) -> httpd.h (presentation).
- Taint: 1 paths reach this group via subprocess.
- Dataflow: 8 INFERRED issues (first: UNINIT_USE in ecdsa_verify).
- Key entities: file:progs/vedit/vedit.c, file:progs/minicraft/minicraft.c, file:progs/minios_abi.h, file:progs/topogpt3/topogpt3.c, file:progs/pokemon/platform_minios.c, file:progs/wl/wl_mini.h, file:arch/arm64/libc/stdio.h, file:progs/doomedit/doomedit.c
- Rating 6.6/10 = 7 x PageRank share 0.94 + 3 x risk 0.00. Internal imports: 379.

## headers: syscalls (`c0`, community, rating 6.3)

168 files under headers (c 84, h 77, S 5, py 2), mostly utility. Core file headers/sched.h (PageRank 0.0094, imported by 41 files): Forward: full view lives in kernel.h (needs KFILE first); the PCB Key abstractions: sigstate, ctx_regs_t, proc_t, syscall_frame_t, cpu, SCHED_H. Depends on progs/src (33), headers: vga_fb (5), headers: kernel (5). Used by progs/src (23), headers: vga_fb (16), headers: kernel (4).

- `headers/sched.h` ranks 1 by PageRank, 41 importers, 187 symbols: Forward: full view lives in kernel.h (needs KFILE first); the PCB
- `headers/spinlock.h` ranks 2 by PageRank, 9 importers, 19 symbols: Lightweight spinlock for MiniOS kernel.
- `headers/arch/x86/boot/bootdefs.h` ranks 3 by PageRank, 17 importers, 180 symbols: centralized configuration for the MiniOS two-stage boot path.
- Hotspot `kernel/syscalls.c`: 252 symbols, 75 connections (score 0.52).
- Hotspot `kernel/shell.c`: 104 symbols, 78 connections (score 0.39).
- Taint: 13 paths reach this group via subprocess.
- Dataflow: 31 INFERRED issues (first: UNCHECKED_ALLOC in efi_main).
- Surprising bridge: strings.h <-> uefi_tramp.h (9 hops across communities).
- Key entities: file:kernel/syscalls.c, file:drivers/xhci.c, file:headers/vga_fb.h, file:headers/sched.h, file:headers/arch/x86/boot/bootdefs.h, file:net/net.c, file:arch/arm64/linux_sys.c, file:kernel/sched.c
- Rating 6.3/10 = 7 x PageRank share 0.89 + 3 x risk 0.00. Internal imports: 471.

## unassigned files (`c13`, community, rating 3.4)

157 files under tools (py 56, c 55, s 20, sh 18, S 5, h 2, lua 1), mostly utility. Core file arch/arm64/ramdisk.S (PageRank 0.0008, imported by 0 files): Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c. Key abstractions: arm64_ramdisk, arm64_ramdisk_end, sched_park_capture, switch_save_only, switch_to, switch_to_notrap.

- `arch/arm64/ramdisk.S` ranks 1 by PageRank, 0 importers, 2 symbols: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c.
- `arch/x86/ctx_sw.S` ranks 2 by PageRank, 0 importers, 9 symbols: sched_park_capture: captured the rest.
- `arch/x86/isr_stubs.S` ranks 3 by PageRank, 0 importers, 24 symbols.
- Hotspot `tools/minios_hyper.py`: 51 symbols, 12 connections (score 0.09).
- Hotspot `progs/asm/freedom.s`: 92 symbols, 0 connections (score 0.09).
- Key entities: file:progs/asm/freedom.s, file:progs/asm/sign.s, file:progs/src/sign.c, file:progs/src/aes.c, file:progs/src/lzss.c, file:progs/micropython/variants/minios/mpconfigvariant.h, file:kernel/cvm_host.c, file:progs/src/json.c
- Rating 3.4/10 = 7 x PageRank share 0.48 + 3 x risk 0.00. Internal imports: 0.

## progs/doomgeneric: info (`c4`, community, rating 1.6)

30 files under progs/doomgeneric (h 23, c 7), mostly utility. Core file progs/doomgeneric/net_defs.h (PageRank 0.0068, imported by 9 files): Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the... Key abstractions: net_connect_data_t, net_gamesettings_t, net_ticdiff_t, net_full_ticcmd_t, net_querydata_t, net_waitdata_t. Depends on progs/doomgeneric: d_englsh (27), progs/src (12). Used by progs/doomgeneric: d_englsh (23), progs/src (1).

- `progs/doomgeneric/net_defs.h` ranks 1 by PageRank, 9 importers, 28 symbols: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the...
- `progs/doomgeneric/m_fixed.h` ranks 2 by PageRank, 9 importers, 6 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- `progs/doomgeneric/d_ticcmd.h` ranks 3 by PageRank, 6 importers, 2 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- Hotspot `progs/doomgeneric/d_loop.c`: 18 symbols, 36 connections (score 0.15).
- Hotspot `progs/doomgeneric/info.c`: 74 symbols, 12 connections (score 0.11).
- Surprising bridge: uefi_tramp.h <-> d_items.c (9 hops across communities).
- Key entities: file:progs/doomgeneric/info.c, file:progs/doomgeneric/net_defs.h, file:progs/doomgeneric/r_defs.h, file:progs/doomgeneric/d_loop.c, file:progs/doomgeneric/tables.h, file:progs/doomgeneric/net_client.h, file:progs/doomgeneric/net_query.h, file:progs/doomgeneric/doomdata.h
- Rating 1.6/10 = 7 x PageRank share 0.23 + 3 x risk 0.00. Internal imports: 48.

## headers: vga_fb (`c3`, community, rating 1.1)

39 files under headers (h 23, c 16), mostly utility. Core file headers/wm_geom.h (PageRank 0.0028, imported by 3 files): Docstring: Window geometry contract for the MiniOS desktop. Key abstractions: wm_geom_config_t, wm_rect_t, WM_GEOM_H, WM_GEOM_CONFIG_DEFAULT, wm_rect_valid, wm_rect_contains. Depends on headers: syscalls (16), progs/src (13). Used by headers: syscalls (5), progs/src (1).

- `headers/wm_geom.h` ranks 1 by PageRank, 3 importers, 15 symbols: Docstring: Window geometry contract for the MiniOS desktop.
- `headers/wm_window.h` ranks 2 by PageRank, 4 importers, 10 symbols: Docstring: Unified window contract for the MiniOS desktop.
- `headers/drivers/modifiers.h` ranks 3 by PageRank, 4 importers, 11 symbols: Docstring: Unified modifier tracking for cooked and raw paths.
- Hotspot `kernel/vga_fb.c`: 314 symbols, 60 connections (score 0.52).
- Hotspot `drivers/kbd.c`: 38 symbols, 15 connections (score 0.09).
- 3 layer violations, e.g. test_startmenu.c (testing) -> ui_font.h (presentation).
- Dataflow: 7 INFERRED issues (first: DEAD_STORE in line).
- Key entities: file:kernel/vga_fb.c, file:drivers/kbd.c, file:headers/wm_events.h, file:kernel/startmenu.c, file:headers/desktop_shortcuts.h, file:headers/startmenu_model.h, file:headers/vga_fx.h, file:headers/ui_font.h
- Rating 1.1/10 = 7 x PageRank share 0.16 + 3 x risk 0.00. Internal imports: 53.

## tools: minios (`c5`, community, rating 0.7)

17 files under tools (py 13, c 3, h 1), mostly utility. Core file kernel/select.c (PageRank 0.0065, imported by 11 files): Docstring: select(2) and pselect6(2) over net_sys_poll, for every port. Key abstractions: SELECT_EINVAL, SELECT_ENOMEM, SELECT_EBADF, SELECT_NFDS_MAX, SELECT_TIMEVAL_BYTES, SELECT_TIMESPEC_BYTES. Depends on headers: syscalls (3), progs/src (3). Used by progs/src (2), headers: syscalls (1).

- `kernel/select.c` ranks 1 by PageRank, 11 importers, 8 symbols: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- `progs/lua/minios.c` ranks 2 by PageRank, 4 importers, 17 symbols: msys5: minios.run(path[,args][,redirect]) -> run a program via SYS_SPAWN (215)  #include "lua.h" #include "lauxlib.h" #include <stdint.h> #include "minios_call.h" /* ── raw syscall helpers (progs/minios_call.h)...
- `headers/select_map.h` ranks 3 by PageRank, 3 importers, 16 symbols: Docstring: select_map.h -- fd_set <-> pollfd translation for select(2).
- Hotspot `mcp/test_minios_mcp.py`: 107 symbols, 16 connections (score 0.16).
- Hotspot `kernel/select.c`: 8 symbols, 20 connections (score 0.08).
- Taint: 6 paths reach this group via subprocess.
- Key entities: file:mcp/test_minios_mcp.py, file:progs/lua/minios.c, file:headers/select_map.h, file:kernel/select.c, file:tools/boot_wl.py, file:progs/micropython/variants/minios/lib/mip.py, file:tests/test_select_map.c, sym:mcp/test_minios_mcp.py::tool@110
- Rating 0.7/10 = 7 x PageRank share 0.09 + 3 x risk 0.00. Internal imports: 16.

## headers: kernel (`c6`, community, rating 0.4)

11 files under headers (h 8, c 3), mostly utility. Core file headers/kernel.h (PageRank 0.0026, imported by 4 files): The user-window memory layout (load base, stack, brk cap, graphics Key abstractions: console_turn_t, RDFile, vfs_dirent, vfs_ops, vfs_file, kfile. Depends on headers: syscalls (4), progs/src (4). Used by headers: syscalls (5), progs/src (1).

- `headers/kernel.h` ranks 1 by PageRank, 4 importers, 428 symbols: The user-window memory layout (load base, stack, brk cap, graphics
- `headers/ldso.h` ranks 2 by PageRank, 5 importers, 45 symbols: Docstring: headers/ldso.h -- minimal dynamic-linking (T8 ld.so) contract.
- `headers/arch/x86/port_io.h` ranks 3 by PageRank, 2 importers, 9 symbols: Docstring: x86 port I/O accessors and the deadline-bounded port poll.
- Hotspot `headers/kernel.h`: 428 symbols, 18 connections (score 0.47).
- Hotspot `headers/ldso.h`: 45 symbols, 5 connections (score 0.06).
- Key entities: file:headers/kernel.h, file:headers/ldso.h, file:kernel/editor.c, file:headers/arch/x86/platform.h, file:kernel/ldso_parse.c, file:headers/arch/arm64/platform.h, file:tests/test_ldso.c, file:headers/arch/x86/port_io.h
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 12.

## headers/arch/arm64 (`c9`, community, rating 0.4)

3 files under headers/arch/arm64 (h 3), mostly utility. Core file headers/arch/cpu_ops.h (PageRank 0.0077, imported by 1 files): Docstring: CPU primitives of the architecture being compiled. Key abstractions: ARCH_CPU_OPS_H, ARCH_ARM64_CPU_OPS_H, arch_cpu_relax, arch_wait, arch_irq_save, arch_irq_restore. Used by headers: syscalls (1).

- `headers/arch/cpu_ops.h` ranks 1 by PageRank, 1 importers, 1 symbols: Docstring: CPU primitives of the architecture being compiled.
- `headers/arch/arm64/cpu_ops.h` ranks 2 by PageRank, 1 importers, 13 symbols: Docstring: AArch64 CPU primitives behind architecture-neutral names.
- `headers/arch/x86/cpu_ops.h` ranks 3 by PageRank, 1 importers, 15 symbols: Docstring: x86 CPU primitives behind architecture-neutral names.
- Hotspot `headers/arch/cpu_ops.h`: 1 symbols, 5 connections (score 0.02).
- Hotspot `headers/arch/x86/cpu_ops.h`: 15 symbols, 1 connections (score 0.02).
- Key entities: file:headers/arch/x86/cpu_ops.h, file:headers/arch/arm64/cpu_ops.h, file:headers/arch/cpu_ops.h, sym:headers/arch/arm64/cpu_ops.h::ARCH_ARM64_CPU_OPS_H@7, sym:headers/arch/arm64/cpu_ops.h::arch_cpu_nop@74, sym:headers/arch/arm64/cpu_ops.h::arch_cpu_relax@10, sym:headers/arch/arm64/cpu_ops.h::arch_cycle_counter@48, sym:headers/arch/arm64/cpu_ops.h::arch_halt@55
- Rating 0.4/10 = 7 x PageRank share 0.06 + 3 x risk 0.00. Internal imports: 2.

## tools: test_gui_wm (`c7`, community, rating 0.3)

7 files under tools (py 7), mostly testing. Core file tools/test_gui_wm.py (PageRank 0.0047, imported by 6 files): GUI proof that graphics windows survive the WM. Key abstractions: Guest, note, snapshot, wait_prompt, send, qmp_cmd.

- `tools/test_gui_wm.py` ranks 1 by PageRank, 6 importers, 17 symbols: GUI proof that graphics windows survive the WM.
- `tools/test_gui_gfxview.py` ranks 2 by PageRank, 0 importers, 7 symbols: pixel + serial proof of the graphics view contract.
- `tools/test_gui_menu.py` ranks 3 by PageRank, 0 importers, 1 symbols: serial proof that the minicraft pause menu works.
- Hotspot `tools/test_gui_wm.py`: 17 symbols, 17 connections (score 0.08).
- Hotspot `tools/test_readme_shot.py`: 8 symbols, 10 connections (score 0.04).
- Key entities: file:tools/test_gui_wm.py, file:tools/test_readme_shot.py, file:tools/test_gui_pointer.py, sym:tools/test_gui_wm.py::main@214, file:tools/test_gui_gfxview.py, file:tools/test_gui_term.py, sym:tools/test_gui_gfxview.py::main@110, sym:tools/test_readme_shot.py::main@140
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 6.

## headers: batch (`c10`, community, rating 0.1)

3 files under headers (c 2, h 1), mostly utility. Core file headers/batch.h (PageRank 0.0018, imported by 3 files): Docstring: batch.h -- Batched synchronous syscall submission. Key abstractions: batch_op_t, BATCH_H, BATCH_MAX_OPS, BATCH_OP_NOP, BATCH_OP_YIELD, BATCH_OP_TIME. Depends on progs/src (1). Used by headers: syscalls (1).

- `headers/batch.h` ranks 1 by PageRank, 3 importers, 12 symbols: Docstring: batch.h -- Batched synchronous syscall submission.
- `kernel/batch.c` ranks 2 by PageRank, 0 importers, 1 symbols: Docstring: kernel/batch.c -- Ordered batch executor.
- `tests/test_batch.c` ranks 3 by PageRank, 0 importers, 3 symbols: Docstring: Host test for kernel/batch.c (make test-batch).
- Hotspot `headers/batch.h`: 12 symbols, 4 connections (score 0.03).
- Hotspot `tests/test_batch.c`: 3 symbols, 4 connections (score 0.02).
- Key entities: file:headers/batch.h, file:tests/test_batch.c, file:kernel/batch.c, sym:headers/batch.h::BATCH_ERR_COUNT@49, sym:headers/batch.h::BATCH_ERR_OPCODE@51, sym:headers/batch.h::BATCH_ERR_PTR@50, sym:headers/batch.h::BATCH_H@2, sym:headers/batch.h::BATCH_MAX_OPS@41
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 2.

## headers: tick (`c11`, community, rating 0.1)

3 files under headers (c 2, h 1), mostly utility. Core file headers/tick.h (PageRank 0.0018, imported by 3 files): Docstring: Tick listener bus contract. Key abstractions: tick_config_t, TICK_H, TICK_MAX_AUDIO_LISTENERS, TICK_MAX_DESKTOP_LISTENERS, TICK_MAX_USB_LISTENERS, TICK_CONFIG_DEFAULT. Depends on progs/src (1). Used by headers: syscalls (1).

- `headers/tick.h` ranks 1 by PageRank, 3 importers, 16 symbols: Docstring: Tick listener bus contract.
- `kernel/tick.c` ranks 2 by PageRank, 0 importers, 11 symbols: Docstring: Tick listener bus implementation.
- `tests/test_tick.c` ranks 3 by PageRank, 0 importers, 6 symbols: Docstring: Host test for kernel/tick.c (make test-tick).
- Hotspot `headers/tick.h`: 16 symbols, 3 connections (score 0.03).
- Hotspot `kernel/tick.c`: 11 symbols, 3 connections (score 0.02).
- Key entities: file:headers/tick.h, file:kernel/tick.c, file:tests/test_tick.c, sym:headers/tick.h::TICK_CONFIG_DEFAULT@37, sym:headers/tick.h::TICK_H@19, sym:headers/tick.h::TICK_MAX_AUDIO_LISTENERS@29, sym:headers/tick.h::TICK_MAX_DESKTOP_LISTENERS@31, sym:headers/tick.h::TICK_MAX_USB_LISTENERS@34
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 2.

## tools: doom_pwad (`c12`, community, rating 0.1)

2 files under tests (py 2), mostly testing. Core file tools/doom_pwad.py (PageRank 0.0014, imported by 3 files): grid map to vanilla Doom PWAD writer and checker. Key abstractions: DoomPwadConfig, PwadError, pad_tex, parse_grid, grid_extents, is_wall.

- `tools/doom_pwad.py` ranks 1 by PageRank, 3 importers, 25 symbols: grid map to vanilla Doom PWAD writer and checker.
- `tests/test_doom_pwad.py` ranks 2 by PageRank, 0 importers, 44 symbols: host contract suite for tools/doom_pwad.py.
- Hotspot `tests/test_doom_pwad.py`: 44 symbols, 10 connections (score 0.08).
- Hotspot `tools/doom_pwad.py`: 25 symbols, 6 connections (score 0.05).
- Key entities: file:tests/test_doom_pwad.py, file:tools/doom_pwad.py, sym:tools/doom_pwad.py::check_pwad@639, sym:tools/doom_pwad.py::parse_grid@172, sym:tools/doom_pwad.py::build_pwad@597, sym:tools/doom_pwad.py::read_pwad@616, sym:tools/doom_pwad.py::PwadError@161, sym:tools/doom_pwad.py::build_lumps@516
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 3.

## progs/doomgeneric: i_cdmus (`c8`, community, rating 0.1)

4 files under progs/doomgeneric (c 2, h 2), mostly utility. Core file progs/pokemon/minios_stubs/SDL.h (PageRank 0.0012, imported by 4 files): stub for MiniOS cross-compilation Key abstractions: SDL_H_STUB_MINIOS, Uint64, Uint32, Sint32, Sint16, Uint8. Depends on progs/src (3), progs/doomgeneric: d_englsh (3). Used by progs/doomgeneric: d_englsh (2).

- `progs/pokemon/minios_stubs/SDL.h` ranks 1 by PageRank, 4 importers, 10 symbols: stub for MiniOS cross-compilation
- `progs/doomgeneric/i_cdmus.h` ranks 2 by PageRank, 1 importers, 18 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- `progs/doomgeneric/doomgeneric_sdl.c` ranks 3 by PageRank, 0 importers, 10 symbols: doomgeneric for soso os
- Hotspot `progs/doomgeneric/doomgeneric_sdl.c`: 10 symbols, 12 connections (score 0.05).
- Hotspot `progs/doomgeneric/i_cdmus.c`: 9 symbols, 9 connections (score 0.04).
- Key entities: file:progs/doomgeneric/i_cdmus.h, file:progs/doomgeneric/i_cdmus.c, file:progs/doomgeneric/doomgeneric_sdl.c, file:progs/pokemon/minios_stubs/SDL.h, sym:progs/doomgeneric/doomgeneric_sdl.c::DG_DrawFrame@112, sym:progs/doomgeneric/doomgeneric_sdl.c::DG_GetKey@133, sym:progs/doomgeneric/doomgeneric_sdl.c::DG_GetTicksMs@128, sym:progs/doomgeneric/doomgeneric_sdl.c::DG_Init@93
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 3.
