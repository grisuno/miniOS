# GraphRAG Community Reports

Entities: 18535 | Relationships: 32411 | Communities: 18 | Themes: 7 | Text units: 18266

Query with `readmenator . ask "<question>"` (local: BM25 + Personalized PageRank; global: map-reduce over these reports) or the MCP tool `readmenator.graphrag`.

## Project overview (`root`, root, rating 7.0)

776 files in 18 communities and 7 themes. Highest-impact communities: headers: kernel (7.0), progs/doomgeneric: d_englsh (6.9), progs/src: vedit (6.7). God nodes: arch/common/libc/stdio.h, arch/common/libc/string.h, arch/common/libc/stdlib.h, headers/sched.h, kernel/syscalls.c.

- [headers: kernel] rating 7.0: `headers/sched.h` ranks 1 by PageRank, 49 importers, 211 symbols: Forward: full view lives in kernel.h (needs KFILE first); the PCB
- [progs/doomgeneric: d_englsh] rating 6.9: `progs/doomgeneric/doomtype.h` ranks 1 by PageRank, 50 importers, 14 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- [progs/src: vedit] rating 6.7: `arch/common/libc/stdio.h` ranks 1 by PageRank, 164 importers, 2 symbols: Docstring: Names vendored code declares but never calls.
- [unassigned files] rating 3.3: `arch/common/ramdisk.S` ranks 1 by PageRank, 0 importers, 2 symbols: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c.
- [progs/doomgeneric: info] rating 1.5: `progs/doomgeneric/net_defs.h` ranks 1 by PageRank, 9 importers, 28 symbols: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the...
- [headers: vga_fb] rating 1.0: `headers/wm_geom.h` ranks 1 by PageRank, 3 importers, 15 symbols: Docstring: Window geometry contract for the MiniOS desktop.
- [tools: select] rating 0.6: `kernel/select.c` ranks 1 by PageRank, 11 importers, 46 symbols: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- [headers/arch/riscv64: cvm_host] rating 0.5: `headers/arch/cpu_ops.h` ranks 1 by PageRank, 2 importers, 1 symbols: Docstring: CPU primitives of the architecture being compiled.
- Key entities: file:headers/kernel.h, file:kernel/syscalls.c, file:progs/doomgeneric/d_englsh.h, file:progs/doomgeneric/st_stuff.c, file:progs/vedit/vedit.c, file:progs/minicraft/minicraft.c
- Children: t0, t1, t2, t3, t4, t5, t6
- Root rating = highest community rating.

## headers: kernel + tools: select +4 (`t1`, theme, rating 7.0)

Theme of 6 communities and 213 files: headers: kernel (179 files, rating 7.0); tools: select (16 files, rating 0.6); headers/arch/riscv64: cvm_host (5 files, rating 0.5); headers/arch/x86 (7 files, rating 0.3); headers/arch/riscv64: machine (3 files, rating 0.2); headers: tick (3 files, rating 0.1).

- [headers: kernel] `headers/sched.h` ranks 1 by PageRank, 49 importers, 211 symbols: Forward: full view lives in kernel.h (needs KFILE first); the PCB
- [headers: kernel] `headers/spinlock.h` ranks 2 by PageRank, 9 importers, 19 symbols: Lightweight spinlock for MiniOS kernel.
- [tools: select] `kernel/select.c` ranks 1 by PageRank, 11 importers, 46 symbols: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- [tools: select] `progs/lua/minios.c` ranks 2 by PageRank, 4 importers, 17 symbols: msys5: minios.run(path[,args][,redirect]) -> run a program via SYS_SPAWN (215)  #include "lua.h" #include "lauxlib.h" #include <stdint.h> #include "minios_call.h" /* ── raw syscall helpers (progs/minios_call.h)...
- [headers/arch/riscv64: cvm_host] `headers/arch/cpu_ops.h` ranks 1 by PageRank, 2 importers, 1 symbols: Docstring: CPU primitives of the architecture being compiled.
- [headers/arch/riscv64: cvm_host] `headers/arch/arm64/cpu_ops.h` ranks 2 by PageRank, 1 importers, 13 symbols: Docstring: AArch64 CPU primitives behind architecture-neutral names.
- [headers/arch/x86] `headers/arch/common/platform.h` ranks 1 by PageRank, 2 importers, 12 symbols: Docstring: Platform services every device-tree port shares.
- [headers/arch/x86] `headers/arch/x86/port_io.h` ranks 2 by PageRank, 2 importers, 9 symbols: Docstring: x86 port I/O accessors and the deadline-bounded port poll.
- Key entities: file:headers/kernel.h, file:kernel/syscalls.c, file:mcp/test_minios_mcp.py, file:kernel/select.c, file:kernel/cvm_host.c, file:headers/arch/x86/cpu_ops.h, file:headers/arch/x86/platform.h, file:headers/arch/common/platform.h
- Children: c0, c5, c11, c8, c13, c15
- Theme rating = highest child community rating.

## progs/doomgeneric: d_englsh + progs/src: vedit +5 (`t0`, theme, rating 6.9)

