# Second Brain

*Last synthesized: 2026-12-24 | 731 files | 14 concept pages | offline, zero tokens*

> Raw sources -> readmenator wiki -> links (Karpathy LLM Wiki Pattern, deterministic).
> Start here, then open one community page. Prefer grep over full reads.

## Vault Overview

The codebase centres on `stdio.h`, `string.h`, `stdlib.h`. Architecturally it is 6 layers, dominant utility (560 files) across 14 import-based communities. Recorded risk surface: 0 security findings and 1 dependency cycles.

Surprising tissue lives between headers: syscalls, progs/src, progs/doomgeneric: d_englsh: 17 extracted cross-community imports and 3 inferred bridges. Follow `connections.json` sorted by strength before refactoring.

Open work clusters around documentation (89% file coverage), 0 security findings, 20 taint paths, and 5 suggested exploration questions in `queries.md`.

## Stats

| Metric | Value |
|--------|-------|
| Files | 731 |
| Symbols | 16239 |
| Resolved imports | 1932 |
| Languages | S, c, h, lua, py, s, sh |
| Communities | 14 |
| Doc coverage | 89% (650/731 files) |
| Security findings | 0 |
| Estimated read cost | ~300747 tokens (chars/4, offline so $0) |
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

- [headers: syscalls (168 files, cohesion 0.84)](./community_0_headers_syscalls.md)
- [progs/src (152 files, cohesion 0.64)](./community_1_progs_src.md)
- [progs/doomgeneric: d_englsh (135 files, cohesion 0.79)](./community_2_progs_doomgeneric_d_englsh.md)
- [headers: vga_fb (39 files, cohesion 0.60)](./community_3_headers_vga_fb.md)
- [progs/doomgeneric: info (30 files, cohesion 0.43)](./community_4_progs_doomgeneric_info.md)
- [tools: minios (17 files, cohesion 0.64)](./community_5_tools_minios.md)
- [headers: kernel (11 files, cohesion 0.46)](./community_6_headers_kernel.md)
- [tools: test_gui_wm (7 files, cohesion 1.00)](./community_7_tools_test_gui_wm.md)
- [progs/doomgeneric: i_cdmus (4 files, cohesion 0.27)](./community_8_progs_doomgeneric_i_cdmus.md)
- [headers/arch/arm64 (3 files, cohesion 0.67)](./community_9_headers_arch_arm64.md)
- [headers: batch (3 files, cohesion 0.50)](./community_10_headers_batch.md)
- [headers: tick (3 files, cohesion 0.50)](./community_11_headers_tick.md)
- [tools: doom_pwad (2 files, cohesion 1.00)](./community_12_tools_doom_pwad.md)
- [orphans (157 files, cohesion 0.00)](./community_13_orphans.md)

## God Nodes

| File | Score |
|------|-------|
| `arch/arm64/libc/stdio.h` | 320.2 |
| `arch/arm64/libc/string.h` | 202.6 |
| `arch/arm64/libc/stdlib.h` | 160.7 |
| `headers/sched.h` | 106.7 |
| `progs/doomgeneric/doomtype.h` | 103.4 |

## Strongest Connections

- 0 -> 3: depends_on (strength 0.9, EXTRACTED)
- 0 -> 5: depends_on (strength 0.9, EXTRACTED)
- 0 -> 1: depends_on (strength 0.9, EXTRACTED)
- 6 -> 0: depends_on (strength 0.9, EXTRACTED)
- 6 -> 1: depends_on (strength 0.9, EXTRACTED)
- 0 -> 9: depends_on (strength 0.9, EXTRACTED)
- 0 -> 11: depends_on (strength 0.9, EXTRACTED)
- 0 -> 10: depends_on (strength 0.9, EXTRACTED)
- 3 -> 1: depends_on (strength 0.9, EXTRACTED)
- 2 -> 1: depends_on (strength 0.9, EXTRACTED)

## Navigation Tips

- Obsidian Graph View works: every community page links back here.
- `connections.json` is machine-readable for GraphRAG pipelines.
- `REPORT.md` states what was extracted vs inferred and current limits.
- Regenerate offline: `readmenator . --rebuild` (no network, no tokens).
