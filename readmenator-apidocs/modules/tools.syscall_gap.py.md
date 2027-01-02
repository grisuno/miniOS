# `tools.syscall_gap`

> Source: [tools/syscall_gap.py:1](../../tools/syscall_gap.py#L1) | language `py` | coverage 11.8% | [API index](../index.md)

syscall_gap.py — LazyOwn <-> miniOS ABI gap meter (fase 0 del pendrive).

Mide: syscalls que el golden path de LazyOwn USA (strace -f) contra los que
miniOS IMPLEMENTA (dispatch, no defines). Reporta el gap rankeado por uso.

Doctrina:
  - fail-closed: comando sin traza o extraction vacia => inconclusive, jamas clean.
  - el gap es COTA INFERIOR por ambos lados (paths ejercitados / heuristica de dispatch).
  - evidencia verbatim file:line por cada syscall declarado implementado.
  - receipts con SHA-256; subcomando `verify` los re-chequea.

Lab-only. Requiere root (lazynmap/nmap) y strace. Stdlib puro, Python 3.10+.
Licencia: la misma que LazyOwn (AGPL-NOAI-1.0).

## Contents

- **Classes:** [`Config`](#config)
- **Functions:** [`load_nr_table`](#load_nr_table), [`bucket_of`](#bucket_of), [`sha256`](#sha256), [`now`](#now), [`norm_name`](#norm_name), [`parse_trace`](#parse_trace), [`load_commands`](#load_commands), [`run_traced`](#run_traced), [`cmd_trace`](#cmd_trace), [`git_info`](#git_info), [`collect_source_files`](#collect_source_files), [`cmd_extract`](#cmd_extract), [`cmd_diff`](#cmd_diff), [`cmd_verify`](#cmd_verify), [`main`](#main)
- **Constants:** [`SCHEMA`](#schema), [`NR_FALLBACK`](#nr_fallback), [`BUCKETS`](#buckets), [`BUCKET_OF`](#bucket_of), [`FS_HINT`](#fs_hint), [`R_PID`](#r_pid), [`R_START`](#r_start), [`R_RESUME`](#r_resume), [`R_ERR`](#r_err), [`R_EXIT`](#r_exit), [`RE_CASE`](#re_case), [`RE_CASE_NUM`](#re_case_num), [`RE_TABLE_ENTRY`](#re_table_entry), [`RE_DEF`](#re_def), [`RE_DEF_MACRO`](#re_def_macro), [`RE_HANDLER`](#re_handler), [`SYSCALLISH`](#syscallish), [`SKIPDIR`](#skipdir), [`RE_CASE_BLOCK_END`](#re_case_block_end), [`RE_HANDLER_CALL`](#re_handler_call), [`GOLDEN`](#golden)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_tools_syscall_gap_py__parse_trace(["parse_trace"])
    n_tools_syscall_gap_py__norm_name(["norm_name"])
    n_tools_syscall_gap_py__run_traced(["run_traced"])
    n_tools_syscall_gap_py__sha256(["sha256"])
    n_tools_syscall_gap_py__cmd_trace(["cmd_trace"])
    n_tools_syscall_gap_py__load_commands(["load_commands"])
    n_tools_syscall_gap_py__load_nr_table(["load_nr_table"])
    n_tools_syscall_gap_py__now(["now"])
    n_tools_syscall_gap_py__cmd_extract(["cmd_extract"])
    n_tools_syscall_gap_py__collect_source_files(["collect_source_files"])
    n_tools_syscall_gap_py__git_info(["git_info"])
    n_tools_syscall_gap_py__cmd_diff(["cmd_diff"])
    n_tools_syscall_gap_py__bucket_of(["bucket_of"])
    n_tools_syscall_gap_py__cmd_verify(["cmd_verify"])
    n_tools_syscall_gap_py__main(["main"])
    n_tools_syscall_gap_py__parse_trace --> n_tools_syscall_gap_py__norm_name
    n_tools_syscall_gap_py__run_traced --> n_tools_syscall_gap_py__parse_trace
    n_tools_syscall_gap_py__run_traced --> n_tools_syscall_gap_py__sha256
    n_tools_syscall_gap_py__cmd_trace --> n_tools_syscall_gap_py__load_commands
    n_tools_syscall_gap_py__cmd_trace --> n_tools_syscall_gap_py__load_nr_table
    n_tools_syscall_gap_py__cmd_trace --> n_tools_syscall_gap_py__now
    n_tools_syscall_gap_py__cmd_trace --> n_tools_syscall_gap_py__run_traced
    n_tools_syscall_gap_py__cmd_trace --> n_tools_syscall_gap_py__sha256
    n_tools_syscall_gap_py__cmd_extract --> n_tools_syscall_gap_py__collect_source_files
    n_tools_syscall_gap_py__cmd_extract --> n_tools_syscall_gap_py__git_info
    n_tools_syscall_gap_py__cmd_extract --> n_tools_syscall_gap_py__load_nr_table
    n_tools_syscall_gap_py__cmd_extract --> n_tools_syscall_gap_py__now
    n_tools_syscall_gap_py__cmd_diff --> n_tools_syscall_gap_py__bucket_of
    n_tools_syscall_gap_py__cmd_diff --> n_tools_syscall_gap_py__load_nr_table
    n_tools_syscall_gap_py__cmd_diff --> n_tools_syscall_gap_py__now
    n_tools_syscall_gap_py__cmd_diff --> n_tools_syscall_gap_py__sha256
    n_tools_syscall_gap_py__cmd_verify --> n_tools_syscall_gap_py__sha256
    n_tools_syscall_gap_py__main --> n_tools_syscall_gap_py__cmd_diff
    n_tools_syscall_gap_py__main --> n_tools_syscall_gap_py__cmd_extract
    n_tools_syscall_gap_py__main --> n_tools_syscall_gap_py__cmd_trace
    n_tools_syscall_gap_py__main --> n_tools_syscall_gap_py__cmd_verify
```

## Classes

<a id="config"></a>

### `Config`

`class` | [tools/syscall_gap.py:21](../../tools/syscall_gap.py#L21)

```python
class Config
```

Central tunables for the gap meter: schema, dispatch scope and defaults.

**Attributes**

| Name | Type | Default | Description |
|---|---|---|---|
| [`schema`](#config-schema) |  | `'lazyown.syscall-gap/v1'` |  |
| [`default_dispatch_files`](#config-default_dispatch_files) |  | `'^kernel/syscalls\\.c$'` |  |
| [`default_minios`](#config-default_minios) |  | `'.'` |  |
| [`default_out`](#config-default_out) |  | `'syscall_gap_out'` |  |
| [`default_target`](#config-default_target) |  | `'127.0.0.1'` |  |
| [`default_timeout_s`](#config-default_timeout_s) |  | `120` |  |

---

## Functions

<a id="load_nr_table"></a>

### `load_nr_table`

`function` | [tools/syscall_gap.py:104](../../tools/syscall_gap.py#L104)

```python
def load_nr_table()
```

*Called by:* [`cmd_diff`](#cmd_diff), [`cmd_extract`](#cmd_extract), [`cmd_trace`](#cmd_trace)

---

<a id="bucket_of"></a>

### `bucket_of`

`function` | [tools/syscall_gap.py:170](../../tools/syscall_gap.py#L170)

```python
def bucket_of(name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |

*Called by:* [`cmd_diff`](#cmd_diff)

---

<a id="sha256"></a>

### `sha256`

`function` | [tools/syscall_gap.py:175](../../tools/syscall_gap.py#L175)

```python
def sha256(p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |

*Called by:* [`cmd_diff`](#cmd_diff), [`cmd_trace`](#cmd_trace), [`cmd_verify`](#cmd_verify), [`run_traced`](#run_traced)

---

<a id="now"></a>

### `now`

`function` | [tools/syscall_gap.py:182](../../tools/syscall_gap.py#L182)

```python
def now()
```

*Called by:* [`cmd_diff`](#cmd_diff), [`cmd_extract`](#cmd_extract), [`cmd_trace`](#cmd_trace)

---

<a id="norm_name"></a>

### `norm_name`

`function` | [tools/syscall_gap.py:192](../../tools/syscall_gap.py#L192)

```python
def norm_name(raw, nr2name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `raw` |  |  |  |
| `nr2name` |  |  |  |

*Called by:* [`parse_trace`](#parse_trace)

---

<a id="parse_trace"></a>

### `parse_trace`

`function` | [tools/syscall_gap.py:198](../../tools/syscall_gap.py#L198)

```python
def parse_trace(path, nr2name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |
| `nr2name` |  |  |  |

*Calls:* [`norm_name`](#norm_name)

*Called by:* [`run_traced`](#run_traced)

---

<a id="load_commands"></a>

### `load_commands`

`function` | [tools/syscall_gap.py:227](../../tools/syscall_gap.py#L227)

```python
def load_commands(path, target)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` |  |  |  |
| `target` |  |  |  |

*Called by:* [`cmd_trace`](#cmd_trace)

---

<a id="run_traced"></a>

### `run_traced`

`function` | [tools/syscall_gap.py:244](../../tools/syscall_gap.py#L244)

```python
def run_traced(cmd, args, outdir, nr2name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cmd` |  |  |  |
| `args` |  |  |  |
| `outdir` |  |  |  |
| `nr2name` |  |  |  |

*Calls:* [`parse_trace`](#parse_trace), [`sha256`](#sha256)

*Called by:* [`cmd_trace`](#cmd_trace)

---

<a id="cmd_trace"></a>

### `cmd_trace`

`function` | [tools/syscall_gap.py:286](../../tools/syscall_gap.py#L286)

```python
def cmd_trace(args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `args` |  |  |  |

*Calls:* [`load_commands`](#load_commands), [`load_nr_table`](#load_nr_table), [`now`](#now), [`run_traced`](#run_traced), [`sha256`](#sha256)

*Called by:* [`main`](#main)

---

<a id="git_info"></a>

### `git_info`

`function` | [tools/syscall_gap.py:335](../../tools/syscall_gap.py#L335)

```python
def git_info(src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` |  |  |  |

*Called by:* [`cmd_extract`](#cmd_extract)

---

<a id="collect_source_files"></a>

### `collect_source_files`

`function` | [tools/syscall_gap.py:342](../../tools/syscall_gap.py#L342)

```python
def collect_source_files(src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` |  |  |  |

*Called by:* [`cmd_extract`](#cmd_extract)

---

<a id="cmd_extract"></a>

### `cmd_extract`

`function` | [tools/syscall_gap.py:353](../../tools/syscall_gap.py#L353)

```python
def cmd_extract(args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `args` |  |  |  |

*Calls:* [`collect_source_files`](#collect_source_files), [`git_info`](#git_info), [`load_nr_table`](#load_nr_table), [`now`](#now)

*Called by:* [`main`](#main)

---

<a id="cmd_diff"></a>

### `cmd_diff`

`function` | [tools/syscall_gap.py:450](../../tools/syscall_gap.py#L450)

```python
def cmd_diff(args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `args` |  |  |  |

*Calls:* [`bucket_of`](#bucket_of), [`load_nr_table`](#load_nr_table), [`now`](#now), [`sha256`](#sha256)

*Called by:* [`main`](#main)

---

<a id="cmd_verify"></a>

### `cmd_verify`

`function` | [tools/syscall_gap.py:542](../../tools/syscall_gap.py#L542)

```python
def cmd_verify(args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `args` |  |  |  |

*Calls:* [`sha256`](#sha256)

*Called by:* [`main`](#main)

---

<a id="main"></a>

### `main`

`function` | [tools/syscall_gap.py:572](../../tools/syscall_gap.py#L572)

```python
def main()
```

*Calls:* [`cmd_diff`](#cmd_diff), [`cmd_extract`](#cmd_extract), [`cmd_trace`](#cmd_trace), [`cmd_verify`](#cmd_verify)

---

## Constants

<a id="schema"></a>

### `SCHEMA`

`constant` | [tools/syscall_gap.py:32](../../tools/syscall_gap.py#L32)

```python
SCHEMA = Config.schema
```

---

<a id="nr_fallback"></a>

### `NR_FALLBACK`

`constant` | [tools/syscall_gap.py:35](../../tools/syscall_gap.py#L35)

```python
NR_FALLBACK
```

---

<a id="buckets"></a>

### `BUCKETS`

`constant` | [tools/syscall_gap.py:119](../../tools/syscall_gap.py#L119)

```python
BUCKETS
```

---

<a id="bucket_of"></a>

### `BUCKET_OF`

`constant` | [tools/syscall_gap.py:163](../../tools/syscall_gap.py#L163)

```python
BUCKET_OF = {n: b for b, names in BUCKETS.items() for n in names.split()}
```

---

<a id="fs_hint"></a>

### `FS_HINT`

`constant` | [tools/syscall_gap.py:164](../../tools/syscall_gap.py#L164)

```python
FS_HINT
```

---

<a id="r_pid"></a>

### `R_PID`

`constant` | [tools/syscall_gap.py:186](../../tools/syscall_gap.py#L186)

```python
R_PID = '^(?:\\[pid\\s+\\d+\\]\\s+|\\d+\\s+)?'
```

---

<a id="r_start"></a>

### `R_START`

`constant` | [tools/syscall_gap.py:187](../../tools/syscall_gap.py#L187)

```python
R_START = re.compile(R_PID + '([a-z0-9_]+)\\(')
```

---

<a id="r_resume"></a>

### `R_RESUME`

`constant` | [tools/syscall_gap.py:188](../../tools/syscall_gap.py#L188)

```python
R_RESUME = re.compile('<\\.\\.\\.\\s+([a-z0-9_]+)\\s+resumed>')
```

---

<a id="r_err"></a>

### `R_ERR`

`constant` | [tools/syscall_gap.py:189](../../tools/syscall_gap.py#L189)

```python
R_ERR = re.compile('=\\s+-1\\s+([A-Z][A-Z0-9_]+)')
```

---

<a id="r_exit"></a>

### `R_EXIT`

`constant` | [tools/syscall_gap.py:190](../../tools/syscall_gap.py#L190)

```python
R_EXIT = re.compile('\\+\\+\\+ exited with (\\d+) \\+\\+\\+')
```

---

<a id="re_case"></a>

### `RE_CASE`

`constant` | [tools/syscall_gap.py:321](../../tools/syscall_gap.py#L321)

```python
RE_CASE = re.compile('\\bcase\\s+(?:__NR_|SYS_|NR_)([A-Za-z0-9_]+)\\s*:')
```

---

<a id="re_case_num"></a>

### `RE_CASE_NUM`

`constant` | [tools/syscall_gap.py:322](../../tools/syscall_gap.py#L322)

```python
RE_CASE_NUM = re.compile('^\\s*case\\s+(\\d{1,3})\\s*:')
```

---

<a id="re_table_entry"></a>

### `RE_TABLE_ENTRY`

`constant` | [tools/syscall_gap.py:323](../../tools/syscall_gap.py#L323)

```python
RE_TABLE_ENTRY
```

---

<a id="re_def"></a>

### `RE_DEF`

`constant` | [tools/syscall_gap.py:327](../../tools/syscall_gap.py#L327)

```python
RE_DEF
```

---

<a id="re_def_macro"></a>

### `RE_DEF_MACRO`

`constant` | [tools/syscall_gap.py:328](../../tools/syscall_gap.py#L328)

```python
RE_DEF_MACRO = re.compile('^\\s*#\\s*define\\s+MINIOS_SYS_([A-Za-z0-9_]+)\\s+(\\d+)\\b')
```

---

<a id="re_handler"></a>

### `RE_HANDLER`

`constant` | [tools/syscall_gap.py:329](../../tools/syscall_gap.py#L329)

```python
RE_HANDLER = re.compile('\\b(?:linux_sys_|abi_sys_|sys_)([a-z0-9_]+)\\s*\\(')
```

---

<a id="syscallish"></a>

### `SYSCALLISH`

`constant` | [tools/syscall_gap.py:330](../../tools/syscall_gap.py#L330)

```python
SYSCALLISH = re.compile('syscall|abi|linux|compat', re.I)
```

---

<a id="skipdir"></a>

### `SKIPDIR`

`constant` | [tools/syscall_gap.py:331](../../tools/syscall_gap.py#L331)

```python
SKIPDIR = re.compile('\\.git|readmenator|docs/|issues/|tests?/', re.I)
```

---

<a id="re_case_block_end"></a>

### `RE_CASE_BLOCK_END`

`constant` | [tools/syscall_gap.py:332](../../tools/syscall_gap.py#L332)

```python
RE_CASE_BLOCK_END = re.compile('^\\s*(?:case\\s+[0-9]+\\s*:|default\\s*:)')
```

---

<a id="re_handler_call"></a>

### `RE_HANDLER_CALL`

`constant` | [tools/syscall_gap.py:333](../../tools/syscall_gap.py#L333)

```python
RE_HANDLER_CALL = re.compile('\\b(?:sys_|do_|k_|proc_)[A-Za-z0-9_]*\\s*\\(')
```

---

<a id="golden"></a>

### `GOLDEN`

`constant` | [tools/syscall_gap.py:560](../../tools/syscall_gap.py#L560)

```python
GOLDEN
```

---
