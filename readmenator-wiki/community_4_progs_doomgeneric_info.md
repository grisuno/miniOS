# progs/doomgeneric: info

*Community 4 | 30 files | cohesion 0.43*

## Definition

This community groups 30 file(s) rooted at `progs/doomgeneric` with dominant language h (cohesion 0.43). Central symbols: `ANG1`, `ANG180`, `ANG1_X`, `ANG270`, `ANG45`, `ANG60`, `ANG90`, `ANGLETOFINESHIFT`. Core file: `progs/doomgeneric/info.c` (74 symbols). Documented purpose: Copyright(C) 1993-1996 Id Software, Inc. Copyright(C) 2005-2014 Simon Howard  This program is free software; you can redistribute it and/or modify it under the .

## Files

### `progs/doomgeneric` (30 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/doomgeneric/d_items.c` | c | utility | 0 | yes |
| `progs/doomgeneric/d_items.h` | h | utility | 3 | yes |
| `progs/doomgeneric/d_loop.c` | c | utility | 18 | yes |
| `progs/doomgeneric/d_player.h` | h | utility | 5 | yes |
| `progs/doomgeneric/d_think.h` | h | utility | 4 | yes |
| `progs/doomgeneric/d_ticcmd.h` | h | utility | 2 | yes |
| `progs/doomgeneric/doomdata.h` | h | utility | 11 | yes |
| `progs/doomgeneric/info.c` | c | utility | 74 | yes |
| `progs/doomgeneric/info.h` | h | utility | 6 | yes |
| `progs/doomgeneric/m_fixed.c` | c | utility | 2 | yes |
| `progs/doomgeneric/m_fixed.h` | h | utility | 6 | yes |
| `progs/doomgeneric/net_client.h` | h | infrastructure | 21 | yes |
| `progs/doomgeneric/net_defs.h` | h | utility | 28 | yes |
| `progs/doomgeneric/net_gui.h` | h | utility | 2 | yes |
| `progs/doomgeneric/net_io.h` | h | utility | 9 | yes |
| `progs/doomgeneric/net_loop.h` | h | utility | 3 | yes |
| `progs/doomgeneric/net_packet.h` | h | utility | 9 | yes |
| `progs/doomgeneric/net_query.h` | h | data_access | 12 | yes |
| `progs/doomgeneric/net_sdl.h` | h | utility | 2 | yes |
| `progs/doomgeneric/net_server.h` | h | utility | 6 | yes |

*... and 10 more files in this community.*


## Key Symbols