Theme of 7 communities and 387 files: progs/doomgeneric: d_englsh (139 files, rating 6.9); progs/src: vedit (166 files, rating 6.7); progs/doomgeneric: info (27 files, rating 1.5); headers: vga_fb (35 files, rating 1.0); progs/src: bx3d (8 files, rating 0.3); fs (9 files, rating 0.2); headers: batch (3 files, rating 0.1).

- [progs/doomgeneric: d_englsh] `progs/doomgeneric/doomtype.h` ranks 1 by PageRank, 50 importers, 14 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- [progs/doomgeneric: d_englsh] `arch/common/libc/strings.h` ranks 2 by PageRank, 1 importers, 1 symbols: Docstring: Present because vendored code includes it.
- [progs/src: vedit] `arch/common/libc/stdio.h` ranks 1 by PageRank, 164 importers, 2 symbols: Docstring: Names vendored code declares but never calls.
- [progs/src: vedit] `progs/minios_abi.h` ranks 2 by PageRank, 38 importers, 175 symbols: Single source of truth for the MiniOS user-kernel ABI.
- [progs/doomgeneric: info] `progs/doomgeneric/net_defs.h` ranks 1 by PageRank, 9 importers, 28 symbols: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the...
- [progs/doomgeneric: info] `progs/doomgeneric/m_fixed.h` ranks 2 by PageRank, 9 importers, 6 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- [headers: vga_fb] `headers/wm_geom.h` ranks 1 by PageRank, 3 importers, 15 symbols: Docstring: Window geometry contract for the MiniOS desktop.
- [headers: vga_fb] `headers/wm_window.h` ranks 2 by PageRank, 4 importers, 10 symbols: Docstring: Unified window contract for the MiniOS desktop.
- Key entities: file:progs/doomgeneric/d_englsh.h, file:progs/doomgeneric/st_stuff.c, file:progs/vedit/vedit.c, file:progs/minicraft/minicraft.c, file:progs/doomgeneric/info.c, file:progs/doomgeneric/net_defs.h, file:kernel/vga_fb.c, file:drivers/kbd.c
- Children: c2, c1, c4, c3, c7, c6, c14
- Theme rating = highest child community rating.

## unassigned files (`t2`, theme, rating 3.3)

Theme of 1 communities and 157 files: unassigned files (157 files, rating 3.3).

- [unassigned files] `arch/common/ramdisk.S` ranks 1 by PageRank, 0 importers, 2 symbols: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c.
- [unassigned files] `arch/x86/ctx_sw.S` ranks 2 by PageRank, 0 importers, 9 symbols: sched_park_capture: captured the rest.
- Key entities: file:progs/asm/freedom.s, file:progs/asm/sign.s
- Children: c17
- Theme rating = highest child community rating.

## tools: test_gui_wm (`t3`, theme, rating 0.3)

Theme of 1 communities and 7 files: tools: test_gui_wm (7 files, rating 0.3).

- [tools: test_gui_wm] `tools/test_gui_wm.py` ranks 1 by PageRank, 6 importers, 17 symbols: GUI proof that graphics windows survive the WM.
- [tools: test_gui_wm] `tools/test_gui_gfxview.py` ranks 2 by PageRank, 0 importers, 7 symbols: pixel + serial proof of the graphics view contract.
- Key entities: file:tools/test_gui_wm.py, file:tools/test_readme_shot.py
- Children: c9
- Theme rating = highest child community rating.

## tools: bx3d_render_bob (`t4`, theme, rating 0.2)

Theme of 1 communities and 6 files: tools: bx3d_render_bob (6 files, rating 0.2).

- [tools: bx3d_render_bob] `tools/bx3d_pack.py` ranks 1 by PageRank, 5 importers, 21 symbols: reusable BX3D scene-pack codec for MiniOS.
- [tools: bx3d_render_bob] `tools/bx3d_tilegen.py` ranks 2 by PageRank, 1 importers, 19 symbols: tile-map level generator for MiniOS BX3D games.
- Key entities: file:tools/bx3d_render_bob.py, file:tools/bx3d_pack.py
- Children: c10
- Theme rating = highest child community rating.

## tools: profile_guest (`t5`, theme, rating 0.1)

Theme of 1 communities and 4 files: tools: profile_guest (4 files, rating 0.1).

- [tools: profile_guest] `tools/test_gui_freedom.py` ranks 1 by PageRank, 3 importers, 32 symbols: GUI proof that freedom-gui takes real input.
- [tools: profile_guest] `tools/profile_guest.py` ranks 2 by PageRank, 0 importers, 14 symbols: where the kernel spends its time, by sampling a guest.
- Key entities: file:tools/test_gui_freedom.py, file:tools/profile_guest.py
- Children: c12
- Theme rating = highest child community rating.

## tools: doom_pwad (`t6`, theme, rating 0.1)

Theme of 1 communities and 2 files: tools: doom_pwad (2 files, rating 0.1).

- [tools: doom_pwad] `tools/doom_pwad.py` ranks 1 by PageRank, 3 importers, 25 symbols: grid map to vanilla Doom PWAD writer and checker.
- [tools: doom_pwad] `tests/test_doom_pwad.py` ranks 2 by PageRank, 0 importers, 44 symbols: host contract suite for tools/doom_pwad.py.
- Key entities: file:tests/test_doom_pwad.py, file:tools/doom_pwad.py
- Children: c16
- Theme rating = highest child community rating.

