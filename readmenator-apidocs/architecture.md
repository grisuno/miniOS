# miniOS Architecture and Execution Flows

[Back to index](index.md)

## Architecture Overview

23 components stacked in 5 dependency tiers (weighted Eades-Lin-Smyth ordering: arrows point from dependent to dependency, top to bottom). Labels are import counts, thick arrows the top quartile; 4 transitively implied edges are omitted. Dashed red arrows are upward dependencies: the smallest set of imports that closes every cycle and breaks the layering. Cyan components hold entry points. Interactive version: `readmenator-apidocs/index.html#/flows`.

Upward dependencies to fix first: `progs/src: vedit` -> `progs/doomgeneric: d_englsh` (35 imports); `progs/doomgeneric: info` -> `progs/doomgeneric: d_englsh` (21 imports); `progs/src: vedit` -> `headers: kernel` (9 imports); `headers: kernel` -> `headers: vga_fb` (4 imports); `progs/src: vedit` -> `progs/doomgeneric: info` (3 imports); `headers: kernel` -> `fs` (2 imports); `headers: kernel` -> `tools: select` (1 imports); `progs/src: vedit` -> `headers: vga_fb` (1 imports); `progs/src: vedit` -> `tools: select` (1 imports); `progs/src: vedit` -> `fs` (1 imports); `headers/arch/x86` -> `headers: kernel` (1 imports)

```mermaid
flowchart TB
    classDef cycle fill:#1f1530,stroke:#f472b6,color:#fce7f3,stroke-width:2px;
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    subgraph lane_0["Tier 1 - entry / orchestration"]
        direction LR
        n_c2["progs/doomgeneric: d_englsh<br/>136 files, 2695 symbols<br/>Core / utility"]:::cycle
        n_c3["headers: vga_fb<br/>29 files, 725 symbols<br/>Core / utility"]:::cycle
        n_c6["fs<br/>7 files, 158 symbols<br/>Core / utility"]:::cycle
        n_c5["tools: select<br/>13 files, 153 symbols<br/>Core / utility"]:::cycle
        n_d_tools["tools<br/>48 files, 360 symbols<br/>Core / utility"]:::default
        n_d_progs["progs<br/>70 files, 1028 symbols<br/>Core / utility"]:::default
        n_d_mcp["mcp<br/>2 files, 1 symbols<br/>Core / utility"]:::default
        n_d_kernel["kernel<br/>7 files, 61 symbols<br/>Core / utility"]:::default
        n_d_fs["fs<br/>2 files, 35 symbols<br/>Core / utility"]:::default
        n_d_arch["arch<br/>3 files, 12 symbols<br/>Core / utility"]:::default
        n_d__root_["(root)<br/>1 files, 2 symbols<br/>Core / utility"]:::default
        n_c16["tools: doom_pwad<br/>1 files, 25 symbols<br/>Core / utility"]:::default
        n_c12["tools: profile_guest<br/>1 files, 14 symbols<br/>Core / utility"]:::default
        n_c10["tools: bx3d_render_bob<br/>5 files, 105 symbols<br/>Presentation / entry"]:::default
    end
    subgraph lane_1["Tier 2"]
        direction LR
        n_c0["headers: kernel<br/>171 files, 6389 symbols<br/>Core / utility"]:::entry
        n_c4["progs/doomgeneric: info<br/>27 files, 288 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_2["Tier 3"]
        direction LR
        n_c11["headers/arch/riscv64: cvm_host<br/>5 files, 114 symbols<br/>Core / utility"]:::cycle
        n_c8["headers/arch/x86<br/>7 files, 50 symbols<br/>Core / utility"]:::cycle
        n_c15["headers: tick<br/>2 files, 27 symbols<br/>Core / utility"]:::default
        n_c14["headers: batch<br/>2 files, 13 symbols<br/>Core / utility"]:::default
        n_c13["headers/arch/riscv64: machine<br/>3 files, 85 symbols<br/>Core / utility"]:::entry
    end
    subgraph lane_3["Tier 4"]
        direction LR
        n_c1["progs/src: vedit<br/>120 files, 3774 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_4["Tier 5 - foundation"]
        direction LR
        n_c7["progs/src: bx3d<br/>8 files, 230 symbols<br/>Core / utility"]:::default
    end
    n_c0 -->|"1"| n_c11
    n_c0 -->|"1"| n_c13
    n_c0 -->|"1"| n_c14
    n_c0 -->|"1"| n_c15
    n_c0 -->|"2"| n_c8
    n_c1 -->|"1"| n_c7
    n_c11 -->|"1"| n_c1
    n_c2 ==>|"22"| n_c4
    n_c3 ==>|"16"| n_c0
    n_c4 ==>|"6"| n_c1
    n_c5 -->|"5"| n_c0
    n_c6 ==>|"8"| n_c0
    n_c3 <-.-|"4 upward"| n_c0
    n_c5 <-.-|"1 upward"| n_c0
    n_c6 <-.-|"2 upward"| n_c0
    n_c0 <-.-|"9 upward"| n_c1
    n_c2 <-.-|"35 upward"| n_c1
    n_c3 <-.-|"1 upward"| n_c1
    n_c4 <-.-|"3 upward"| n_c1
    n_c5 <-.-|"1 upward"| n_c1
    n_c6 <-.-|"1 upward"| n_c1
    n_c2 <-.-|"21 upward"| n_c4
    n_c0 <-.-|"1 upward"| n_c8
    linkStyle 12,13,14,15,16,17,18,19,20,21,22 stroke:#f87171,stroke-width:2px;
    n_c2 ~~~ n_c0
    n_c0 ~~~ n_c11
    n_c11 ~~~ n_c1
    n_c1 ~~~ n_c7
```

