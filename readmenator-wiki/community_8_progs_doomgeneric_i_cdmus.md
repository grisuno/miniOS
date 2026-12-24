# progs/doomgeneric: i_cdmus

*Community 8 | 4 files | cohesion 0.27*

## Definition

This community groups 4 file(s) rooted at `progs/doomgeneric` with dominant language c (cohesion 0.27). Central symbols: `CDERR_BADDRIVE`, `CDERR_BADTRACK`, `CDERR_DEVREQBASE`, `CDERR_IOCTLBUFFMEM`, `CDERR_NOAUDIOSUPPORT`, `CDERR_NOAUDIOTRACKS`, `CDERR_NOTINSTALLED`, `DG_DrawFrame`. Core file: `progs/doomgeneric/i_cdmus.h` (18 symbols). Documented purpose: doomgeneric for soso os.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `progs/doomgeneric/doomgeneric_sdl.c` | c | utility | 10 | yes |
| `progs/doomgeneric/i_cdmus.c` | c | utility | 9 | yes |
| `progs/doomgeneric/i_cdmus.h` | h | utility | 18 | yes |
| `progs/pokemon/minios_stubs/SDL.h` | h | testing | 10 | yes |

## Key Symbols

- `KEYQUEUE_SIZE` (macro, `progs/doomgeneric/doomgeneric_sdl.c:17`) `#define KEYQUEUE_SIZE`
- `convertToDoomKey` (function, `progs/doomgeneric/doomgeneric_sdl.c:23`) `static unsigned char convertToDoomKey(unsigned int key)`
- `addKeyToQueue` (function, `progs/doomgeneric/doomgeneric_sdl.c:63`) `static void addKeyToQueue(int pressed, unsigned int keyCode)`
- `handleKeyInput` (function, `progs/doomgeneric/doomgeneric_sdl.c:72`) `static void handleKeyInput()`
- `DG_Init` (function, `progs/doomgeneric/doomgeneric_sdl.c:93`) `void DG_Init()`
- `DG_DrawFrame` (function, `progs/doomgeneric/doomgeneric_sdl.c:112`) `void DG_DrawFrame()`
- `DG_SleepMs` (function, `progs/doomgeneric/doomgeneric_sdl.c:123`) `void DG_SleepMs(uint32_t ms)`
- `DG_GetTicksMs` (function, `progs/doomgeneric/doomgeneric_sdl.c:128`) `uint32_t DG_GetTicksMs()`
- `DG_GetKey` (function, `progs/doomgeneric/doomgeneric_sdl.c:133`) `int DG_GetKey(int* pressed, unsigned char* doomKey)`
- `DG_SetWindowTitle` (function, `progs/doomgeneric/doomgeneric_sdl.c:152`) `void DG_SetWindowTitle(const char * title)`
- `I_CDMusInit` (function, `progs/doomgeneric/i_cdmus.c:38`) `int I_CDMusInit(void)`
- `I_CDMusPrintStartup` (function, `progs/doomgeneric/i_cdmus.c:92`) `void I_CDMusPrintStartup(void)`
- `I_CDMusPlay` (function, `progs/doomgeneric/i_cdmus.c:107`) `int I_CDMusPlay(int track)`
- `I_CDMusStop` (function, `progs/doomgeneric/i_cdmus.c:130`) `int I_CDMusStop(void)`
- `I_CDMusResume` (function, `progs/doomgeneric/i_cdmus.c:145`) `int I_CDMusResume(void)`
- `I_CDMusSetVolume` (function, `progs/doomgeneric/i_cdmus.c:160`) `int I_CDMusSetVolume(int volume)`
- `I_CDMusFirstTrack` (function, `progs/doomgeneric/i_cdmus.c:169`) `int I_CDMusFirstTrack(void)`
- `I_CDMusLastTrack` (function, `progs/doomgeneric/i_cdmus.c:202`) `int I_CDMusLastTrack(void)`
- `I_CDMusTrackLength` (function, `progs/doomgeneric/i_cdmus.c:219`) `int I_CDMusTrackLength(int track_num)`
- `__ICDMUS__` (macro, `progs/doomgeneric/i_cdmus.h:19`) `#define __ICDMUS__`
- `CDERR_NOTINSTALLED` (macro, `progs/doomgeneric/i_cdmus.h:21`) `#define CDERR_NOTINSTALLED`
- `CDERR_NOAUDIOSUPPORT` (macro, `progs/doomgeneric/i_cdmus.h:22`) `#define CDERR_NOAUDIOSUPPORT`
- `CDERR_NOAUDIOTRACKS` (macro, `progs/doomgeneric/i_cdmus.h:23`) `#define CDERR_NOAUDIOTRACKS`
- `CDERR_BADDRIVE` (macro, `progs/doomgeneric/i_cdmus.h:24`) `#define CDERR_BADDRIVE`
- `CDERR_BADTRACK` (macro, `progs/doomgeneric/i_cdmus.h:25`) `#define CDERR_BADTRACK`
- `CDERR_IOCTLBUFFMEM` (macro, `progs/doomgeneric/i_cdmus.h:26`) `#define CDERR_IOCTLBUFFMEM`
- `CDERR_DEVREQBASE` (macro, `progs/doomgeneric/i_cdmus.h:27`) `#define CDERR_DEVREQBASE`
- `cd_Error` (variable, `progs/doomgeneric/i_cdmus.h:29`) `extern int cd_Error;`
- `I_CDMusInit` (function, `progs/doomgeneric/i_cdmus.h:31`) `int I_CDMusInit(void);`
- `I_CDMusPrintStartup` (function, `progs/doomgeneric/i_cdmus.h:32`) `void I_CDMusPrintStartup(void);`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 3
- Cross-boundary resolved imports (EXTRACTED): 8

## Connections

- [EXTRACTED] depends_on community 8 <-> 2 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/doomgeneric_sdl.c imports progs/doomgeneric/doomkeys.h.
- [EXTRACTED] depends_on community 8 <-> 1 (strength 0.9): Extracted import edge crosses communities: progs/doomgeneric/doomgeneric_sdl.c imports progs/doomgeneric/doomgeneric.h.
- [INFERRED] shares_context community 0 <-> 8 (strength 0.5): Inferred shared context (layer utility) with no import path between community 0 (headers: syscalls) and community 8 (progs/doomgeneric: i_cdmus).

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in progs/doomgeneric: i_cdmus changed?
- Should progs/doomgeneric: i_cdmus be split, given cohesion 0.27?

## Sources

- `progs/doomgeneric/doomgeneric_sdl.c`
- `progs/doomgeneric/i_cdmus.c`
- `progs/doomgeneric/i_cdmus.h`
- `progs/pokemon/minios_stubs/SDL.h`