## headers: kernel (`c0`, community, rating 7.0)

179 files under headers (h 88, c 86, S 5), mostly utility. Core file headers/sched.h (PageRank 0.0106, imported by 49 files): Forward: full view lives in kernel.h (needs KFILE first); the PCB Key abstractions: sigstate, ctx_regs_t, proc_t, syscall_frame_t, cpu, SCHED_H. Depends on progs/src: vedit (17), headers: vga_fb (4), fs (2). Used by progs/src: vedit (35), headers: vga_fb (16), fs (10).

- `headers/sched.h` ranks 1 by PageRank, 49 importers, 211 symbols: Forward: full view lives in kernel.h (needs KFILE first); the PCB
- `headers/spinlock.h` ranks 2 by PageRank, 9 importers, 19 symbols: Lightweight spinlock for MiniOS kernel.
- `headers/vma.h` ranks 3 by PageRank, 8 importers, 26 symbols: vma_ctx_t: Per-process VMA context (multitask foundation): every non-CLONE_VM process owns its live/free trees plus a private node pool, so two concurrent jobs never corrupt each other's mmap bookkeeping the way the old single global...
- Hotspot `kernel/syscalls.c`: 318 symbols, 77 connections (score 0.56).
- Hotspot `headers/kernel.h`: 450 symbols, 20 connections (score 0.47).
- Taint: 12 paths reach this group via exec.
- Dataflow: 33 INFERRED issues (first: UNCHECKED_ALLOC in efi_main).
- Surprising bridge: start.S <-> bobmap.h (10 hops across communities).
- Key entities: file:headers/kernel.h, file:kernel/syscalls.c, file:headers/sched.h, file:drivers/xhci.c, file:headers/vga_fb.h, file:arch/common/linux_sys.c, file:net/net.c, file:headers/arch/x86/boot/bootdefs.h
- Rating 7.0/10 = 7 x PageRank share 1.00 + 3 x risk 0.00. Internal imports: 506.

## progs/doomgeneric: d_englsh (`c2`, community, rating 6.9)

139 files under progs/doomgeneric (h 73, c 66), mostly utility. Core file progs/doomgeneric/doomtype.h (PageRank 0.0379, imported by 50 files): Copyright(C) 1993-1996 Id Software, Inc. Key abstractions: strcasecmp, strncasecmp, PACKEDATTR, PACKEDATTR, boolean, byte. Depends on progs/src: vedit (85), progs/doomgeneric: info (22). Used by progs/src: vedit (35), progs/doomgeneric: info (21).

- `progs/doomgeneric/doomtype.h` ranks 1 by PageRank, 50 importers, 14 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- `arch/common/libc/strings.h` ranks 2 by PageRank, 1 importers, 1 symbols: Docstring: Present because vendored code includes it.
- `progs/doomgeneric/doomdef.h` ranks 3 by PageRank, 41 importers, 9 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- Hotspot `progs/doomgeneric/d_main.c`: 29 symbols, 83 connections (score 0.33).
- Hotspot `progs/doomgeneric/g_game.c`: 54 symbols, 71 connections (score 0.31).
- Dependency cycle: r_data.h -> r_state.h -> r_data.h.
- Dataflow: 4 INFERRED issues (first: UNCHECKED_ALLOC in GetRegistryString).
- Surprising bridge: strings.h <-> start.S (10 hops across communities).
- Key entities: file:progs/doomgeneric/d_englsh.h, file:progs/doomgeneric/st_stuff.c, file:progs/doomgeneric/m_controls.h, file:progs/doomgeneric/p_local.h, file:progs/doomgeneric/p_spec.h, file:progs/doomgeneric/am_map.c, file:progs/doomgeneric/doomstat.h, file:progs/doomgeneric/m_menu.c
- Rating 6.9/10 = 7 x PageRank share 0.99 + 3 x risk 0.00. Internal imports: 639.

## progs/src: vedit (`c1`, community, rating 6.7)

166 files under tests (c 125, h 38, py 3), mostly utility. Core file arch/common/libc/stdio.h (PageRank 0.0345, imported by 164 files): Docstring: Names vendored code declares but never calls. Key abstractions: PORT_LIBC_STDIO_H, FILE, MINIOS_ABI_H, MINIOS_SYS_SETTING, MINIOS_ABI_VERSION, MINIOS_ABI_CHECKSUM. Depends on headers: kernel (35), progs/doomgeneric: d_englsh (35), headers: vga_fb (4). Used by progs/doomgeneric: d_englsh (85), headers: kernel (17), headers: vga_fb (9).