- `__D_ITEMS__` (macro, `progs/doomgeneric/d_items.h:21`) `#define __D_ITEMS__`
- `weaponinfo_t` (struct, `progs/doomgeneric/d_items.h:28`) - Weapon info: sprite frames, ammunition use.
- `weaponinfo` (variable, `progs/doomgeneric/d_items.h:39`) `extern weaponinfo_t weaponinfo[NUMWEAPONS];`
- `ticcmd_set_t` (struct, `progs/doomgeneric/d_loop.c:45`)
- `GetAdjustedTime` (function, `progs/doomgeneric/d_loop.c:119`) `static int GetAdjustedTime(void)`
- `BuildNewTic` (function, `progs/doomgeneric/d_loop.c:136`) `static boolean BuildNewTic(void)`
- `NetUpdate` (function, `progs/doomgeneric/d_loop.c:203`) `void NetUpdate (void)`
- `D_Disconnected` (function, `progs/doomgeneric/d_loop.c:252`) `static void D_Disconnected(void)`
- `D_ReceiveTic` (function, `progs/doomgeneric/d_loop.c:271`) `void D_ReceiveTic(ticcmd_t *ticcmds, boolean *players_mask)`
- `D_StartGameLoop` (function, `progs/doomgeneric/d_loop.c:305`) `void D_StartGameLoop(void)`
- `BlockUntilStart` (function, `progs/doomgeneric/d_loop.c:315`) `static void BlockUntilStart(net_gamesettings_t *settings,`
- `D_StartNetGame` (function, `progs/doomgeneric/d_loop.c:340`) `void D_StartNetGame(net_gamesettings_t *settings,                     netgame_st`
- `D_InitNetGame` (function, `progs/doomgeneric/d_loop.c:452`) `boolean D_InitNetGame(net_connect_data_t *connect_data)`
- `D_QuitNetGame` (function, `progs/doomgeneric/d_loop.c:560`) `void D_QuitNetGame (void)` - D_QuitNetGame Called before quitting to leave a net game without hanging the other players
- `GetLowTic` (function, `progs/doomgeneric/d_loop.c:568`) `static int GetLowTic(void)`
- `OldNetSync` (function, `progs/doomgeneric/d_loop.c:591`) `static void OldNetSync(void)`
- `PlayersInGame` (function, `progs/doomgeneric/d_loop.c:642`) `static boolean PlayersInGame(void)`
- `TicdupSquash` (function, `progs/doomgeneric/d_loop.c:672`) `static void TicdupSquash(ticcmd_set_t *set)`
- `SinglePlayerClear` (function, `progs/doomgeneric/d_loop.c:689`) `static void SinglePlayerClear(ticcmd_set_t *set)`
- `TryRunTics` (function, `progs/doomgeneric/d_loop.c:706`) `void TryRunTics (void)`
- `D_RegisterLoopCallbacks` (function, `progs/doomgeneric/d_loop.c:822`) `void D_RegisterLoopCallbacks(loop_interface_t *i)`
- `__D_PLAYER__` (macro, `progs/doomgeneric/d_player.h:21`) `#define __D_PLAYER__`
- `player_s` (struct, `progs/doomgeneric/d_player.h:78`) - Extended player object info: player_t
- `mo` (type_alias, `progs/doomgeneric/d_player.h:78`) `typedef struct player_s { mobj_t* mo;` - Extended player object info: player_t
- `wbplayerstruct_t` (struct, `progs/doomgeneric/d_player.h:168`) - INTERMISSION Structure passed e.g. to WI_Start(wb)
- `wbstartstruct_t` (struct, `progs/doomgeneric/d_player.h:182`)
- `__D_THINK__` (macro, `progs/doomgeneric/d_think.h:23`) `#define __D_THINK__`
- `think_t` (type_alias, `progs/doomgeneric/d_think.h:54`) `typedef actionf_t think_t;` - Historically, "think_t" is yet another function pointer to a routine to handle an actor.
- `thinker_s` (struct, `progs/doomgeneric/d_think.h:58`) - Doubly linked list of actors.
- `prev` (type_alias, `progs/doomgeneric/d_think.h:58`) `typedef struct thinker_s { struct thinker_s* prev;` - Doubly linked list of actors.

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 48
- Cross-boundary resolved imports (EXTRACTED): 63

## Connections

- [EXTRACTED] depends_on community 4 <-> 2 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/d_items.h imports progs/doomgeneric/doomdef.h.
- [EXTRACTED] depends_on community 4 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/d_loop.c imports arch/arm64/libc/stdlib.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 1 file(s) lack file-level docs (e.g. `progs/doomgeneric/statdump.c`)? What purpose do they serve?
- What would break if the most connected file in progs/doomgeneric: info changed?
- Should progs/doomgeneric: info be split, given cohesion 0.43?

## Sources

- `progs/doomgeneric/d_items.c`
- `progs/doomgeneric/d_items.h`
- `progs/doomgeneric/d_loop.c`
- `progs/doomgeneric/d_player.h`
- `progs/doomgeneric/d_think.h`
- `progs/doomgeneric/d_ticcmd.h`
- `progs/doomgeneric/doomdata.h`
- `progs/doomgeneric/info.c`
- `progs/doomgeneric/info.h`
- `progs/doomgeneric/m_fixed.c`
- `progs/doomgeneric/m_fixed.h`
- `progs/doomgeneric/net_client.h`
- `progs/doomgeneric/net_defs.h`
- `progs/doomgeneric/net_gui.h`
- `progs/doomgeneric/net_io.h`
- `progs/doomgeneric/net_loop.h`
- `progs/doomgeneric/net_packet.h`
- `progs/doomgeneric/net_query.h`
- `progs/doomgeneric/net_sdl.h`
- `progs/doomgeneric/net_server.h`
- *... and 10 more*
