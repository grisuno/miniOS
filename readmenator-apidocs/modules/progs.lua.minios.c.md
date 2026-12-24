# `progs/lua/minios.c`

> Source: [progs/lua/minios.c:1](../../progs/lua/minios.c#L1) | language `c` | coverage 10.0% | [API index](../index.md)

## Contents

- **Functions:** [`luaopen_minios`](#luaopen_minios)
- **Macros:** [`SYS_TIME_MS`](#sys_time_ms), [`SYS_PALETTE`](#sys_palette), [`SYS_PCSPK_INIT`](#sys_pcspk_init), [`SYS_PCSPK_TONE`](#sys_pcspk_tone), [`SYS_RTC`](#sys_rtc), [`SYS_FB_INFO`](#sys_fb_info), [`SYS_PCSPK_VOL`](#sys_pcspk_vol), [`SYS_SPAWN`](#sys_spawn)

## Functions

<a id="luaopen_minios"></a>

### `luaopen_minios`

`function` | [progs/lua/minios.c:176](../../progs/lua/minios.c#L176)

```c
int luaopen_minios(lua_State *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `lua_State *` |  |  |

**Returns:** `int`

---

## Macros

<a id="sys_time_ms"></a>

### `SYS_TIME_MS`

`macro` | [progs/lua/minios.c:36](../../progs/lua/minios.c#L36)

```c
#define SYS_TIME_MS
```

── MiniOS syscall numbers (canonical table from minios_abi.h) ───────

---

<a id="sys_palette"></a>

### `SYS_PALETTE`

`macro` | [progs/lua/minios.c:37](../../progs/lua/minios.c#L37)

```c
#define SYS_PALETTE
```

---

<a id="sys_pcspk_init"></a>

### `SYS_PCSPK_INIT`

`macro` | [progs/lua/minios.c:38](../../progs/lua/minios.c#L38)

```c
#define SYS_PCSPK_INIT
```

---

<a id="sys_pcspk_tone"></a>

### `SYS_PCSPK_TONE`

`macro` | [progs/lua/minios.c:39](../../progs/lua/minios.c#L39)

```c
#define SYS_PCSPK_TONE
```

---

<a id="sys_rtc"></a>

### `SYS_RTC`

`macro` | [progs/lua/minios.c:40](../../progs/lua/minios.c#L40)

```c
#define SYS_RTC
```

---

<a id="sys_fb_info"></a>

### `SYS_FB_INFO`

`macro` | [progs/lua/minios.c:41](../../progs/lua/minios.c#L41)

```c
#define SYS_FB_INFO
```

---

<a id="sys_pcspk_vol"></a>

### `SYS_PCSPK_VOL`

`macro` | [progs/lua/minios.c:42](../../progs/lua/minios.c#L42)

```c
#define SYS_PCSPK_VOL
```

---

<a id="sys_spawn"></a>

### `SYS_SPAWN`

`macro` | [progs/lua/minios.c:43](../../progs/lua/minios.c#L43)

```c
#define SYS_SPAWN
```

---