- `arch/common/libc/stdio.h` ranks 1 by PageRank, 164 importers, 2 symbols: Docstring: Names vendored code declares but never calls.
- `progs/minios_abi.h` ranks 2 by PageRank, 38 importers, 175 symbols: Single source of truth for the MiniOS user-kernel ABI.
- `arch/common/libc/string.h` ranks 3 by PageRank, 105 importers, 6 symbols: Docstring: Memory and string functions the kernel provides (kernel/string.c).
- Hotspot `arch/common/libc/stdio.h`: 2 symbols, 165 connections (score 0.60).
- Hotspot `arch/common/libc/string.h`: 6 symbols, 106 connections (score 0.39).
- 2 layer violations, e.g. test_httpd.c (testing) -> httpd.h (presentation).
- Taint: 1 paths reach this group via exec.
- Dataflow: 5 INFERRED issues (first: DEAD_STORE in signal_on_altstack).
- Key entities: file:progs/vedit/vedit.c, file:progs/minicraft/minicraft.c, file:progs/minios_abi.h, file:progs/topogpt3/topogpt3.c, file:progs/pokemon/platform_minios.c, file:arch/common/libc/stdio.h, file:progs/wl/wl_mini.h, file:progs/doomedit/doomedit.c
- Rating 6.7/10 = 7 x PageRank share 0.95 + 3 x risk 0.00. Internal imports: 435.

## unassigned files (`c17`, community, rating 3.3)

157 files under tools (py 56, c 55, s 20, sh 18, S 5, h 2, lua 1), mostly utility. Core file arch/common/ramdisk.S (PageRank 0.0007, imported by 0 files): Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c. Key abstractions: port_ramdisk, port_ramdisk_end, sched_park_capture, switch_save_only, switch_to, switch_to_notrap.

- `arch/common/ramdisk.S` ranks 1 by PageRank, 0 importers, 2 symbols: Docstring: The data files every boot needs (font, start menu, aliases), packed by tools/mkramdisk.py and unpacked by fs/ramdisk.c.
- `arch/x86/ctx_sw.S` ranks 2 by PageRank, 0 importers, 9 symbols: sched_park_capture: captured the rest.
- `arch/x86/isr_stubs.S` ranks 3 by PageRank, 0 importers, 24 symbols.
- Hotspot `tools/minios_hyper.py`: 51 symbols, 12 connections (score 0.09).
- Hotspot `progs/asm/freedom.s`: 92 symbols, 0 connections (score 0.08).
- Key entities: file:progs/asm/freedom.s, file:progs/asm/sign.s, file:progs/src/sign.c, file:progs/src/aes.c, file:progs/src/lzss.c, file:progs/micropython/variants/minios/mpconfigvariant.h, file:progs/src/json.c, file:progs/src/mtop.c
- Rating 3.3/10 = 7 x PageRank share 0.47 + 3 x risk 0.00. Internal imports: 0.

## progs/doomgeneric: info (`c4`, community, rating 1.5)

27 files under progs/doomgeneric (h 22, c 5), mostly utility. Core file progs/doomgeneric/net_defs.h (PageRank 0.0063, imported by 9 files): Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the... Key abstractions: net_connect_data_t, net_gamesettings_t, net_ticdiff_t, net_full_ticcmd_t, net_querydata_t, net_waitdata_t. Depends on progs/doomgeneric: d_englsh (21), progs/src: vedit (6). Used by progs/doomgeneric: d_englsh (22), progs/src: vedit (3).

- `progs/doomgeneric/net_defs.h` ranks 1 by PageRank, 9 importers, 28 symbols: Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation; either version 2 of the...
- `progs/doomgeneric/m_fixed.h` ranks 2 by PageRank, 9 importers, 6 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- `progs/doomgeneric/d_ticcmd.h` ranks 3 by PageRank, 6 importers, 2 symbols: Copyright(C) 1993-1996 Id Software, Inc.
- Hotspot `progs/doomgeneric/d_loop.c`: 18 symbols, 36 connections (score 0.15).
- Hotspot `progs/doomgeneric/info.c`: 74 symbols, 12 connections (score 0.11).
- Key entities: file:progs/doomgeneric/info.c, file:progs/doomgeneric/net_defs.h, file:progs/doomgeneric/r_defs.h, file:progs/doomgeneric/d_loop.c, file:progs/doomgeneric/tables.h, file:progs/doomgeneric/net_client.h, file:progs/doomgeneric/net_query.h, file:progs/doomgeneric/doomdata.h
- Rating 1.5/10 = 7 x PageRank share 0.22 + 3 x risk 0.00. Internal imports: 45.

## headers: vga_fb (`c3`, community, rating 1.0)

35 files under headers (h 22, c 13), mostly utility. Core file headers/wm_geom.h (PageRank 0.0026, imported by 3 files): Docstring: Window geometry contract for the MiniOS desktop. Key abstractions: wm_geom_config_t, wm_rect_t, WM_GEOM_H, WM_GEOM_CONFIG_DEFAULT, wm_rect_valid, wm_rect_contains. Depends on headers: kernel (16), progs/src: vedit (9). Used by headers: kernel (4), progs/src: vedit (4).

