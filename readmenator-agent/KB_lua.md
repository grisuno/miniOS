# Subsystem: lua

## progs/lua/lua_main.c
- Layer: utility
- Language: c
- Symbols:
  - `luaL_require_global` (function, line 22) `static void luaL_require_global(lua_State *L, const char *name,
                                l...`
  - `set_arg_table` (function, line 28) `static void set_arg_table(lua_State *L, int argc, char **argv, int first)`
  - `docode` (function, line 41) `static int docode(lua_State *L, const char *code)`
  - `dofile` (function, line 51) `static int dofile(lua_State *L, const char *name)`
  - `repl` (function, line 61) `static int repl(lua_State *L)`
  - `main` (function, line 105) `int main(int argc, char **argv)`
  - `module` (function, line 5) `* C module (minios.c) can be registered globally before any script runs: * `minios.run(...)`, `minios.time_ms()`...`
- Depends on: `arch/common/libc/stdio.h`, `arch/common/libc/stdlib.h`, `arch/common/libc/string.h`

## progs/lua/minios.c
- Doc: msys5: minios.run(path[,args][,redirect]) -> run a program via SYS_SPAWN (215)  #include "lua.h"...
- Layer: utility
- Language: c
- Symbols:
  - `msys5` (function, line 31) `static long msys5(long n, long a1, long a2, long a3, long a4, long a5)`
  - `minios_time_ms` (function, line 46) `static int minios_time_ms(lua_State *L)`
  - `minios_rtc` (function, line 52) `static int minios_rtc(lua_State *L)`
  - `minios_fb_info` (function, line 66) `static int minios_fb_info(lua_State *L)`
  - `minios_vol` (function, line 80) `static int minios_vol(lua_State *L)`
  - `minios_pal` (function, line 93) `static int minios_pal(lua_State *L)`
  - `minios_pcspeaker` (function, line 103) `static int minios_pcspeaker(lua_State *L)`
  - `minios_run` (function, line 120) `static int minios_run(lua_State *L)`
  - `luaopen_minios` (function, line 176) `int luaopen_minios(lua_State *L)`
  - `SYS_TIME_MS` (macro, line 36) `#define SYS_TIME_MS`
  - `SYS_PALETTE` (macro, line 37) `#define SYS_PALETTE`
  - `SYS_PCSPK_INIT` (macro, line 38) `#define SYS_PCSPK_INIT`
  - `SYS_PCSPK_TONE` (macro, line 39) `#define SYS_PCSPK_TONE`
  - `SYS_RTC` (macro, line 40) `#define SYS_RTC`
  - `SYS_FB_INFO` (macro, line 41) `#define SYS_FB_INFO`
  - `SYS_PCSPK_VOL` (macro, line 42) `#define SYS_PCSPK_VOL`
  - `SYS_SPAWN` (macro, line 43) `#define SYS_SPAWN`
- Depends on: `progs/minios_call.h`
- Imported by: `progs/micropython/variants/minios/lib/hello.py`, `progs/micropython/variants/minios/lib/mip.py`, `progs/src/shell.py`, `progs/src/test.py`