---

## Execution Flows

Entry points are scored from `__main__` guards, `main` functions, entry-style names and files, and call-graph sources. Each flow walks resolved calls in call-site order (depth <= 4, <= 40 steps); numbers give the call order, dashed arrows revisit an already expanded callee, red arrows are recursion. Interactive version with zoom and per-node docs: `readmenator-apidocs/index.html#/flows`.

### `bootloader.main`

`bootloader.c:21`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    n_bootloader_c__main["bootloader.main<br/>bootloader.c:21"]:::entry
    n_bootloader_c__main -.->|"recursion"| n_bootloader_c__main
    linkStyle 0 stroke:#f87171,stroke-width:2px;
```

### `bx3dedit.main`

`progs/bx3dedit/bx3dedit.c:1087`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_progs_bx3dedit_bx3dedit_c__main["bx3dedit.main<br/>bx3dedit.c:1087"]:::entry
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest["bx3dedit.bmap_selftest<br/>bx3dedit.c:1013"]:::default
    n_progs_nuklear_nuklear_minios_h__nk_minios_font["nuklear_minios.nk_minios_font<br/>Resolve one code point to its 8-row glyph: AS...<br/>nuklear_minios.h:72"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode["nuklear_minios.nk_sys_vga_mode<br/>nuklear_minios.h:50"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw["nuklear_minios.nk_sys_kbd_raw<br/>nuklear_minios.h:49"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_build_palette["nuklear_minios.nk_build_palette<br/>Hybrid palette: indices 0-14 are the desktop...<br/>nuklear_minios.h:62"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_palette["nuklear_minios.nk_sys_palette<br/>nuklear_minios.h:48"]:::external
    n_progs_bx3dedit_bx3dedit_c__bmap_new["bx3dedit.bmap_new<br/>bx3dedit.c:414"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_load_preset["bx3dedit.bmap_load_preset<br/>bx3dedit.c:393"]:::default
    n_arch_common_libc_string_h__strlen["string.strlen<br/>string.h:9"]:::external
    n_progs_bx3dedit_bx3dedit_c__bmap_recenter["bx3dedit.bmap_recenter<br/>bx3dedit.c:382"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_validate_status["bx3dedit.bmap_validate_status<br/>bx3dedit.c:501"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_validate["bx3dedit.bmap_validate<br/>bx3dedit.c:331"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_build["bx3dedit.bmap_build<br/>bx3dedit.c:840"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_save_slot["bx3dedit.bmap_save_slot<br/>bx3dedit.c:505"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_save_txt["bx3dedit.bmap_save_txt<br/>bx3dedit.c:441"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_load_slot["bx3dedit.bmap_load_slot<br/>bx3dedit.c:524"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_load_txt["bx3dedit.bmap_load_txt<br/>bx3dedit.c:461"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_random["bx3dedit.bmap_random<br/>bx3dedit.c:542"]:::default
    n_progs_bx3dedit_bx3dedit_c__bmap_next["bx3dedit.bmap_next<br/>bx3dedit.c:537"]:::default
    n_progs_nuklear_nuklear_minios_h__nk_sys_time_ms["nuklear_minios.nk_sys_time_ms<br/>Alignment of the memory handed to nk_init_fixed.<br/>nuklear_minios.h:46"]:::external
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map["bx3dedit.bmap_run_map<br/>Save the grid and spawn the live raycaster pl...<br/>bx3dedit.c:815"]:::default
    n_progs_minios_call_h__minios_call4["minios_call.minios_call4<br/>minios_call.h:50"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_gfx_set_title["nuklear_minios.nk_sys_gfx_set_title<br/>Call SYS_MOUSE with a pointer that is NOT in...<br/>nuklear_minios.h:58"]:::external
    n_progs_bx3dedit_bx3dedit_c__main -.->|"recursion"| n_progs_bx3dedit_bx3dedit_c__main
    n_progs_bx3dedit_bx3dedit_c__main -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_selftest
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"1"| n_progs_nuklear_nuklear_minios_h__nk_minios_font
    n_progs_nuklear_nuklear_minios_h__nk_minios_font -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_minios_font
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"2"| n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode
    n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"3"| n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw
    n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"4"| n_progs_nuklear_nuklear_minios_h__nk_build_palette
    n_progs_nuklear_nuklear_minios_h__nk_build_palette -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_build_palette
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"5"| n_progs_nuklear_nuklear_minios_h__nk_sys_palette
    n_progs_nuklear_nuklear_minios_h__nk_sys_palette -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_palette
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"6"| n_progs_bx3dedit_bx3dedit_c__bmap_new
    n_progs_bx3dedit_bx3dedit_c__bmap_new -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_load_preset
    n_progs_bx3dedit_bx3dedit_c__bmap_load_preset -->|"1"| n_arch_common_libc_string_h__strlen
    n_progs_bx3dedit_bx3dedit_c__bmap_load_preset -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_recenter
    n_progs_bx3dedit_bx3dedit_c__bmap_new -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_validate_status
    n_progs_bx3dedit_bx3dedit_c__bmap_validate_status -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_validate
    n_progs_bx3dedit_bx3dedit_c__bmap_selftest -->|"7"| n_progs_bx3dedit_bx3dedit_c__bmap_build
    n_progs_bx3dedit_bx3dedit_c__bmap_build -.-> n_progs_bx3dedit_bx3dedit_c__bmap_new
    n_progs_bx3dedit_bx3dedit_c__bmap_build -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_save_slot
    n_progs_bx3dedit_bx3dedit_c__bmap_save_slot -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_save_txt
    n_progs_bx3dedit_bx3dedit_c__bmap_save_slot -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_validate
    n_progs_bx3dedit_bx3dedit_c__bmap_build -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_load_slot
    n_progs_bx3dedit_bx3dedit_c__bmap_load_slot -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_load_txt
    n_progs_bx3dedit_bx3dedit_c__bmap_load_slot -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_validate
    n_progs_bx3dedit_bx3dedit_c__bmap_build -->|"3"| n_progs_bx3dedit_bx3dedit_c__bmap_random
    n_progs_bx3dedit_bx3dedit_c__bmap_random -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_next
    n_progs_bx3dedit_bx3dedit_c__bmap_random -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_validate
    n_progs_bx3dedit_bx3dedit_c__bmap_random -->|"3"| n_progs_bx3dedit_bx3dedit_c__bmap_recenter
    n_progs_bx3dedit_bx3dedit_c__bmap_random -.-> n_progs_bx3dedit_bx3dedit_c__bmap_new
    n_progs_bx3dedit_bx3dedit_c__bmap_build -->|"4"| n_progs_nuklear_nuklear_minios_h__nk_sys_time_ms
    n_progs_nuklear_nuklear_minios_h__nk_sys_time_ms -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_time_ms
    n_progs_bx3dedit_bx3dedit_c__bmap_build -->|"5"| n_progs_bx3dedit_bx3dedit_c__bmap_run_map
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map -->|"1"| n_progs_bx3dedit_bx3dedit_c__bmap_validate
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map -->|"2"| n_progs_bx3dedit_bx3dedit_c__bmap_save_txt
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map -.-> n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map -->|"3"| n_progs_minios_call_h__minios_call4
    n_progs_bx3dedit_bx3dedit_c__bmap_run_map -->|"4"| n_progs_nuklear_nuklear_minios_h__nk_sys_gfx_set_title
    linkStyle 0,3,5,7,9,11,32 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_progs_bx3dedit_bx3dedit_c as bx3dedit.c
    participant p_progs_nuklear_nuklear_minios_h as nuklear_minios.h
    participant p_arch_common_libc_string_h as string.h
    participant p_progs_minios_call_h as minios_call.h
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_minios_font()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_vga_mode()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_kbd_raw()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_build_palette()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_palette()
    p_progs_bx3dedit_bx3dedit_c->>p_arch_common_libc_string_h: strlen()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_time_ms()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_minios_call_h: minios_call4()
    p_progs_bx3dedit_bx3dedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_gfx_set_title()
```

