# miniOS Architecture and Execution Flows

[Back to index](index.md)

## Architecture Overview

19 components stacked in 5 dependency tiers (weighted Eades-Lin-Smyth ordering: arrows point from dependent to dependency, top to bottom). Labels are import counts, thick arrows the top quartile; 5 transitively implied edges are omitted. Dashed red arrows are upward dependencies: the smallest set of imports that closes every cycle and breaks the layering. Cyan components hold entry points. Interactive version: `readmenator-apidocs/index.html#/flows`.

Upward dependencies to fix first: `progs/doomgeneric: info` -> `progs/doomgeneric: d_englsh` (27 imports); `progs/src` -> `progs/doomgeneric: d_englsh` (23 imports); `progs/src` -> `headers: syscalls` (7 imports); `headers: syscalls` -> `headers: vga_fb` (5 imports); `headers: kernel` -> `headers: syscalls` (4 imports); `tools: minios` -> `headers: syscalls` (3 imports); `progs/src` -> `headers: vga_fb` (1 imports); `progs/src` -> `progs/doomgeneric: info` (1 imports); `progs/src` -> `headers: kernel` (1 imports); `tools: minios` -> `progs/src` (1 imports)

```mermaid
flowchart TB
    classDef cycle fill:#1f1530,stroke:#f472b6,color:#fce7f3,stroke-width:2px;
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    subgraph lane_0["Tier 1 - entry / orchestration"]
        direction LR
        n_c8["progs/doomgeneric: i_cdmus<br/>3 files, 37 symbols<br/>Core / utility"]:::default
        n_c3["headers: vga_fb<br/>31 files, 741 symbols<br/>Core / utility"]:::cycle
        n_d_tools["tools<br/>48 files, 360 symbols<br/>Core / utility"]:::default
        n_d_progs["progs<br/>70 files, 1028 symbols<br/>Core / utility"]:::default
        n_d_mcp["mcp<br/>2 files, 1 symbols<br/>Core / utility"]:::default
        n_d_kernel["kernel<br/>8 files, 106 symbols<br/>Core / utility"]:::default
        n_d_fs["fs<br/>2 files, 35 symbols<br/>Core / utility"]:::default
        n_d_arch["arch<br/>3 files, 12 symbols<br/>Core / utility"]:::default
        n_d__root_["(root)<br/>1 files, 2 symbols<br/>Core / utility"]:::default
        n_c12["tools: doom_pwad<br/>1 files, 25 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_1["Tier 2"]
        direction LR
        n_c2["progs/doomgeneric: d_englsh<br/>133 files, 2696 symbols<br/>Core / utility"]:::cycle
        n_c0["headers: syscalls<br/>156 files, 5449 symbols<br/>Core / utility"]:::entry
    end
    subgraph lane_2["Tier 3"]
        direction LR
        n_c4["progs/doomgeneric: info<br/>30 files, 304 symbols<br/>Core / utility"]:::cycle
        n_c6["headers: kernel<br/>10 files, 563 symbols<br/>Core / utility"]:::cycle
        n_c9["headers/arch/arm64<br/>3 files, 29 symbols<br/>Core / utility"]:::default
        n_c11["headers: tick<br/>2 files, 27 symbols<br/>Core / utility"]:::default
        n_c10["headers: batch<br/>2 files, 13 symbols<br/>Core / utility"]:::default
    end
    subgraph lane_3["Tier 4"]
        direction LR
        n_c1["progs/src<br/>112 files, 3514 symbols<br/>Core / utility"]:::cycle
    end
    subgraph lane_4["Tier 5 - foundation"]
        direction LR
        n_c5["tools: minios<br/>13 files, 115 symbols<br/>Core / utility"]:::cycle
    end
    n_c0 -->|"1"| n_c10
    n_c0 -->|"1"| n_c11
    n_c0 ==>|"5"| n_c6
    n_c0 -->|"1"| n_c9
    n_c1 -->|"1"| n_c5
    n_c2 ==>|"23"| n_c4
    n_c3 ==>|"16"| n_c0
    n_c4 ==>|"12"| n_c1
    n_c6 -->|"2"| n_c1
    n_c8 -->|"3"| n_c2
    n_c3 <-.-|"5 upward"| n_c0
    n_c0 <-.-|"7 upward"| n_c1
    n_c2 <-.-|"23 upward"| n_c1
    n_c3 <-.-|"1 upward"| n_c1
    n_c4 <-.-|"1 upward"| n_c1
    n_c6 <-.-|"1 upward"| n_c1
    n_c2 <-.-|"27 upward"| n_c4
    n_c0 <-.-|"3 upward"| n_c5
    n_c1 <-.-|"1 upward"| n_c5
    n_c0 <-.-|"4 upward"| n_c6
    linkStyle 10,11,12,13,14,15,16,17,18,19 stroke:#f87171,stroke-width:2px;
    n_c8 ~~~ n_c2
    n_c2 ~~~ n_c4
    n_c4 ~~~ n_c1
    n_c1 ~~~ n_c5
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

### `a64proc.main`

`progs/arm64/a64proc.c:316`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_progs_arm64_a64proc_c__main["a64proc.main<br/>a64proc.c:316"]:::entry
    n_progs_arm64_a64proc_c__check["a64proc.check<br/>a64proc.c:42"]:::default
    n_progs_topogpt3_topogpt3_c__fflush["topogpt3.fflush<br/>topogpt3.c:42"]:::external
    n_progs_arm64_a64proc_c__forks["a64proc.forks<br/>a64proc.c:53"]:::default
    n_progs_arm64_a64proc_c__wait_for["a64proc.wait_for<br/>a64proc.c:48"]:::default
    n_arch_arm64_libc_stdlib_h__abort["stdlib.abort<br/>stdlib.h:9"]:::external
    n_progs_arm64_a64proc_c__big_pipe["a64proc.big_pipe<br/>a64proc.c:97"]:::default
    n_arch_arm64_libc_string_h__memset["string.memset<br/>string.h:7"]:::external
    n_progs_arm64_a64proc_c__execs["a64proc.execs<br/>a64proc.c:123"]:::default
    n_kernel_syscalls_c__readlink["syscalls.readlink<br/>syscalls.c:3312"]:::external
    n_kernel_syscalls_c__readlink_path["syscalls.readlink_path<br/>readlink of /proc/self/exe answers the caller...<br/>syscalls.c:2430"]:::external
    n_headers_sanitize_h__SANITIZE_STR["sanitize.SANITIZE_STR<br/>sanitize.h:43"]:::external
    n_headers_sanitize_h__SANITIZE_RANGE["sanitize.SANITIZE_RANGE<br/>sanitize.h:37"]:::external
    n_headers_proc_sec_h__proc_sec_exe["proc_sec.proc_sec_exe<br/>Exit code of a process or thread a filter kil...<br/>proc_sec.h:28"]:::external
    n_headers_proc_sec_h__proc_sec_seccomp["proc_sec.proc_sec_seccomp<br/>proc_sec.h:37"]:::external
    n_kernel_syscalls_c__sys_linux_prlimit64["syscalls.sys_linux_prlimit64<br/>prlimit64(pid, resource, new, old): pid 0 or...<br/>syscalls.c:2178"]:::external
    n_headers_sched_h__proc_get["sched.proc_get<br/>sched.h:429"]:::external
    n_kernel_syscalls_c__sys_linux_sched_getaffinity["syscalls.sys_linux_sched_getaffinity<br/>sched_getaffinity(pid, size, mask): every tas...<br/>syscalls.c:2211"]:::external
    n_headers_minifs_h__minifs_is_mounted["minifs.minifs_is_mounted<br/>minifs.h:123"]:::external
    n_headers_minifs_h__minifs_resolve_path["minifs.minifs_resolve_path<br/>minifs.h:145"]:::external
    n_headers_minifs_h__minifs_stat["minifs.minifs_stat<br/>minifs.h:137"]:::external
    n_kernel_syscalls_c__rmdir_kpath["syscalls.rmdir_kpath<br/>rmdir (84): remove one empty MiniFS directory...<br/>syscalls.c:2744"]:::external
    n_headers_spinlock_h__spin_lock_irqsave["spinlock.spin_lock_irqsave<br/>spinlock.h:70"]:::external
    n_progs_arm64_a64proc_c__main -.->|"recursion"| n_progs_arm64_a64proc_c__main
    n_progs_arm64_a64proc_c__main -->|"1"| n_progs_arm64_a64proc_c__check
    n_progs_arm64_a64proc_c__check -->|"1"| n_progs_topogpt3_topogpt3_c__fflush
    n_progs_topogpt3_topogpt3_c__fflush -.->|"recursion"| n_progs_topogpt3_topogpt3_c__fflush
    n_progs_arm64_a64proc_c__main -->|"2"| n_progs_arm64_a64proc_c__forks
    n_progs_arm64_a64proc_c__forks -->|"1"| n_progs_arm64_a64proc_c__wait_for
    n_progs_arm64_a64proc_c__forks -.-> n_progs_arm64_a64proc_c__check
    n_progs_arm64_a64proc_c__forks -->|"2"| n_arch_arm64_libc_stdlib_h__abort
    n_arch_arm64_libc_stdlib_h__abort -.->|"recursion"| n_arch_arm64_libc_stdlib_h__abort
    n_progs_arm64_a64proc_c__main -->|"3"| n_progs_arm64_a64proc_c__big_pipe
    n_progs_arm64_a64proc_c__big_pipe -.-> n_progs_arm64_a64proc_c__check
    n_progs_arm64_a64proc_c__big_pipe -->|"1"| n_arch_arm64_libc_string_h__memset
    n_arch_arm64_libc_string_h__memset -.->|"recursion"| n_arch_arm64_libc_string_h__memset
    n_progs_arm64_a64proc_c__big_pipe -.-> n_progs_arm64_a64proc_c__wait_for
    n_progs_arm64_a64proc_c__main -->|"4"| n_progs_arm64_a64proc_c__execs
    n_progs_arm64_a64proc_c__execs -->|"1"| n_kernel_syscalls_c__readlink
    n_kernel_syscalls_c__readlink -->|"1"| n_kernel_syscalls_c__readlink_path
    n_kernel_syscalls_c__readlink_path -->|"1"| n_headers_sanitize_h__SANITIZE_STR
    n_kernel_syscalls_c__readlink_path -->|"2"| n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_c__readlink_path -->|"3"| n_headers_proc_sec_h__proc_sec_exe
    n_kernel_syscalls_c__readlink -->|"2"| n_headers_proc_sec_h__proc_sec_seccomp
    n_headers_proc_sec_h__proc_sec_seccomp -.->|"recursion"| n_headers_proc_sec_h__proc_sec_seccomp
    n_kernel_syscalls_c__readlink -->|"3"| n_kernel_syscalls_c__sys_linux_prlimit64
    n_kernel_syscalls_c__sys_linux_prlimit64 -->|"1"| n_headers_sched_h__proc_get
    n_kernel_syscalls_c__sys_linux_prlimit64 -->|"2"| n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_c__readlink -->|"4"| n_kernel_syscalls_c__sys_linux_sched_getaffinity
    n_kernel_syscalls_c__sys_linux_sched_getaffinity -->|"1"| n_headers_sched_h__proc_get
    n_kernel_syscalls_c__sys_linux_sched_getaffinity -->|"2"| n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_c__readlink -->|"5"| n_headers_sanitize_h__SANITIZE_RANGE
    n_kernel_syscalls_c__readlink -->|"6"| n_headers_sanitize_h__SANITIZE_STR
    n_kernel_syscalls_c__readlink -->|"7"| n_headers_minifs_h__minifs_is_mounted
    n_headers_minifs_h__minifs_is_mounted -.->|"recursion"| n_headers_minifs_h__minifs_is_mounted
    n_kernel_syscalls_c__readlink -->|"8"| n_headers_minifs_h__minifs_resolve_path
    n_headers_minifs_h__minifs_resolve_path -.->|"recursion"| n_headers_minifs_h__minifs_resolve_path
    n_kernel_syscalls_c__readlink -->|"9"| n_headers_minifs_h__minifs_stat
    n_headers_minifs_h__minifs_stat -.->|"recursion"| n_headers_minifs_h__minifs_stat
    n_kernel_syscalls_c__readlink -->|"10"| n_kernel_syscalls_c__rmdir_kpath
    n_kernel_syscalls_c__rmdir_kpath -.-> n_headers_minifs_h__minifs_is_mounted
    n_kernel_syscalls_c__rmdir_kpath -.-> n_headers_minifs_h__minifs_resolve_path
    n_kernel_syscalls_c__rmdir_kpath -->|"1"| n_headers_spinlock_h__spin_lock_irqsave
    linkStyle 0,3,8,12,21,31,33,35 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_progs_arm64_a64proc_c as a64proc.c
    participant p_progs_topogpt3_topogpt3_c as topogpt3.c
    participant p_arch_arm64_libc_stdlib_h as stdlib.h
    participant p_arch_arm64_libc_string_h as string.h
    participant p_kernel_syscalls_c as syscalls.c
    participant p_headers_sanitize_h as sanitize.h
    participant p_headers_proc_sec_h as proc_sec.h
    participant p_headers_sched_h as sched.h
    participant p_headers_minifs_h as minifs.h
    participant p_headers_spinlock_h as spinlock.h
    p_progs_arm64_a64proc_c->>p_progs_topogpt3_topogpt3_c: fflush()
    p_progs_arm64_a64proc_c->>p_arch_arm64_libc_stdlib_h: abort()
    p_progs_arm64_a64proc_c->>p_arch_arm64_libc_string_h: memset()
    p_progs_arm64_a64proc_c->>p_kernel_syscalls_c: readlink()
    p_kernel_syscalls_c->>p_headers_sanitize_h: SANITIZE_STR()
    p_kernel_syscalls_c->>p_headers_sanitize_h: SANITIZE_RANGE()
    p_kernel_syscalls_c->>p_headers_proc_sec_h: proc_sec_exe()
    p_kernel_syscalls_c->>p_headers_proc_sec_h: proc_sec_seccomp()
    p_kernel_syscalls_c->>p_headers_sched_h: proc_get()
    p_kernel_syscalls_c->>p_headers_sanitize_h: SANITIZE_RANGE()
    p_kernel_syscalls_c->>p_headers_sched_h: proc_get()
    p_kernel_syscalls_c->>p_headers_sanitize_h: SANITIZE_RANGE()
    p_kernel_syscalls_c->>p_headers_sanitize_h: SANITIZE_RANGE()
    p_kernel_syscalls_c->>p_headers_sanitize_h: SANITIZE_STR()
    p_kernel_syscalls_c->>p_headers_minifs_h: minifs_is_mounted()
    p_kernel_syscalls_c->>p_headers_minifs_h: minifs_resolve_path()
    p_kernel_syscalls_c->>p_headers_minifs_h: minifs_stat()
    p_kernel_syscalls_c->>p_headers_spinlock_h: spin_lock_irqsave()
```