- `headers/wm_geom.h` ranks 1 by PageRank, 3 importers, 15 symbols: Docstring: Window geometry contract for the MiniOS desktop.
- `headers/wm_window.h` ranks 2 by PageRank, 4 importers, 10 symbols: Docstring: Unified window contract for the MiniOS desktop.
- `headers/drivers/modifiers.h` ranks 3 by PageRank, 4 importers, 11 symbols: Docstring: Unified modifier tracking for cooked and raw paths.
- Hotspot `kernel/vga_fb.c`: 314 symbols, 60 connections (score 0.50).
- Hotspot `drivers/kbd.c`: 38 symbols, 15 connections (score 0.09).
- 2 layer violations, e.g. test_wm.c (testing) -> wm_render.h (presentation).
- Dataflow: 7 INFERRED issues (first: DEAD_STORE in line).
- Key entities: file:kernel/vga_fb.c, file:drivers/kbd.c, file:headers/wm_events.h, file:kernel/startmenu.c, file:headers/desktop_shortcuts.h, file:headers/startmenu_model.h, file:headers/vga_fx.h, file:headers/ui_font.h
- Rating 1.0/10 = 7 x PageRank share 0.14 + 3 x risk 0.00. Internal imports: 48.

## tools: select (`c5`, community, rating 0.6)

16 files under tools (py 13, c 2, h 1), mostly utility. Core file kernel/select.c (PageRank 0.0061, imported by 11 files): Docstring: select(2) and pselect6(2) over net_sys_poll, for every port. Key abstractions: epoll_item, epoll_state, linux_epoll_event, SELECT_EINVAL, SELECT_ENOMEM, SELECT_EBADF. Depends on headers: kernel (5), progs/src: vedit (1). Used by progs/src: vedit (3), headers: kernel (1).

- `kernel/select.c` ranks 1 by PageRank, 11 importers, 46 symbols: Docstring: select(2) and pselect6(2) over net_sys_poll, for every port.
- `progs/lua/minios.c` ranks 2 by PageRank, 4 importers, 17 symbols: msys5: minios.run(path[,args][,redirect]) -> run a program via SYS_SPAWN (215)  #include "lua.h" #include "lauxlib.h" #include <stdint.h> #include "minios_call.h" /* ── raw syscall helpers (progs/minios_call.h)...
- `headers/select_map.h` ranks 3 by PageRank, 3 importers, 16 symbols: Docstring: select_map.h -- fd_set <-> pollfd translation for select(2).
- Hotspot `mcp/test_minios_mcp.py`: 107 symbols, 16 connections (score 0.15).
- Hotspot `kernel/select.c`: 46 symbols, 24 connections (score 0.13).
- Key entities: file:mcp/test_minios_mcp.py, file:kernel/select.c, file:progs/lua/minios.c, file:headers/select_map.h, file:tools/boot_wl.py, file:progs/micropython/variants/minios/lib/mip.py, file:tools/minios_gui.py, sym:mcp/test_minios_mcp.py::tool@110
- Rating 0.6/10 = 7 x PageRank share 0.09 + 3 x risk 0.00. Internal imports: 15.

## headers/arch/riscv64: cvm_host (`c11`, community, rating 0.5)

5 files under headers/arch/riscv64 (h 4, c 1), mostly utility. Core file headers/arch/cpu_ops.h (PageRank 0.0080, imported by 2 files): Docstring: CPU primitives of the architecture being compiled. Key abstractions: ARCH_CPU_OPS_H, ARCH_ARM64_CPU_OPS_H, arch_cpu_relax, arch_wait, arch_irq_save, arch_irq_restore. Depends on progs/src: vedit (1). Used by headers: kernel (1).

- `headers/arch/cpu_ops.h` ranks 1 by PageRank, 2 importers, 1 symbols: Docstring: CPU primitives of the architecture being compiled.
- `headers/arch/arm64/cpu_ops.h` ranks 2 by PageRank, 1 importers, 13 symbols: Docstring: AArch64 CPU primitives behind architecture-neutral names.
- `headers/arch/riscv64/cpu_ops.h` ranks 3 by PageRank, 1 importers, 14 symbols: Docstring: RISC-V CPU primitives behind architecture-neutral names.
- Hotspot `kernel/cvm_host.c`: 70 symbols, 6 connections (score 0.08).
- Hotspot `headers/arch/cpu_ops.h`: 1 symbols, 8 connections (score 0.03).
- Taint: 1 paths reach this group via exec.
- Key entities: file:kernel/cvm_host.c, file:headers/arch/x86/cpu_ops.h, file:headers/arch/riscv64/cpu_ops.h, file:headers/arch/arm64/cpu_ops.h, file:headers/arch/cpu_ops.h, sym:kernel/cvm_host.c::bx_range_ok@30, sym:kernel/cvm_host.c::bx_str_ok@53, sym:kernel/cvm_host.c::cvm_main@642
- Rating 0.5/10 = 7 x PageRank share 0.07 + 3 x risk 0.00. Internal imports: 4.

## progs/src: bx3d (`c7`, community, rating 0.3)

8 files under progs/src (c 5, h 3), mostly utility. Core file progs/src/bxfont.h (PageRank 0.0037, imported by 2 files): public-domain font8x8 glyphs, ASCII 32..127 (flat, 8 bytes each). Key abstractions: attribute, BX3D_H, BX_W, BX_H, BX_CW, BX_CH. Used by progs/src: vedit (1).