### `bxplay.main`

`progs/bxplay/bxplay.c:577`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_progs_bxplay_bxplay_c__main["bxplay.main<br/>bxplay.c:577"]:::entry
    n_progs_bxplay_bxplay_c__bp_load["bxplay.bp_load<br/>bxplay.c:116"]:::default
    n_arch_common_libc_string_h__memset["string.memset<br/>string.h:7"]:::external
    n_arch_common_libc_string_h__strlen["string.strlen<br/>string.h:9"]:::external
    n_progs_bxplay_bxplay_c__bp_wall["bxplay.bp_wall<br/>bxplay.c:111"]:::default
    n_progs_bxplay_bxplay_c__bp_blocked["bxplay.bp_blocked<br/>bxplay.c:112"]:::default
    n_progs_bxplay_bxplay_c__bp_check_only["bxplay.bp_check_only<br/>bxplay.c:568"]:::default
    n_progs_bxplay_bxplay_c__bp_reset["bxplay.bp_reset<br/>bxplay.c:207"]:::default
    n_progs_bxplay_bxplay_c__bp_tone_stop["bxplay.bp_tone_stop<br/>bxplay.c:202"]:::default
    n_progs_bxplay_bxplay_c__bp_pcspk_tone["bxplay.bp_pcspk_tone<br/>bxplay.c:95"]:::default
    n_progs_minios_call_h__minios_call1["minios_call.minios_call1<br/>minios_call.h:47"]:::external
    n_progs_bxplay_bxplay_c__bp_cell_solid["bxplay.bp_cell_solid<br/>bxplay.c:188"]:::default
    n_progs_bxplay_bxplay_c__bp_fill["bxplay.bp_fill<br/>bxplay.c:278"]:::default
    n_progs_bxplay_bxplay_c__bp_draw_scene["bxplay.bp_draw_scene<br/>bxplay.c:295"]:::default
    n_progs_bxplay_bxplay_c__bp_hud["bxplay.bp_hud<br/>bxplay.c:469"]:::default
    n_progs_bxplay_bxplay_c__bp_text["bxplay.bp_text<br/>bxplay.c:258"]:::default
    n_progs_bxplay_bxplay_c__bp_step_frame["bxplay.bp_step_frame<br/>bxplay.c:518"]:::default
    n_progs_bxplay_bxplay_c__bp_input["bxplay.bp_input<br/>bxplay.c:488"]:::default
    n_progs_bxplay_bxplay_c__bp_kbd["bxplay.bp_kbd<br/>bxplay.c:85"]:::default
    n_progs_bxplay_bxplay_c__bp_hit["bxplay.bp_hit<br/>bxplay.c:512"]:::default
    n_progs_bxplay_bxplay_c__bp_down["bxplay.bp_down<br/>bxplay.c:511"]:::default
    n_progs_bxplay_bxplay_c__bp_free_pos["bxplay.bp_free_pos<br/>bxplay.c:193"]:::default
    n_progs_bxplay_bxplay_c__bp_tone["bxplay.bp_tone<br/>bxplay.c:229"]:::default
    n_progs_bxplay_bxplay_c__bp_tone_poll["bxplay.bp_tone_poll<br/>bxplay.c:239"]:::default
    n_progs_bxplay_bxplay_c__bp_present["bxplay.bp_present<br/>bxplay.c:91"]:::default
    n_progs_minios_call_h__minios_call2["minios_call.minios_call2<br/>minios_call.h:48"]:::external
    n_progs_bxplay_bxplay_c__main -.->|"recursion"| n_progs_bxplay_bxplay_c__main
    n_progs_bxplay_bxplay_c__main -->|"1"| n_progs_bxplay_bxplay_c__bp_load
    n_progs_bxplay_bxplay_c__bp_load -->|"1"| n_arch_common_libc_string_h__memset
    n_arch_common_libc_string_h__memset -.->|"recursion"| n_arch_common_libc_string_h__memset
    n_progs_bxplay_bxplay_c__bp_load -->|"2"| n_arch_common_libc_string_h__strlen
    n_arch_common_libc_string_h__strlen -.->|"recursion"| n_arch_common_libc_string_h__strlen
    n_progs_bxplay_bxplay_c__bp_load -->|"3"| n_progs_bxplay_bxplay_c__bp_wall
    n_progs_bxplay_bxplay_c__bp_load -->|"4"| n_progs_bxplay_bxplay_c__bp_blocked
    n_progs_bxplay_bxplay_c__bp_blocked -.-> n_progs_bxplay_bxplay_c__bp_wall
    n_progs_bxplay_bxplay_c__main -->|"2"| n_progs_bxplay_bxplay_c__bp_check_only
    n_progs_bxplay_bxplay_c__bp_check_only -.-> n_progs_bxplay_bxplay_c__bp_load
    n_progs_bxplay_bxplay_c__main -->|"3"| n_progs_bxplay_bxplay_c__bp_reset
    n_progs_bxplay_bxplay_c__bp_reset -->|"1"| n_progs_bxplay_bxplay_c__bp_tone_stop
    n_progs_bxplay_bxplay_c__bp_tone_stop -->|"1"| n_progs_bxplay_bxplay_c__bp_pcspk_tone
    n_progs_bxplay_bxplay_c__bp_pcspk_tone -->|"1"| n_progs_minios_call_h__minios_call1
    n_progs_bxplay_bxplay_c__bp_reset -->|"2"| n_progs_bxplay_bxplay_c__bp_cell_solid
    n_progs_bxplay_bxplay_c__bp_cell_solid -.-> n_progs_bxplay_bxplay_c__bp_blocked
    n_progs_bxplay_bxplay_c__main -->|"4"| n_progs_bxplay_bxplay_c__bp_fill
    n_progs_bxplay_bxplay_c__main -->|"5"| n_progs_bxplay_bxplay_c__bp_draw_scene
    n_progs_bxplay_bxplay_c__bp_draw_scene -.-> n_progs_bxplay_bxplay_c__bp_wall
    n_progs_bxplay_bxplay_c__main -->|"6"| n_progs_bxplay_bxplay_c__bp_hud
    n_progs_bxplay_bxplay_c__bp_hud -.-> n_progs_bxplay_bxplay_c__bp_fill
    n_progs_bxplay_bxplay_c__bp_hud -->|"1"| n_progs_bxplay_bxplay_c__bp_text
    n_progs_bxplay_bxplay_c__main -->|"7"| n_progs_bxplay_bxplay_c__bp_step_frame
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"1"| n_progs_bxplay_bxplay_c__bp_input
    n_progs_bxplay_bxplay_c__bp_input -->|"1"| n_progs_bxplay_bxplay_c__bp_kbd
    n_progs_bxplay_bxplay_c__bp_kbd -->|"1"| n_progs_minios_call_h__minios_call1
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"2"| n_progs_bxplay_bxplay_c__bp_hit
    n_progs_bxplay_bxplay_c__bp_step_frame -.-> n_progs_bxplay_bxplay_c__bp_reset
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"3"| n_progs_bxplay_bxplay_c__bp_down
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"4"| n_progs_bxplay_bxplay_c__bp_free_pos
    n_progs_bxplay_bxplay_c__bp_free_pos -.-> n_progs_bxplay_bxplay_c__bp_cell_solid
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"5"| n_progs_bxplay_bxplay_c__bp_tone
    n_progs_bxplay_bxplay_c__bp_tone -.-> n_progs_bxplay_bxplay_c__bp_pcspk_tone
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"6"| n_progs_bxplay_bxplay_c__bp_tone_poll
    n_progs_bxplay_bxplay_c__bp_tone_poll -.-> n_progs_bxplay_bxplay_c__bp_pcspk_tone
    n_progs_bxplay_bxplay_c__bp_step_frame -.-> n_progs_bxplay_bxplay_c__bp_draw_scene
    n_progs_bxplay_bxplay_c__bp_step_frame -.-> n_progs_bxplay_bxplay_c__bp_hud
    n_progs_bxplay_bxplay_c__bp_step_frame -->|"7"| n_progs_bxplay_bxplay_c__bp_present
    n_progs_bxplay_bxplay_c__bp_present -->|"1"| n_progs_minios_call_h__minios_call2
    linkStyle 0,3,5 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_progs_bxplay_bxplay_c as bxplay.c
    participant p_arch_common_libc_string_h as string.h
    participant p_progs_minios_call_h as minios_call.h
    p_progs_bxplay_bxplay_c->>p_arch_common_libc_string_h: memset()
    p_progs_bxplay_bxplay_c->>p_arch_common_libc_string_h: strlen()
    p_progs_bxplay_bxplay_c->>p_progs_minios_call_h: minios_call1()
    p_progs_bxplay_bxplay_c->>p_progs_minios_call_h: minios_call1()
    p_progs_bxplay_bxplay_c->>p_progs_minios_call_h: minios_call2()
```

---
