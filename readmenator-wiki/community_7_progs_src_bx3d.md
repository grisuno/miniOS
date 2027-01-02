# progs/src: bx3d

*Community 7 | 8 files | cohesion 0.88*

## Definition

This community groups 8 file(s) rooted at `progs/src` with dominant language c (cohesion 0.88). Central symbols: `BOB_ACT_COOLDOWN`, `BOB_CELL`, `BOB_CELLS`, `BOB_CHOMP_BASE`, `BOB_CHOMP_CELL`, `BOB_CHOMP_FRAMES`, `BOB_CHOMP_TIERS`, `BOB_CHOMP_WORK1`. Core file: `progs/src/bx3d.h` (92 symbols). Documented purpose: Mario 64: Bob-omb Battlefield port for MiniOS (CVM/BX3D)..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/src/bob.c` | c | utility | 36 | yes |
| `progs/src/bobmap.h` | h | utility | 13 | yes |
| `progs/src/bx3d.h` | h | utility | 92 | yes |
| `progs/src/bx3d_probe.c` | c | utility | 1 | no |
| `progs/src/bxexplore.c` | c | utility | 19 | yes |
| `progs/src/bxfont.h` | h | utility | 0 | yes |
| `progs/src/ride.c` | c | utility | 11 | yes |
| `progs/src/trench.c` | c | utility | 58 | yes |

## Key Symbols

- `BOB_SPR_MARIO` (macro, `progs/src/bob.c:14`) `#define BOB_SPR_MARIO`
- `BOB_MARIO_FRAMES` (macro, `progs/src/bob.c:15`) `#define BOB_MARIO_FRAMES`
- `BOB_COIN_BASE` (macro, `progs/src/bob.c:16`) `#define BOB_COIN_BASE`
- `BOB_COIN_FRAMES` (macro, `progs/src/bob.c:17`) `#define BOB_COIN_FRAMES`
- `BOB_COIN_TIERS` (macro, `progs/src/bob.c:18`) `#define BOB_COIN_TIERS`
- `BOB_CHOMP_BASE` (macro, `progs/src/bob.c:19`) `#define BOB_CHOMP_BASE`
- `BOB_CHOMP_FRAMES` (macro, `progs/src/bob.c:20`) `#define BOB_CHOMP_FRAMES`
- `BOB_CHOMP_TIERS` (macro, `progs/src/bob.c:21`) `#define BOB_CHOMP_TIERS`
- `BOB_KING_BASE` (macro, `progs/src/bob.c:22`) `#define BOB_KING_BASE`
- `BOB_KING_TIERS` (macro, `progs/src/bob.c:23`) `#define BOB_KING_TIERS`
- `BOB_STAR_BASE` (macro, `progs/src/bob.c:24`) `#define BOB_STAR_BASE`
- `BOB_STAR_TIERS` (macro, `progs/src/bob.c:25`) `#define BOB_STAR_TIERS`
- `BOB_SPR_COUNT` (macro, `progs/src/bob.c:26`) `#define BOB_SPR_COUNT`
- `BOB_MOVE_COOLDOWN` (macro, `progs/src/bob.c:27`) `#define BOB_MOVE_COOLDOWN`
- `BOB_FOCAL_PX` (macro, `progs/src/bob.c:28`) `#define BOB_FOCAL_PX`
- `BOB_HORIZON_Y` (macro, `progs/src/bob.c:29`) `#define BOB_HORIZON_Y`
- `BOB_NEAR_F` (macro, `progs/src/bob.c:30`) `#define BOB_NEAR_F`
- `BOB_MID_F` (macro, `progs/src/bob.c:31`) `#define BOB_MID_F`
- `BOB_ACT_COOLDOWN` (macro, `progs/src/bob.c:32`) `#define BOB_ACT_COOLDOWN`
- `bob_cell_x` (function, `progs/src/bob.c:54`) `int bob_cell_x(int cell)`
- `bob_cell_z` (function, `progs/src/bob.c:58`) `int bob_cell_z(int cell)`
- `bob_world_x` (function, `progs/src/bob.c:62`) `int bob_world_x(int cell)`
- `bob_world_z` (function, `progs/src/bob.c:66`) `int bob_world_z(int cell)`
- `bob_set_msg` (function, `progs/src/bob.c:70`) `void bob_set_msg(int id, int t)`
- `bob_visible` (function, `progs/src/bob.c:75`) `int bob_visible(int from, int to)`
- `bob_heading_ok` (function, `progs/src/bob.c:80`) `int bob_heading_ok(int h, int cell, int target)`
- `bob_pickups` (function, `progs/src/bob.c:91`) `void bob_pickups(void)`
- `bob_reset` (function, `progs/src/bob.c:128`) `void bob_reset(void)`
- `bob_step_move` (function, `progs/src/bob.c:154`) `void bob_step_move(int dir)`
- `bob_action` (function, `progs/src/bob.c:176`) `void bob_action(void)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 7
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- [EXTRACTED] depends_on community 1 <-> 7 (strength 0.9): Extracted import edge crosses communities: progs/bxplay/bxplay.c imports progs/src/bxfont.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 1 file(s) lack file-level docs (e.g. `progs/src/bx3d_probe.c`)? What purpose do they serve?
- What would break if the most connected file in progs/src: bx3d changed?
- Should progs/src: bx3d be split, given cohesion 0.88?

## Sources

- `progs/src/bob.c`
- `progs/src/bobmap.h`
- `progs/src/bx3d.h`
- `progs/src/bx3d_probe.c`
- `progs/src/bxexplore.c`
- `progs/src/bxfont.h`
- `progs/src/ride.c`
- `progs/src/trench.c`