- `progs/src/bxfont.h` ranks 1 by PageRank, 2 importers, 0 symbols: public-domain font8x8 glyphs, ASCII 32..127 (flat, 8 bytes each).
- `progs/src/bx3d.h` ranks 2 by PageRank, 5 importers, 92 symbols: BX3D pre-rendered tile-view engine for MiniOS CVM games.
- `progs/src/bobmap.h` ranks 3 by PageRank, 1 importers, 13 symbols: Generated by tools/bx3d_render_bob.py.
- Hotspot `progs/src/bx3d.h`: 92 symbols, 7 connections (score 0.11).
- Hotspot `progs/src/trench.c`: 58 symbols, 2 connections (score 0.06).
- Surprising bridge: start.S <-> bobmap.h (11 hops across communities).
- Key entities: file:progs/src/bx3d.h, file:progs/src/trench.c, file:progs/src/bob.c, file:progs/src/bxexplore.c, file:progs/src/bobmap.h, file:progs/src/ride.c, file:progs/src/bxfont.h, file:progs/src/bx3d_probe.c
- Rating 0.3/10 = 7 x PageRank share 0.05 + 3 x risk 0.00. Internal imports: 7.

## headers/arch/x86 (`c8`, community, rating 0.3)

7 files under headers/arch/x86 (h 7), mostly utility. Core file headers/arch/common/platform.h (PageRank 0.0025, imported by 2 files): Docstring: Platform services every device-tree port shares. Key abstractions: ARCH_COMMON_PLATFORM_H, ARCH_TEXT_CELLS, port_text_cells, ARCH_TEXT_BASE, port_heap_start, ARCH_HEAP_BASE. Depends on headers: kernel (1). Used by headers: kernel (2).

- `headers/arch/common/platform.h` ranks 1 by PageRank, 2 importers, 12 symbols: Docstring: Platform services every device-tree port shares.
- `headers/arch/x86/port_io.h` ranks 2 by PageRank, 2 importers, 9 symbols: Docstring: x86 port I/O accessors and the deadline-bounded port poll.
- `headers/arch/platform.h` ranks 3 by PageRank, 1 importers, 1 symbols: Docstring: Platform services of the architecture being compiled: text cursor, palette, installed memory, bulk copies and the heap window.
- Hotspot `headers/arch/x86/platform.h`: 21 symbols, 5 connections (score 0.04).
- Hotspot `headers/arch/platform.h`: 1 symbols, 7 connections (score 0.03).
- Taint: 6 paths reach this group via exec.
- Dataflow: 1 INFERRED issues (first: DEAD_STORE in arch_copy_bytes).
- Surprising bridge: start.S <-> platform.h (10 hops across communities).
- Key entities: file:headers/arch/x86/platform.h, file:headers/arch/common/platform.h, file:headers/arch/x86/port_io.h, file:headers/arch/arm64/platform.h, file:headers/arch/riscv64/platform.h, file:headers/arch/platform.h, file:headers/arch/port_io.h, sym:headers/arch/x86/platform.h::ARCH_HEAP_BASE@18
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 7.

## tools: test_gui_wm (`c9`, community, rating 0.3)

7 files under tools (py 7), mostly testing. Core file tools/test_gui_wm.py (PageRank 0.0043, imported by 6 files): GUI proof that graphics windows survive the WM. Key abstractions: Guest, note, snapshot, wait_prompt, send, qmp_cmd.

- `tools/test_gui_wm.py` ranks 1 by PageRank, 6 importers, 17 symbols: GUI proof that graphics windows survive the WM.
- `tools/test_gui_gfxview.py` ranks 2 by PageRank, 0 importers, 7 symbols: pixel + serial proof of the graphics view contract.
- `tools/test_gui_menu.py` ranks 3 by PageRank, 0 importers, 1 symbols: serial proof that the minicraft pause menu works.
- Hotspot `tools/test_gui_wm.py`: 17 symbols, 17 connections (score 0.08).
- Hotspot `tools/test_readme_shot.py`: 8 symbols, 10 connections (score 0.04).
- Key entities: file:tools/test_gui_wm.py, file:tools/test_readme_shot.py, file:tools/test_gui_pointer.py, sym:tools/test_gui_wm.py::main@214, file:tools/test_gui_gfxview.py, file:tools/test_gui_term.py, sym:tools/test_gui_gfxview.py::main@110, sym:tools/test_readme_shot.py::main@140
- Rating 0.3/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 6.

## tools: bx3d_render_bob (`c10`, community, rating 0.2)

6 files under tools (py 6), mostly presentation. Core file tools/bx3d_pack.py (PageRank 0.0037, imported by 5 files): reusable BX3D scene-pack codec for MiniOS. Key abstractions: BX3DPackConfig, cells_w, cells_h, fit_palette, cells_of, dither_cells.

