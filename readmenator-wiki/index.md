# Second Brain

*Last synthesized: 2027-01-02 | 776 files | 18 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `stdio.h`, `string.h`, `stdlib.h`. Architecturally it is 6 layers, dominant utility (597 files) across 18 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between headers: kernel, progs/src: vedit, progs/doomgeneric: d_englsh: 19 extracted cross-community imports and 1 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (89% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 776 |
| Symbols | 17580 |
| Resolved imports | 2042 |
| Languages | S, c, h, lua, py, s, sh |
| Communities | 18 |
| Doc coverage | 89% (694/776 files) |
| Security findings | 0 |
| Estimated read cost | ~324286 tokens (chars/4, offline so $0) |
| Large files (>256KB, maybe generated) | 1: `sign.s` |

## Reading Order

1. Skim Stats and God Nodes below for blast radius.
2. Open the largest community page first, then follow Connections.
3. Use `queries.md` for the next question; log the answer there.

```
grep -rn '<keyword>' index.md community_*.md
readmenator query "<question>" --target miniOS
```

## Concept Wiki

- [headers: kernel (179 files, cohesion 0.84)](./community_0_headers_kernel.md)
- [progs/src: vedit (166 files, cohesion 0.67)](./community_1_progs_src_vedit.md)
- [progs/doomgeneric: d_englsh (139 files, cohesion 0.80)](./community_2_progs_doomgeneric_d_englsh.md)
- [headers: vga_fb (35 files, cohesion 0.59)](./community_3_headers_vga_fb.md)
- [progs/doomgeneric: info (27 files, cohesion 0.46)](./community_4_progs_doomgeneric_info.md)
- [tools: select (16 files, cohesion 0.60)](./community_5_tools_select.md)
- [fs (9 files, cohesion 0.44)](./community_6_fs.md)
- [progs/src: bx3d (8 files, cohesion 0.88)](./community_7_progs_src_bx3d.md)
- [headers/arch/x86 (7 files, cohesion 0.70)](./community_8_headers_arch_x86.md)
- [tools: test_gui_wm (7 files, cohesion 1.00)](./community_9_tools_test_gui_wm.md)
- [tools: bx3d_render_bob (6 files, cohesion 1.00)](./community_10_tools_bx3d_render_bob.md)
- [headers/arch/riscv64: cvm_host (5 files, cohesion 0.67)](./community_11_headers_arch_riscv64_cvm_host.md)
- [tools: profile_guest (4 files, cohesion 1.00)](./community_12_tools_profile_guest.md)
- [headers/arch/riscv64: machine (3 files, cohesion 0.67)](./community_13_headers_arch_riscv64_machine.md)
- [headers: batch (3 files, cohesion 0.50)](./community_14_headers_batch.md)
- [headers: tick (3 files, cohesion 0.50)](./community_15_headers_tick.md)
- [tools: doom_pwad (2 files, cohesion 1.00)](./community_16_tools_doom_pwad.md)
- [orphans (157 files, cohesion 0.00)](./community_17_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `arch/common/libc/stdio.h` | 328.2 |
| `arch/common/libc/string.h` | 210.6 |
| `arch/common/libc/stdlib.h` | 168.7 |
| `headers/sched.h` | 125.1 |
| `kernel/syscalls.c` | 107.8 |

## Strongest Connections

- 0 -> 5: depends_on (strength 0.9, EXTRACTED)
- 3 -> 0: depends_on (strength 0.9, EXTRACTED)
- 0 -> 1: depends_on (strength 0.9, EXTRACTED)
- 6 -> 0: depends_on (strength 0.9, EXTRACTED)
- 0 -> 13: depends_on (strength 0.9, EXTRACTED)
- 8 -> 0: depends_on (strength 0.9, EXTRACTED)
- 0 -> 11: depends_on (strength 0.9, EXTRACTED)
- 11 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 15: depends_on (strength 0.9, EXTRACTED)
- 0 -> 14: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