### `doomedit.main`

`progs/doomedit/doomedit.c:2246`, score 11: `main` in a compiled-language file; entry-style name `main`.

Call tree:

```mermaid
flowchart LR
    classDef default fill:#111827,stroke:#38bdf8,color:#e5e7eb;
    classDef entry fill:#0e7490,stroke:#22d3ee,color:#ecfeff,stroke-width:2px;
    classDef external fill:#1a1530,stroke:#a78bfa,color:#ede9fe;
    n_progs_doomedit_doomedit_c__main["doomedit.main<br/>doomedit.c:2246"]:::entry
    n_progs_doomedit_doomedit_c__dmap_selftest["doomedit.dmap_selftest<br/>/** Headless demo room shared by --demo and t...<br/>doomedit.c:2122"]:::default
    n_progs_nuklear_nuklear_minios_h__nk_minios_font["nuklear_minios.nk_minios_font<br/>Resolve one code point to its 8-row glyph: AS...<br/>nuklear_minios.h:72"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode["nuklear_minios.nk_sys_vga_mode<br/>nuklear_minios.h:50"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw["nuklear_minios.nk_sys_kbd_raw<br/>nuklear_minios.h:49"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_build_palette["nuklear_minios.nk_build_palette<br/>Hybrid palette: indices 0-14 are the desktop...<br/>nuklear_minios.h:62"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_palette["nuklear_minios.nk_sys_palette<br/>nuklear_minios.h:48"]:::external
    n_progs_doomedit_doomedit_c__dmap_new["doomedit.dmap_new<br/>case DMAP_RSUIT: case DMAP_CMAP: case DMAP_LA...<br/>doomedit.c:639"]:::default
    n_progs_doomedit_doomedit_c__dmap_push_history["doomedit.dmap_push_history<br/>doomedit.c:272"]:::default
    n_arch_arm64_libc_string_h__memcpy["string.memcpy<br/>/** Docstring: Memory and string functions th...<br/>string.h:5"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_rasterize["nuklear_minios.nk_rasterize<br/>The desktop's antialiased proportional face (...<br/>nuklear_minios.h:78"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_rgb_available["nuklear_minios.nk_rgb_available<br/>RGB companion buffer (R,G,B byte order, NK_W...<br/>nuklear_minios.h:33"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_nk_frame["nuklear_minios.nk_sys_nk_frame<br/>nuklear_minios.h:57"]:::external
    n_progs_nuklear_nuklear_minios_h__nk_sys_fb_info["nuklear_minios.nk_sys_fb_info<br/>nuklear_minios.h:51"]:::external
    n_progs_doomedit_doomedit_c__dmap_demo_room["doomedit.dmap_demo_room<br/>nk_set_window_origin(origin[0], origin[1])#59; n...<br/>doomedit.c:2110"]:::default
    n_progs_doomedit_doomedit_c__dmap_build_wad["doomedit.dmap_build_wad<br/>Compile the grid into a vanilla multi-sector...<br/>doomedit.c:1343"]:::default
    n_progs_doomedit_doomedit_c__dmap_validate["doomedit.dmap_validate<br/>dmap_sec_floor[nsec] = DMAP_FLOOR_H#59; dmap_sec...<br/>doomedit.c:1244"]:::default
    n_progs_doomedit_doomedit_c__dmap_walkable["doomedit.dmap_walkable<br/>__asm__ volatile(#quot;syscall#quot; : #quot;=a#quot;(ret) : #quot;a#quot;(...<br/>doomedit.c:577"]:::default
    n_progs_doomedit_doomedit_c__dmap_is_wall["doomedit.dmap_is_wall<br/>: #quot;rcx#quot;, #quot;r11#quot;, #quot;memory#quot;)#59; return ret#59; } /**...<br/>doomedit.c:570"]:::default
    n_progs_doomedit_doomedit_c__dmap_label_regions["doomedit.dmap_label_regions<br/>Sector table backing the multi-sector exporter.<br/>doomedit.c:1163"]:::default
    n_progs_doomedit_doomedit_c__dmap_thing_type["doomedit.dmap_thing_type<br/>Thing type ids from the engine mobjinfo table...<br/>doomedit.c:165"]:::default
    n_progs_doomedit_doomedit_c__dmap_w16["doomedit.dmap_w16<br/>doomedit.c:1318"]:::default
    n_progs_doomedit_doomedit_c__dmap_wtex["doomedit.dmap_wtex<br/>doomedit.c:1326"]:::default
    n_progs_doomedit_doomedit_c__dmap_w8["doomedit.dmap_w8<br/>doomedit.c:1317"]:::default
    n_progs_doomedit_doomedit_c__dmap_seg_angle["doomedit.dmap_seg_angle<br/>dmap_wp++ = (unsigned char)(v & 0xFF)#59; dmap_w...<br/>doomedit.c:1333"]:::default
    n_arch_arm64_libc_string_h__strlen["string.strlen<br/>string.h:9"]:::external
    n_progs_doomedit_doomedit_c__main -.->|"recursion"| n_progs_doomedit_doomedit_c__main
    n_progs_doomedit_doomedit_c__main -->|"1"| n_progs_doomedit_doomedit_c__dmap_selftest
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"1"| n_progs_nuklear_nuklear_minios_h__nk_minios_font
    n_progs_nuklear_nuklear_minios_h__nk_minios_font -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_minios_font
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"2"| n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode
    n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_vga_mode
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"3"| n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw
    n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_kbd_raw
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"4"| n_progs_nuklear_nuklear_minios_h__nk_build_palette
    n_progs_nuklear_nuklear_minios_h__nk_build_palette -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_build_palette
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"5"| n_progs_nuklear_nuklear_minios_h__nk_sys_palette
    n_progs_nuklear_nuklear_minios_h__nk_sys_palette -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_palette
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"6"| n_progs_doomedit_doomedit_c__dmap_new
    n_progs_doomedit_doomedit_c__dmap_new -->|"1"| n_progs_doomedit_doomedit_c__dmap_push_history
    n_progs_doomedit_doomedit_c__dmap_push_history -->|"1"| n_arch_arm64_libc_string_h__memcpy
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"7"| n_progs_nuklear_nuklear_minios_h__nk_rasterize
    n_progs_nuklear_nuklear_minios_h__nk_rasterize -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_rasterize
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"8"| n_progs_nuklear_nuklear_minios_h__nk_rgb_available
    n_progs_nuklear_nuklear_minios_h__nk_rgb_available -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_rgb_available
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"9"| n_progs_nuklear_nuklear_minios_h__nk_sys_nk_frame
    n_progs_nuklear_nuklear_minios_h__nk_sys_nk_frame -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_nk_frame
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"10"| n_progs_nuklear_nuklear_minios_h__nk_sys_fb_info
    n_progs_nuklear_nuklear_minios_h__nk_sys_fb_info -.->|"recursion"| n_progs_nuklear_nuklear_minios_h__nk_sys_fb_info
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"11"| n_progs_doomedit_doomedit_c__dmap_demo_room
    n_progs_doomedit_doomedit_c__dmap_demo_room -.-> n_progs_doomedit_doomedit_c__dmap_new
    n_progs_doomedit_doomedit_c__dmap_selftest -->|"12"| n_progs_doomedit_doomedit_c__dmap_build_wad
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"1"| n_progs_doomedit_doomedit_c__dmap_validate
    n_progs_doomedit_doomedit_c__dmap_validate -->|"1"| n_progs_doomedit_doomedit_c__dmap_walkable
    n_progs_doomedit_doomedit_c__dmap_validate -->|"2"| n_progs_doomedit_doomedit_c__dmap_is_wall
    n_progs_doomedit_doomedit_c__dmap_validate -->|"3"| n_progs_doomedit_doomedit_c__dmap_label_regions
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"2"| n_progs_doomedit_doomedit_c__dmap_thing_type
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"3"| n_progs_doomedit_doomedit_c__dmap_is_wall
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"4"| n_progs_doomedit_doomedit_c__dmap_walkable
    n_progs_doomedit_doomedit_c__dmap_walkable -.-> n_progs_doomedit_doomedit_c__dmap_thing_type
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"5"| n_progs_doomedit_doomedit_c__dmap_w16
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"6"| n_progs_doomedit_doomedit_c__dmap_wtex
    n_progs_doomedit_doomedit_c__dmap_wtex -->|"1"| n_progs_doomedit_doomedit_c__dmap_w8
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"7"| n_progs_doomedit_doomedit_c__dmap_seg_angle
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"8"| n_progs_doomedit_doomedit_c__dmap_w8
    n_progs_doomedit_doomedit_c__dmap_build_wad -->|"9"| n_arch_arm64_libc_string_h__strlen
    linkStyle 0,3,5,7,9,11,16,18,20,22 stroke:#f87171,stroke-width:2px;
```

Cross-file sequence:

```mermaid
sequenceDiagram
    autonumber
    participant p_progs_doomedit_doomedit_c as doomedit.c
    participant p_progs_nuklear_nuklear_minios_h as nuklear_minios.h
    participant p_arch_arm64_libc_string_h as string.h
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_minios_font()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_vga_mode()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_kbd_raw()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_build_palette()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_palette()
    p_progs_doomedit_doomedit_c->>p_arch_arm64_libc_string_h: memcpy()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_rasterize()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_rgb_available()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_nk_frame()
    p_progs_doomedit_doomedit_c->>p_progs_nuklear_nuklear_minios_h: nk_sys_fb_info()
    p_progs_doomedit_doomedit_c->>p_arch_arm64_libc_string_h: strlen()
```

---