- `tools/bx3d_pack.py` ranks 1 by PageRank, 5 importers, 21 symbols: reusable BX3D scene-pack codec for MiniOS.
- `tools/bx3d_tilegen.py` ranks 2 by PageRank, 1 importers, 19 symbols: tile-map level generator for MiniOS BX3D games.
- `tools/bx3d_render_bob.py` ranks 3 by PageRank, 0 importers, 34 symbols: render the Bob-omb Battlefield level pack.
- Hotspot `tools/bx3d_pack.py`: 21 symbols, 13 connections (score 0.07).
- Hotspot `tools/bx3d_render_bob.py`: 34 symbols, 9 connections (score 0.06).
- Key entities: file:tools/bx3d_render_bob.py, file:tools/bx3d_pack.py, file:tools/bx3d_tilegen.py, file:tools/test_bx3d.py, file:tools/bx3d_render_trench.py, file:tools/bx3d_render_ride.py, sym:tools/bx3d_render_bob.py::render_view@274, sym:tools/bx3d_pack.py::encode_views@206
- Rating 0.2/10 = 7 x PageRank share 0.03 + 3 x risk 0.00. Internal imports: 6.

## headers/arch/riscv64: machine (`c13`, community, rating 0.2)

3 files under headers/arch/riscv64 (h 2, S 1), mostly utility. Core file headers/arch/riscv64/regs.h (PageRank 0.0031, imported by 2 files): Docstring: RISC-V register values shared by assembly and C. Key abstractions: ARCH_RISCV64_REGS_H, RISCV_TEXT_OFFSET, RISCV_IMAGE_VERSION, RISCV_IMAGE_MAGIC, RISCV_IMAGE_MAGIC2, SSTATUS_SIE. Used by headers: kernel (1).

- `headers/arch/riscv64/regs.h` ranks 1 by PageRank, 2 importers, 29 symbols: Docstring: RISC-V register values shared by assembly and C.
- `headers/arch/riscv64/machine.h` ranks 2 by PageRank, 1 importers, 46 symbols: Docstring: RISC-V (RV64GC, Sv39) behind the names of headers/arch/machine.h.
- `arch/riscv64/start.S` ranks 3 by PageRank, 0 importers, 10 symbols: Docstring: RISC-V entry, trap vector and program entry.
- Hotspot `headers/arch/riscv64/machine.h`: 46 symbols, 3 connections (score 0.05).
- Hotspot `headers/arch/riscv64/regs.h`: 29 symbols, 2 connections (score 0.03).
- Surprising bridge: start.S <-> bobmap.h (11 hops across communities).
- Key entities: file:headers/arch/riscv64/machine.h, file:headers/arch/riscv64/regs.h, file:arch/riscv64/start.S, sym:headers/arch/riscv64/regs.h::ARCH_RISCV64_REGS_H@3, sym:headers/arch/riscv64/regs.h::CAUSE_BREAKPOINT@29, sym:headers/arch/riscv64/regs.h::CAUSE_ECALL_USER@28, sym:headers/arch/riscv64/regs.h::CAUSE_ILLEGAL@30, sym:headers/arch/riscv64/regs.h::CAUSE_PAGE_EXEC@31
- Rating 0.2/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 2.

## fs (`c6`, community, rating 0.2)

9 files under fs (c 6, h 3), mostly utility. Core file headers/fsimg.h (PageRank 0.0014, imported by 5 files): One image backend for read-only filesystem drivers. Key abstractions: fsimg_t, FSIMG_H, fsimg_open_file, fsimg_open_dev, fsimg_read, fsimg_split. Depends on headers: kernel (10), progs/src: vedit (6). Used by headers: kernel (2), progs/src: vedit (1).

- `headers/fsimg.h` ranks 1 by PageRank, 5 importers, 6 symbols: One image backend for read-only filesystem drivers.
- `headers/ext4.h` ranks 2 by PageRank, 4 importers, 16 symbols: Read-only ext4 loopback/device driver.
- `headers/fat32.h` ranks 3 by PageRank, 4 importers, 16 symbols: Read-only FAT32 loopback driver over ramdisk/MiniFS images.
- Hotspot `tests/test_ext4.c`: 31 symbols, 17 connections (score 0.09).
- Hotspot `tests/test_fat32.c`: 29 symbols, 17 connections (score 0.09).
- Key entities: file:fs/vfs.c, file:fs/ext4.c, sym:fs/vfs.c::open@690, file:tests/test_ext4.c, file:fs/fat32.c, file:tests/test_fat32.c, file:headers/ext4.h, file:headers/fat32.h
- Rating 0.2/10 = 7 x PageRank share 0.04 + 3 x risk 0.00. Internal imports: 15.

## tools: profile_guest (`c12`, community, rating 0.1)

4 files under tools (py 4), mostly testing. Core file tools/test_gui_freedom.py (PageRank 0.0025, imported by 3 files): GUI proof that freedom-gui takes real input. Key abstractions: Config, Guest, note, snapshot, wait_for, send.

- `tools/test_gui_freedom.py` ranks 1 by PageRank, 3 importers, 32 symbols: GUI proof that freedom-gui takes real input.
- `tools/profile_guest.py` ranks 2 by PageRank, 0 importers, 14 symbols: where the kernel spends its time, by sampling a guest.
- `tools/test_gui_freedom_page.py` ranks 3 by PageRank, 0 importers, 9 symbols: proof that freedom-gui renders pages in its sandbox.
- Hotspot `tools/test_gui_freedom.py`: 32 symbols, 16 connections (score 0.09).
- Hotspot `tools/profile_guest.py`: 14 symbols, 17 connections (score 0.07).
- Key entities: file:tools/test_gui_freedom.py, file:tools/profile_guest.py, file:tools/test_gui_freedom_page.py, sym:tools/test_gui_freedom.py::main@361, file:tools/test_idle.py, sym:tools/test_gui_freedom.py::foreground_phase@298, sym:tools/profile_guest.py::main@139, sym:tools/test_gui_freedom_page.py::main@125
- Rating 0.1/10 = 7 x PageRank share 0.02 + 3 x risk 0.00. Internal imports: 3.

## headers: batch (`c14`, community, rating 0.1)

3 files under headers (c 2, h 1), mostly utility. Core file headers/batch.h (PageRank 0.0016, imported by 3 files): Docstring: batch.h -- Batched synchronous syscall submission. Key abstractions: batch_op_t, BATCH_H, BATCH_MAX_OPS, BATCH_OP_NOP, BATCH_OP_YIELD, BATCH_OP_TIME. Depends on progs/src: vedit (1). Used by headers: kernel (1).

- `headers/batch.h` ranks 1 by PageRank, 3 importers, 12 symbols: Docstring: batch.h -- Batched synchronous syscall submission.
- `kernel/batch.c` ranks 2 by PageRank, 0 importers, 1 symbols: Docstring: kernel/batch.c -- Ordered batch executor.
- `tests/test_batch.c` ranks 3 by PageRank, 0 importers, 3 symbols: Docstring: Host test for kernel/batch.c (make test-batch).
- Hotspot `headers/batch.h`: 12 symbols, 4 connections (score 0.03).
- Hotspot `tests/test_batch.c`: 3 symbols, 4 connections (score 0.02).
- Key entities: file:headers/batch.h, file:tests/test_batch.c, file:kernel/batch.c, sym:headers/batch.h::BATCH_ERR_COUNT@49, sym:headers/batch.h::BATCH_ERR_OPCODE@51, sym:headers/batch.h::BATCH_ERR_PTR@50, sym:headers/batch.h::BATCH_H@2, sym:headers/batch.h::BATCH_MAX_OPS@41
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 2.

## headers: tick (`c15`, community, rating 0.1)

3 files under headers (c 2, h 1), mostly utility. Core file headers/tick.h (PageRank 0.0016, imported by 3 files): Docstring: Tick listener bus contract. Key abstractions: tick_config_t, TICK_H, TICK_MAX_AUDIO_LISTENERS, TICK_MAX_DESKTOP_LISTENERS, TICK_MAX_USB_LISTENERS, TICK_CONFIG_DEFAULT. Depends on progs/src: vedit (1). Used by headers: kernel (1).

- `headers/tick.h` ranks 1 by PageRank, 3 importers, 16 symbols: Docstring: Tick listener bus contract.
- `kernel/tick.c` ranks 2 by PageRank, 0 importers, 11 symbols: Docstring: Tick listener bus implementation.
- `tests/test_tick.c` ranks 3 by PageRank, 0 importers, 6 symbols: Docstring: Host test for kernel/tick.c (make test-tick).
- Hotspot `headers/tick.h`: 16 symbols, 3 connections (score 0.03).
- Hotspot `kernel/tick.c`: 11 symbols, 3 connections (score 0.02).
- Key entities: file:headers/tick.h, file:kernel/tick.c, file:tests/test_tick.c, sym:headers/tick.h::TICK_CONFIG_DEFAULT@37, sym:headers/tick.h::TICK_H@19, sym:headers/tick.h::TICK_MAX_AUDIO_LISTENERS@29, sym:headers/tick.h::TICK_MAX_DESKTOP_LISTENERS@31, sym:headers/tick.h::TICK_MAX_USB_LISTENERS@34
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 2.

## tools: doom_pwad (`c16`, community, rating 0.1)

2 files under tests (py 2), mostly testing. Core file tools/doom_pwad.py (PageRank 0.0013, imported by 3 files): grid map to vanilla Doom PWAD writer and checker. Key abstractions: DoomPwadConfig, PwadError, pad_tex, parse_grid, grid_extents, is_wall.

- `tools/doom_pwad.py` ranks 1 by PageRank, 3 importers, 25 symbols: grid map to vanilla Doom PWAD writer and checker.
- `tests/test_doom_pwad.py` ranks 2 by PageRank, 0 importers, 44 symbols: host contract suite for tools/doom_pwad.py.
- Hotspot `tests/test_doom_pwad.py`: 44 symbols, 10 connections (score 0.08).
- Hotspot `tools/doom_pwad.py`: 25 symbols, 6 connections (score 0.04).
- Key entities: file:tests/test_doom_pwad.py, file:tools/doom_pwad.py, sym:tools/doom_pwad.py::check_pwad@639, sym:tools/doom_pwad.py::parse_grid@172, sym:tools/doom_pwad.py::build_pwad@597, sym:tools/doom_pwad.py::read_pwad@616, sym:tools/doom_pwad.py::PwadError@161, sym:tools/doom_pwad.py::build_lumps@516
- Rating 0.1/10 = 7 x PageRank share 0.01 + 3 x risk 0.00. Internal imports: 3.
